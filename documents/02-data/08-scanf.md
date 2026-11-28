---
title: "把数据读进来"
description: "用 scanf 从终端读一个整数和一个小数，看清敲进去的数是怎么进到变量里的。"
chapter: 8
order: 8
tags: [io]
difficulty: beginner
platform: host
c_standard: 17
---

# 把数据读进来

你在[上一章](07-expressions.md)跑过 17 / 5 这样的算式，写死的数跑多少次都是同一个答案。`%d`、`%f`、`%c` 你都用过，算术和取余也练过了。这一章我让程序停下来，等你从键盘敲一个数进去。你敲一个 42，手上就多了一个从键盘读进来的数，程序再把它原样印回给你。

## 让程序停下来等你

你在工作目录里新建 read_int.c，把下面这几行的内容写进去。仓库里我也放了一份 [read_int.c](../../examples/02-data/08-scanf/read_int.c)，你想对照就翻开看。

```c
#include <stdio.h>

int main(void) {
    int n = 0;

    printf("请输入一个整数：\n");
    scanf("%d", &n);
    printf("你输入的是 %d\n", n);
    return 0;
}
```

printf 你熟，scanf 是这一章新出现的函数，它的头一个参数也是格式符。`%d` 管的是读一个整数。printf 里你写 `n` 就够了，scanf 里要的是 `&n`。

## & 给的是变量的地址

scanf 要把它读到的数写进 n 里，你就得把 n 的地址交给它。`&n` 给的是 `n` 的地址，scanf 拿着地址，就找得到 `n` 了，把读到的数放进去。

你交给它地址，它写的就是 n 那块地方，别处的值它不碰。

后面讲到地址的时候，你会看到它还能怎么用，你在这里照着写就行，写的时候别把 `&` 漏掉。漏了它，gcc 会给你一条警告，你编出来的程序跑起来就崩。

## 敲完数字，按回车

你把它编译出来，跑一遍给我看。

```bash
gcc -std=c17 -Wall -Wextra read_int.c -o read_int
```

你在终端里跑一次，看到的对话就是这样的。

```bash
./read_int
```

```text
请输入一个整数：
42
你输入的是 42
```

头一行的提示语和末一行的结果都是程序印的，中间写的 42 是你敲的。提示语末尾的 `\n` 会把光标挪到下一行，你就在新的一行敲数字。你敲字的时候，屏幕上的字符是终端回显的，程序这时候还没拿到你敲的数。你按下回车，终端才会把这一行交给你写的程序，scanf 从这一行里读出了整数，存进了 n。你敲的回车没到，scanf 就一直等着你的输入。

## 整数和小数要配不同的格式符

读小数的时候，格式符就得换一个了。下面几行的内容，你写进 [read_double.c](../../examples/02-data/08-scanf/read_double.c) 里。

```c
#include <stdio.h>

int main(void) {
    double price = 0.0;

    printf("一件东西多少钱：\n");
    scanf("%lf", &price);
    printf("它的价格是 %.2f 元\n", price);
    return 0;
}
```

```bash
gcc -std=c17 -Wall -Wextra read_double.c -o read_double
```

```bash
./read_double
```

```text
一件东西多少钱：
3.5
它的价格是 3.50 元
```

你敲 3.5，程序印回来的是 3.50。scanf 里写的 `%lf` 配的是 `double`，printf 里写的 `%.2f` 管的是小数位。你在[第 6 章](06-types.md)印 double 用的是 `%f`，到了 scanf 里读 double，就得把 l 加上去了。`%.2f` 只改了印出来的样子，变量里存的还是 3.5。

你回到 read_int.c，把里面的 `%d` 改成 `%lf` 再编一次，gcc 会警告你，说 `%lf` 要的是 `double` 的地址，你给的却是 `int` 的地址。gcc 报的只是警告，你的程序照样编得出来。你跑起来，它会往只装 4 个字节的 int 里写 8 个字节。写到变量外面属于未定义的行为，具体坏在哪儿是没有保证的。

## 读两个数，加起来

做加法的时候，你要读两个数。你把 [add_two.c](../../examples/02-data/08-scanf/add_two.c) 建起来，里面连着调用了两次 scanf。

```c
#include <stdio.h>

int main(void) {
    int a = 0;
    int b = 0;

    printf("请给我两个整数，一行一个：\n");
    scanf("%d", &a);
    scanf("%d", &b);
    printf("%d + %d = %d\n", a, b, a + b);
    return 0;
}
```

```bash
gcc -std=c17 -Wall -Wextra add_two.c -o add_two
```

```bash
./add_two
```

```text
请给我两个整数，一行一个：
7
5
7 + 5 = 12
```

你敲 7 按回车，第一个 scanf 就读到了 7，把它存进了 a。你再敲 5 按回车，第二个 scanf 读到了 5，存进了 b。两次之间的回车还留在输入里。scanf 读的时候会跳过空白，接着读你的数字。你把 7 和 5 敲在同一行也行，你在两个数中间空一格，结果是一样的。printf 里写了三个 `%d`，后面你就得跟 a、b、a + b 三个值。

## 读不到数的时候，变量不会变

`int n = 0` 里的 0 不是白写的。你跑的还是 read_int，这回你敲一个字母 q 再回车。

```bash
./read_int
```

```text
请输入一个整数：
q
你输入的是 0
```

scanf 读不出整数的时候，它就不会动 n 了，n 还是原来的 0。你编出来的程序照样跑到了结尾，变量也不会被改成来路不明的数。

## 读入用的格式符和地址

你现在能让程序停下来等键盘了。`scanf` 的格式符跟变量类型对上，`%d` 配的是 `int`，`%lf` 配的是 `double`，变量前面别忘了 `&`。你敲完数字还得按下回车，scanf 这才开始读你敲的那一行。

你在[下一章](09-check-input.md)把 scanf 交回来的数接住，看它读失败的时候交回的是几，n 里剩下的又是什么。
