---
title: "输入不对就停下"
description: "接住 scanf 的返回值，看清读失败时变量里剩下什么，还有被下一个 %c 读走的回车。"
chapter: 9
order: 9
tags: [io]
difficulty: beginner
platform: host
c_standard: 17
---

# 输入不对就停下

你已经会用 scanf 读一个整数和一个小数，也知道 `&` 后面跟的是变量在内存里的地址。你在[上一章](08-scanf.md)把 q 敲进去的时候，n 还是原来的 0，程序照样跑到了结尾，你只知道结果不对，你说不出它到底读到了什么。这一章我让你把 scanf 的返回值接住，它会把读到的项数摆出来的。

我陪你把输入读坏的样子看清楚。scanf 交回的那个数，这一章你也接得住了，输入失败了该怎么办，你也有了数。

## scanf 会报给你读到了几项

你每调用一次 scanf，拿到的都是一个整数。它交回的数，是你交给它的项里真正读成功的项数。你写 `scanf("%d", &number)`，你只让它读一项，读到了它就交回 1，匹配不上的时候它交回 0。读到输入结尾（终端里按 Ctrl+D）的时候，它交回的是 EOF，常见的值是 -1。

平时的代码里你根本没接住它。你把返回值接进一个 int，然后用 printf 把它打出来了。它交回的数就摆在你眼前了。

```c
#include <stdio.h>

int main(void) {
    int number = 42;
    int count = 0;

    printf("请输入一个整数：\n");
    count = scanf("%d", &number);
    printf("scanf 的返回值：%d\n", count);
    printf("number 的值：%d\n", number);
    return 0;
}
```

文件就是仓库里的 [check_return.c](../../examples/02-data/09-check-input/check_return.c)。你把它编译出来，运行的时候在提示后面敲一个 7，你再按下回车。

```bash
gcc -std=c17 -Wall -Wextra check_return.c -o check_return
./check_return
```

```text
请输入一个整数：
7
scanf 的返回值：1
number 的值：7
```

第二行的 7 是你敲进去的，后面跟了一个回车。终端把你的按键回显在屏幕上，这一行不是程序印的，程序自己印的是那句提示和最后两行。

返回值成了 1，说明你读到了要的那一项。number 里装着你敲的 7，两件事就对上了。

你换成 abc，同一个程序你再跑一次。

```text
请输入一个整数：
abc
scanf 的返回值：0
number 的值：42
```

返回值成了 0，你看到一项都没读到。你再看 number，它连原来的 42 都没有动。scanf 读不到东西的时候不会碰变量，它只在真读到数的时候才往里写。你别指望它替你清空旧值。

## 读两个数，返回 1 也是失败

你给了 scanf 两个变量，它交回的还是一个数。它卡在了哪一项，你从返回值就能看出来，返回值报的就是它停下的位置。

```c
#include <stdio.h>

int main(void) {
    int left = 0;
    int right = 0;
    int count = 0;

    printf("请输入两个整数：\n");
    count = scanf("%d %d", &left, &right);
    printf("scanf 的返回值：%d\n", count);
    printf("left 的值：%d，right 的值：%d\n", left, right);
    return 0;
}
```

文件就是仓库里的 [two_numbers.c](../../examples/02-data/09-check-input/two_numbers.c)。你把它编译出来，拿 `7 12` 跑了一次，另外两次输入也各跑了一次。

```text
请输入两个整数：
7 12
scanf 的返回值：2
left 的值：7，right 的值：12
```

```text
请输入两个整数：
7 a
scanf 的返回值：1
left 的值：7，right 的值：0
```

```text
请输入两个整数：
a 12
scanf 的返回值：0
left 的值：0，right 的值：0
```

你看返回值是 1 的那一次，left 拿到了 7，right 的值还是 0。返回值是 0 的那一次，两个变量都停在声明时的值上。

返回 1 不代表读对了，它只说明第一个数读进去了，第二个数留在了输入里。你以为两个数都在手上，其实手上只有一个。

留在输入里的 a 不会自己走开，你后面再读整数的时候，它还是会失败的。返回值是 scanf 唯一能告诉你出没出错的东西，你不接住它，程序就带着一个没读进来的数往下算。

## 回车也会被下一个 %c 读走

你按下回车以后，`scanf("%d")` 读完数字就停手了，换行却留在了输入里。你后面那个 `scanf("%c")` 一上来就把它读走了。

```c
#include <stdio.h>

int main(void) {
    int number = 0;
    int count = 0;
    char next = '?';

    printf("请输入一个整数：\n");
    count = scanf("%d", &number);
    printf("number 的值：%d，返回值：%d\n", number, count);

    count = scanf("%c", &next);
    printf("next 的字符编码：%d，返回值：%d\n", next, count);
    printf("next 的样子：[%c]\n", next);
    return 0;
}
```

文件就是仓库里的 [leftover_newline.c](../../examples/02-data/09-check-input/leftover_newline.c)。你还是敲一个 7，再按了回车。

```text
请输入一个整数：
7
number 的值：7，返回值：1
next 的字符编码：10，返回值：1
next 的样子：[
]
```

next 的编码是 10，而 10 就是换行的编码。你以为 %c 会停下来等你敲一个新字符，它其实没有等，它把上一行剩下的回车读走了。括号里那一行是空的，因为印出来的字符正是换行。

输入里读过的地方不会自己清空。回车就留在了输入里，下一个 %c 一上来就把它拿走了。你在 %c 前面加一个空格，也就是把它写成了 `scanf(" %c", &next)`，空格的意思是跳过前面的空白再找字符。我改过这一行，同样敲了 7 再回车，又敲了一个 x，读到的编码是 120，括号里就出现了一个 x。

以后读到莫名其妙的字符，你往回看一眼上一个 scanf，是不是留了个回车。

## 让程序停下来的那一步

你现在能看见返回值，也能说清 0 和 1 各是什么样的。可你还没法让程序在返回值是 0 的时候换条路走。返回值装在了 count 里，程序接着往下算了，用的还是没被覆盖的旧数。

这一章你走到这里，读坏的几种输入你都见过了。你敲过 abc，你也敲过 `7 a`，你还让回车留在了输入里。

要让程序按条件走不同的路，你得用 if。下一章我们让程序分岔：读到了它走一条路，读不到的时候它走另一条。你就能让程序在读到 0 的时候停下来，不拿没读到的数去算。
