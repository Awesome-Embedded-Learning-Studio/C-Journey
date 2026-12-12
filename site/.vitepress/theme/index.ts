import DefaultTheme from 'vitepress/theme'
import { h } from 'vue'
import type { Theme } from 'vitepress'
import './custom.css'
import './article-code.css'
import './article-quote.css'
import './article-table.css'
import './article-list.css'
import './tags.css'
import { setupMermaid } from './mermaid-client'
import { setupTerminal } from './terminal-client'
import { setupDocImageZoom } from './image-client'
import { setupDevFakeLag } from './dev-fake-lag'

/* 首页 Hero 区右侧的终端动效 */
import HomeHeroVisual from './components/HomeHeroVisual.vue'

/* 全局组件:文章里可以直接写 <ChapterNav>、<ChapterLink>、<OnlineCompilerDemo> */
import ChapterNav from './components/ChapterNav.vue'
import ChapterLink from './components/ChapterLink.vue'
import OnlineCompilerDemo from './components/OnlineCompilerDemo.vue'

/* 阅读体验:字号切换、可拖宽的侧栏、阅读进度条、跳转加载提示、Mermaid 与图片的全屏查看 */
import FontSizeSwitcher from './components/FontSizeSwitcher.vue'
import ResizableSidebar from './components/ResizableSidebar.vue'
import ReadingProgress from './components/ReadingProgress.vue'
import NavSpinner from './components/NavSpinner.vue'
import MermaidLightbox from './components/MermaidLightbox.vue'
import ImageLightbox from './components/ImageLightbox.vue'

/* 标签体系:章尾标签徽章与 /tags 标签索引页 */
import DocTags from './components/DocTags.vue'
import TagExplorer from './components/TagExplorer.vue'

export default {
  extends: DefaultTheme,
  Layout() {
    return h(DefaultTheme.Layout, null, {
      'layout-top': () => [
        h(NavSpinner),
        h(ReadingProgress),
        h(ResizableSidebar),
        h(MermaidLightbox),
        h(ImageLightbox),
      ],
      'home-hero-image': () => h(HomeHeroVisual),
      'nav-bar-content-after': () => h(FontSizeSwitcher),
      'nav-screen-content-after': () => h(FontSizeSwitcher),
      'doc-footer-before': () => h(DocTags),
    })
  },
  setup() {
    setupMermaid()
    setupTerminal()
    setupDocImageZoom()
    setupDevFakeLag()
  },
  enhanceApp({ app }) {
    app.component('ChapterNav', ChapterNav)
    app.component('ChapterLink', ChapterLink)
    app.component('OnlineCompilerDemo', OnlineCompilerDemo)
    app.component('TagExplorer', TagExplorer)
  },
} satisfies Theme
