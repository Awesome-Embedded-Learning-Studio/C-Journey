---
title: "一次只检查一个函数"
description: "拿一个算平均分出错的多函数程序，挨个函数喂几组固定的数，把错误收窄到一个函数里，再把它改掉。"
chapter: 18
order: 18
tags: [functions, debugging]
difficulty: beginner
platform: host
c_standard: 17
---

# 一次只检查一个函数

你已经会写接参数、交回结果的函数了。你写的变量也有地盘，地盘就是声明它的地方。

上一章收工时我说，下一章你换一个问题：你怎么知道一个函数算得对？这一章我带你做一遍。

我交给你一个算平均分的程序，它拆成了三个函数，结果算错了。

你不从头读代码。每个函数单独喂几组固定的数，看它交回了什么，把错误收窄到其中的一个函数里，你再动手把它改掉。这一章的程序就是算错的，你按这个次序走一遍，你就能把错收进一个函数里。

## 一个算错的平均分

程序要干的事很简单。它问你要算几门课，你把分数敲进去，它把总分和平均分印给你看。你把读入、求和、求平均各写成一个函数。

```c
#include <stdio.h>

int read_score(void) {
    int score = 0;
    scanf("%d", &score);
    return score;
}

int sum_scores(int count) {
    int total = 0;
    for (int i = 0; i < count - 1; i++) {
        total += read_score();
    }
    return total;
}

int average(int total, int count) {
    return total / count;
}

int main(void) {
    printf("要算几门课的平均分：\n");
    int count = read_score();

    printf("把 %d 个分数用空格隔开：\n", count);
    int total = sum_scores(count);
    int avg = average(total, count);

    printf("总分 %d\n", total);
    printf("平均分 %d\n", avg);

    return 0;
}
```

我把它存成了 [average_scores.c](../../examples/04-functions/18-check-one-function/average_scores.c)，你编出来跑，再把三门课的 92、88、90 敲进去。

```bash
gcc -std=c17 -Wall -Wextra average_scores.c -o average_scores
./average_scores
```

```text
要算几门课的平均分：
3
把 3 个分数用空格隔开：
92 88 90
总分 180
平均分 60
```

你算一下，三门课的总分是 270，它交回的是 180。你的平均分也一样错。你该拿到的是 90，它给了 60。

你在 `main` 里只把三个函数串起来了，可你一行计算也没写。错是其中某个函数算出来的，你从头读到尾，你也只能挨个猜。

## 把范围缩到一个函数

三个函数的分工很清楚。你从名字就能看出谁管什么：`read_score` 从键盘读回一个整数给你，`sum_scores` 把 count 个分数加成了一个总数，`average` 拿总分和门数算出你的平均分。

我按从小到大的顺序验。`read_score` 碰的数只有一个，`average` 碰的数只有两个，`sum_scores` 里套着的循环要转好几轮。小函数对了，大函数才有个可信的底子。

验的办法很简单，就是喂几组固定的数。我把三个函数原样复制进一个小文件，只把 `main` 换掉了，让它把每个函数的结果印出来。

```c
int main(void) {
    printf("read_score 读一个数：\n");
    printf("交回 %d，应该是 42\n", read_score());

    printf("sum_scores(3) 要三个数：\n");
    printf("交回 %d，应该是 92 + 88 + 90 = 270\n", sum_scores(3));

    printf("sum_scores(1) 读一个数：\n");
    printf("交回 %d，应该是 42\n", sum_scores(1));

    printf("average(270, 3) 交回 %d，应该是 90\n", average(270, 3));

    printf("average(90, 1) 交回 %d，应该是 90\n", average(90, 1));

    return 0;
}
```

我把整份文件存成了 [probe.c](../../examples/04-functions/18-check-one-function/probe.c)，上面三个函数的定义和正式程序一字不差。probe 是探查的意思，我给这个检查程序起了这个名字。`main` 里每行都写着我期望它交回的数，对不上就是错的。

你在第一行测试里喂 42，第二行测试喂的是 92、88、90。第三行测试不用你操心，看完输出就明白了。

```bash
gcc -std=c17 -Wall -Wextra probe.c -o probe
./probe
```

```text
read_score 读一个数：
42
交回 42，应该是 42
sum_scores(3) 要三个数：
92 88 90
交回 180，应该是 92 + 88 + 90 = 270
sum_scores(1) 读一个数：
交回 0，应该是 42
average(270, 3) 交回 90，应该是 90
average(90, 1) 交回 90，应该是 90
```

五行的结果里，对的只有三行，错的两行全在 `sum_scores`。`read_score` 你敲 42，它交回的是 42，`average` 算出的 90 也跟期望对得上。

`sum_scores(1)` 那一行的错误更要紧。一个数的和就是它自己，你把 42 送进去，它该交回的也是 42。它交回了 0，你连一个字都没来得及敲。这一次它压根没读你的键盘。

0 个数也得你想一下。求和那边交回的也是 0，你算它对。你的平均分要拿 0 当除数，整数除以 0 属于未定义的行为，C 标准给出的说法是不作保证。我这边是浮点异常，程序就当场终止了，别的实现未必跟你一样。这一章你不修它，你知道有这么个边界就行。

不对的函数只有一个，事情就窄了。你把 `read_score` 和 `average` 放下，问题出在 `sum_scores` 的循环里。

## 让它把中间值印出来

范围缩到了 `sum_scores`，你还不必急着改它。让它把每一轮的结果印出来，比你一行行读它快得多。我在循环里临时加了一行 `printf`，每一轮读到了什么、加到了多少，它都印给你看。

```c
int sum_scores(int count) {
    int total = 0;
    for (int i = 0; i < count - 1; i++) {
        int score = read_score();
        total += score;
        printf("第 %d 轮读到 %d，total 现在是 %d\n", i + 1, score, total);
    }
    return total;
}
```

文件我另存成了 [probe_trace.c](../../examples/04-functions/18-check-one-function/probe_trace.c)，`main` 只留了 `sum_scores(3)` 这一行。trace 是跟踪的意思，它把每一轮的值都印出来。

```bash
gcc -std=c17 -Wall -Wextra probe_trace.c -o probe_trace
./probe_trace
```

```text
sum_scores(3) 要三个数：
92 88 90
第 1 轮读到 92，total 现在是 92
第 2 轮读到 88，total 现在是 180
交回 180，应该是 270
```

你要它读三个数，它只转了两轮，它一次都没有读到你敲的 90。循环条件写的是 `i < count - 1`，count 是 3 的时候，最后一轮停在了 i 等于 1，i 等于 2 的那一轮根本没有发生。

你不印这一行，你也能靠推理找到它。可中间值摆在你眼前，你省掉了那一段推理，还确认了前两轮加得没错。

## 改一处，再跑一遍

你把 `count - 1` 改成 `count`，要动的就只有这里。别的地方你一个都别碰。

你要是一次改了三处，再跑还是错的，你就不知道是哪一处改坏了。你的改动越小，下一次跑出来的结果越好读。

修好的程序我另存成 [average_scores_fixed.c](../../examples/04-functions/18-check-one-function/average_scores_fixed.c)，喂进去的还是 92、88、90，印出来的还是两行。

```bash
gcc -std=c17 -Wall -Wextra average_scores_fixed.c -o average_scores_fixed
./average_scores_fixed
```

```text
要算几门课的平均分：
3
把 3 个分数用空格隔开：
92 88 90
总分 270
平均分 90
```

总分和平均分现在都对了。你手里的三个数没变，变的只是循环多转了一轮。

`probe.c` 是临时的，你查完就该丢掉它。它跟正式程序是同一份逻辑的两个副本，你把副本留在项目里，以后改了一处忘了另一处，错误又回来了。

## 小的验完，再验大的

你把顺序再说一遍。`sum_scores` 交给 `average` 的是原料，它拿到的原料，又是 `read_score` 一个个读进来的。原料对了，你的成品才可能对。

反过来你也想得通。整个程序算错了，你只能知道三个函数里至少有一个不对。你把每个函数单独验一遍，你才会知道是哪一个不对，也才知道哪几个其实没错。

三个函数都单独验对了，拼起来还是错的，那就轮到你看 `main` 了。你查 `main` 只看两件事：实参传错了没有，返回值接错了没有。

你手里的程序才三个分数，门数还是你敲进去的。前面几章你写过更长的程序，一整个 `main` 从头铺到了尾，你改一处要上下找半天。

下一章你把它们拆成一串函数，让你的 `main` 短到一眼能看完。拆的时候就用这一章的办法：你每拆出一个函数，就给它喂上几组固定的数，验完了再拼回去。
