---
title: "读文件时要检查什么"
description: "打开文件时看 fopen 交回的是不是 NULL，再用 fscanf 的返回值和 feof、ferror 分清读完与读错。"
chapter: 30
order: 30
tags: [files]
difficulty: beginner
platform: host
c_standard: 17
---

# 读文件时要检查什么

上一章结尾我留了一句话：fopen 也有打不开文件的时候，示例里的检查都欠着。你已经会 fopen、fprintf、fclose 和 fscanf，这一章我把检查补上。

你接住 fopen 交回的指针，打不开文件的时候程序就自己停下，139 的退出码你也就不会再收到了。你用 fscanf 的返回值读到文件结尾就收手，读到了几个数你心里有数。文件里混进不是数字的一行，你知道循环停在哪一行，也分得清读完了和读错了。

工具链跟前面的一样。崩溃时终端印出来的提示，你那边可能跟我这边差几个字，退出码 139 是一样的。

## fopen 打不开，交回 NULL

我拿一个不存在的 missing.txt 试。程序里我照常调用 fopen，我把返回值接进 fp，后面我直接拿 fp 去 fscanf。

```c
#include <stdio.h>

int main(void) {
    int x = 0;
    FILE* fp = fopen("missing.txt", "r");

    printf("程序以为文件打开了，准备读第一个数\n");
    fscanf(fp, "%d", &x);
    printf("读到了 %d\n", x);

    fclose(fp);

    return 0;
}
```

文件在仓库的 [read_missing.c](../../examples/07-files-modules/30-files-read/read_missing.c)，你编出来跑一遍。

```bash
gcc -std=c17 -Wall -Wextra read_missing.c -o read_missing
./read_missing
echo $?
```

```text
程序以为文件打开了，准备读第一个数
139
```

你那边可能还会多印一行 Segmentation fault。那是 shell 在报告进程被信号杀了，它跟 139 说的是同一件事。

程序停在了 fscanf 那一行。fopen 找不到 missing.txt 的时候，交回来的是 NULL。NULL 其实是一个空指针，落到你机器上就是 0。fscanf 拿到了 0，还照格式读了下去，读到的地址不指向文件，系统就把进程停掉了。

139 不是随便挑的数。你把 139 减掉 128，剩下的 11 就是信号编号。11 号信号的名字是 SIGSEGV，意思是程序碰了不该碰的内存。讲地址的那一章里，我没初始化就用的指针也是这么崩的，这次的值明明白白就是 0。

## 查一下 fp 是不是 NULL

我改的办法是在 fscanf 前面拦住它。fp 是 NULL 的时候，你印一句提示，然后你 return，后面的代码都不要碰。

```c
#include <stdio.h>

int main(void) {
    FILE* fp = fopen("missing.txt", "r");

    if (fp == NULL) {
        printf("打不开 missing.txt，程序停在这里\n");
        return 1;
    }

    int x = 0;
    fscanf(fp, "%d", &x);
    printf("读到了 %d\n", x);

    fclose(fp);

    return 0;
}
```

文件在仓库的 [read_checked.c](../../examples/07-files-modules/30-files-read/read_checked.c)，你还是那么编、那么跑。

```bash
gcc -std=c17 -Wall -Wextra read_checked.c -o read_checked
./read_checked
echo $?
```

```text
打不开 missing.txt，程序停在这里
1
```

你看到程序没崩，它印了一句就退出了。return 1 告诉外面你这次没干成，shell 把 1 放进了 `$?` 里。1 不是读到的数，它是程序交回的状态。0 表示干成了，非 0 表示出了事，你写的脚本就靠它判断。

你手里只有一个文件，打不开你就 return，你没有东西要关。上一章的程序你也可以补上这句检查，补法是一样的。

## fscanf 交回读到的项数

fscanf 的返回值是成功读到的项数。格式串里你写了一个 `%d`，你读到了一个整数，它就交回了 1。你一个都没读到，它交回了 0。文件到头了，它交回的是 EOF。

我建一个 numbers.txt，你一行放一个整数。终端里的 printf 和 C 的 printf 不是同一个东西，它把五行数字写进了 numbers.txt。

```bash
printf '3\n7\n11\n4\n9\n' > numbers.txt
```

```c
#include <stdio.h>

int main(void) {
    FILE* fp = fopen("numbers.txt", "r");

    if (fp == NULL) {
        printf("打不开 numbers.txt\n");
        return 1;
    }

    int x = 0;
    int count = 0;
    int total = 0;

    while (fscanf(fp, "%d", &x) == 1) {
        count = count + 1;
        total = total + x;
        printf("第 %d 个数是 %d\n", count, x);
    }

    int n = fscanf(fp, "%d", &x);
    printf("循环停下以后又读了一次，fscanf 交回 %d\n", n);
    printf("一共读到 %d 个数，加起来是 %d\n", count, total);
    printf("feof 交回 %d，ferror 交回 %d\n", feof(fp) != 0, ferror(fp) != 0);

    fclose(fp);

    return 0;
}
```

文件在仓库的 [read_numbers.c](../../examples/07-files-modules/30-files-read/read_numbers.c)，你编出来跑。

```bash
gcc -std=c17 -Wall -Wextra read_numbers.c -o read_numbers
./read_numbers
```

```text
第 1 个数是 3
第 2 个数是 7
第 3 个数是 11
第 4 个数是 4
第 5 个数是 9
循环停下以后又读了一次，fscanf 交回 -1
一共读到 5 个数，加起来是 34
feof 交回 1，ferror 交回 0
```

五个数都读到了，你数出来的 count 是 5，你加起来的 total 是 34。循环停下来的原因是文件到头了，中间没有任何出错的地方。

循环停下以后我又读了一次，fscanf 交回的是 -1。EOF 是 stdio.h 里定义好的负数，glibc 把它定成了 -1，你机器上印出来也是 -1。判断的时候你写 EOF，你别把 -1 写进代码，你换一个标准库，EOF 的值不一定是 -1。

平时你不需要多读一次。while 的条件已经拿到了返回值，我多读一次是给你看的。

`while (fscanf(fp, "%d", &x) == 1)` 你读到一个数就进循环，读不到的时候循环停下。返回值不是 1 的时候，循环条件就不成立了，程序就往下走了。

## 混进一行不是数字

我把 numbers.txt 换掉，第三行我写成 oops。

```bash
printf '3\n7\noops\n11\n' > numbers.txt
./read_numbers
```

```text
第 1 个数是 3
第 2 个数是 7
循环停下以后又读了一次，fscanf 交回 0
一共读到 2 个数，加起来是 10
feof 交回 0，ferror 交回 0
```

循环在第三行停住了。前两个数读进来了，第三个位置上你写的是 o，格式里的 `%d` 对不上 o，fscanf 交回的是 0。文件里的 o 没动，它还在原地等你。

0 不是 EOF 的值，也不是读出了错。它的意思是格式对不上，这一行你什么也没读到。o 还留在了文件里。while 拿到的返回值是 0，循环就停在这里了。你让程序再读一次，交回的仍然是 0，你也没法靠循环跳过这一行，你也没读到后面的 11。

## 读完了和读错了

read_numbers 最后印了 feof 和 ferror，你回头看那两行输出。feof 交回的是非零，说明上一次读碰到了文件结尾，读完了。ferror 交回的是非零，说明读的时候系统出了错，读坏了。两个都印出了 0，说明你既没读到结尾，读的过程中也没出错，格式没对上了。

读完了和读错了不是一回事，你用 feof 和 ferror 各看一眼，你就能把它们分开。

## 打开几个就关几个

一个程序打开了两个文件，第二个打不开的时候，第一个你也得关上。

```c
#include <stdio.h>

int main(void) {
    FILE* in = fopen("numbers.txt", "r");

    if (in == NULL) {
        printf("打不开 numbers.txt\n");
        return 1;
    }

    FILE* out = fopen("copy.txt", "w");

    if (out == NULL) {
        printf("打不开 copy.txt，输入文件也得关上\n");
        fclose(in);
        return 1;
    }

    int x = 0;

    while (fscanf(in, "%d", &x) == 1) {
        fprintf(out, "%d\n", x);
    }

    if (ferror(in)) {
        printf("读 numbers.txt 的时候出错了，两个文件都关上\n");
        fclose(out);
        fclose(in);
        return 1;
    }

    int n = fscanf(in, "%d", &x);

    if (n != EOF) {
        printf("numbers.txt 里有一行不是数字，复制停在那里\n");
        fclose(out);
        fclose(in);
        return 1;
    }

    fclose(out);
    fclose(in);

    printf("numbers.txt 复制到了 copy.txt\n");

    return 0;
}
```

copy_numbers 打开了 numbers.txt 来读，又打开了 copy.txt 来写。第二个 fopen 失败的时候，程序在 return 1 前面写了一句 fclose(in)。你要是不关就走，numbers.txt 就一直开着了。进程结束的时候，系统把它收了回去。短程序里你看不出差别，程序跑得久了，开着的文件越积越多，后面的 fopen 就会失败。

你让两个 fopen 配上两个 fclose，关的顺序跟打开相反。out 是后开的，你关它在 in 前面。我跑一遍给你看。

```bash
printf '3\n7\n11\n4\n9\n' > numbers.txt
gcc -std=c17 -Wall -Wextra copy_numbers.c -o copy_numbers
./copy_numbers
cat copy.txt
```

```text
numbers.txt 复制到了 copy.txt
3
7
11
4
9
```

你打开 copy.txt 看一眼，里面躺了五个数，跟 numbers.txt 里的一样。两个文件都关上了，程序就退出了。

读文件要检查的地方，你已经走过一遍了。fopen 的返回值、fscanf 的返回值、feof 和 ferror，这三样你各看一眼，你的程序就不会在文件上出错。

下一章我们换个方向。你的程序越写越长，main 里堆了几十行，你想把它分成几个 .c 文件，你让一个文件放一类事情。你把程序分好以后，你得让函数互相看见，编译命令你又该怎么写，下一章我们接着说。
