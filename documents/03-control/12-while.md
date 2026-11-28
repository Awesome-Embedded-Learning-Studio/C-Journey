---
title: "重复做同一件事"
description: "用 while 让一段代码重跑，看清进循环的条件、循环体，还有条件在什么时候变成假。"
chapter: 12
order: 12
tags: [control-flow]
difficulty: beginner
platform: host
c_standard: 17
---

# 重复做同一件事

[上一章](11-conditions.md)你把条件写准了，六个比较运算符、`&&`、`||`、`!` 都在你手里。可那些代码你写一段，它就只走了一遍。这一章我把条件放进 while 后面的括号里，你让程序照着条件一遍一遍地跑。你写完这一段循环，自己就能写下一段了，你知道它凭什么进去，也知道它什么时候停下，让它跑几遍由你说了算。

我用的编译命令跟前几章一样，还是原来的 `gcc -std=c17 -Wall -Wextra 源文件 -o 程序名`。

## 手写五遍太笨了

要办的事很简单：把 1 到 5 加起来，印出它们的和。你不费脑子也能写，我一行加一个数，五行就写完了。

```c
#include <stdio.h>

int main(void) {
    int sum = 0;

    sum = sum + 1;
    sum = sum + 2;
    sum = sum + 3;
    sum = sum + 4;
    sum = sum + 5;

    printf("1 加到 5 是 %d\n", sum);
    return 0;
}
```

文件就是仓库里的 [add_five.c](../../examples/03-control/12-while/add_five.c)。你编译出来跑一遍。

```bash
gcc -std=c17 -Wall -Wextra add_five.c -o add_five
./add_five
```

```text
1 加到 5 是 15
```

它算对了，算出来的结果是 15。可你看这五行，只有加进去的数在换，别的字一个都没有动。你想把 1 加到 100，写成这样你就得写一百行，改天你想改成加到 200，你就得再补一百行。中间你要是漏掉一行，程序还是照样跑完了，算出来的结果就悄悄少了一块，你也看不出来。

## 让 while 替你把这段跑五遍

你换一种写法，加法你只写一遍，剩下的交给程序。

```c
#include <stdio.h>

int main(void) {
    int sum = 0;
    int number = 1;

    while (number <= 5) {
        sum = sum + number;
        number = number + 1;
    }

    printf("1 加到 5 是 %d\n", sum);
    return 0;
}
```

文件就是仓库里的 [add_while.c](../../examples/03-control/12-while/add_while.c)。你编译运行，跑出来的结果跟手写的结果一样。

```bash
gcc -std=c17 -Wall -Wextra add_while.c -o add_while
./add_while
```

```text
1 加到 5 是 15
```

while 后面跟着的三样东西，你得分开了看。

进循环的条件写在 while 后面那对括号里，写的就是 `number <= 5`。每一轮开头你都得让程序算一次，看看算出来的是真还是假。算出来是真的，它就进了花括号，算出来是假的，它就跳过了整段，接着往下面走了。

循环体是花括号里的两行。你每进来一次，它就把两件事做了一遍：把 number 加进了 sum，再给 number 加了 1。

条件自己不会变成假的，你得在循环体里把 number 往上推。你写的 `number = number + 1` 干的就是这件事：number 起步的时候是 1，它每绕一轮就涨了 1，涨到 6 的时候，`6 <= 5` 就算出来是假了，循环体也进不去了，程序接着往下走了。

## 看着计数器自己往上走

光看印出来的结果，你分不清它到底绕了几圈。我让循环体每轮都印一句，把 number 的值摆出来。

```c
#include <stdio.h>

int main(void) {
    int number = 1;

    while (number <= 5) {
        printf("number 是 %d\n", number);
        number = number + 1;
    }

    printf("循环结束，number 是 %d\n", number);
    return 0;
}
```

文件就是仓库里的 [count_up.c](../../examples/03-control/12-while/count_up.c)。你编译运行一遍。

```bash
gcc -std=c17 -Wall -Wextra count_up.c -o count_up
./count_up
```

```text
number 是 1
number 是 2
number 是 3
number 是 4
number 是 5
循环结束，number 是 6
```

印出来的数字一行一行往上走，number 每绕一圈就涨了 1。最后印出来的那句不在循环里，它是循环结束以后才执行的，那会儿 number 已经是 6 了。6 就是让 `6 <= 5` 变成假的数，条件失效的样子，你在这一行字里看得见。

## 忘了加一，它就停不下来

我把 `number = number + 1` 那一行删了，别的地方一个字没动。

```c
#include <stdio.h>

int main(void) {
    int number = 1;

    while (number <= 5) {
        printf("number 是 %d\n", number);
    }

    return 0;
}
```

文件就是仓库里的 [stuck.c](../../examples/03-control/12-while/stuck.c)。你不能直接跑它，你的终端会被同一行字刷满，你得按 Ctrl+C 才能收场。我拿 timeout 替你在两秒后按那一下。

```bash
gcc -std=c17 -Wall -Wextra stuck.c -o stuck
timeout 2 ./stuck | head -n 3
```

```text
number 是 1
number 是 1
number 是 1
```

`|` 把前一个程序的输出接到后一个程序的输入，head 拿到的就是 stuck 印出来的那几行。它只接走了前三行，所以你看得见它的开头。你把 head 那段去掉，你的屏幕上就一直滚那一行，它停不下来了，因为 number 的值永远是 1，`1 <= 5` 永远是真的。

你让它跑满两秒，timeout 就把它杀掉了，报出来的退出码是 124。你自己按 Ctrl+C，效果是一样的，只是那一下由你来按。

```bash
timeout 2 ./stuck > /dev/null
echo $?
```

```text
124
```

写循环的时候，你得自己回答一句：是谁把条件往假的方向推？你答不上来，这段代码就停不下来了。C 语言不替你数圈数，`-Wall -Wextra` 编译它的时候一声不吭。

## 数到几，由你敲进去

固定写 5 的循环没什么用。我改成从键盘读一个数，让循环跑那么多次。

```c
#include <stdio.h>

int main(void) {
    int limit = 0;
    int count = 0;

    printf("要数到几：\n");
    if (scanf("%d", &limit) != 1) {
        printf("没读到数字，我停下来\n");
        return 1;
    }

    while (count < limit) {
        count = count + 1;
        printf("第 %d 次\n", count);
    }

    printf("一共数了 %d 次\n", count);
    return 0;
}
```

文件就是仓库里的 [count_from_input.c](../../examples/03-control/12-while/count_from_input.c)。scanf 的返回值我接住了，读不到数字的时候它就退出了，不拿一个没读到的数去跑循环。这样的习惯你在[让程序分岔](10-if-else.md)那一章练过，就是拿 scanf 的返回值做条件那次。

```bash
gcc -std=c17 -Wall -Wextra count_from_input.c -o count_from_input
./count_from_input
```

你敲一个 3。

```text
要数到几：
3
第 1 次
第 2 次
第 3 次
一共数了 3 次
```

你再跑一次，这回你敲 0。

```text
要数到几：
0
一共数了 0 次
```

你敲 3 的那次，循环体走了三轮，count 从 0 涨到了 3，`3 < 3` 就算出来是假了，它就停了。你敲 0 的那次更值得看：条件在进循环之前就是假的，花括号你一次都没有进去，程序直接印了最后那句。你把 0 换成 100，它就印出了一百行，代码你一个字都不用改。

## 同一件事，还有更短的写法

while 把条件、循环体、条件在什么时候变假，写在了三个地方，读的时候你得来回找。数圈数这样的活太常见了，C 语言另给了一种写法，你能把它收进一行括号里。

[下一章](13-for.md)我教你 for。同样是数到几的事，你能把它写成一行：条件、计数器和往哪儿走挨在了一起。等你能写 for 了，你回头再看 while，两者干活的方式一模一样，只是零件摆的位置不同。
