---
title: "把程序分成多个源文件"
description: "把一份长程序拆成 main.c 和 stats.c，各自编成 .o，再链接成了一个可执行文件，输出跟拆之前一样。"
chapter: 31
order: 31
tags: [multi-file]
difficulty: beginner
platform: host
c_standard: 17
---

# 把程序分成多个源文件

你已经会写函数，数组和 struct 你也用过，指针做参数你试过了，文件里的数你读得进来，打开失败你也查过。这一章我不动语法，我只把代码挪个地方：你把统计程序拆成 main.c 和 stats.c，两边各编成了 .o，再链接成了一个可执行文件。跑出来的输出，跟拆之前的那一版一字不差。

## 一个 main 装下四样活

上一章的程序把 numbers.txt 读到末尾，数出了个数，再把它们加了起来，最后印了出来。我在它上面加了求最大值和平均值，程序就变成了下面这样。

```c
#include <stdio.h>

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

    int sum = 0;
    int best = scores[0];

    for (int i = 0; i < count; i++) {
        sum = sum + scores[i];
        if (scores[i] > best) {
            best = scores[i];
        }
    }

    double mean = (double)sum / count;

    printf("总分 %d，最高分 %d，平均分 %.2f\n", sum, best, mean);

    return 0;
}
```

完整文件在仓库的 [scores_before.c](../../examples/07-files-modules/31-multiple-files/scores_before.c)。numbers.txt 还是你上一章用的那个，一行只放一个数的文件。你手上没有的话，用下面的命令造一份五行的文件，你再把它编出来跑：

```bash
printf '92\n88\n90\n76\n85\n' > numbers.txt
gcc -std=c17 -Wall -Wextra scores_before.c -o scores_before
./scores_before
```

```text
总分 431，最高分 92，平均分 86.20
```

它干了四样活：打开文件、把数读进数组、算总分、最高分和平均分、打印。五十来行的文件，眼下你还翻得动。等你把读文件的检查补全，你再添两种统计，文件就过百行了。你要改平均分的算法，你得从顶上往下翻，才找得到你要改的那段循环。你找一行要翻半天，改完了还容易漏。

## 把算法收进 stats.c

求总分、最高分、平均分的那几行，只要一个数组和个数就够它们干活了，它们不碰文件的读写，也不管打印的事。我把那几行收进了 stats.c 的一个函数，它的名字叫 summarize。

```c
struct ScoreSummary {
    int sum;
    int max;
    double average;
};

struct ScoreSummary summarize(int* scores, int count) {
    struct ScoreSummary result = {0, scores[0], 0.0};

    for (int i = 0; i < count; i++) {
        result.sum += scores[i];
        if (scores[i] > result.max) {
            result.max = scores[i];
        }
    }

    result.average = (double)result.sum / count;

    return result;
}
```

你往下读，struct ScoreSummary 装的是三样东西。你看见的是总分、最高分和平均分。summarize 收下你的数组和个数，算完了三样，打包成一个 struct 交了回去。struct 的定义必须写在函数上面，编译器得知道里面的字段怎么排，否则它读不懂 result.sum 和 result.average 里装的值。

## main.c 留下读入和打印

你在 main.c 里只留读入和打印。stats.c 里那个 struct 的定义，你在 main.c 里也得写一遍，main.c 要靠你写好的 struct 定义接住返回值，再从字段里取出了三个数。struct 底下那句是函数的声明，写清 summarize 的名字、参数和返回类型。

```c
#include <stdio.h>

#define MAX_SCORES 100

struct ScoreSummary {
    int sum;
    int max;
    double average;
};

struct ScoreSummary summarize(int* scores, int count);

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

你在顶上写的 struct 是类型定义，编译器靠它算好 summary 占的字节，也靠它排好字段的位置。下面那句是函数的声明，它只报了名字、参数类型和返回类型。函数体搬去了 stats.c，你在 main.c 里看不到它，编译器凭这句声明核对你的调用。

struct 的定义两个文件各写了一份，字段是一样的，顺序也是一样的。函数的声明只写在 main.c 里，stats.c 里留着的是函数定义。现在结构体的定义在两个 .c 里重复，你改一个字段，两处你都得改，下一章我把 struct 定义和那句声明收进一个头文件。

## 各编各的，再链接

两个文件都齐了，你分别编译。`-c` 的意思是只编译不链接，产物是后缀为 .o 的目标文件。

```bash
gcc -std=c17 -Wall -Wextra -c main.c -o main.o
gcc -std=c17 -Wall -Wextra -c stats.c -o stats.o
```

两条命令跑完了，目录里就多了 main.o 和 stats.o。你编译一个 .c 的时候，gcc 只读你给它的文件。你编 main.c 时，它没读过 stats.c 的内容，也不知道 summarize 的函数体在哪儿，它靠你写的那句声明核对了你的调用，把 main.o 写了出来，里面留着 summarize 这个没兑现的名字。

我让链接器接手，把两个 .o 摆到了一起，拿 main.o 里的 summarize 去 stats.o 里找。两边对上了，它把函数的地址填进调用处，拼出完整的 scores。

```bash
gcc main.o stats.o -o scores
./scores
```

```text
总分 431，最高分 92，平均分 86.20
```

你看到的输出，跟拆之前的那行一模一样。程序还是你写的那个程序，只是零件分开放了。

## 漏掉 stats.o，链接器报 undefined reference

我故意把 stats.o 从命令里拿掉：

```bash
gcc main.o -o scores
```

```text
/usr/bin/ld: main.o: in function `main':
main.c:(.text+0xf4): undefined reference to `summarize'
collect2: error: ld returned 1 exit status
```

undefined reference 说的是，main.o 里留着要调 summarize 的地方，链接器在交给它的 .o 里找了一圈，没找到 summarize 的定义。你漏了 stats.o，这个名字就没人认领了。0xf4 是机器码里的偏移，你的编译器版本不同，印出来的数字会变，意思是一样的。

你把 stats.o 加回去就好了。链接器不读你的声明，它只认 .o 里的名字。声明管的是编译，定义管的是链接。

## 少一行声明，编译这关就过不去

我反过来试，删除 main.c 顶上的那句函数声明，你照旧调用函数，你再编一次：

```bash
gcc -std=c17 -Wall -Wextra -c main.c -o main.o
```

```text
main.c: In function 'main':
main.c:34:35: error: implicit declaration of function 'summarize' [-Wimplicit-function-declaration]
   34 |     struct ScoreSummary summary = summarize(scores, count);
      |                                   ^~~~~~~~~
main.c:34:35: error: invalid initializer
```

implicit declaration 说的是，编译器读到调用的时候还没见过 summarize 的类型。它猜成了 int，回头又发现你要拿 int 初始化一个 struct，就补了一句 invalid initializer。我这边 gcc 16 两句都报，你那边 gcc 13 的措辞会不同，两边都停在了编译。

两关各管各的，报错的样子也不同。声明缺了，你就停在编译。定义缺了，你就停在链接。

## 两个 .c 里的函数名不能重复

重名也会让你出错。C 的函数名在链接时是全局的，两个 .o 里不能各有一份同名的函数。假设你在 another.c 里又写了一份 summarize，把 struct 的定义也带上：

```c
struct ScoreSummary {
    int sum;
    int max;
    double average;
};

struct ScoreSummary summarize(int* scores, int count) {
    struct ScoreSummary result = {0, scores[0], 0.0};

    for (int i = 0; i < count; i++) {
        result.sum += scores[i];
        if (scores[i] > result.max) {
            result.max = scores[i];
        }
    }

    result.average = (double)result.sum / count;

    return result;
}
```

你把三个 .o 一起链接：

```bash
gcc main.o stats.o another.o -o scores
```

```text
/usr/bin/ld: another.o: in function `summarize':
another.c:(.text+0x0): multiple definition of `summarize'; stats.o:stats.c:(.text+0x0): first defined here
collect2: error: ld returned 1 exit status
```

链接器说 summarize 定义了两次，stats.o 里放了一份，another.o 里也放了一份。它挑不出一份该用的，就停了下来。你拆分的时候，要让每样活只待在一个地方。别的文件要复用，就调用 stats.c 里的函数，你别把函数体复制过去。another.c 是我临时建的，我没把它放进仓库，你敲进临时文件试一次就行。

你在 main.c 顶上写的 struct 定义，stats.c 里也有一份一样的。等第三个 .c 也要调 summarize 的时候，你还得再写一遍，写漏了一个字段，编译器就按错的排。下一章我把 struct 定义和函数声明都从 .c 里拿出来，单独放进了一个 .h 文件。你用 include 把 .h 接进来，两样东西就跟着进了你要用的 .c。函数定义只留了一份，声明也只留了一份。
