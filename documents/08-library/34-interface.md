---
title: "这个库对外承诺什么"
description: "把每次都要重写的动态数组收进 list.h 和 list.c，用头文件写清每个函数收什么、交回什么、失败时怎么办，再照着它写出实现。"
chapter: 34
order: 34
tags: [library, api-design]
difficulty: beginner
platform: host
c_standard: 17
---

# 这个库对外承诺什么

这一章默认你会用指针、malloc 和 struct，你也会把程序分成几个源文件，头文件你也写过。这次你把这些零散的活收进一个小库：一个能装整数的动态数组。这一章你把五条声明一条条写出来，每个函数收的东西、交回的东西、失败时的办法，你都写清楚，你再照着它们把 list.c 补上，我再让一个 main 用上它。

## 每写一个新程序，我都要重写一遍

你在[第 27 章](../06-pointers/27-malloc.md)里学会了用 malloc 按人数要内存。会变长的数组我写过很多遍：要装几个数，写代码的时候还不知道，放满了就再要一块更大的，把旧数搬了过去，再把旧地方还掉了。

这些行我每换一个程序都要重写一遍。写到第三遍的时候，我改了一处，另一处的旧代码没有跟着改，一个数就丢了。那天的调试花了我半个下午。

这些活我只写一遍，收进了 list.h 和 list.c。以后我写新程序时，`#include "list.h"` 我就能用上它，跟我用 printf 一样。这一章要练的，是把这个小库对外答应的事写清楚。

## 头文件里只写答应别人的事

list.h 里我放了 struct list 的定义、五条函数声明，还有跟着每条声明的注释。函数体我一行都没写，因为这一章要练的是把答应的事写下来，代码我留给 list.c。

struct list 里我留了三个成员。data 指着那块装数的内存，size 记着现在装了几个数，capacity 记的是容量，也就是这块地方眼下能装几个。三个成员是 list.c 自己的事，你写 main 的时候不用碰它们。

```c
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
 */
struct list* list_new(void);

/*
 * 释放整个列表。
 * 传 NULL 进来什么也不做。
 */
void list_free(struct list* l);

/*
 * 往末尾放一个数。l 不能是 NULL。
 * 成功时交回 1，失败时交回 0。
 * 失败时列表保持原样，原来的数一个都不动。
 */
int list_push(struct list* l, int value);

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
```

## 把失败写进声明

你调用 list_new 的时候不用给参数，它交回一个指向空列表的指针。它也有失败的时候：内存不够了，malloc 交回的是 NULL，list_new 也跟着交回了 NULL。调用的人拿到了 NULL，那就是内存不够了，列表就建不起来了。

list_push 收你给的列表指针和一个 int，往末尾放进去了一个数。成功了就交回 1，失败了就交回 0，这时候列表原来的内容一个都不动，这一点我写进了注释。看到 0 的时候，调用的人可以换个时候再试，也可以就这样把列表释放了，不用猜里面是不是坏的。

list_get 收你给的下标，下标是从 0 数起的，它交回对应位置上的数。下标越界的时候，它交回的是 0。这一点你得留意，因为 0 本身也是个能装进去的数。拿不准下标合不合法的时候，你问一句 list_size，你拿 index 跟它比一比。

你调用 list_size 的时候，它交回列表里现在装了几个数，空列表交回的是 0。

list_free 收你给的列表指针，把整个列表还掉了。它允许你传 NULL 进来，遇到 NULL 就什么也不做。我把这一点写进了注释，是想让调用的人清理时少写一个判断。

list_push、list_get、list_size 都要求你传进来的列表指针不是 NULL，我把这一点也写进了注释。传错了 NULL，出事的是你自己的程序。

list_get 和 list_size 的参数写成 `const struct list*`，意思是它们答应不改你传进来的列表。`list_get` 和 `list_size` 的声明都这么写。你往函数里传列表的时候，编译器会替你检查它有没有改。

## 接口就是承诺

头文件写完了，我拿它当整个小库的说明。调用的人只打开 list.h，不用去翻 list.c 的代码。他看到了五个函数名，每个函数收什么、交回什么、失败长什么样，就能把程序写出来了。

这些注释也管着我。list.c 里怎么写随我，只要注释里说了失败时列表保持原样，我就得让 list_push 在换内存失败的时候把列表原样留着。头文件答应了什么，实现就得做到什么，做不到的时候就得改注释，不许让两边的说法对不上。

## 照着承诺写 list.c

轮到我写 list.c 了。我把 struct list 里的三个成员用上，把五条声明一条条写成了函数。新建时我要了两块内存：一块放 struct list，一块放装数的数组。我把容量定成了 4，放满了就翻倍。

翻倍的时候，我另要一块更大的，把旧数搬了过去，再把旧地方还掉了。malloc 交回 NULL 的时候，我就交回 0，这时候列表还好好的，size 和 capacity 都还是原来的样子。

```c
#include "list.h"

#include <stdlib.h>

#define LIST_INITIAL_CAPACITY 4

struct list* list_new(void) {
    struct list* l = malloc(sizeof(struct list));
    if (l == NULL) {
        return NULL;
    }

    l->data = malloc(LIST_INITIAL_CAPACITY * sizeof(int));
    if (l->data == NULL) {
        free(l);
        return NULL;
    }

    l->size = 0;
    l->capacity = LIST_INITIAL_CAPACITY;
    return l;
}

void list_free(struct list* l) {
    if (l == NULL) {
        return;
    }

    free(l->data);
    free(l);
}

int list_push(struct list* l, int value) {
    if (l->size == l->capacity) {
        int new_capacity = l->capacity * 2;
        int* bigger = malloc((size_t)new_capacity * sizeof(int));
        if (bigger == NULL) {
            return 0;
        }

        for (int i = 0; i < l->size; i++) {
            bigger[i] = l->data[i];
        }

        free(l->data);
        l->data = bigger;
        l->capacity = new_capacity;
    }

    l->data[l->size] = value;
    l->size++;
    return 1;
}

int list_get(const struct list* l, int index) {
    if (index < 0 || index >= l->size) {
        return 0;
    }

    return l->data[index];
}

int list_size(const struct list* l) {
    return l->size;
}
```

## 让 main 用一下

声明和实现都齐了，我得让一个程序真的用上它。main 里我建了一个列表，往里放了两个数，把数印了出来，最后把列表释放了。

```c
#include <stdio.h>

#include "list.h"

int main(void) {
    struct list* numbers = list_new();
    if (numbers == NULL) {
        printf("列表没建起来。\n");
        return 1;
    }

    if (list_push(numbers, 42) == 0 || list_push(numbers, 7) == 0) {
        printf("有数没能放进去。\n");
        list_free(numbers);
        return 1;
    }

    printf("列表里现在有 %d 个数\n", list_size(numbers));

    for (int i = 0; i < list_size(numbers); i++) {
        printf("第 %d 个是 %d\n", i, list_get(numbers, i));
    }

    list_free(numbers);
    return 0;
}
```

三个文件我都放在仓库里了：[list.h](../../examples/08-library/34-interface/list.h)、[list.c](../../examples/08-library/34-interface/list.c)、[main.c](../../examples/08-library/34-interface/main.c)。你把它们放在同一个目录里，照着下面的命令编。

```bash
gcc -std=c17 -Wall -Wextra list.c main.c -o list_demo
./list_demo
```

```text
列表里现在有 2 个数
第 0 个是 42
第 1 个是 7
```

输出里印出了 2，说明两个数都放进去了。下标 0 上放的是 42，下标 1 上放的是 7，跟我放进去的顺序一样。

main 里我查了 list_new 交回的 NULL，也查了 list_push 的返回值。两处检查都照着头文件里的失败说明来写。内存不够的时候，程序会走进我写好的失败分支，它就不会接着往下乱走了。

你的库现在能新建列表了。你往里放数，它按位置把数交回给你，用完你把它释放掉。list_new 和 list_push 从 malloc 那儿借来的内存，list_free 干的就是还回去这件事。这一章只走到了还这一步，来龙去脉我还没有细看。

下一章我们跟着 malloc 和 free 的调用走一遍，陪你一条条对清楚：谁借的，谁还的，什么时候还的，还早了会出什么事。
