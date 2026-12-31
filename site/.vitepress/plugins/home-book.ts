import type MarkdownIt from 'markdown-it'

// 首页沿用普通 Markdown。每个顶层段落另起一页，后面的章节列表跟着本段走。
export function homeBookPlugin(md: MarkdownIt) {
  md.core.ruler.after('block', 'home-book', state => {
    if (state.env.relativePath !== 'index.md') return
    const pages: { title: string, continued: boolean, unit?: number }[] = []
    const tokens: typeof state.tokens = []
    const tag = (content: string) => {
      const token = new state.Token('html_block', '', 0)
      token.content = content + '\n'
      tokens.push(token)
    }
    tag('<JourneyBook>')
    let title = ''
    let unit = 0
    let hasHeading = false
    for (const [i, token] of state.tokens.entries()) {
      const heading = token.level === 0 && token.type === 'heading_open'
      const paragraph = token.level === 0 && token.type === 'paragraph_open'
      if (heading || (paragraph && !hasHeading) || !pages.length) {
        if (pages.length) tag('</template>')
        if (heading) {
          title = state.tokens[i + 1].content
          if (title.startsWith('单元')) unit++
        }
        tag(`<template #page${pages.length}>`)
        pages.push({ title, continued: !heading, unit: title.startsWith('单元') ? unit : undefined })
      }
      if (heading || paragraph) hasHeading = heading
      tokens.push(token)
    }
    if (pages.length) tag('</template>')
    tag('</JourneyBook>')
    state.env.frontmatter.bookPages = pages
    state.tokens = tokens
  })
}
