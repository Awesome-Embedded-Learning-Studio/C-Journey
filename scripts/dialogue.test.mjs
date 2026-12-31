import assert from 'node:assert/strict'
import { readFileSync } from 'node:fs'
import test from 'node:test'
import matter from 'gray-matter'
import { createMarkdownRenderer } from 'vitepress'
import { parse } from 'vue/compiler-sfc'
import config from '../site/.vitepress/config/index.ts'

// 用与站点相同的 Markdown 插件渲染，再按 Vue 实际解析的父子关系检查气泡。
const md = await createMarkdownRenderer('documents', config.markdown)
const attr = (node, name) => node.props.find(p => p.name === name)?.value?.content
const hasClass = (node, name) => attr(node, 'class')?.split(' ').includes(name)

function render(relativePath) {
  const env = { relativePath, frontmatter: {} }
  const text = matter(readFileSync(`documents/${relativePath}`, 'utf8')).content
  const html = md.render(text, env)
  const { descriptor, errors } = parse(`<template>${html}</template>`)
  assert.deepEqual(errors, [])
  const nodes = descriptor.template.ast.children.filter(n => n.tag)
  const turns = nodes.filter(n => hasClass(n, 'cj-turn'))
  assert.equal(turns.length, env.frontmatter.dialogueTurns)
  for (const [i, turn] of turns.entries()) {
    assert.equal(attr(turn, 'data-cj-step'), String(i + 1))
    const avatar = turn.children.find(n => n.tag === 'button' && hasClass(n, 'cj-avatar'))
    assert.equal(attr(avatar, 'aria-label'), attr(turn, 'data-role'))
    assert.equal(avatar.children.length, 0)
    assert.equal(turn.loc.source.match(/class="cj-speaker"/g)?.length, 1)
  }
  assert.ok(!nodes.some(n => hasClass(n, 'cj-shared')))
  return { nodes, turns, html }
}

test('PowerShell 操作步骤和安装命令各自跟随作者发言，代码只渲染一次', () => {
  const { nodes, turns, html } = render('setup/wsl2.md')
  const section = nodes.find(n => n.tag === 'h2' && n.loc.source.includes('一条命令装好'))
  const first = Number(attr(section, 'data-cj-step')) - 1
  const instructions = turns[first + 1]
  assert.equal(attr(instructions, 'data-role'), '作者')
  assert.match(instructions.loc.source, /按这几步点：[\s\S]*<ol>[\s\S]*以管理员身份运行/)
  const command = turns.find(n => n.loc.source.includes('敲这句，然后回车'))
  assert.equal(attr(command, 'data-role'), '作者')
  const shared = command.children.find(n => n.tag && hasClass(n, 'cj-shared'))
  assert.match(shared.loc.source, /class="copy"/)
  assert.match(shared.loc.source.replace(/<[^>]*>/g, ''), /wsl --install -d Ubuntu-24\.04/)
  assert.equal(html.split(shared.loc.source).length, 2)
  assert.ok(turns.some(t => t.loc.source.includes('class="term-demo"')))
})

test('同一条发言可同时带多段共用代码，后续小节标题不提前出现', () => {
  const { nodes, turns } = render('01-first-program/03-read-the-error.md')
  assert.ok(turns.some(t => t.children.filter(n => n.tag && hasClass(n, 'cj-shared')).length >= 2))
  for (const h of nodes.filter(n => n.tag === 'h2')) {
    const next = nodes.slice(nodes.indexOf(h) + 1).find(n => hasClass(n, 'cj-turn'))
    assert.equal(attr(h, 'data-cj-step'), attr(next, 'data-cj-step'))
  }
})
