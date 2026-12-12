---
title: "内存用错的样子"
description: "认出泄漏、重复释放、释放以后还用、越界写、读没初始化的下场，用检测工具一样一样抓给您看。"
chapter: 28
order: 28
tags: [pointers]
difficulty: beginner
platform: host
c_standard: 17
---

# 内存用错的样子

glibc（C 程序用的那套函数库）有一句报错是这样的：free(): double free detected in tcache 2，它冒出来的场合，是同一个地址交回去了两回，它当场就把程序掐掉了。您早晚会在屏幕上见到它。内存用错的下场分得出两种样子，脾气爆的是当场就炸开了，名字是它自己报的。另外几种就反过来了，跑起来的时候一声不吭，毛病藏在屏幕照不到的地方。

裸跑碰上的是运气：炸的那几种运气不算坏，毛病当场就自己露头了，不炸的那些才难缠，毛病一直在暗的地方待着。[第 21 章](../05-arrays-text/21-out-of-bounds.md)立过的话您到这儿还用得上：崩了的下场是运气差，没崩的下场是运气好，对错是另一码事的。抓真身的活儿得靠检测工具，gcc 自带的 -fsanitize=address 正是干这个的，[上一章](27-malloc.md)刚见过一面的 LeakSanitizer 就是它的另一半。

## 忘了还的，漏出去的是一整片

memory-bugs 是本章的家。您做完上一章的时候终端还停在 heap 里，回程的 cd 不能省，省了本章的文件夹就建进 heap 的里面去了。

```bash
cd ~/c-journey
mkdir memory-bugs
cd memory-bugs
```

上一章的 leak.c 漏的是一块，真实的程序里漏从来不是一块：申请的回数一多，忘了还的也跟着多起来。请您把下面的程序敲进 leak_lots.c，它每回领的是 4 个字节，领了 1000 回也没还过一回：

```c
#include <stdlib.h>

int main(void) {
    for (int i = 0; i < 1000; i = i + 1) {
        int* p = malloc(sizeof(int));
        p[0] = i;
    }
    return 0;
}
```

```terminal 裸跑没动静，工具一跑就报总数
$ gcc -std=c17 -Wall -Wextra leak_lots.c -o leak_lots
$ ./leak_lots
$ gcc -std=c17 -Wall -Wextra -g -fsanitize=address leak_lots.c -o leak_lots_asan
$ ./leak_lots_asan

=================================================================
==36==ERROR: LeakSanitizer: detected memory leaks

Direct leak of 4000 byte(s) in 1000 object(s) allocated from:
    #0 0x7d3fbe0fd9c7 in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:69
    #1 0x5783290341c7 in main /home/student/c-journey/memory-bugs/leak_lots.c:5
    #2 0x7d3fbdc2a1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #3 0x7d3fbdc2a28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #4 0x5783290340e4 in _start (/home/student/c-journey/memory-bugs/leak_lots_asan+0x10e4) (BuildId: ca797cf7f8169c0f4d90124dea9b172360a2e6dc)

SUMMARY: AddressSanitizer: 4000 byte(s) leaked in 1000 allocation(s).
```

裸跑的那一回，屏幕上是什么都没有的，提示符直接回来了。带上 ASan 的那一回，SUMMARY 一行报出来的总数是 4000 个字节、1000 回申请，跟循环的回数分毫不差。#1 指到的还是 malloc 的第 5 行。泄漏是攒出来的：一回漏的 4 个字节看着不起眼，咱们攒了 1000 回就是 4000 个字节，跑的日子长了，攒下的就不好说了。

防的法子上一章给过了：malloc 了一回就 free 一回，您照着做就行。毛病的名字报告里也写明白了，管泄漏的检测器名字是 LeakSanitizer。

## 还了两回的地址

同一个地址交两回，是会当场炸的一种。请您把下面的程序敲进 double_free.c，它领了一块 16 字节的内存，跟着还了两回：

```c
#include <stdlib.h>

int main(void) {
    int* p = malloc(sizeof(int) * 4);
    free(p);
    free(p);
    return 0;
}
```

```terminal 编译器把话放在了头里，裸跑当场就炸
$ gcc -std=c17 -Wall -Wextra double_free.c -o double_free
double_free.c: In function ‘main’:
double_free.c:6:5: warning: pointer ‘p’ used after ‘free’ [-Wuse-after-free]
    6 |     free(p);
      |     ^~~~~~~
double_free.c:5:5: note: call to ‘free’ here
    5 |     free(p);
      |     ^~~~~~~
$ ./double_free
free(): double free detected in tcache 2
Aborted
```

gcc 在编译的时候就给您递了一张警告，说 p 是在 free 之后用的，第 2 回 free 干的就是这个。裸跑的下场是 glibc 亲自动的手：它给交回来的内存设了岗哨，第二回 free 递上来的地址还在待领的队伍里，它当场就把第二回的 free 认了出来，报出 free(): double free detected in tcache 2 的一句话，跟着把程序掐掉了。炸的运气算好的，岗哨立在了明处，毛病是藏不住的。岗哨也不是样样都管得到的，漏了网的 double free 它就不吭声了，所以别把当场就炸当成保证。

笔者对着卡片给您数一遍：#1 指的是第 2 回 free 的第 6 行。freed by 开头的一段，指的是头一回 free 的第 5 行。previously allocated 开头的一段，指的是 malloc 的第 4 行。SUMMARY 报的名目是 double-free。

```terminal 带 ASan 的那一回
$ gcc -std=c17 -Wall -Wextra -g -fsanitize=address double_free.c -o double_free_asan
$ ./double_free_asan
=================================================================
==63==ERROR: AddressSanitizer: attempting double-free on 0x502000000010 in thread T0:
    #0 0x73ed62cfc4d8 in free ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:52
    #1 0x58b783d6e1da in main /home/student/c-journey/memory-bugs/double_free.c:6
    #2 0x73ed6282a1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #3 0x73ed6282a28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #4 0x58b783d6e0e4 in _start (/home/student/c-journey/memory-bugs/double_free_asan+0x10e4) (BuildId: 49bceabdc6170158c898e3b11572e36e7ca7bab4)

0x502000000010 is located 0 bytes inside of 16-byte region [0x502000000010,0x502000000020)
freed by thread T0 here:
    #0 0x73ed62cfc4d8 in free ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:52
    #1 0x58b783d6e1ce in main /home/student/c-journey/memory-bugs/double_free.c:5
    #2 0x73ed6282a1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #3 0x73ed6282a28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #4 0x58b783d6e0e4 in _start (/home/student/c-journey/memory-bugs/double_free_asan+0x10e4) (BuildId: 49bceabdc6170158c898e3b11572e36e7ca7bab4)

previously allocated by thread T0 here:
    #0 0x73ed62cfd9c7 in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:69
    #1 0x58b783d6e1be in main /home/student/c-journey/memory-bugs/double_free.c:4
    #2 0x73ed6282a1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #3 0x73ed6282a28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #4 0x58b783d6e0e4 in _start (/home/student/c-journey/memory-bugs/double_free_asan+0x10e4) (BuildId: 49bceabdc6170158c898e3b11572e36e7ca7bab4)

SUMMARY: AddressSanitizer: double-free ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:52 in free
==63==ABORTING
```

带上 -fsanitize=address 重编的时候，上一张卡里印过 gcc 的警告和 note，这一回编译它还是原样报了一遍，笔者在卡片里就没再贴。防的法子您手里已经有了：free 完了把 p 置成 NULL，第 2 回 free 递上去的就是 NULL。而 free(NULL) 是安全的，笔者实测过它，递过去的是 NULL，它直接就回来了。

## 还完了还接着用

还完了接着用，是比重复释放更会装的一种。请您把下面的程序敲进 use_after_free.c，它把 42 存了进去，还了，跟着又把 p[0] 读了出来：

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int* p = malloc(sizeof(int) * 4);
    p[0] = 42;
    free(p);
    printf("%d\n", p[0]);
    return 0;
}
```

```terminal 编译有警告，裸跑也不吭声
$ gcc -std=c17 -Wall -Wextra use_after_free.c -o use_after_free
use_after_free.c: In function ‘main’:
use_after_free.c:8:5: warning: pointer ‘p’ used after ‘free’ [-Wuse-after-free]
    8 |     printf("%d\n", p[0]);
      |     ^~~~~~~~~~~~~~~~~~~~
use_after_free.c:7:5: note: call to ‘free’ here
    7 |     free(p);
      |     ^~~~~~~
$ ./use_after_free
-1571755953
```

gcc 的警告跟上一节是同一个名目，p 确实在 free 之后被用了一次。裸跑是没炸的，可是交回来的数是 -1571755953，42 早就不在了。这个数每回跑出来的都不一样，卡片上印的是笔者那一回跑出来的。内存还回去了，malloc 拿它的头几个字节放自己的管理信息，上一章的 leftover.c 演过同样的戏，读到的就是管理信息里的数。这一段的运气好在没炸，数已经是错的了。您换了机器换了时刻，它也许交回来的是 42，也许当场就把程序带崩了，哪一副面孔都是当不得证据的。

```terminal 带 ASan 的那一回
$ gcc -std=c17 -Wall -Wextra -g -fsanitize=address use_after_free.c -o use_after_free_asan
$ ./use_after_free_asan
=================================================================
==85==ERROR: AddressSanitizer: heap-use-after-free on address 0x502000000010 at pc 0x5f4d46dff2e7 bp 0x7ffd917e32f0 sp 0x7ffd917e32e0
READ of size 4 at 0x502000000010 thread T0
    #0 0x5f4d46dff2e6 in main /home/student/c-journey/memory-bugs/use_after_free.c:8
    #1 0x71323a22a1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #2 0x71323a22a28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #3 0x5f4d46dff184 in _start (/home/student/c-journey/memory-bugs/use_after_free_asan+0x1184) (BuildId: 71beb18fa7d7391668d95aebdb995a6ad71d9597)

0x502000000010 is located 0 bytes inside of 16-byte region [0x502000000010,0x502000000020)
freed by thread T0 here:
    #0 0x71323a6fc4d8 in free ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:52
    #1 0x5f4d46dff2af in main /home/student/c-journey/memory-bugs/use_after_free.c:7
    #2 0x71323a22a1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #3 0x71323a22a28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #4 0x5f4d46dff184 in _start (/home/student/c-journey/memory-bugs/use_after_free_asan+0x1184) (BuildId: 71beb18fa7d7391668d95aebdb995a6ad71d9597)

previously allocated by thread T0 here:
    #0 0x71323a6fd9c7 in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:69
    #1 0x5f4d46dff25e in main /home/student/c-journey/memory-bugs/use_after_free.c:5
    #2 0x71323a22a1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #3 0x71323a22a28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #4 0x5f4d46dff184 in _start (/home/student/c-journey/memory-bugs/use_after_free_asan+0x1184) (BuildId: 71beb18fa7d7391668d95aebdb995a6ad71d9597)

SUMMARY: AddressSanitizer: heap-use-after-free /home/student/c-journey/memory-bugs/use_after_free.c:8 in main
```

影子字节和图例的两段跟这件事关系不大，笔者照第 21 章的办法没贴。还有一句要交代的是，编译这一回的时候 gcc 照样把 -Wuse-after-free 的警告连同 note 又报了，跟前一张卡印的一模一样，这里就不重录了。带 ASan 报出来的名目是 heap-use-after-free，READ of size 4 说的是读了一个 int，#0 一行指的是第 8 行的 printf，freed by 开头的一段指的是第 7 行的 free，前后两件事一对照的话，毛病就齐了。防的法子也是上一章的旧招：free 完了把 p 置成 NULL，往后要有人不小心碰了它，if (p != NULL) 当场就拦下了。

## 写到堆上格子的外头

[第 21 章的越界写](../05-arrays-text/21-out-of-bounds.md)落在栈上的数组里，这一回把越界的地方挪到堆上去。请您把下面的程序敲进 heap_over.c，领的是 3 个 int 的格子，写进下标 3 的是第 4 格：

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int* p = malloc(3 * sizeof(int));
    p[3] = 7;
    printf("%d\n", p[3]);
    free(p);
    return 0;
}
```

```terminal 裸跑看着没事
$ gcc -std=c17 -Wall -Wextra heap_over.c -o heap_over
$ ./heap_over
7
```

编译的时候一声没吭，跑起来也把 7 交回来了，看上去全都是对的。写出去的 4 个字节落在哪儿了？笔者在它隔壁又领了一块内存、填上 111 试过：越界写完回头去读，111 还是原来的 111，连跑两回都是一样的。本机它落进了 p 自己那块没人用的富余里，malloc 的管理信息和隔壁那块都没碰着。别的机器、别的分配器上就说不准了。没炸算是运气好的，写坏的要是别人家的数据，毛病就得等别人发作的时候才轮到您知道。

```terminal 带 ASan 的那一回
$ gcc -std=c17 -Wall -Wextra -g -fsanitize=address heap_over.c -o heap_over_asan
$ ./heap_over_asan
=================================================================
==107==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x50200000001c at pc 0x5d9aaae822a2 bp 0x7ffc47c3b910 sp 0x7ffc47c3b900
WRITE of size 4 at 0x50200000001c thread T0
    #0 0x5d9aaae822a1 in main /home/student/c-journey/memory-bugs/heap_over.c:6
    #1 0x7820d002a1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #2 0x7820d002a28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #3 0x5d9aaae82184 in _start (/home/student/c-journey/memory-bugs/heap_over_asan+0x1184) (BuildId: 4a8e69e1dd538e1d7e0fc3aaada126df5c3c01d5)

0x50200000001c is located 0 bytes after 12-byte region [0x502000000010,0x50200000001c)
allocated by thread T0 here:
    #0 0x7820d04fd9c7 in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:69
    #1 0x5d9aaae8225e in main /home/student/c-journey/memory-bugs/heap_over.c:5
    #2 0x7820d002a1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #3 0x7820d002a28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #4 0x5d9aaae82184 in _start (/home/student/c-journey/memory-bugs/heap_over_asan+0x1184) (BuildId: 4a8e69e1dd538e1d7e0fc3aaada126df5c3c01d5)

SUMMARY: AddressSanitizer: heap-buffer-overflow /home/student/c-journey/memory-bugs/heap_over.c:6 in main
```

ASan 报的名目是 heap-buffer-overflow，WRITE of size 4 说的是写了一个 int，#0 指的是第 6 行的 p[3] = 7。报告中间的一行 0 bytes after 12-byte region 说的是位置，写出去的字节恰好压在 12 个字节的格子末尾上。allocated by 开头的一段把格子的出身也交代了，是第 5 行的 malloc 领来的。影子字节的两段笔者没贴，跟第 21 章是一样的道理。

防的法子第 21 章立过了：长度是要记下来的，查下标的牌子立在访问的前头。malloc 领来的块上没有写着长度的牌子，个数是要您自己拿变量存下来的，grow.c 里的 capacity 干的就是这个活。

## 工具不吭声的时候

前头的几种，ASan 样样都抓到了。有一种它偏偏抓不到。请您把下面的程序敲进 uninit_read.c，领了 4 个 int 一格没填，把四个格子的和求了出来：

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int* p = malloc(4 * sizeof(int));
    int sum = p[0] + p[1] + p[2] + p[3];
    printf("和是 %d\n", sum);
    free(p);
    return 0;
}
```

```terminal 编译器看见了，ASan 没吭声
$ gcc -std=c17 -Wall -Wextra -g -fsanitize=address uninit_read.c -o uninit_read_asan
uninit_read.c: In function ‘main’:
uninit_read.c:6:16: warning: ‘*p’ is used uninitialized [-Wuninitialized]
    6 |     int sum = p[0] + p[1] + p[2] + p[3];
      |               ~^~~
uninit_read.c:6:23: warning: ‘*<unknown>’ is used uninitialized [-Wuninitialized]
    6 |     int sum = p[0] + p[1] + p[2] + p[3];
      |                      ~^~~
uninit_read.c:6:30: warning: ‘*<unknown>’ is used uninitialized [-Wuninitialized]
    6 |     int sum = p[0] + p[1] + p[2] + p[3];
      |                             ~^~~
uninit_read.c:6:37: warning: ‘*<unknown>’ is used uninitialized [-Wuninitialized]
    6 |     int sum = p[0] + p[1] + p[2] + p[3];
      |                                    ~^~~
$ ./uninit_read_asan
和是 -84215048
```

gcc 在编译的时候就连给您四条 used uninitialized 的警告，ASan 跑完了一趟，它的报告是一个字都没有的，交回来的和是 -84215048，四个格子里装的数是谁也没存过的。上一章立过的旧话在这儿照旧使：malloc 领来的格子，里头的数一律当二手的看。ASan 为什么不抓？它是看着内存的地界干活的，哪块地借出去了、还回来了、格子画到哪儿为止，它都是有记录的。至于格子里装的数有没有存过，它是没有记录的。管读没初始化的工具名字是 MemorySanitizer，gcc 是认这个选项的，真用起来的时候要另配一套环境，这一章就不展开了，您知道有它就行。

ASan 的本事还有一道边界：它只看得见程序实际跑过的路。毛病要是被您藏在没执行到的分支里，它是一个字都不会说的，出事的分支要是从来没轮到过，它的报告就回回都是干净的。所以报告干净不代表程序干净，第 21 章立过的话，到了这一章还能再长一截，工具不吭声的时候，也不等于是干净的。

内存之外的另一类毛病出在语言自己的规则上，[第 6 章演示过的加法越过边界](../02-data/06-types.md)就是其中的一种。抓它的工具是 -fsanitize=undefined，它的通称是 UBSan，跟 ASan 是各管一头的：ASan 管内存的地界，它管语言的规则。请您把下面的程序敲进 over.c：

```c
#include <stdio.h>

int main(void) {
    int big = 2147483647;
    big = big + 1;
    printf("big 是 %d\n", big);
    return 0;
}
```

```terminal UBSan 当场报的是语言规则
$ gcc -std=c17 -Wall -Wextra -g -fsanitize=undefined over.c -o over
$ ./over
over.c:5:9: runtime error: signed integer overflow: 2147483647 + 1 cannot be represented in type 'int'
big 是 -2147483648
```

把毛病报在明处的是 runtime error 一行：报出来的是 2147483647 再加 1，int 是装不下的，加法越过了边界。它报完了还接着跑，交回来的 -2147483648 是绕回头的数，这个下场本身也是不保证的，您换了编译器换了优化，结果是可能跟着变的。还有个法子是您把 -fsanitize=address 和 -fsanitize=undefined 一起带上，两头的毛病就都有人管了。

工具的名单上还有一个名字叫 Valgrind 的，装的法子是 sudo apt install valgrind，用的时候程序不用重编，跑的时候它把泄漏也点了名，代价是跑起来的速度慢了不少。本章用的 ASan 是编进程序里的，Valgrind 是在程序外头看着的，两条路您挑顺手的走。

## 把藏起来的三处毛病抓出来

下面的程序里藏着三处内存毛病。请您把它敲进 buggy.c，用 ASan 编译了跑一回，照着报告的内容抓一个改一个，改完了就重跑，改到 ASan 一声不吭了才算完。裸跑的一回也值得对一对，它是会炸在半道上的，炸的地方跟 ASan 抓的头一个还不是同一处。

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int* scores = malloc(4 * sizeof(int));
    if (scores == NULL) {
        return 1;
    }
    for (int i = 0; i <= 4; i = i + 1) {
        scores[i] = i * 10;
    }
    for (int i = 0; i < 4; i = i + 1) {
        printf("%d ", scores[i]);
    }
    printf("\n");
    free(scores);
    free(scores);
    printf("合计 %d\n", scores[0] + scores[1] + scores[2] + scores[3]);
    return 0;
}
```

```terminal 裸跑的一回
$ gcc -std=c17 -Wall -Wextra buggy.c -o buggy
buggy.c: In function ‘main’:
buggy.c:18:67: warning: pointer ‘scores’ used after ‘free’ [-Wuse-after-free]
   18 |     printf("合计 %d\n", scores[0] + scores[1] + scores[2] + scores[3]);
      |                                                                   ^
buggy.c:16:5: note: call to ‘free’ here
   16 |     free(scores);
      |     ^~~~~~~~~~~~
buggy.c:18:55: warning: pointer ‘scores’ used after ‘free’ [-Wuse-after-free]
   18 |     printf("合计 %d\n", scores[0] + scores[1] + scores[2] + scores[3]);
      |                                                       ^
buggy.c:16:5: note: call to ‘free’ here
   16 |     free(scores);
      |     ^~~~~~~~~~~~
buggy.c:18:43: warning: pointer ‘scores’ used after ‘free’ [-Wuse-after-free]
   18 |     printf("合计 %d\n", scores[0] + scores[1] + scores[2] + scores[3]);
      |                                           ^
buggy.c:16:5: note: call to ‘free’ here
   16 |     free(scores);
      |     ^~~~~~~~~~~~
buggy.c:18:31: warning: pointer ‘scores’ used after ‘free’ [-Wuse-after-free]
   18 |     printf("合计 %d\n", scores[0] + scores[1] + scores[2] + scores[3]);
      |                         ~~~~~~^~~
buggy.c:16:5: note: call to ‘free’ here
   16 |     free(scores);
      |     ^~~~~~~~~~~~
buggy.c:17:5: warning: pointer ‘scores’ used after ‘free’ [-Wuse-after-free]
   17 |     free(scores);
      |     ^~~~~~~~~~~~
buggy.c:16:5: note: call to ‘free’ here
   16 |     free(scores);
      |     ^~~~~~~~~~~~
$ ./buggy
0 10 20 30 
free(): double free detected in tcache 2
Aborted
```

裸跑炸在还了两回上，glibc 的岗哨把它按住了。可这还是后头的事，等您用 ASan 跑了一回，抓上来的头一个毛病在更前面。

```terminal 第 1 处：越界写
$ gcc -std=c17 -Wall -Wextra -g -fsanitize=address buggy.c -o buggy_asan
buggy.c: In function ‘main’:
buggy.c:18:67: warning: pointer ‘scores’ used after ‘free’ [-Wuse-after-free]
   18 |     printf("合计 %d\n", scores[0] + scores[1] + scores[2] + scores[3]);
      |                                                                   ^
buggy.c:16:5: note: call to ‘free’ here
   16 |     free(scores);
      |     ^~~~~~~~~~~~
buggy.c:18:55: warning: pointer ‘scores’ used after ‘free’ [-Wuse-after-free]
   18 |     printf("合计 %d\n", scores[0] + scores[1] + scores[2] + scores[3]);
      |                                                       ^
buggy.c:16:5: note: call to ‘free’ here
   16 |     free(scores);
      |     ^~~~~~~~~~~~
buggy.c:18:43: warning: pointer ‘scores’ used after ‘free’ [-Wuse-after-free]
   18 |     printf("合计 %d\n", scores[0] + scores[1] + scores[2] + scores[3]);
      |                                           ^
buggy.c:16:5: note: call to ‘free’ here
   16 |     free(scores);
      |     ^~~~~~~~~~~~
buggy.c:18:31: warning: pointer ‘scores’ used after ‘free’ [-Wuse-after-free]
   18 |     printf("合计 %d\n", scores[0] + scores[1] + scores[2] + scores[3]);
      |                         ~~~~~~^~~
buggy.c:16:5: note: call to ‘free’ here
   16 |     free(scores);
      |     ^~~~~~~~~~~~
buggy.c:17:5: warning: pointer ‘scores’ used after ‘free’ [-Wuse-after-free]
   17 |     free(scores);
      |     ^~~~~~~~~~~~
buggy.c:16:5: note: call to ‘free’ here
   16 |     free(scores);
      |     ^~~~~~~~~~~~
$ ./buggy_asan
=================================================================
==47==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x502000000020 at pc 0x5e5cbbf742f8 bp 0x7ffc434b8080 sp 0x7ffc434b8070
WRITE of size 4 at 0x502000000020 thread T0
    #0 0x5e5cbbf742f7 in main /home/student/c-journey/memory-bugs/buggy.c:10
    #1 0x75e6ab22a1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #2 0x75e6ab22a28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #3 0x5e5cbbf741a4 in _start (/home/student/c-journey/memory-bugs/buggy_asan+0x11a4) (BuildId: edb0100737df944f919e5bc57f899a662d80eafb)

0x502000000020 is located 0 bytes after 16-byte region [0x502000000010,0x502000000020)
allocated by thread T0 here:
    #0 0x75e6ab6fd9c7 in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:69
    #1 0x5e5cbbf7427e in main /home/student/c-journey/memory-bugs/buggy.c:5
    #2 0x75e6ab22a1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #3 0x75e6ab22a28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #4 0x5e5cbbf741a4 in _start (/home/student/c-journey/memory-bugs/buggy_asan+0x11a4) (BuildId: edb0100737df944f919e5bc57f899a662d80eafb)

SUMMARY: AddressSanitizer: heap-buffer-overflow /home/student/c-journey/memory-bugs/buggy.c:10 in main
```

第 1 处在第 10 行：for 的条件写的是 i <= 4，4 个格子被灌了 5 回，第 5 回写的就是界外的格子。报告中间的一行 0 bytes after 16-byte region 说的是位置，写出去的字节恰好压在 16 个字节的格子末尾上。影子字节和图例的两段笔者照旧没贴。改的时候把 i <= 4 收成 i < 4 就行，改完了就重编重跑。

```terminal 第 2 处：重复释放
$ gcc -std=c17 -Wall -Wextra -g -fsanitize=address buggy.c -o buggy_asan
buggy.c: In function ‘main’:
buggy.c:18:67: warning: pointer ‘scores’ used after ‘free’ [-Wuse-after-free]
   18 |     printf("合计 %d\n", scores[0] + scores[1] + scores[2] + scores[3]);
      |                                                                   ^
buggy.c:16:5: note: call to ‘free’ here
   16 |     free(scores);
      |     ^~~~~~~~~~~~
buggy.c:18:55: warning: pointer ‘scores’ used after ‘free’ [-Wuse-after-free]
   18 |     printf("合计 %d\n", scores[0] + scores[1] + scores[2] + scores[3]);
      |                                                       ^
buggy.c:16:5: note: call to ‘free’ here
   16 |     free(scores);
      |     ^~~~~~~~~~~~
buggy.c:18:43: warning: pointer ‘scores’ used after ‘free’ [-Wuse-after-free]
   18 |     printf("合计 %d\n", scores[0] + scores[1] + scores[2] + scores[3]);
      |                                           ^
buggy.c:16:5: note: call to ‘free’ here
   16 |     free(scores);
      |     ^~~~~~~~~~~~
buggy.c:18:31: warning: pointer ‘scores’ used after ‘free’ [-Wuse-after-free]
   18 |     printf("合计 %d\n", scores[0] + scores[1] + scores[2] + scores[3]);
      |                         ~~~~~~^~~
buggy.c:16:5: note: call to ‘free’ here
   16 |     free(scores);
      |     ^~~~~~~~~~~~
buggy.c:17:5: warning: pointer ‘scores’ used after ‘free’ [-Wuse-after-free]
   17 |     free(scores);
      |     ^~~~~~~~~~~~
buggy.c:16:5: note: call to ‘free’ here
   16 |     free(scores);
      |     ^~~~~~~~~~~~
$ ./buggy_asan
0 10 20 30 
=================================================================
==64==ERROR: AddressSanitizer: attempting double-free on 0x502000000010 in thread T0:
    #0 0x743fc3efc4d8 in free ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:52
    #1 0x59ad9037739c in main /home/student/c-journey/memory-bugs/buggy.c:17
    #2 0x743fc3a2a1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #3 0x743fc3a2a28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #4 0x59ad903771a4 in _start (/home/student/c-journey/memory-bugs/buggy_asan+0x11a4) (BuildId: e169cc6b4c8d63df348972934a19b61181f061b7)

0x502000000010 is located 0 bytes inside of 16-byte region [0x502000000010,0x502000000020)
freed by thread T0 here:
    #0 0x743fc3efc4d8 in free ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:52
    #1 0x59ad90377390 in main /home/student/c-journey/memory-bugs/buggy.c:16
    #2 0x743fc3a2a1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #3 0x743fc3a2a28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #4 0x59ad903771a4 in _start (/home/student/c-journey/memory-bugs/buggy_asan+0x11a4) (BuildId: e169cc6b4c8d63df348972934a19b61181f061b7)

previously allocated by thread T0 here:
    #0 0x743fc3efd9c7 in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:69
    #1 0x59ad9037727e in main /home/student/c-journey/memory-bugs/buggy.c:5
    #2 0x743fc3a2a1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #3 0x743fc3a2a28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #4 0x59ad903771a4 in _start (/home/student/c-journey/memory-bugs/buggy_asan+0x11a4) (BuildId: e169cc6b4c8d63df348972934a19b61181f061b7)

SUMMARY: AddressSanitizer: double-free ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:52 in free
==64==ABORTING
```

第 2 处在两行 free 上：第 16 行还了一回，第 17 行又还了一回，跟本章第二节的 double_free.c 是同一个毛病。改的法子是把第 17 行删掉，这一行删了，排在它后头的行号就都往前挪一格，报告里的行号以您改完的文件为准。改完了您就重编重跑，ASan 又换了一副面孔等着：

```terminal 第 3 处：释放以后还用
$ gcc -std=c17 -Wall -Wextra -g -fsanitize=address buggy.c -o buggy_asan
buggy.c: In function ‘main’:
buggy.c:17:67: warning: pointer ‘scores’ used after ‘free’ [-Wuse-after-free]
   17 |     printf("合计 %d\n", scores[0] + scores[1] + scores[2] + scores[3]);
      |                                                                   ^
buggy.c:16:5: note: call to ‘free’ here
   16 |     free(scores);
      |     ^~~~~~~~~~~~
buggy.c:17:55: warning: pointer ‘scores’ used after ‘free’ [-Wuse-after-free]
   17 |     printf("合计 %d\n", scores[0] + scores[1] + scores[2] + scores[3]);
      |                                                       ^
buggy.c:16:5: note: call to ‘free’ here
   16 |     free(scores);
      |     ^~~~~~~~~~~~
buggy.c:17:43: warning: pointer ‘scores’ used after ‘free’ [-Wuse-after-free]
   17 |     printf("合计 %d\n", scores[0] + scores[1] + scores[2] + scores[3]);
      |                                           ^
buggy.c:16:5: note: call to ‘free’ here
   16 |     free(scores);
      |     ^~~~~~~~~~~~
buggy.c:17:31: warning: pointer ‘scores’ used after ‘free’ [-Wuse-after-free]
   17 |     printf("合计 %d\n", scores[0] + scores[1] + scores[2] + scores[3]);
      |                         ~~~~~~^~~
buggy.c:16:5: note: call to ‘free’ here
   16 |     free(scores);
      |     ^~~~~~~~~~~~
$ ./buggy_asan
0 10 20 30 
=================================================================
==81==ERROR: AddressSanitizer: heap-use-after-free on address 0x502000000010 at pc 0x6292546373c8 bp 0x7ffc674c1850 sp 0x7ffc674c1840
READ of size 4 at 0x502000000010 thread T0
    #0 0x6292546373c7 in main /home/student/c-journey/memory-bugs/buggy.c:17
    #1 0x727fee22a1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #2 0x727fee22a28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #3 0x6292546371a4 in _start (/home/student/c-journey/memory-bugs/buggy_asan+0x11a4) (BuildId: 2d7754abcc36b9917d7e40ba7278f93c9e8a6ee5)

0x502000000010 is located 0 bytes inside of 16-byte region [0x502000000010,0x502000000020)
freed by thread T0 here:
    #0 0x727fee6fc4d8 in free ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:52
    #1 0x629254637390 in main /home/student/c-journey/memory-bugs/buggy.c:16
    #2 0x727fee22a1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #3 0x727fee22a28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #4 0x6292546371a4 in _start (/home/student/c-journey/memory-bugs/buggy_asan+0x11a4) (BuildId: 2d7754abcc36b9917d7e40ba7278f93c9e8a6ee5)

previously allocated by thread T0 here:
    #0 0x727fee6fd9c7 in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:69
    #1 0x62925463727e in main /home/student/c-journey/memory-bugs/buggy.c:5
    #2 0x727fee22a1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #3 0x727fee22a28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #4 0x6292546371a4 in _start (/home/student/c-journey/memory-bugs/buggy_asan+0x11a4) (BuildId: 2d7754abcc36b9917d7e40ba7278f93c9e8a6ee5)

SUMMARY: AddressSanitizer: heap-use-after-free /home/student/c-journey/memory-bugs/buggy.c:17 in main
```

第 3 处还是老相识：还完了以后，末行的合计把四个格子又读了一遍，报告的 freed by 和 #0 把前后两处都指了，影子字节的两段笔者没贴。改的法子是把合计的一句挪到 free 的前头去，算完了再还，顺手把只印换行的 `printf("\n")` 删了，留着的跑出来是两行。free 完了把 scores 置成 NULL 的旧招也带上。改到 ASan 一声不吭了，屏幕上交回来的就是下面这一行：

```terminal 三处都改完，ASan 一声不吭
$ gcc -std=c17 -Wall -Wextra buggy.c -o buggy
$ ./buggy
0 10 20 30 合计 60
$ gcc -std=c17 -Wall -Wextra -g -fsanitize=address buggy.c -o buggy_asan
$ ./buggy_asan
0 10 20 30 合计 60
```

修好的答案存成了 [ex1_fixed.c](../../examples/06-pointers/28-memory-bugs/ex1_fixed.c)，笔者带 ASan 和裸跑各跑了一回，交回来的都是这一行。

::: details 参考答案
您要改的地方有三处。for 的条件收成了 i < 4，第 2 回 free 整句删掉了，合计的一句挪到了 free 的前头，只印换行的 `printf("\n")` 删掉了，free 完了还顺手把指针置成了 NULL。修好的源文件是 [ex1_fixed.c](../../examples/06-pointers/28-memory-bugs/ex1_fixed.c)：

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int* scores = malloc(4 * sizeof(int));
    if (scores == NULL) {
        return 1;
    }
    for (int i = 0; i < 4; i = i + 1) {
        scores[i] = i * 10;
    }
    for (int i = 0; i < 4; i = i + 1) {
        printf("%d ", scores[i]);
    }
    printf("合计 %d\n", scores[0] + scores[1] + scores[2] + scores[3]);
    free(scores);
    scores = NULL;
    return 0;
}
```

笔者带 ASan 和裸跑各跑了一回，交回来的都是 0 10 20 30 合计 60，检测工具是一个字都没多说的。
:::

## 单元六自查

第六单元的五章，咱们各对一道，都是能亲手跑出来的，答案连源文件都折在下面了。

查第 24 章的这道：您把 age 的地址和大小一起印出来，印出来的要有两回，大小回回该是一样的 4，地址回回该是换的，两行都对上了才算过。

::: details 参考答案
答案的源文件是 [ex2_address_size.c](../../examples/06-pointers/28-memory-bugs/ex2_address_size.c)，咱们跑了两回：

```c
#include <stdio.h>

int main(void) {
    int age = 20;

    printf("age 的地址是 %p\n", (void*)&age);
    printf("age 占 %zu 个字节\n", sizeof(age));
    return 0;
}
```

```terminal 编译并运行，跑两回
$ gcc -std=c17 -Wall -Wextra ex2_address_size.c -o ex2_address_size
$ ./ex2_address_size
age 的地址是 0x7fff9ac75bd4
age 占 4 个字节
$ ./ex2_address_size
age 的地址是 0x7ffe95932844
age 占 4 个字节
```

咱们看到的是地址回回换，4 是回回一样的，大小是编译的时候定下来的，地址是启动的时候随机化的。
:::

查第 25 章的这道：您声明一个装着 7、8、9 的 int 数组 scores，跟着声明的是指着它的指针 p，印出来的是 p 和 p + 2，该看到的差是 8 个字节，差的数不对的话，元素就是走错了。

::: details 参考答案
答案的源文件是 [ex3_two_steps.c](../../examples/06-pointers/28-memory-bugs/ex3_two_steps.c)，咱们录了两回：

```c
#include <stdio.h>

int main(void) {
    int scores[3] = {7, 8, 9};
    int* p = scores;

    printf("p     是 %p\n", (void*)p);
    printf("p + 2 是 %p\n", (void*)(p + 2));
    return 0;
}
```

```terminal 编译并运行，跑两回
$ gcc -std=c17 -Wall -Wextra ex3_two_steps.c -o ex3_two_steps
$ ./ex3_two_steps
p     是 0x7ffd396fe2cc
p + 2 是 0x7ffd396fe2d4
$ ./ex3_two_steps
p     是 0x7ffcbe63a2ec
p + 2 是 0x7ffcbe63a2f4
```

笔者录下来的两回，差都是 8：int 的一个元素 4 个字节，p + 2 走的是两个元素，8 个字节就是卡片上该看到的差。
:::

查第 26 章的这道：数组装的是 78、92、85、66、41，您把它递进 min_max 函数，最大和最小的两个结果走的都是指针，main 里印的是下面这一行：

```text
最大 92，最小 41
```

::: details 参考答案
答案的源文件是 [ex4_min_max.c](../../examples/06-pointers/28-memory-bugs/ex4_min_max.c)，咱们一趟遍历把两样都找了出来：

```c
#include <stdio.h>

void min_max(int scores[], int length, int* max, int* min) {
    *max = scores[0];
    *min = scores[0];
    for (int i = 1; i < length; i = i + 1) {
        if (scores[i] > *max) {
            *max = scores[i];
        }
        if (scores[i] < *min) {
            *min = scores[i];
        }
    }
}

int main(void) {
    int scores[5] = {78, 92, 85, 66, 41};
    int max = 0;
    int min = 0;

    min_max(scores, 5, &max, &min);
    printf("最大 %d，最小 %d\n", max, min);
    return 0;
}
```

```terminal 编译并运行
$ gcc -std=c17 -Wall -Wextra ex4_min_max.c -o ex4_min_max
$ ./ex4_min_max
最大 92，最小 41
```

咱们拿的是 scores[0] 当起步数，一趟循环比完了，*max 和 *min 存的是各自该装的数，格数是自己带的，第 25 章立的“长度要咱们自己带”又使上了一回。
:::

查第 27 章的这道：下面的程序领了内存就收工，忘了还。您把它敲进 leak8.c，用带 -g 的 ASan 命令编译了跑一回，说出报告点的名目、漏了几个字节、#1 指到哪一行。然后把 free 补进收工的前头，补完了重跑一回，ASan 该一声不吭了。

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int* p = malloc(sizeof(int) * 8);
    if (p == NULL) {
        return 1;
    }
    for (int i = 0; i < 8; i = i + 1) {
        p[i] = i * 2;
    }
    printf("存好了 8 个数\n");
    return 0;
}
```

::: details 参考答案
笔者跑出来的报告是这么说的：

```terminal 忘了还的那一回
$ gcc -std=c17 -Wall -Wextra -g -fsanitize=address leak8.c -o leak8_asan
$ ./leak8_asan
存好了 8 个数

=================================================================
==69==ERROR: LeakSanitizer: detected memory leaks

Direct leak of 32 byte(s) in 1 object(s) allocated from:
    #0 0x7600a1cfd9c7 in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:69
    #1 0x63be5b80221e in main /home/student/c-journey/memory-bugs/leak8.c:5
    #2 0x7600a182a1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #3 0x7600a182a28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #4 0x63be5b802144 in _start (/home/student/c-journey/memory-bugs/leak8_asan+0x1144) (BuildId: ec7d70e7b2b346c6cb4608c8c714ade1ca2ac81e)

SUMMARY: AddressSanitizer: 32 byte(s) leaked in 1 allocation(s).
```

名目是 LeakSanitizer 的 detected memory leaks，漏的是 32 个字节，正好是 8 个 int 的份量，#1 指到的是第 5 行的 malloc。修的法子是在收工的前头补上 free(p) 和 p = NULL，补完了您就重跑，ASan 是一个字都没说的，屏幕上剩的也是“存好了 8 个数”。修好的源文件是 [ex5_leak_freed.c](../../examples/06-pointers/28-memory-bugs/ex5_leak_freed.c)。
:::

查第 28 章的这道：下面的程序把打印放在了 free 的后头。您把它敲进 lost_print.c，用 ASan 的命令跑一回，说出毛病的名目、READ 的字节数、#0 指到的行号，再把打印挪回 free 的前头重跑。

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int* data = malloc(2 * sizeof(int));
    if (data == NULL) {
        return 1;
    }
    data[0] = 7;
    data[1] = 8;
    free(data);
    printf("头一个是 %d\n", data[0]);
    return 0;
}
```

::: details 参考答案
笔者跑出来的报告是这么说的：

```terminal 释放以后还用的那一回
$ gcc -std=c17 -Wall -Wextra -g -fsanitize=address lost_print.c -o lost_print_asan
lost_print.c: In function ‘main’:
lost_print.c:12:5: warning: pointer ‘data’ used after ‘free’ [-Wuse-after-free]
   12 |     printf("头一个是 %d\n", data[0]);
      |     ^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
lost_print.c:11:5: note: call to ‘free’ here
   11 |     free(data);
      |     ^~~~~~~~~~
$ ./lost_print_asan
=================================================================
==122==ERROR: AddressSanitizer: heap-use-after-free on address 0x502000000010 at pc 0x63c26ee0433d bp 0x7ffc8362cd00 sp 0x7ffc8362ccf0
READ of size 4 at 0x502000000010 thread T0
    #0 0x63c26ee0433c in main /home/student/c-journey/memory-bugs/lost_print.c:12
    #1 0x7346a742a1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #2 0x7346a742a28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #3 0x63c26ee04184 in _start (/home/student/c-journey/memory-bugs/lost_print_asan+0x1184) (BuildId: b8afedd647fe37f2721e910c13b1f9e0baa6a7ff)

0x502000000010 is located 0 bytes inside of 8-byte region [0x502000000010,0x502000000018)
freed by thread T0 here:
    #0 0x7346a78fc4d8 in free ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:52
    #1 0x63c26ee04305 in main /home/student/c-journey/memory-bugs/lost_print.c:11
    #2 0x7346a742a1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #3 0x7346a742a28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #4 0x63c26ee04184 in _start (/home/student/c-journey/memory-bugs/lost_print_asan+0x1184) (BuildId: b8afedd647fe37f2721e910c13b1f9e0baa6a7ff)

previously allocated by thread T0 here:
    #0 0x7346a78fd9c7 in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:69
    #1 0x63c26ee0425e in main /home/student/c-journey/memory-bugs/lost_print.c:5
    #2 0x7346a742a1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #3 0x7346a742a28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #4 0x63c26ee04184 in _start (/home/student/c-journey/memory-bugs/lost_print_asan+0x1184) (BuildId: b8afedd647fe37f2721e910c13b1f9e0baa6a7ff)

SUMMARY: AddressSanitizer: heap-use-after-free /home/student/c-journey/memory-bugs/lost_print.c:12 in main
```

影子字节那一段笔者没贴。报告报的名目是 heap-use-after-free，READ of size 4 读的是一个 int，#0 指到的是第 12 行的 printf，freed by 指的是第 11 行的 free。修的法子是把打印挪回 free 的前头，存好了、印完了再还，修好的源文件是 [ex6_print_before_free.c](../../examples/06-pointers/28-memory-bugs/ex6_print_before_free.c)，重跑的时候 ASan 一声都没有吭，屏幕上交回来的是“头一个是 7”。
:::

下一章给 scores.txt 动工的时候，您就知道程序一退就没影的成绩该上哪儿落脚了。
