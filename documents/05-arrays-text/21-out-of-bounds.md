---
title: "下标越界"
description: "亲眼看越界读写的三种下场，用 -fsanitize=address 抓越界，把访问前的下标检查立起来，把二分查找的边界写对。"
chapter: 21
order: 21
tags: [arrays]
difficulty: beginner
platform: host
c_standard: 17
---

# 下标越界

只有 3 个格子的数组，您拿 5 当下标去取，gcc 是一个字都不拦的，编出来的程序照样跑，还交回来了一个数。这个数是打哪儿来的，当的是不是真数，得您亲眼看过了才知道。

检查的家当是 gcc 自带的：编译的时候带上 -fsanitize=address，越界的读写当场就被它按住。卡片是笔者在 Ubuntu 24.04、gcc 13.3.0 的环境里录下来的，您装的版本跟它相同的话，跑出来的样子就对得上。

## 指到格子外头，读回来的都是什么

arrays 的邻居 bounds 是本章的家。您做完上一章的时候终端还待在 arrays 里，回程的 cd 不能省，省了文件夹就建进上一章的里面去了。

```bash
cd ~/c-journey
mkdir bounds
cd bounds
```

头一个实验是越界的读。请您把下面的程序敲进 read_over.c，练完了就删：

```c
#include <stdio.h>

int main(void) {
    int scores[3] = {90, 85, 72};
    int i = 5;
    printf("scores[%d] 是 %d\n", i, scores[i]);
    return 0;
}
```

```terminal 越界读，连跑三回
$ gcc -std=c17 -Wall -Wextra read_over.c -o read_over
$ ./read_over
scores[5] 是 1440220688
$ ./read_over
scores[5] 是 -725653168
$ ./read_over
scores[5] 是 -1517953456
```

数组的 3 个格子在声明里写得明明白白，scores[5] 是早就越界了的，gcc 编译的时候一个字都没说，跑起来也是不崩的，交回来的却是三个对不上的怪数，回回都是不一样的。这些数是从格子外头的内存里捞出来的，外头的内存装了什么，是谁也说不准的。换到您手里跑一回，多半跟笔者的又不相同，口径在这儿就立下了：越界的程序跑出来的数，是回回都当不得真的。底下还埋着一层更难缠的：哪一回捞上来的恰好是个看着合理的值，程序就装得跟没事人似的。

## 越界的写，踩到谁算谁的

越界的写比读更凶。请您敲进 write_over.c，练完了就删：

```c
#include <stdio.h>

int main(void) {
    int scores[3] = {90, 85, 72};
    int total = 0;
    scores[3] = 100;
    printf("total 是 %d\n", total);
    printf("scores[3] 里是 %d\n", scores[3]);
    return 0;
}
```

```terminal 越界写，这一回踩着了护栏
$ gcc -std=c17 -Wall -Wextra write_over.c -o write_over
$ ./write_over
total 是 0
scores[3] 里是 100
*** stack smashing detected ***: terminated
Aborted
```

scores[3] 的 100 落到了格子外头的位置。total 和 scores[3] 的两行是已经印出去了的，程序是死在 main 收尾的护栏检查上，最后一行的 Aborted 是 shell 报的，程序是没走到 return 就被强令结束的。栈是程序跑起来时放局部格子的内存，Ubuntu 的 gcc 默认开着栈保护，带数组这类局部格子的函数在末尾垫了护栏，越界的写正好踩在护栏上，收尾一查就对不上数了，系统把程序当场打死了。这是踩着护栏的下场。护栏也有失守的时候，您换了编译选项、换了机器的话，100 就悄悄落到了隔壁的格子里，改掉的是别人家的数，程序表面上还是好好的。崩了的下场是运气差，没崩的下场是运气好，对错是另一码事的。

## 编译选项一动，它就换一副面孔

同一个越界在默认的选项下是一副样子，-O2 下换的是另一副。-O2 是让 gcc 放开手优化的选项，它会按自己的理解改写代码。请您敲进 loop_sum.c，练完了就删，要走的是两种编法：

```c
#include <stdio.h>

int main(void) {
    int scores[3] = {90, 85, 72};
    int sum = 0;
    for (int i = 0; i <= 3; i = i + 1) {
        sum = sum + scores[i];
    }
    printf("sum 是 %d\n", sum);
    return 0;
}
```

```terminal 同一个程序，默认和 -O2 各编一回
$ gcc -std=c17 -Wall -Wextra loop_sum.c -o loop_sum
$ ./loop_sum
sum 是 -1457704201
$ gcc -std=c17 -Wall -Wextra -O2 loop_sum.c -o loop_sum_o2
loop_sum.c: In function ‘main’:
loop_sum.c:7:27: warning: iteration 3 invokes undefined behavior [-Waggressive-loop-optimizations]
    7 |         sum = sum + scores[i];
      |                     ~~~~~~^~~
loop_sum.c:6:23: note: within this loop
    6 |     for (int i = 0; i <= 3; i = i + 1) {
      |                     ~~^~~~
loop_sum.c:7:27: warning: array subscript 3 is above array bounds of ‘int[3]’ [-Warray-bounds=]
    7 |         sum = sum + scores[i];
      |                     ~~~~~~^~~
loop_sum.c:4:9: note: while referencing ‘scores’
    4 |     int scores[3] = {90, 85, 72};
      |         ^~~~~~
$ ./loop_sum_o2
sum 是 1629651191
$ ./loop_sum_o2
sum 是 -507942153
```

默认的编法下，sum 捞进来的是一个怪数。换成 -O2 的话，gcc 在编译期就把话挑明了，报告的原话写作 iteration 3 invokes undefined behavior，gcc 给轮数的编号是从 0 数起的，iteration 3 说的就是 i 等于 3 的那一轮，按 1、2、3、4 顺着数的话它排第 4，scores[3] 的越界就出在 i 等于 3 的当口，标准是不担保结果的，底下挂的标签，一枚的名字是 [-Waggressive-loop-optimizations]，另一枚的名字是 [-Warray-bounds=]。可编译器的话说得再明白，跑出来的 sum 还是没个准数，同一个程序连跑两回都是换数的。您数一数就知道，加对了的话 sum 本该是 247，卡片上的几个数是都不沾边的。口径在这儿再说一遍也不嫌多：越界的程序跑出来的什么都算不得数，编译器的话也只能当线索听了。

## 请 ASan 看着内存

裸跑是靠不住的，就请一个看门的进来。这件工具的名字是 AddressSanitizer，ASan 是它的通称，gcc 里是自带的，编译的时候您给它加一个 -fsanitize=address，程序里每次读写内存的动作它都看着，越界是当场按住的，报告里连行号都是给全的。命令里还带了 -g，调试信息您在[讲调试的那一章](../04-functions/18-check-one-function.md)用 gdb 的时候加过，报告里的行号靠它才指得准。

请您把 read_over.c 照下面的样子重新编一回再跑：

```terminal ASan 按住了越界的读
$ gcc -std=c17 -Wall -Wextra -g -fsanitize=address read_over.c -o read_over_asan
$ ./read_over_asan
=================================================================
==35==ERROR: AddressSanitizer: stack-buffer-overflow on address 0x74ca3dd00034 at pc 0x58ce597033d6 bp 0x7ffd6b7d2ab0 sp 0x7ffd6b7d2aa0
READ of size 4 at 0x74ca3dd00034 thread T0
    #0 0x58ce597033d5 in main /home/student/c-journey/bounds/read_over.c:6
    #1 0x74ca3fe2a1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #2 0x74ca3fe2a28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #3 0x58ce59703184 in _start (/home/student/c-journey/bounds/read_over_asan+0x1184) (BuildId: 377d538085d378f268bb7275acdcdf8ebf38b9f4)

Address 0x74ca3dd00034 is located in stack of thread T0 at offset 52 in frame
    #0 0x58ce59703258 in main /home/student/c-journey/bounds/read_over.c:3

  This frame has 1 object(s):
    [32, 44) 'scores' (line 4) <== Memory access at offset 52 overflows this variable
SUMMARY: AddressSanitizer: stack-buffer-overflow /home/student/c-journey/bounds/read_over.c:6 in main
```

报告的后半段（影子字节、对照表、HINT 和最后一行的 ABORTING）跟这次的事是关系不大的，笔者就没贴。ERROR 一栏说的是毛病的名字：stack-buffer-overflow，越界越的是栈上的格子。READ of size 4 说的是这回干的是读，读的是 4 个字节，正是一个 int 的大小。#0 一行把文件和行号都指了，指的正是 read_over.c:6，是 printf 里取 scores[5] 的地方。被越的格子也报了名字：scores 的 12 个字节排在栈上第 32 到 44 的位置，出事的地方在 52，出了 8 个字节的远，正好是两个格子的距离。头上的 0x 开头的地址和 35 这个进程号是回回都不同的，libc 和程序自己带的 BuildId 也是认环境的，换到您的机器上多半是另一个值，您对不上是正常的。

write_over 也请您照这么编一回、跑一回，报告换成的是 WRITE of size 4，行号指的是 scores[3] = 100 所在的行，毛病跟头一个实验是同一种的。

ASan 的脾气也得交代清楚。它看的是实际跑到的路，越界要是藏在没执行到的 if 里，它就一声不吭了，所以它安静并不代表程序没毛病，代表的是跑过的路是干净的。看门的差事是拿速度换的，编出来的程序跑得慢，占的内存也多，查毛病的时候开着，您定了稿、交了活，这个选项也就摘掉了。

## 查下标的牌子立在访问的前头

裸跑是靠不住的，ASan 是事后才抓的，管用的是把牌子立在访问的前头。请您敲进 [check_before.c](../../examples/05-arrays-text/21-out-of-bounds/check_before.c)，要跑的是两回，喂的数头一回是 2，第二回换的是 5：

```c
#include <stdio.h>

int main(void) {
    int scores[3] = {90, 85, 72};
    int i = 0;
    int got = 0;
    printf("要看几号格子（0 到 2）：");
    got = scanf("%d", &i);
    if (got != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    if (i >= 0 && i < 3) {
        printf("scores[%d] 是 %d\n", i, scores[i]);
    } else {
        printf("%d 出了 0 到 2 的范围，不取。\n", i);
    }
    return 0;
}
```

```terminal 牌子立在访问前头，两回各走一条路
$ gcc -std=c17 -Wall -Wextra check_before.c -o check_before
$ ./check_before
要看几号格子（0 到 2）：2
scores[2] 是 72
$ ./check_before
要看几号格子（0 到 2）：5
5 出了 0 到 2 的范围，不取。
```

if (i >= 0 && i < 3) 是本章要您带走的一句。&& 组合的两个条件，[讲条件写法的那一章](../03-control/11-conditions.md)都讲过：i >= 0 拦住负的，i < 3 拦住超出的，两头都过了才许取。往后写数组的活儿，三样边界得在心里过一遍：空着的数组怎么办（一个数都没装、长度是 0），头一格的下标是 0、数的时候别丢了，末一格的下标是长度减 1、过了它是要越界的。下一节的二分查找，考的就是这三样。

## 二分查找，边界一道一道过

一排排好了序的成绩里要找一个数，从头挨个比是一遍循环的事，10 个数的格子就要比 10 回。二分查找是快得多的，路数咱们摆出来看看：站到中间看一眼，要找的比中间的大，头一半就扔掉了，比中间的小的话，后一半也就扔掉了，一回合扔一半地问下去，10 个数问的回数顶多是 4 回。快的前提是表排好了序，乱序的表交给它就不灵了。

[find 的整个程序是 binary_search.c](../../examples/05-arrays-text/21-out-of-bounds/binary_search.c)，请您敲进去：

```c
#include <stdio.h>

int find(int scores[], int length, int target) {
    int low = 0;
    int high = length - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (scores[mid] == target) {
            return mid;
        }
        if (scores[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

int main(void) {
    int scores[10] = {60, 64, 72, 73, 78, 85, 88, 90, 91, 95};
    int target = 0;
    int got = 0;
    printf("要找的成绩：");
    got = scanf("%d", &target);
    if (got != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    int at = find(scores, sizeof(scores) / sizeof(scores[0]), target);
    if (at == -1) {
        printf("%d 不在表里\n", target);
    } else {
        printf("%d 在表里，下标是 %d\n", target, at);
    }
    return 0;
}
```

find 收的参数有三个：排好序的数组、长度、要找的数。写成 `scores[]` 的参数，收的其实是地址，长度要单独递一个参数的理由，就出在 sizeof 上：您把 scores 递进 find，它就不是整排格子了，sizeof 量出来的是 8 个字节，跟整排的 40 字节对不上，它量的是个地址。地址的详细说法在[讲地址的那一章](../06-pointers/24-addresses.md)，留给您的是现象：数组进了函数，长度是要自己带的，下标的检查全靠它。

```terminal 找得到和找不到
$ gcc -std=c17 -Wall -Wextra binary_search.c -o binary_search
$ ./binary_search
要找的成绩：88
88 在表里，下标是 6
$ ./binary_search
要找的成绩：99
99 不在表里
```

88 是怎么找到的，咱们用跟踪表走一遍就看清了：

| 轮 | low | high | mid | scores[mid] | 走法 |
| --- | --- | --- | --- | --- | --- |
| 1 | 0 | 9 | 4 | 78 | 比 88 小，low 改成 mid + 1，是 5 |
| 2 | 5 | 9 | 7 | 90 | 比 88 大，high 改成 mid - 1，是 6 |
| 3 | 5 | 6 | 5 | 85 | 比 88 小，low 改成 mid + 1，是 6 |
| 4 | 6 | 6 | 6 | 88 | 正中，交回 6 |

mid 的算式是 (low + high) / 2，整数除法把余数扔了，头一轮的 9 除以 2 得 4，mid 站的是偏左的格子。几条边界的道理，咱们一条一条说：

high 的起点是 length - 1，因为末一格的下标是长度减 1，length 号的格子是不存在的。起点守不住的话，您在下一节的头一个版本里就能见到它的下场。

循环的条件是 low <= high，您要是写浅成了 low < high，事情就坏了：low 和 high 挤成同一个号的时候，循环就退出来了，最后剩的一格是进不了门的，头一格和末一格不过是两个现成的例子，夹在中间的格子也一样跑不掉。

咱们往回缩的步子是 mid + 1 和 mid - 1，而不是 mid 本身：mid 是刚查过、排除掉的一格，留在圈里的话，圈是永远缩不拢的，程序也就转不出来了。

空表的情形咱们也是安排好了的：length 是 0 的话，high 算出来的就是 -1，low(0) <= high(-1) 是站不住的，循环是一回都不进的，find 交回来的就是 -1。空数组是不崩的，是边界写对了的功劳。

## 边界写错，三副样子各看一回

光看对的不踏实，写错的版本也各跑一回。三份程序的骨架跟 binary_search.c 是一模一样的，动的都是边界的一两行，请您各敲一个临时文件，练完了就删。

头一副是差一次的版本，high 的起点写的是 length。请您敲进 binary_over.c，动的只有一行：

```c
int low = 0;
int high = length;
```

```terminal high 写成 length，喂 88 喂 99，看着全对
$ gcc -std=c17 -Wall -Wextra binary_over.c -o binary_over
$ ./binary_over
要找的成绩：88
88 在表里，下标是 6
$ ./binary_over
要找的成绩：99
99 不在表里
```

88 找对了，99 也给了个像模像样的答案，您看着是挑不出错的。99 的这一路走到末尾，low 和 high 都挤到了 10，算出来的 mid 是 10，scores[10] 越界的那次读是真的发生了，越界的步子是一步没少走的。ASan 一上场就把真相摆出来了：

```terminal 同一份程序，ASan 一眼按住
$ gcc -std=c17 -Wall -Wextra -g -fsanitize=address binary_over.c -o binary_over_asan
$ ./binary_over_asan
要找的成绩：99
=================================================================
==56==ERROR: AddressSanitizer: stack-buffer-overflow on address 0x7cbac6000058 at pc 0x6390d5950311 bp 0x7fffb04cc6a0 sp 0x7fffb04cc690
READ of size 4 at 0x7cbac6000058 thread T0
    #0 0x6390d5950310 in find /home/student/c-journey/bounds/binary_over.c:8
    #1 0x6390d5950780 in main /home/student/c-journey/bounds/binary_over.c:30
    #2 0x7cbac802a1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #3 0x7cbac802a28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #4 0x6390d59501c4 in _start (/home/student/c-journey/bounds/binary_over_asan+0x11c4) (BuildId: 1a47b4c18115f827c5e0e3d1d631fd790da30879)

Address 0x7cbac6000058 is located in stack of thread T0 at offset 88 in frame
    #0 0x6390d59503a6 in main /home/student/c-journey/bounds/binary_over.c:20

  This frame has 2 object(s):
    [32, 36) 'target' (line 22)
    [48, 88) 'scores' (line 21) <== Memory access at offset 88 overflows this variable
SUMMARY: AddressSanitizer: stack-buffer-overflow /home/student/c-journey/bounds/binary_over.c:8 in find
```

影子字节的几段，笔者照旧是没有贴的。报告指到的行是 binary_over.c:8，是拿 scores[mid] 跟 99 比的句子。上一份程序的答案是对的，这一回的答案也是对的，可越界是从头待到尾的，看着对跟真是对中间隔的，正是一个 ASan 的距离。

第二副是死循环的版本，mid 查完了还留在圈里。请您敲进 binary_stuck.c，动的是往回缩的两句：

```c
if (scores[mid] < target) {
    low = mid;
} else {
    high = mid;
}
```

```terminal 99 喂进去，光标就不动了
$ gcc -std=c17 -Wall -Wextra binary_stuck.c -o binary_stuck
$ ./binary_stuck
要找的成绩：99
```

卡片到这儿就没有了，后头的字是一个都没有的，程序是不出声也不崩的。low 和 high 挤到的是 8 和 9，mid 算出来的是 8，scores[8] 是比 99 小的，low 改到的还是 8，跟原来的局面一模一样，圈是再也缩不动的。笔者是拿两秒的限时收的场，您屏幕上停在原地的时候，按一下 ++ctrl+c++ 就出来了。死循环是最磨人的一种错，它装的样子像是程序在想事情，人是被晾在原地的。

第三副是条件浅了一层的版本，循环的条件写成了 low < high。请您敲进 binary_ends.c：

```c
while (low < high) {
```

```terminal 60、95、73，喂哪个都说不在表里
$ gcc -std=c17 -Wall -Wextra binary_ends.c -o binary_ends
$ ./binary_ends
要找的成绩：60
60 不在表里
$ ./binary_ends
要找的成绩：95
95 不在表里
$ ./binary_ends
要找的成绩：73
73 不在表里
```

60 是明明在格子 0 里的，95 是明明在格子 9 里的，夹在正中间的 73 待的是格子 3，三个的下场都是不在表里。low < high 漏的就是最后剩的一格：找 73 的那一路走到末了，low 和 high 挤到的是同一个号，正好是 73 待的格子 3，可门是关了的，它就永远进不去了。头一格和末一格不过是这个漏法的两个例子，中间的格子是一样躲不掉的。三副的样子都摆完了，意思也就齐了：边界差了一格，出的事不是越了界就是打了转，再不然就是人漏了，编译器是一个字都不提的，全靠您自己把格子数清。

## 用检测工具抓一段越界，再把它修好

接下来要您抓的程序，算术是没毛病的，毛病藏在循环的边界里。请您把它敲进 buggy_sum.c，普通地编一回跑一回，再带上了 -g 和 -fsanitize=address 编一回跑一回，照报告里的行号把毛病找出来，改对了以后，普通跑法核对的总和要回到 386，检测工具的跑法要的是一声不吭：

```c
#include <stdio.h>

int main(void) {
    int scores[5] = {72, 85, 60, 91, 78};
    int sum = 0;
    for (int i = 0; i <= 5; i = i + 1) {
        sum = sum + scores[i];
    }
    printf("总和是 %d\n", sum);
    return 0;
}
```

笔者裸跑印出来的总和是 33152，这个数在您手里多半是对不上的，每回跑出来的也是不一样的，五个成绩的和本该是 386，多出来的全是格子外头捞的。ASan 的报告指到的是 buggy_sum.c:7，正是 sum = sum + scores[i] 所在的行。要改的只有 for 的第二格：i <= 5 里的 5 号格子是没有的，改成 i < 5 就归了位。

::: details 参考答案
答案的源文件是 [ex1_loop_fix.c](../../examples/05-arrays-text/21-out-of-bounds/ex1_loop_fix.c)，咱们改的是循环的第二格，条件从 i <= 5 换成了 i < 5，五个格子一个不多地加完：

```c
#include <stdio.h>

int main(void) {
    int scores[5] = {72, 85, 60, 91, 78};
    int sum = 0;
    for (int i = 0; i < 5; i = i + 1) {
        sum = sum + scores[i];
    }
    printf("总和是 %d\n", sum);
    return 0;
}
```

```terminal 修好了，普通跑一回
$ gcc -std=c17 -Wall -Wextra ex1_loop_fix.c -o ex1_loop_fix
$ ./ex1_loop_fix
总和是 386
```

您带上 -fsanitize=address 再编一回跑一回，它是一声不吭的，就是修干净了。
:::

修好的 ex1_loop_fix 在笔者手里跑一回是 386，再跑一回出来的还是 386，-fsanitize=address 带上了也是一声不吭的。
