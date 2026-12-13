---
title: "谁负责释放"
description: "把 list.c 读明白，五条承诺逐条找到兑现它们的代码，内存由谁申请、由谁归还，扩容的路径为什么旧数不丢。"
chapter: 35
order: 35
tags: [dynamic-memory]
difficulty: beginner
platform: host
c_standard: 17
---

# 谁负责释放

malloc 的对面站着 free，您在[讲申请内存的那一章](../06-pointers/27-malloc.md)就把它们配好了对，grow.c 里领格子和还格子的是同一个 main，中间经手的一直是同一个人。库把场面换掉了，领内存的代码交给了 list_new，还内存的交给了 list_free，用列表的程序从头到尾摸不到一块真正的内存，摸到的只有列表的指针。这些事光念承诺是不够的，得进 list.c 认一认它们落地的地方。

仓库里替这门课备了一份做完的样本，就是[讲交付的那一章](38-deliver.md)要拿来对答案的结课范例。咱们把结课范例里的 list.c 请进自己的 list 目录，编出来是干干净净的零警告，上一章断掉的链接也接得上，放进去的数还能读出来给您看。跟着的活儿是拿承诺当核对的名单，把五个函数挨个认了一遍，两块内存谁领的、谁还的、只还一次怎么保证、扩容的时候旧数凭什么不丢，一条一条对上代码里的一行。

```bash
cd ~/c-journey/list
```

## list.c 进场，链接就通了

请您把下面的全文敲进 list 目录里的 list.c，它跟 [结课范例里的 list.c](../../examples/08-library/38-deliver/list.c) 是同一份，一个字的差别都没有：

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

```terminal 兑现承诺的代码编过第一关
$ gcc -std=c17 -Wall -Wextra -c list.c
```

咱们看着它零警告地过了头一关。list.c include 的是旁边的 list.h，用的是 [讲头文件的那一章](../07-files-modules/32-headers.md) 讲过的引号规范，本目录的名号带引号找。`<stdlib.h>` 是尖括号的写法，malloc 和 free 的家在标准库里。

上一章的 try_call.o 没有留下来，那回的链接没过，gcc 是没给它留目标文件的，请您拿 `gcc -std=c17 -Wall -Wextra -c try_call.c` 把它编出来，然后做链接的活儿：

```terminal 断掉的链接接上了
$ gcc try_call.o list.o -o try_call
```

上一章在同样的一步，链接器念了两个 undefined reference，咱们都听见过了。这一回两个名号都找到了正文，它一个字都不用多说的。跑起来也是一样的安静：

```terminal 跑起来
$ ./try_call
```

这回的输出是空的。程序干的事就两件，list_new 领了两块内存，又把两块原样还了回去，来路和去路都是干净的，一声不吭才是对的。您不放心的话，`echo $?` 敲下去看到的是 0。

## 数要真的进去住一回

try_call 只证明领了又还，数住没住进去的事，它是没有说过的。请您敲一个 try_push.c，放的是三个数，读出来印给您看：

```c
#include <stdio.h>

#include "list.h"

int main(void) {
    struct list* l = list_new();
    list_push(l, 10);
    list_push(l, 20);
    list_push(l, 30);
    printf("%d %d %d，一共 %d 个\n", list_get(l, 0), list_get(l, 1), list_get(l, 2),
        list_size(l));
    list_free(l);
    return 0;
}
```

```terminal 编 try_push，跑一回
$ gcc -std=c17 -Wall -Wextra try_push.c list.c -o try_push
$ ./try_push
10 20 30，一共 3 个
```

gcc 一条命令把两个 .c 都编了，再链成一个能跑的程序，[讲一次编译多个文件的那一章](../07-files-modules/31-multiple-files.md) 分两步办的事，咱们这回一步就办成了。有一处是 try 文件偷的懒，list_new 交回的 NULL 没查。承诺表里写着查 NULL 是调用的人的事，正式的代码别学 try 文件的偷懒。

## list_new：领两块，第二块失手退第一块

五个函数里 list_new 是打头的，它的身子请您过一眼：

```c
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
```

list_new 领的内存有两块，咱们一块一块地看。头一块是列表自己的安身处，大小是 16 个字节的格子，里头装着 data 指针加 size、capacity 的两个 int。第二块是装数的内存，容量定的是 4 个 int，4 写在文件开头的 `LIST_INITIAL_CAPACITY` 里。两块都落了地，size 和 capacity 的值才填上去，列表才交到您手上。

失败的路有两条，咱们一条一条看。第一条没什么好收拾的。开头那块 malloc 落了空，直接交 NULL 就是了。第二条路走的是中间的 if，第二块没领到的时候，free(l) 把第一块退了回去，然后才交了 NULL。两步是缺一步都不行的，第一块不退回去的话，16 个字节就漏在库里了。NULL 不交的话，调用的人拿到的就是一个没有数据内存的半成品。承诺表 list_new 行的“内存不够时交回 NULL”，出处对的就是第二条路。

您带着第 27 章的口径看 list_new，还有一层新的收获，领到的两块都没有清零，data 指着的内存里头是什么，list_new 对它是没有动过的。领来的格子一律当成里头有旧数的说法在库里照旧管用，等着 push 挨个来写的正是这些格子，读的人守住 size 就碰不到旧数。

第二块失手的场面也能亲手演一遍。咱们照 list_new 的路数搭一个小场面，一块领得小小的，另一块故意要一个大得没边的，看它还收不收得了场。请您敲一个 second_block.c 存进 list 目录：

```c
#include <stdio.h>
#include <stdlib.h>

struct pair {
    int* data;
    int size;
};

int main(void) {
    struct pair* p = malloc(sizeof(struct pair));
    if (p == NULL) {
        return 1;
    }
    p->data = malloc((size_t)1 << 41);
    if (p->data == NULL) {
        printf("第二块没要到，把第一块还回去。\n");
        free(p);
        return 1;
    }
    free(p->data);
    free(p);
    return 0;
}
```

struct pair 的成员是 data 指针加 size，跟 struct list 的样子一个路数，咱们拿它演第二块失手的戏。`malloc((size_t)1 << 41)` 要的是两 TB，越过了 ASan 给单次申请划的上限，它是给不出来的。编译命令里带上了 `-g`，[讲单查函数的那一章](../04-functions/18-check-one-function.md) 引入的开关，检测工具报告里的行号靠它才指得到地方：

```terminal 第二块失手的演习
$ gcc -std=c17 -Wall -Wextra -g -fsanitize=address second_block.c -o second_block
$ ASAN_OPTIONS=allocator_may_return_null=1 ./second_block
==21==WARNING: AddressSanitizer failed to allocate 0x20000000000 bytes
第二块没要到，把第一块还回去。
```

头一行是 ASan 的声明，说的是两 TB 它给不出来，跟着就把 NULL 交了出去，程序走的是 free(p) 的退路，把第一块退了回去。起头的 `==21==` 是检测工具给这个进程编的号，每回跑都会换一个新的。`ASAN_OPTIONS=allocator_may_return_null=1` 这一串是给 ASan 的当场交代，意思是给不出的申请照 glibc 的规范交回 NULL，而不是当场把程序掐断。没有这一项的话，ASan 遇到大到没边的申请是直接截停程序的，您就见不到 NULL 长什么样了。这回它一声没吭的理由也简单，该还的都还了，第一块 free 掉了，第二块压根没走到要领它的地步，清点自然是空的。

## list_free：两块一起还，NULL 白跑一趟

还内存的函数是最短的，data 指着的内存和列表自己都归它还，身子请您过一眼：

```c
void list_free(struct list* l) {
    if (l == NULL) {
        return;
    }

    free(l->data);
    free(l);
}
```

free 的两行就是“还”的本体，咱们挨行看过去，头一行退的是 data 指着的装数内存，退完了才轮到列表自己。两行的次序是定好的，装数的内存退了场，跟着退的就是列表自己。倒过来写的话，free(l) 走完了以后再去摸 l->data，摸到的就是还出去的格子里的地址，第 27 章起名的悬着的指针说的就是这个场面。门口的 if 是给 NULL 备下的，查到了就直接 return 出去，什么都不碰的，承诺里写的“传 NULL 进来什么也不做”，兑现的就是这一行。检查要是写反了，写成 l 不等于 NULL 才 return 的话，真列表就一个字节都还不回去了，传 NULL 的偏偏一头栽进 free 里，两头全是输的局面。

传 NULL 的承诺也值得亲手按一回。请您敲一个 null_free.c 存进 list 目录：

```c
#include <stddef.h>

#include "list.h"

int main(void) {
    list_free(NULL);
    return 0;
}
```

NULL 这个名号的家在 stddef.h 里，list.h 没有把它的家搬进来，所以 null_free.c 的文件头上得自己加一行 include。这一行要是没加的话，gcc 是当场就会提醒的，笔者写头一版的时候被它提醒过一回。

```terminal list_free(NULL) 白跑一趟
$ gcc -std=c17 -Wall -Wextra null_free.c list.c -o null_free
$ ./null_free
```

屏幕上安安静静的，程序顺顺当当地退了场，咱们念过的“传 NULL 进来什么也不做”，兑现它的就是开头的 if。

归属的事到了代码里就更硬了，谁 list_new 领的谁 list_free 还，还的次数只有一次，还过的指针不再碰，上一章写在注释和承诺表里的话，今天的代码给每个词都找了着落，free 的两行对一份列表只跑得出一遍。跑第二遍就是 [讲内存用错的那一章](../06-pointers/28-memory-bugs.md) 见过的重复释放，还过的指针再拿去 get、去 push，也是同一家族的病。咱们用不着背它，代码就摆在这儿给您对着。

::: warning 一份列表只还一次
对同一条列表的第二次 list_free，ASan 在场的话当场就报 double-free，不在场的话就是 [讲内存用错的那一章](../06-pointers/28-memory-bugs.md) 的老场面。还完了您顺手把指针置成 NULL，第 27 章的收尾习惯在列表上照用，误还第二回的事就从根上断了。
:::

## 没有 NULL 检查的地方，前提条件就是护栏

list_get 和 list_size 是五个函数里最短的，也最值得您多看一眼：

```c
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

两个函数从头到尾没有一句问 l 是不是 NULL 的代码，list_get 进门查的是下标，查的是 0 到 size 减 1 的范围，出了范围交回 0，上一章讲过的代价在实现里没有变过。list_size 是连查都不查的，进门交的就是 size。您真传了 NULL 进来，list_size 的 l->size 就是在没有主人的地址上读数，后果就是没有定义的，[讲内存用错的那一章](../06-pointers/28-memory-bugs.md) 的口径照算。上一章承诺表里 l 不能是 NULL 的前提条件，出处就在这里的没查，接口把检查的活儿派给了调用的人，写进承诺表的最后一列（调用的人要保证什么）。

## list_push：新块落到手，旧块才退场

五个函数里最重的一段是 push，咱们把它的身子分两条路看：

```c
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
```

放数的平路一眼就穿，size 没到 capacity 的时候，新数写进的是 data[size] 这个格子，size 跟着加了一，函数交回的是 1，前四个数走的都是平路。第二条路咱们从 size 等于 capacity 的时候开始走，放满了 4 个再放第 5 个，扩容就出在放第 5 个数的时候，新的容量翻成 8，一块更大的内存领了出来，接它的指针叫 bigger，跟第 27 章接 realloc 的 bigger 是同一个习惯，bigger 没到手的当口，旧块是碰不得的。

搬家的活儿是一条循环干的，size 个数是一个一个从旧块搬进新块的。搬完了才轮到 free(l->data)，旧块就在这一行退的场。再往后的一行 l->data = bigger 把指针换到新块上，capacity 也翻成了 8。次序是这么定下的，倒过来的话旧数就没了着落，新块没到手旧块就退场的话，一失败两边就全空了，您把四步连起来念一遍就顺口了。

失败的支路咱们也要念一遍，bigger 的 malloc 交回 NULL 的时候，函数当场就 return 了 0，列表的一根汗毛都没动过，size 还是原来的 4，data 指着的还是旧块，上一章承诺里写的“失败时列表保持原样，原来的数一个都不动”，写的正是它退场的路。

第 27 章的 grow.c 用的是 realloc，一块内存自己就长了个儿，这里却走了 malloc、搬、free 的三步。两条路都是对的，realloc 失手的时候旧块同样原地不动，手里的库挑了摊开的写法，图的是新块旧块谁在谁不在一眼认得出。读到这一章的地步，看得见的每一步就比省下的力气值钱了，这是笔者的读法，您自己写库的时候挑哪条都站得住。

扩容的路径走得干不干净，光看代码是不算数的，检测工具在场跑过才算数的。请您往 try_push.c 里添两行，加在 `list_push(l, 30)` 那行的后面、`printf` 的前面，把 40 和 50 也放了进去，printf 一行都不用改的，size 自己就会变成 5 的：

```terminal 放满 4 个再放第 5 个，检测工具在场
$ gcc -std=c17 -Wall -Wextra -g -fsanitize=address try_push.c list.c -o try_push
$ ./try_push
10 20 30，一共 5 个
```

印出来的一共 5 个，说明第 5 个数真的进去了，头三个数原样在读回来的行列里，换块的动作没有伤着旧数。这一回 ASan 的报告是空的，领新块、搬四个数、退旧块、换指针的每一步都走的明路，没有一次用已经还出去的格子，也没有多还过的痕迹，您可以把心放回肚子里了。

干净的路验完了，漏了是什么动静也得见一回。请您把 try_push.c 另存成 try_push_nofree.c，读数印数的几行和收尾的 list_free 都拿掉，只留放五个数的身子：

```c
#include "list.h"

int main(void) {
    struct list* l = list_new();
    list_push(l, 10);
    list_push(l, 20);
    list_push(l, 30);
    list_push(l, 40);
    list_push(l, 50);
    return 0;
}
```

```terminal 只放不还，收场被点名
$ gcc -std=c17 -Wall -Wextra -g -fsanitize=address try_push_nofree.c list.c -o try_push_nofree
$ ./try_push_nofree

=================================================================
==49==ERROR: LeakSanitizer: detected memory leaks

Direct leak of 16 byte(s) in 1 object(s) allocated from:
    #0 0x7f7d7d8fd9c7 in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:69
    #1 0x5efb3f4f92c3 in list_new /home/student/c-journey/list/list.c:8
    #2 0x5efb3f4f9239 in main /home/student/c-journey/list/try_push_nofree.c:4
    #3 0x7f7d7d42a1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #4 0x7f7d7d42a28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #5 0x5efb3f4f9164 in _start (/home/student/c-journey/list/try_push_nofree+0x1164) (BuildId: 3096ad115891e9120ca8848dcdb79876042a3413)

Indirect leak of 32 byte(s) in 1 object(s) allocated from:
    #0 0x7f7d7d8fd9c7 in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:69
    #1 0x5efb3f4f94c6 in list_push /home/student/c-journey/list/list.c:36
    #2 0x5efb3f4f9292 in main /home/student/c-journey/list/try_push_nofree.c:9
    #3 0x7f7d7d42a1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #4 0x7f7d7d42a28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #5 0x5efb3f4f9164 in _start (/home/student/c-journey/list/try_push_nofree+0x1164) (BuildId: 3096ad115891e9120ca8848dcdb79876042a3413)

SUMMARY: AddressSanitizer: 48 byte(s) leaked in 2 allocation(s).
```

程序的半个字都没印，话全让收场时的清点接走了。它又到场了，不过 Direct 和 Indirect 两条一起报是头一回见，两条各有各的话，16 字节的一条是 Direct leak，指的是 list.c 的第 8 行，领的人是 list_new。32 字节的一条是 Indirect leak，指的是第 36 行的 list_push，正是第 5 个数进门时扩容新领的那块。Direct 说的是谁也摸不着它了，Indirect 说的是它只能顺着另一块漏掉的内存才够得着，列表自己漏了，data 指着的内存跟着一起漏，行号把两块的出身都报了出来。您把 list_free 加回去再跑一回，报出来的条目一条都不剩，退出码也回到 0 了。

`==49==` 里的数字是进程号，每回都换新的，帧里的地址和 BuildId 的一串也是认环境的，路径开头是您自己的用户名，您屏幕上的跟卡片对不上号，行号才是要看的。还有一处得替您把话说在明处，漏删的时候要是只拿掉了收尾的 `list_free`、读数印数的 `printf` 那几行还留着，LeakSanitizer 是不报漏的，笔者实测过，理由是那几行的指针还够得着这两块内存，所以工具不把它们算作漏。拿这个场面验收的时候，删掉的和留下的几行都得对齐卡片，别漏了一处就当工具坏了。

## 在纸上把扩容那一步的归属摆出来

纸上作业的时辰到了。请您拿一张纸，把每一块内存的归属跟着时刻摆一遍：放完第 4 个数的时候是什么样，第 5 个数进门领新块的时候是什么样，新块换了指针以后又是什么样，领新块的 malloc 要是失了手，纸上又该是什么样。摆完了跟参考答案对一对。

::: details 参考答案
扩容的路径上归属怎么变，咱们用下面的表一格一格摆了出来，库里始终攥着至少一块装着完整旧数的内存：

| 时刻 | 旧块（容量 4） | 新块 | 列表本身 |
| --- | --- | --- | --- |
| 放完第 4 个数 | 库拿着，装 4 个数 | 还不存在 | 库拿着 |
| 第 5 个 push 进门，malloc 成功 | 库拿着 | 库刚领到，还是空的 | 库拿着 |
| 循环搬完 4 个数 | 库拿着 | 装着前 4 个数 | 库拿着 |
| free(l->data) 执行完 | 退场，还给系统 | 库拿着 | 库拿着 |
| 换指针，放进第 5 个数 | 不在了 | 装着 5 个数 | 库拿着 |

malloc 失手的支路咱们也摆出来了，它是短的，交回的是 0，旧块还是在原来的地方待着，新块压根就没影了，纸上什么都没有要改的，要补的只有一句话，调用的人收到 0 的时候，列表还是原样的。一句话的答案也有，库的手从进门到出门都攥着至少一块装着完整旧数的内存，换手的动作只出在 free 退旧块的时候，调用的人从头到尾摸到的只有列表的指针。
:::

try_push 的三个数管不住库里别处的毛病，改了 list.c 以后咱们心里有没有底，test_list.c 的 21 项检查说了算。
