import { computed, nextTick, onBeforeUnmount, onMounted, ref } from 'vue'
import { onContentUpdated, useData, withBase } from 'vitepress'

export interface Bookmark { url: string, title: string, section: string }

function load(key: string): Bookmark[] {
  try {
    const items = JSON.parse(localStorage.getItem(key) || '[]')
    if (Array.isArray(items)) return items.filter(item => typeof item?.url === 'string' &&
      item.url.startsWith(withBase('/')) && typeof item.title === 'string' && typeof item.section === 'string')
  } catch { /* 浏览器可能禁用了站点存储 */ }
  return []
}

function save(key: string, items: Bookmark[]) {
  try { localStorage.setItem(key, JSON.stringify(items)) } catch { /* 当前标签页仍可使用 */ }
}

export function useReading() {
  const { page, frontmatter } = useData()
  const url = computed(() => withBase('/' + page.value.relativePath.replace(/\.md$/, '')))
  const chapter = computed(() => !!frontmatter.value.chapter || page.value.relativePath.startsWith('setup/'))
  const talk = ref(false)
  const shown = ref(0)
  const inDialogue = computed(() => talk.value && !!frontmatter.value.dialogueTurns)
  const outline = ref<Array<{ id: string, title: string, sub: boolean }>>([])
  const active = ref('')
  const progress = ref(0)
  const bookmarks = ref<Bookmark[]>([])
  const recent = ref<Bookmark>()
  const current = computed(() => ({
    url: url.value + (active.value ? '#' + encodeURIComponent(active.value) : ''),
    title: page.value.title,
    section: outline.value.find(h => h.id === active.value)?.title || '开篇',
  }))
  const marked = computed(() => bookmarks.value.some(b => b.url === current.value.url))

  function toggleMark(item = current.value) {
    bookmarks.value = bookmarks.value.some(b => b.url === item.url)
      ? bookmarks.value.filter(b => b.url !== item.url) : [item, ...bookmarks.value]
    save('cj-bookmarks', bookmarks.value)
  }

  let headings: HTMLElement[] = []
  let frame = 0
  function track() {
    frame = 0
    if (!chapter.value) return
    const height = document.documentElement.scrollHeight - innerHeight
    const fraction = inDialogue.value ? furthest / frontmatter.value.dialogueTurns : height > 0 ? scrollY / height : 0
    progress.value = Math.min(100, Math.max(0, Math.round(100 * fraction)))
    const latest = inDialogue.value && turns[shown.value - 1]?.getBoundingClientRect().bottom <= innerHeight
    const cut = latest ? innerHeight : 136
    const heading = headings.findLast(h => h.getClientRects().length &&
      (h.getBoundingClientRect().top <= cut || scrollY >= height - 1))
    active.value = heading?.id || ''
    // 首页续读要回到最新的气泡，显式书签仍然指向小节标题。
    const resume = latest && shown.value === furthest ? { ...current.value, url: url.value } : current.value
    if (recent.value?.url !== resume.url || recent.value.section !== resume.section) {
      recent.value = resume
      save('cj-recent', [resume])
    }
  }
  function schedule() {
    if (!frame) frame = requestAnimationFrame(track)
  }

  let turns: HTMLElement[] = []
  let steps: HTMLElement[][] = []
  let furthest = 0
  let previousY = 0
  let flowTimer = 0
  let restoreFrame = 0
  const stepKey = computed(() => `cj-step:${url.value}`)
  function revealThrough(n: number) {
    if (!turns.length || n <= shown.value) return
    const last = Math.min(n, turns.length)
    for (let i = shown.value + 1; i <= last; i++) {
      for (const el of steps[i]) el.toggleAttribute('data-revealed', true)
    }
    shown.value = last
    if (last > furthest) {
      furthest = last
      try { localStorage.setItem(stepKey.value, String(last)) } catch { /* 本次访问仍可继续 */ }
    }
    schedule()
  }

  // 当前气泡底边经过视口的四分之三处再接下一句，矮屏给按钮留出空间。
  const revealLine = () => Math.min(innerHeight * .75, innerHeight - 115)

  // 让浏览器处理滚轮、触屏和键盘滚动。只按实际位置补齐这一屏，
  // 不累计滚轮次数。长气泡的末尾还没读到时自然停下。
  function fillViewport() {
    flowTimer = 0
    if (!inDialogue.value || !shown.value || shown.value >= turns.length) return
    const bottom = turns[shown.value - 1].getBoundingClientRect().bottom
    if (bottom > revealLine()) return
    revealThrough(shown.value + 1)
    const delay = matchMedia('(prefers-reduced-motion: reduce)').matches ? 0 : bottom < innerHeight * .35 ? 65 : 155
    flowTimer = window.setTimeout(fillViewport, delay)
  }

  function stopFlow() {
    window.clearTimeout(flowTimer)
    flowTimer = 0
  }

  function scroll() {
    schedule()
    const y = Math.max(0, scrollY)
    const direction = y - previousY
    previousY = y
    if (!inDialogue.value || !shown.value || !direction) return
    if (direction > 0) {
      if (!flowTimer) fillViewport()
      return
    }
    stopFlow()
    // 回看时整条气泡和它的小节标题一起收起。
    // 收起不改最远读到的位置，反向滚动时留一点余量避免反复开合。
    let keep = shown.value
    const foldLine = revealLine() + 61
    while (keep > 1 && turns[keep - 1].getBoundingClientRect().top >= foldLine) keep--
    for (let i = shown.value; i > keep; i--) {
      for (const el of steps[i]) el.removeAttribute('data-revealed')
    }
    shown.value = keep
  }

  function follow(turn: HTMLElement, smooth: boolean) {
    const box = turn.getBoundingClientRect()
    // 短句让出下方按钮的空间，长代码从头读，不直接跳到末尾。
    const top = Math.min(box.bottom + 100 - innerHeight, box.top - (innerWidth < 960 ? 126 : 88))
    if (top > 0) window.scrollBy({ top, behavior: smooth && !matchMedia('(prefers-reduced-motion: reduce)').matches ? 'smooth' : 'instant' })
  }

  function advance() {
    if (!inDialogue.value || shown.value >= turns.length) return
    stopFlow()
    const turn = turns[shown.value]
    revealThrough(shown.value + 1)
    nextTick(() => follow(turn, true))
  }

  function click(event: MouseEvent) {
    if (!inDialogue.value || event.defaultPrevented || event.button || event.ctrlKey || event.metaKey || event.shiftKey || event.altKey) return
    const el = event.target
    if (!(el instanceof Element) || !el.closest('.VPDoc')) return
    // 部分触屏浏览器点按钮不会自动聚焦，显式聚焦以显示角色名。
    if (el.matches('.cj-avatar') && el instanceof HTMLButtonElement) {
      if (matchMedia('(hover: none)').matches) el.focus({ preventScroll: true })
      return
    }
    if (!window.getSelection()?.isCollapsed || el.closest('a, button, input, textarea, select, label, summary, pre, code, img, [contenteditable], [role="button"], .term-demo, .VPDocFooter')) return
    advance()
  }

  function revealHash() {
    if (!location.hash || document.documentElement.dataset.reading !== 'talk') return
    stopFlow()
    let id: string
    try { id = decodeURIComponent(location.hash.slice(1)) } catch { return }
    const heading = headings.find(h => h.id === id)
    if (heading) revealThrough(Number(heading.dataset.cjStep || 1))
    return heading
  }

  function initDialogue() {
    const currentTurns = Array.from(document.querySelectorAll<HTMLElement>('.VPDoc .cj-turn'))
    if (currentTurns[0] === turns[0]) return
    stopFlow()
    cancelAnimationFrame(restoreFrame)
    turns = currentTurns
    steps = Array.from({ length: turns.length + 1 }, () => [])
    for (const el of document.querySelectorAll<HTMLElement>('.VPDoc [data-cj-step]')) {
      steps[Number(el.dataset.cjStep)].push(el)
    }
    shown.value = 0
    furthest = 0
    previousY = 0
    if (!turns.length) return
    let saved = 0
    try { saved = Number(localStorage.getItem(stepKey.value)) } catch { /* 从开篇开始 */ }
    revealThrough(Number.isSafeInteger(saved) && saved > 0 ? saved : 1)
    const target = revealHash()
    restoreFrame = requestAnimationFrame(() => {
      if (!inDialogue.value) return
      if (target) window.scrollBy({ top: target.getBoundingClientRect().top - 124, behavior: 'instant' })
      else if (!location.hash && !scrollY && saved > 1) follow(turns[shown.value - 1], false)
      previousY = scrollY
    })
  }

  onContentUpdated(() => {
    headings = Array.from(document.querySelectorAll<HTMLElement>('.VPDoc .vp-doc :is(h2,h3)[id]'))
    outline.value = headings.map(h => ({ id: h.id, title: h.textContent!.trim(), sub: h.tagName === 'H3' }))
    initDialogue()
    schedule()
  })
  onMounted(() => {
    talk.value = document.documentElement.dataset.reading === 'talk'
    bookmarks.value = load('cj-bookmarks')
    recent.value = load('cj-recent')[0]
    window.addEventListener('click', click)
    window.addEventListener('hashchange', revealHash)
    window.addEventListener('scroll', scroll, { passive: true })
    window.addEventListener('resize', schedule)
  })
  onBeforeUnmount(() => {
    stopFlow()
    cancelAnimationFrame(restoreFrame)
    cancelAnimationFrame(frame)
    window.removeEventListener('click', click)
    window.removeEventListener('hashchange', revealHash)
    window.removeEventListener('scroll', scroll)
    window.removeEventListener('resize', schedule)
  })

  // 以共用的标题、代码块和终端为界，只换算这段内容的相对位置。
  function switchMode(next: boolean) {
    if (talk.value === next) return
    stopFlow()
    const root = document.documentElement
    const anchors = Array.from(document.querySelectorAll<HTMLElement>('.vp-doc :is(h1,h2,h3)[id], .vp-doc .cj-shared, .VPDocFooter'))
    const offset = innerWidth < 960 ? 126 : 104
    const visibleBlock = scrollY > 0 && anchors.find(el => {
      const box = el.getBoundingClientRect()
      return el.classList.contains('cj-shared') && box.top < innerHeight * .6 && box.bottom > innerHeight * .38
    })
    const i = visibleBlock ? anchors.indexOf(visibleBlock) : anchors.findLastIndex(el => el.getClientRects().length && el.getBoundingClientRect().top <= offset)
    const start = anchors[i], end = anchors[i + 1]
    const top = start?.getBoundingClientRect().top ?? 0
    const stepOf = (el?: HTMLElement) => Number(el?.closest<HTMLElement>('[data-cj-step]')?.dataset.cjStep || turns.length)
    // 下一处锚点可能尚未展开。不能把当前气泡下方的按钮当成整章末尾。
    const partial = end && !end.getClientRects().length
    const limit = partial ? turns[shown.value - 1].getBoundingClientRect().bottom : end?.getBoundingClientRect().top
    let ratio = start && limit ? (offset - top) / Math.max(1, limit - top) : 0
    if (partial) ratio *= (shown.value - stepOf(start) + 1) / Math.max(1, stepOf(end) - stepOf(start))
    if (next && start) {
      const n = stepOf(start)
      revealThrough(visibleBlock ? n : n + Math.floor((stepOf(end) - n) * Math.min(1, ratio)))
    }
    const blocks = (mode: boolean) => document.querySelectorAll<HTMLDetailsElement>(`.cj-${mode ? 'talk' : 'article'} details`)
    const before = blocks(talk.value)
    blocks(next).forEach((d, n) => { if (before[n]) d.open = before[n].open })
    talk.value = next
    root.dataset.reading = next ? 'talk' : 'article'
    try { localStorage.setItem('cj-mode', root.dataset.reading) } catch { /* 本次访问仍可切换 */ }
    if (start) {
      const y = start.getBoundingClientRect().top
      const delta = end?.getClientRects().length && !visibleBlock ? y + ratio * (end.getBoundingClientRect().top - y) - offset : y - top
      window.scrollBy({ top: delta, behavior: 'instant' })
    }
    previousY = scrollY
    schedule()
  }
  return { chapter, talk, inDialogue, shown, advance, outline, active, progress, bookmarks, recent, marked, toggleMark, switchMode }
}
