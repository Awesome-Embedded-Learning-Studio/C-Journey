#ifndef DLIST_H
#define DLIST_H

/*
 * 一个能装 double 的动态数组。
 * data 指着装数的内存，size 记着装了几个，capacity 记着那块内存能装几个。
 * 三个成员由 dlist.c 维护，调用的人通过下面的函数使用列表。
 */
struct dlist {
    double* data;
    int size;
    int capacity;
};

/*
 * 新建一个空列表。
 * 成功时交回一个指针，内存不够时交回 NULL。
 * 交回来的列表归您管，用完要交给 dlist_free。
 */
struct dlist* dlist_new(void);

/*
 * 把列表整个还回去：data 那块内存和列表自己那块内存，一块还一次。
 * 传 NULL 进来什么也不做。
 * 还过一次的列表不能再还第二次，指针也不能再拿去用。
 */
void dlist_free(struct dlist* l);

/*
 * 往末尾放一个数。l 不能是 NULL。
 * 成功时交回 1，失败时交回 0。
 * 失败时列表保持原样，原来的数一个都不动。
 * 放进去的是 value 的一份拷贝，您那边改它不影响列表。
 */
int dlist_push(struct dlist* l, double value);

/*
 * 读第 index 个数，下标从 0 数起。l 不能是 NULL。
 * index 越界时交回 0.0。0.0 也可能是列表里合法的数，
 * 分不出是数还是越界，下标得由调用的人守住。
 */
double dlist_get(const struct dlist* l, int index);

/*
 * 交回列表里现在有几个数。l 不能是 NULL。
 * 空列表交回 0。
 */
int dlist_size(const struct dlist* l);

#endif
