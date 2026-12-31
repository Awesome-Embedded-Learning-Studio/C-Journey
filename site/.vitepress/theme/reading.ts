import { computed, onBeforeUnmount, onMounted, ref } from 'vue'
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
    progress.value = height > 0 ? Math.min(100, Math.max(0, Math.round(100 * scrollY / height))) : 0
    const cut = 136
    const heading = headings.findLast(h => h.getBoundingClientRect().top <= cut || scrollY >= height - 1)
    active.value = heading?.id || ''
    if (recent.value?.url !== current.value.url) {
      recent.value = current.value
      save('cj-recent', [current.value])
    }
  }
  function schedule() {
    if (!frame) frame = requestAnimationFrame(track)
  }

  let turns: IntersectionObserver | undefined
  function observeTurns() {
    turns?.disconnect()
    turns = undefined
    if (document.documentElement.dataset.reading !== 'talk' || !frontmatter.value.dialogueTurns ||
        !('IntersectionObserver' in window)) return

    turns = new IntersectionObserver((entries, observer) => {
      if (observer !== turns) return
      for (const entry of entries) {
        // 已从屏幕上方读过的对白保持展开，只有退回下沿才收起。
        const shown = entry.isIntersecting || entry.boundingClientRect.top < 0
        entry.target.setAttribute('data-revealed', String(shown))
      }
    }, { rootMargin: '0px 0px -72px 0px' })
    for (const turn of document.querySelectorAll('.VPDoc .cj-talk .cj-turn')) {
      turn.setAttribute('data-revealed', 'initial')
      turns.observe(turn)
    }
  }

  onContentUpdated(() => {
    observeTurns()
    headings = Array.from(document.querySelectorAll<HTMLElement>('.VPDoc .vp-doc :is(h2,h3)[id]'))
    outline.value = headings.map(h => ({ id: h.id, title: h.textContent!.trim(), sub: h.tagName === 'H3' }))
    schedule()
  })
  onMounted(() => {
    talk.value = document.documentElement.dataset.reading === 'talk'
    bookmarks.value = load('cj-bookmarks')
    recent.value = load('cj-recent')[0]
    window.addEventListener('scroll', schedule, { passive: true })
    window.addEventListener('resize', schedule)
  })
  onBeforeUnmount(() => {
    turns?.disconnect()
    cancelAnimationFrame(frame)
    window.removeEventListener('scroll', schedule)
    window.removeEventListener('resize', schedule)
  })

  // 以共用的标题、代码块和终端为界，只换算这段内容的相对位置。
  function switchMode(next: boolean) {
    if (talk.value === next) return
    const root = document.documentElement
    const anchors = Array.from(document.querySelectorAll<HTMLElement>('.vp-doc :is(h1,h2,h3)[id], .vp-doc .cj-shared, .VPDocFooter'))
    const offset = innerWidth < 960 ? 126 : 104
    const visibleBlock = scrollY > 0 && anchors.find(el => {
      const box = el.getBoundingClientRect()
      return el.classList.contains('cj-shared') && box.top < innerHeight * .6 && box.bottom > innerHeight * .38
    })
    const i = visibleBlock ? anchors.indexOf(visibleBlock) : anchors.findLastIndex(el => el.getBoundingClientRect().top <= offset)
    const start = anchors[i], end = anchors[i + 1]
    const top = start?.getBoundingClientRect().top
    const ratio = start && end ? (offset - top) / Math.max(1, end.getBoundingClientRect().top - top) : 0
    const blocks = (mode: boolean) => document.querySelectorAll<HTMLDetailsElement>(`.cj-${mode ? 'talk' : 'article'} details`)
    const before = blocks(talk.value)
    blocks(next).forEach((d, n) => { if (before[n]) d.open = before[n].open })
    talk.value = next
    root.dataset.reading = next ? 'talk' : 'article'
    try { localStorage.setItem('cj-mode', root.dataset.reading) } catch { /* 本次访问仍可切换 */ }
    if (start) {
      const y = start.getBoundingClientRect().top
      const delta = end && !visibleBlock ? y + ratio * (end.getBoundingClientRect().top - y) - offset : y - top
      window.scrollBy({ top: delta, behavior: 'instant' })
    }
    observeTurns()
    schedule()
  }
  return { chapter, talk, outline, active, progress, bookmarks, recent, marked, toggleMark, switchMode }
}
