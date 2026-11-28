---
title: "参数与返回值"
description: "让函数接住你给的数，也把它算出来的结果交回来。"
chapter: 16
order: 16
tags: [functions]
difficulty: beginner
platform: host
c_standard: 17
---

# 参数与返回值

上一章你把成绩单里重复的横线收进了 `print_rule`，函数体里写死了一个 20，三次调用印出来的线一样长。这一章我让函数接住你给的数，也让它把算好的结果交回来。你把 `print_rule` 里写死的 20 换成参数，你传 10，它就印出十条横线了。你传 6，线就短了一截。

## 线长由你给的数决定

上一章的 `print_rule` 长这样，我从 [rule_function.c](../../examples/04-functions/15-why-functions/rule_function.c) 里把它摘出来。

```c
void print_rule(void) {
    for (int i = 0; i < 20; i++) {
        printf("-");
    }
    printf("\n");
}
```

20 是写死在函数体里的，谁调用印出来的都是 20 根，你想印一条短一点的线也做不到。

我把改法写在下面：让函数在括号里多收一个整数，你给了几，它就印了几根。我给形参起名叫 `n`。

```c
void print_rule(int n) {
    for (int i = 0; i < n; i++) {
        printf("-");
    }
    printf("\n");
}
```

函数体里原来的 20 换成了 `n`，别的字你一个字都不用动。`main` 里我改了三次调用，三次你分别写 `print_rule(10)`、`print_rule(6)`、`print_rule(4)`。

```c
    print_rule(10);
    printf("语文 92\n");

    print_rule(6);
    printf("数学 88\n");

    print_rule(4);
    printf("英语 95\n");
```

文件在仓库的 [rule_n.c](../../examples/04-functions/16-parameters/rule_n.c)，你编译运行一遍。

```bash
gcc -std=c17 -Wall -Wextra rule_n.c -o rule_n
./rule_n
```

```text
成绩单
----------
语文 92
------
数学 88
----
英语 95
```

括号里的 10 叫实参，函数定义里的 `n` 叫形参。你写 `print_rule(10)`，程序就把 10 送进了 `n`，从这一刻起函数体里的 `n` 就是 10，for 数到 10 的时候就停下来，印出来的横线正好十根。下一回你写 6，同一份函数体收到一个 6 的 `n`，线就短了一截。

实参和形参是按位置对上的。你写 `print_rule(10)`，括号里你只写了一个值，它要的也只有一个形参，10 对上的是 `n`。`max(3, 7)` 的两个值按顺序对上 `a` 和 `b`，3 就进了 `a`，7 就进了 `b`。个数对不上的时候就编不过去，你少给一个，编译器就把它拦下来了。

## 名字在函数里面才有值

你在 `main` 里找不到 `n`。`n` 是 `print_rule` 的形参，它只在函数的花括号里活着，函数一进来它就有了值，函数跑完它也就没了。

你在 `main` 里写 `n`，编译器就不认识这个名字了，报出来的是没有声明过。变量的名字在哪个范围里有效，下一章我专门讲，这里你只需要知道：形参的名字归函数自己管，就算跟 `main` 里的变量同名，也是两个互不相干的变量。

## return 把一个值交回去

`print_rule` 做的事只有印横线，什么也没有交回来，你给它的返回类型就写 void。void 的意思是空，函数跑完就完了，它也就什么都不交了。

`add` 就不一样了，它交回来的是一个整数，你给它的返回类型写 int。

```c
int add(int a, int b) {
    int result = a + b;
    return result;
}
```

你写在 return 后面的，就是函数要交出去的值。程序跑到了 return，把 `result` 的值摆出来，`add` 就当场收了工，回到调用它的地方接着往下走。

你在 `main` 里这么调用它。

```c
int sum = add(3, 4);
```

你把这一行分成两半来看。右边写的是 `add(3, 4)`，程序跑了一遍函数，3 进了 `a`，4 进了 `b`，函数算出了 7，return 把 7 交了出来。左边写的是 `int sum =`，它把 7 接住了，存进了 `sum`。

接住返回值的是等号左边的变量。你连变量都不写也行，`add(10, 20)` 交出来的 30 可以直接交给 printf 印出去，printf 就是接住它的人。

```c
printf("10 加 20 是 %d\n", add(10, 20));
```

文件在仓库的 [add.c](../../examples/04-functions/16-parameters/add.c)，你编出来跑。

```bash
gcc -std=c17 -Wall -Wextra add.c -o add
./add
```

```text
3 加 4 是 7
10 加 20 是 30
```

## 没有参数，照样有返回值

参数管外面送进去的值，返回值管里面交出来的值。两头你能分开拨。上一章的 `print_rule` 两头都关着，它不收你的实参，也不给你交回任何东西。下面我拿两个函数各举一例。

`read_sum` 的括号里写 void，你一个实参都不用给。可它的返回类型是 int，它要交一个整数给你。

```c
int read_sum(void) {
    int first = 0;
    int second = 0;

    printf("两个整数，空格隔开：\n");
    if (scanf("%d %d", &first, &second) != 2) {
        printf("没读到两个数，我按 0 算\n");
    }
    return first + second;
}
```

你在 `main` 里写 `int total = read_sum();`，括号里是空的，函数就没有接到外面来的数。它从键盘上读了两个数，把两个数加了起来，再把和交回给你，`total` 接住了它。

文件在仓库的 [read_sum.c](../../examples/04-functions/16-parameters/read_sum.c)，你编译运行一遍。

```bash
gcc -std=c17 -Wall -Wextra read_sum.c -o read_sum
./read_sum
```

你敲 3 和 4。

```text
两个整数，空格隔开：
3 4
它们的和是 7
```

`read_sum` 自己是没有形参的，3 和 4 是 scanf 读进 first 和 second 的。你在键盘上敲数，它把两个数加起来了，交回给你一个和。

## 两个数里留下大的

你看 `max`，两头都开着了，它收的是两个参数，交回来一个算好的值。

```c
int max(int a, int b) {
    if (a > b) {
        return a;
    }
    return b;
}
```

`a` 比 `b` 大的时候，第一个 return 就把 `a` 交了出去，函数当场就结束了，最后那行 return `b` 就跑不到了。`a` 不比 `b` 大的时候，程序就跳过了第一个 return，走到了 return `b`，把 `b` 交出去给你。

一个函数里你可以写好多个 return，谁被执行到了，函数就在谁那里收了工。你把 `max(12, 5)` 写进 printf，printf 直接接住交回来的 12。

```c
int main(void) {
    printf("3 和 7 里大的那个是 %d\n", max(3, 7));
    printf("12 和 5 里大的那个是 %d\n", max(12, 5));

    return 0;
}
```

文件在仓库的 [max.c](../../examples/04-functions/16-parameters/max.c)，你跑出来的两行在下面。

```bash
gcc -std=c17 -Wall -Wextra max.c -o max
./max
```

```text
3 和 7 里大的那个是 7
12 和 5 里大的那个是 12
```

你把参数和返回值合起来，函数就从一段固定的动作变成了能接活的一小块。你送进去的数不同，它交回来的结果也跟着不同。

形参 `n`、`a`、`b` 只在函数的花括号里有效，`main` 里的变量也进不去函数里。下一章我讲变量在函数里外的范围，边界就清楚了。
