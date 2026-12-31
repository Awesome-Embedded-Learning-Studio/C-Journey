<script setup lang="ts">
import { ref, watch } from 'vue'
import { useData } from 'vitepress'
import JourneyScene from './JourneyScene.vue'
defineProps<{ unit: number }>()

const { isDark } = useData()
const lampOn = ref(isDark.value)
watch(isDark, dark => { lampOn.value = dark })

function sway(event: Event) {
  if (matchMedia('(prefers-reduced-motion: reduce)').matches) return
  const target = event.currentTarget as SVGGElement
  const art = target.querySelector<SVGGElement>('.swing')!
  const angle = target.classList.contains('plant') ? 13 : 8
  art.getAnimations().forEach(animation => animation.cancel())
  art.animate([0, -1, .68, -.4, .2, 0].map(scale => ({
    transform: `rotate(${scale * angle}deg)`, easing: 'ease-in-out',
  })), { duration: 870 })
}
</script>

<template>
  <div class="cj-stage">
    <template v-if="unit <= 1">
      <!-- 窗外与地图共用同一幅昼夜山景。 -->
      <div class="window"><i /></div>
      <svg class="left" viewBox="0 0 100 109" shape-rendering="crispEdges">
        <path fill="var(--ink)" d="M0 62h84v8h-5v39h-7V70H0z"/>
        <path fill="var(--wood)" d="M0 63h82v4H0zm0 7h67v4H0zm73 0h4v39h-4z"/>
        <path fill="var(--gold)" d="M0 63h81v1H0zm0 7h66v1H0z"/>
        <!-- 盆栽、横放的几本书和桌灯 -->
        <g class="plant" role="button" tabindex="0" aria-label="轻触盆栽"
          @click.stop="sway" @keydown.enter.prevent="sway" @keydown.space.prevent="sway">
          <rect width="41" height="62" fill="transparent" />
          <g class="swing">
            <path fill="var(--leaf)" d="M17 46V32h-6v-3H6v-4H3v-8h6v3h6v4h4v7h2V16h-3V7h4V2h4v7h3v10h-4v13h3v-7h4v-4h8v6h-4v5h-5v3h-6v11z"/>
            <path fill="var(--sage)" d="M17 42v-6H9v-3H0v6h6v2h8v2h5zm7-24v-6h-2V7h2V5h1v13zm5 14v-5h4v-4h5v2h-3v4h-3v3z"/>
          </g>
          <path fill="var(--ink)" d="M7 42h27v6h-3v11h-3v3H13v-3h-3V48H7z"/>
          <path fill="var(--clay)" d="M9 43h23v3H9zm3 5h17v10h-3v2H15v-2h-3z"/>
          <path fill="var(--gold)" d="M11 43h15v1H11zm3 5h3v9h-3z"/>
        </g>
        <path fill="var(--leaf)" d="M38 55h34v7H38z"/><path fill="var(--clay)" d="M41 48h32v7H41z"/>
        <path fill="var(--page)" d="M39 57h28v3H39zm6-7h27v3H45z"/>
        <defs>
          <radialGradient id="cj-lamplight">
            <stop stop-color="#fff6ae"/><stop offset=".5" stop-color="#ffbd48" stop-opacity=".55"/>
            <stop offset="1" stop-color="#ffad43" stop-opacity="0"/>
          </radialGradient>
        </defs>
        <ellipse class="halo" :class="{ lit: lampOn }" cx="57" cy="31" rx="40" ry="36" fill="url(#cj-lamplight)" />
        <g class="lamp" role="button" tabindex="0" aria-label="台灯" :aria-pressed="lampOn"
          @click.stop="lampOn = !lampOn" @keydown.enter.prevent="lampOn = !lampOn" @keydown.space.prevent="lampOn = !lampOn">
          <rect x="42" y="12" width="31" height="36" fill="transparent"/>
          <path fill="var(--ink)" d="M49 45h14v3H49zm5-2h5v2h-5zm2-25h2v26h-2z"/>
          <path class="bulb" d="M53 23h8v10h-2v2h-4v-2h-2z"/>
          <path fill="var(--ink)" d="M50 14h14v4h2v5h2v4h2v3H44v-3h2v-4h2v-5h2z"/>
          <path fill="var(--gold)" d="M51 16h12v4h2v5h2v3H47v-3h2v-5h2z"/>
          <path fill="var(--lamp)" d="M52 16h6v4h-2v4h-1v4h-6v-3h1v-5h2z"/>
        </g>
      </svg>
      <svg class="right" viewBox="0 0 100 198" shape-rendering="crispEdges">
        <!-- 书架和墙上的旅行纪念照 -->
        <g class="picture" role="button" tabindex="0" aria-label="轻摇挂画"
          @click.stop="sway" @keydown.enter.prevent="sway" @keydown.space.prevent="sway">
          <g class="swing">
            <path fill="var(--ink)" d="M51 24h4v4h-4zM30 45h46v33H30zM51 27h2v3h-2zm-4 3h4v3h-4zm-4 3h4v3h-4zm-4 3h4v3h-4zm-4 3h4v3h-4zm-4 3h4v3h-4zm23-15h2v3h-2zm2 3h4v3h-4zm4 3h4v3h-4zm4 3h4v3h-4zm4 3h4v3h-4zm4 3h4v3h-4z"/>
            <path fill="var(--page)" d="M32 47h42v29H32z"/><path fill="var(--sage)" d="M35 50h36v23H35z"/>
            <path fill="var(--lamp)" d="M58 54h6v6h-6z"/>
            <path fill="var(--leaf)" d="M35 65h5v-3h4v-4h5v4h4v4h5v2h4v-4h5v-2h4v11H35z"/>
          </g>
        </g>
        <path fill="var(--ink)" d="M17 111h83v87H22v-80h-5z"/>
        <path fill="var(--wood)" d="M19 112h81v4H19zm5 6h4v80h-4zm6 31h70v4H30zm0 40h70v5H30z"/>
        <path fill="var(--gold)" d="M19 112h81v1H19zm5 6h1v79h-1zm6 31h70v1H30zm0 40h70v1H30z"/>
        <g v-for="row in [0,1]" :key="row" :transform="`translate(0 ${row * 40})`">
          <path fill="var(--leaf)" d="M31 125h7v24h-7zm24-5h7v29h-7zm32 9h7v20h-7z"/>
          <path fill="var(--clay)" d="M39 122h8v27h-8zm34 4h6v23h-6zm22-1h5v24h-5z"/>
          <path fill="var(--page)" d="M48 127h5v22h-5zm15-4h9v26h-9zm17 0h6v26h-6z"/>
          <path fill="var(--gold)" d="M31 128h7v2h-7zm8-3h8v1h-8zm0 2h8v1h-8zm16-4h7v2h-7zm18 6h6v4h-6zm14 4h7v1h-7zm0 2h7v1h-7z"/>
        </g>
        <!-- 橘猫在书架上打盹 -->
        <g class="sleeping-cat">
          <path fill="var(--ink)" d="M32 110v-6h4V92h3v3h4v2h7v-2h3v-3h3v6h4v-3h16v3h5v4h3v5h4v4H32z"/>
          <path fill="var(--clay)" d="M34 109v-4h4v-9h2v2h4v1h7v-2h3v4h7v-3h15v2h4v4h2v5z"/>
          <path fill="var(--page)" d="M38 106h4v-2h6v2h7v3H38zm26-8h3v5h-3zm6 0h3v6h-3z"/>
          <path fill="var(--ink)" d="M40 103h3v1h-3zm8 0h3v1h-3zm-4 3h2v1h-2z"/>
        </g>
        <g class="snores" fill="var(--clay)">
          <path d="M35 87h6v2h-2v2h-2v1h4v2h-6v-3h2v-2h-2z"/>
          <path d="M35 87h6v2h-2v2h-2v1h4v2h-6v-3h2v-2h-2z"/>
        </g>
      </svg>
    </template>
    <template v-else>
      <JourneyScene :unit="unit" class="stop left" />
    </template>
  </div>
</template>

<style scoped>
.cj-stage {
  --ink: #78452b; --wood: #cb8853; --gold: #f9bc6f; --page: #fff3cf; --clay: #dc7536;
  --leaf: #557863; --sage: #97b395; --lamp: #ffe190; --wall: #f4dcad; --floor: #c18a53;
  --edge: clamp(135px, (100vw - var(--vp-sidebar-width)) / 2 - 400px, 290px);
  display: none; position: fixed; inset: var(--vp-nav-height) 0 0 var(--vp-sidebar-width);
  /* 背景不接收点击，家具在容器留白之上，正文仍然排在家具前面。 */
  pointer-events: none; overflow: hidden; z-index: 0;
  background: repeating-linear-gradient(90deg, #8b4b1b0c 0 2px, transparent 2px 44px), linear-gradient(transparent, var(--wall));
  mask-image: linear-gradient(90deg, #000 0, #000 calc(var(--edge) * .58), transparent var(--edge), transparent calc(100% - var(--edge)), #000 calc(100% - var(--edge) * .58));
}
.dark .cj-stage {
  --ink: #261c22; --wood: #94624b; --gold: #bd8251; --clay: #e59a54; --page: #ffce92;
  --leaf: #52776d; --sage: #7e888b; --lamp: #ffdc83; --wall: #53404a; --floor: #7f5244;
}
.cj-stage::after { content: ''; position: absolute; inset: 91% 0 0; background: repeating-linear-gradient(0deg, transparent 0 21px, #5c310f22 21px 23px), var(--floor); border-top: 5px solid var(--ink); opacity: .35; }
.left, .right { position: absolute; bottom: 6%; width: var(--edge); z-index: 1; opacity: .78; }
.left { left: 0; }
.right { right: 0; }
.window {
  position: absolute; left: -9px; bottom: calc(6% + var(--edge) * 1.06); width: calc(var(--edge) * .76);
  aspect-ratio: 1 / 1.3; background: var(--cj-hills) 51% 0 / 255% auto; image-rendering: pixelated;
  border: 5px solid var(--wood); box-shadow: 0 0 0 3px var(--ink), inset 0 0 0 2px var(--ink); opacity: .68;
}
.window::before, .window::after, .window i { content: ''; position: absolute; background: var(--wood); box-shadow: 0 0 0 2px var(--ink); }
.window::before { inset: 0 47% 0 auto; width: 4px; }
.window::after { inset: 42% 0 auto; height: 4px; }
.window i { inset: 100% -12px auto 0; height: 7px; }
.cj-stage [role=button] { pointer-events: auto; cursor: pointer; touch-action: manipulation; }
.cj-stage [role=button]:hover { filter: brightness(1.14); }
.cj-stage [role=button]:focus:not(:focus-visible) { outline: none; }
.cj-stage [role=button]:focus-visible { outline: 1px dashed var(--vp-c-brand-1); outline-offset: 2px; }
.plant .swing { transform-origin: 21px 43px; }
.picture .swing { transform-origin: 53px 26px; }
.halo, .snores path { opacity: 0; }
.halo.lit { opacity: 1; }
.bulb { fill: var(--wood); }
.lamp[aria-pressed=true] { --lamp: #fffac6; --gold: #ffd061; }
.lamp[aria-pressed=true] .bulb { fill: #fffbd5; }
@media (prefers-reduced-motion: no-preference) {
  .halo { transition: opacity .25s; }
  .sleeping-cat { transform-origin: 60px 111px; animation: breathe 3.6s ease-in-out infinite; }
  .snores path { animation: snore 7.2s ease-out infinite; transform-origin: 38px 93px; }
  .snores path + path { animation-delay: .85s; }
  @keyframes breathe { 50% { transform: scaleY(1.09); } }
  @keyframes snore {
    0% { transform: translate(-2px, 4px) scale(.55); }
    10%, 24% { opacity: 1; }
    43%, 100% { opacity: 0; transform: translate(-14px, -13px) scale(1.15); }
  }
}
.cj-stage .stop { height: 40%; object-fit: cover; width: 100%; mask-image: linear-gradient(transparent, #000 35%); }
@media screen and (min-width: 960px) {
  html[data-reading=talk] .cj-stage { display: block; }
}
@media (max-width: 1240px) { .cj-stage { opacity: .32; } }
@media (max-height: 660px) { .window { display: none; } }
</style>
