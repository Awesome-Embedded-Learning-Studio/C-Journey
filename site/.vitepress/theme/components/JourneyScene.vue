<script setup>
// C-Journey 章节插画:暖色像素风小场景,SSR 安全,无依赖。
// props: unit = 1..8 选场景;class 透传到根 SVG。颜色走 CSS 变量,.dark 下变日夜。
import { computed } from 'vue'

const props = defineProps({
  unit: { type: Number, required: true },
})

const scenes = {
  1: [ // 书房:书桌、显示器、书架
    { x: 18, y: 40, w: 52, h: 4, c: 'wood' }, { x: 20, y: 44, w: 4, h: 22, c: 'wood2' },
    { x: 64, y: 44, w: 4, h: 22, c: 'wood2' }, { x: 32, y: 30, w: 22, h: 10, c: 'dark' },
    { x: 34, y: 32, w: 18, h: 6, c: 'screen' }, { x: 41, y: 40, w: 4, h: 4, c: 'dark' },
    { x: 120, y: 16, w: 30, h: 50, c: 'wood' }, { x: 122, y: 26, w: 26, h: 2, c: 'wood2' },
    { x: 122, y: 40, w: 26, h: 2, c: 'wood2' }, { x: 124, y: 18, w: 3, h: 8, c: 'accent' },
    { x: 128, y: 18, w: 3, h: 8, c: 'accent2' }, { x: 132, y: 18, w: 3, h: 8, c: 'accent' },
    { x: 124, y: 32, w: 3, h: 8, c: 'accent2' }, { x: 129, y: 32, w: 4, h: 8, c: 'accent' },
    { x: 136, y: 32, w: 3, h: 8, c: 'accent2' }, { x: 124, y: 44, w: 4, h: 8, c: 'accent' },
    { x: 130, y: 44, w: 3, h: 8, c: 'accent2' },
  ],
  2: [ // 杂货铺:遮阳棚、柜台、货罐
    { x: 20, y: 20, w: 60, h: 6, c: 'accent' }, { x: 28, y: 20, w: 10, h: 6, c: 'cream' },
    { x: 48, y: 20, w: 10, h: 6, c: 'cream' }, { x: 22, y: 26, w: 4, h: 14, c: 'wood2' },
    { x: 72, y: 26, w: 4, h: 14, c: 'wood2' }, { x: 24, y: 52, w: 52, h: 4, c: 'wood' },
    { x: 24, y: 56, w: 4, h: 10, c: 'wood2' }, { x: 72, y: 56, w: 4, h: 10, c: 'wood2' },
    { x: 30, y: 44, w: 8, h: 8, c: 'accent2' }, { x: 40, y: 44, w: 8, h: 8, c: 'accent' },
    { x: 50, y: 46, w: 6, h: 6, c: 'cream' }, { x: 58, y: 44, w: 8, h: 8, c: 'accent2' },
    { x: 96, y: 24, w: 24, h: 2, c: 'wood2' }, { x: 96, y: 40, w: 24, h: 2, c: 'wood2' },
    { x: 100, y: 18, w: 5, h: 6, c: 'accent' }, { x: 108, y: 18, w: 5, h: 6, c: 'accent2' },
    { x: 100, y: 34, w: 5, h: 6, c: 'accent2' }, { x: 108, y: 34, w: 5, h: 6, c: 'accent' },
  ],
  3: [ // 林间路牌:路牌、树、小径
    { x: 70, y: 40, w: 4, h: 26, c: 'wood2' }, { x: 56, y: 34, w: 32, h: 8, c: 'wood' },
    { x: 60, y: 37, w: 10, h: 2, c: 'cream' }, { x: 74, y: 37, w: 10, h: 2, c: 'cream' },
    { x: 24, y: 20, w: 10, h: 30, c: 'tree' }, { x: 16, y: 8, w: 26, h: 16, c: 'leaf' },
    { x: 118, y: 26, w: 8, h: 24, c: 'tree' }, { x: 110, y: 16, w: 24, h: 14, c: 'leaf' },
    { x: 44, y: 30, w: 20, h: 10, c: 'leaf' }, { x: 90, y: 34, w: 14, h: 8, c: 'leaf' },
  ],
  4: [ // 木工作坊:工作台、木料堆、挂具
    { x: 30, y: 42, w: 44, h: 4, c: 'wood' }, { x: 32, y: 46, w: 4, h: 20, c: 'wood2' },
    { x: 68, y: 46, w: 4, h: 20, c: 'wood2' }, { x: 38, y: 38, w: 14, h: 4, c: 'accent' },
    { x: 52, y: 36, w: 10, h: 6, c: 'accent2' }, { x: 96, y: 46, w: 26, h: 4, c: 'wood2' },
    { x: 96, y: 50, w: 26, h: 4, c: 'wood' }, { x: 96, y: 54, w: 26, h: 4, c: 'wood2' },
    { x: 120, y: 54, w: 4, h: 12, c: 'wood' }, { x: 40, y: 16, w: 2, h: 10, c: 'dark' },
    { x: 38, y: 26, w: 6, h: 4, c: 'wood2' }, { x: 52, y: 16, w: 2, h: 8, c: 'dark' },
    { x: 50, y: 24, w: 6, h: 4, c: 'accent2' }, { x: 100, y: 18, w: 18, h: 10, c: 'wood' },
    { x: 100, y: 22, w: 18, h: 2, c: 'wood2' },
  ],
  5: [ // 图书馆:高大书架、长桌、吊灯
    { x: 12, y: 10, w: 26, h: 56, c: 'wood' },   // 左书架
    { x: 14, y: 24, w: 22, h: 2, c: 'wood2' },
    { x: 14, y: 40, w: 22, h: 2, c: 'wood2' },
    { x: 14, y: 54, w: 22, h: 2, c: 'wood2' },
    { x: 16, y: 14, w: 3, h: 8, c: 'accent' }, { x: 21, y: 14, w: 3, h: 8, c: 'accent2' },
    { x: 26, y: 14, w: 4, h: 8, c: 'accent' },  { x: 16, y: 28, w: 3, h: 10, c: 'accent2' },
    { x: 22, y: 28, w: 4, h: 10, c: 'accent' }, { x: 16, y: 44, w: 4, h: 8, c: 'accent' },
    { x: 23, y: 44, w: 3, h: 8, c: 'accent2' },
    { x: 12, y: 56, w: 2, h: 10, c: 'dark' },
    { x: 50, y: 48, w: 44, h: 4, c: 'wood' },    // 长桌
    { x: 52, y: 52, w: 4, h: 14, c: 'wood2' }, { x: 88, y: 52, w: 4, h: 14, c: 'wood2' },
    { x: 60, y: 44, w: 8, h: 4, c: 'accent' },   // 桌上书
    { x: 70, y: 42, w: 6, h: 6, c: 'accent2' },
    { x: 106, y: 10, w: 26, h: 56, c: 'wood' },  // 右书架
    { x: 108, y: 26, w: 22, h: 2, c: 'wood2' }, { x: 108, y: 42, w: 22, h: 2, c: 'wood2' },
    { x: 110, y: 14, w: 4, h: 10, c: 'accent2' }, { x: 117, y: 14, w: 3, h: 10, c: 'accent' },
    { x: 110, y: 30, w: 3, h: 10, c: 'accent' },  { x: 116, y: 30, w: 4, h: 10, c: 'accent2' },
    { x: 110, y: 46, w: 4, h: 8, c: 'accent2' },  { x: 117, y: 46, w: 3, h: 8, c: 'accent' },
  ],
  6: [ // 邮局:柜台、信格、邮筒
    { x: 16, y: 14, w: 44, h: 26, c: 'wood' }, { x: 20, y: 18, w: 8, h: 6, c: 'wood2' },
    { x: 30, y: 18, w: 8, h: 6, c: 'wood2' }, { x: 40, y: 18, w: 8, h: 6, c: 'wood2' },
    { x: 50, y: 18, w: 6, h: 6, c: 'wood2' }, { x: 20, y: 26, w: 8, h: 6, c: 'wood2' },
    { x: 30, y: 26, w: 8, h: 6, c: 'wood2' }, { x: 40, y: 26, w: 8, h: 6, c: 'wood2' },
    { x: 50, y: 26, w: 6, h: 6, c: 'wood2' }, { x: 21, y: 20, w: 5, h: 3, c: 'cream' },
    { x: 41, y: 20, w: 5, h: 3, c: 'cream' }, { x: 31, y: 28, w: 5, h: 3, c: 'accent' },
    { x: 22, y: 44, w: 40, h: 4, c: 'wood' }, { x: 24, y: 48, w: 4, h: 18, c: 'wood2' },
    { x: 56, y: 48, w: 4, h: 18, c: 'wood2' }, { x: 32, y: 40, w: 6, h: 4, c: 'cream' },
    { x: 42, y: 40, w: 6, h: 4, c: 'accent' }, { x: 96, y: 26, w: 18, h: 18, c: 'accent' },
    { x: 94, y: 22, w: 22, h: 5, c: 'accent2' }, { x: 102, y: 30, w: 5, h: 7, c: 'dark' },
    { x: 100, y: 44, w: 10, h: 22, c: 'accent2' }, { x: 128, y: 30, w: 12, h: 2, c: 'wood2' },
  ],
  7: [ // 档案室:档案柜、纸箱、顶灯
    { x: 14, y: 16, w: 24, h: 50, c: 'wood2' }, { x: 14, y: 28, w: 24, h: 2, c: 'dark' },
    { x: 14, y: 42, w: 24, h: 2, c: 'dark' }, { x: 14, y: 56, w: 24, h: 2, c: 'dark' },
    { x: 24, y: 22, w: 4, h: 2, c: 'accent' }, { x: 24, y: 36, w: 4, h: 2, c: 'accent' },
    { x: 24, y: 50, w: 4, h: 2, c: 'accent' }, { x: 42, y: 16, w: 24, h: 50, c: 'wood2' },
    { x: 42, y: 28, w: 24, h: 2, c: 'dark' }, { x: 42, y: 42, w: 24, h: 2, c: 'dark' },
    { x: 42, y: 56, w: 24, h: 2, c: 'dark' }, { x: 52, y: 22, w: 4, h: 2, c: 'accent' },
    { x: 52, y: 36, w: 4, h: 2, c: 'accent' }, { x: 78, y: 52, w: 20, h: 14, c: 'accent' },
    { x: 78, y: 48, w: 20, h: 4, c: 'accent2' }, { x: 84, y: 40, w: 12, h: 8, c: 'accent2' },
    { x: 110, y: 58, w: 22, h: 8, c: 'accent' }, { x: 114, y: 54, w: 14, h: 4, c: 'cream' },
  ],
  8: [ // 火车站:站台、车厢、站钟
    { x: 0, y: 34, w: 160, h: 3, c: 'dark' }, { x: 6, y: 16, w: 56, h: 18, c: 'accent' },
    { x: 6, y: 12, w: 56, h: 4, c: 'accent2' }, { x: 12, y: 22, w: 8, h: 6, c: 'screen' },
    { x: 24, y: 22, w: 8, h: 6, c: 'screen' }, { x: 36, y: 22, w: 8, h: 6, c: 'screen' },
    { x: 48, y: 22, w: 8, h: 6, c: 'screen' }, { x: 14, y: 34, w: 6, h: 4, c: 'dark' },
    { x: 46, y: 34, w: 6, h: 4, c: 'dark' }, { x: 70, y: 40, w: 90, h: 4, c: 'floor' },
    { x: 96, y: 18, w: 2, h: 28, c: 'dark' }, { x: 90, y: 10, w: 14, h: 10, c: 'cream' },
    { x: 96, y: 12, w: 2, h: 4, c: 'dark' }, { x: 120, y: 16, w: 2, h: 26, c: 'dark' },
    { x: 116, y: 10, w: 10, h: 6, c: 'lamp' }, { x: 36, y: 46, w: 20, h: 8, c: 'wood' },
    { x: 38, y: 54, w: 3, h: 12, c: 'wood2' }, { x: 51, y: 54, w: 3, h: 12, c: 'wood2' },
  ],
}

const blocks = computed(() => scenes[props.unit] || scenes[1])

// 色板:亮色是白天,.dark 覆盖为夜晚(screen 变屏光,lamp 变灯亮)
const palette = {
  wood: 'var(--jx-wood)', wood2: 'var(--jx-wood2)', dark: 'var(--jx-dark)',
  accent: 'var(--jx-accent)', accent2: 'var(--jx-accent2)', cream: 'var(--jx-cream)',
  leaf: 'var(--jx-leaf)', tree: 'var(--jx-tree)', screen: 'var(--jx-screen)',
  lamp: 'var(--jx-lamp)', floor: 'var(--jx-floor)',
}

// 橘猫:坐姿,场景间的共同住客
const catAt = { 1: [94, 59], 2: [82, 59], 3: [116, 59], 4: [12, 59], 5: [58, 59], 6: [128, 59], 7: [104, 59], 8: [78, 59] }
const catPos = computed(() => catAt[props.unit] || catAt[1])
</script>

<template>
  <svg
    class="journey-scene"
    viewBox="0 0 160 80"
    aria-hidden="true" shape-rendering="crispEdges" role="presentation"
  >
    <rect class="jx-wall" x="0" y="0" width="160" height="66" :class="'room-' + unit" />
    <rect class="jx-floorband" x="0" y="66" width="160" height="14" />
    <path fill="#653415" opacity=".25" d="M0 63h160v4H0zm6 9h25v1H6zm52-2h20v1H58zm62 5h40v1h-40z"/>
    <g v-if="[2,3,8].includes(unit)">
      <path fill="#fff3c9" d="M9 9h9V6h11v4h8v3H9zm83 6h7v-4h16v4h5v3H92z"/>
      <path fill="#789976" d="M0 45h10v-6h12v3h13v6h31v-5h16v-5h16v3h15v-5h12v-6h18v4h17v32H0z"/>
      <path fill="#416d57" d="M0 53h16v5h50v-5h27v-3h15v5h12v-3h26v-6h14v20H0z"/>
      <path v-if="unit === 3" fill="#deb86e" d="M84 45h8v5h-9v4h-6v4h16v4h12v5h9v5h10v8H76v-6h10v-6h-8v-5H65v-9h9v-5h10z"/>
    </g>
    <g v-else>
      <path fill="#764928" opacity=".2" d="M0 5h160v3H0zm0 48h160v2H0zM6 0h4v66H6zm144 0h4v66h-4z"/>
      <path fill="#bd8661" d="M96 58h12v8H96z"/>
      <path fill="#547b54" d="M100 58v-4h-5v-5h5v3h2v-9h4v9h5v4h-6v2z"/>
    </g>

    <!-- 场景色块 -->
    <rect
      v-for="(b, i) in blocks"
      :key="i"
      :x="b.x" :y="b.y" :width="b.w" :height="b.h"
      :fill="palette[b.c]"
    />

    <!-- 窗:白天透天光,夜里亮灯 -->
    <g v-if="![2,3,8].includes(unit)" :transform="unit === 1 ? 'translate(-63, 9) scale(1.1)' : 'translate(-3, 0)'">
      <rect x="136" y="8" width="20" height="16" :fill="palette.dark" />
      <rect class="jx-window" x="138" y="10" width="16" height="12" />
      <rect x="145" y="10" width="2" height="12" :fill="palette.dark" />
      <rect x="138" y="15" width="16" height="2" :fill="palette.dark" />
    </g>

    <!-- 灯串: 图书馆/档案/车站挂顶灯 -->
    <g v-if="unit === 5 || unit === 7 || unit === 8">
      <rect x="76" y="0" width="2" height="8" :fill="palette.dark" />
      <rect class="jx-lampshade" x="72" y="8" width="10" height="5" />
      <rect class="jx-window" x="75" y="13" width="4" height="3" />
    </g>

    <g v-if="unit === 1">
      <path fill="#714632" d="M26 17h32v24H26z"/><path fill="#ffbd71" d="M28 19h28v20H28z"/>
      <path fill="#2b4a48" d="M30 21h24v15H30z"/><path fill="#f5cb81" d="M34 24h3v2h2v2h-2v2h-3v-2h2v-2h-2zm7 6h6v2h-6z"/>
    </g>
    <path v-if="unit === 6" fill="#fff0cf" d="M97 35h16v8H97zM64 29h16v11H64z"/>
    <!-- 橘猫 -->
    <g :transform="`translate(${catPos[0]}, ${catPos[1]})`">
      <path fill="#67391f" d="M-5 11h5V6h3V3h2v-9h3v3h6v-3h3V5h-2v10H-5z"/>
      <path fill="#ef963e" d="M-4 12h6V7h3V5h2v-8h1v2h7v5h-2v9H-4z"/>
      <path fill="#ffe5ad" d="M10 2h5v3h-2v8h-3zm-7 9h3v2H3z"/>
      <path fill="#4b3227" d="M12 0h2v2h-2z"/>
    </g>
  </svg>
</template>

<style scoped>
.journey-scene {
  display: block;
  width: 100%;
  height: auto;
  --jx-wood: #b07a4a;
  --jx-wood2: #8a5a33;
  --jx-dark: #4a3428;
  --jx-accent: #e8913a;
  --jx-accent2: #c96f2c;
  --jx-cream: #f2e4c8;
  --jx-leaf: #7ba05a;
  --jx-tree: #6b4f35;
  --jx-screen: #f7d98c;
  --jx-lamp: #5a4632;
  --jx-floor: #a98c6a;
}
.journey-scene .jx-wall { fill: #f8e5be; }
.journey-scene .room-2 { fill: #eed0ae; }
.journey-scene .room-3 { fill: #cde3d8; }
.journey-scene .room-4 { fill: #e3c29c; }
.journey-scene .room-5 { fill: #dfd9bd; }
.journey-scene .room-6 { fill: #efd6c3; }
.journey-scene .room-7 { fill: #cbd2c4; }
.journey-scene .room-8 { fill: #f4c99f; }
.journey-scene .jx-floorband { fill: #c8a878; }
.journey-scene .jx-window { fill: #bcd8e8; }
.journey-scene .jx-lampshade { fill: #5a4632; }

/* 夜晚: 墙与地面变深, 窗和灯变亮 */
.dark .journey-scene {
  --jx-wood: #7a5638;
  --jx-wood2: #5c3f28;
  --jx-dark: #2b2018;
  --jx-accent: #d98a3c;
  --jx-accent2: #a86228;
  --jx-cream: #c9b48e;
  --jx-leaf: #4a6438;
  --jx-tree: #4a3a2a;
  --jx-screen: #ffd98a;
  --jx-lamp: #ffd98a;
  --jx-floor: #6e5a42;
}
.dark .journey-scene .jx-wall { fill: #463847; }
.dark .journey-scene .jx-floorband { fill: #68513c; }
.dark .journey-scene .jx-window { fill: #ffcf6e; }
.dark .journey-scene .jx-lampshade { fill: #8a6a3a; }
</style>
