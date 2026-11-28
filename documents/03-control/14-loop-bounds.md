---
title: "循环的边界"
description: "看清循环多跑一次和少跑一次的差别，会用 break 和 continue，也知道死循环怎么停下来。"
chapter: 14
order: 14
tags: [control-flow]
difficulty: beginner
platform: host
c_standard: 17
---

# 循环的边界

[上一章](13-for.md)结尾我留了几句话：条件里的等号带不带，break 是怎么跳出去的，continue 又跳过了什么。while 和 for 你都会写了，你知道循环得有一个能变假的条件。这一章我陪你把边界看清。你在条件里少写一个等号，屏幕上就会少了一行。你多写一个，它就多冒出了一行。break 和 continue 的用法，循环卡住时该按的键，你到章尾都清楚。

你编译时还是用 gcc，`-std=c17` 和 `-Wall -Wextra` 两个选项你都要加上。

## 边界上的数算在里面还是外面

你拿同一个起点写两段循环，只改条件里的一个符号。下面这段的条件是 `i < 5`。

```c
#include <stdio.h>

int main(void) {
    for (int i = 1; i < 5; i++) {
        printf("%d\n", i);
    }

    return 0;
}
```

完整的文件在 [lt_five.c](../../examples/03-control/14-loop-bounds/lt_five.c) 里，你编译出来跑一次。

```bash
gcc -std=c17 -Wall -Wextra lt_five.c -o lt_five
./lt_five
```

```text
1
2
3
4
```

你把 `<` 换成 `<=`，别的字都不动，你把它存成 le_five.c。

```c
#include <stdio.h>

int main(void) {
    for (int i = 1; i <= 5; i++) {
        printf("%d\n", i);
    }

    return 0;
}
```

完整的文件也在 [le_five.c](../../examples/03-control/14-loop-bounds/le_five.c) 里，你编译运行的方式跟上面一样，你把文件名换掉就行。

```bash
gcc -std=c17 -Wall -Wextra le_five.c -o le_five
./le_five
```

```text
1
2
3
4
5
```

两段程序的起点都是 1。你跑 `< 5` 那段的时候，屏幕上出来了 4 个数。你换到 `<= 5` 那段，看到了 5 个数。差出来的那一次就是边界上的 5，`5 < 5` 是一个不成立的条件，它被拦在了循环外面，`5 <= 5` 成立的时候，它就可以进来了。你要数到 5，你就在条件里写 `<= 5`。你要正好跑 5 次，而起点是 0，那你就写 `< 5`。

## 从 0 起数，数到第 5 次就停

数次数的时候，我把计数器从 0 起。0 是它还没数过任何一次时的值，也是每一轮往上加的起点。

```c
#include <stdio.h>

int main(void) {
    int count = 0;

    while (count < 5) {
        count = count + 1;
        printf("第 %d 次\n", count);
    }

    printf("循环停了，count 是 %d\n", count);
    return 0;
}
```

完整的文件在 [count_five.c](../../examples/03-control/14-loop-bounds/count_five.c) 里，你跑一遍。

```bash
gcc -std=c17 -Wall -Wextra count_five.c -o count_five
./count_five
```

```text
第 1 次
第 2 次
第 3 次
第 4 次
第 5 次
循环停了，count 是 5
```

count 的起手值是 0，你每一轮进来都把它加 1，你再打印“第几次”。第 5 轮进来的时候，count 从 4 变成了 5，屏幕上印出了“第 5 次”。等到你回到条件，`5 < 5` 已经不成立了，循环就停了，count 也留在了 5。

你要是写成 `count <= 5`，你的循环就会多跑一轮，你会在屏幕上多看到一行“第 6 次”。从 0 起数的时候，条件里的 5 管的是跑几轮。

## break 是整个循环一起退出

有些时候你等不到条件变假，循环里面已经告诉你不用再转了。break 就是那一刻用的。

```c
#include <stdio.h>

int main(void) {
    int number = 0;

    for (number = 1; number <= 10; number++) {
        if (number == 5) {
            printf("碰到 5，整个循环结束\n");
            break;
        }
        printf("数到 %d\n", number);
    }

    printf("退出时 number 是 %d\n", number);
    return 0;
}
```

完整的文件在 [break_at_five.c](../../examples/03-control/14-loop-bounds/break_at_five.c) 里，你编译出来跑一遍。

```bash
gcc -std=c17 -Wall -Wextra break_at_five.c -o break_at_five
./break_at_five
```

```text
数到 1
数到 2
数到 3
数到 4
碰到 5，整个循环结束
退出时 number 是 5
```

你在外面声明 number，循环结束以后你还印得到它。它的起点是 1，你让它每轮往上走，每轮进来的时候，你问一句它是不是 5。到 5 的时候，程序印出了那句话，break 把整个循环丢下了，这一轮剩下的 `printf` 也不再跑，程序直接跳到了循环外面。退出时 number 停在了 5。要是少了 break，你的循环会走到 10，你在屏幕上会多看到六行“数到”。这里说的退出，只是退出它所在的那一层循环。你外面还套着一层的话，外面那层的循环还在转。

## continue 只跳过这一轮

你可以把 continue 看成比 break 轻的一支。它只把这一轮剩下的部分跳过去，回到了循环开头，条件重新判了一次，下一轮你照常进来。

```c
#include <stdio.h>

int main(void) {
    for (int i = 1; i <= 9; i++) {
        if (i % 2 == 0) {
            continue;
        }
        printf("%d\n", i);
    }

    return 0;
}
```

完整的文件在 [skip_even.c](../../examples/03-control/14-loop-bounds/skip_even.c) 里，你跑一次。

```bash
gcc -std=c17 -Wall -Wextra skip_even.c -o skip_even
./skip_even
```

```text
1
3
5
7
9
```

i 是偶数的时候，continue 把这一轮的 `printf` 跳过去了，i 是奇数的时候，你的 `printf` 就照常印。for 的 `i++` 写在循环头里，所以 continue 跳回去以后它照样执行，i 就不会在偶数上卡住了。你把 continue 换成 break，循环印出 1 就整个停了。

你在 while 里用 continue，你就得多留一份心。你的 `number++` 要是写在 continue 后面，这一轮跳过去的时候它也被跳过了，你的 number 从头到尾都没有变，条件就永远成立了。你把步进写到 continue 前面，或者你改用 for，你就不用操心了。

## 死循环长什么样，怎么停下来

你写的循环停不下来，最常见的原因是循环体里没有东西能让条件变成假。

下面那段程序把条件写成了 1，你直接写 `while (1)`。1 永远是真的，你也没有在循环体里放 break，它就没有出口了。

```c
#include <stdio.h>

int main(void) {
    int count = 0;

    while (1) {
        count = count + 1;
        printf("转了 %d 圈，还没停\n", count);
    }

    return 0;
}
```

完整的文件在 [forever.c](../../examples/03-control/14-loop-bounds/forever.c) 里，你编译出来，你用 timeout 管住它再跑。

```bash
gcc -std=c17 -Wall -Wextra forever.c -o forever
timeout 2 ./forever | head -n 5
```

```text
转了 1 圈，还没停
转了 2 圈，还没停
转了 3 圈，还没停
转了 4 圈，还没停
转了 5 圈，还没停
```

`|` 把前一个程序的输出接到后一个程序的输入，head 拿到的就是 forever 印出来的那几行。你看到的只有开头五行，`head` 读够五行就把管道关掉了。你去掉 `| head -n 5`，你就直接跑 `timeout 2 ./forever`，这两秒里你的屏幕会一直往下滚，两秒的时间一到，timeout 就把它杀掉了，提示符才回到了你面前。

`timeout` 到点杀掉程序的时候，它交回的退出码是 124。你自己敲一遍看。

```bash
timeout 2 ./forever > /dev/null
echo $?
```

```text
124
```

124 是 timeout 报给你的，意思是它到点把程序停了。你看到 125，说明 timeout 自己出错了。你看到 127，那是命令没有找到的退出码，别的数可能是程序自己退出留下的。

你在终端里不带 timeout 跑，等屏幕滚起来了，你按下 Ctrl+C。终端会把你按的键回显成 `^C`，程序立刻停了下来，光标回到了新的一行，提示符也重新出现了。

你的死循环在终端里有几个样子：提示符半天没有回来，屏幕一直往外冒同样的行，程序也不等你敲字。你看到这些，你就回到代码里找循环，你问自己两句：条件里的变量有没有被改过，循环里有没有 break 能让你出去。

## 读到一个 0 就收工

把 break 放回一个真用得上的地方。你不知道对方要输入几个数，你们约好输入 0 表示结束。

```c
#include <stdio.h>

int main(void) {
    int count = 0;
    int sum = 0;
    int value = 0;

    printf("输入几个整数，最后输入 0 结束：\n");
    while (scanf("%d", &value) == 1) {
        if (value == 0) {
            break;
        }
        count = count + 1;
        sum = sum + value;
    }

    printf("你一共读了 %d 个数，加起来是 %d\n", count, sum);
    return 0;
}
```

完整的文件在 [sum_until_zero.c](../../examples/03-control/14-loop-bounds/sum_until_zero.c) 里，你编译出来，你敲 7、-2、10，最后你再敲一个 0。

```bash
gcc -std=c17 -Wall -Wextra sum_until_zero.c -o sum_until_zero
./sum_until_zero
```

```text
输入几个整数，最后输入 0 结束：
7
-2
10
0
你一共读了 3 个数，加起来是 15
```

中间四行是你敲的，终端把它们回显在了屏幕上。while 的条件是 `scanf("%d", &value) == 1`，你真读到一个整数的时候，它才进得了循环体。进来以后你问一句 value 是不是 0，碰到 0 你就 break，所以 0 没有算进统计里。不是 0 的时候，count 就加了 1，sum 就加上了 value。程序读到 0 就退出了循环，屏幕上报出了 3 个数，加起来得到了 15。

这一章你摸清了循环的边界：`<` 和 `<=` 差的是一个等号，差的是整整一轮。break 一喊就走了，continue 只让你跳过这一轮。停不下来的循环，你可以用 Ctrl+C 救自己，也可以在写的时候给它留一个出口。

你回头看看这几段程序，打印、累加、判断的步骤在每一段里都差不多。[下一章](../04-functions/15-why-functions.md)我们把反复出现的代码收进函数，给它起了个名字，用的时候喊一声。
