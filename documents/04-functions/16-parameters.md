---
title: "参数与返回值"
description: "把函数头里的形参和调用时的实参分清楚，实测函数里改形参、外头不变的情形，用 return 交回结果、提前收场的用法也练到手。"
chapter: 16
order: 16
tags: [functions]
difficulty: beginner
platform: host
c_standard: 17
---

# 参数与返回值

上一章练习抽出来的 print_report 是个不交回东西的 void 函数，平均分的算式 `(double)sum / count` 包在 `if (count > 0)` 里，算完就直接印了。算平均的活谁都用得上，您把它单独立成 average 这个函数：一组和、一个人数递了进去，一个平均分交了回来，往后哪儿要算平均的事儿，您喊它一声就成。递进函数的数到底是什么，函数交回的数怎么接，average 正好把两头的讲究都带到。

params 这个文件夹的建法照旧，三行命令写在下面的代码块里：您从 functions 回到 `c-journey`，建好了 params 再进去，然后新建一个叫 average.c 的文件，下面的内容请您敲进去。它照旧是练完可删的临时文件，定稿另有一份备在示例目录里的，不过定稿是去了探针那一行的干净版，main 里用的直接是写好的字面量，练完了拿它对照的话，两处是不一样的：

```bash
cd ~/c-journey
mkdir params
cd params
```

```c
#include <stdio.h>

double average(int sum, int count) {
    return sum * 1.0 / count;
}

int main(void) {
    int sum = 244;
    int count = 3;
    printf("期中的平均分是 %.1f\n", average(sum, count));
    return 0;
}
```

```terminal 平均分交回来了
$ gcc -std=c17 -Wall -Wextra average.c -o average
$ ./average
期中的平均分是 81.3
```

咱们把函数头挨个念过去。头一个 double 说的是交回的数装在 double 格子里，这是头一个交回小数的函数。括号里的 sum 和 count 是形参，定义的时候它们立在括号里当格子。main 里递进去的 sum 和 count 是实参，也就是调用的时候真正递过去的数，实参是什么，形参就拿着什么用。正文里要干的就是一句 `return sum * 1.0 / count;`，return 把式子算出来的数交回喊它的地方，printf 接住了它，81.3 就是这么印出来的。

交回的数有两种接法。一种是您在卡片里见过的，直接塞进 printf 的括号里当参数。另一种是存进一个 double 的格子，写的是 `double avg = average(sum, count);`，往后您想用几回就用几回。

## 递进函数的数，是一份拷贝

递进函数的数，函数里要是把它改了，main 手里的数跟不跟着变？咱们做个实验。请您存一个临时文件，存成 copy.c（练完了就删），内容是这样的：

```c
#include <stdio.h>

void try_change(int n) {
    n = n + 100;
    printf("函数里的 n 是 %d\n", n);
}

int main(void) {
    int score = 55;
    try_change(score);
    printf("回到 main，score 是 %d\n", score);
    return 0;
}
```

```terminal 函数里改了形参，main 手里没动
$ gcc -std=c17 -Wall -Wextra copy.c -o copy
$ ./copy
函数里的 n 是 155
回到 main，score 是 55
```

您再看一遍输出：函数里的 n 是 155，回到了 main，score 还是原来的 55。递过去的其实是 score 的一份拷贝：调用的时候，程序把 score 里的 55 抄了一份，装进了 n，后头 n 加到了 155，加的是抄本，score 原封没动地留在 main 里。形参叫的是 n，实参叫的是 score，名字对不上也照样递了进去，各叫各的名字，两边的变量谁也不连着谁。这样递参数的路数有个说法，按值传递说的就是它，C 语言里递参数走的全是同一条路。

想在函数里真改 main 手里的 score，靠形参是办不到的，另想办法的路子是把 score 的地址递过去，那是[讲指针做参数的那一章](../06-pointers/26-pointer-parameters.md)要讲的事。还有一个您用了一路的现象，到这儿能看懂一半了：`scanf("%d", &score)` 凭什么能把读到的数放进 score？它跟 try_change 一样也是函数，可它偏偏改成了 main 里的 score，差就差在递的东西上。递给 scanf 的是 score 的地址，拿着地址就能改到原件。地址是什么、怎么用，是第六单元的正题。

顺着 average 您还能再问一句：想让函数一次交回两样，比如平均分是要交的，数读对了么也是要交的，return 的出口只有一个，眼下咱们还办不到。办法在第 26 章里有现成的，那个办法是有名字的，叫的就是输出参数，靠的是拿指针把第二个结果带出函数去，到第 26 章您就有工具了。

## return 一到，函数就收工

return 交完了数，函数的正文是接着跑还是当场收工？这层脾气得亲眼看得见才踏实，正好 average 也有个漏洞要堵：空表的呢，0 除以 0 是没有答案的，average 里就少不了一道关卡。咱们拿两句探针的 printf 把两件事一起办了，请您把 average.c 改成下面的样子，存好了再编再跑：

```c
#include <stdio.h>

double average(int sum, int count) {
    if (count == 0) {
        printf("一个成绩都没有，平均分没得算。\n");
        return 0.0;
    }
    printf("跑到 return 前面那行了。\n");
    return sum * 1.0 / count;
}

int main(void) {
    int sum = 244;
    int count = 3;
    printf("期中的平均分是 %.1f\n", average(sum, count));
    printf("空表的平均分是 %.1f\n", average(0, 0));
    return 0;
}
```

```terminal 探针看 return 在哪儿收工
$ gcc -std=c17 -Wall -Wextra average.c -o average
$ ./average
跑到 return 前面那行了。
期中的平均分是 81.3
一个成绩都没有，平均分没得算。
空表的平均分是 0.0
```

四行输出里藏着 return 的脾气，您挨行看。头两行是 average 收到 244 和 3 那一回的：探针那句印出来了，说明正文跑到了 return 的跟前，跟着把 81.3 交了回去，期中的平均分就出来了。后两行是 average 收到两个 0 那一回的：count 是 0，关卡里的提示印完，`return 0.0;` 就到了，函数当场收了工，探针那句没影了，交回去的 0.0 让空表的平均分印成了 0.0。同样的一句 return，两个回走的路不一样：count 不是 0 的回，正文跑到了末一句才把数交出去。count 是 0 的回，半道就交了，后头一行就没得跑了。return 落在了哪儿，函数的正文就停在哪儿。

0.0 这个交法您细看的话，其实是有点将就的：空表是真的没得算，它跟平均分恰好为 0 的情况混在了一个数里。想把这两样分清楚了，一个 return 就不够用了，前面留的那句话到这儿接上了头。

::: warning 函数收工，程序没收
在 average 里遇到 return 的时候，退场的是 average 这个函数，main 里的句子一句不少地接着跑。您把这两样混了的话，报错就找错地方了。收整个程序的是 main 里的 return，您在[讲输入检查的那一章](../02-data/09-check-input.md)就见过它的本事了。
:::

void 函数是不交回东西的，想提前退场的话，return 后面什么都不带，写一个光杆的 `return;`。上一章的答案（[ex1_scores_fn.c](../../examples/04-functions/15-why-functions/ex1_scores_fn.c)）还能改个样：第 15 章的答案里裹进 `if (count > 0)` 的只有算平均分那一句，三行 printf 本来就在它的外头，count 是 0 的回印完了提示就直接退场，退了场以后，算平均分的那句和三行 printf 就都不用再裹进 if 里了。有成绩的回，改完的输出跟您手里的版本一个字不差，空表的回倒是多了提示一句、少了三行报告，笔者把它编过跑过：

```c
void print_report(int count, int sum, int max) {
    if (count == 0) {
        printf("一个成绩都没读到。\n");
        return;
    }
    double average = (double)sum / count;
    printf("人数：%d\n", count);
    printf("平均分：%.1f\n", average);
    printf("最高分：%d\n", max);
}
```

函数交完了数，average 手里那个 count 的拷贝是跟着没了，还是原地住着？您把一个出了花括号的变量再喊一声试试，gcc 当场把答案给了，试法写在[讲变量作用范围的那一章](17-scope.md)里的。

## 交回的类型跟 return 的值对不上，gcc 说什么

交回的类型跟 return 的值，对不上的时候 gcc 是什么态度？咱们摆三种对不上的写法出来看，请您存一个临时文件，存成 mismatch.c（故意出错的演示，练完了就删），编译一下就够了，运行就不必了的：

```c
#include <stdio.h>

int add(int a, int b) {
    printf("%d\n", a + b);
}

void shout(void) {
    return 1;
}

int half(void) {
    return 3 * 1.0 / 2;
}

int main(void) {
    add(2, 3);
    printf("%d\n", half());
    return 0;
}
```

```terminal 三种对不上，gcc 拦了两种
$ gcc -std=c17 -Wall -Wextra mismatch.c -o mismatch
mismatch.c: In function ‘shout’:
mismatch.c:8:12: warning: ‘return’ with a value, in function returning void [-Wreturn-type]
    8 |     return 1;
      |            ^
mismatch.c:7:6: note: declared here
    7 | void shout(void) {
      |      ^~~~~
mismatch.c: In function ‘add’:
mismatch.c:5:1: warning: control reaches end of non-void function [-Wreturn-type]
    5 | }
      | ^
```

两条警告的原文全在卡片里，咱们按[第 3 章](../01-first-program/03-read-the-error.md)的老办法只看第一条。add 是个交回 int 的函数，正文把算式印完了却没有 return，gcc 提的是 control reaches end of non-void function，说的是走到函数末尾也没等着要交回的数，-Wreturn-type 管的就是它。shout 是个交回 void 的函数，偏偏写了 `return 1;`，gcc 提了 ‘return’ with a value 这样的一句话，交回类型是 void 的函数不许带数退场，-Wreturn-type 管的也是它。shout 的警告底下还跟了一句 note，是 gcc 的备注，把 void shout(void) 定义的位置指了指。

第三种对不上是最安静的。half 是个交回 int 的函数，return 的却是 `3 * 1.0 / 2`，算出来的是 1.5。这么明显的对不上，gcc 一声都没吭（笔者专门拿 -Wall -Wextra 编过它），请您把 half 单独存成 trunc.c，编好了跑一遍：

```c
#include <stdio.h>

int half(void) {
    return 3 * 1.0 / 2;
}

int main(void) {
    printf("%d\n", half());
    return 0;
}
```

```terminal gcc 没拦的这种，跑出来见了分晓
$ gcc -std=c17 -Wall -Wextra trunc.c -o trunc
$ ./trunc
1
```

印出来的是 1。1.5 递进 int 的格子，小数的半截直接没了。类型对不上的时候，gcc 是有的拦、有的放的，拦不住的就得您自己上心了：函数头交回什么类型，return 就递什么类型的数，对上号的检查 gcc 查不全，剩下的靠您自己守。

## 选读：函数喊自己，一层展开一层收回

标着选读的小节，跳过去不碍后面的事。递归说的是函数的正文里喊了它自己。阶乘是个现成的例子：4 的阶乘是 4×3×2×1，把它念成 n 的阶乘等于 n 乘上 n 减 1 的阶乘，一直念到 1 就到了底。函数一层一层地递了进去，到了头再一层层地交回来，请您把下面的程序存成 factorial.c 跑一遍。factorial 认的是 1 和比 1 大的整数，0 和负数递进去它是停不下来的，这一版不管了：

```c
#include <stdio.h>

int factorial(int n) {
    printf("进了 factorial(%d)。\n", n);
    if (n == 1) {
        printf("factorial(1) 交回 1。\n");
        return 1;
    }
    int result = n * factorial(n - 1);
    printf("factorial(%d) 交回 %d。\n", n, result);
    return result;
}

int main(void) {
    printf("4 的阶乘是 %d\n", factorial(4));
    return 0;
}
```

```terminal 一层递进去，一层交回来
$ gcc -std=c17 -Wall -Wextra factorial.c -o factorial
$ ./factorial
进了 factorial(4)。
进了 factorial(3)。
进了 factorial(2)。
进了 factorial(1)。
factorial(1) 交回 1。
factorial(2) 交回 2。
factorial(3) 交回 6。
factorial(4) 交回 24。
4 的阶乘是 24
```

笔者数过，九行输出正好是一下一上的。往下走的四行是进的：factorial(4) 喊的是 factorial(3)，factorial(3) 喊的是 factorial(2)，一路喊到了 factorial(1)，落进了 n == 1 的格子，交回了 1。往上走的四行是交回的：1 回到了 factorial(2) 的算式里，2 就是这么算出来的。2 回到了 factorial(3)，6 算了出来。6 回到了 factorial(4)，24 算了出来。末一行是 main 收到 24 印出来的。每一层的 n 和 result 都是各层自己的格子，谁也动不了别人的。同一趟的走法画出来是这样：

```mermaid
flowchart TD
    m["main 调用 factorial(4)"] --> f4["factorial(4) 要算 4 × factorial(3)"]
    f4 --> f3["factorial(3) 要算 3 × factorial(2)"]
    f3 --> f2["factorial(2) 要算 2 × factorial(1)"]
    f2 --> f1["factorial(1) 到了头，交回 1"]
    f1 --> r2["factorial(2) 算出 2，交回"]
    r2 --> r3["factorial(3) 算出 6，交回"]
    r3 --> r4["factorial(4) 算出 24，交回"]
    r4 --> done["main 收到 24，印出 4 的阶乘是 24"]
```

## 写一个 max_of，喂几组数验证

参数递进去、结果交回来的套路，拿一个 max_of 练一遍就熟了。请您写一个交回大数的函数，函数头照下面的长法：`int max_of(int a, int b)`，文件存成 params 里的 max_of.c。写完了就喂它几组数验证，每组数的答案写在 printf 里就行：

- 喂 87 和 95，交回来的该是 95。
- 喂 92 和 92，两个数一样大的回，交回哪个由您的写法定，把定下的说法写进注释里。
- 喂 78 和 61，交回来的该是 78。

都对了的话，max_of 就算立住了。您还想往前走一步的话，scores.c 里边读边比最高分的那几句，往后就能换成 `max = max_of(max, score);` 这样的一句了，[讲整理成函数版的那一章](19-refactor.md)改函数版的时候用得上。

::: details 参考答案

```c
int max_of(int a, int b) {
    if (a >= b) {
        return a;
    }
    return b;
}
```

if 里的 return 交完 a 就收工了，后头一句就轮不上了。a 小的时候第一关过不去，落到底下的 return b，交回的是 b。并列的回，a >= b 是成立的，交回的是前头的 a，这样的说法也写进了答案文件的注释。完整的程序在示例目录里，名字取的是 [ex1_max_of.c](../../examples/04-functions/16-parameters/ex1_max_of.c)，笔者拿三组数跑过，下面的三行就是它的输出：

```terminal 三组数喂过去的样子
$ gcc -std=c17 -Wall -Wextra ex1_max_of.c -o ex1_max_of
$ ./ex1_max_of
max_of(87, 95) 是 95
max_of(92, 92) 是 92
max_of(78, 61) 是 78
```

:::

章末的答案之外，还有一件事值得您亲手试一回：`average` 的形参里有一个叫 `count` 的变量，您在 `main` 里也声明一个同名的 `int count`，您把 `average(244, 3)` 换成 `average(count, 3)`，咱们编一回跑一回，看看 gcc 提了话没有，看看印出来的平均分听了哪一个 count 的。答案写在[讲变量作用范围的那一章](17-scope.md)里。
