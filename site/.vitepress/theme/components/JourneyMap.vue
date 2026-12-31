<script setup lang="ts">
import JourneyScene from './JourneyScene.vue'

defineProps<{ units: { text: string }[], names: string[], selected: number }>()
defineEmits<{ choose: [index: number] }>()

// 坐标与下方画布共用 800 × 410 的网格，路线随纸张一起缩放。
const stops = [[100, 128], [286, 88], [468, 139], [660, 96], [690, 279], [510, 317], [307, 260], [112, 313]]
const woods = [[32, 240], [150, 200], [344, 60], [532, 224], [680, 372], [734, 70], [425, 327], [203, 355]]
</script>

<template>
  <div class="map-shadow">
    <div class="trail" role="group" aria-label="旅行地图，选择单元查看章节">
      <svg class="chart" viewBox="0 0 800 410" preserveAspectRatio="none" aria-hidden="true">
        <defs>
          <pattern id="cj-grid" width="40" height="40" patternUnits="userSpaceOnUse">
            <path d="M40 0H0V40" fill="none" stroke="#895427" stroke-width=".8" opacity=".24"/>
          </pattern>
          <path id="cj-road" d="M100 128C181 142 174 60 224 70S254 96 286 88C390 67 362 174 468 139S555 64 660 96C787 110 798 227 690 279S631 297 593 289 561 329 510 317C439 300 441 213 380 241S339 276 307 260C224 198 222 344 112 313"/>
          <path id="cj-river" d="M551 -4C569 80 467 34 434 81S410 169 332 173 295 231 211 206 119 252 68 226 35 203 -10 210"/>
          <!-- 折线在纸边较深，往中间渐淡。光面与背光面的宽度随纸面起伏。 -->
          <filter id="cj-soft" x="-10%" y="-10%" width="120%" height="120%">
            <feGaussianBlur stdDeviation="4"/>
          </filter>
          <g id="cj-creases" fill="none" stroke-linecap="round">
            <path d="M209 -5Q207 36 209 78T207 157M206 183L204 214 205 243Q200 320 203 415M579 -6Q585 74 582 104L585 164M589 249Q587 311 593 359L594 417"/>
            <path opacity=".65" d="M-4 205L64 207Q119 204 151 207T222 208M249 206Q335 206 388 201L451 200M526 200Q598 192 672 195T806 188"/>
            <path opacity=".48" d="M387 0L389 38 388 75M390 161L391 199 396 240M400 330Q401 377 405 420M156 414L182 379 202 357 227 322M580 60L607 33 635 -3"/>
          </g>
          <g id="cj-trees" stroke="#4d5933" stroke-linejoin="round" stroke-width="1.4">
            <path d="M-15 1v8M3 1v9M16 0v6"/>
            <path fill="#95a36a" d="M-15-17l-7 11h4l-6 9h18l-6-9h4zM16-19L9-7h4L7 1h18l-6-8h4z"/>
            <path fill="#6e8857" d="M2-29l-9 16h5L-11 3h26L6-13h5z"/>
          </g>
          <g id="cj-peak" stroke="#85613b" stroke-width="1.6" fill="#d5b787" stroke-linejoin="round">
            <path d="M-48 10l24-30 12 14L7-35l19 27 7-8 23 27"/>
            <path fill="#fff2ce" d="M-10-9L7-35l18 26-11-6-4 5-5-10-5 8-3-3zM-34-7l10-13 10 12-9-4-4 5-1-5z"/>
            <path d="M-12-6l-12 16M26-8l13 19M4-6L-7 9M6 0L0 8M-29 2l-4 5"/>
          </g>
        </defs>
        <path fill="#a7c6b6" stroke="#609389" stroke-width="2" d="M805 175Q767 141 760 178T720 214Q671 201 662 231T621 250Q577 241 580 271T543 338Q488 339 473 380T425 420H810Z"/>
        <path stroke="#43827c" fill="none" opacity=".65" d="M799 187q-24-23-32 3t-48 33q-42-10-50 14t-47 24q-35-7-34 16t-39 71q-49 1-65 36t-22 27M566 375q6 4 12 0t12 0m139-39q5 4 10 0t10 0m-102-23q7 4 14 0t14 0"/>
        <path fill="#e4d5a1" stroke="#7a956b" d="M622 346q18-21 32-6t27 5q13 20-27 21t-32-20M753 377q6-15 21-2t-11 12z"/>
        <path fill="#acb57a" opacity=".48" d="M-4 271q20-76 77-23t62 54q18 40 53 45t81 65H-4zM309-5q-20 48 29 57t92-12L478-5zM487 196q72-36 114 11t-53 28z"/>
        <use href="#cj-river" fill="none" stroke="#789a89" stroke-width="14"/>
        <use href="#cj-river" fill="none" stroke="#b4d5c5" stroke-width="11"/>
        <path fill="url(#cj-grid)" d="M0 0H800V410H0z"/>
        <use v-for="([x,y],i) in woods" :key="i" href="#cj-trees" :x="x" :y="y"/>
        <use href="#cj-peak" x="180" y="53"/><use href="#cj-peak" x="556" y="62"/>
        <use href="#cj-peak" x="365" y="370"/><use href="#cj-peak" x="80" y="257"/>
        <use href="#cj-road" stroke="#fff0ca" stroke-width="8" fill="none" opacity=".85"/>
        <use href="#cj-road" stroke="#a44123" stroke-dasharray="6 7" stroke-linecap="round" stroke-width="3.5" fill="none"/>
        <g transform="translate(53 53)" stroke="#784727" fill="none">
          <circle r="21"/><circle r="24" stroke-dasharray="1 3" stroke-width="3"/>
          <path fill="#f9e2af" d="M0-30L6-6 30 0 6 6 0 30-6 6-30 0-6-6Z"/>
          <path fill="#a44426" d="M0 0V-30L6-6ZM0 0H30L6 6ZM0 0V30L-6 6ZM0 0H-30L-6-6Z"/>
          <circle r="3" fill="#6a4524"/>
        </g>
        <path d="M19 16H780V393H19Z" stroke="#8c5b32" stroke-width="1.4" fill="none" opacity=".62"/>
        <g filter="url(#cj-soft)">
          <use href="#cj-creases" stroke="#75411a" stroke-width="10" opacity=".14" x="4" y="4"/>
          <use href="#cj-creases" stroke="#fff9d9" stroke-width="7" opacity=".32" x="-4" y="-4"/>
          <path fill="#75411a" opacity=".12" d="M204 416L221 319 210 210 201 334ZM579 0L603 0 582 120ZM391 198L497 198 437 211Z"/>
        </g>
        <use href="#cj-creases" stroke="#75411a" stroke-width="1.2" opacity=".12"/>
        <use href="#cj-creases" stroke="#fff8d6" stroke-width="1.6" opacity=".28" x="-1.3" y="-1.3"/>
      </svg>
      <button v-for="(group, i) in units" :key="group.text" :style="{ left: stops[i][0] / 8 + '%', top: stops[i][1] / 410 * 100 + '%' }"
        :aria-pressed="i === selected" :aria-label="`单元${i + 1} ${group.text}`" @click="$emit('choose', i)">
        <JourneyScene :unit="i + 1" />
        <span><b>0{{ i + 1 }}</b> {{ names[i] }}</span>
      </button>
    </div>
  </div>
</template>

<style scoped>
.map-shadow { min-width: 0; filter: drop-shadow(1px 4px 2px #4a311734) drop-shadow(0 9px 11px #57301517); }
.trail {
  position: relative; isolation: isolate; width: 100%; aspect-ratio: 800 / 410; min-height: 300px;
  color: #46361f; background: radial-gradient(ellipse, #f9eac4 25%, #ebd3a0 76%, #c89b5e);
  clip-path: polygon(.4% 1.6%, 11% 1.4%, 12% 1.9%, 26% .4%, 48% 1.8%, 72.5% .2%, 88% 1.2%, 89% 1.7%, 100% 1.4%, 99.5% 34%, 99% 35%, 99.8% 37%, 99.6% 60%, 100% 98%, 74% 97.6%, 50% 99%, 25.5% 97.7%, 1% 99%, .2% 70%, .8% 69%, .1% 67%, .4% 51%, 1.1% 50%, 0 49%);
}
.chart, .trail::before, .trail::after { position: absolute; inset: 0; width: 100%; height: 100%; pointer-events: none; }
.trail::before { content: ''; background: url('../art/paper.svg'); opacity: .28; mix-blend-mode: multiply; }
.trail::after {
  content: ''; box-shadow: inset 0 0 22px #6b3a1238;
}
button { position: absolute; width: 17%; transform: translate(-50%,-50%); border-radius: 4px; line-height: 1.5; }
button svg { width: 86%; margin: auto; border: 2px solid #f9ebc7; outline: 1px solid #77502889; border-radius: 2px; box-shadow: 1px 3px 3px #532e1440; transform: rotate(-3deg); }
button:nth-of-type(even) svg { transform: rotate(3deg); }
button span { display: inline-block; margin-top: 5px; padding: 1px 6px; background: #f8edcf; box-shadow: 1px 2px 2px #57311429; border-radius: 2px; white-space: nowrap; font-size: 14px; font-weight: 650; }
b { color: #933b21; font: bold 13px var(--vp-font-family-mono); }
button:hover svg, button[aria-pressed=true] svg { outline: 2px solid #a63b20; transform: translateY(-3px); }
button[aria-pressed=true] span { background: #9f391f; color: #fff4da; }
button[aria-pressed=true] b { color: inherit; }
button[aria-pressed=true]::after { content: ''; position: absolute; left: 48%; top: -11px; width: 12px; height: 12px; border-radius: 50%; background: radial-gradient(circle at 35% 30%, #ffd0a2 5%, #cb4224 40%, #86271a 80%); box-shadow: 1px 3px 2px #52261166; }
.dark .trail { background: radial-gradient(ellipse, #edd3a1 24%, #d2af77 80%, #a67948); }
.dark .chart { filter: sepia(.15) brightness(.88); }
@media (max-width: 600px) {
  .trail { aspect-ratio: 1.55; min-height: 254px; }
  button { width: 21%; }
  button svg { width: 81%; }
  button[aria-pressed=true]::after { width: 9px; height: 9px; top: -8px; }
  button span { padding: 1px 3px; font-size: clamp(10px, 2.9vw, 13px); }
  button b { display: block; font-size: 10px; line-height: 1.25; }
}
</style>
