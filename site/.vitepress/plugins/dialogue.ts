import { existsSync, readFileSync } from 'node:fs'
import { join, posix } from 'node:path'
import { fileURLToPath } from 'node:url'
import matter from 'gray-matter'
import type MarkdownIt from 'markdown-it'
import type Token from 'markdown-it/lib/token.mjs'

const dialogRoot = fileURLToPath(new URL('../../../documents/dialog/', import.meta.url))

// 稿件可能指向另一篇对话、尚无对话的文章，或仓库里的示例。
// 先按稿件的实际位置求目标，再从文章页重新计算相对链接。
function articleLink(href: string, relativePath: string) {
  if (/^(?:[a-z][a-z\d+.-]*:|\/|#|\?)/i.test(href)) return href
  const dir = posix.dirname(relativePath)
  const path = href.replace(/[?#].*$/, '')
  const target = posix.join('/documents/dialog', dir, path).replace(/^\/documents\/dialog\//, '/documents/')
  const relative = posix.relative(posix.join('/documents', dir), target) || '.'
  return relative + (path.endsWith('/') ? '/' : '') + href.slice(path.length)
}

// 两份稿子共用文章的小节标题和链接，标题措辞可不同。代码围栏也只挂载一次。
function sections(tokens: Token[]) {
  const groups: Array<{ heading: Token[], body: Token[] }> = [{ heading: [], body: [] }]
  for (let i = 0; i < tokens.length; i++) {
    const t = tokens[i]
    if (t.type === 'heading_open' && !t.level) {
      const heading = tokens.slice(i, i + 3)
      if (t.tag === 'h1') groups[0].heading = heading
      else groups.push({ heading, body: [] })
      i += 2
    } else groups[groups.length - 1].body.push(t)
  }
  return groups
}

function speakers(tokens: Token[]) {
  let turns = 0
  for (let i = 0; i < tokens.length; i++) {
    const t = tokens[i]
    if (t.type !== 'paragraph_open' || t.level) continue
    const line = tokens[i + 1]
    const match = /^(作者|读者)(?:\[(疑惑|开心|吃惊)\])?[：:]\s*/.exec(line.content)
    if (!match) continue
    const [, role, mood] = match
    t.attrSet('class', `cj-turn ${role === '作者' ? 'cj-author' : 'cj-reader'}`)
    t.attrSet('data-role', role)
    if (mood) t.attrSet('data-mood', mood)
    line.content = `<span class="cj-speaker">${role}${mood ? `（${mood}）` : ''}：</span>` + line.content.slice(match[0].length)
    turns++
  }
  return turns
}

export function dialoguePlugin(md: MarkdownIt) {
  // 在行内语法、代码高亮与终端插件之前合并。围栏里的“作者：”只是代码。
  md.core.ruler.after('block', 'cj-dialogue', (state) => {
    const file = state.env.relativePath as string | undefined
    if (!file?.includes('/') || file.startsWith('dialog/')) return
    const sidecar = join(dialogRoot, file)
    if (!existsSync(sidecar)) return
    state.env.includes?.push(sidecar)
    const talk: Token[] = []
    md.block.parse(matter(readFileSync(sidecar, 'utf8')).content.replace(/\r\n?/g, '\n'), md, state.env, talk)
    for (const token of talk) {
      if (token.type === 'inline') token.meta = { ...token.meta, fromDialog: true }
    }
    const turns = speakers(talk)
    const story = sections(talk)
    const article = sections(state.tokens)
    if (!turns || story.length !== article.length || article.some((s, i) => s.heading[0]?.tag !== story[i].heading[0]?.tag)) {
      throw new Error(`${sidecar} 需要作者或读者对白，且各级标题的数量和顺序应与文章一致`)
    }
    state.env.frontmatter.dialogueTurns = turns
    const merged: Token[] = []
    function html(content: string) {
      const t = new state.Token('html_block', '', 0)
      t.content = content + '\n'
      merged.push(t)
    }
    function version(name: string, tokens: Token[]) {
      if (!tokens.length) return
      html(`<div class="cj-${name}">`)
      merged.push(...tokens)
      html('</div>')
    }
    article.forEach(({ heading, body }, index) => {
      merged.push(...heading)
      const other = story[index].body
      // 章内互动演示由文章维护，两版在同一小节末尾共用一个实例。
      const labs = body.filter(t => !t.level && t.type.startsWith('html_') && /^<LessonLab\b/.test(t.content))
      const prose = body.filter(t => !labs.includes(t))
      let a = 0, b = 0
      for (let i = 0; i < prose.length; i++) {
        const block = prose[i]
        if (block.level || block.type !== 'fence') continue
        const j = other.findIndex((t, n) => n >= b && !t.level && t.type === 'fence' && t.info === block.info && t.content === block.content)
        if (j < 0) continue
        version('article', prose.slice(a, i))
        version('talk', other.slice(b, j))
        html('<div class="cj-shared">')
        merged.push(block)
        html('</div>')
        a = i + 1
        b = j + 1
      }
      version('article', prose.slice(a))
      version('talk', other.slice(b))
      merged.push(...labs)
    })
    state.tokens = merged
  })

  md.core.ruler.after('inline', 'cj-dialog-links', ({ tokens, env }) => {
    if (!env.frontmatter?.dialogueTurns) return
    for (const token of tokens) {
      if (!token.meta?.fromDialog) continue
      for (const child of token.children ?? []) {
        if (child.type !== 'link_open') continue
        const href = child.attrGet('href')
        if (href) child.attrSet('href', articleLink(href, env.relativePath))
      }
    }
  })
}
