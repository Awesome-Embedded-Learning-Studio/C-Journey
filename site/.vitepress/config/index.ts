import { defineConfig } from 'vitepress'
import { viteCppEscape } from '../plugins/vite-escape-cpp'
import { codeFoldPlugin } from '../plugins/code-fold-plugin'
import { codeLabelPlugin } from '../plugins/code-label-plugin'
import { cppTemplateEscapePlugin } from '../plugins/escape-cpp-templates'
import { kbdPlugin } from '../plugins/kbd-plugin'
import { mermaidPlugin } from '../plugins/mermaid-plugin'
import { tableWrapPlugin } from '../plugins/table-wrap-plugin'
import { terminalPlugin } from '../plugins/terminal-plugin'
import { dialoguePlugin } from '../plugins/dialogue'
import { homeBookPlugin } from '../plugins/home-book'
import { applyTagsPageData } from './tags-manifest'
import { buildSidebar } from './sidebar'
import { nav } from './nav'
import { getBuildInfo } from './build-info'

export default defineConfig({
  title: 'C-Journey',
  description: 'C 语言教程,面向第一次学习编程的读者',
  lang: 'zh-CN',
  /* 站点配置住 site/,文章住 documents/ */
  srcDir: '../documents',
  lastUpdated: true,
  base: '/C-Journey/',
  cleanUrls: true,
  scrollOffset: 124,
  sitemap: {
    hostname: 'https://awesome-embedded-learning-studio.github.io/C-Journey',
  },
  /* 文章里指向仓库根(scripts/、examples/ 等)的相对链接在站点里会 404,
     放行这类跳出 documents/ 的 ../../ 链接,站内链接照常查死链 */
  ignoreDeadLinks: [/\/\.\.\//],
  /* 对话稿由对应的文章页引入，不再单独生成路由和搜索条目。 */
  srcExclude: ['README.md', 'todo/**', 'dialog/**'],

  head: [
    ['link', { rel: 'icon', href: '/C-Journey/favicon.svg', type: 'image/svg+xml' }],
    ['meta', { name: 'theme-color', media: '(prefers-color-scheme: light)', content: '#fcfbf8' }],
    ['meta', { name: 'theme-color', media: '(prefers-color-scheme: dark)', content: '#211e1c' }],
    ['script', {}, `try{if(localStorage.getItem('cj-mode')!=='article')document.documentElement.dataset.reading='talk'}catch{}`],
    /* 字号防闪:渲染前读 localStorage('vp-font-size'),与 FontSizeSwitcher.vue 的键保持一致 */
    [
      'script',
      {},
      `(function(){try{var s=localStorage.getItem('vp-font-size')||'normal';if(s!=='xxsmall'&&s!=='small'&&s!=='normal'&&s!=='large'&&s!=='xxlarge'){s='normal';}document.documentElement.dataset.fontSize=s;}catch(e){}})()`,
    ],
    /* 侧栏宽度防闪,与 ResizableSidebar.vue 的键保持一致 */
    [
      'script',
      {},
      `(function(){try{var w=parseInt(localStorage.getItem('vp-sidebar-width'));if(!w||w<200||w>480){w=272;}document.documentElement.style.setProperty('--vp-sidebar-width',w+'px');var a=parseInt(localStorage.getItem('vp-aside-width'));if(!a||a<180||a>360){a=256;}document.documentElement.style.setProperty('--vp-aside-width',a+'px');}catch(e){}})()`,
    ],
  ],

  /* /tags 页拿全站标签索引,文章页拿主题标签(章尾徽章用) */
  transformPageData(pageData) {
    applyTagsPageData(pageData)
  },

  vite: {
    build: { chunkSizeWarningLimit: 5000 },
    /* 把正文里 <stdio.h>、<main> 这类尖括号片段先转义,免得被 Vue 当成标签 */
    plugins: [viteCppEscape()],
  },

  markdown: {
    lineNumbers: true,
    theme: { light: 'github-light', dark: 'github-dark' },
    math: true,
    config(md) {
      cppTemplateEscapePlugin(md)
      dialoguePlugin(md)
      homeBookPlugin(md)
      /* ```terminal 围栏先转成终端卡,再让 codeFold 处理其余代码块 */
      terminalPlugin(md)
      codeFoldPlugin(md)
      codeLabelPlugin(md) /* 语言标签文案化,须排在 codeFold 之后 */
      kbdPlugin(md)
      mermaidPlugin(md)
      tableWrapPlugin(md)
      // Markdown 保留仓内相对路径，站点上的示例链接则指向公开源码。
      md.core.ruler.after('cj-dialog-links', 'example-links', ({ tokens }) => {
        for (const token of tokens) {
          for (const child of token.children ?? []) {
            if (child.type !== 'link_open') continue
            const href = child.attrGet('href')
            if (!href?.startsWith('../../examples/')) continue
            child.attrSet('href', 'https://github.com/Awesome-Embedded-Learning-Studio/C-Journey/blob/main/' + href.slice(6))
          }
        }
      })
      /* 内联代码加 v-pre:防正文里 `${{ x }}` 被 Vue 当成模板插值 */
      const origInline = md.renderer.rules.code_inline
      md.renderer.rules.code_inline = function (...args) {
        const out = origInline
          ? origInline.apply(md.renderer.rules, args)
          : '<code>' + md.utils.escapeHtml(args[0][args[1]].content) + '</code>'
        return out.indexOf('v-pre') >= 0 ? out : out.replace(/^<code/, '<code v-pre')
      }
    },
  },

  themeConfig: {
    siteTitle: 'C-Journey',
    logo: '/favicon.svg',
    aside: false,
    /* 版本信息以 git tag 为准 */
    footer: (() => {
      const bi = getBuildInfo()
      return { message: `${bi.version} · ${bi.sha} · ${bi.date}` }
    })(),
    nav,
    sidebar: buildSidebar(),
    search: {
      provider: 'local',
      options: {
        translations: {
          button: { buttonText: '搜索', buttonAriaLabel: '搜索' },
          modal: {
            noResultsText: '无结果',
            footer: { selectText: '选择', navigateText: '切换', closeText: '关闭' },
          },
        },
      },
    },
    outline: { label: '本页内容', level: [2, 3] },
    docFooter: { prev: '上一页', next: '下一页' },
    lastUpdatedText: '最后更新',
    sidebarMenuLabel: '目录',
    returnToTopLabel: '回到顶部',
    darkModeSwitchLabel: '主题',
    socialLinks: [
      { icon: 'github', link: 'https://github.com/Awesome-Embedded-Learning-Studio/C-Journey' },
    ],
  },
})
