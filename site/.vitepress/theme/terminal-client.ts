import { createApp, nextTick, onBeforeUnmount, onMounted, type App } from 'vue'
import { subscribeAfterRouteChange } from './router-hooks'
import TerminalDemo from './components/TerminalDemo.vue'

/**
 * 把 ```terminal 代码块(terminal-plugin.ts 输出的 .term-demo)挂成 TerminalDemo。
 * 同 mermaid-client 的做法:构建期 SSR 出一份静态 <pre>,客户端挂载后替换。
 */
const mounted = new Map<HTMLElement, App>()

async function mountTerminals() {
  if (typeof window === 'undefined') return
  await nextTick()
  await new Promise<void>((r) => requestAnimationFrame(() => r()))

  // 终端是独立的 Vue 应用，换章时需显式卸载，释放观察器与播放计时器。
  for (const [el, app] of mounted) {
    if (el.isConnected) continue
    app.unmount()
    mounted.delete(el)
  }
  const nodes = document.querySelectorAll<HTMLElement>('.term-demo[data-mounted="false"]')
  nodes.forEach((el) => {
    const script = el.dataset.term ? decodeURIComponent(el.dataset.term) : ''
    if (!script) return
    el.dataset.mounted = 'true'
    const en = document.documentElement.lang.toLowerCase().startsWith('en')
    const app = createApp(TerminalDemo, { script, title: el.dataset.title ?? '', en })
    app.mount(el)
    mounted.set(el, app)
  })
}

export function setupTerminal() {
  if (typeof window === 'undefined') return
  onMounted(() => mountTerminals())
  onBeforeUnmount(() => {
    for (const app of mounted.values()) app.unmount()
    mounted.clear()
  })
  subscribeAfterRouteChange(() => mountTerminals())
}
