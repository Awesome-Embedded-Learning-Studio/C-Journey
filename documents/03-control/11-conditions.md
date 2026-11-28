---
title: "条件里的常见写法"
description: "认全六个比较运算符，分清 = 与 ==，用 && 和 || 组合条件，别写出永远成立的条件。"
chapter: 11
order: 11
tags: [control-flow, operators]
difficulty: beginner
platform: host
c_standard: 17
---

# 条件里的常见写法

上一章结尾我提过，比较的写法不止大于一种，两个等号和一个等号的写法很像。这一章我摆出六个比较运算符，也带你看几个常写错的地方。

你已经会写 if 和 else，也会用 `>` 比出两个数的大小。工具还是 WSL 里的 gcc 和 VS Code 的终端。

六个比较运算符你一个一个试过，就记得住哪个管什么了，你也知道 `=` 和 `==` 差在哪儿。

## 六个比较运算符各试一次

C 里拿来比较的运算符一共六个。`>` 表示的是大于，`<` 表示的是小于，`>=` 表示的是大于或等于，`<=` 表示的是小于或等于，`==` 表示的是相等，`!=` 表示的是不相等。`==` 和 `!=` 都是两个字符连写的，你敲的时候别漏。

比较算出来的结果只有两种。成立的时候得 1，不成立的时候得 0。1 和 0 用的都是 int，你用 `%d` 就能把它们印出来。

```c
#include <stdio.h>

int main(void) {
    printf("5 > 3 得 %d\n", 5 > 3);
    printf("5 < 3 得 %d\n", 5 < 3);
    printf("5 >= 5 得 %d\n", 5 >= 5);
    printf("5 <= 3 得 %d\n", 5 <= 3);
    printf("5 == 5 得 %d\n", 5 == 5);
    printf("5 != 5 得 %d\n", 5 != 5);

    return 0;
}
```

文件就是仓库里的 [compare_ops.c](../../examples/03-control/11-conditions/compare_ops.c)。你把它编出来跑一遍。

```bash
gcc -std=c17 -Wall -Wextra compare_ops.c -o compare_ops
./compare_ops
```

```text
5 > 3 得 1
5 < 3 得 0
5 >= 5 得 1
5 <= 3 得 0
5 == 5 得 1
5 != 5 得 0
```

你在六行输出里能看到，1 和 0 是交替出现的。`5 >= 5` 得到的是 1，大于和等于只要有一个成立了，整个比较就成立了。`5 != 5` 算出来的值是 0，因为两边相等的时候，“不相等”这句话是假的。

## 一个等号会改写变量

`=` 表示的是赋值，`==` 表示的才是比较。你在条件里少写一个等号，程序不会拦你，它会拿右边的值写进左边，再拿写进去的数当真假来判断。

```c
#include <stdio.h>

int main(void) {
    int score = 0;
    int pass = 60;

    printf("请输入分数：\n");
    if (scanf("%d", &score) != 1) {
        printf("没有读到数字。\n");
        return 1;
    }

    if (score == pass) {
        printf("%d 分刚好踩在及格线上。\n", score);
    } else {
        printf("%d 分不在及格线上。\n", score);
    }

    return 0;
}
```

文件就是仓库里的 [equal.c](../../examples/03-control/11-conditions/equal.c)。你输入 60，它就告诉你踩在线上，你输入 59，它就告诉你不在线上。你得到的结果不一样，说明你的 `==` 确实在比较。

```bash
gcc -std=c17 -Wall -Wextra equal.c -o equal
./equal
```

```text
请输入分数：
60
60 分刚好踩在及格线上。
```

```text
请输入分数：
59
59 分不在及格线上。
```

你把条件里的 `==` 改成 `=`，另存了一份再编。gcc 没有拦住你，只给了一句提醒：

```text
wrong_equal.c: In function 'main':
wrong_equal.c:13:9: warning: suggest parentheses around assignment used as truth value [-Wparentheses]
   13 |     if (score = pass) {
      |         ^~~~~
```

提醒说的是，条件里出现了赋值，gcc 怀疑你把 `==` 写成了 `=`。它建议你给赋值加上括号。你装的 gcc 13 也会给这句提醒，文字和行号可能跟我的不一样，它带的 `-Wparentheses` 标记不会变。

我拿 30 和 80 各跑一次：

```text
请输入分数：
30
60 分刚好踩在及格线上。
```

```text
请输入分数：
80
60 分刚好踩在及格线上。
```

你输入 30 和 80，屏幕上印的都是 60 分。score 被你写成了 60，条件拿写进去的 60 去判断，它拿到的 60 不等于 0，条件就成立了。C 里只有 0 算是假的，其他整数都算是真的。

要让程序真的比较，你就得在条件里写两个等号。一个等号放在语句里的时候，做的是赋值，你把它放进条件里，整个条件拿到的就是赋值写进去的数。

## 两个条件用 && 和 || 连起来

`&&` 的意思是并且，你要求两边的条件都成立，你写的整个条件才成立。`||` 的意思是或者，只要有一边成立了，整个条件就成立了。

```c
#include <stdio.h>

int main(void) {
    int age = 16;
    int has_ticket = 1;

    if (age >= 18 && has_ticket) {
        printf("两个条件都成立，放你进去。\n");
    } else {
        printf("两个条件没有都成立，拦住你。\n");
    }

    if (age < 18 || has_ticket) {
        printf("至少有一个条件成立，也放你进去。\n");
    } else {
        printf("两个条件都不成立，拦住你。\n");
    }

    return 0;
}
```

```bash
gcc -std=c17 -Wall -Wextra logic.c -o logic
./logic
```

```text
两个条件没有都成立，拦住你。
至少有一个条件成立，也放你进去。
```

age 的值是 16，has_ticket 的值是 1。你写 `age >= 18 && has_ticket`，16 岁的你没到 18，左边的条件不成立，整个条件就不成立了，程序走了 else。你换成 `age < 18 || has_ticket`，你虽然没到 18，可你手里有票，右边的条件成立了，整个条件也成立了。

你把 has_ticket 改成 0，`&&` 那边会换成 else 的结果，`||` 那边靠 `age < 18` 还是成立的。两个运算符的要求不一样，你选哪个，得看你要两个都满足，还是只要满足一个就够了。

## 感叹号把真假翻过来

`!` 表示的是取反，真的变假，假的变真。你把它写在条件前面，它只接你给的一个条件。

```c
#include <stdio.h>

int main(void) {
    int has_ticket = 0;

    printf("has_ticket 的值：%d\n", has_ticket);
    printf("!has_ticket 的值：%d\n", !has_ticket);

    if (!has_ticket) {
        printf("手里没有票，去买一张。\n");
    }

    return 0;
}
```

```text
has_ticket 的值：0
!has_ticket 的值：1
手里没有票，去买一张。
```

has_ticket 的值是 0，`!has_ticket` 得到的值是 1。if 看见的是 1，把这句话印了出来。你把 has_ticket 改成 1，`!has_ticket` 就变成了 0，这一行就不印了。

## 两个逻辑运算符碰在一起

你把 `&&` 和 `||` 挤在同一个条件里，C 会按定好的关系分组。`&&` 管的范围比 `||` 紧，你写 `a > 0 && b > 0 || c > 0`，C 分出来的结果是 `(a > 0 && b > 0) || c > 0`。你想让后两个比较绑在一起，你就得自己加括号。

```c
#include <stdio.h>

int main(void) {
    int a = 0;
    int b = 1;
    int c = 1;

    int left = (a > 0 && b > 0) || c > 0;  /* C 默认这样分组，括号只是写出来 */
    int right = a > 0 && (b > 0 || c > 0); /* 括号把后两个比较绑在一起 */

    printf("不加括号时的判断：%d\n", left);
    printf("加了括号以后的判断：%d\n", right);

    return 0;
}
```

```bash
gcc -std=c17 -Wall -Wextra grouping.c -o grouping
./grouping
```

```text
不加括号时的判断：1
加了括号以后的判断：0
```

a 的值是 0，b 和 c 的值都是 1。你看第一行，`a > 0` 是不成立的，`b > 0` 是成立的，`&&` 两边的条件没有都成立，那组的结果是 0。右边的 `c > 0` 成立，算出来的结果是 1，`0 || 1` 最后的结果是 1。

你看第二行，加了括号以后，`b > 0 || c > 0` 被绑成了一组，这组的结果是 1。`a > 0` 的结果是 0，`0 && 1` 的结果是 0。两行的数就从 1 变成了 0。

你写复杂的条件时，你把每组比较用括号圈起来。

## 把分数落在 60 到 100 之间

你想判断分数在 60 到 100 之间，你就得写两个比较，你再用 `&&` 把它们连起来。`score >= 60` 管的是 60 这一头，`score <= 100` 管的是 100 那一头，你要两个都成立，才算落在了区间里。

```c
#include <stdio.h>

int main(void) {
    int score = 0;

    printf("请输入分数：\n");
    if (scanf("%d", &score) != 1) {
        printf("没有读到数字。\n");
        return 1;
    }

    if (score >= 60 && score <= 100) {
        printf("%d 分落在 60 到 100 之间。\n", score);
    } else {
        printf("%d 分不落在 60 到 100 之间。\n", score);
    }

    return 0;
}
```

```bash
gcc -std=c17 -Wall -Wextra range.c -o range
./range
```

```text
请输入分数：
75
75 分落在 60 到 100 之间。
```

```text
请输入分数：
59
59 分不落在 60 到 100 之间。
```

```text
请输入分数：
105
105 分不落在 60 到 100 之间。
```

你输入 75，两边的条件都成立，程序就告诉你落在区间里。59 和 105 各被一头的条件拦住，都走了 else。

我见过有人把两个比较连成一串，写成 `60 <= score <= 100` 的样子。C 不懂数学里的连写，它会按从左往右的次序算，把 `60 <= score` 算出来的 0 或 1 再拿去跟 100 比。0 和 1 都在 100 的下面，整个条件就永远成立了。

我把条件改成这样，另存了一份再编。gcc 给了两句提醒：

```text
wrong_range.c: In function 'main':
wrong_range.c:12:21: warning: comparison of constant '100' with boolean expression is always true [-Wbool-compare]
   12 |     if (60 <= score <= 100) {
      |                     ^~
wrong_range.c:12:12: warning: comparisons like 'X<=Y<=Z' do not have their mathematical meaning [-Wparentheses]
   12 |     if (60 <= score <= 100) {
      |         ~~~^~~~~~~~
```

`-Wbool-compare` 说的是，100 跟 0 或 1 比较的时候，得到的结果永远是 true。`-Wparentheses` 说的是，`X<=Y<=Z` 这样的写法没有数学上的意思。你装的 gcc 13 也会给这两句，文字上可能差了几个字。程序编出来了，我拿 30 和 120 各跑一次：

```text
请输入分数：
30
30 分落在 60 到 100 之间。
```

```text
请输入分数：
120
120 分落在 60 到 100 之间。
```

你看，30 分明明是不够 60 的，程序还是说它落在里面了。`60 <= 30` 算出来的值是 0，`0 <= 100` 算出来的值是 1，条件就成立了。`60 <= 120` 算出来的值是 1，`1 <= 100` 算出来的值也是 1，条件还是成立了。

你要判断一个区间，你就得落下两个完整的比较，两个比较的中间用 `&&` 连上。你少写一半，条件就守不住了。

下一章我们让程序重复做同一件事。你写一个 while，把条件放进 while 后面的括号里，条件成立的时候，它就把你写的那段再跑一遍，条件不成立的时候，它就停下来了。

你手里已经有六个比较运算符，你还会用 `&&`、`||` 和 `!`。你把它们交给 while，程序就能一遍一遍地做事了。
