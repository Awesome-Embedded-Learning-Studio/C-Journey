---
title: "头文件里放什么"
description: "把公共的函数声明搬进 stats.h，两个 .c 都包含它，再亲手试一次函数体写进头文件时链接器报的重复定义。"
chapter: 32
order: 32
tags: [headers, multi-file]
difficulty: beginner
platform: host
c_standard: 17
---

# 头文件里放什么

[上一章](31-multiple-files.md)你把程序拆成了 main.c 和 stats.c，两个文件各自编成了 .o，再链接成了可执行文件。`struct ScoreSummary` 的定义，你在两个 .c 里各抄了一份，summarize 的声明写在 main.c 顶上。

抄下来的东西，这一章我全搬进新文件 stats.h，两个 .c 包含的都是它。你给结构体换个字段类型，两个 .c 里你就都得改一遍，你也分得清声明和定义差在哪儿。

## 同一个结构体，抄了两遍

main.c 顶上那句 `struct ScoreSummary summarize(int* scores, int count);` 是你手写的声明。stats.c 里也有一份一模一样的结构体，函数自己的定义就在它下面。两份结构体的字段完全相同，编译器读到的时候却各看各的。

你给结构体加一个字段，或者给某一样换了个类型，你就得改两处。你只改了 stats.c，漏了 main.c，两个 .c 照样编过了，链接的时候也照样过。链接器不检查两边的结构体对不对得上，main.c 按旧的排布接返回值，取出来的字段就错位了。

两处你得同步着改，靠的是你的记性。你把结构体和声明收进同一个文件，两边包含的都是它，要改的地方就只剩一处。

## 建一个 stats.h

我在这一章的示例目录里建了 stats.h，把结构体和函数声明放了进去。文件顶上那三行防重复包含的写法，是本章最后一节要讲的 include guard，你读到这里暂时不用管它。

```c
#ifndef STATS_H
#define STATS_H

struct ScoreSummary {
    int sum;
    int max;
    double average;
};

struct ScoreSummary summarize(int* scores, int count);

#endif
```

[stats.h](../../examples/07-files-modules/32-headers/stats.h) 就是我刚建好的文件。结构体也放进了同一个文件，因为 main.c 那边的调用要用 `struct ScoreSummary` 接住返回值，stats.c 这边的定义要用它当返回类型，两边的代码都得知道字段怎么排。

stats.c 顶上的结构体删了，你把它换成一行 `#include "stats.h"`，下面的函数体一个字没动。main.c 顶上的结构体和那句声明也删了，你同样加上这一行，位置放在 `#include <stdio.h>` 的下面：

```c
#include <stdio.h>

#include "stats.h"

#define MAX_SCORES 100

int main(void) {
    FILE* fp = fopen("numbers.txt", "r");

    if (fp == NULL) {
        printf("打不开 numbers.txt\n");
        return 1;
    }

    int scores[MAX_SCORES];
    int count = 0;

    while (count < MAX_SCORES && fscanf(fp, "%d", &scores[count]) == 1) {
        count++;
    }

    fclose(fp);

    if (count == 0) {
        printf("numbers.txt 里一个数也没读到\n");
        return 1;
    }

    struct ScoreSummary summary = summarize(scores, count);

    printf("总分 %d，最高分 %d，平均分 %.2f\n", summary.sum, summary.max, summary.average);

    return 0;
}
```

你写 `#include "stats.h"` 的时候，编译器从当前 .c 文件所在的目录找起，尖括号去的是系统头文件目录。你把 stats.h 和 .c 放在同一个目录里，所以这里用双引号。

## 编一遍，输出没变

numbers.txt 还是上一章那个五行的文件，你目录里没有就补一份。命令跟上一章的一样，两条 `-c` 各编各的，最后链接的时候你把两个 .o 一起交给 gcc：

```bash
gcc -std=c17 -Wall -Wextra -c main.c
gcc -std=c17 -Wall -Wextra -c stats.c
gcc main.o stats.o -o stats
./stats
```

```text
总分 431，最高分 92，平均分 86.20
```

你编两个 .c 的时候，它们都包含到了 stats.h，所以单独 `-c` 也能过。链接器把两个 .o 拼到了一起，在 stats.o 里找到了 main.o 需要的东西。

## 两个 .c 都包含它，为什么没打架

你写下一行 `#include`，预处理器在编译之前就做了一次文本替换。stats.h 的内容被抄进了每个 .c 里，两份 .c 各编各的，各自生成了一个 .o，编译器从来不看另一边的 .c。

函数声明只负责告诉你，它声明了一个函数，它的参数有几个，它的返回值是什么。编译器拿这个签名去检查你的调用写没写对。声明本身生成不了机器码，main.o 里只有一个没定义的 summarize，`nm` 的输出里把它标成 U，链接器再拿 stats.o 里的定义补上。

stats.c 里的函数体才是定义。定义把机器码写进了 stats.o，符号表里也多出了 summarize，你顺着这个符号就找得到它。

你看，声明和定义的区别就在这儿。声明说的是有这么个东西，定义做的是把它造出来。结构体生成不了符号，编译器只记下字段的排布。

你打开 main.o 看，里面没有 summarize 的代码，只留了一处待填的地址。

## 把函数体也搬进头文件

你会想，既然声明的部分放得进去，函数体也一起放进去了，stats.c 就可以不要了。

我把 summarize 的函数体从 stats.c 剪了出来，贴到了 stats.h 的结构体下面，stats.c 里只留下了一行包含。两个 .c 的编译都没报错，到了链接那一步，ld 停下来了：

```bash
gcc -std=c17 -Wall -Wextra -c main.c
gcc -std=c17 -Wall -Wextra -c stats.c
gcc main.o stats.o -o stats
```

```text
/usr/bin/ld: stats.o: in function `summarize':
stats.c:(.text+0x0): multiple definition of `summarize'; main.o:main.c:(.text+0x0): first defined here
collect2: error: ld returned 1 exit status
```

你读一遍报错就知道，summarize 被定义了两次。头文件的内容抄进了 main.c 和 stats.c，两个 .o 里都躺着完整的函数体，链接器不知道该听谁的。

`(.text+0x0)` 是函数在代码段里的偏移，你的 gcc 13 可能印出别的数。你那边看到的 `multiple definition of 'summarize'` 不会变。

你把函数体搬回 stats.c。头文件里只留下了类型和声明，带代码的定义只出现在一个 .o 里。

## include guard 防的是同一个 .c 包含两次

你让 stats.c 和 main.c 各包含了 stats.h 一次，两次包含落在不同的编译单元里，两边各编各的。同一个 .c 里包含了两次，guard 就是为重复包含准备的。

你把 stats.h 里那三行 `#ifndef STATS_H`、`#define STATS_H`、`#endif` 删掉，你连带着删掉中间那个空行，你再把 main.c 改成两行 `#include "stats.h"`，你编一次 main.c，看看 gcc 的反应：

```c
#include <stdio.h>

#include "stats.h"
#include "stats.h"
```

```text
In file included from main.c:4:
stats.h:1:8: error: redefinition of 'struct ScoreSummary'
    1 | struct ScoreSummary {
      |        ^~~~~~~~~~~~
In file included from main.c:3:
stats.h:1:8: note: originally defined here
    1 | struct ScoreSummary {
      |        ^~~~~~~~~~~~
stats.h:7:21: error: conflicting types for 'summarize'; have 'struct ScoreSummary(int *, int)'
    7 | struct ScoreSummary summarize(int* scores, int count);
      |                     ^~~~~~~~~
stats.h:7:21: note: previous declaration of 'summarize' with type 'struct ScoreSummary(int *, int)'
    7 | struct ScoreSummary summarize(int* scores, int count);
      |                     ^~~~~~~~~
```

你看，gcc 说结构体被重定义了，后面还跟着几条连带的报错。头文件的内容被抄了两遍，同一个结构体就定义了两回。

你把那三行加回去，两行 include 就编得过了。加回去的 stats.h 长这样：

```c
#ifndef STATS_H
#define STATS_H

struct ScoreSummary {
    int sum;
    int max;
    double average;
};

struct ScoreSummary summarize(int* scores, int count);

#endif
```

你加的三行是这么起作用的。预处理器第一次读 `#ifndef STATS_H` 的时候，STATS_H 还是个没定义过的宏，它的判断成立。`#define STATS_H` 把这个宏定义了下来，中间的内容就照常抄了进去。第二次读到的时候，STATS_H 已经定义过了，它的判断不成立，`#endif` 之前的内容整段都被跳过了。

大家习惯把文件名大写，把点和横线换成了下划线，编译器不做名字和文件名的对照检查。

guard 管的是同一个 .c 里的重复包含。两个不同的 .c 各自包含了一次，两次编译各算各的。它也管不了函数体写进头文件的事，链接时的错只能靠你把定义搬回 .c 解决。

你问结构体的定义为什么能放进头文件，函数体就放不进去了。每个 .c 都得知道字段怎么排，符号表里没有多出来的东西。函数体的内容会生成符号和机器码，两个 .c 都带了一份，链接器就看见两个 summarize 了。

这一章你敲了三条命令。文件的数量再多上几个，你的命令会越写越长，改了一个文件要不要重编全部，你也得自己记。

[下一章](33-makefile.md)我写一份最小的 Makefile，一条 make 的命令就能编完所有文件，只重编改动过的那些。
