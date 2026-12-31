import { existsSync, readFileSync } from 'node:fs'
import matter from 'gray-matter'
import type MarkdownIt from 'markdown-it'
import type Token from 'markdown-it/lib/token.mjs'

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
    const file = state.env.path as string | undefined
    if (!file?.endsWith('.md') || file.endsWith('.talk.md')) return
    const sidecar = file.replace(/\.md$/, '.talk.md')
    if (!existsSync(sidecar)) return
    state.env.includes?.push(sidecar)
    const talk: Token[] = []
    md.block.parse(matter(readFileSync(sidecar, 'utf8')).content.replace(/\r\n?/g, '\n'), md, state.env, talk)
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
      let a = 0, b = 0
      for (let i = 0; i < body.length; i++) {
        const block = body[i]
        if (block.level || block.type !== 'fence') continue
        const j = other.findIndex((t, n) => n >= b && !t.level && t.type === 'fence' && t.info === block.info && t.content === block.content)
        if (j < 0) continue
        version('article', body.slice(a, i))
        version('talk', other.slice(b, j))
        html('<div class="cj-shared">')
        merged.push(block)
        html('</div>')
        a = i + 1
        b = j + 1
      }
      version('article', body.slice(a))
      version('talk', other.slice(b))
    })
    state.tokens = merged
  })
}
