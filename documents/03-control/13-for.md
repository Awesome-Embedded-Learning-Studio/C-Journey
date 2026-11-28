---
title: "计数循环"
description: "把 while 计数循环改写成 for，看清括号里三段各在哪一步跑，再用两种步进和一个嵌套循环把它用熟。"
chapter: 13
order: 13
tags: [control-flow]
difficulty: beginner
platform: host
c_standard: 17
---

# 计数循环

你已经会用 while 让程序重复干活了，也知道循环里得有一个会变的东西，它把条件推向不成立的那一边，循环也就停了。上一章数到 5 的那个循环，计数器拿的就是一个整数，你每印一次就给它加 1，它加到 6 就不满足 `number <= 5` 了。

这一章我把循环里散着的三样东西摆到明面上：你要定的是计数器从哪开始，每轮你要判断什么，每轮结尾你改什么。你把上一章那个数到 5 的 while 摆进 for 的括号，两段印出来的数一模一样。

## 同一个计数循环，换一种写法

[上一章](12-while.md)的写法我贴在下面，你对着看。

```c
#include <stdio.h>

int main(void) {
    int number = 1;

    while (number <= 5) {
        printf("number 是 %d\n", number);
        number = number + 1;
    }

    return 0;
}
```

文件就是仓库里的 [count_while.c](../../examples/03-control/13-for/count_while.c)。上一章的循环后面还印了一句 `number 是 6`，我把上一章的 count_up.c 去掉最后一行 printf，另存成了 count_while.c。循环要管的三处你都得自己看着：计数器是在循环外面声明的，while 括号里写的是条件，`number = number + 1` 却埋进了循环体的最后一行。三处各写各的，你改了一处，另外两处你都得回头看一遍。

你把三样东西塞进 for 的括号里，隔开它们的是两个分号，改动后的代码如下。

```c
#include <stdio.h>

int main(void) {
    for (int number = 1; number <= 5; number++) {
        printf("number 是 %d\n", number);
    }

    return 0;
}
```

文件就是仓库里的 [count_for.c](../../examples/03-control/13-for/count_for.c)，你把它跟我上面贴出来的代码并排看，循环体里的加法少了一行。我编了两份，都跑了一遍。

```bash
gcc -std=c17 -Wall -Wextra count_while.c -o count_while
./count_while
```

```text
number 是 1
number 是 2
number 是 3
number 是 4
number 是 5
```

```bash
gcc -std=c17 -Wall -Wextra count_for.c -o count_for
./count_for
```

```text
number 是 1
number 是 2
number 是 3
number 是 4
number 是 5
```

两段印出来的东西一模一样，你数一遍行数也是五。

## 括号里的三段各管什么

两个分号把 for 的括号切成三段，你要看清每一段在循环的哪个位置才跑一次。

第一个分号前面的那段是声明和初始化，计数器就是在这里有了名字，起始值你给的是 1。

每轮开头你都要算一次条件。算出来的结果是真的，你就让程序进循环体印一行。算出来的结果是假的，循环当场就收工了，你走到 `return 0` 那一行。

第二个分号后面跟的是 `number++`，它跑在每轮循环体的末尾，你每次看到 number 变大，就是它做的。`number++` 是 `number = number + 1` 的简写，C 里数数都这么写，while 版本里埋着的那句加法，就搬到了这里。

你把这三段连成一句话念：从 1 开始，每轮你要看它有没有超过 5，每轮结尾你给它加 1。while 把它们散在了三处，for 把它们排成了一行，而这一行的顺序就是执行的顺序。

计数器的名字随你挑，C 里习惯用的名字是 i，我这一章沿用上一章的 number。

## 步进可以加二，也可以减一

结尾的位置不一定是 `number++`，你写的是普通表达式。算完的结果就扔掉了，留在身上的只有它对计数器做的改动。

你想隔着数，就把结尾写成 `number += 2` 的样子，条件那一段你也跟着改成 9。

```c
#include <stdio.h>

int main(void) {
    for (int number = 1; number <= 9; number += 2) {
        printf("number 是 %d\n", number);
    }

    return 0;
}
```

文件就是仓库里的 [step_by_two.c](../../examples/03-control/13-for/step_by_two.c)，你编译运行一遍。

```bash
gcc -std=c17 -Wall -Wextra step_by_two.c -o step_by_two
./step_by_two
```

```text
number 是 1
number 是 3
number 是 5
number 是 7
number 是 9
```

倒着数的时候，你把结尾写成 `number--`，条件你换成 `number >= 1`，起始值你挪到 5。

```c
#include <stdio.h>

int main(void) {
    for (int number = 5; number >= 1; number--) {
        printf("number 是 %d\n", number);
    }

    return 0;
}
```

文件就是仓库里的 [step_down.c](../../examples/03-control/13-for/step_down.c)，你也编一次，跑出来的数会往回走。

```bash
gcc -std=c17 -Wall -Wextra step_down.c -o step_down
./step_down
```

```text
number 是 5
number 是 4
number 是 3
number 是 2
number 是 1
```

条件的方向得跟着步进走。加二的例子问的是还在 9 以内，减一的例子问的是还没低过 1，你把方向写反，循环的走向也就反了。

## 把 1 加到 100

循环除了印还能替你攒东西。我声明一个 sum 并归零，每轮的 number 就加到它身上。

```c
#include <stdio.h>

int main(void) {
    int sum = 0;

    for (int number = 1; number <= 100; number++) {
        sum = sum + number;
    }

    printf("1 加到 100 的和：%d\n", sum);
    return 0;
}
```

文件就是仓库里的 [sum_100.c](../../examples/03-control/13-for/sum_100.c)，你编出来跑一遍。

```bash
gcc -std=c17 -Wall -Wextra sum_100.c -o sum_100
./sum_100
```

```text
1 加到 100 的和：5050
```

头一轮 sum 就从 0 变成了 1，第二轮它变成了 3，轮到 number 是 100 的那一次，sum 加上 100 的时候，得到的正好是 5050。你把 sum 声明在循环外面，它的值才带得出循环。

## 循环里再放一个循环

你看外层的 row 走一步，内层的 col 得把自己那一圈走完，才轮到外层的 row 走下一步。

```c
#include <stdio.h>

int main(void) {
    for (int row = 1; row <= 5; row++) {
        for (int col = 1; col <= 5; col++) {
            printf("%4d", row * col);
        }
        printf("\n");
    }

    return 0;
}
```

文件就是仓库里的 [multiply_table.c](../../examples/03-control/13-for/multiply_table.c)，你编译运行一遍。

```bash
gcc -std=c17 -Wall -Wextra multiply_table.c -o multiply_table
./multiply_table
```

```text
   1   2   3   4   5
   2   4   6   8  10
   3   6   9  12  15
   4   8  12  16  20
   5  10  15  20  25
```

每个格子里装的是行号乘列号，`%4d` 让每个数占了四格，所以它们是靠右对齐的。列看起来是齐的，靠的就是宽度。你把 4 去掉再跑一次，你就能看出宽度为什么要留。

内层 for 的 `int col = 1` 每进一次就重来一遍，你看到的每一行里，列都是从 1 数起的。外层的 row 是在它自己那一轮开头才变的。

## 三段都能省，省掉条件就停不下来

for 括号里的三段都可以空着，你写 `for (;;)`，编译器也是认的。

你把中间那段空着，条件就永远是成立的，循环也就没有收工的时候了。程序会一遍一遍地跑下去，你只能按 Ctrl C 把它掐掉。写计数循环的时候，条件那一段你得留着。

你把第一段或者第三段省掉，后果就没这么重。计数器你可以声明在循环外面，结尾的 `number++` 挪进循环体，写出来的东西跟 while 版本几乎一样。for 允许你这么写，只是三样东西又散回去了。

## 数到第几个才算对

我给上面几例挑的边界都落得刚好。1 到 5 的边界在 5 那一头，1 到 100 的边界在 100 那一头。

真写程序的时候，你会碰上多印一次、少印一次，还有循环跑到一半就该收工的情况。

[下一章](14-loop-bounds.md)我们看几件事：条件里的等号该不该带，break 是怎么跳出去的，continue 又跳过了什么。你带上这一章的 for，你接着改。
