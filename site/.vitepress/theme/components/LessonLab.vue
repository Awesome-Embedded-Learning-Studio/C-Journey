<script setup lang="ts">
import { computed, ref } from 'vue'

/**
 * LessonLab · 章内互动教学组件
 *
 * kind 由各章正文里的自闭合标签指定：
 *   <LessonLab kind="diagnostic" />    第 3 章  点 gcc 报错行看解释
 *   <LessonLab kind="for-loop" />      第 13 章  for 循环单步前进/后退/重置
 *   <LessonLab kind="array-index" />   第 20 章  点下标取数组格子
 *   <LessonLab kind="pointer-array" /> 第 25 章  指针在数组格子间移动
 *
 * 数据全部取自对应章节正文里跑出来的真实例子，不造运行数据。
 * SSR 友好：setup 里不碰 window，事件只在客户端发生。
 * 样式自成体系（ll- 前缀），不依赖 vp-doc 的排版规则。
 */

type LabKind = 'diagnostic' | 'for-loop' | 'array-index' | 'pointer-array'

const props = withDefaults(defineProps<{ kind?: LabKind }>(), { kind: 'diagnostic' })

/* ---------------- 第 3 章 · 读 gcc 报错 ---------------- */

interface DiagnosticLine {
  text: string
  explain: string
  kind: 'context' | 'error' | 'source' | 'marker' | 'note'
}

interface DiagnosticScene {
  id: string
  name: string
  bug: string
  code: string[]
  lines: DiagnosticLine[]
  takeaway: string
}

const diagnosticScenes: DiagnosticScene[] = [
  {
    id: 'semicolon',
    name: '少一个分号',
    bug: 'printf 行尾的分号删掉',
    code: [
      'int main(void) {',
      '    printf("你好，C 语言\\n")',
      '    return 0;',
      '}',
    ],
    lines: [
      {
        text: 'hello.c: In function ‘main’:',
        explain: '头一行说的是毛病登记在 main 的地盘里，它常在报错的最前面。要看的是下一行。',
        kind: 'context',
      },
      {
        text: 'hello.c:4:29: error: expected ‘;’ before ‘return’',
        explain:
          '要紧的一行。冒号把它隔成四样：hello.c 是文件名，4 是行号，29 是列号，error 后面是 gcc 的判断——这儿想要一个分号，位置在 return 的前面。',
        kind: 'error',
      },
      {
        text: '    4 |     printf("你好，C 语言\\n")',
        explain: 'gcc 把出事的源码行原样印出来，行号 4 对上的正是 printf 那一行。',
        kind: 'source',
      },
      {
        text: '      |                             ^',
        explain: '^ 画在本行里的位置上，指的就是缺分号的地方。列号掺了中文会偏，不用去数，看 ^ 就够。',
        kind: 'marker',
      },
      {
        text: '    5 |     return 0;',
        explain:
          '位置说的是第 4 行行尾，话里却提 return：gcc 从上往下读，printf 行尾没见着分号，读到下一行的 return 才回头确定上一条少了收尾。',
        kind: 'source',
      },
    ],
    takeaway: '把分号补回去，重编一遍，gcc 就不吭声了。',
  },
  {
    id: 'quote',
    name: '右引号丢了',
    bug: 'printf 的右引号删掉，左边半个留着',
    code: [
      'int main(void) {',
      '    printf("你好，C 语言\\n);',
      '    return 0;',
      '}',
    ],
    lines: [
      {
        text: 'hello.c:4:12: warning: missing terminating " character',
        explain: '有个引号找不到跟它配对的另一半。右引号没了，gcc 把后面的字全当成引号里的内容，一路往下找字符串的结尾。',
        kind: 'context',
      },
      {
        text: 'hello.c:4:12: error: missing terminating " character',
        explain: '跟上一条说的是同一件事，行号列号都是同一个 4:12。真要修的只有这条对应的毛病。',
        kind: 'error',
      },
      {
        text: 'hello.c:5:5: error: expected expression before ‘return’',
        explain: 'return 附近跟着冒出来的，是被牵连的，是它在乱局里猜出来的话。引号补回去，这条自己就消失。',
        kind: 'error',
      },
      {
        text: 'hello.c:5:14: error: expected ‘;’ before ‘}’ token',
        explain: '同样是被牵连的。一屏报错看着吓人，真的只有一处毛病。',
        kind: 'error',
      },
    ],
    takeaway: '只看第一条，改完了就重编，后面跟风的报错多半自己就消失了。',
  },
  {
    id: 'brace',
    name: '花括号不配对',
    bug: '文件末尾的 } 删掉',
    code: [
      'int main(void) {',
      '    printf("你好，C 语言\\n");',
      '    return 0;',
    ],
    lines: [
      {
        text: 'hello.c:5:5: error: expected declaration or statement at end of input',
        explain:
          'end of input 的意思是，gcc 把整个文件从头读到了结尾，也没等到它等着的东西。位置指的是 return 那里，话里说的却是另一回事。',
        kind: 'error',
      },
      {
        text: '    5 |     return 0;',
        explain: '收尾的不见了，gcc 只能站在 return 的位置喊话。',
        kind: 'source',
      },
    ],
    takeaway:
      '认它们诀窍在 end of input 的字样上：它指的不是毛病出在哪儿，指的是 gcc 走到头断掉的地方，毛病多半在文件末尾，回头把花括号数一遍就清楚了。',
  },
]

const diagnosticIndex = ref(0)
const diagnosticLine = ref<number | null>(null)
const diagnosticScene = computed(() => diagnosticScenes[diagnosticIndex.value]!)
const diagnosticChosen = computed(() =>
  diagnosticLine.value === null ? null : diagnosticScene.value.lines[diagnosticLine.value] ?? null,
)

function pickScene(index: number): void {
  diagnosticIndex.value = index
  diagnosticLine.value = null
}

function pickLine(index: number): void {
  diagnosticLine.value = diagnosticLine.value === index ? null : index
}

/* ---------------- 第 13 章 · for 循环单步 ---------------- */

interface ForStep {
  number: number
  phase: string
  detail: string
  output: string
}

const FOR_TARGET = 5

const forSteps: ForStep[] = (() => {
  const steps: ForStep[] = [
    {
      number: 1,
      phase: '第一格 · 准备',
      detail: '把 1 存入 number。初始化只执行一次。',
      output: '',
    },
  ]
  for (let n = 1; n <= FOR_TARGET; n = n + 1) {
    steps.push({
      number: n,
      phase: '第二格 · 查条件',
      detail: `${n} <= ${FOR_TARGET} 成立，接下来执行循环体。`,
      output: '',
    })
    steps.push({
      number: n,
      phase: '循环体 · 干活',
      detail: 'printf 把 number 的值印在屏幕上。',
      output: `number 是 ${n}`,
    })
    const next = n + 1
    steps.push({
      number: next,
      phase: '第三格 · 改变',
      detail: `这一轮结束了。把 number 的值从 ${n} 加到 ${next}，再检查条件。`,
      output: '',
    })
  }
  steps.push({
    number: FOR_TARGET + 1,
    phase: '第二格 · 查条件',
    detail: `${FOR_TARGET + 1} <= ${FOR_TARGET} 不成立，退出循环。`,
    output: '',
  })
  steps.push({
    number: FOR_TARGET + 1,
    phase: '循环之后',
    detail: '执行循环外面的 printf，印出 number 的最终值。',
    output: `循环收场，number 是 ${FOR_TARGET + 1}`,
  })
  return steps
})()

const forIndex = ref(0)
const forCurrent = computed(() => forSteps[forIndex.value]!)
const forOutputs = computed(() => {
  const lines: string[] = []
  for (let i = 0; i <= forIndex.value; i = i + 1) {
    const out = forSteps[i]!.output
    if (out !== '') {
      lines.push(out)
    }
  }
  return lines
})
const forDone = computed(() => forIndex.value >= forSteps.length - 1)
const forAtStart = computed(() => forIndex.value === 0)

function forGo(delta: number): void {
  const next = forIndex.value + delta
  if (next >= 0 && next < forSteps.length) {
    forIndex.value = next
  }
}

function forReset(): void {
  forIndex.value = 0
}

function forKey(event: KeyboardEvent): void {
  if (event.key === 'ArrowRight' || event.key === 'ArrowDown') {
    event.preventDefault()
    forGo(1)
  } else if (event.key === 'ArrowLeft' || event.key === 'ArrowUp') {
    event.preventDefault()
    forGo(-1)
  }
}

/* ---------------- 第 20 章 · 数组下标 ---------------- */

const ARRAY_VALUES = [90, 85, 72, 64, 91, 78, 88, 73, 95, 60]
const arrayIndex = ref<number | null>(null)
const arrayLast = computed(() => ARRAY_VALUES.length - 1)

function pickArrayIndex(i: number): void {
  arrayIndex.value = arrayIndex.value === i ? null : i
}

const arrayExplain = computed<string | null>(() => {
  if (arrayIndex.value === null) {
    return null
  }
  const i = arrayIndex.value
  if (i >= 0 && i < ARRAY_VALUES.length) {
    if (i === 0) {
      return '下标装的是格子离排头偏了几格，排头自己偏的是 0 格，所以头一个格子的下标是 0。'
    }
    if (i === arrayLast.value) {
      return `十个格子的数组，末一个格子的下标是 ${arrayLast.value}。数数的人从 1 起数，数组的下标从 0 起数，习惯是得拧一下的。`
    }
    return `下标 ${i} 偏的是 ${i} 格，scores[${i}] 里装的是第 ${i + 1} 个成绩。`
  }
  return '这里已经越界了。数组只有十个元素，最后一个是 scores[9]。即使编译器没报错，读取 scores[10] 也是未定义行为，不能指望它给出某个值。'
})

/* ---------------- 第 25 章 · 指针和数组 ---------------- */

const PTR_VALUES = [78, 92, 85, 66, 41]
const ptrPos = ref(0)
const ptrLast = computed(() => PTR_VALUES.length - 1)
const ptrAtEnd = computed(() => ptrPos.value > ptrLast.value)
const ptrValue = computed(() => (ptrAtEnd.value ? null : PTR_VALUES[ptrPos.value]!))
const ptrBytes = computed(() => ptrPos.value * 4)

function ptrGo(delta: number): void {
  const next = ptrPos.value + delta
  if (next >= 0 && next <= PTR_VALUES.length) {
    ptrPos.value = next
  }
}

function ptrReset(): void {
  ptrPos.value = 0
}

function ptrKey(event: KeyboardEvent): void {
  if (event.key === 'ArrowRight' || event.key === 'ArrowDown') {
    event.preventDefault()
    ptrGo(1)
  } else if (event.key === 'ArrowLeft' || event.key === 'ArrowUp') {
    event.preventDefault()
    ptrGo(-1)
  }
}

/* ---------------- 文案总表（按 kind 切换） ---------------- */

const titles: Record<LabKind, string> = {
  diagnostic: '点一行报错，看它的解释',
  'for-loop': '一步步看 for 循环',
  'array-index': '报一个下标，看看取到哪个格子',
  'pointer-array': '改变 i，看看 p + i 指向哪里',
}

const title = computed(() => titles[props.kind])

const notes: Record<LabKind, string> = {
  diagnostic: '下面摘录了本章的 gcc 输出。您可以换一种错误，点选报错里的某一行，看它指向哪儿。',
  'for-loop': '用按钮或左右方向键执行 count_up.c 的下一步，看看 number 什么时候变，屏幕上又是什么时候多了一行字。',
  'array-index': '数组是 walk_scores.c 里的 scores，十个格子排成一排。下标从 0 起数，您点格子号就取到那一格。',
  'pointer-array': 'p 始终指向 scores[0]。图中把数组的起始地址记为 base，按本章环境中每个 int 占 4 字节来计算偏移。',
}

const note = computed(() => notes[props.kind])

const activeKind = computed(() => props.kind)
</script>

<template>
  <section class="lesson-lab" :class="`lesson-lab--${activeKind}`">
    <header class="lesson-lab__head">
      <span class="lesson-lab__tag">动手试</span>
      <h4 class="lesson-lab__title">{{ title }}</h4>
    </header>
    <p class="lesson-lab__note">{{ note }}</p>

    <!-- 第 3 章 · 读报错 -->
    <template v-if="kind === 'diagnostic'">
      <div class="ll-scene-tabs" role="tablist" aria-label="改坏的场合">
        <button
          v-for="(scene, i) in diagnosticScenes"
          :key="scene.id"
          type="button"
          role="tab"
          class="ll-scene-tab"
          :class="{ 'll-scene-tab--on': i === diagnosticIndex }"
          :aria-selected="i === diagnosticIndex"
          @click="pickScene(i)"
        >{{ scene.name }}</button>
      </div>
      <p class="ll-bug">这一回咱们把{{ diagnosticScene.bug }}。对照这段源码，看看 gcc 怎么说：</p>
      <pre class="ll-code"><code>{{ diagnosticScene.code.join('\n') }}</code></pre>
      <ul class="ll-out" aria-label="gcc 的输出，逐行可点">
        <li v-for="(line, i) in diagnosticScene.lines" :key="i">
          <button
            type="button"
            class="ll-out__line"
            :class="[
              `ll-out__line--${line.kind}`,
              { 'll-out__line--on': i === diagnosticLine },
            ]"
            :aria-pressed="i === diagnosticLine"
            @click="pickLine(i)"
          >{{ line.text }}</button>
        </li>
      </ul>
      <div class="ll-explain" aria-live="polite">
        <template v-if="diagnosticChosen">
          <p class="ll-explain__text">{{ diagnosticChosen.explain }}</p>
        </template>
        <p v-else class="ll-explain__hint">点上面任何一行，这一行在说什么就出在这儿。</p>
      </div>
      <p class="ll-takeaway">{{ diagnosticScene.takeaway }}</p>
    </template>

    <!-- 第 13 章 · for 单步 -->
    <template v-else-if="kind === 'for-loop'">
      <div
        class="ll-for"
        tabindex="0"
        aria-label="for 循环单步演示，左右方向键前进后退"
        @keydown="forKey"
      >
        <div class="ll-for__code">
          <span
            class="ll-for__slot"
            :class="{ 'll-for__slot--on': forCurrent.phase.startsWith('第一格') }"
          >number = 1</span>
          <span
            class="ll-for__slot"
            :class="{ 'll-for__slot--on': forCurrent.phase.startsWith('第二格') }"
          >number &lt;= 5</span>
          <span
            class="ll-for__slot"
            :class="{ 'll-for__slot--on': forCurrent.phase.startsWith('第三格') }"
          >number = number + 1</span>
        </div>
        <div class="ll-for__stage" aria-live="polite">
          <div class="ll-for__vars">
            <span class="ll-var">number <strong>{{ forCurrent.number }}</strong></span>
            <span class="ll-var ll-var--muted">第 {{ forIndex + 1 }} / {{ forSteps.length }} 步</span>
          </div>
          <p class="ll-for__phase">{{ forCurrent.phase }}</p>
          <p class="ll-for__detail">{{ forCurrent.detail }}</p>
        </div>
        <pre v-if="forOutputs.length" class="ll-for__out"><code>{{ forOutputs.join('\n') }}</code></pre>
        <pre v-else class="ll-for__out ll-for__out--idle"><code>（屏幕上还没有输出）</code></pre>
        <div class="ll-ctrl">
          <button type="button" class="ll-btn" :disabled="forAtStart" @click="forGo(-1)">← 上一步</button>
          <button type="button" class="ll-btn" :disabled="forDone" @click="forGo(1)">下一步 →</button>
          <button type="button" class="ll-btn ll-btn--ghost" @click="forReset">重置</button>
        </div>
      </div>
    </template>

    <!-- 第 20 章 · 数组下标 -->
    <template v-else-if="kind === 'array-index'">
      <div class="ll-arr">
        <p class="ll-arr__decl">int scores[10] = { {{ ARRAY_VALUES.join(', ') }} };</p>
        <div class="ll-arr__row" role="group" aria-label="十个格子的下标，点一个取那格">
          <button
            v-for="(v, i) in ARRAY_VALUES"
            :key="i"
            type="button"
            class="ll-cell"
            :class="{ 'll-cell--on': i === arrayIndex }"
            :aria-pressed="i === arrayIndex"
            @click="pickArrayIndex(i)"
          >
            <span class="ll-cell__idx">{{ i }}</span>
            <span class="ll-cell__val">{{ v }}</span>
          </button>
          <button
            type="button"
            class="ll-cell ll-cell--ghost"
            :class="{ 'll-cell--warn': arrayIndex === ARRAY_VALUES.length }"
            :aria-pressed="arrayIndex === ARRAY_VALUES.length"
            @click="pickArrayIndex(ARRAY_VALUES.length)"
          >
            <span class="ll-cell__idx">10</span>
            <span class="ll-cell__val">？</span>
          </button>
        </div>
        <div class="ll-explain" aria-live="polite">
          <template v-if="arrayIndex !== null">
            <p class="ll-expr">scores[{{ arrayIndex }}]</p>
            <p class="ll-explain__text">{{ arrayExplain }}</p>
            <p v-if="arrayIndex < ARRAY_VALUES.length" class="ll-arr__got">
              取到的是 {{ ARRAY_VALUES[arrayIndex] }}
            </p>
          </template>
          <p v-else class="ll-explain__hint">点一个格子号，scores[几] 取到什么就出在这儿。</p>
        </div>
      </div>
    </template>

    <!-- 第 25 章 · 指针和数组 -->
    <template v-else>
      <div
        class="ll-ptr"
        tabindex="0"
        aria-label="指针移动演示，左右方向键移动 p"
        @keydown="ptrKey"
      >
        <p class="ll-arr__decl">int scores[5] = { {{ PTR_VALUES.join(', ') }} }; int* p = scores;</p>
        <div class="ll-ptr__row" aria-hidden="true">
          <div
            v-for="(v, i) in PTR_VALUES"
            :key="i"
            class="ll-ptr__cell"
            :class="{ 'll-ptr__cell--at': i === ptrPos }"
          >
            <span class="ll-ptr__addr">base+{{ i * 4 }}</span>
            <span class="ll-ptr__val">{{ v }}</span>
            <span class="ll-ptr__sub">scores[{{ i }}]</span>
          </div>
          <div class="ll-ptr__cell ll-ptr__cell--tail" :class="{ 'll-ptr__cell--at': ptrAtEnd }">
            <span class="ll-ptr__addr">base+{{ PTR_VALUES.length * 4 }}</span>
            <span class="ll-ptr__val">·</span>
            <span class="ll-ptr__sub">排尾的下一格</span>
          </div>
        </div>
        <div class="ll-explain" aria-live="polite">
          <template v-if="!ptrAtEnd">
            <p class="ll-expr">*(p + {{ ptrPos }}) 是 {{ ptrValue }}，scores[{{ ptrPos }}] 也是 {{ ptrValue }}</p>
            <p class="ll-explain__text">
              i 现在是 {{ ptrPos }}，p + {{ ptrPos }} 指向的元素离数组开头 {{ ptrBytes }} 字节。用 p[{{ ptrPos }}] 也能取到这个元素。
            </p>
          </template>
          <template v-else>
            <p class="ll-expr">p + 5 刚好越过最后一个元素</p>
            <p class="ll-explain__text">
              这个地址离数组开头 {{ ptrBytes }} 字节。可以用它标记遍历的终点，但不能用 *(p + 5) 读取数据，因为这里没有第六个元素。
            </p>
          </template>
        </div>
        <div class="ll-ctrl">
          <button type="button" class="ll-btn" :disabled="ptrPos === 0" @click="ptrGo(-1)">← i 减 1</button>
          <button type="button" class="ll-btn" :disabled="ptrAtEnd" @click="ptrGo(1)">i 加 1 →</button>
          <button type="button" class="ll-btn ll-btn--ghost" @click="ptrReset">重置</button>
        </div>
      </div>
    </template>
  </section>
</template>

<style scoped>
.lesson-lab {
  --ll-cell-w: 62px;
  --ll-accent: var(--vp-c-brand-1);
  --ll-accent-soft: var(--vp-c-brand-soft);
  margin: 20px 0;
  padding: 16px 18px 18px;
  border: 1px solid var(--vp-c-divider);
  border-radius: 10px;
  background: var(--vp-c-bg-soft-up);
  font-size: 13.5px;
  line-height: 1.65;
}

.lesson-lab__head {
  display: flex;
  align-items: center;
  gap: 8px;
  margin-bottom: 6px;
}

.lesson-lab__tag {
  flex: none;
  padding: 1px 8px;
  border-radius: 999px;
  background: var(--ll-accent-soft);
  color: var(--ll-accent);
  font-size: 12px;
  font-weight: 600;
  letter-spacing: 0.05em;
}

.lesson-lab__title {
  margin: 0;
  border: none;
  padding: 0;
  font-size: 15px;
  font-weight: 700;
  color: var(--vp-c-text-1);
}

.lesson-lab__note {
  margin: 0 0 12px;
  color: var(--vp-c-text-2);
  font-size: 12.5px;
}

/* 报错行 */
.ll-out {
  list-style: none;
  margin: 10px 0 0;
  padding: 0;
}

.ll-out__line {
  display: block;
  width: 100%;
  margin: 0;
  padding: 2px 8px;
  border: 1px solid transparent;
  border-radius: 4px;
  background: none;
  text-align: left;
  font-family: var(--vp-font-family-mono, ui-monospace, monospace);
  font-size: 12.5px;
  white-space: pre-wrap;
  word-break: break-all;
  cursor: pointer;
  color: var(--vp-c-text-2);
}

.ll-out__line--error { color: var(--vp-c-danger-1, #b91c1c); }
.dark .ll-out__line--error { color: var(--vp-c-danger-1, #f87171); }
.ll-out__line--context { color: var(--vp-c-text-2); }
.ll-out__line--source { color: var(--vp-c-text-1); padding-left: 20px; }
.ll-out__line--marker { color: var(--vp-c-text-3); padding-left: 20px; }
.ll-out__line--note { color: var(--vp-c-text-3); }

.ll-out__line:hover,
.ll-out__line:focus-visible {
  background: var(--vp-c-bg-soft);
  outline: none;
}

.ll-out__line--on,
.ll-out__line--on:hover {
  border-color: var(--ll-accent);
  background: var(--ll-accent-soft);
  color: var(--vp-c-text-1);
}

/* 解释面板 */
.ll-explain {
  margin-top: 10px;
  padding: 10px 12px;
  border-left: 3px solid var(--ll-accent);
  border-radius: 0 6px 6px 0;
  background: var(--vp-c-bg-soft);
}

.ll-explain__text {
  margin: 0;
  color: var(--vp-c-text-1);
}

.ll-explain__hint {
  margin: 0;
  color: var(--vp-c-text-3);
  font-size: 12.5px;
}

.ll-takeaway {
  margin: 10px 0 0;
  color: var(--vp-c-text-2);
  font-size: 12.5px;
}

/* 代码块 */
.ll-code,
.ll-arr__decl,
.ll-for__out {
  margin: 8px 0;
  padding: 8px 12px;
  border-radius: 6px;
  background: var(--vp-c-bg-soft);
  font-family: var(--vp-font-family-mono, ui-monospace, monospace);
  font-size: 12.5px;
  overflow-x: auto;
}

.ll-code code,
.ll-for__out code {
  color: var(--vp-c-text-1);
}

/* 第 3 章：场景切换 */
.ll-scene-tabs {
  display: flex;
  flex-wrap: wrap;
  gap: 6px;
  margin-bottom: 4px;
}

.ll-scene-tab {
  padding: 3px 12px;
  border: 1px solid var(--vp-c-divider);
  border-radius: 999px;
  background: none;
  font-size: 12.5px;
  color: var(--vp-c-text-2);
  cursor: pointer;
}

.ll-scene-tab:hover,
.ll-scene-tab:focus-visible {
  border-color: var(--ll-accent);
  color: var(--ll-accent);
  outline: none;
}

.ll-scene-tab--on {
  border-color: var(--ll-accent);
  background: var(--ll-accent-soft);
  color: var(--ll-accent);
  font-weight: 600;
}

.ll-bug {
  margin: 8px 0 0;
  color: var(--vp-c-text-2);
  font-size: 12.5px;
}

/* 第 13 章：for 三格 */
.ll-for {
  outline: none;
}

.ll-for:focus-visible {
  box-shadow: 0 0 0 2px var(--ll-accent-soft), 0 0 0 1px var(--ll-accent);
  border-radius: 6px;
}

.ll-for__code {
  display: flex;
  gap: 6px;
  flex-wrap: wrap;
  margin-bottom: 10px;
}

.ll-for__slot {
  padding: 3px 10px;
  border: 1px dashed var(--vp-c-divider);
  border-radius: 6px;
  font-family: var(--vp-font-family-mono, ui-monospace, monospace);
  font-size: 12.5px;
  color: var(--vp-c-text-3);
}

.ll-for__slot--on {
  border-style: solid;
  border-color: var(--ll-accent);
  background: var(--ll-accent-soft);
  color: var(--ll-accent);
  font-weight: 600;
}

.ll-for__stage {
  padding: 10px 12px;
  border: 1px solid var(--vp-c-divider);
  border-radius: 6px;
  background: var(--vp-c-bg-soft);
}

.ll-for__vars {
  display: flex;
  gap: 12px;
  align-items: baseline;
}

.ll-var {
  color: var(--vp-c-text-2);
  font-size: 12.5px;
}

.ll-var strong {
  color: var(--ll-accent);
  font-size: 16px;
}

.ll-var--muted { margin-left: auto; color: var(--vp-c-text-3); }

.ll-for__phase {
  margin: 6px 0 0;
  font-weight: 700;
  color: var(--vp-c-text-1);
  font-size: 13.5px;
}

.ll-for__detail {
  margin: 2px 0 0;
  color: var(--vp-c-text-2);
}

.ll-for__out { min-height: 44px; }
.ll-for__out--idle code { color: var(--vp-c-text-3); }

/* 控制按钮 */
.ll-ctrl {
  display: flex;
  gap: 8px;
  flex-wrap: wrap;
  margin-top: 10px;
}

.ll-btn {
  padding: 4px 14px;
  border: 1px solid var(--ll-accent);
  border-radius: 6px;
  background: var(--ll-accent-soft);
  color: var(--ll-accent);
  font-size: 13px;
  font-weight: 600;
  cursor: pointer;
}

.ll-btn:hover:not(:disabled),
.ll-btn:focus-visible {
  background: var(--ll-accent);
  color: var(--vp-c-bg);
  outline: none;
}

.ll-btn:disabled {
  opacity: 0.4;
  cursor: not-allowed;
}

.ll-btn--ghost {
  border-color: var(--vp-c-divider);
  background: none;
  color: var(--vp-c-text-2);
}

.ll-btn--ghost:hover:not(:disabled),
.ll-btn--ghost:focus-visible {
  border-color: var(--ll-accent);
  background: var(--ll-accent-soft);
  color: var(--ll-accent);
}

/* 第 20 章：数组格子 */
.ll-arr__row {
  display: flex;
  flex-wrap: wrap;
  gap: 6px;
  margin-top: 10px;
}

.ll-cell {
  display: flex;
  flex-direction: column;
  align-items: center;
  width: var(--ll-cell-w);
  padding: 6px 4px 7px;
  border: 1px solid var(--vp-c-divider);
  border-radius: 6px;
  background: var(--vp-c-bg-soft);
  cursor: pointer;
}

.ll-cell:hover,
.ll-cell:focus-visible {
  border-color: var(--ll-accent);
  outline: none;
}

.ll-cell--on {
  border-color: var(--ll-accent);
  background: var(--ll-accent-soft);
}

.ll-cell--ghost {
  border-style: dashed;
  background: none;
}

.ll-cell--warn {
  border-color: var(--vp-c-warning-1, #b45309);
  background: var(--vp-c-warning-soft, rgba(180, 83, 9, 0.1));
}

.ll-cell__idx {
  font-size: 11px;
  color: var(--vp-c-text-3);
}

.ll-cell__val {
  font-family: var(--vp-font-family-mono, ui-monospace, monospace);
  font-size: 15px;
  font-weight: 700;
  color: var(--vp-c-text-1);
}

.ll-cell--on .ll-cell__val { color: var(--ll-accent); }

.ll-expr {
  margin: 0 0 4px;
  font-family: var(--vp-font-family-mono, ui-monospace, monospace);
  font-size: 14px;
  font-weight: 700;
  color: var(--ll-accent);
}

.ll-arr__got {
  margin: 4px 0 0;
  color: var(--vp-c-text-1);
  font-weight: 600;
}

/* 第 25 章：指针图 */
.ll-ptr {
  outline: none;
}

.ll-ptr:focus-visible {
  box-shadow: 0 0 0 2px var(--ll-accent-soft), 0 0 0 1px var(--ll-accent);
  border-radius: 6px;
}

.ll-ptr__row {
  display: grid;
  grid-template-columns: repeat(6, 1fr);
  gap: 29px 6px;
  margin-top: 10px;
  padding-bottom: 23px;
}

.ll-ptr__cell {
  position: relative;
  display: flex;
  flex-direction: column;
  align-items: center;
  min-width: 0;
  padding: 6px 4px 7px;
  border: 1px solid var(--vp-c-divider);
  border-radius: 6px;
  background: var(--vp-c-bg-soft);
}

.ll-ptr__cell--at {
  border-color: var(--ll-accent);
  background: var(--ll-accent-soft);
}

.ll-ptr__cell--tail {
  border-style: dashed;
  background: none;
}

.ll-ptr__addr {
  font-size: 10.5px;
  color: var(--vp-c-text-3);
  font-family: var(--vp-font-family-mono, ui-monospace, monospace);
}

.ll-ptr__val {
  font-family: var(--vp-font-family-mono, ui-monospace, monospace);
  font-size: 16px;
  font-weight: 700;
  color: var(--vp-c-text-1);
}

.ll-ptr__cell--at .ll-ptr__val { color: var(--ll-accent); }

.ll-ptr__sub {
  font-size: 11px;
  color: var(--vp-c-text-3);
}

.ll-ptr__cell--at::after {
  content: '▲ p + i';
  position: absolute;
  top: 100%;
  color: var(--ll-accent);
  font-size: 12px;
  font-weight: 700;
  white-space: nowrap;
}

@media (max-width: 660px) {
  .ll-ptr__row { grid-template-columns: repeat(3, 1fr); }
}

@media (max-width: 520px) {
  .lesson-lab {
    --ll-cell-w: 52px;
    padding: 12px 12px 14px;
  }
}
</style>
