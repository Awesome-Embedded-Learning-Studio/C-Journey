<script setup lang="ts">
import { computed, ref } from 'vue'
import { useData, withBase } from 'vitepress'
import type { Bookmark } from '../reading'
import JourneyMap from './JourneyMap.vue'
import JourneyBoard from './JourneyBoard.vue'

const props = defineProps<{ recent?: Bookmark }>()
const { theme } = useData()
type Unit = { text: string, items: { text: string, link: string }[] }
const units = computed<Unit[]>(() => theme.value.sidebar.slice(1))
const count = computed(() => units.value.reduce((n, group) => n + group.items.length, 0))
const selected = ref<number>()
const list = ref(false)
const current = computed(() => units.value.findIndex(g => g.items.some(c => withBase(c.link) === props.recent?.url.split('#')[0])))
const index = computed(() => selected.value ?? Math.max(0, current.value))
const names = ['书房', '杂货铺', '林间小路', '木工作坊', '图书馆', '邮局', '档案室', '火车站']
</script>

<template>
  <main class="cj-home">
    <header class="welcome">
      <div class="landscape" aria-hidden="true" />
      <div class="intro">
        <div class="overline">C-JOURNEY　 /　 C 语言入门</div>
        <h1>从第一行<em>「你好」</em>出发</h1>
        <p>第一次写程序？咱们一起敲出第一行问候，<br>再一步步写出自己的 C 语言库。</p>
        <div class="actions">
          <a class="primary" :href="recent?.url || withBase('/setup/wsl2')">{{ recent ? '继续阅读' : '从这里出发' }} <span>→</span></a>
          <a :href="withBase(recent ? '/setup/wsl2' : units[0].items[0].link)">{{ recent ? '安装工具' : '直接读第 1 章' }}</a>
        </div>
        <div v-if="recent" class="last">上次读到：{{ recent.title }} · {{ recent.section }}</div>
      </div>
    </header>
    <div class="map-title">
      <h2>学习路线 <small>{{ units.length }} 个单元 · {{ count }} 章</small></h2>
      <div class="cj-tabs" role="group" aria-label="浏览目录">
        <button :aria-pressed="!list" @click="list = false">地图</button>
        <button :aria-pressed="list" @click="list = true">列表</button>
      </div>
    </div>
    <div v-if="!list" class="itinerary">
      <JourneyMap class="route-map" :units="units" :names="names" :selected="index" @choose="selected = $event" />
      <JourneyBoard :unit="units[index]" :number="index + 1" :place="names[index]" />
    </div>
    <div v-else class="catalog">
      <section v-for="(group, i) in theme.sidebar" :key="group.text">
        <h3>{{ i ? '0' + i + '　' : '' }}{{ group.text }}</h3>
        <a v-for="item in group.items" :key="item.link" :href="withBase(item.link)">{{ item.text }}</a>
      </section>
    </div>
  </main>
</template>

<style scoped>
.cj-home { width: min(1120px, 92%); margin: 32px auto 52px; }
.welcome { position: relative; overflow: hidden; isolation: isolate; border-radius: 26px; background: #fcf0d7; border: 1px solid var(--vp-c-divider); }
.landscape { position: absolute; inset: 0 0 0 auto; width: 56%; z-index: -1; background: var(--cj-hills) center 58% / cover; image-rendering: pixelated; mask-image: linear-gradient(90deg, transparent, black 42%); }
.dark .welcome { background: #28262c; }
.intro { padding: clamp(30px, 5vw, 68px); width: 61%; }
.overline, small { color: var(--vp-c-brand-1); font-size: 13px; font-weight: 650; letter-spacing: .07em; }
h1 { font: 750 clamp(30px, 4.2vw, 54px)/1.3 'Songti SC', 'Noto Serif CJK SC', serif; margin: 15px 0; }
em { font-style: normal; color: var(--vp-c-brand-1); }
p { color: var(--vp-c-text-2); font-size: 17px; line-height: 1.85; }
.actions, .map-title { display: flex; align-items: center; }
.actions { gap: 24px; margin-top: 26px; font-size: 15px; font-weight: 600; }
.actions .primary { background: var(--cj-button); color: white; border-radius: 13px; padding: 13px 22px; box-shadow: 0 4px 0 #943a17; }
.actions .primary:hover { background: #aa4016; }
.actions span { margin-left: 8px; }
.last { margin-top: 22px; color: var(--vp-c-text-2); font-size: 13px; }
.map-title { margin: 38px 0 22px; justify-content: space-between; }
h2 { font-size: 24px; font-weight: 700; }
h2 small { margin-left: 10px; color: var(--vp-c-text-2); font-weight: 400; letter-spacing: 0; }
.cj-tabs { width: 136px; }
.itinerary { display: grid; grid-template-columns: 1.7fr 1fr; gap: 42px; align-items: center; }
h3 { font-size: 20px; font-weight: 650; margin: 6px 0 16px; line-height: 1.5; }
.catalog a { display: block; padding: 10px 0; border-top: 1px solid var(--vp-c-divider); font-size: 15px; }
.catalog { display: grid; grid-template-columns: repeat(auto-fit, minmax(min(300px, 100%), 1fr)); gap: 24px; }
a:hover { color: var(--vp-c-brand-1); }
/* 任务单的行数会变，切换单元时地图上的站点留在原位。 */
@media (min-width: 921px) {
  .route-map { align-self: start; margin-top: 64px; }
}
@media (max-width: 920px) {
  .itinerary { grid-template-columns: 1fr; gap: 12px; }
  .intro { width: 67%; padding: 34px; }
  .landscape { width: 48%; }
}
@media (max-width: 680px) {
  .cj-home { margin-top: 16px; }
  .intro { width: 100%; padding: 24px 21px 178px; }
  .landscape { inset: auto 0 0; width: 100%; height: 192px; background-position: center 66%; mask-image: linear-gradient(transparent,black 34%); }
  .actions { gap: 14px; margin-top: 18px; font-size: 14px; }
  .actions .primary { padding: 10px 14px; }
  h1 { font-size: clamp(24px, 7.5vw, 36px); }
  h2 { font-size: 21px; }
  h2 small { display: block; margin: 6px 0 0; }
  p { font-size: 15px; }
}
</style>
