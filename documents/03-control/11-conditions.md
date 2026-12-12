---
title: "条件里的常见写法"
description: "分清 = 和 ==，用 &&、||、! 组合条件，把复杂的条件拆成带名字的 bool，永远成立的条件也认得出来。"
chapter: 11
order: 11
tags: [control-flow]
difficulty: beginner
platform: host
c_standard: 17
---

# 条件里的常见写法

编译器大多会拦下程序里的差错，条件的差错是个例外：成绩单上有个 60 分的例子。等级的那一栏写的是不及格，病根在打分的程序里，条件写的是 `score > 60`，少了一个等号，60 分就站到了及格线的外头。记号差了一个字符，意思就换了一头，而且 gcc 对这样的差错一个字都不提，> 和 >= 都是合法的写法，它没法替您判意图。

上一章留的尾巴有两处，头一处是等号滑进了条件里，下一节要讲的就是它。另一处是 grade.c 的两道范围关卡要并成一句，用的就是本章的 && 和 ||。组合好的条件还能装进 bool 格子，配上 <stdbool.h> 的三个名字，条件写完了还方便翻过来看。卡片是笔者在 Ubuntu 24.04 的 gcc 13.3.0 里录的，跟您装的是同一套环境。

## 等号滑进条件里

conditions 是本章的家，回程照老样子走：敲 `cd ~/c-journey` 回到c-journey 的根目录，`mkdir conditions` 建出本章的文件夹，`cd conditions` 走了进去。然后请您把下面的程序敲进 assign.c，练完了可以删：

```c
#include <stdio.h>

int main(void) {
    int score = 55;
    if (score = 100) {
        printf("满分！\n");
    }
    printf("score 里现在装的是 %d\n", score);
    return 0;
}
```

```terminal 把 == 写成了 =，编译和运行
$ gcc -std=c17 -Wall -Wextra assign.c -o assign
assign.c: In function ‘main’:
assign.c:5:9: warning: suggest parentheses around assignment used as truth value [-Wparentheses]
    5 |     if (score = 100) {
      |         ^~~~~
$ ./assign
满分！
score 里现在装的是 100
```

score 本来装的是 55，跑了一回，满分的句子就印出来了，score 还被改成了 100。祸根出在 = 的意思上：它干的是存入，score = 100 的意思是把 100 存进 score，整个式子的值就是存进去的那个 100，条件就算成立了。您想要的是 == 的等不等，写成了 =，条件还顺手把格子里的数改了，一处笔误坏了两件事。gcc 倒是提了一句：suggest parentheses around assignment used as truth value，说的是赋值当了条件，问您要不要加括号，-Wparentheses 的检查归 -Wall 管。不过这句话提的是写法，判等的意图和存入的意图，它是分不出来的。

笔者把另外两种也试了：写成 `if (score = 0)` 的写法，警告是一字不差的，跑起来满分那句就不印了，因为存进去的值是 0，条件就算不成立了。换成 `if (a = b)` 的写法（b 里装的也是变量），gcc 提的还是同一句。= 滑进条件的场合，gcc 都提了同一句，可它提的是写法层面，把 = 和 == 的官司断清，靠的还是咱们自己。

## 六个比较记号

比较的记号一共六个，compare.c 把它们挨个印了一遍，请您敲进去跑：

```c
#include <stdio.h>

int main(void) {
    printf("3 < 5 的结果是 %d\n", 3 < 5);
    printf("3 <= 3 的结果是 %d\n", 3 <= 3);
    printf("3 > 5 的结果是 %d\n", 3 > 5);
    printf("3 >= 4 的结果是 %d\n", 3 >= 4);
    printf("3 == 3 的结果是 %d\n", 3 == 3);
    printf("3 != 5 的结果是 %d\n", 3 != 5);
    return 0;
}
```

```terminal 六个记号，各比一次
$ gcc -std=c17 -Wall -Wextra compare.c -o compare
$ ./compare
3 < 5 的结果是 1
3 <= 3 的结果是 1
3 > 5 的结果是 0
3 >= 4 的结果是 0
3 == 3 的结果是 1
3 != 5 的结果是 1
```

六行输出里的数全是 1 或者 0，这就是比较的脾气：比较式算出来的也是数，成立的时候是 1，不成立的时候是 0。条件放的就是这个数，它不是 0 的话，if 就当它是成立的。== 的意思是两边相等，!= 的意思是两边不相等，管大小的有四个：<、<=、> 和 >=，<= 的念法是小于等于，比它小或者跟它一样大的都算。您回头再看 60 分那一幕，病根就能说准了：及格线把 60 含在了里面，写 > 的，60 就被挤到了门外，写 >= 的才把线画对。

## 左边定得了，右边就不跑

把两个条件并进一个式子里的活，靠的是 && 和 ||，这也是上一章欠下的那笔。它们的脾气里还有一层要紧的：&& 左边不成立的话，右边是一眼都不看的。|| 左边成立的话，右边也同样是没人看的。咱们拿一个会喊话的函数站右边，跑一遍给您看。witness.c 里的 witness 是长得像 main 的小同伴，函数的完整讲法在[讲函数的那一章](../04-functions/15-why-functions.md)，本章借的是它喊的那一声：它被叫到了就喊一声右边跑过了，喊完了就交回一个 1。

```c
#include <stdio.h>

int witness(void) {
    printf("右边跑过了。\n");
    return 1;
}

int main(void) {
    int score = 0;
    printf("请输入一个成绩：");
    if (scanf("%d", &score) != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    printf("&& 这一关开始。\n");
    if (score >= 60 && witness()) {
        printf("及格，右边也到场了。\n");
    }
    printf("|| 这一关开始。\n");
    if (score < 60 || witness()) {
        printf("这条路走得通。\n");
    }
    return 0;
}
```

```terminal 及格的分数，两关都跑到了右边
$ gcc -std=c17 -Wall -Wextra witness.c -o witness
$ ./witness
请输入一个成绩：76
&& 这一关开始。
右边跑过了。
及格，右边也到场了。
|| 这一关开始。
右边跑过了。
这条路走得通。
```

您跟着 76 走一趟：&& 那关的左边 score >= 60 成立了，整个式子的结果还得看右边，右边就被叫到了，喊了一声，交回去的 1 让两边都是真，if 的地盘就执行了。|| 那关的左边 score < 60 不成立，结果也得看右边，右边又被叫到了，交回去的 1 让式子成立了，走得通的那句就印出来了。

```terminal 不及格的分数，喊声一次都没有
$ ./witness
请输入一个成绩：50
&& 这一关开始。
|| 这一关开始。
这条路走得通。
```

50 分的场面您再看一遍：&& 那关的左边 50 >= 60 不成立，左边就把结果定成了假，右边的 witness 连被叫的机会都没捞着，两行提示的中间，喊声是一声都没有的。|| 那关的左边 50 < 60 成立，左边把结果定成了真，右边又被省掉了，地盘里的句子直接执行了。左边定得了结果的时候右边就不跑，这个脾气的名字是短路。能省的右边省下来，程序就少跑一趟的活，有的右边还得靠左边站住脚才稳当（比如数得读到了才轮到看它的值），短路正好护住了这一层。

## 把条件反过来读

新记号里最省事的是 !，干的事是把紧跟着的值反过来：真的变假，假的变真。!(score >= 60) 的意思就是 score >= 60 不成立，恰好把不及格挑了出来。! 和 && || 一起用的时候有条好用的规律，咱们让 demorgan.c 把 !(a && b) 跟 !a || !b 的四种搭配都跑了一遍：

```c
#include <stdio.h>

int main(void) {
    int a = 1;
    int b = 1;
    printf("a=%d b=%d：!(a && b) 是 %d，!a || !b 是 %d\n", a, b, !(a && b), !a || !b);
    a = 1;
    b = 0;
    printf("a=%d b=%d：!(a && b) 是 %d，!a || !b 是 %d\n", a, b, !(a && b), !a || !b);
    a = 0;
    b = 1;
    printf("a=%d b=%d：!(a && b) 是 %d，!a || !b 是 %d\n", a, b, !(a && b), !a || !b);
    a = 0;
    b = 0;
    printf("a=%d b=%d：!(a && b) 是 %d，!a || !b 是 %d\n", a, b, !(a && b), !a || !b);
    return 0;
}
```

```terminal 四种搭配，两列对上了
$ gcc -std=c17 -Wall -Wextra demorgan.c -o demorgan
$ ./demorgan
a=1 b=1：!(a && b) 是 0，!a || !b 是 0
a=1 b=0：!(a && b) 是 1，!a || !b 是 1
a=0 b=1：!(a && b) 是 1，!a || !b 是 1
a=0 b=0：!(a && b) 是 1，!a || !b 是 1
```

!(a && b) 跟 !a || !b 的四种搭配列成表，就是咱们要用的真值表：

| a | b | `a && b` | `!(a && b)` | `!a` | `!b` | `!a || !b` |
|---|---|----------|-------------|------|------|------------|
| 1 | 1 | 1 | 0 | 0 | 0 | 0 |
| 1 | 0 | 0 | 1 | 0 | 1 | 1 |
| 0 | 1 | 0 | 1 | 1 | 0 | 1 |
| 0 | 0 | 0 | 1 | 1 | 1 | 1 |

表里 !(a && b) 的那一列，跟 !a || !b 的那一列，四行走完了，两列的数一个不差。!(a && b) 说的是两个都成立这件事不成立，!a || !b 说的是俩里头至少有一个不成立，两句话说的是同一个意思。规律的名字是德摩根律，是位叫德摩根的数学家定下的。配套的还有一条，!(a || b) 和 !a && !b 也互为等价的一对。真值表是验这类规律的法宝，往后拿不准两个式子是不是等价的话，您照样子列一张，四种搭配走完了，答案就有了。

## 条件装进 bool 格子

条件算出来的是 1 和 0，C 语言给这样的数备了一个叫 bool 的类型，真的装 true，假的装 false。不过 bool 的身份有点特殊，得跟您交代一句：C17 的关键字表里没有 bool，它是 <stdbool.h> 这个头文件带来的。#include 了它，bool、true、false 三个名字才归您用。true 的值就是 1，false 的值就是 0，跟上一节比较的输出是同一个脾气。is_pass.c 拿它装的是及格没及格：

```c
#include <stdbool.h>
#include <stdio.h>

int main(void) {
    int score = 0;
    printf("请输入一个成绩：");
    if (scanf("%d", &score) != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    bool is_pass = score >= 60;
    printf("is_pass 里装的是 %d\n", is_pass);
    if (is_pass) {
        printf("%d 分，及格。\n", score);
    } else {
        printf("%d 分，不及格。\n", score);
    }
    return 0;
}
```

```terminal 两个分数，格子里的 1 和 0
$ gcc -std=c17 -Wall -Wextra is_pass.c -o is_pass
$ ./is_pass
请输入一个成绩：76
is_pass 里装的是 1
76 分，及格。
$ ./is_pass
请输入一个成绩：50
is_pass 里装的是 0
50 分，不及格。
```

score >= 60 算出来的 1 或 0 存进了 is_pass，往后的判断就不再写比较式，问 is_pass 就是了，格子里的名字把条件的意思随身带着。还有顺手的用法：写 !is_pass 是把 is_pass 翻个面的意思，当条件用的时候，走的正好是不及格的路。要是您把 if (is_pass) 的 else 换掉，改成一条新的 if (!is_pass)，路数是不变的，条件自己就把意思说全了。

## 给条件起个名字

bool 格子最出彩的场合是给复杂条件起名字。grade.c 的两道范围关卡，上一章说了要并成一句，现在工具齐了，咱们把它改出来。您从 branches 把 grade.c 复制到 conditions（敲 `cp ../branches/grade.c .`），往后用的就是 conditions 里改过的版本，branches 里的原件不再动。改完的样子是下面这样。末尾的 `echo $?` 打出的是程序的退出码，1 代表的是输入没通过检查，详细的讲法在[讲输入检查的那一章](../02-data/09-check-input.md)里。

```c
#include <stdbool.h>
#include <stdio.h>

int main(void) {
    int score = 0;
    int got = 0;
    printf("请输入一个成绩：");
    got = scanf("%d", &score);
    if (got != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    bool out_of_range = score < 0 || score > 100;
    if (out_of_range) {
        printf("成绩要在 0 到 100 之间，程序停下。\n");
        return 1;
    }
    if (score >= 90) {
        printf("等级 A\n");
    } else if (score >= 80) {
        printf("等级 B\n");
    } else if (score >= 70) {
        printf("等级 C\n");
    } else {
        printf("等级 D\n");
    }
    return 0;
}
```

```terminal 行为不变，条件读了像话
$ gcc -std=c17 -Wall -Wextra grade.c -o grade
$ ./grade
请输入一个成绩：95
等级 A
$ ./grade
请输入一个成绩：55
等级 D
$ ./grade
请输入一个成绩：120
成绩要在 0 到 100 之间，程序停下。
$ echo $?
1
```

两道 if 并成了一道，条件搬进了 bool 格子，名字也起好了，叫的是 out_of_range。if (out_of_range) 读出来的意思是成绩出没出范围，出了范围的话就提示退场，没出的话就接着分档。咱们把 95、55、120 又各喂了一遍，输出跟上一章的字句一个字都不差，动的只有条件的写法。名字直白的话，条件的意思一听就明白了。要是起名叫 flag、a1 这样的，读了照样得回头翻定义的那一行。名字是写给人的道理，跟上一章的花括号是一样的。

## 永远成立和永远不成立的条件

条件还有两种极端的样子，都是笔误写出来的，咱们把它们请出来。请您敲进临时文件 oops.c，里头的两个 bool，一个是把 || 顺手写成 && 的范围检查，一个是把范围检查反过来写成的在内检查：

```c
#include <stdbool.h>
#include <stdio.h>

int main(void) {
    int score = 120;
    bool out_of_range = score < 0 && score > 100;
    printf("&& 版的范围检查给出 %d\n", out_of_range);
    bool in_range = score >= 0 || score <= 100;
    printf("|| 版的在内检查给出 %d\n", in_range);
    return 0;
}
```

```terminal 两个极端的输出
$ gcc -std=c17 -Wall -Wextra oops.c -o oops
$ ./oops
&& 版的范围检查给出 0
|| 版的在内检查给出 1
```

咱们把两个极端挨个看：score 装的是 120。头一个 bool 要的是 score < 0 和 score > 100 同时成立，不过一个数没法既小于 0 又大于 100，它的值就永远是 0。这样的条件装进 grade.c 的话，范围检查就成了摆设，120 就大摇大摆地领走了 A 档，提示的话一个字都没有。第二个 bool 要的是 score >= 0 或者 score <= 100 有一个成立就算在内，任何数不是落在 0 的右边就是落在 100 的左边，两头总有一头是兜着的，它的值就永远是 1，拿它当门的话，什么样的数都拦不住了。|| 和 && 的差别就一个字符，写岔了的话，条件的命运就完全是两样了。条件的字面是会骗人的，跑一遍的输出才算数。

还有一种长相更隐蔽的：条件后面多敲了一个分号。下面的程序请您敲进 semi.c 试试：

```c
#include <stdio.h>

int main(void) {
    int score = 50;
    if (score >= 60);
    printf("及格了。\n");
    return 0;
}
```

```terminal 多写了一个分号
$ gcc -std=c17 -Wall -Wextra semi.c -o semi
semi.c: In function ‘main’:
semi.c:5:21: warning: suggest braces around empty body in an ‘if’ statement [-Wempty-body]
    5 |     if (score >= 60);
      |                     ^
$ ./semi
及格了。
```

50 分也印出了及格。多出来的那个分号自己成了一条空语句，if 管的正是空语句这一句，空语句什么也不干，下一行的 printf 根本不在它的地盘里，想拦的没拦住。gcc 的 -Wempty-body 检查把这个地方提了出来，说的是 if 的身子是空的，建议您把大括号补上。您照提示把分号删掉，警告就没了，冒领及格的事也没有了。空语句的场合还有些是故意写的（比如循环体留空），到用的时候咱们再提，眼下能带走的就是这一句：分号别贴着 if 的条件。

## 判断一年是不是闰年

本章的家什，这道练习全都用上了。闰年的判法是两条：年份是 4 的倍数但不是 100 的倍数的，闰年就归它了。年份是 400 的倍数的，闰年的名单里也有它。您写一个程序读进年份，印出来的判断占一行就够。写下的文件照答案叫 ex1_leap.c。三个输入的预期都写在下面：

```text
2024 年是闰年。
1900 年不是闰年。
2000 年是闰年。
```

提示：跟 % 100 的余数打交道，bool 格子和 && || ! 的家什全用得上，条件起不起名字随您，自己读着顺的就行。

::: details 参考答案

答案在示例目录的 [ex1_leap.c](../../examples/03-control/11-conditions/ex1_leap.c) 里，是笔者存的一份。条件拆成了三个 bool，by4、by100、by400 的分工是一人一件事，闰年的判断写成 (by4 && !by100) || by400，跟题面的字句对得上。1900 是 100 的倍数又不是 400 的倍数，第一个条件 `!by100` 把它挡在了外面。2000 是 400 的倍数，后半句把它接住了，当闰年是名正言顺的。

```c
#include <stdbool.h>
#include <stdio.h>

int main(void) {
    int year = 0;
    printf("请输入一个年份：");
    if (scanf("%d", &year) != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    bool by4 = year % 4 == 0;
    bool by100 = year % 100 == 0;
    bool by400 = year % 400 == 0;
    bool is_leap = (by4 && !by100) || by400;
    if (is_leap) {
        printf("%d 年是闰年。\n", year);
    } else {
        printf("%d 年不是闰年。\n", year);
    }
    return 0;
}
```

```terminal 编译运行 ex1_leap.c
$ gcc -std=c17 -Wall -Wextra ex1_leap.c -o ex1_leap
$ ./ex1_leap
请输入一个年份：2024
2024 年是闰年。
$ ./ex1_leap
请输入一个年份：1900
1900 年不是闰年。
$ ./ex1_leap
请输入一个年份：2000
2000 年是闰年。
```

:::

练习的 ex1_leap 也跑完了，2024 和 2000 它答的是闰年，1900 它答的不是，答案都跟您算的对上了。
