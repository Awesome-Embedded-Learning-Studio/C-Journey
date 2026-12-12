#ifndef LIST_H
#define LIST_H

/*
 * 一个能装 int 的动态数组。
 * data 指着装数的内存，size 记着装了几个，capacity 记着那块内存能装几个。
 * 三个成员由 list.c 维护，调用的人通过下面的函数使用列表。
 */
struct list {
    int* data;
    int size;
    int capacity;
};

/*
 * 新建一个空列表。
 * 成功时交回一个指针，内存不够时交回 NULL。
 * 交回来的列表归你管，用完要交给 list_free。
 */
struct list* list_new(void);

/*
 * 把列表整个还回去：data 那块内存和列表自己那块内存，一块还一次。
 * 传 NULL 进来什么也不做。
 * 还过一次的列表不能再还第二次，指针也不能再拿去用。
 */
void list_free(struct list* l);

/*
 * 往末尾放一个数。l 不能是 NULL。
 * 成功时交回 1，失败时交回 0。
 * 失败时列表保持原样，原来的数一个都不动。
 * 放进去的是 value 的一份拷贝，你那边改它不影响列表。
 */
int list_push(struct list* l, int value);

/*
 * 在第 index 个位置插进去一个数，原来从 index 起的数往后挪。
 * index 可以等于 size，那就等于放到末尾。
 * 成功时交回 1，index 越界或内存不够时交回 0，列表保持原样。l 不能是 NULL。
 */
int list_insert(struct list* l, int index, int value);

/*
 * 读第 index 个数，下标从 0 数起。l 不能是 NULL。
 * index 越界时交回 0。
 */
int list_get(const struct list* l, int index);

/*
 * 交回列表里现在有几个数。l 不能是 NULL。
 * 空列表交回 0。
 */
int list_size(const struct list* l);

#endif
