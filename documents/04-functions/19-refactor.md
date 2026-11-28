---
title: "把已有程序改成函数版"
description: "拿一段自己写过的时分秒换算程序，按读、算、印三类活拆成函数，拆完跑出来的输出跟拆之前一个字不差。"
chapter: 19
order: 19
tags: [functions]
difficulty: beginner
platform: host
c_standard: 17
---

# 把已有程序改成函数版

函数的写法你会了，参数怎么传你也试过，返回值接住的那一套你也用过，变量在哪个函数里有效你说得清，拿打印中间值找错误的办法你也练过。这一章我拿你自己写过的一段程序来改，把它从头铺到尾的 `main`，按读、算、印三类活拆成了几个函数。换你上手的时候，同一套拆法你照着做一遍，跑出来的输出跟原来的一字不差。

## 一段从头铺到尾的程序

表达式那一章写的那段程序只有十来行，这一章我在它基础上加了读入和第二条时长，凑成你眼前这三十来行的程序。那一章你拿 367 秒换出 6 分 7 秒，这一章我把它反过来用。你给出时、分和秒，程序就把总秒数算出来了，两段时长的和，我也一并印出来。

完整代码我贴在下面，另外存成了 [seconds_sum.c](../../examples/04-functions/19-refactor/seconds_sum.c)。

```c
#include <stdio.h>

int main(void) {
    int hours1 = 0;
    int minutes1 = 0;
    int seconds1 = 0;
    int hours2 = 0;
    int minutes2 = 0;
    int seconds2 = 0;

    printf("第一段的时、分、秒，用空格隔开：\n");
    if (scanf("%d %d %d", &hours1, &minutes1, &seconds1) != 3) {
        printf("没有读到三个整数。\n");
        return 1;
    }

    printf("第二段的时、分、秒，用空格隔开：\n");
    if (scanf("%d %d %d", &hours2, &minutes2, &seconds2) != 3) {
        printf("没有读到三个整数。\n");
        return 1;
    }

    int first = hours1 * 3600 + minutes1 * 60 + seconds1;
    int second = hours2 * 3600 + minutes2 * 60 + seconds2;
    int sum = first + second;

    printf("%d 小时 %d 分 %d 秒 = %d 秒\n", hours1, minutes1, seconds1, first);
    printf("%d 小时 %d 分 %d 秒 = %d 秒\n", hours2, minutes2, seconds2, second);
    printf("两段合起来 %d 秒，换成分钟是 %d 分 %d 秒\n", sum, sum / 60, sum % 60);

    return 0;
}
```

你在自己的工作目录里新建 seconds_sum.c，把我贴的这段敲进去。编出来的命令是下面两行，输入的两组数我用的是 3 5 7 和 2 50 30。

```bash
gcc -std=c17 -Wall -Wextra seconds_sum.c -o seconds_sum
./seconds_sum
```

```text
第一段的时、分、秒，用空格隔开：
3 5 7
第二段的时、分、秒，用空格隔开：
2 50 30
3 小时 5 分 7 秒 = 11107 秒
2 小时 50 分 30 秒 = 10230 秒
两段合起来 21337 秒，换成分钟是 355 分 37 秒
```

你从上往下读，三类活你分得清楚。两句 scanf 连起来干的是读，它们的返回值还得跟着查一下。那几行算式干的是算，底下三句 printf 干的是印。

读的那一段，你要让每个数都有变量接住，还得查 scanf 返回了几个。现在还没学到能把三个数一次交回来的写法，我把它整个留在 `main` 里。

麻烦的地方是重复。算的那句式子，两段时长各写了一遍，印的那句 printf，也各写了一遍。你哪天想换一下输出的样子，两处你都得改，漏了其中一处，两行的格式就对不上。

## 把算的活搬出去

算的那三行里，前两行干的是同一件事，它们把一组时、分、秒换成了一个总秒数。我把这件事包成了一个函数，名字取自它的活：`total_seconds`。

```c
int total_seconds(int hours, int minutes, int seconds) {
    return hours * 3600 + minutes * 60 + seconds;
}
```

函数接住你给的三个参数，交回的是一个 int。我把它放在 `main` 的上面，`main` 里那两行我改成了调用。

```c
    int first = total_seconds(hours1, minutes1, seconds1);
    int second = total_seconds(hours2, minutes2, seconds2);
    int sum = first + second;
```

我把这一段搬进去以后，你编一遍跑一遍。文件我另存成 [seconds_sum_step.c](../../examples/04-functions/19-refactor/seconds_sum_step.c)，读和印那两段我一个字都没有动。

跑出来的还是那三行，跟我刚才看到的一个字都不差。

## 把印的活搬出去

印的那三行里，前两行写的也是同一句话，只有里面的变量不一样。我把它包成了一个不交回东西的函数，名字就按它印的东西取：`print_span`。span 是一段的意思，print_span 就是印出一段时长的函数。

```c
void print_span(int hours, int minutes, int seconds, int total) {
    printf("%d 小时 %d 分 %d 秒 = %d 秒\n", hours, minutes, seconds, total);
}
```

`main` 里那两句 printf 我换成了两句调用，`total` 那里填的是刚算出来的 `first` 和 `second`。

```c
    print_span(hours1, minutes1, seconds1, first);
    print_span(hours2, minutes2, seconds2, second);
    printf("两段合起来 %d 秒，换成分钟是 %d 分 %d 秒\n", sum, sum / 60, sum % 60);
```

完整的文件我存成了 [seconds_sum_split.c](../../examples/04-functions/19-refactor/seconds_sum_split.c)。你编出来，还是敲我刚才那两组数。

```bash
gcc -std=c17 -Wall -Wextra seconds_sum_split.c -o seconds_sum_split
./seconds_sum_split
```

```text
第一段的时、分、秒，用空格隔开：
3 5 7
第二段的时、分、秒，用空格隔开：
2 50 30
3 小时 5 分 7 秒 = 11107 秒
2 小时 50 分 30 秒 = 10230 秒
两段合起来 21337 秒，换成分钟是 355 分 37 秒
```

你把拆之前的输出和拆完的输出上下对一遍，你会看到每个字都对得上。

`main` 现在剩下的活分三类：读进来、叫函数算、叫函数印。整份文件比原来长了，多出来的是两个函数的定义。`main` 里那些重复的式子没有了，你扫一眼就知道它按哪几步走。

## 一次只搬一段

搬的过程里我跑了两趟。我把算的那一段搬完，就编出来跑了一趟。我把印的那一段搬完，又跑了一趟。你一次动上好几处，等它编出来报了错，你就分不清是哪一处坏的。

我一趟只动一类活，等你看过输出没变，我才去动下一类。上一章修平均分的时候我用的是同一个节奏，我改完一处就停下来跑一遍，看着输出对了，我再去动下一处。你手上那些从头铺到尾的程序，你也可以这么划一遍，再一段一段地搬出去。

## 有些行不值得包

`sum / 60` 和 `sum % 60` 两个算式我留在了原地。它们都只出现了一次，装在我最后那句 printf 里，我把它们单独拣出来，也说不清算的是什么。

一段代码只跑了一次，你又讲不出它单独的意思，你觉得留着它比包起来好读。反过来的判断也一样。一段代码出现了两次以上，或者那一小段真有自己的一层意思（把时分秒换成总秒数，就是这么一个意思），你搬出去才划算。硬包出来的函数，读的人要多记一个名字，别的什么也没换到。

两段时长你就起了六个变量名，写了两句 scanf。十段的时候你怎么办？你得再起十个名字，你还得再写十句 scanf，拆了函数也省不掉这些啰嗦。

下一章我换一种存法。我把同类型的值放进一个数组，一个名字就装下了一整组数，我让循环走过一遍，整组数就都处理完了。到那时候你再拆函数，一份函数就够对付一整张表了。
