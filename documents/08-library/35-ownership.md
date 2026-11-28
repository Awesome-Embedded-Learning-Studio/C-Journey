---
title: "谁负责释放"
description: "跟着 list_new 要来的那块内存走一遍，把 list_free 该还的两块还清，再用 AddressSanitizer 看一次泄漏、双重释放和还错顺序。"
chapter: 35
order: 35
tags: [library, dynamic-memory]
difficulty: beginner
platform: host
c_standard: 17
---

# 谁负责释放

上一章收尾的时候，list 库已经能用了。你叫 list_new 交回一个指针，叫 list_push 把数装了进去，叫 list_get 把位置上的数读了出来，最后叫 list_free 把整个列表还掉了。这一章我跟着那块内存走一遍，把谁申请的、该谁还这件事对清楚。

这一章默认你会 malloc 和 free，也用过分开的头文件和实现文件。该还回去的东西，这一章你跟着 list_free 走一遍就知道了，给接口补的约定，你也写得出来。

这一章我换 `-fsanitize=address` 来编，两边的 gcc 都认得它，报告里的地址和行号会不一样。

## 那行 list_free 删掉，也看不出来

上一章的 main 最后一行是 `list_free(numbers)`。你把这一行删掉，重新编了一次，编译器连一句提醒的话都没有。程序照样跑到了 return 0，屏幕上印出来的还是那两行数。

list_new 里做了两次 malloc，一块给你放 struct list，另一块给 data 指向的数组。局部变量随着函数返回就没影了，堆上的两块不会。系统只记着谁要的内存，不替你记谁该还，free 得你自己叫。

内存你不还，进程退出的时候，系统会把它占的地盘全收回去，所以你什么异常都看不出来。问题出在真正干活的时候：一个服务跑了几个星期，每次请求你都要建一个列表，每次你都忘了还，内存就只出不进了。这么跑到了某一天，malloc 交回来的就是 NULL，你的程序开始走失败分支，这就是泄漏攒出来的结果。

## 谁申请，谁释放

我写成一句话：谁申请、谁释放。库里要是交回了一块内存，它就得在别的地方把交出去以后归谁管说清楚。

list 库选的是后面那半句。你写 main 的时候只看得见 list.h，不知道里面做了两次 malloc。库里要是把这句话省掉了，你只能猜这块指针和里面的数组是不是一次还完，还是你得另外再还一次数组。

猜不准的时候，要么多还，要么没有还，两种错我犯过。

所以头文件得把话写全。上一章的 list.h 只说了 list_free 释放整个列表，传 NULL 进来的情况也安全。这一章我在注释里补上三句：交回来的列表归你管，用完了交给 list_free，它还的是哪两块内存，还过一次就不能再还了。

```c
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
 * 往末尾放一个数。
 * 成功时交回 1，失败时交回 0。
 * 失败时列表保持原样，原来的数一个都不动。
 * 放进去的是 value 的一份拷贝，你那边改它不影响列表。
 */
int list_push(struct list* l, int value);
```

头文件把话说了，list.c 里就得做到了。[list.h](../../examples/08-library/35-ownership/list.h) 和 [list.c](../../examples/08-library/35-ownership/list.c) 我按这几句改过了，list_free 现在改成了下面几行：

```c
void list_free(struct list* l) {
    if (l == NULL) {
        return;
    }

    free(l->data);
    free(l);
}
```

## 两条 free，换个位置会怎样

data 那块排在了前面，list 自己那块跟在了后头。顺序是故意排的：`l->data` 的值存在 l 指着的内存里。你把 l 还掉了，你再去读 l->data，读到的就是已经还回去的地方。

我把两行换个位置，拿 [basic.c](../../examples/08-library/35-ownership/basic.c) 编了编：

```c
void list_free(struct list* l) {
    if (l == NULL) {
        return;
    }

    free(l);
    free(l->data);
}
```

你不加开关编一次，gcc 当场给了你一条警告：`pointer 'l' used after 'free'`。你那边 gcc 13 也会报，两边的措辞会有区别。我照样编出来跑了一次：

```bash
gcc -std=c17 -Wall -Wextra list.c basic.c -o basic_wrong
./basic_wrong
```

```text
free(): invalid pointer
```

glibc 把还掉的内存块开头几个字节改成了链表指针。你读 l->data，读到的是那个链表指针，原来的数组地址早就没了。于是 free 接到一个不是你的地址，它当场停下了。进程被 SIGABRT 结束了，SIGABRT 是让进程立刻停下来的终止信号，你的 shell 会看到退出码 134，紧跟着的 Aborted 里带着作业号，你那边会不一样。

你挂上 `-fsanitize=address` 编一次，它停在哪一行就写在报告里了：

```bash
gcc -std=c17 -Wall -Wextra -fsanitize=address -g basic.c list.c -o basic_wrong
./basic_wrong
```

```text
=================================================================
==14==ERROR: AddressSanitizer: heap-use-after-free on address 0x722fe1be0010 at pc 0x5ea82db0449a bp 0x7ffda3d87540 sp 0x7ffda3d87530
READ of size 8 at 0x722fe1be0010 thread T0
    #0 0x5ea82db04499 in list_free /tmp/wrongdemo/list.c:30
    #1 0x5ea82db042f5 in main /tmp/wrongdemo/basic.c:26

SUMMARY: AddressSanitizer: heap-use-after-free /tmp/wrongdemo/list.c:30 in list_free
```

报告里的 BuildId、影子内存（ASan 自己留着查每一次读写有没有越界的记录）和末尾几帧启动代码，我按篇幅省掉了，/tmp 是我编它用的临时目录。你那边是自己的路径，行号还是一样的，地址就都不一样了。

READ of size 8 那行说的是它在读 8 个字节：`l->data` 存的是指针，在你的机器上占八字节。读的是还掉的内存，所以叫 use-after-free。你改回来，一切就照常了。

## 建了不还，程序自己不说

你看 [leak.c](../../examples/08-library/35-ownership/leak.c) 干的事少。它建了列表，放了两个数，印出了个数，就 return 0 了，漏掉了 list_free 这一步。

```c
#include <stdio.h>

#include "list.h"

int main(void) {
    struct list* numbers = list_new();
    list_push(numbers, 42);
    list_push(numbers, 7);

    printf("列表里有 %d 个数\n", list_size(numbers));

    return 0;
}
```

你编出来跑一遍，跑出来的输出只有一行，它的退出码是 0。什么毛病你都看不出来。

```bash
gcc -std=c17 -Wall -Wextra leak.c list.c -o leak
./leak
```

```text
列表里有 2 个数
```

你换带开关的命令再编一次：

```bash
gcc -std=c17 -Wall -Wextra -fsanitize=address -g leak.c list.c -o leak
./leak
```

```text
=================================================================
==13==ERROR: LeakSanitizer: detected memory leaks

Direct leak of 16 byte(s) in 1 object(s) allocated from:
    #0 0x72be56b2c0c1 in malloc (/usr/lib/libasan.so.8+0x12c0c1)
    #1 0x595e637b3286 in list_new /tmp/listdemo/list.c:8
    #2 0x595e637b31e5 in main /tmp/listdemo/leak.c:6

Indirect leak of 16 byte(s) in 1 object(s) allocated from:
    #0 0x72be56b2c0c1 in malloc (/usr/lib/libasan.so.8+0x12c0c1)
    #1 0x595e637b32a5 in list_new /tmp/listdemo/list.c:13
    #2 0x595e637b31e5 in main /tmp/listdemo/leak.c:6

SUMMARY: AddressSanitizer: 32 byte(s) leaked in 2 allocation(s).
```

这一次程序倒是没有崩，正常退出了。报告是退出时补打的，你能看到退出码变成了 1。

list.c 第 8 行的 malloc 要的是 struct list 本身，报告给它起的名字是直接泄漏，因为已经没有任何指针指着它了。第 13 行的 malloc 要的是 data 数组，报告给它起的名字是间接泄漏：只有顺着已经没人指的 struct，你才能找到这块数组。

两次 malloc 要了 32 字节。你机器上的地址不一样，数字就有出入了，8 和 13 两行不会变的。

## 还两次，程序当场停

你把同一个指针连着交给 list_free 两次，[double_free.c](../../examples/08-library/35-ownership/double_free.c) 里就是这样的：

```c
#include <stdio.h>

#include "list.h"

int main(void) {
    struct list* numbers = list_new();
    list_push(numbers, 42);

    list_free(numbers);
    list_free(numbers);

    printf("没走到这里。\n");

    return 0;
}
```

你按普通方式编一次：

```bash
gcc -std=c17 -Wall -Wextra double_free.c list.c -o double_free
./double_free
```

```text
free(): invalid pointer
```

最后那行 printf 你没看到，进程在第二次 free 里停了。glibc 报的措辞看版本，你那边可能是 free(): double free detected in tcache 2，我这边印的是 invalid pointer。

你带开关跑一次，报告会指着 list_free 里读 data 的那一行：

```bash
gcc -std=c17 -Wall -Wextra -fsanitize=address -g double_free.c list.c -o double_free
./double_free
```

```text
=================================================================
==13==ERROR: AddressSanitizer: heap-use-after-free on address 0x7896005e0010
READ of size 8 at 0x7896005e0010 thread T0
    #0 0x5a1d91ba33a2 in list_free /tmp/listdemo/list.c:29
    #1 0x5a1d91ba3212 in main /tmp/listdemo/double_free.c:10

freed by thread T0 here:
    #0 0x7c7601d2ae91  (/usr/lib/libasan.so.8+0x12ae91)
    #1 0x5a1d91ba33bd in list_free /tmp/listdemo/list.c:30

SUMMARY: AddressSanitizer: heap-use-after-free /tmp/listdemo/list.c:29 in list_free
```

它报的是 use-after-free，而不是 double free。第二次调用进门的时候，list_free 其实连 `free(l)` 都没走到，它读 `l->data` 的那一下就已经踩在还掉的内存上了。这又演了一遍上一节的道理：你把 list 还早了，data 就找不回来了。

## 推进去的是值，你手上那份归你

[copy_value.c](../../examples/08-library/35-ownership/copy_value.c) 里我放了 7，随后又把自己手边的变量改成了 99：

```c
#include <stdio.h>

#include "list.h"

int main(void) {
    struct list* numbers = list_new();

    int mine = 7;
    list_push(numbers, mine);
    mine = 99;

    printf("我这边 mine 现在是 %d\n", mine);
    printf("列表里第 0 个还是 %d\n", list_get(numbers, 0));

    list_free(numbers);

    return 0;
}
```

```text
我这边 mine 现在是 99
列表里第 0 个还是 7
```

list_push 收的是 int，参数按值传进了函数，函数往 data 数组里存的是一份拷贝。你外面的 mine 是另一个变量，你改它跟列表没有关系。

库不拿走、也不释放你手上的东西。list_free 只还它自己申请的那两块内存。一块装的是 data 数组，另一块装的是 struct list 本身。你自己 malloc 出来的内存，它其实一概不碰。库的注释里把约定写清楚了，你把自己的内存交给库之前，值得停下来问一句：它会不会替我释放。

## 传 NULL 也安全

下面几行来自 [free_null.c](../../examples/08-library/35-ownership/free_null.c) 的代码。我把 NULL 直接交给 list_free，后面又接了一个真的列表：

```c
#include <stdio.h>

#include "list.h"

int main(void) {
    struct list* empty = NULL;

    list_free(empty);
    printf("还了一个空指针，程序没有停下来。\n");

    struct list* numbers = list_new();
    printf("真有列表的时候，能读出 %d 个数\n", list_size(numbers));
    list_free(numbers);

    return 0;
}
```

```text
还了一个空指针，程序没有停下来。
真有列表的时候，能读出 0 个数
```

你能看到 list_free 进门第一件事是查 `l == NULL`，查到了就直接 return，后面的两行就都碰不到了。

你把判断去掉，free(NULL) 本身是安全的，可这里开头就写了 `l->data`，NULL 在这一行就崩了。

你把约定的几句写进头文件，调用的人清理的时候就能省掉一个 if。他手上的指针不管是 list_new 交回来的还是 NULL，都交给 list_free 就行了。

接口写全了，释放的约定也说清了。list 库到现在还没有测试：list_push 放满了会不会扩容，list_get 越界交回 0 你信不信，我也不敢打包票。

下一章我给 list 库写些测试，让约定一条条跑给你看。
