<script setup lang="ts">
import { computed, nextTick, ref, watch } from 'vue'
import { useData } from 'vitepress'
import DefaultTheme from 'vitepress/theme'
import { useReading } from './reading'
import { places } from './places'
import JourneyScene from './components/JourneyScene.vue'
import ReadingScene from './components/ReadingScene.vue'
import JourneyHome from './components/JourneyHome.vue'
import FontSizeSwitcher from './components/FontSizeSwitcher.vue'
import ResizableSidebar from './components/ResizableSidebar.vue'
import ReadingProgress from './components/ReadingProgress.vue'
import NavSpinner from './components/NavSpinner.vue'
import MermaidLightbox from './components/MermaidLightbox.vue'
import ImageLightbox from './components/ImageLightbox.vue'
import DocTags from './components/DocTags.vue'
import OnlineCompilerDemo from './components/OnlineCompilerDemo.vue'
import hello from '../../../examples/01-first-program/01-start-with-a-program/hello.c?raw'

const { page, frontmatter: fm, theme } = useData()
const { chapter, talk, inDialogue, shown, advance, outline, active, progress, bookmarks, recent, marked, toggleMark, switchMode } = useReading()
const unit = computed(() => Number.parseInt(page.value.relativePath, 10) || 0)
const tab = ref('本章')
const lab = ref<InstanceType<typeof OnlineCompilerDemo>>()
const pad = (n: number) => String(n).padStart(2, '0')
watch(() => page.value.relativePath, () => { tab.value = '本章' })

// 页内锚点不切换路由，手机目录不会像跨章导航那样自动收起。
function closeDrawer() {
  document.querySelector<HTMLElement>('.Layout > .VPBackdrop')?.click()
}
async function openLab() {
  closeDrawer()
  await nextTick()
  lab.value?.openModal()
}
</script>

<template>
  <DefaultTheme.Layout>
    <template #layout-top>
      <NavSpinner /><ReadingProgress :dialogue="inDialogue ? progress : undefined" /><ResizableSidebar /><MermaidLightbox /><ImageLightbox />
    </template>
    <template #nav-bar-content-before>
      <div v-if="chapter" class="cj-toolbar">
        <span class="cj-crumb">{{ unit ? `单元 ${pad(unit)}　/　` : '' }}{{ theme.sidebar[unit]?.text }}</span>
        <div v-if="fm.dialogueTurns" class="cj-modes" role="group" aria-label="阅读方式">
          <button :aria-pressed="!talk" @click="switchMode(false)">
            <svg viewBox="0 0 24 24"><path d="M12 6Q8 3 2 5v15q6-2 10 1 4-3 10-1V5q-6-2-10 1v15"/></svg>文章
          </button>
          <button :aria-pressed="talk" @click="switchMode(true)">
            <svg viewBox="0 0 24 24"><path d="M7 18H4a2 2 0 0 1-2-2V6a2 2 0 0 1 2-2h16a2 2 0 0 1 2 2v10a2 2 0 0 1-2 2h-8l-5 4zM7 11h.1m4.9 0h.1m4.9 0h.1"/></svg>对话
          </button>
        </div>
        <button class="cj-save" :aria-pressed="marked" :title="marked ? '移除本节书签' : '收藏当前小节'" :aria-label="marked ? '移除本节书签' : '收藏当前小节'" @click="toggleMark()">
          <svg viewBox="0 0 24 24"><path d="M6 3h12a1 1 0 0 1 1 1v17l-7-5-7 5V4a1 1 0 0 1 1-1Z"/></svg>
        </button>
      </div>
    </template>
    <template #nav-bar-content-after><FontSizeSwitcher /></template>
    <template #nav-screen-content-after><FontSizeSwitcher /></template>
    <template #sidebar-nav-before>
      <div v-if="chapter" class="cj-panel" :class="{ 'cj-local': tab !== '全书' }">
        <div class="cj-tabs" role="group" aria-label="目录切换">
          <button v-for="name in ['本章', '全书', '书签']" :key="name" :aria-pressed="tab === name" @click="tab = name">{{ name }}</button>
        </div>
        <template v-if="tab === '本章'">
          <div class="cj-progress">本章进度 <span>{{ progress }}%</span></div>
          <div class="cj-meter"><i :style="{ width: progress + '%' }" /></div>
          <div class="cj-outline" @click="closeDrawer">
            <a href="#VPContent" :aria-current="!active ? 'location' : undefined">开篇</a>
            <a v-for="h in outline" :key="h.id" :href="'#' + encodeURIComponent(h.id)" :class="{ sub: h.sub }" :aria-current="h.id === active ? 'location' : undefined">{{ h.title }}</a>
          </div>
          <button v-if="fm.chapter === 1" class="cj-lab-link" @click="openLab">
            <span aria-hidden="true">&gt;_</span> 代码实验室
          </button>
        </template>
        <template v-if="tab === '书签'">
          <p v-if="!bookmarks.length">读到想留下的小节，点顶栏的书签就能存到这台设备上。</p>
          <div v-for="b in bookmarks" :key="b.url" class="cj-bookmark">
            <a :href="b.url" @click="closeDrawer"><small>{{ b.title }}</small>{{ b.section }}</a>
            <button :aria-label="'移除书签：' + b.section" @click="toggleMark(b)">×</button>
          </div>
        </template>
      </div>
    </template>
    <template #sidebar-nav-after><div class="cj-hills" aria-hidden="true" /></template>
    <template #doc-top>
      <ReadingScene v-if="fm.dialogueTurns" :unit="unit" />
    </template>
    <template #doc-before>
      <header v-if="chapter" class="cj-heading">
        <span>{{ unit ? `第 ${pad(fm.chapter)} 章` : '动手前的准备' }}</span>
        <span v-if="fm.c_standard">C{{ fm.c_standard }}</span>
        <span v-if="fm.dialogueTurns" class="cj-place">
          <svg viewBox="0 0 14 18" aria-hidden="true"><path fill="currentColor" fill-rule="evenodd" d="M3 0h8v2h2v2h1v6h-2v2h-2v2H8v3H6v-3H4v-2H2v-2H0V4h1V2h2zM5 4v4h4V4z"/></svg>
          {{ places[unit] }}
        </span>
        <JourneyScene v-if="unit > 1" :unit="unit" class="cj-illustration" />
        <img v-else class="cj-illustration" src="./art/desk.png" alt="" />
      </header>
    </template>
    <template #doc-footer-before>
      <div v-if="inDialogue && shown < fm.dialogueTurns" class="cj-continue">
        <button type="button" @click="advance">下一条 <span aria-hidden="true">↓</span></button>
        <span aria-live="polite">{{ shown }} / {{ fm.dialogueTurns }}</span>
        <small v-if="shown === 1">也可以轻点正文或向下滚动</small>
      </div>
      <OnlineCompilerDemo v-if="fm.chapter === 1" ref="lab" :code="hello" compact allow-run
        run-options="-std=c17 -Wall -Wextra" title="代码实验室 · hello.c"
        description="试着让 hello 多说一行。点击运行时，源码会发给 Compiler Explorer。" />
      <DocTags />
    </template>
    <template #page-top><JourneyHome v-if="page.relativePath === 'index.md'" :recent="recent" /></template>
  </DefaultTheme.Layout>
</template>
