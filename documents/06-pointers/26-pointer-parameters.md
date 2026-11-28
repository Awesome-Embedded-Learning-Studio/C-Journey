---
title: "指针做参数"
description: "写一个收地址的函数，把两个数真的换过来，也让函数一次交回好几个结果。"
chapter: 26
order: 26
tags: [pointers, functions]
difficulty: beginner
platform: host
c_standard: 17
---

# 指针做参数

上一章结尾我留了一句话：你把指针交进函数以后，`sizeof` 再也算不出数组的长度。这一章我把指针送进函数的括号里，也把讲作用范围时欠下的那句话补上：想让函数改掉调用处的变量，你得把变量的地址传进去。

这一章你把两个变量真的换过来，你也让函数一次交回三个结果。你还会看清一件事：你把数组传进函数以后，你在函数里改了一个元素，外面的副本为什么跟着变。

收地址的参数，我管它叫指针参数。叫法你不用记，它收进去的是地址，原来的值留在调用方手里。

你那边编出来的结果跟我这边一样，`sizeof` 印出来的字节数也一样，只要你的机器是 64 位。

## 形参拿到的是一份复制品

讲作用范围的[那一章](../04-functions/17-scope.md)里，`double_it()` 把你给的 `score` 收进形参 `n`，把 10 乘成了 20，`main` 里的 `score` 还是 10。形参接住的是值的复制品，函数里改的都只是形参。

只交值是不够的，你还得把变量的地址交进去。地址就是一个编号，64 位的机器上占 8 个字节，函数收下了它，就能顺着它找到你那个变量。

## 只传值的交换，两个数原地不动

最典型的例子是交换两个数。我写了一个 `swap()`，它收下的是两个 int，在函数里把它们的值对调，再让 `main` 里的 `x` 和 `y` 试着换一换。

```c
#include <stdio.h>

void swap(int a, int b) {
    int temp = a;
    a = b;
    b = temp;
}

int main(void) {
    int x = 3;
    int y = 8;

    printf("换之前，x 是 %d，y 是 %d\n", x, y);
    swap(x, y);
    printf("换之后，x 是 %d，y 是 %d\n", x, y);

    return 0;
}
```

文件在仓库的 [swap_wrong.c](../../examples/06-pointers/26-pointer-parameters/swap_wrong.c)，你编出来跑一遍。

```bash
gcc -std=c17 -Wall -Wextra swap_wrong.c -o swap_wrong
./swap_wrong
```

```text
换之前，x 是 3，y 是 8
换之后，x 是 3，y 是 8
```

你看到两行一模一样，`x` 的值还是 3，`y` 的值还是 8。`swap()` 收到的是两个复制品，它在函数里把复制品对调了，调用处的 `x` 和 `y` 一点没动。

`temp` 也救不了你。函数里的 `a` 和 `b` 换了，外头的 `x` 和 `y` 没换。函数跑完了，`a` 和 `b` 也就没了，换好的复制品跟着一起消失。

## 把地址交进去

改法是把 `x` 和 `y` 的地址交给 `swap()`，参数类型你改成 `int*`。函数收下的是地址，你顺着地址写回去，改的就是你的 `x` 和 `y`。

```c
#include <stdio.h>

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main(void) {
    int x = 3;
    int y = 8;

    printf("换之前，x 是 %d，y 是 %d\n", x, y);
    swap(&x, &y);
    printf("换之后，x 是 %d，y 是 %d\n", x, y);

    return 0;
}
```

文件在仓库的 [swap_right.c](../../examples/06-pointers/26-pointer-parameters/swap_right.c)，你还是那么编、那么跑。

```bash
gcc -std=c17 -Wall -Wextra swap_right.c -o swap_right
./swap_right
```

```text
换之前，x 是 3，y 是 8
换之后，x 是 8，y 是 3
```

你看到两次印出来的数对调了，`x` 的值变成 8，`y` 的值变成 3。

你写 `swap(&x, &y)`，两个地址就进了 `a` 和 `b`。`a` 接住的是 `&x`，`b` 接住的是 `&y`。

函数体里的第一行，你把 `*a` 的值读进了 `temp`，3 就存下了。第二行你写 `*a = *b;`，`*b` 里装的是 8，你把 8 写进 `*a`，`x` 的值就成了 8。第三行你写 `*b = temp;`，3 就写进了 `y`。三步走完了，两个数换过来了。

## 参数 `a` 装地址，`*a` 是地址上的值

你在函数里看到的 `a` 是个指针变量，它装的值是 `x` 的地址。`*a` 前面的星号是解引用，读 `*a` 拿到的是 `x` 的值，写 `*a = 8` 改的就是 `x` 本身。

`a` 自己也是函数里的局部变量，它装的是地址的一份复制品。你在函数里写 `a = &别的变量`，改到的只是 `a` 自己的指向，调用处的 `x` 一点没动。地址进了函数，装地址的变量还是函数自己的一份复制品。

你把 `a` 和 `*a` 分清，在函数里就不会把地址和值写反。

## 一次交回三个结果

`return` 后面你只能写一个表达式，交回来的值就一个。想把两个以上的结果交回去，你把变量的地址一个个传进去，函数就照着这些地址写回去。

你要把 3723 秒拆成小时、分钟、秒，一个 `return` 就装不下这三样东西了。

```c
#include <stdio.h>

void split_time(int total, int* hours, int* minutes, int* seconds) {
    *hours = total / 3600;
    *minutes = (total % 3600) / 60;
    *seconds = total % 60;
}

int main(void) {
    int total = 3723;
    int h = 0;
    int m = 0;
    int s = 0;

    split_time(total, &h, &m, &s);
    printf("%d 秒是 %d 小时 %d 分 %d 秒\n", total, h, m, s);

    return 0;
}
```

文件在仓库的 [split_time.c](../../examples/06-pointers/26-pointer-parameters/split_time.c)，你编出来跑。

```bash
gcc -std=c17 -Wall -Wextra split_time.c -o split_time
./split_time
```

```text
3723 秒是 1 小时 2 分 3 秒
```

`split_time()` 的第一个参数是总秒数，后面三个参数收的是地址。函数把算出来的小时、分钟、秒写进你传进来的三个地址，`main` 里的 `h`、`m`、`s` 就都有了值。你拿 3723 秒去算，算出来的就是 1 小时 2 分 3 秒，结果对上了。

指针参数最实际的用处，就在这些地方。你想让一个函数交回好几样东西，多出来的结果就从地址里回去。比如同时求一段数的最大值和最小值，或者求平均值的时候顺带数出几个数，你都能这么办。

## 数组进了函数，外面跟着变

你把数组交给函数，情况跟变量不一样了。数组名会变成指向首元素的指针，函数收到的还是地址。

参数你写成 `int a[]` 可以，你写成 `int* a` 也可以，编译器收到的都是指针。

我在 [array_in_function.c](../../examples/06-pointers/26-pointer-parameters/array_in_function.c) 里把两种写法都用上了，一个函数把每个元素乘上了 2，另一个函数把总和算出来交回给你。

```c
#include <stdio.h>

void double_all(int a[], int n) {
    for (int i = 0; i < n; i++) {
        a[i] = a[i] * 2;
    }
}

void show_size(int* a) {
    printf("函数里 sizeof(a) 是 %zu 个字节\n", sizeof(a));
}

int sum_all(int* a, int n) {
    int total = 0;

    for (int i = 0; i < n; i++) {
        total = total + a[i];
    }

    return total;
}

int main(void) {
    int scores[] = {92, 88, 90, 76, 85};
    int count = sizeof(scores) / sizeof(scores[0]);

    printf("main 里 sizeof(scores) 是 %zu 个字节\n", sizeof(scores));
    printf("调用之前：");
    for (int i = 0; i < count; i++) {
        printf("%d ", scores[i]);
    }
    printf("\n");

    show_size(scores);
    double_all(scores, count);

    printf("调用之后：");
    for (int i = 0; i < count; i++) {
        printf("%d ", scores[i]);
    }
    printf("\n");

    printf("加起来是 %d\n", sum_all(scores, count));

    return 0;
}
```

你还是那么编、那么跑。

```bash
gcc -std=c17 -Wall -Wextra array_in_function.c -o array_in_function
./array_in_function
```

```text
main 里 sizeof(scores) 是 20 个字节
调用之前：92 88 90 76 85 
函数里 sizeof(a) 是 8 个字节
调用之后：184 176 180 152 170 
加起来是 862
```

你在 `main` 里看到的是 92、88、90、76、85，函数里每个元素乘了 2，回来以后就变成 184、176、180、152、170 了。函数改的是数组原来的格子，外面看到的就是改过以后的样子。

`sizeof` 的两行输出还说明了另一件事。`main` 里 `sizeof(scores)` 印出来的是 20 个字节，因为数组里放了五个 int。你拿 20 除以 5，每个 int 占了 4 个字节。函数里 `sizeof(a)` 只剩 8 个字节了，`a` 已经变成指针了，指针占的就是 8 个字节。

数组的大小不会跟着传进来。你在函数里只有一个地址，你读不出里面有几个元素，所以长度得另外找一个参数交进去。`count` 就是为这件事传进去的，你让函数照着它数格子，就不会数错了。

## 不该改的，别乱改

我提醒你一句。函数只打算读的地方，你别写 `*a = ...`。调用方把地址交给你，是要你把结果带回去。结果之外的东西，你别顺手改。想让类型替你保证不碰传进来的值，你用 `const` 标一下，const 的意思你在讲库的那一章会看到。

函数的参数你已经能交值、交地址、交数组了。下一章我们换个问题。数组的大小得在写代码的时候定下来，写了五个元素，它就只能装五个了。你运行时才知道要多少个，怎么办？

C 让你在运行时向系统申请一块内存，你要多少它给多少，用完了再还回去。下一章我们就去申请。
