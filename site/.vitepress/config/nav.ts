import type { DefaultTheme } from 'vitepress'

/* 顶栏导航。只放跨分区的入口,各分区文章由侧栏负责 */
export const nav: DefaultTheme.NavItem[] = [{ text: '标签', link: '/tags' }]
