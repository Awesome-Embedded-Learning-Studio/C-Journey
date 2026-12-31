import DefaultTheme from 'vitepress/theme'
import JourneyLayout from './JourneyLayout.vue'
import JourneyBook from './components/JourneyBook.vue'
import LessonLab from './components/LessonLab.vue'
import type { Theme } from 'vitepress'
import './custom.css'
import './article-code.css'
import './article-quote.css'
import './article-table.css'
import './article-list.css'
import './tags.css'
import './reading-cards.css'
import './journey.css'
import './reading-page.css'
import { setupMermaid } from './mermaid-client'
import { setupTerminal } from './terminal-client'
import { setupDocImageZoom } from './image-client'
import { setupDevFakeLag } from './dev-fake-lag'

/* 全局组件:文章里可以直接写 <ChapterNav>、<ChapterLink>、<OnlineCompilerDemo> */
import ChapterNav from './components/ChapterNav.vue'
import ChapterLink from './components/ChapterLink.vue'
import OnlineCompilerDemo from './components/OnlineCompilerDemo.vue'

/* 标签体系:章尾标签徽章与 /tags 标签索引页 */
import TagExplorer from './components/TagExplorer.vue'

export default {
  extends: DefaultTheme,
  Layout: JourneyLayout,
  setup() {
    setupMermaid()
    setupTerminal()
    setupDocImageZoom()
    setupDevFakeLag()
  },
  enhanceApp({ app }) {
    app.component('JourneyBook', JourneyBook)
    app.component('LessonLab', LessonLab)
    app.component('ChapterNav', ChapterNav)
    app.component('ChapterLink', ChapterLink)
    app.component('OnlineCompilerDemo', OnlineCompilerDemo)
    app.component('TagExplorer', TagExplorer)
  },
} satisfies Theme
