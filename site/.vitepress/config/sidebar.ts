import fs from 'node:fs'
import path from 'node:path'
import { fileURLToPath } from 'node:url'

const DOCUMENTS = fileURLToPath(new URL('../../../documents/', import.meta.url))

/*
 * 侧栏分区表:目录名(相对 documents/)加显示名,数组顺序就是侧栏顺序。
 * 每个分区读该目录下带序号前缀的文章(如 01-xxx.md),按序号排,标题取 frontmatter 的 title。
 * 内容按写作进度添加,加一个分区只改这张表;目录不存在时该分区自动跳过。
 */
export const sections: Array<{ dir: string; title: string }> = [
  { dir: 'setup', title: '准备' },
  { dir: '01-first-program', title: '走进第一个程序' },
  { dir: '02-data', title: '用数据表达问题' },
  { dir: '03-control', title: '让程序作出选择并重复工作' },
  { dir: '04-functions', title: '用函数组织处理过程' },
  { dir: '05-arrays-text', title: '处理一组数据和文字' },
  { dir: '06-pointers', title: '理解地址、对象与动态内存' },
  { dir: '07-files-modules', title: '保存数据并组织多个源文件' },
  { dir: '08-library', title: '把程序中的能力整理成库' },
]

function readTitle(filePath: string): string {
  const content = fs.readFileSync(filePath, 'utf8')
  const m = content.match(/^title:\s*"?(.+?)"?\s*$/m)
  return m ? m[1] : path.basename(filePath, '.md')
}

/* 排序用 frontmatter 的 order,没有就退回文件名的序号前缀,再没有就排最后 */
function readOrder(filePath: string, fileName: string): number {
  const m = fs.readFileSync(filePath, 'utf8').match(/^order:\s*(\d+)\s*$/m)
  if (m) {
    return parseInt(m[1], 10)
  }
  const no = fileName.match(/^(\d+)[A-Za-z]?-/)
  return no ? parseInt(no[1], 10) : Number.MAX_SAFE_INTEGER
}

/* 侧栏文字会按 HTML 渲染,标题里的 <stdio.h> 这类尖括号要转义,否则会被当成标签吃掉 */
function escapeHtml(s: string): string {
  return s.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;')
}

/* 章号取文件名的序号前缀;没有前缀的文章排在最后,只用标题 */
function sidebarLabel(filePath: string, fileName: string): string {
  const title = readTitle(filePath)
  const no = fileName.match(/^(\d+)[A-Za-z]?-/)
  return no ? `第 ${parseInt(no[1], 10)} 章 ${escapeHtml(title)}` : escapeHtml(title)
}

export function buildSidebar() {
  return sections.flatMap((section) => {
    const dir = path.join(DOCUMENTS, section.dir)
    if (!fs.existsSync(dir)) {
      return []
    }
    const files = fs
      .readdirSync(dir)
      .filter((f) => f.endsWith('.md') && !f.endsWith('.talk.md') && f !== 'index.md' && !/^\d+-index\.md$/.test(f))
      .sort((a, b) => readOrder(path.join(dir, a), a) - readOrder(path.join(dir, b), b) || a.localeCompare(b))
    const hasIndex = fs.existsSync(path.join(dir, 'index.md'))
    return [
      {
        text: section.title,
        collapsed: true,
        items: [
          ...(hasIndex ? [{ text: '导读', link: `/${section.dir}/` }] : []),
          ...files.map((f) => ({
            text: sidebarLabel(path.join(dir, f), f),
            link: `/${section.dir}/${f.replace(/\.md$/, '')}`,
          })),
        ],
      },
    ]
  })
}

/* 文章所属分区:取路径第一段,在分区表里找以它开头的项;找不到就用第一段原文 */
export function sectionLabelFor(volKey: string): string {
  const hit = sections.find((s) => s.dir === volKey || s.dir.startsWith(`${volKey}/`))
  return hit ? hit.title : volKey
}
