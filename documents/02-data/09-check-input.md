---
title: "输入不对就停下"
description: "检查 scanf 的返回值，输入不对就让程序带着提示和退出码停下，分清 0、EOF 和残留的换行。"
chapter: 9
order: 9
tags: [io]
difficulty: beginner
platform: host
c_standard: 17
---

# 输入不对就停下

程序张着口等数的时候，敲下去的却是 abc，这样的事您早晚也遇得上。上一章的 howmany.c 会报数了，可报完了数它还是往下跑，b 里装着的仍是 0，算出来的东西看着像答案，其实没有一样是对得上的。收上来的数不对的时候，程序就打一句招呼停了下来，不硬着把错的数算到底。

## 收不上数就自己停

input-check 子文件夹是本章的家，建法您已经练了三回，回程也照老样子走：敲 `cd ~/c-journey` 回到c-journey 的根目录，`mkdir input-check` 建出本章的文件夹，`cd input-check` 走了进去。check_input.c 是本章的主程序，请您把下面的内容敲进去：

```c
#include <stdio.h>

int main(void) {
    int score = 0;
    int got = 0;
    printf("请输入一个整数：");
    got = scanf("%d", &score);
    if (got != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    printf("收到了 %d，程序接着往下走。\n", score);
    return 0;
}
```

程序里的 if 是本章的头一个生面孔，if 翻成中文的话就是如果：后面括号里的条件成立了才执行花括号里的句子，不成立的话就整个跳过去。分支的全面讲法在[下一章](../03-control/10-if-else.md)，本章您把样子认下来就够用了。got != 1 这个条件说的就是返回值不是 1。读到数了的话返回值就是 1，if 是拦不住它的，程序就接着往下走了。给的不是数的话返回值就是 0。输入到了头的话，返回值是一个叫 EOF 的记号，它的值是 -1。两种都过不了 if 的条件，提示印出来了，`return 1;` 干的是收掉程序这件事。EOF 是 end of file 的缩写，说的是输入的尽头，键盘上发的信号是 ++ctrl+d++，专门的一节在后面讲它。

```terminal 字母输入的收场
$ gcc -std=c17 -Wall -Wextra check_input.c -o check_input
$ ./check_input
请输入一个整数：abc
没读到要的数，程序停下。
$ echo $?
1
```

这一章的终端卡片都是笔者在 Ubuntu 24.04 的 gcc 13.3.0 沙箱里录的，跟您准备页装的是同一套环境，您照着敲，屏幕上的字就该跟卡片一行行对得上了。敲进去的 abc 有回显，它不是 scanf 要的数，scanf 交回来的就是 0，if 的条件成立，一句提示印完了，程序是带着退出码 1 退场的。下面这一行 echo $? 是问系统要退出码的命令，印出来的 1 就是 check_input 刚才交的。

echo $? 印出来的这个数是退出码，程序退场的时候交给系统的，意思是这趟办得怎么样：0 是办成了，别的数是各有各的没办成，1 是咱们自己在 return 里给的。前几章每个程序末尾的 return 0，到这儿就都见了分晓：写 0 的意思就是告诉系统办成了。

```terminal 数对的时候退出码是 0
$ ./check_input
请输入一个整数：7
收到了 7，程序接着往下走。
$ echo $?
0
```

数给对了的话，您看到的就是另一条路：收到了 7 那一行印出来，return 0 交的是 0，echo $? 印的也是 0。同样的程序，输入对不对退出码就见分晓了。

## 输入到头了：Ctrl+D 和 EOF

数一个都没给的收场也有，那就是输入直接到头了。eof.c 干的是把返回值原样印出来的活，两种情形您对照着看：

```c
#include <stdio.h>

int main(void) {
    int score = 0;
    int got = 0;
    printf("请输入一个整数：");
    got = scanf("%d", &score);
    printf("scanf 交回来的是 %d\n", got);
    return 0;
}
```

```terminal 0 和 -1 的对照
$ gcc -std=c17 -Wall -Wextra eof.c -o eof
$ ./eof
请输入一个整数：abc
scanf 交回来的是 0
$ ./eof
请输入一个整数：scanf 交回来的是 -1
```

头一回给的是 abc，scanf 交回来的是 0，0 说的就是给的不是数。第二回什么都没敲，++ctrl+d++ 就是这个时候按的：程序等数的时候您直接按它，输入（它的学名是 stdin）就算到头了，scanf 收到的数一个都没有，交回来的是 EOF，它的值是 -1。卡片里 -1 那句是黏在提示后面的同一行上，因为按 ++ctrl+d++ 是不带回显也不带换行的，屏幕上不会有新的行跳出来。笔者录第二回的时候是在输入的末尾发的这个信号，您在键盘上复现的话，等程序打出了提示，您直接按 ++ctrl+d++ 就行。

```terminal check_input 遇到输入到头
$ ./check_input
请输入一个整数：没读到要的数，程序停下。
$ echo $?
1
```

got != 1 这个条件对 EOF 也是成立的，印出来的提示照旧，退场交的还是 1。两种情形要分清的话，您跑一遍 eof.c 就清楚了，0 说的是给的不是数，-1 说的是输入到了头。

## 残留的换行符怎么搅局

残留的换行还有更实际的害处：它能把下一回的读取搅坏，您往下看一回就明白了。mixread.c 的活是读一个整数跟着读一个字母：

```c
#include <stdio.h>

int main(void) {
    int age = 0;
    char letter = 0;
    printf("请输入一个整数：");
    scanf("%d", &age);
    printf("请输入一个字母：");
    scanf("%c", &letter);
    printf("读到的是 %c，编号是 %d\n", letter, letter);
    return 0;
}
```

```terminal 残留的换行把读取搅了
$ gcc -std=c17 -Wall -Wextra mixread.c -o mixread
$ ./mixread
请输入一个整数：18
请输入一个字母：读到的是 
，编号是 10
```

第二个提示打出来了，程序却没有等您敲字母，自己就把答案印了。印出来的是编号 10，一句句子被那个换行折成了两行。病根在 %c 的脾气上：%d 收数的时候会跳过空格回车这类空白，%c 是见了什么就收什么的。轮到 %c 的时候，stdin 里排着的是上一行敲剩的换行符，它就把换行当成了您要交的字母收走了。

治的办法是现成的，在两次读取的中间垫一句 getchar，把排在前头的那个换行读走，轮到 %c 的时候，收到的就是您敲的字母了。原来的 mixread.c 留着不动，另存出去的叫 cleanup.c：

```c
#include <stdio.h>

int main(void) {
    int age = 0;
    char letter = 0;
    printf("请输入一个整数：");
    scanf("%d", &age);
    getchar();
    printf("请输入一个字母：");
    scanf("%c", &letter);
    printf("读到的是 %c，编号是 %d\n", letter, letter);
    return 0;
}
```

```terminal 清掉换行以后字母读到了
$ gcc -std=c17 -Wall -Wextra cleanup.c -o cleanup
$ ./cleanup
请输入一个整数：18
请输入一个字母：x
读到的是 x，编号是 120
```

这一回字母读到了，x 的编号 120。垫上去的那句 getchar 干的活，就是把上一行留下的换行清出了队伍。咱们把限制交代在头里：一个 getchar 能清的只有一个字符，一行里多敲的别的东西它管不过来，清到行尾的完整办法要靠循环，[讲计数循环的那一章](../03-control/13-for.md)会回来接它。眼下您记下的是一件事：数读完了以后输入里还留着东西，要用下一个字符的话，垫一句 getchar 就够这一回用的。

## 三种输入喂给 check_input

check_input 的脾气摸一遍就熟了。头一回您喂一个合法的数，第二回您喂一个字母，第三回您直接 ++ctrl+d++，每回程序印了什么、退出码是几都写下来。三回的样子都对上了。

::: details 参考答案

三回用的是同一份 check_input.c，新程序是不用写的，下面的对照表都是笔者录出来的原样：

| 喂进去的输入 | 程序印出来的 | 退出码 |
| --- | --- | --- |
| 7 | 收到了 7，程序接着往下走。 | 0 |
| abc | 没读到要的数，程序停下。 | 1 |
| ++ctrl+d++ | 没读到要的数，程序停下。 | 1 |

EOF 和 0 在 check_input 里走的是同一条路，提示和退出码是看不出分别的，您想亲眼分清的话，把上一节的 eof.c 再跑一遍就清楚了。

:::

## 单元二自查

单元二讲的是用数据表达问题，其实练的一直是把数装进格子，装好了拿算式去算，算的东西要用 scanf 收进来，收不对的时候程序得能自己停下。章末的家底用五道题给您盘一遍，每题都给了输入和预期输出，答案都折在 details 里了，源文件在示例目录里都存好了。

请您把两个整数读进 a 和 b，借第三个变量交换好了以后把前后各印成一行。写下的文件照答案叫 ex1_swap_two.c。输入给的是 3 和 7，预期的样子是下面这两行：

```text
交换前：a 是 3，b 是 7
交换后：a 是 7，b 是 3
```

::: details 参考答案

答案咱们存在 [ex1_swap_two.c](../../examples/02-data/09-check-input/ex1_swap_two.c) 里，交换的三句还是[讲变量的那一章](05-variables.md)练过的老路数，读入用的是本章和上一章的 scanf：

```c
#include <stdio.h>

int main(void) {
    int a = 0;
    int b = 0;
    int t = 0;
    printf("请输入两个整数：");
    scanf("%d %d", &a, &b);
    printf("交换前：a 是 %d，b 是 %d\n", a, b);
    t = a;
    a = b;
    b = t;
    printf("交换后：a 是 %d，b 是 %d\n", a, b);
    return 0;
}
```

```terminal 编译运行 ex1_swap_two.c
$ gcc -std=c17 -Wall -Wextra ex1_swap_two.c -o ex1_swap_two
$ ./ex1_swap_two
请输入两个整数：3 7
交换前：a 是 3，b 是 7
交换后：a 是 7，b 是 3
```

:::

请您把两个整数的商和余数各印成一行。写下的文件照答案叫 ex2_quotient.c。输入给的是 17 和 5，预期的样子是下面两行：

```text
17 / 5 = 3
17 % 5 = 2
```

::: details 参考答案

答案咱们存在 [ex2_quotient.c](../../examples/02-data/09-check-input/ex2_quotient.c) 里，商归除号管、余数归 % 管的分工没变：

```c
#include <stdio.h>

int main(void) {
    int a = 0;
    int b = 0;
    printf("请输入两个整数：");
    scanf("%d %d", &a, &b);
    printf("%d / %d = %d\n", a, b, a / b);
    printf("%d %% %d = %d\n", a, b, a % b);
    return 0;
}
```

```terminal 编译运行 ex2_quotient.c
$ gcc -std=c17 -Wall -Wextra ex2_quotient.c -o ex2_quotient
$ ./ex2_quotient
请输入两个整数：17 5
17 / 5 = 3
17 % 5 = 2
```

:::

请您把三个整数读进来，带括号的跟不带括号的各印一行，运算顺序的差别就在这两行里。写下的文件照答案叫 ex3_order.c。输入给的是 2、3、4，预期的样子是下面两行：

```text
(2 + 3) * 4 = 20
2 + 3 * 4 = 14
```

::: details 参考答案

答案咱们存在 [ex3_order.c](../../examples/02-data/09-check-input/ex3_order.c) 里，括号改次序、同档从左往右的道理都还是那一套：

```c
#include <stdio.h>

int main(void) {
    int a = 0;
    int b = 0;
    int c = 0;
    printf("请输入三个整数：");
    scanf("%d %d %d", &a, &b, &c);
    printf("(%d + %d) * %d = %d\n", a, b, c, (a + b) * c);
    printf("%d + %d * %d = %d\n", a, b, c, a + b * c);
    return 0;
}
```

```terminal 编译运行 ex3_order.c
$ gcc -std=c17 -Wall -Wextra ex3_order.c -o ex3_order
$ ./ex3_order
请输入三个整数：2 3 4
(2 + 3) * 4 = 20
2 + 3 * 4 = 14
```

:::

请您用 int 收数量、用 double 收单价，返回值不是 2 的话就打一句提示，退场的事交给 return 1。写下的文件照答案叫 ex4_total.c。合法的输入给的是 3 和 2.5，您该看到的样子跟退出码在下面：

```text
总价是 7.50
```

echo $? 问出来的退出码是 0。您把单价那个位置换成字母 x 的话，一句提示印出来了，退出码换成了 1。

::: details 参考答案

答案咱们存在 [ex4_total.c](../../examples/02-data/09-check-input/ex4_total.c) 里，%lf 收 double、返回值当验收的关卡用，全是本章和上一章的家什：

```c
#include <stdio.h>

int main(void) {
    int count = 0;
    double price = 0.0;
    int got = 0;
    printf("请输入数量和单价：");
    got = scanf("%d %lf", &count, &price);
    if (got != 2) {
        printf("数量和单价没读全，程序停下。\n");
        return 1;
    }
    printf("总价是 %.2f\n", count * price);
    return 0;
}
```

```terminal 合法输入的退出码
$ gcc -std=c17 -Wall -Wextra ex4_total.c -o ex4_total
$ ./ex4_total
请输入数量和单价：3 2.5
总价是 7.50
$ echo $?
0
```

```terminal 数没读全的退出码
$ ./ex4_total
请输入数量和单价：3 x
数量和单价没读全，程序停下。
$ echo $?
1
```

:::

请您读进一个字符，把字符和它的编号各印成一行。写下的文件照答案叫 ex5_char_code.c。输入给的是 A，预期的样子是下面两行：

```text
收到的是 A，编号是 65
```

::: details 参考答案

答案咱们存在 [ex5_char_code.c](../../examples/02-data/09-check-input/ex5_char_code.c) 里。%c 收的是字符，%d 印的是它的编号，同一个字符用了两回，编号就出来了：

```c
#include <stdio.h>

int main(void) {
    char letter = 0;
    printf("请输入一个字符：");
    scanf("%c", &letter);
    printf("收到的是 %c，编号是 %d\n", letter, letter);
    return 0;
}
```

```terminal 编译运行 ex5_char_code.c
$ gcc -std=c17 -Wall -Wextra ex5_char_code.c -o ex5_char_code
$ ./ex5_char_code
请输入一个字符：A
收到的是 A，编号是 65
```

:::

check_input 现在只会在收不上数的时候停下，您喂它一个 120，它也照样收下了。
