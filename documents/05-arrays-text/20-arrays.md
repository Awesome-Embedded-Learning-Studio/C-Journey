---
title: "一组同类型的值"
description: "把五个分数收进一个数组，用循环读入、打印、求和求平均，再量出它占多少字节。"
chapter: 20
order: 20
tags: [arrays]
difficulty: beginner
platform: host
c_standard: 17
---

# 一组同类型的值

你已经会给变量起名字、往里面存值，也会写 for 循环数数了。这一章你声明一个数组，你把五个分数塞进去，你再用循环挨个取出来算总分和平均分。下标为什么从 0 开始，你到章尾就说得出道理了。

数组的字节数跟机器有关，我到时候会说清自己量到的数。

## 五个分数，五个变量

你从别扭的地方开始。我把五个分数各存一个变量，我再把它们加起来。

```c
#include <stdio.h>

int main(void) {
    int score1 = 88;
    int score2 = 92;
    int score3 = 79;
    int score4 = 95;
    int score5 = 61;

    int total = score1 + score2 + score3 + score4 + score5;
    double average = total / 5.0;

    printf("总分 %d\n", total);
    printf("平均分 %.2f\n", average);

    return 0;
}
```

文件我放在 [five_scores.c](../../examples/05-arrays-text/20-arrays/five_scores.c)，你编译运行一遍。

```bash
gcc -std=c17 -Wall -Wextra five_scores.c -o five_scores
./five_scores
```

```text
总分 415
平均分 83.00
```

五个数算出了总分 415，平均分也到了 83.00，但是毛病出在写法上。每个分数都占着自己的一块地方，你想改最后一个分数，你就得找到它那一行。你想多加一个分数，你就得再添一个变量，你还得把求和那行跟着改一遍。要是换成一个五十人的班，这段代码你就得写五十行。

## 把五个格子排成一排

数组把同类型的值排在一起，它们共用起始位置和一段连续的空间。你可以写：

```c
int scores[5];
```

`scores` 是数组的名字，`int` 是每个元素的类型，方括号里的 5 是元素个数。五个元素都得是 int 类型的，数组不混装别的类型。这句声明要了五个装 int 的格子，它们的名字都叫 scores，你靠下标区分它们。你没往里放值的时候，五个格子里的数说不准，你放完值再取就稳当。

C 的下标从 0 数起。你写 `scores[0]` 拿到的就是头一个元素，`scores[1]` 拿到的是第二个，`scores[4]` 拿到的是第五个。五个元素的下标是 0、1、2、3、4，最后一个元素的下标是 4。

你从 1 数惯了，看到 0 时你会不习惯。C 把数组开头的位置当作原点，下标是离原点偏移了几个元素。头一个元素的位置不用偏移，它的下标就是 0。你往后每挪一个元素，下标也就加了 1。第五个元素离开头差了四个位置，它的下标就是 4。

## 声明时把值填进去

你把声明和赋值写在一行。你在花括号里按顺序写出五个值，它们就依次落进了五个格子。

```c
int scores[5] = {88, 92, 79, 95, 61};
```

你不在方括号里写个数也成，编译器会数一遍花括号里的值。我上面写的是 5，你把它留空也成：

```c
int scores[] = {88, 92, 79, 95, 61};
```

两种写法你都见过了。第一种把个数写明了，第二种让编译器替你数。`scores` 的元素个数在声明时就定了下来，你想多装一个，你就得回去改方括号里的数，改完你还得重新编一遍。

## 用循环取出来

你把五个元素一个个写出来，你得写五行 printf，循环能替你省掉这些重复。我下面那段程序填了值，它印出来的是一行一个元素。

```c
#include <stdio.h>

int main(void) {
    int scores[5] = {88, 92, 79, 95, 61};

    for (int i = 0; i < 5; i++) {
        printf("scores[%d] = %d\n", i, scores[i]);
    }

    return 0;
}
```

文件我放在 [scores_init.c](../../examples/05-arrays-text/20-arrays/scores_init.c)，你编译运行。

```bash
gcc -std=c17 -Wall -Wextra scores_init.c -o scores_init
./scores_init
```

```text
scores[0] = 88
scores[1] = 92
scores[2] = 79
scores[3] = 95
scores[4] = 61
```

循环条件你写的是 `i < 5`。i 等于 0 的时候进循环，等于 5 的时候停下来，所以 i 取到 4 就收工。五个元素正好被取了一遍，你一个都没有漏。你要是把条件改成 `i <= 5`，循环就多跑了一轮，`scores[5]` 已经不在数组里了。你想知道下标写过头会怎样，下一章你再看。

## 从键盘读进数组

真实场景里分数是人敲进来的。你拿数组配上循环正好一轮读一个数。你把上面那段程序的填值那行换成读入，求和和平均分的代码也跟上。

```c
#include <stdio.h>

int main(void) {
    int scores[5];
    int total = 0;

    printf("请输入 5 个分数，用空格隔开：\n");
    for (int i = 0; i < 5; i++) {
        scanf("%d", &scores[i]);
    }

    for (int i = 0; i < 5; i++) {
        printf("第 %d 个分数是 %d\n", i + 1, scores[i]);
    }

    for (int i = 0; i < 5; i++) {
        total += scores[i];
    }

    double average = total / 5.0;
    printf("总分 %d，平均分 %.2f\n", total, average);

    return 0;
}
```

文件我放在 [scores_read.c](../../examples/05-arrays-text/20-arrays/scores_read.c)。你编出来，你一次敲五个分数，敲的时候用空格隔开。

```bash
gcc -std=c17 -Wall -Wextra scores_read.c -o scores_read
./scores_read
```

```text
请输入 5 个分数，用空格隔开：
88 92 79 95 61
第 1 个分数是 88
第 2 个分数是 92
第 3 个分数是 79
第 4 个分数是 95
第 5 个分数是 61
总分 415，平均分 83.00
```

屏幕上的编号从第 1 个分数数起，数组里的下标还是从 0 开始。我在 printf 里写的是 i + 1，印给你看的编号比下标大 1。

`scanf` 要的是地址，数组元素的取法和普通变量一样，你也得把 `&scores[i]` 交给它。i 每轮加了 1，读到的数就挨个进了五个格子。

## 求和与平均分

求和靠一个攒数的变量。`total` 我一开始就设成 0，你每轮把 `scores[i]` 加到它身上，五轮下来就得到了总分。

平均分是拿总分除以个数算出来的。[第 6 章](../02-data/06-types.md)你见过 7 / 2 把小数扔掉，`total / 5` 会给你同样的结果：两边都是 int，商也只留下了整数部分。你写 `total / 5.0`，5.0 是 double 类型的小数，C 才会给你小数的结果。

你把 88、92、79、95、61 加起来，得到了 415，你再除以 5.0，得到了 83.00。五个人的平均分正好是整数，你换成 88、92、79、95、60，算出来的平均分是 82.8，`%.2f` 印出来的正是 82.80。你要是写成 `total / 5`，它只给你 82，小数部分就没了。

## 数组在内存里是挨着的

你声明数组的时候，C 给你留的是一整段连续空间，它其实没有按格子一个个去要。你看五个 int 挨着放，`scores[0]` 的后面紧跟 `scores[1]`，一直排到了 `scores[4]`。

`sizeof` 能帮你把这笔空间量出来。`sizeof` 是 C 里的一个运算符，它其实不算函数调用。你写 `sizeof scores` 得到整个数组的字节数，写 `sizeof scores[0]` 得到一个元素的字节数。你把两个数一除，得到的就是元素个数。

```c
#include <stdio.h>

int main(void) {
    int scores[] = {88, 92, 79, 95, 61};

    printf("整个数组占 %zu 字节\n", sizeof scores);
    printf("一个元素占 %zu 字节\n", sizeof scores[0]);
    printf("元素个数 %zu\n", sizeof scores / sizeof scores[0]);

    return 0;
}
```

文件我放在 [scores_sizeof.c](../../examples/05-arrays-text/20-arrays/scores_sizeof.c)，你编译运行。

```bash
gcc -std=c17 -Wall -Wextra scores_sizeof.c -o scores_sizeof
./scores_sizeof
```

```text
整个数组占 20 字节
一个元素占 4 字节
元素个数 5
```

我这边一个 int 占 4 个字节，五个合起来占了 20 个字节。你那边 gcc 13 编出来的程序也报 4 和 20。元素个数你用除法算出来是 5，跟花括号里值的个数对得上。

你写 `sizeof scores / sizeof(int)` 也能得到 5，可哪天你把数组改成 double，你那半句还得记着改。你写 `sizeof scores[0]` 就跟着元素类型走，你换类型它自己跟上。

五个元素的下标到 4 为止。你写 `scores[5]` 去取第六个值，C 不会替你检查下标越界，它会照着你给的位置去读，读到的东西已经不在数组里了。

下一章的[下标越界](21-out-of-bounds.md)里，你就试一次。你看看多写一格会踩到什么，也看看编译器有没有办法帮你提前发现。
