---
title: "需要多少就申请多少"
description: "用 malloc 和 free 管一块内存的领用和归还，用 realloc 做出能长大的数组。"
chapter: 27
order: 27
tags: [pointers]
difficulty: beginner
platform: host
c_standard: 17
---

# 需要多少就申请多少

[存数组的那一章](../05-arrays-text/20-arrays.md)里的 scores_array.c 顶到了自己的天花板：容量 10 是写死在源代码里的，收进来的成绩一到第 11 个，它就停下不干了。写死的这个 10，往后咱们管它叫容量，是数组一出生就定下来的个数。可人数偏偏是动笔的时候谁也说不准的数：收真人成绩的程序，十个人的班要能用，一百个人的年级也得能用，格子的个数不该由笔者替您提前拍板。

麻烦的根子在数组的声明上：编译器造数组的时候，方括号里的个数得当场给出，给了就再也改不了。所以想让程序迁就人数，靠得住的路只有一条，就是别在编译的时候把格子定死，让程序跑到一半的时候自己去要：人数是 30 就领 30 份的内存，人数是 400 就领 400 份的内存。malloc 干的就是这个活，咱们接着看它怎么干。

## 向系统领一块内存

heap 是本章的家。您做完上一章的时候，终端还待在上一章的子文件夹里，回程的 cd 不能省，省了 heap 就建到上一章的文件夹里头去了。

```bash
cd ~/c-journey
mkdir heap
cd heap
```

领内存的函数叫 malloc，名字是 memory allocate 缩起来的，它干的活就是分内存。malloc 的声明住在 stdlib.h 里，free、calloc、realloc 的也一样，所以您写的每个程序都得在头一行带上它。

本章的头一个程序叫 [first_malloc.c](../../examples/06-pointers/27-malloc/first_malloc.c)：程序在门口问您要装几个整数，要来几个就领几个格子的内存，填好了打印，末了归还。整个文件是下面的样子：

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n = 0;
    int got = 0;
    int* p = NULL;
    printf("要装几个整数？");
    got = scanf("%d", &n);
    if (got != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    if (n <= 0) {
        printf("个数得是正数，程序停下。\n");
        return 1;
    }
    p = malloc(sizeof(int) * n);
    if (p == NULL) {
        printf("内存没申请到，程序停下。\n");
        return 1;
    }
    for (int i = 0; i < n; i = i + 1) {
        p[i] = i + 1;
    }
    for (int i = 0; i < n; i = i + 1) {
        printf("%d ", p[i]);
    }
    printf("\n");
    free(p);
    p = NULL;
    return 0;
}
```

```terminal 要几个，领几个
$ gcc -std=c17 -Wall -Wextra first_malloc.c -o first_malloc
$ ./first_malloc
要装几个整数？5
1 2 3 4 5 
$ ./first_malloc
要装几个整数？12
1 2 3 4 5 6 7 8 9 10 11 12 
```

malloc(sizeof(int) * n) 是领内存的动作。sizeof(int) 量的是一个 int 多大，量出来的结果是 4，n 报 5 的时候，申请的就是 20 个字节。这个 4 您在[讲指针指向数组的那一章](25-pointer-and-array.md)里量出来过：相邻两个格子的地址一减，差的就是 4。它干完了活交回来的是一个地址，指着新内存的头一个字节，交回来的类型是 void*，白话的说法就是“一个地址，至于那儿装的到底是什么类型，它不管”。把地址存进 int* 的 p 里，类型就记上了。

往后 p[0] 的读写跟数组一模一样，这在[讲指针指向数组的那一章](25-pointer-and-array.md)是有底子的：数组交给函数以后手里剩下的本来就是指针，p[i] 和 *(p + i) 在那一章就验过是一回事了。malloc 领来的格子跟数组的格子一样挨着排，所以指针的路数您全都接得上。

写到这儿的时候，您心里多半冒出来过一个念头：方括号里的个数，能不能塞一个变量进去？int scores[n] 的写法 gcc 是收的，编译的时候一声不吭，c 标准给它的名字是变长数组。笔者不建议您走近道。个数在方括号里定下来之后就再也没有回头的余地，人数涨出去的时候它一点办法都没有。个数大到放不下的时候，它是当场垮掉的，笔者试过一口气要 40 MB，程序是连句遗言都没留下的，直接就没了。malloc 给的恰好是它缺的东西：个数能等到跑起来了再给，落了空还有 NULL 可查。

## 落空的时候，手里是 NULL

内存不是要多少就有多少的。请您把下面的程序敲进 toobig.c，个数开到了一百亿：

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int* p = malloc(sizeof(int) * 10000000000);
    if (p == NULL) {
        printf("p 是 NULL\n");
        return 1;
    }
    printf("申请到了\n");
    free(p);
    return 0;
}
```

```terminal 一百亿个整数的申请
$ gcc -std=c17 -Wall -Wextra toobig.c -o toobig
$ ./toobig
p 是 NULL
$ ./toobig
p 是 NULL
```

卡上笔者连跑了两回，两回交回来的都是 NULL，意思是您没领着。领没领到是程序自己说了不算的事，malloc 干完了活，您的头一件事就是查 p 是不是 NULL。查出来是 NULL 的话，就照 first_malloc 落空分支的样子办事，路数跟[讲输入检查的那一章](../02-data/09-check-input.md)读不到数的时候是一样的。这个写法您在[讲地址的那一章](../06-pointers/24-addresses.md)就见过了，if (p != NULL) 查的是指针手里有没有地址，现在查的是内存领没领到，是同一招的另一个用处。一百亿个 int 是笔者故意要的一个要不到的数，平常的程序碰不到这么大的申请，可查 NULL 的习惯得从第一章就养起来。换成内存比笔者的机器还大的电脑，它可能就真给出来了，所以落没落空的检查不能省，查的动作要赶在用格子之前。

## 栈和堆，各住各的格子

新领的格子住在内存的哪儿？您手头的 n 和 p，住的跟它们不是一个地方。

函数里声明的变量，不管声明的是 n 还是 p，住的都是同一块地方，这个地方的名字叫栈（stack）。[讲下标越界的那一章](../05-arrays-text/21-out-of-bounds.md)提过它的，它的名字就是栈，不过当时没来得及展开。栈是编译器替您管着的地方，函数开始跑的时候它划一块出来，函数返回的时候又原样收走，连一个字节都不给您留下。malloc 领来的内存不住栈上，住的是另一块地方，另一块地方的名字叫堆（heap）。堆是另一套的管法，谁申请了谁用，用完了得自己还，忘了还它就一直占着，程序退出的时候才由系统统一收走。

栈和堆各干各的活。栈上的格子活不过函数，堆上的格子是要活到 free 出手的，malloc 存在的价值就在这儿：要一块活得比函数久的内存，就得到堆上去要了。图上画的是 first_malloc 领完 5 个格子以后的样子，您顺着箭头看过去，栈上的 p 和堆上 5 个 int 格子的关系就一目了然了。

```mermaid
flowchart TB
    subgraph stack["栈：编译器替函数管的地方"]
        celln["n，装着 5"]
        cellp["p，装着一个地址"]
    end
    subgraph heap["堆：malloc 领来的地方"]
        block["5 个 int 的格子，头一个字节的地址在 p 手里"]
    end
    cellp --> block
```

## 用完了要还

堆上的格子是要靠 free 还回去的，还的动作就是 free(p)：p 手里存的还是地址，free 一出手它就交回系统了，内存从此就不再是您的了。系统转头把它分给了谁、什么时候分的，也不会有人告诉您，里头的数也就不再归您管了。

还完了以后，p 手里攥着的还是那个地址，内存却已经不是您的了。手里攥着还回去的地址的指针，行话的名字是悬着的指针。悬着的地址偏偏比 NULL 难防，难防的地方在于：NULL 一眼能认出来，[讲地址的那一章](../06-pointers/24-addresses.md)教过的 if (p != NULL) 会把它拦在门口。悬着的地址从数字上看是个正正经经的地址，NULL 的岗哨一个都拦不住它，读写却落在了一块已经不归您的内存上。防的法子本章开头就演示过了：free 完了咱们就顺手补一句 p = NULL，把悬着的地址从手里抹掉，往后就算有代码不小心碰了它，NULL 的检查当场就把它逮住。

领和还的搭配从今往后就得守住了：malloc 了一回就 free 一回，谁领的谁还。领了不还的下场，本章靠后的地方有工具当场演给您看。

## 新领的格子，里头是旧数

first_malloc 把格子挨个填了数才用。不填直接读的话，读出来的会是什么？请您把下面的程序敲进 uninit.c：

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int* p = malloc(sizeof(int) * 4);
    if (p == NULL) {
        return 1;
    }
    printf("%d %d %d %d\n", p[0], p[1], p[2], p[3]);
    free(p);
    return 0;
}
```

```terminal 新领的格子恰好是干净的
$ gcc -std=c17 -Wall -Wextra uninit.c -o uninit
uninit.c: In function ‘main’:
uninit.c:9:5: warning: ‘*<unknown>’ may be used uninitialized [-Wmaybe-uninitialized]
    9 |     printf("%d %d %d %d\n", p[0], p[1], p[2], p[3]);
      |     ^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
uninit.c:9:5: warning: ‘*<unknown>’ may be used uninitialized [-Wmaybe-uninitialized]
uninit.c:9:5: warning: ‘*<unknown>’ may be used uninitialized [-Wmaybe-uninitialized]
uninit.c:9:5: warning: ‘*p’ may be used uninitialized [-Wmaybe-uninitialized]
$ ./uninit
0 0 0 0
$ ./uninit
0 0 0 0
$ ./uninit
0 0 0 0
```

卡上三回读出来的都是 0，可您千万别上当。gcc 在编译的时候就连着给了四条 may be used uninitialized 的警告，意思是格子里装的数谁也没存过。赶上干净的时候，是内存新开的，里头偏偏还没人写过东西。赶不上的话，读出来的就是别人留下的东西了。运气是当不得真的，gcc 的警告就是给您的提醒。

运气靠不住的话，就得造一回用过的内存来看看。请您把下面的程序敲进 leftover.c，它领来的四格填的都是 7，打印完了还回去，再领同样大小的一块读读看：

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int* q = NULL;
    int* p = NULL;
    q = malloc(sizeof(int) * 4);
    if (q == NULL) {
        return 1;
    }
    for (int i = 0; i < 4; i = i + 1) {
        q[i] = 7;
    }
    printf("填进去的是：%d %d %d %d\n", q[0], q[1], q[2], q[3]);
    free(q);
    p = malloc(sizeof(int) * 4);
    if (p == NULL) {
        return 1;
    }
    printf("再领一块，读到的是：%d %d %d %d\n", p[0], p[1], p[2], p[3]);
    free(p);
    return 0;
}
```

```terminal 还回去再领，里头是别人留下的
$ gcc -std=c17 -Wall -Wextra leftover.c -o leftover
$ ./leftover
填进去的是：7 7 7 7
再领一块，读到的是：711810537 6 0 0
$ ./leftover
填进去的是：7 7 7 7
再领一块，读到的是：-1650170088 5 0 0
```

填进去的 7 一个都没回来，两回读出来的数还回回不一样，跟[讲下标越界的那一章](../05-arrays-text/21-out-of-bounds.md)里越界读出来的怪数是同一个脾气，都是当不得证据的数。还回去的内存，系统一转手就可能分给别人了，也可能拿来放 malloc 自己的管理信息，等您再领回来的时候，里头装的已经是别人留下的东西了。笔者这两回读出来的数就不一样，碰巧读到相同的也别信。

所以 malloc 领来的格子，得一律当成里头有旧数的来用：要么自己填好了再用，要么交给 calloc 替您清零。calloc 领的也是同样 4 个 int 的格子，区别是它领完了挨个填 0。leftover.c 里两处领内存的 malloc(sizeof(int) * 4) 都换成 calloc 的写法，个数 4 和单格大小 sizeof(int) 是分开交给它的，另存的时候起名 leftover_calloc.c，跑一回看看读回来的数。

```terminal calloc 领来的，回回都是干净的 0
$ gcc -std=c17 -Wall -Wextra leftover_calloc.c -o leftover_calloc
$ ./leftover_calloc
填进去的是：7 7 7 7
再领一块，读到的是：0 0 0 0
```

它还有一层顺带的好处：字节数是“个数乘上每一个多大”乘出来的，个数特别大的时候，乘出来的字节数是能越过边界的，跟[讲类型的那一章](../02-data/06-types.md)里加法越过了边界是一路的毛病。calloc 收的是个数和单格大小两个数，乘法由它替您做，越了界它就交 NULL 回来。用 malloc 拼字节数的时候，查乘法的活就落在您自己头上了。

## 一块能长大的数组

[存数组的那一章](../05-arrays-text/20-arrays.md)卡住成绩单的容量，现在手里的家当就够解了：起步的时候领一小块，装满了就换一块更大的，把旧数一份一份地搬过去，腾出来的地方接着装新的。换大块的活不必手搬，交给 realloc 就办了：realloc(p, 新的字节数) 拿着旧地址和新尺寸去替您找地方，原地搁得下的话就地扩，搁不下就另找一块够大的，把旧数一份一份地抄过去，交回来的是新地址。所以它可能搬家，搬了家旧地址就作废了，谁手里存着的还是旧地址，谁就攥着一个悬着的指针。

扩不动的时候，realloc 交回来的是 NULL，旧块倒是完好的，还稳稳当当地在 data 手里。所以接新地址的时候您别图省事，把 realloc 的结果直接塞回 data 里：万一落了空，data 里的旧地址就被 NULL 顶掉了，旧块成了没主的内存，想还都还不出去了。grow.c 的接法是把地址交给新指针 bigger，验完了它不是 NULL 才让 data 换过去。

容量为啥要翻着倍长？一次加一个的话，来一百个数的时候就得搬一百回家。翻倍长的话，咱们要搬的家就少得多了。

请您敲进 [grow.c](../../examples/06-pointers/27-malloc/grow.c)。它起步领的是 4 个格子，读入的整数一个个往里装，装满了就把容量翻倍，输入到 -1 的时候收工，末了把收下的数全打印出来，容量涨到了多少也一并报出来。

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int capacity = 4;
    int count = 0;
    int score = 0;
    int got = 0;
    int* data = NULL;
    data = malloc(sizeof(int) * capacity);
    if (data == NULL) {
        printf("内存没申请到，程序停下。\n");
        return 1;
    }
    printf("请输入整数（输入 -1 结束）：");
    while (1) {
        got = scanf("%d", &score);
        if (got != 1) {
            printf("没读到要的数，程序停下。\n");
            free(data);
            return 1;
        }
        if (score == -1) {
            break;
        }
        if (count == capacity) {
            int* bigger = realloc(data, sizeof(int) * capacity * 2);
            if (bigger == NULL) {
                printf("扩容没有成功，程序停下。\n");
                free(data);
                return 1;
            }
            data = bigger;
            capacity = capacity * 2;
        }
        data[count] = score;
        count = count + 1;
    }
    for (int i = 0; i < count; i = i + 1) {
        printf("%d ", data[i]);
    }
    printf("\n");
    printf("一共收了 %d 个，容量是 %d\n", count, capacity);
    free(data);
    data = NULL;
    return 0;
}
```

```terminal 装满了就翻倍
$ gcc -std=c17 -Wall -Wextra grow.c -o grow
$ ./grow
请输入整数（输入 -1 结束）：3 7 12 5 9 1 8 6 4 -1
3 7 12 5 9 1 8 6 4 
一共收了 9 个，容量是 16
```

末行的“一共收了 9 个，容量是 16”正好把翻倍演了一遍：起步的容量是 4，装第 5 个之前它翻成了 8，装第 9 个之前又翻成了 16。笔者又灌了 30 个数进去，末行就换成了“一共收了 30 个，容量是 32”，容量是顺着 4、8、16、32 上来的。

咱们把翻倍的时机看清楚：程序里数着的是两个数，count 数的是收下了几个，capacity 数的是领来了几个，count 追平 capacity 的时候，翻倍的时机就到了。两个名字各管各的，程序里的分工就清楚了。中途退场的口子有三个，带着 free 的是两个。申请落空的那个不用还，因为那时候您还没领着，手里攥着的是 NULL，没得还的。领了的还，半道走的时候也不例外。

容量加计数的配合还有后文：最后一单元要写一个小小的整数列表库，往里存数的时候个数不用跟咱们提前报，芯子是 grow.c 的翻倍思路，扩容的手到时换成 `malloc` 一块新内存再把旧数搬过去。

## 忘了还，有工具看着

free 的事说起来轻巧，真忘起来也是一眨眼的事：程序长了以后，哪个 malloc 配哪一回 free 的事，肉眼是查不过来的。忘了还的程序跑起来看不出毛病，leak.c 就是个例子：领了 400 个字节，收工的时候没还，程序照样完完整整地跑完。请您把下面的程序敲进 leak.c：

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int* p = malloc(sizeof(int) * 100);
    if (p == NULL) {
        return 1;
    }
    p[0] = 42;
    printf("收工，p[0] 是 %d\n", p[0]);
    return 0;
}
```

```terminal 忘了还，检测工具当场点名
$ gcc -std=c17 -Wall -Wextra -g -fsanitize=address leak.c -o leak
$ ./leak
收工，p[0] 是 42

=================================================================
==26==ERROR: LeakSanitizer: detected memory leaks

Direct leak of 400 byte(s) in 1 object(s) allocated from:
    #0 0x7f4d89cfd9c7 in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:69
    #1 0x6496a5e8221e in main /home/student/c-journey/heap/leak.c:5
    #2 0x7f4d8982a1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #3 0x7f4d8982a28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #4 0x6496a5e82144 in _start (/home/student/c-journey/heap/leak+0x1144) (BuildId: d4d8978770937cab0f1e8836906074976b396adc)

SUMMARY: AddressSanitizer: 400 byte(s) leaked in 1 allocation(s).
```

程序自己跑得顺顺当当的，报告却是编译时带上的 -fsanitize=address 追出来交的。您在[抓越界的那一章](../05-arrays-text/21-out-of-bounds.md)领教过它的本事，这里派上的是它另一门手艺 LeakSanitizer：程序收工的时候，它把领过的内存清点一遍，没还的写进报告。头一行的 26 是进程号，每一回的数都不一样。Direct leak of 400 byte(s) 说的就是还没还的 400 个字节，恰好是 100 个 int 的份量。发起 malloc 的行号也挂在清单里，#1 指到的就是 leak.c 的第 5 行。SUMMARY 报的是总数，400 个字节的数跟正文是对得上的。一串串 0x 打头的地址回回都不一样，BuildId 的小尾巴在同一台电脑上倒是回回一样的，念的时候不用逐个对。

防的法子本章其实都给过了：领了的还，free 完了把指针置成 NULL。各类内存用错的样子，下一章一件一件抓给您看。

## 把高于平均分的成绩挑出来

给您的题目是：读入 n 个分数存进 malloc 领来的数组，把高于平均分的成绩一行一个印出来。个数 n 要在门口问过了才知道，内存的大小是跟着 n 走的，scanf 的返回值照[讲输入检查的那一章](../02-data/09-check-input.md)的老办法查，平均分算完了，高于它的成绩一行一个印出来。文件名随您起，笔者的答案存成了 [ex1_above_average.c](../../examples/06-pointers/27-malloc/ex1_above_average.c)。

请您拿下面的输入喂给它：

```text
5
90 72 88 64 95
```

该交回来的答案是下面这样的，笔者亲手跑过一回，实录就在下面的卡片里：

```terminal 练习的一回实录
$ gcc -std=c17 -Wall -Wextra ex1_above_average.c -o ex1_above_average
$ ./ex1_above_average
要读几个分数？5
90 72 88 64 95
平均分 81.8，高于平均分的有：
90
88
95
```

::: details 参考答案
```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n = 0;
    int sum = 0;
    double average = 0.0;
    int* scores = NULL;
    printf("要读几个分数？");
    if (scanf("%d", &n) != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    if (n <= 0) {
        printf("个数得是正数，程序停下。\n");
        return 1;
    }
    scores = malloc(sizeof(int) * n);
    if (scores == NULL) {
        printf("内存没申请到，程序停下。\n");
        return 1;
    }
    for (int i = 0; i < n; i = i + 1) {
        if (scanf("%d", &scores[i]) != 1) {
            printf("没读到要的数，程序停下。\n");
            free(scores);
            return 1;
        }
    }
    for (int i = 0; i < n; i = i + 1) {
        sum = sum + scores[i];
    }
    average = sum * 1.0 / n;
    printf("平均分 %.1f，高于平均分的有：\n", average);
    for (int i = 0; i < n; i = i + 1) {
        if (scores[i] > average) {
            printf("%d\n", scores[i]);
        }
    }
    free(scores);
    scores = NULL;
    return 0;
}
```
:::

grow.c 到这儿是会长了。可万一哪回忘了还、或者还了还接着用，屏幕上是一点动静都没有的，印出来的数字看着都对，内存却在暗地里一点点漏掉，您跑十回也未必碰得上一回。
