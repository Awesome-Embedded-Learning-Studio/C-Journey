---
title: "内存用错的样子"
description: "跑出泄漏、重复释放和悬空指针三类内存错误，再用 AddressSanitizer 让它把出错的行号指给你。"
chapter: 28
order: 28
tags: [dynamic-memory, debugging]
difficulty: beginner
platform: host
c_standard: 17
---

# 内存用错的样子

上一章你把 `malloc` 和 `free` 配成了对，程序用完了，就把那块地方还了回去。这一章我让它们配不上对，三种配不上的样子，我都跑一遍给你看。

借了不还的，还了两次的，还完了接着用的，你都认得出是哪种错。你还会给同一个程序加一个编译参数，让它把出错的行号指给你看。

两个版本里都带了 AddressSanitizer，我下面简称它 ASan，它在程序运行的时候检查每一次读写。两边报出来的措辞和帧数不一样，编译警告的多少也会变，我按我这边的写。

## 十次 malloc，零次 free

最普通的一类错，是借了不还。循环里我调了十次 `malloc`，`free` 我一次都没有写，最后只把 `sum` 印了出来。

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int sum = 0;

    for (int i = 0; i < 10; i++) {
        int* p = malloc(sizeof *p);
        *p = i + 1;
        sum += *p;
    }

    printf("十个数加起来是 %d\n", sum);

    return 0;
}
```

示例我放在 [leak.c](../../examples/06-pointers/28-memory-bugs/leak.c)。你把下面的命令敲进去，编出来的程序跑一下：

```bash
gcc -std=c17 -Wall -Wextra leak.c -o leak
./leak
```

```text
十个数加起来是 55
```

它的退出码是 0，终端里印出来的就这一行数字。程序从头到尾没给你报错，你翻遍输出也找不出毛病。可那十块地方你一块都没还，它们还在你的内存里，你已经没有指针能指着它们了：每转一圈，`p` 就随着这一轮的结束消失了，下一轮来的是另一个 `p`。

这类错你很难发现，因为程序和系统都不给你提示。进程退出的时候，操作系统会把它占的内存整块收回去，所以你跑一次也看不出任何后果。它也不弄坏你的数据，算出来的数全是对的。你想看见它，你的程序就得活着，一轮一轮地攒，攒到系统没内存了，系统会杀掉你的进程，报出来的那句话跟这十行代码隔了很远。

我把 `-Wall -Wextra` 也加上了，它一句警告都没有给我。

你换个编法再来一次，文件我一行都没改：

```bash
gcc -std=c17 -Wall -Wextra -fsanitize=address -g leak.c -o leak
./leak
```

我加 `-g` 是为了让报错带上行号。你跑完再看，退出码变成了 1，终端里多出来的就是这些：

```text
=================================================================
==40==ERROR: LeakSanitizer: detected memory leaks

Direct leak of 40 byte(s) in 10 object(s) allocated from:
    #0 0x77e4d392c0c1 in malloc (/usr/lib/libasan.so.8+0x12c0c1) (BuildId: b8a4241051a1621937fdc46e867ba7ecb56d96ea)
    #1 0x5d78d02d21ba in main /tmp/ch28-demo/leak.c:8
...
SUMMARY: AddressSanitizer: 40 byte(s) leaked in 10 allocation(s).
```

它数出来的块数正好是十块，一块都没给你漏掉，还告诉你 `malloc` 写在第 8 行。中间那几帧是启动用的代码，我略掉了。路径就是你放文件的地方，那一行末尾的 BuildId 每次构建都不一样。

你听人说起内存泄漏，说的就是这一类错。

## 同一块地方还了两次

你还会犯的另一类错，是把同一块地方还了两次。在你写的真实代码里，常常是两个收尾的出口都以为自己该还它。你把这叫重复释放。

```c
#include <stdio.h>
#include <stdlib.h>

static void release(int* p) {
    free(p);
}

int main(void) {
    int* p = malloc(sizeof *p);
    *p = 7;

    release(p);
    release(p);

    printf("两次都走完了\n");

    return 0;
}
```

示例我放在 [double_free.c](../../examples/06-pointers/28-memory-bugs/double_free.c)。`release` 代表收尾的那一步，我让它连着跑了两回。我把它编了一遍，它还是一句警告都没有给我。你跑起来看到的是这样：

```bash
gcc -std=c17 -Wall -Wextra double_free.c -o double_free
./double_free
```

```text
free(): double free detected in tcache 2
```

程序没走到你写的最后那句 `printf`，终端里留下的是这一行，它留下的退出码是 134。134 说明它是被信号打断的，它没走到自己 `return` 的那一步。你第一次叫完 `release`，那块地方就还回去了，你再把同一块地方交上去，分配器手里早就没有它了。Linux 上管分配的是 glibc，它认出了同一块地方的第二次归还，当场把你的程序停住了。`tcache 2` 说的是它按块大小分的那层缓存，这句话的措辞跟着版本变。

你换带检测的编法再跑一次：

```bash
gcc -std=c17 -Wall -Wextra -fsanitize=address -g double_free.c -o double_free
./double_free
```

```text
==43==ERROR: AddressSanitizer: attempting double-free on 0x7a204b9e0010 in thread T0:
    #0 0x7e004d12ae91  (/usr/lib/libasan.so.8+0x12ae91) (BuildId: 6961407ef2e7877eabf5ed8c5a39aea9de7194c1)
    #1 0x62b6042f11c0 in release /tmp/ch28-demo/double_free.c:5
    #2 0x62b6042f1232 in main /tmp/ch28-demo/double_free.c:13
...
SUMMARY: AddressSanitizer: double-free /tmp/ch28-demo/double_free.c:5 in release
```

它说的是 double-free，带上了地址和调用栈。第 5 行是 `free` 真正发生的地方，第 13 行是第二次叫 `release` 的那一行。你往下翻，它还会说这块地方在第 12 行被 free 过一次，第 9 行借出来的。

## 还回去以后，指针还指着那儿

第三类错最会藏：地方还回去了，指针却还留在你手里。你手里握着一个已经没有主的编号，你照样往里写。你听人说起悬空指针，说的就是它。

上一章我说过，`free` 完了要把 `NULL` 写回原指针。这次我没有写，地址就留在 struct 的字段里，你看它怎么坏。

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int* cell;
} Holder;

static void put(Holder* holder, int value) {
    *holder->cell = value;
}

int main(void) {
    Holder holder;
    holder.cell = malloc(sizeof *holder.cell);
    *holder.cell = 1;
    printf("还回去之前读到的数是 %d\n", *holder.cell);

    free(holder.cell);
    put(&holder, 42);
    printf("还回去之后读到的数是 %d\n", *holder.cell);

    return 0;
}
```

示例我放在 [use_after_free.c](../../examples/06-pointers/28-memory-bugs/use_after_free.c)。这里我把指针放在一个 struct 里，`put` 拿到的编号是从字段里取出来的。你把它编出来跑一下，它一次警告都没有给我，两行都印了出来：

```bash
gcc -std=c17 -Wall -Wextra use_after_free.c -o use_after_free
./use_after_free
```

```text
还回去之前读到的数是 1
还回去之后读到的数是 42
```

它的退出码是 0。程序稳稳地跑完了，写进去的 42 你也读得出来。可这里已经错了：你在第 18 行 `free` 了以后，那块地方就不归你了，第 19 行你还把编号递给 `put`，你让它照着写。

写下去的那一刻，分配器可能已经把这块地方借给了别人，你的 42 就落进了别人的数据里。也可能它早就空了，你写进去谁都没惊动。两种结果都不会给你报错，你只能看到 42。

```bash
gcc -std=c17 -Wall -Wextra -fsanitize=address -g use_after_free.c -o use_after_free
./use_after_free
```

```text
==45==ERROR: AddressSanitizer: heap-use-after-free on address 0x7ba3a9be0010 at pc 0x623c03695267 bp 0x7fffb7ed7600 sp 0x7fffb7ed75f0
WRITE of size 4 at 0x7ba3a9be0010 thread T0
    #0 0x623c03695266 in put /tmp/ch28-demo/use_after_free.c:9
    #1 0x623c036953fa in main /tmp/ch28-demo/use_after_free.c:19
...
SUMMARY: AddressSanitizer: heap-use-after-free /tmp/ch28-demo/use_after_free.c:9 in put
```

ASan 给这类错起的名字是 heap-use-after-free，说的是堆上的地方还了回去，你又接着用。第 9 行是真正写的那一下，第 19 行是你把编号递出去的地方。它连这块地方第 18 行还的、第 14 行借的都记得。

## 一个参数，加还是不加

三个程序我一行都没改，只是编的时候多给了 `-fsanitize=address`。

| 程序 | 不加检测 | 加上检测 |
|------|----------|----------|
| leak.c | 印出 55，退出码 0 | 退出时报 40 字节没还，指出 leak.c 第 8 行 |
| double_free.c | glibc 当场中止，退出码 134 | 报 attempting double-free，指出第 13 行 |
| use_after_free.c | 印出 42，退出码 0 | 报 heap-use-after-free，指出第 9 行 |

`leak` 和 `use_after_free` 这两段一声不吭地跑完了，你什么都看不出来。你加上检测，错误在运行的那一刻就被抓住，行号就跟着报告出来了。

它会把你的程序拖慢，占的内存也多，因为你每次读写它都得多查一遍。你调试的时候可以开着，量性能的时候别开。

我查内存问题的习惯：编的时候就带上 `-fsanitize=address`，不等程序崩了才回头。

三类错你都亲手跑过一遍了：借了不还，一块地方还了两次，还完了接着用。它们共同的地方是不吭声，只有 ASan 会在报告里把行号指给你。

下一章我教你把数据写进[文件](../07-files-modules/29-files-write.md)。内存是你亲手借的，也得你亲手还，文件里的东西在程序退出以后还留着，这一点跟内存的脾气恰好相反。
