---
title: "让程序分岔"
description: "写 if、else if、else 和 switch，把按成绩打印 A、B、C、D 的 grade.c 写出来，悬空 else 和漏 break 的下场都亲眼见过。"
chapter: 10
order: 10
tags: [control-flow]
difficulty: beginner
platform: host
c_standard: 17
---

# 让程序分岔

成绩单上的等级是照着一张对照表从分数算出来的：90 以上的算 A，80 到 89 的算 B，70 到 79 的算 C，更低的算 D。老师批卷子的时候，脑子里过的就是它。咱们要教程序把同样的表装进去，成绩进来了，等级是它自己算出来的。

拿主意的差事，C 语言是交给 if 和 switch 办的。if 在[讲输入检查的那一章](../02-data/09-check-input.md)露过一面，拦的是收不上数的场面，一道岔路怎么写、一串岔路怎么排、switch 什么时候上场。悬空 else 和漏掉的 break 是两处险情，咱们各做一回实验，看过跑出来的输出才算数。卡片都是笔者在 Ubuntu 24.04 的 gcc 13.3.0 里录的，跟您准备页装的是同一套环境，敲进去的数有回显，您拿屏幕跟卡片一行行对就行。

## 一个条件管一道岔口

branches 是本章的家，回程照老样子走：敲 `cd ~/c-journey` 回到c-journey 的根目录，`mkdir branches` 建出本章的文件夹，`cd branches` 走了进去。头一个程序 pass.c 干的是及格线的活：到 60 的印一句及格，没到的印一句没及格。请您把下面的内容敲进去：

```c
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
    if (score >= 60) {
        printf("%d 分，及格了。\n", score);
    } else {
        printf("%d 分，没及格。\n", score);
    }
    return 0;
}
```

```terminal 编译 pass.c，两个成绩各喂一个
$ gcc -std=c17 -Wall -Wextra pass.c -o pass
$ ./pass
请输入一个成绩：76
76 分，及格了。
$ ./pass
请输入一个成绩：50
50 分，没及格。
```

咱们把新的两段分开看。`if (score >= 60)` 的小括号里站的是条件，>= 的念法是大于等于，score >= 60 问的就是 score 里装的数到没到 60。条件只有成立和不成立两种下场：成立的话，跟着的花括号整块执行，不成立的话就交给 else。else 的意思是“否则”，条件不成立的那段路归它管。花括号圈的是地盘，圈进去的句子全归它管，行首空四格的缩进是给人看的，归 if 管的句子，一眼就看出来了。两张卡片您对一下：76 和 50 各走了一条路，76 到了 60，条件就成立了，及格的那句印出来了。轮到 50 的话，条件就不成立了，else 接了手，没及格的那句印出来。收不上数就停的头一个 if 是第 9 章立下的老路数，模样是没换的，遇到返回值不是 1 的收场，您照第 9 章的路数对付就行。

## 省了花括号，else 归谁

花括号也有省得下的时候：if 管的只有一句的话，括号是可以不写的。省了以后，else 归谁就容易起争执了，咱们做个实验出来看。您把下面的程序敲进 dangle.c，练完了可以删，带着警告的程序不进示例目录：

```c
#include <stdio.h>

int main(void) {
    int a = 5;
    int b = 2;
    if (a == 5)
        if (b == 2)
            printf("两个条件都成立。\n");
    else
        printf("第二个条件不成立。\n");
    return 0;
}
```

程序里 a == 5 的 == 是个新的比较记号，问的是两边的值等不等，跟存入用的 = 是两码事，= 写进条件里的下场是下一章的头一个话题。缩进摆出来的样子，是 else 跟外层的 if 一对：a 不等于 5 的话就印第二句。您编完了跑一回：

```terminal 头一回，两个条件都成立
$ gcc -std=c17 -Wall -Wextra dangle.c -o dangle
dangle.c: In function ‘main’:
dangle.c:6:8: warning: suggest explicit braces to avoid ambiguous ‘else’ [-Wdangling-else]
    6 |     if (a == 5)
      |        ^
$ ./dangle
两个条件都成立。
```

跑出来的字对上了缩进的猜测，不过 gcc 在编译的时候已经提过一句了：suggest explicit braces to avoid ambiguous ‘else’，说的是建议把大括号写明白，不然 else 归谁就说不清了。warning 是提个醒的，程序照样编出来了（error、warning、note 的分量[读报错的那一章](../01-first-program/03-read-the-error.md)分过），咱们接着改数，您把 a 改成 1、b 改成 3，存好了盘重编再跑：

```terminal 第二回，屏幕上一个字都没有
$ gcc -std=c17 -Wall -Wextra dangle.c -o dangle
dangle.c: In function ‘main’:
dangle.c:6:8: warning: suggest explicit braces to avoid ambiguous ‘else’ [-Wdangling-else]
    6 |     if (a == 5)
      |        ^
$ ./dangle
```

缩进这回把咱们骗了。a 和 b 两个条件这回都不成立了，按缩进的读法，该印的是“第二个条件不成立”，屏幕上却是干干净净的。缘由出在 else 的归属上：else 归的是离它最近的 if，也就是里层管 b == 2 的那个，外层的没有它的份。外层的条件 a == 5 不成立，里层的 if 连带它的 else 整个跳了过去，印出来的字是一个都没有。缩进是给人看的，else 归谁的问题，C 语言只认挨着的远近。

歧义的治法就是 gcc 提的那一句：把大括号写明白。想让 else 归谁的话，您就用花括号把它的地盘圈出来。咱们想让 else 回应外层的条件，改出来的样子是下面这样，a 和 b 的数没动，拿的还是 1 和 3：

```c
#include <stdio.h>

int main(void) {
    int a = 1;
    int b = 3;
    if (a == 5) {
        if (b == 2) {
            printf("两个条件都成立。\n");
        }
    } else {
        printf("第一个条件不成立。\n");
    }
    return 0;
}
```

```terminal 花括号摆对了，else 回到了外层
$ gcc -std=c17 -Wall -Wextra dangle.c -o dangle
$ ./dangle
第一个条件不成立。
```

这一回警告也没了，跑出来的是外层 else 说的那句：外层的条件 a == 5 没成立，else 归了外层，印出来的就是“第一个条件不成立”了。省花括号的场合往后还会碰上，拿不准 else 归谁的话，您就把花括号写齐了再说，gcc 的建议照做没有吃亏的。

## 一串岔路排队走

及格线是两截的事，成绩分档的表有四截，用 if/else 一层层套进去的话，缩进就深了一层又一层，读的人就费劲了。C 语言备了一个连写的款式：else 的后面直接跟新的 if，一行接一行地排下来，路数跟排队查表是一样的。grade.c 就是照这个款式写的，请您把它敲进 branches：

```c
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
    if (score < 0) {
        printf("成绩要在 0 到 100 之间，程序停下。\n");
        return 1;
    }
    if (score > 100) {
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

```terminal 编译 grade.c，高分低分各喂一个
$ gcc -std=c17 -Wall -Wextra grade.c -o grade
$ ./grade
请输入一个成绩：95
等级 A
$ ./grade
请输入一个成绩：55
等级 D
```

卡片里 95 从 >= 90 那道岔口走了 A，55 在 90、80、70 的三道岔口都不成立，落到了最后的 else，印的是 D。咱们把走的路数说全：else if 串是从上往下挨个查的，查到成立的岔口就走，走完了剩下的连看都不看。所以岔口的顺序就是分数线的顺序，要是把 >= 80 的岔口摆到头一个，95 分也就会被它拦下了，等级就成了 B，表就乱了。岔口的排法是照分数线从高往低来的，90 的岔口站头一个，80 的站第二个，高档的拦在前面，低档的排在后面。

```terminal 分数线就落在 90 上
$ ./grade
请输入一个成绩：90
等级 A
$ ./grade
请输入一个成绩：89
等级 B
```

分数线是写死在条件里的：A 档的线划在 90，90 本身是算 A 的，89 就只能归 B 了。四档合起来的地盘是 A 管 90 到 100、B 管 80 到 89、C 管 70 到 79、D 管 0 到 69，分数线是本书定的口径，往后要用成绩分档的章节都照它来。两端的 100 和 0 笔者也各喂过一回，出来的是 A 和 D，档分得准准的。

分档的前面还站着两道关卡，score < 0 的拦负数，score > 100 的拦超线的，拦住的收场是一句提示，退场交的是退出码 1（退出码的路数第 9 章立过）。往后第 14 章收一串成绩的 scores.c 立的也是同样的关卡，提示却换成了 `成绩要在 0 到 100 之间，这一个数不算。`，两款是有意不同的，grade.c 收的是一个数，不对的时候就整个停下，scores.c 收的是一串，不对的跳过去接着收下一个。两道关卡说的是成绩出了 0 到 100 这一件事的两半，要并成一句的话，用的是 && 或者 ||，那两样是下一章的家什，本章的分法是两个 if 各拦各的。您拿 120 喂它一回：

```terminal 出了范围的成绩走不到分档那一步
$ ./grade
请输入一个成绩：120
成绩要在 0 到 100 之间，程序停下。
$ echo $?
1
```

提示印了，分档的句子一句没轮上，echo $? 问出来的退出码是 1，跟第 9 章收不上数的收场一个规格。卡片里那一趟咱们喂的是 120，成绩在关卡那儿就被送走了，分档的代码根本没轮到跑。

## 把岔路画成一张图

把 grade.c 的岔路画成图的话，咱们得到的是下面的样子：

```mermaid
flowchart TD
    start["读进一个成绩"] --> guard{"在 0 到 100 里吗"}
    guard -- "不在" --> bad["提示一句，带着退出码 1 退场"]
    guard -- "在" --> d90{"到 90 了吗"}
    d90 -- "到了" --> a["等级 A"]
    d90 -- "没到" --> d80{"到 80 了吗"}
    d80 -- "到了" --> b["等级 B"]
    d80 -- "没到" --> d70{"到 70 了吗"}
    d70 -- "到了" --> c["等级 C"]
    d70 -- "没到" --> d["等级 D"]
```

图上带尖角的格子叫判断，一个判断的出口有两个，脾气跟 if 是一样的。程序跑起来的时候，咱们就当它是在图上走：从读成绩的格子出发往下走，走到判断的格子就停下来验条件，验完了顺着成立的出口往下走。else if 串在图上就是判断排成的一串，前一个的没到出口接的是后一个判断，查到成立的格子为止。图上没画收不上数（`got != 1`）的那道岔，收不上数怎么拦，[讲输入检查的那一章](../02-data/09-check-input.md)里见过，图上收的是分档的岔路。

## 岔路里面还能再岔

if 的地盘里再放一个 if，这样的写法叫嵌套。nest.c 干的是两道手续的活：头一道是看正负，正数的地盘里再查奇偶，请您敲进去：

```c
#include <stdio.h>

int main(void) {
    int n = 0;
    printf("请输入一个整数：");
    if (scanf("%d", &n) != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    if (n > 0) {
        if (n % 2 == 0) {
            printf("%d 是正数，还是偶数。\n", n);
        } else {
            printf("%d 是正数，不是偶数。\n", n);
        }
    } else {
        printf("%d 没进正数的范围。\n", n);
    }
    return 0;
}
```

```terminal 三个数，三条路
$ gcc -std=c17 -Wall -Wextra nest.c -o nest
$ ./nest
请输入一个整数：8
8 是正数，还是偶数。
$ ./nest
请输入一个整数：7
7 是正数，不是偶数。
$ ./nest
请输入一个整数：-4
-4 没进正数的范围。
```

咱们把三个数的路各捋一遍：外层的 n > 0 是头一道关卡，里层的 n % 2 == 0 守在它的地盘里。轮到 8 的话，外层的条件成立了，里层的条件也成立，偶数那句就出来了。轮到 7 的话，外层照样是成立的，里层的条件就不成立了，走的是里层的 else。轮到 -4 的话，头一道关卡就把它拦下了，里层的 if 连同它的 else 一眼都没被看。% 2 的余数只有 0 和 1（% 的脾气[讲运算顺序的那一章](../02-data/07-expressions.md)量过），余下来是 0 的就是偶数，== 在这儿问的是余下的数等不等于 0。

嵌套套得深了，缩进就一层一层往右挪了，读的人就跟着累了。咱们这一章的例子最深是两层的，够用了。真到了三四层的场合，多半是条件该换个排法了，那是往后的事。练习里的两道题，分着写的话用的都是一层的 if/else，您把两道都做了，嵌套的样子也就顺手了。

## switch 是对号入座的牌子

岔路要是值对值的，像一号是米饭、二号是面条、三号是饺子这样的，C 语言里还有一款整齐的写法，它的名字叫 switch。menu.c 就拿它做的点餐柜台，请您敲进去：

```c
#include <stdio.h>

int main(void) {
    int choice = 0;
    printf("请点餐，输入编号 1 到 3：");
    if (scanf("%d", &choice) != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    switch (choice) {
    case 1:
        printf("您点的是米饭套餐。\n");
        break;
    case 2:
        printf("您点的是面条套餐。\n");
        break;
    case 3:
        printf("您点的是饺子套餐。\n");
        break;
    default:
        printf("没有这个编号。\n");
        break;
    }
    return 0;
}
```

```terminal 编译 menu.c，编号对着牌子走
$ gcc -std=c17 -Wall -Wextra menu.c -o menu
$ ./menu
请点餐，输入编号 1 到 3：2
您点的是面条套餐。
$ ./menu
请点餐，输入编号 1 到 3：5
没有这个编号。
```

switch (choice) 的小括号里站的是要对号的量，case 1 是一号的牌子，choice 里的数是几，对的就是几号的牌子。每个 case 的地盘收尾都是一句 break，它的意思是到这儿为止，干完了活就从整个 switch 里退出去。一个牌子都对不上的话，就落进 default 的地盘里，咱们把“没有这个编号”的提示放在了那儿，随便您喂什么数，default 都是有话回应的。

## 漏了 break 会一路掉下去

每块地盘收尾的 break 少了一句的话，场面就热闹了，咱们删了试。您把 menu.c 里 case 1 的那句 break 删掉，存好了盘再重编，然后您点一份一号套餐：

```terminal 漏了 break，编译和运行
$ gcc -std=c17 -Wall -Wextra menu.c -o menu
menu.c: In function ‘main’:
menu.c:12:9: warning: this statement may fall through [-Wimplicit-fallthrough=]
   12 |         printf("您点的是米饭套餐。\n");
      |         ^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
menu.c:13:5: note: here
   13 |     case 2:
      |     ^~~~
$ ./menu
请点餐，输入编号 1 到 3：1
您点的是米饭套餐。
您点的是面条套餐。
```

警告出场了：this statement may fall through 说的是这个句子可能一路掉下去，下面的 note 还把掉下去的落点指了出来，正是 case 2 的牌子（note 的分量第 3 章分过），这项检查是 -Wextra 带出来的，程序还是照样编出来了。跑起来的样子也变了：您点的是一号套餐，米饭印完了，break 不在的话，程序掉进了 case 2 的地盘，面条那句也跟着印了，走到 break 了才退出去。掉下去的情形有个专名：fallthrough。

故意让它掉下去的场合也是有的，gcc 认一行注释的暗号，位置在 case 1 的 printf 底下：您补一行 /* fall through */，break 还是不放回去的，存好了盘重编：

```c
    case 1:
        printf("您点的是米饭套餐。\n");
        /* fall through */
    case 2:
```

```terminal 注释顶了位置，警告就消了
$ gcc -std=c17 -Wall -Wextra menu.c -o menu
$ ./menu
请点餐，输入编号 1 到 3：1
您点的是米饭套餐。
您点的是面条套餐。
```

警告没了，掉下去的路数一点没变。这行注释是写给 gcc 看的暗号，意思是告诉 gcc 这一步是故意的，它认出了就不提。练完了您把 break 放回 case 1 的收尾，注释的那行删掉，存好了盘，menu.c 就回到示例目录里存的样子。

## case 后面只能站常量

case 的关卡还有一个反面教材，menu.c 里的牌子全是 1、2、3 这样的数，换成格子行不行？下面的程序请您敲进 case_var.c 试试，line 是装分数线的 int：

```c
#include <stdio.h>

int main(void) {
    int score = 0;
    int line = 90;
    printf("请输入一个成绩：");
    if (scanf("%d", &score) != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    switch (score) {
    case line:
        printf("刚好压在分数线上。\n");
        break;
    default:
        printf("不在分数线上。\n");
        break;
    }
    return 0;
}
```

```terminal 变量站不上 case 的位置
$ gcc -std=c17 -Wall -Wextra case_var.c -o case_var
case_var.c: In function ‘main’:
case_var.c:12:5: error: case label does not reduce to an integer constant
   12 |     case line:
      |     ^~~~
```

这回出场的是 error，程序是没有编出来的。看这回报错的话，意思是 case 后面的牌子得是一个写死的数：line 是装数的格子，里头的数程序跑起来才填进去，牌子在编译的时候就得刻好，line 这样的格子就站不上去。分数线的活儿本来就是 else if 的主场，switch 就别抢了。换成 90 就没事了，跟 menu.c 里的 1、2、3 是一个道理。练完了您把 case_var.c 删掉就行。

## 什么样的题交给 switch

您把两款岔路摆在一起，分工就清楚了：像 menu.c 这样一个数对着几个固定值的题，switch 的牌子一排排摆着，对上了哪块牌子，就走哪块的路，读的人一眼就明白。像 grade.c 这样按范围分档的，条件说的是“到没到某条线”，case 的牌子是写死的数，站不了这样的岗，按范围分档就是 else if 的主场。两款的家什各有各的场地：对号的题给 switch，划线的题给 else if。

## 奇偶和正负，各判一回

两道判断题给您练手，都是读一个整数、印一行的路数。题面的输入和预期都写好了，答案是折起来的，源文件在示例目录里也存了一份。

### 奇数还是偶数

读进来的整数，您判的是它是奇数还是偶数。写下的文件照答案叫 ex1_parity.c。喂 10 的话，该看到的是 `10 是偶数。`。喂 7 的话，该看到的是 `7 是奇数。`

::: details 参考答案

答案在示例目录的 [ex1_parity.c](../../examples/03-control/10-if-else/ex1_parity.c) 里，是笔者存的一份：奇偶的分法是 % 2 的余数，余下来是 0 的是偶数，归给 else 的全是奇数。

```c
#include <stdio.h>

int main(void) {
    int n = 0;
    printf("请输入一个整数：");
    if (scanf("%d", &n) != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    if (n % 2 == 0) {
        printf("%d 是偶数。\n", n);
    } else {
        printf("%d 是奇数。\n", n);
    }
    return 0;
}
```

```terminal 编译运行 ex1_parity.c
$ gcc -std=c17 -Wall -Wextra ex1_parity.c -o ex1_parity
$ ./ex1_parity
请输入一个整数：10
10 是偶数。
$ ./ex1_parity
请输入一个整数：7
7 是奇数。
```

:::

### 正数、负数，还有 0

第二题进来的还是一个整数，您判的是正负：正的印“是正数”，负的印“是负数”，0 是哪边都不算的，招呼它的话要单独一句。写下的文件照答案叫 ex2_sign.c。输入给的是 5、-3 和 0，三回都验的话，该看到的样子在下面：

```text
5 是正数。
-3 是负数。
0 不算正数也不算负数。
```

::: details 参考答案

答案在示例目录的 [ex2_sign.c](../../examples/03-control/10-if-else/ex2_sign.c) 里，是笔者存的一份：正负的判法是一条 else if 串，n > 0 的头一道，n < 0 的第二道，剩下的情形就是 0，那句是单独印的。

```c
#include <stdio.h>

int main(void) {
    int n = 0;
    printf("请输入一个整数：");
    if (scanf("%d", &n) != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    if (n > 0) {
        printf("%d 是正数。\n", n);
    } else if (n < 0) {
        printf("%d 是负数。\n", n);
    } else {
        printf("0 不算正数也不算负数。\n");
    }
    return 0;
}
```

```terminal 编译运行 ex2_sign.c
$ gcc -std=c17 -Wall -Wextra ex2_sign.c -o ex2_sign
$ ./ex2_sign
请输入一个整数：5
5 是正数。
$ ./ex2_sign
请输入一个整数：-3
-3 是负数。
$ ./ex2_sign
请输入一个整数：0
0 不算正数也不算负数。
```

:::

grade.c 里两道范围关卡说的是同一件事，却写成了两个 if，您能不能把它并成一道？做法在[下一章讲条件写法](11-conditions.md)的地方，等到您学了那一章再回来做。并好以后您拿 200 喂它，屏幕上印出的是“成绩要在 0 到 100 之间，程序停下。”，跟着敲 echo $? 的话，问出来的是 1。
