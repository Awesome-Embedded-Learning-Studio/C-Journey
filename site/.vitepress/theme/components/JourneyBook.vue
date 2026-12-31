<script setup lang="ts">
import { computed, onMounted, ref, watch } from 'vue'
import { useData } from 'vitepress'
import JourneyScene from './JourneyScene.vue'

const { frontmatter, hash } = useData()
const pages = computed<{ title: string, continued: boolean, unit?: number }[]>(() => frontmatter.value.bookPages)
const current = ref(0)
const previous = ref<number>()
const book = ref<HTMLElement>()
const ready = ref(false)
const format = (n: number) => String(n + 1).padStart(2, '0')
const last = computed(() => pages.value.length - 1)
const forward = computed(() => previous.value !== undefined && current.value > previous.value)

function turn(to: number) {
  if (to === current.value || to < 0 || to > last.value) return
  previous.value = matchMedia('(prefers-reduced-motion: reduce)').matches ? undefined : current.value
  current.value = to
}
function key(event: KeyboardEvent) {
  if (event.target instanceof HTMLSelectElement || event.altKey || event.ctrlKey || event.metaKey) return
  if (event.key !== 'ArrowLeft' && event.key !== 'ArrowRight') return
  event.preventDefault()
  turn(current.value + (event.key === 'ArrowRight' ? 1 : -1))
}
let start: Touch | undefined
function swipe(event: TouchEvent) {
  if (!start || !event.changedTouches.length) return
  const end = event.changedTouches[0]
  const dx = end.clientX - start.clientX
  if (Math.abs(dx) > Math.max(48, Math.abs(end.clientY - start.clientY) * 1.5)) {
    turn(current.value + (dx < 0 ? 1 : -1))
  }
  start = undefined
}

// 从搜索结果或原有的标题链接进来时，先摊开链接所在的那一页。
function followHeading() {
  if (!hash.value || !book.value) return
  let id: string
  try { id = decodeURIComponent(hash.value.slice(1)) } catch { return }
  const article = document.getElementById(id)?.closest<HTMLElement>('[data-page]')
  if (article && book.value.contains(article)) {
    previous.value = undefined
    current.value = Number(article.dataset.page)
  }
}
onMounted(() => { ready.value = true; followHeading() })
watch(hash, followHeading)
</script>

<template>
  <section ref="book" class="guide" :class="{ ready }" aria-label="旅途手记" @keydown="key">
    <div class="binding" tabindex="0" aria-label="用左右方向键翻页" :class="{ forward, backward: previous !== undefined && !forward }"
      @touchstart.passive="start = $event.touches.length === 1 ? $event.touches[0] : undefined"
      @touchend.passive="swipe" @touchcancel="start = undefined">
      <div v-for="(page, i) in pages" :key="i" class="spread" :class="{ current: i === current, previous: i === previous }"
        :inert="ready && i !== current">
        <div class="plate paper" aria-hidden="true">
          <div class="imprint">C · JOURNEY</div>
          <div class="etching">
            <JourneyScene v-if="page.unit" :unit="page.unit" />
            <img v-else-if="i > 0 && i < last" src="../art/desk.png" alt="" />
            <div v-else class="mountain" />
          </div>
          <div class="book-title">旅途手记</div>
          <svg viewBox="0 0 180 22" fill="none" stroke="currentColor">
            <path d="M0 11h75l6-6 9 12 9-12 6 6h75M77 12l4 5 9-12 9 12 4-5"/>
          </svg>
        </div>
        <article class="leaf paper" :data-page="i" @animationend.self="previous = undefined">
          <div class="running">C-Journey <span>旅途手记</span></div>
          <div v-if="page.continued" class="continued">{{ page.title }}<small>（续）</small></div>
          <slot :name="'page' + i" />
          <div v-if="!page.unit" class="ornament" aria-hidden="true">
            <svg viewBox="0 0 210 54" fill="none" stroke="currentColor" stroke-width="1.25" stroke-linejoin="round">
              <path d="M1 45h208m-183 4h48m48 0h56m-144-4 28-24 11 7 24-24 23 25 13-11 31 27M72 28l-16 17m45-7 19-9m-37-10 10-5 3 5 4-4 11 5m-58 9 9-2 2 3 5-4m51 3 14-3 8 3 3-1m-60 17 11-14m-5 14 8-10m-1 10 4-6"/>
              <circle cx="119" cy="12" r="7"/>
              <path d="M12 19h24l7 3h10m99-11h21m-9 4h28m-53-9h11M36 45v-6h-8l5-7h-2l5-10 5 10h-2l5 7h-8m137 6v-7h-10l6-9h-3l7-13 7 13h-3l6 9h-10m16 7v-4h-5l5-10 5 10h-5"/>
            </svg>
          </div>
          <div class="folio" aria-hidden="true">—　{{ format(i) }}　—</div>
        </article>
      </div>
      <template v-if="ready">
        <button v-for="step in [-1, 1]" :key="step" type="button"
          class="corner" :class="step < 0 ? 'left' : 'right'"
          :disabled="step < 0 ? current === 0 : current === last"
          :aria-label="step < 0 ? '翻到上一页' : '翻到下一页'"
          @click="turn(current + step)">
          <svg viewBox="0 0 80 80" aria-hidden="true">
            <defs>
              <linearGradient :id="'curl' + step" x1="15%" y1="10%" x2="76%" y2="83%">
                <stop stop-color="var(--fold-shade)" />
                <stop offset=".39" stop-color="var(--fold-light)" />
                <stop offset=".62" stop-color="var(--edge)" />
                <stop offset=".82" stop-color="var(--fold-shade)" />
              </linearGradient>
            </defs>
            <!-- 下层书页、纸背的投影和微微卷起的纸尖。 -->
            <path d="M7 80 Q47 58 80 9 V76 Q80 80 76 80Z" fill="var(--edge)" />
            <path d="M7 80 Q47 58 80 9 Q58 36 21 23 Q29 60 7 80Z" fill="#321604" class="shadow" />
            <path d="M7 80 Q30 62 23 24 Q56 32 80 9 Q51 58 7 80Z" :fill="`url(#curl${step})`" />
            <path d="M7 80 Q30 62 23 24 Q56 32 80 9" fill="none" stroke="var(--fold-light)" stroke-width="1.2" />
          </svg>
        </button>
      </template>
    </div>
    <nav v-if="ready" aria-label="手记翻页">
      <button :disabled="!current" @click="turn(current - 1)">← 上一页</button>
      <label>
        <span aria-live="polite">{{ format(current) }} / {{ pages.length }}</span> ▾
        <select :value="current" aria-label="跳到指定页" @change="turn(Number(($event.target as HTMLSelectElement).value))">
          <option v-for="(page, i) in pages" :key="i" :value="i">{{ format(i) }}　{{ page.title }}{{ page.continued ? '（续）' : '' }}</option>
        </select>
      </label>
      <button :disabled="current === last" @click="turn(current + 1)">下一页 →</button>
    </nav>
  </section>
</template>

<style scoped>
.guide {
  --sheet: #fbefd1; --edge: #e7cc99; --ink: #402e22; --muted: #815c39; --link: #943817;
  --rule: #a77a4666; --duration: 420ms;
  width: min(1040px, 91%); margin: 68px auto 70px;
}
.dark .guide { --sheet: #514130; --edge: #35281e; --ink: #faebcc; --muted: #dabc89; --link: #ffbc83; --rule: #deb37765; }
.binding {
  --fold-light: #fff9e2; --fold-shade: #b49161;
  position: relative; display: grid; grid-template-columns: 1fr 1fr; isolation: isolate;
  background: linear-gradient(90deg, #82482f, #583026 49%, #3c2219 50%, #673927 52%, #834930);
  padding: 10px 14px 18px; border: 1px solid #5b3325; border-radius: 12px;
  box-shadow: inset 0 2px 2px #fac99388, 0 4px 0 #47271b, 0 12px 16px -6px #4e2b1866, 0 22px 38px -20px #32190855;
  color: var(--ink); font-family: 'Songti SC','STSong','Noto Serif CJK SC',serif;
  touch-action: pan-y pinch-zoom; perspective: 1600px;
}
.dark .binding { --fold-light: #957957; --fold-shade: #291c13; }
.corner {
  position: absolute; bottom: 18px; width: 70px; height: 70px; z-index: 2;
  cursor: pointer; border-radius: 5px;
}
.corner.right { right: 14px; }
.corner.left { left: 14px; transform: scaleX(-1); }
.corner svg { display: block; width: 100%; transform-origin: bottom right; }
.corner .shadow { filter: blur(4px); opacity: .52; }
.corner:disabled { display: none; }
:is(.forward,.backward) .corner { opacity: 0; pointer-events: none; }
@media (hover: hover) and (prefers-reduced-motion: no-preference) {
  .corner svg { transition: transform 150ms steps(3); }
  .corner:hover svg, .corner:focus-visible svg { transform: scale(1.24); }
}
.binding::before {
  content: ''; position: absolute; inset: 12px 10px 8px; border-radius: 5px;
  background: repeating-linear-gradient(#dcc497 0 1px,#95734a 1px 2px,#efdab5 2px 3px);
  box-shadow: inset 0 0 8px #4d2a15aa;
}
.spread { display: contents; }
.paper {
  position: relative; grid-row: 1; min-width: 0; padding: 36px clamp(32px, 4vw, 58px) 60px;
  background: var(--crease), url('../art/paper.svg'), radial-gradient(ellipse at 48% 46%, var(--sheet) 50%, var(--edge));
  background-blend-mode: normal, soft-light, normal;
  box-shadow: inset 0 0 15px #78401729, 0 1px 2px #57341a66;
  backface-visibility: hidden; overflow-wrap: anywhere;
}
.ready .spread:not(.current,.previous) .paper { visibility: hidden; }
.plate {
  --crease: linear-gradient(90deg, transparent 85%,#733a0c11 93%,#5829095e 99%,#3219048c);
  grid-column: 1; transform-origin: right center; border-radius: 6px 24px 16px 4px / 5px 8px 6px 4px;
  display: flex; flex-direction: column; align-items: center; justify-content: center;
  color: var(--muted); text-align: center;
}
.plate::before { content: ''; position: absolute; inset: 20px 34px 20px 22px; border: 3px double var(--rule); }
.imprint { font: 600 13px Georgia,serif; letter-spacing: .36em; }
.etching { width: 84%; margin: 24px 0; filter: sepia(.64) saturate(.85); mix-blend-mode: multiply; transform: rotate(-2deg); }
.etching > * { width: 100%; height: 172px; object-fit: contain; image-rendering: pixelated; }
.dark .etching { mix-blend-mode: normal; opacity: .85; filter: sepia(.34); }
.mountain { background: var(--cj-hills) center 65% / cover; mask-image: radial-gradient(ellipse,black 45%,transparent 71%); }
.book-title { font-weight: bold; font-size: 32px; line-height: 1.6; letter-spacing: .25em; padding-left: .25em; color: var(--ink); }
.plate > svg { width: 45%; margin-top: 13px; }
.leaf {
  --crease: linear-gradient(90deg,#45210a77,#69310023 4%,transparent 13%,transparent 97%, #7f410c19);
  grid-column: 2; transform-origin: left center; border-radius: 24px 5px 4px 14px / 8px 6px 4px 6px;
  font-size: 17px; line-height: 2; min-height: 440px;
}
.leaf .ornament { margin-top: 36px; color: var(--muted); opacity: .68; }
.ornament svg { width: 48%; margin: auto; }
.dark .paper { background-image: var(--crease), linear-gradient(#48362780,#48362780), url('../art/paper.svg'), radial-gradient(ellipse, var(--sheet), var(--edge)); background-blend-mode: normal, normal, soft-light, normal; }
.leaf::after { content: ''; position: absolute; top: -4px; right: 10%; width: 22px; height: 46px; background: linear-gradient(90deg,#852f20,#af4830 50%,#7d2717); clip-path: polygon(0 0,100% 0,100% 100%,50% 80%,0 100%); }
.running { display: flex; gap: 14px; font-size: 13px; letter-spacing: .08em; border-bottom: 1px solid var(--rule); color: var(--muted); }
.leaf :deep(h2), .continued { margin: 26px 0 16px; font-size: clamp(20px,2vw,25px); line-height: 1.5; font-weight: 700; }
.continued small { color: var(--muted); font-size: .65em; }
.leaf :deep(a) { color: var(--link); text-decoration: underline; text-underline-offset: .22em; text-decoration-color: var(--rule); }
.leaf :deep(a:hover) { text-decoration-color: currentColor; }
.leaf :deep(ul) { margin-top: 12px; font-size: .93em; line-height: 1.85; }
.leaf :deep(code) { font-size: .88em; }
.folio { position: absolute; bottom: 18px; left: 0; width: 100%; color: var(--muted); text-align: center; font: italic 14px Georgia,serif; }
nav { display: flex; justify-content: center; align-items: center; gap: clamp(8px,4vw,44px); margin-top: 28px; font-size: 14px; }
nav button, label { padding: 9px 14px; border-radius: 9px; font-weight: 600; color: var(--vp-c-brand-1); }
nav button:hover:not(:disabled), label:hover { background: var(--vp-c-brand-soft); }
nav button:disabled { opacity: .4; cursor: default; }
label { position: relative; color: var(--vp-c-text-2); font-variant-numeric: tabular-nums; }
label:focus-within, .binding:focus-visible { outline: 2px solid var(--vp-c-brand-1); outline-offset: 5px; }
select { position: absolute; inset: 0; width: 100%; opacity: 0; cursor: pointer; }

/* 两个纸面绕同一道书脊翻转。五次跳变，过中点时从正面换到背面。 */
.forward .previous .leaf, .backward .current .leaf { z-index: 3; animation: recto var(--duration) steps(5,end) both; }
.forward .current .plate, .backward .previous .plate { z-index: 3; animation: verso var(--duration) steps(5,end) both; }
.backward .spread .paper { animation-direction: reverse; }
@keyframes recto { from { transform: rotateY(0); } to { transform: rotateY(-180deg); filter: brightness(.68); } }
@keyframes verso { from { transform: rotateY(180deg); filter: brightness(.68); } to { transform: rotateY(0); } }
@media (max-width: 800px) {
  .guide { margin: 42px auto 54px; }
  .binding { grid-template-columns: 100%; padding: 7px 9px 14px 12px; overflow: hidden; }
  .corner { width: 49px; height: 49px; bottom: 14px; }
  .corner.right { right: 9px; }
  .corner.left { left: 12px; }
  .plate { display: none; }
  .leaf { grid-column: 1; font-size: 16px; line-height: 1.83; min-height: 370px; padding: 25px 7% 48px 9%; }
  .leaf::after { width: 17px; height: 36px; }
  .leaf :deep(h2), .continued { margin: 18px 0 12px; }
  nav button, label { padding: 9px 8px; }
  .forward .previous .leaf, .backward .current .leaf { animation-name: single; }
  @keyframes single { from { transform: rotateY(0); } to { transform: rotateY(-95deg); filter: brightness(.6); } }
}
@media print {
  .guide .binding { display: block; padding: 0; background: none; box-shadow: none; border: none; }
  .guide .binding .spread .leaf { visibility: visible !important; min-height: auto; padding: 12px; }
  .plate, nav, .folio, .running, .leaf::after, .corner { display: none; }
}
.guide:not(.ready) .binding { display: block; }
.guide:not(.ready) .plate { display: none; }
.guide:not(.ready) .leaf { min-height: 0; }
</style>
