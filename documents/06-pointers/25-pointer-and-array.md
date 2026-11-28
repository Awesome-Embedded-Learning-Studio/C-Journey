---
title: "指针指向数组"
description: "让一个指针指向数组开头，用它取值、求和，量一量加一跨过几个字节，说清它和下标是同一种写法。"
chapter: 25
order: 25
tags: [pointers, arrays]
difficulty: beginner
platform: host
c_standard: 17
---

# 指针指向数组

上一章你声明过指针，用 `&` 取过变量的地址，用 `*` 读过指针指着的格子。这一章我把指针挪到数组头上：`int a[4]` 开出来的一排 int 挨着放，`int* p = a;` 里的 p 就指到了头一格。

这一章你拿一个指针把数组从头走到尾，你会量出加一跨过几个字节，你也会看见 `p[2]` 和 `*(p + 2)` 落在同一格上。

你每跑一次，拿到的地址都不一样，你跑出来的数字和我的对不上，是正常的。

## 数组名就是头一格的地址

我开一个装四个 int 的数组，把 a、`&a[0]` 和 p 三个地址都印了出来。`int* p = a;` 右边的 `&` 我没有写，p 拿到的还是头一格的位置。

```c
#include <stdio.h>

int main(void) {
    int a[4] = {10, 20, 30, 40};
    int* p = a;

    printf("a 从 %p 开始\n", (void*)a);
    printf("&a[0] 是 %p\n", (void*)&a[0]);
    printf("p 里装的是 %p\n", (void*)p);
    printf("a 和 &a[0] 相等吗：%s\n", a == &a[0] ? "相等" : "不相等");

    return 0;
}
```

整个文件我存成了 [array_address.c](../../examples/06-pointers/25-pointer-and-array/array_address.c)，你编出来跑一遍：

```bash
gcc -std=c17 -Wall -Wextra array_address.c -o array_address
./array_address
```

```text
a 从 0x7ffeb3630ff0 开始
&a[0] 是 0x7ffeb3630ff0
p 里装的是 0x7ffeb3630ff0
a 和 &a[0] 相等吗：相等
```

我印出来的三行地址一模一样。数组名 a 进了表达式以后，编译器会把它换成头一个元素的地址，交出来的就是一个指着 `a[0]` 的指针，p 接住的正是它。

## p[2] 和 *(p + 2) 是同一格

你拿到指针以后，取一个元素就有两种写法了。我用下标取一次，换成星号和加法又取了一次，再把 `a[2]` 印出来对了一遍。

```c
#include <stdio.h>

int main(void) {
    int a[5] = {10, 20, 30, 40, 50};
    int* p = a;

    printf("a[2] 是 %d\n", a[2]);
    printf("p[2] 是 %d\n", p[2]);
    printf("*(p + 2) 是 %d\n", *(p + 2));

    return 0;
}
```

整个文件我存成了 [subscript_vs_star.c](../../examples/06-pointers/25-pointer-and-array/subscript_vs_star.c)，你还是那样编、那样跑：

```bash
gcc -std=c17 -Wall -Wextra subscript_vs_star.c -o subscript_vs_star
./subscript_vs_star
```

```text
a[2] 是 30
p[2] 是 30
*(p + 2) 是 30
```

我印出来的三个数都是 30。编译器把 `p[2]` 算成了 `*(p + 2)`，下标只是指针算术的另一种写法，两种写法算的是同一个地址，读的也是同一格。

你自己写 `a[2]`，编译器照样把它算成了 `*(a + 2)`。

## 加一跨过了几个字节

指针加一挪的是整整一格，跨过几个字节由它指的类型定。我用 int 数组和 char 数组各试了一遍，把 p 和 p + 1 的地址都印了出来，然后把两个地址按字节减了一下。

```c
#include <stdio.h>

int main(void) {
    int a[4] = {10, 20, 30, 40};
    int* pi = a;
    char text[] = "abcd";
    char* pc = text;

    printf("int 指针 pi 在 %p，pi + 1 在 %p\n", (void*)pi, (void*)(pi + 1));
    printf("两个地址差 %td 个字节\n", (char*)(pi + 1) - (char*)pi);
    printf("char 指针 pc 在 %p，pc + 1 在 %p\n", (void*)pc, (void*)(pc + 1));
    printf("两个地址差 %td 个字节\n", (pc + 1) - pc);
    printf("sizeof(int) 是 %zu，sizeof(char) 是 %zu\n", sizeof(int), sizeof(char));

    return 0;
}
```

整个文件我存成了 [pointer_step.c](../../examples/06-pointers/25-pointer-and-array/pointer_step.c)，你编出来跑一遍：

```bash
gcc -std=c17 -Wall -Wextra pointer_step.c -o pointer_step
./pointer_step
```

```text
int 指针 pi 在 0x7ffe920e01d0，pi + 1 在 0x7ffe920e01d4
两个地址差 4 个字节
char 指针 pc 在 0x7ffe920e01e3，pc + 1 在 0x7ffe920e01e4
两个地址差 1 个字节
sizeof(int) 是 4，sizeof(char) 是 1
```

你在两边都写加一，看到的 int 差是 4 个字节，char 差的是 1 个字节。为什么不一样？指针的加法以它指的元素为单位，加一就往前挪了一个元素。int 占了四个字节，它的一格就是四个字节，char 只占了一个字节，它的一格也就是一个字节。

`sizeof(int)` 印出来的数是 4，和上面地址差的那个 4 对得上。地址差算的是字节数，指针加一跨的也是字节数，两边量的是同一件事。你想知道下一个元素落在哪，加一就够了，sizeof 那个乘法编译器已经做好了。

## 拿指针把数组走一遍

我写了两版求和的代码：一版用下标取数，另一版让指针一路走了下去。指针那版是这样的：

```c
#include <stdio.h>

int main(void) {
    int a[5] = {10, 20, 30, 40, 50};
    int* p = a;
    int total = 0;

    for (int i = 0; i < 5; i++) {
        total += *p;
        p++;
    }

    printf("总和是 %d\n", total);

    return 0;
}
```

整个文件我存成了 [sum_pointer.c](../../examples/06-pointers/25-pointer-and-array/sum_pointer.c)，下标那版我存成了 [sum_index.c](../../examples/06-pointers/25-pointer-and-array/sum_index.c)。你两个都编出来再各跑一遍：

```bash
gcc -std=c17 -Wall -Wextra sum_index.c -o sum_index
gcc -std=c17 -Wall -Wextra sum_pointer.c -o sum_pointer
./sum_index
./sum_pointer
```

```text
总和是 150
总和是 150
```

第一行是下标那版印的，第二行是指针那版印的，两版算出来的和一模一样。你看下标那版，它的格子号就是 i，指针那版干的活有两样：读出 `*p` 加进 total、再把 p 加一。

指针那版每转一圈都往前走了一格，它转到第五圈的时候，p 已经站到数组后面去了。你的循环停下来的时候也是这样，再拿它取一次值就越界了。讲下标越界的那一章里，你见过越界读写会出什么事，指针自己是不数格子的，走过头了它也不吭声。

## 数组名不能赋值

你也许想问：能不能把 p 赋给 a？我把这个程序敲进一个临时文件试了试，gcc 直接拦了下来。

```c
#include <stdio.h>

int main(void) {
    int a[3] = {1, 2, 3};
    int* p = a;

    a = p;
    printf("%d\n", a[0]);

    return 0;
}
```

```text
assign_array.c: In function 'main':
assign_array.c:7:7: error: assignment to expression with array type
    7 |     a = p;
      |       ^
```

你文件叫什么、报错落在第几行，和我的会不一样，不同版本的 gcc 措辞也会差几个字，总的意思是一样的。

报错的意思是这个位置不能放数组名。数组名的确是个地址，可它不是变量：编译器没给 a 分一块存地址的地方，a 就是那排格子本身的名字。p 就不一样了，在 64 位的机器上它占了 8 个字节，装哪个地址由你说了算。

你拿 sizeof 分别量一下 a 和 p，差别就看出来了。`sizeof(a)` 给出的是整个数组占的字节数，`sizeof(p)` 给出的是一个地址占的字节数。

```c
#include <stdio.h>

int main(void) {
    int a[4] = {10, 20, 30, 40};
    int* p = a;

    printf("sizeof(a) 是 %zu\n", sizeof(a));
    printf("sizeof(p) 是 %zu\n", sizeof(p));

    return 0;
}
```

整个文件我存成了 [sizeof_array_name.c](../../examples/06-pointers/25-pointer-and-array/sizeof_array_name.c)，你编出来跑：

```bash
gcc -std=c17 -Wall -Wextra sizeof_array_name.c -o sizeof_array_name
./sizeof_array_name
```

```text
sizeof(a) 是 16
sizeof(p) 是 8
```

数组名代表的是整排格子，指针变量里只装了一个地址。所以你 `sizeof(a)` 拿到 16，四个 int 正好占了 16 个字节。你在 64 位的机器上跑 `sizeof(p)`，拿到的是 8，因为 p 自己占了 8 个字节，跟它装的是谁没关系。

眼下我的指针都在 main 里打转，数组也在同一个函数里声明了。下一章我把指针当参数交给函数，函数拿到的只是一个地址，整个数组的每一格它都够得着。这里有一个容易忘的地方：sizeof 在函数里再也算不出数组的长度了，因为数组传进去的时候已经变成了一个指针。
