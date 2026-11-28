---
title: "把数据写进文件"
description: "用 fopen 和 fprintf 把几行分数写进文本文件，追加一次，再读回来，让数据活过程序退出。"
chapter: 29
order: 29
tags: [files]
difficulty: beginner
platform: host
c_standard: 17
---

# 把数据写进文件

上一章我们让程序在运行时向系统要内存。不过那块内存跟变量一样，只在进程活着的时候存在。你的程序一退出，系统就把它收了回去，你算出来的分数、名字、整张表，全没了。

硬盘上的文件不一样。它的内容住在了硬盘上，程序退出了还在。你关机再开机，硬盘上的内容还会在那里等着。

这一章你让分数搬进文件，你写一个程序，你把几行分数写进 scores.txt，你用 cat 看得见它们。你再追加一遍，最后你用 fscanf 把它们读回来打印。

这一章默认你会用指针、malloc、数组、struct 和函数。工具链跟前面用的一样，

## 程序一退出，内存里的数就没了

你之前在 main 里算出来的分数，全都留在了内存里。内存是给正在运行的程序用的。你的进程一结束，操作系统就把那片地方收了回去，别的程序就拿去用了。

你在终端里重跑一次，上次算出来的数一个都没了。你想留住数据，就得让文件替你存着。

## fopen 交给你一个 FILE 指针

我把写文件这件事从 fopen 讲起。你写上 `FILE* fp = fopen("scores.txt", "w");`，标准库就按 `"w"` 的要求去打开 scores.txt，回来时交给你一个 FILE 指针。

FILE 是标准库自己定义的一个结构，习惯上我们把 fp 叫文件句柄。它里面记着文件读到了哪儿，也记着缓冲区里还有多少没写出去的数据。你不用打开它看，把 fp 交给 fprintf、fscanf 和 fclose 就行了。

fopen 的第二个参数是模式，我填的是 `"w"`。`"w"` 的意思是只写。文件不存在的时候，fopen 会给你新建一个。文件已经存在的时候，它就把长度清成了 0，旧内容全丢了。

文件名我写的是相对路径，文件就落在你敲命令的目录里，跟编译出来的 write_scores 摆在一块。

## 用 fprintf 往文件里写

写东西我用 fprintf。它的用法和 printf 一样，只多了一个参数。fp 摆在第一个参数的位置，后面照旧是格式串和要填进去的值。

格式串里的 `%s` 对应的位置写字符串，`%d` 对应的位置写整数，`\n` 的意思是换一行。我让一行放一个人的名字和分数，名字和分数之间用空格隔开了。

```c
#include <stdio.h>

int main(void) {
    FILE* fp = fopen("scores.txt", "w");

    fprintf(fp, "%s %d\n", "张三", 92);
    fprintf(fp, "%s %d\n", "李四", 88);
    fprintf(fp, "%s %d\n", "王五", 90);

    fclose(fp);

    printf("三个人的分数写进 scores.txt\n");

    return 0;
}
```

文件在仓库的 [write_scores.c](../../examples/07-files-modules/29-files-write/write_scores.c)，你编出来跑一遍。

```bash
gcc -std=c17 -Wall -Wextra write_scores.c -o write_scores
./write_scores
```

```text
三个人的分数写进 scores.txt
```

程序自己印了一句，说它把三个人的分数写进了 scores.txt。不过程序说写好了不算数，我打开文件看一眼。

## fclose 把剩下的写出去

我在写完以后调一次 fclose。fopen 打开的文件，最后由 fclose 关掉了。

你把数据交给 fprintf，fprintf 只是把它交给了标准库，缓冲区里攒够了一批，它才真的写下去。fclose 干的是收尾：你把 fp 交给它，它把缓冲区里剩下的数据写出去，再把文件交还给了系统。

你漏掉 fclose，程序正常退出时 C 运行时会替你冲洗所有流，可要是程序中途崩了，缓冲区里的数据就丢了。

## 用 cat 看一眼文件

我在同一个目录里敲 `cat scores.txt`。

```bash
cat scores.txt
```

```text
张三 92
李四 88
王五 90
```

三行分数原样印在了终端里，名字和数字之间留着我写进去的空格。scores.txt 就在你敲命令的目录里，旁边就是编出来的 write_scores。

我再用 `wc -l` 数一下行数，追加的时候好对照。

```bash
wc -l scores.txt
```

```text
3 scores.txt
```

## 换成追加模式，再写一次

我把模式换成了 `"a"`，又跑了一次。`"a"` 的意思是追加，fopen 把写入位置挪到了文件末尾，前面已有的内容原样留着。

文件不存在的时候，它也会给你新建一个，效果跟 `"w"` 模式是一样的。

```c
#include <stdio.h>

int main(void) {
    FILE* fp = fopen("scores.txt", "a");

    fprintf(fp, "%s %d\n", "赵六", 76);
    fprintf(fp, "%s %d\n", "孙七", 85);
    fprintf(fp, "%s %d\n", "周八", 95);

    fclose(fp);

    printf("又追加了三个人的分数\n");

    return 0;
}
```

文件在仓库的 [append_scores.c](../../examples/07-files-modules/29-files-write/append_scores.c)，你还是那么编、那么跑。

```bash
gcc -std=c17 -Wall -Wextra append_scores.c -o append_scores
./append_scores
```

```text
又追加了三个人的分数
```

我再看一眼文件，六行的数都在，前三个人的记录一点没变，后面多了三个人。

```bash
cat scores.txt
```

```text
张三 92
李四 88
王五 90
赵六 76
孙七 85
周八 95
```

```bash
wc -l scores.txt
```

```text
6 scores.txt
```

你再看 wc -l 印出来的数，行数从 3 变成了 6，文件长了一倍。追加的做法只往末尾加东西，前面那三行的内容没有变过。

## 用 fscanf 把分数读回来

写进文件的数据，我还得读回来一遍。读的写法跟写差不多，fopen 用的是 `"r"`，写的时候用 fprintf，读的时候换成 fscanf，取完了值再 fclose。

```c
#include <stdio.h>

int main(void) {
    FILE* fp = fopen("scores.txt", "r");
    char name[32];
    int score;

    while (fscanf(fp, "%31s %d", name, &score) == 2) {
        printf("%s 的分数是 %d\n", name, score);
    }

    fclose(fp);

    return 0;
}
```

文件在仓库的 [read_scores.c](../../examples/07-files-modules/29-files-write/read_scores.c)，你还是那么编、那么跑。

```bash
gcc -std=c17 -Wall -Wextra read_scores.c -o read_scores
./read_scores
```

```text
张三 的分数是 92
李四 的分数是 88
王五 的分数是 90
赵六 的分数是 76
孙七 的分数是 85
周八 的分数是 95
```

你读出来的结果跟文件里的内容对上了，六行都读到了，一个名字的后面跟着一个分数。

`fscanf` 的返回值和 `printf` 不一样，它交回的是成功读到的项数。格式串里的 `%31s %d` 要读两项，两项都读到了才返回 2。读到文件末尾的时候，它返回一个小于 2 的数，你写的 while 循环就停了下来。

`%31s` 里的 31 是字符上限，name 的容量是 32 个字节，你得留一格给结尾的 `\0`。

我有件事得说在前头：fopen 也有打不开文件的时候。文件名打错了，或者目录不许你写，fopen 就会交给你一个 NULL。

这一章的示例都没检查它。我把检查留到下一章，这几段代码就短了一点。

下一章我们从 fopen 的返回值查起，看 fscanf 读满了没有，也看读到文件末尾的时候该怎么收尾。
