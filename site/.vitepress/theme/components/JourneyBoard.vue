<script setup lang="ts">
import { computed, onMounted, ref } from 'vue'
import { withBase } from 'vitepress'

const props = defineProps<{
  unit: { text: string, items: { text: string, link: string }[] }
  number: number
  place: string
}>()

// 只有读者主动打勾才算完成，翻到章节或添加书签都不改变这里的进度。
const storageKey = 'cj-completed-chapters'
const checked = ref(new Set<string>())
const done = computed(() => props.unit.items.filter(item => checked.value.has(item.link)).length)
onMounted(() => {
  try {
    const saved = JSON.parse(localStorage.getItem(storageKey) || '[]')
    if (Array.isArray(saved)) checked.value = new Set(saved.filter(link => typeof link === 'string'))
  } catch { /* 禁用本地存储时仍可在当前页面勾选 */ }
})
function toggle(link: string) {
  if (checked.value.has(link)) checked.value.delete(link)
  else checked.value.add(link)
  try { localStorage.setItem(storageKey, JSON.stringify([...checked.value])) } catch { /* 仅保留本次进度 */ }
}
</script>

<template>
  <section class="stops" aria-label="单元任务板">
    <div class="board">
      <div class="clip" aria-hidden="true"><i /></div>
      <div class="sheet">
        <header aria-live="polite">
          <div class="location">单元 {{ number }}　/　{{ place }}</div>
          <h3>{{ unit.text }}</h3>
          <div class="stamp" :class="{ complete: done === unit.items.length }">
            <svg viewBox="0 0 52 24" fill="none" stroke="currentColor" stroke-width="1.6" aria-hidden="true">
              <circle cx="36" cy="7" r="4"/>
              <path d="M2 21 12 10l5 5L26 3l11 14 5-5 8 9H2Zm18-10 5 1 2-3 5 3M12 21l6-7"/>
            </svg>
            <span><span class="visually-hidden">已完成</span>{{ done }} / {{ unit.items.length }}</span>
          </div>
        </header>
        <ul>
          <li v-for="item in unit.items" :key="item.link" :class="{ done: checked.has(item.link) }">
            <label>
              <input type="checkbox" :checked="checked.has(item.link)" :aria-label="`完成${item.text}`" @change="toggle(item.link)" />
              <svg viewBox="0 0 24 24" aria-hidden="true"><path d="m3 12 6 7Q16 8 23 3" /></svg>
            </label>
            <a :href="withBase(item.link)">{{ item.text }}</a>
          </li>
        </ul>
      </div>
    </div>
  </section>
</template>

<style scoped>
.stops {
  --paper: #fbefd0;
  --edge: #dfc392;
  --ink: #422e20;
  --rust: #984122;
  --green: #38613e;
  width: min(100%, 412px);
  min-width: 0;
  justify-self: center;
  padding: 53px 27px 45px 12px;
}
.dark .stops {
  --paper: #e5d2a9;
  --edge: #b79569;
  --ink: #362719;
  --rust: #843520;
  --green: #2a573a;
}
.board {
  position: relative;
  transform: rotate(5deg);
  padding: 20px 14px 16px;
  border: 1px solid #68361e;
  border-radius: 12px;
  background: url('../art/paper.svg'), repeating-linear-gradient(93deg, #6939162b 0 1px, transparent 2px 7px, #ffdfaa26 8px 10px, transparent 11px 15px), linear-gradient(120deg,#985733,#c4844d 40%,#91532c);
  background-blend-mode: soft-light, normal, normal;
  box-shadow: inset 0 2px 2px #ffdc9c8a, inset 0 0 8px #663418aa, 0 4px #5c321e, 4px 10px 10px #35180529, 8px 16px 28px #35180524;
}
.clip {
  position: absolute;
  z-index: 1;
  top: -6px;
  left: 50%;
  transform: translateX(-50%);
  width: 36%;
  height: 42px;
  border-radius: 8px 8px 5px 5px;
  border: 1px solid #65431e;
  background: linear-gradient(#e2c58e, #967043 25%, #f5d79d 31%, #ad8250 84%, #85643e 87%, #e1be82);
  box-shadow: 0 3px 4px #4e2a126e, inset 0 1px #fff1c9;
}
.clip::before, .clip::after { content: ''; position: absolute; width: 6px; height: 6px; top: 18px; border-radius: 50%; background: #654830; box-shadow: 0 1px #efd49f; }
.clip::before { left: 9%; }
.clip::after { right: 9%; }
.clip i { position: absolute; top: -11px; left: 50%; width: 29px; height: 28px; border: 1px solid #795431; border-radius: 50%; transform: translateX(-50%); background: radial-gradient(circle, #573923 0 20%, #ffe2ab 23%, #bd985e 31%, #eac889 60%, #987044); }
.sheet {
  position: relative;
  padding: 31px 19px 24px;
  color: var(--ink);
  background: url('../art/paper.svg'), radial-gradient(ellipse at 50% 36%,var(--paper) 55%,var(--edge));
  background-blend-mode: soft-light;
  box-shadow: 1px 2px 0 #b28f5d, -2px 4px 0 var(--edge), -2px 6px 5px #45230c70;
}
header { position: relative; padding-right: 56px; padding-bottom: 12px; border-bottom: 3px double #92522a73; }
.location { font-size: 13px; letter-spacing: .06em; font-weight: 650; color: var(--rust); }
h3 { margin-top: 5px; font: 700 20px/1.45 'Songti SC', 'Noto Serif CJK SC', serif; }
.stamp { position: absolute; right: -3px; top: -5px; display: grid; justify-items: center; align-content: center; width: 56px; height: 56px; border: 3px double currentColor; border-radius: 50%; color: var(--rust); opacity: .87; transform: rotate(-26deg); font: bold 12px/1.2 Georgia,serif; }
.stamp svg { width: 37px; margin-bottom: 2px; }
.stamp.complete { color: var(--green); }
li { display: flex; align-items: center; border-bottom: 1px dashed #88633761; }
li a { flex: 1; padding: 10px 0; font-size: 15px; line-height: 1.55; }
li a:hover { color: var(--rust); text-decoration: underline; text-underline-offset: 4px; }
li.done a { color: var(--green); }
label { position: relative; display: grid; place-items: center; cursor: pointer; width: 36px; height: 40px; margin-left: -9px; }
input { width: 17px; height: 17px; appearance: none; border: 1.5px solid #7d613e; border-radius: 3px; cursor: pointer; }
input:focus-visible { outline: 2px solid var(--rust); outline-offset: 4px; }
label svg { position: absolute; width: 24px; height: 24px; left: 8px; top: 5px; fill: none; stroke: var(--green); stroke-width: 3; stroke-linecap: round; stroke-linejoin: round; opacity: 0; pointer-events: none; }
input:checked + svg { opacity: 1; }
@media (min-width: 921px) and (max-width: 1090px) {
  .stops { padding-inline: 6px 14px; }
  .sheet { padding-inline: 12px; }
  h3 { font-size: 18px; }
}
@media (max-width: 600px) {
  .stops { padding: 38px 14px 24px; }
  .sheet { padding-inline: 14px; }
  h3 { font-size: 18px; }
  li a { font-size: 14px; }
}
</style>
