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

// 只在顶层发言处换人。列表、代码、提示框和折叠答案都留在这次发言里。
// 小节开头无角色的内容（例如延伸阅读链接）随小节出现，不算作一句对白。
function splitTurns(tokens: Token[]) {
  const parts: Array<{ role?: string, mood?: string, body: Token[] }> = []
  for (let i = 0; i < tokens.length; i++) {
    const t = tokens[i]
    if (t.type === 'paragraph_open' && !t.level) {
      const line = tokens[i + 1]
      const match = /^(作者|读者)(?:\[(疑惑|开心|吃惊)\])?[：:]\s*/.exec(line.content)
      if (match) {
        const [, role, mood] = match
        line.content = `<span class="cj-speaker">${role}${mood ? `（${mood}）` : ''}：</span>` + line.content.slice(match[0].length)
        parts.push({ role, mood, body: [] })
      }
    }
    if (!parts.length) parts.push({ body: [] })
    parts[parts.length - 1].body.push(t)
  }
  return parts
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
    const story = sections(talk).map(s => ({ heading: s.heading, parts: splitTurns(s.body) }))
    const turns = story.reduce((n, s) => n + s.parts.filter(p => p.role).length, 0)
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
    let step = 0
    article.forEach(({ heading, body }, index) => {
      const first = Math.min(step + 1, turns)
      heading[0]?.attrSet('data-cj-step', String(first))
      merged.push(...heading)
      // 章内互动演示由文章维护，两版在同一小节末尾共用一个实例。
      const labs = body.filter(t => !t.level && t.type.startsWith('html_') && /^<LessonLab\b/.test(t.content))
      const prose = body.filter(t => !labs.includes(t))
      let a = 0
      for (const { role, mood, body: other } of story[index].parts) {
        if (role) {
          const side = role === '作者' ? 'cj-author' : 'cj-reader'
          html(`<div class="cj-turn ${side}" data-cj-step="${++step}" data-role="${role}"${mood ? ` data-mood="${mood}"` : ''}>`)
          html(`<button class="cj-avatar" type="button" aria-label="${role}"></button>`)
        } else html(`<div class="cj-intro" data-cj-step="${first}">`)

        // 文章模式下外层不生成盒子。两份文字交替排在共用代码之前，
        // 同一条发言可带多个围栏，切换时终端播放状态和复制按钮都不变。
        let b = 0
        for (let j = 0; j < other.length; j++) {
          const block = other[j]
          if (block.level || block.type !== 'fence') continue
          const i = prose.findIndex((t, n) => n >= a && !t.level && t.type === 'fence' && t.info === block.info && t.content === block.content)
          if (i < 0) continue
          version('article', prose.slice(a, i))
          version('talk', other.slice(b, j))
          html('<div class="cj-shared">')
          merged.push(prose[i])
          html('</div>')
          a = i + 1
          b = j + 1
        }
        version('talk', other.slice(b))
        html('</div>')
      }
      version('article', prose.slice(a))
      if (labs.length) {
        html(`<div data-cj-step="${Math.max(step, first)}">`)
        merged.push(...labs)
        html('</div>')
      }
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
