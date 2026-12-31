<script setup lang="ts">
import { computed, nextTick, onBeforeUnmount, onMounted, ref } from 'vue'

/**
 * 终端回放卡片。脚本约定(与 terminal-plugin.ts 一致):
 *   以 `$ ` 开头的行是命令,其后到下一条命令之前的非空行都是这条命令的输出。
 * 空行只是分隔,不进脚本。
 */
type Step = { cmd: string; out: string[] }

// 注意:本组件由 terminal-client.ts 用独立的 createApp 挂载,不在 VitePress 的应用树里,
// 不能用 useData()(会抛 "vitepress data not properly injected"),语言由挂载方传进来。
const props = withDefaults(defineProps<{
  script: string
  title?: string
  en?: boolean
}>(), { title: '', en: false })

const isEn = computed(() => props.en)

const TYPE_MS = 38
const OUT_LINE_MS = 70
const STEP_GAP_MS = 450
const LONG_SCRIPT_LINES = 60

const steps = computed<Step[]>(() => {
  const list: Step[] = []
  let cur: Step | null = null
  let continuing = false // 上一行命令以反斜杠结尾,当前行是它的续行
  for (const raw of props.script.split('\n')) {
    const line = raw.replace(/\s+$/, '')
    if (!line.trim()) continue
    if (/^\$\s?/.test(line)) {
      const cmd = line.replace(/^\$\s?/, '')
      continuing = /\\$/.test(cmd)
      cur = { cmd, out: [] }
      list.push(cur)
    } else if (continuing && cur) {
      cur.cmd += ` \n  ${line.trim()}`
      continuing = /\\$/.test(line)
    } else {
      if (!cur) {
        cur = { cmd: '', out: [] }
        list.push(cur)
      }
      cur.out.push(line)
    }
  }
  return list
})

const commandsOnly = computed(() => steps.value.map((s) => s.cmd).filter(Boolean).join('\n'))

const prefersReducedMotion = () => matchMedia('(prefers-reduced-motion: reduce)').matches
const lines = steps.value.reduce((n, st) => n + Number(!!st.cmd) + st.out.length, 0)
const canAnimate = () => lines <= LONG_SCRIPT_LINES && !prefersReducedMotion()
const autoplay = typeof IntersectionObserver !== 'undefined' && canAnimate()
const shown = ref<Step[]>(autoplay ? [] : steps.value.slice())
const typingCmd = ref('')
const typingOut = ref<string[]>([])

const playing = ref(false)
const done = ref(!autoplay)
const copied = ref(false)
const copiedIdx = ref(-1)
const bodyRef = ref<HTMLElement | null>(null)

let cancelled = false
let timer: number | undefined
const sleep = (ms: number) => new Promise<void>((resolve) => {
  timer = window.setTimeout(resolve, ms)
})

// 划过终端不算看过。首次停留时才开始，途中离开则下次从头放。
let observer: IntersectionObserver | undefined
let delay: number | undefined
let inView = false
function stopAuto() {
  window.clearTimeout(delay)
  observer?.disconnect()
  observer = undefined
  document.removeEventListener('visibilitychange', syncVisibility)
}

function syncVisibility() {
  window.clearTimeout(delay)
  if (!observer) return
  if (inView && !document.hidden) {
    if (!playing.value) delay = window.setTimeout(playAll, 260)
  } else if (playing.value) {
    cancelled = true
    window.clearTimeout(timer)
    playing.value = false
    shown.value = []
    typingCmd.value = ''
    typingOut.value = []
  }
}

onMounted(() => {
  if (!autoplay || !bodyRef.value) return
  observer = new IntersectionObserver(entries => {
    const entry = entries[entries.length - 1]
    inView = entry.isIntersecting && entry.intersectionRatio >= .35
    syncVisibility()
  }, { threshold: .35, rootMargin: '-90px 0px -24px' })
  observer.observe(bodyRef.value)
  document.addEventListener('visibilitychange', syncVisibility)
})

function scrollToEnd() {
  nextTick(() => {
    const el = bodyRef.value
    if (el) el.scrollTop = el.scrollHeight
  })
}

/** 放一条命令:逐字打字,再逐行出输出,收进已显示记录。 */
async function playStep(i: number) {
  const step = steps.value[i]
  for (let c = 1; c <= step.cmd.length; c++) {
    if (cancelled) return
    typingCmd.value = step.cmd.slice(0, c)
    scrollToEnd()
    await sleep(TYPE_MS)
  }
  await sleep(120)
  for (let l = 1; l <= step.out.length; l++) {
    if (cancelled) return
    typingOut.value = step.out.slice(0, l)
    scrollToEnd()
    await sleep(OUT_LINE_MS)
  }
  shown.value = [...shown.value, { cmd: step.cmd, out: step.out.slice() }]
  typingCmd.value = ''
  typingOut.value = []
  scrollToEnd()
}

function finishAll() {
  stopAuto()
  shown.value = steps.value.slice()
  typingCmd.value = ''
  typingOut.value = []
  playing.value = false
  done.value = true
  scrollToEnd()
}

/** 从头完整回放;输出很长的会话(编译器警告、测试报告)逐行放要十几秒,直接整段显示。 */
async function playAll() {
  cancelled = false
  playing.value = true
  done.value = false
  shown.value = []
  typingCmd.value = ''
  typingOut.value = []
  if (!canAnimate()) {
    finishAll()
    return
  }
  for (let i = 0; i < steps.value.length; i++) {
    if (cancelled) return
    await playStep(i)
    if (cancelled) return
    if (i < steps.value.length - 1) await sleep(STEP_GAP_MS)
  }
  if (cancelled) return
  playing.value = false
  done.value = true
  stopAuto()
}

/** 手动单步:每次点一下放一条命令及其输出;放完了再点会从头再来一步。 */
async function stepOnce() {
  if (playing.value) return
  stopAuto()
  cancelled = false
  playing.value = true
  done.value = false
  if (shown.value.length >= steps.value.length) {
    shown.value = []
    scrollToEnd()
  }
  const i = shown.value.length
  if (prefersReducedMotion()) {
    shown.value = [...shown.value, { cmd: steps.value[i].cmd, out: steps.value[i].out.slice() }]
  } else {
    await playStep(i)
    if (cancelled) return
  }
  playing.value = false
  done.value = shown.value.length >= steps.value.length
}

/** 跳过动画,直接显示完整记录。 */
function skip() {
  cancelled = true
  window.clearTimeout(timer)
  finishAll()
}

async function copyCommands() {
  try {
    await navigator.clipboard.writeText(commandsOnly.value)
    copied.value = true
    window.setTimeout(() => { copied.value = false }, 1500)
  } catch { /* 剪贴板不可用时静默 */ }
}

/** 复制单条命令。 */
async function copyCommand(i: number) {
  const cmd = shown.value[i]?.cmd
  if (!cmd) return
  try {
    await navigator.clipboard.writeText(cmd)
    copiedIdx.value = i
    window.setTimeout(() => { if (copiedIdx.value === i) copiedIdx.value = -1 }, 1500)
  } catch { /* 剪贴板不可用时静默 */ }
}

onBeforeUnmount(() => {
  stopAuto()
  cancelled = true
  window.clearTimeout(timer)
})
</script>

<template>
  <div class="term" :class="{ 'term--playing': playing }">
    <div class="term-bar">
      <span class="term-dots" aria-hidden="true"><i /><i /><i /></span>
      <span class="term-title">{{ title || (isEn ? 'bash' : '终端') }}</span>
      <span v-if="!done" class="term-progress">{{ shown.length }}/{{ steps.length }}</span>
      <span class="term-actions">
        <button
          v-if="playing"
          type="button"
          class="term-btn"
          :title="isEn ? 'Skip animation' : '跳过动画'"
          @click="skip"
        >
          {{ isEn ? 'Skip' : '跳过' }}
        </button>
        <template v-else>
          <button
            type="button"
            class="term-btn"
            :title="isEn ? 'Next command' : '单步:放下一条命令'"
            @click="stepOnce"
          >
            {{ isEn ? 'Step' : '单步' }}
          </button>
          <button
            v-if="!done"
            type="button"
            class="term-btn"
            :title="isEn ? 'Show all' : '显示完整记录'"
            @click="finishAll"
          >
            {{ isEn ? 'All' : '全部' }}
          </button>
          <button
            type="button"
            class="term-btn"
            :title="isEn ? 'Replay from start' : '重播:回到开头重新回放'"
            @click="stopAuto(); playAll()"
          >
            ↻ {{ isEn ? 'Replay' : '重播' }}
          </button>
          <button
            type="button"
            class="term-btn"
            :title="isEn ? 'Copy commands' : '复制命令'"
            @click="copyCommands"
          >
            {{ copied ? (isEn ? 'Copied' : '已复制') : (isEn ? 'Copy' : '复制命令') }}
          </button>
        </template>
      </span>
    </div>
    <div ref="bodyRef" class="term-body" :aria-busy="playing" :style="{ '--rows': lines + 1 }">
      <template v-for="(step, i) in shown" :key="i">
        <div v-if="step.cmd" class="term-line term-cmdline">
          <span class="term-prompt">$</span><span class="term-cmd">{{ step.cmd }}</span>
          <button
            type="button"
            class="term-linecopy"
            :title="isEn ? 'Copy this command' : '复制这条命令'"
            :aria-label="isEn ? 'Copy this command' : '复制这条命令'"
            @click="copyCommand(i)"
          >
            {{ copiedIdx === i ? '✓' : '⧉' }}
          </button>
        </div>
        <div v-for="(line, j) in step.out" :key="`${i}-${j}`" class="term-line term-out">{{ line }}</div>
      </template>
      <div v-if="typingCmd" class="term-line">
        <span class="term-prompt">$</span><span class="term-cmd">{{ typingCmd }}</span><span class="term-caret" />
      </div>
      <div v-for="(line, j) in typingOut" :key="`t-${j}`" class="term-line term-out">{{ line }}</div>
      <div v-if="!playing" class="term-line">
        <span class="term-prompt">$</span><span class="term-caret" />
      </div>
    </div>
    <pre v-if="!done" class="term-print">{{ script }}</pre>
  </div>
</template>

<style scoped>
.term {
  margin: 16px 0;
  border: 1px solid #3a4150;
  border-radius: 12px;
  background: #292627;
  color: #e6e6e6;
  overflow: hidden;
  font-family: var(--vp-font-family-mono);
  font-size: 0.875rem;
  line-height: 1.6;
  color-scheme: dark; /* 夜间模式下滚动条也按深色渲染 */
}
.term-bar {
  display: flex;
  align-items: center;
  gap: 10px;
  padding: 6px 10px 6px 12px;
  background: #373232;
  border-bottom: 1px solid rgba(255, 255, 255, 0.06);
  user-select: none;
}
.term-dots { display: inline-flex; gap: 6px; }
.term-dots i {
  width: 11px; height: 11px; border-radius: 50%;
  background: #ff5f57;
}
.term-dots i:nth-child(2) { background: #febc2e; }
.term-dots i:nth-child(3) { background: #28c840; }
.term-title {
  flex: 1;
  font-size: 0.75rem;
  color: #aab2c0;
  white-space: nowrap;
  overflow: hidden;
  text-overflow: ellipsis;
}
.term-progress {
  font-size: 0.72rem;
  color: #8a93a4;
  font-variant-numeric: tabular-nums;
  white-space: nowrap;
}
.term-actions { display: inline-flex; gap: 6px; }
.term-btn {
  font: inherit;
  font-size: 0.72rem;
  line-height: 1;
  padding: 5px 8px;
  border-radius: 6px;
  border: 1px solid rgba(255, 255, 255, 0.12);
  background: rgba(255, 255, 255, 0.04);
  color: #cdd3de;
  cursor: pointer;
  white-space: nowrap;
}
.term-btn:hover { background: rgba(255, 255, 255, 0.1); color: #fff; }
.term-btn:focus-visible { outline: 2px solid #7ee787; outline-offset: 1px; }
.term-body {
  /* 预留完整输出的高度，避免打字时后续气泡和滚动位置不断移动。 */
  min-height: min(420px, calc(var(--rows) * 1.6em + 24px));
  padding: 12px 14px;
  max-height: 420px;
  overflow: auto;
  white-space: pre;
  tab-size: 4;
}
.term-line { min-height: 1.6em; }
.term-print { display: none; }
@media print {
  .term-body:has(+ .term-print), .term-actions { display: none; }
  .term-print { display: block; white-space: pre-wrap; }
}
.term-prompt { color: #7ee787; margin-right: 0.5em; user-select: none; }
.term-cmdline { position: relative; width: max-content; min-width: 100%; padding-right: 2.1em; }
/* 命令与输出区分:命令亮暖色、带提示符,输出冷灰并缩进一层 */
.term-cmdline .term-cmd { color: #ffe8b0; font-weight: 500; }
.term-out { color: #b6c2cf; padding-left: 1.1em; }
.term-linecopy {
  position: absolute;
  right: 0;
  top: 50%;
  transform: translateY(-50%);
  font: inherit;
  font-size: 0.72rem;
  line-height: 1;
  padding: 3px 5px;
  border-radius: 5px;
  border: 1px solid transparent;
  background: transparent;
  color: #6b7686;
  cursor: pointer;
  opacity: 0;
  transition: opacity 0.15s ease, color 0.15s ease;
}
.term-cmdline:hover .term-linecopy,
.term-cmdline:focus-within .term-linecopy,
.term-linecopy:focus-visible { opacity: 1; }
.term-linecopy:hover { color: #e6e6e6; background: rgba(255, 255, 255, 0.08); }
.term-linecopy:focus-visible { outline: 2px solid #7ee787; }
@media (hover: none) {
  .term-linecopy { opacity: 1; } /* 触屏没有 hover,复制按钮常显 */
}
.term-caret {
  display: inline-block;
  width: 0.55em;
  height: 1.1em;
  margin-left: 1px;
  vertical-align: text-bottom;
  background: #e6e6e6;
  animation: term-blink 1s steps(1) infinite;
}
.term--playing .term-caret { animation: none; }
@keyframes term-blink { 50% { opacity: 0; } }
@media (prefers-reduced-motion: reduce) {
  .term-caret { animation: none; }
  .term-linecopy { transition: none; }
}
@media (max-width: 640px) {
  .term { font-size: 0.8rem; }
  .term-bar { padding: 5px 8px 5px 10px; gap: 8px; }
  .term-dots { display: none; }
  .term-btn { padding: 4px 6px; font-size: 0.68rem; }
  .term-body { padding: 10px; }
  .term-out { padding-left: 0.7em; }
}
</style>
