---
title: "表达式与运算顺序"
description: "把变量放进算式，看懂括号和运算顺序，让赋值落在最后。"
chapter: 7
order: 7
tags: [operators]
difficulty: beginner
platform: host
c_standard: 17
---

# 表达式与运算顺序

[上一章](06-types.md)你亲眼看见整数相除把 0.5 扔掉了。三种类型和三个格式符你都认得了：int 收的是整数，double 收的是小数，char 收的是一个字符，%d、%f、%c 各管各的。这一章我陪你把变量放进算式，让程序替你把新的值算出来。

你把一对括号添进算式，乘除和加减的次序你也就看清了，赋值的动作落在最后，你也看得见。你会用 % 求余数，把 367 秒拆成 6 分 7 秒给你看。

## 加、减、乘、除各来一次

C 的四则运算符就摆在键盘上，加号、减号、乘号、除号各有各的键。你把它们写进 printf 的参数里，程序会替你把结果算出来。

```c
#include <stdio.h>

int main(void) {
    int a = 17;
    int b = 5;

    printf("%d + %d = %d\n", a, b, a + b);
    printf("%d - %d = %d\n", a, b, a - b);
    printf("%d * %d = %d\n", a, b, a * b);
    printf("%d / %d = %d\n", a, b, a / b);
    printf("%d %% %d = %d\n", a, b, a % b);

    return 0;
}
```

完整的代码放在 [arithmetic.c](../../examples/02-data/07-expressions/arithmetic.c) 里，你可以打开对着看。你把它编译出来，跑一遍给我看。

```bash
gcc -std=c17 -Wall -Wextra arithmetic.c -o arithmetic
./arithmetic
```

```text
17 + 5 = 22
17 - 5 = 12
17 * 5 = 85
17 / 5 = 3
17 % 5 = 2
```

前三行的结果跟你在纸上算的一样，22、12、85 你都对得上。第四行写的是 `17 / 5 = 3`，余下的 2 被扔掉了。a 和 b 都是 int 型的变量，除出来的商也只能是 int，小数点后面的那一截没有地方放。这件事你在前面见过，我在算式里又让它出现一次。等你把类型混着用的时候，它会自己冒出来找你的。

## 百分号算剩下多少

`%` 的名字是取余运算符，它算的是整数除法剩下多少。你拿 17 除以 5，得到的商是 3，余下的 2 就是 `17 % 5` 的值。程序印出的最后一行就是它。它跟 `/` 搭成了一对，一个拿走了商，一个留住了余数。`%` 的两边都必须是整数，你拿 double 去求余，gcc 会直接拦下你。

除法除不尽的时候，取余的活就来了。举个你熟悉的例子，你把 367 秒换成几分几秒来看看。

```c
#include <stdio.h>

int main(void) {
    int total = 367;
    int minutes = total / 60;
    int seconds = total % 60;

    printf("%d 秒 = %d 分 %d 秒\n", total, minutes, seconds);

    return 0;
}
```

```text
367 秒 = 6 分 7 秒
```

total 里装的是 367。`total / 60` 算出完整的 6 分钟，`total % 60` 算出剩下的 7 秒。你把两个数拼进同一行输出，367 秒就变成了 6 分 7 秒，你一分钟都没有丢。完整的代码在 [seconds.c](../../examples/02-data/07-expressions/seconds.c) 里。

## 括号让谁早算完

几个运算符挤在同一个式子里的时候，C 会按定好的顺序往下算。你从左往右读，它可不是从左往右算的。

乘号和除号其实比加号和减号早算完，碰到同一档的，程序就按从左往右的次序挨个算。你写 `2 + 3 * 4`，乘号的位置比加号靠前，程序把 3 乘 4 算出来的 12 放在手里，再拿它加上了 2，最后得到的结果是 14。

顺序不合你的心意，你就加括号。括号里的部分比括号外面任何运算符都早算完。你写成 `(2 + 3) * 4`，括号把加号圈起来算成 5 了。5 乘 4 得到的结果是 20。

```c
#include <stdio.h>

int main(void) {
    int a = 2 + 3 * 4;
    int b = (2 + 3) * 4;

    printf("2 + 3 * 4 = %d\n", a);
    printf("(2 + 3) * 4 = %d\n", b);

    return 0;
}
```

```bash
gcc -std=c17 -Wall -Wextra precedence.c -o precedence
./precedence
```

```text
2 + 3 * 4 = 14
(2 + 3) * 4 = 20
```

两行的差别只在一对括号，数字就从 14 变成了 20。你在纸上算一遍，跟屏幕上的字对得上，就说明你对顺序的理解没有跑偏。完整的代码放在 [precedence.c](../../examples/02-data/07-expressions/precedence.c) 里。

读别人写的长算式时，你按前面说的两条去拆就够用了。括号里的内容在括号那一层算完，乘除的活排在加减前面，剩下的从左往右走。拆不清的时候，你自己添一对括号再读，意思就清楚多了。

## int 和 double 混在一起

你把 int 和 double 放进同一个算式，结果会往 double 那边靠。C 把 int 悄悄转成了 double，按浮点数的做法算完，交出来的结果也是 double。你用 7 除以 2 得 3，用 7 除以 2.0 就得了 3.5，差别全看除号右边的数是 int 还是 double。

```c
#include <stdio.h>

int main(void) {
    int count = 3;
    double price = 2.5;
    double total = count * price;

    printf("%d 个，每个 %.1f 元，一共 %.1f 元\n", count, price, total);
    printf("7 / 2 = %d\n", 7 / 2);
    printf("7 / 2.0 = %.1f\n", 7 / 2.0);

    return 0;
}
```

```text
3 个，每个 2.5 元，一共 7.5 元
7 / 2 = 3
7 / 2.0 = 3.5
```

第一行里 count 是 int 型的，price 是 double 型的，乘出来的 total 落在 double 上，小数点后面那 5 毛留住了。你要是把 total 写成 int，7.5 就被截成了 7，钱就少收了 5 毛。double 用的格式符是 %f 或者 %.1f，int 用的是 %d，这件事你前面练过了。完整的代码在 [mixed.c](../../examples/02-data/07-expressions/mixed.c) 里。

## 赋值是最后一步

你写 `total = price * count`，等号问的不是左右两边相不相等，它说的是把右边的值存进左边。程序把右边整个算完了，才轮到左边的 total。

```c
#include <stdio.h>

int main(void) {
    int price = 6;
    int count = 4;
    int total = price * count;

    printf("total = %d\n", total);

    total = total + price;
    printf("加一份以后 total = %d\n", total);

    return 0;
}
```

```text
total = 24
加一份以后 total = 30
```

你读到 `total = total + price` 这一段会觉得像在绕圈，其实很直白。程序拿 total 里的 24，加上 price 的 6，得到的结果是 30，然后把 30 写回了 total。右边用的是旧值，左边装的是新值。你在草稿纸上写 `x = x + 1` 讲的也是同一个道理，等号右边算的是此刻的 x，等右边算完了，x 才换成了新数。完整的代码在 [assign.c](../../examples/02-data/07-expressions/assign.c) 里。

## 该你自己敲数了

这一章的数都是我在代码里写死的，367、17、2.5 就摆在你眼前，跑几次得到的都是同一个答案。你在 [assign.c](../../examples/02-data/07-expressions/assign.c) 里把 price 的 6 换成 9，count 的 4 换成 7，重新编出来的 total 就跟着变了。

改之前你拿纸算一遍，看程序算出来的数对不对。

下一章我们让程序开口问你要数。你在键盘上敲进去，scanf 把敲进来的字读进变量，同一个算式就能算不同的东西。
