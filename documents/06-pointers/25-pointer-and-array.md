---
title: "指针指向数组"
description: "解释指针加 1 走过多远，用指针遍历数组，说出数组交给函数以后长度为什么丢了。"
chapter: 25
order: 25
tags: [pointers]
difficulty: beginner
platform: host
c_standard: 17
---

# 指针指向数组

[讲地址的那一章](24-addresses.md)收尾的时候留了半句话，说 p + 1 一步跨过的就不止 1 个字节了。那到底是几呢？猜是猜不出来的，咱们把它印出来看一眼。试验的材料是现成的：数组的格子是一格挨一格排下去的，p 指到的是排头，p + 1 落到了哪儿，一印就现出来了。

pointer-array 是本章的家。上一章收了工以后，咱们手里的终端还停在 addresses 里，所以回程的头三行单独写出来，省得您回手一敲，pointer-array 就建到了 addresses 的里面去。

```bash
cd ~/c-journey
mkdir pointer-array
cd pointer-array
```

## 数组名是头一个格子的地址

数组的名字在 C 语言里是个多面手，站进 %p 的位置的时候，交出来的是排头的地址。请您敲进 [array_address.c](../../examples/06-pointers/25-pointer-and-array/array_address.c)：

```c
#include <stdio.h>

int main(void) {
    int scores[5] = {78, 92, 85, 66, 41};

    printf("scores     交出来的是 %p\n", (void*)scores);
    printf("&scores[0] 交出来的是 %p\n", (void*)&scores[0]);
    printf("&scores[1] 交出来的是 %p\n", (void*)&scores[1]);
    printf("sizeof 量整排量的是 %zu 个字节\n", sizeof(scores));
    return 0;
}
```

```terminal 编译并运行，跑两回
$ gcc -std=c17 -Wall -Wextra array_address.c -o array_address
$ ./array_address
scores     交出来的是 0x7ffc5cf6f870
&scores[0] 交出来的是 0x7ffc5cf6f870
&scores[1] 交出来的是 0x7ffc5cf6f874
sizeof 量整排量的是 20 个字节
$ ./array_address
scores     交出来的是 0x7ffe1eef6080
&scores[0] 交出来的是 0x7ffe1eef6080
&scores[1] 交出来的是 0x7ffe1eef6084
sizeof 量整排量的是 20 个字节
```

头两行印的是同一个数：数组名 scores 站进 %p 的位置，交出来的地址跟 &scores[0] 是同一个，排头住的正是 scores[0]，数组名指的就是它。第三行的 &scores[1] 比 &scores[0] 大 4，一个 int 占的是 4 个字节，第二格的编号比第一格的晚 4，跟 &age 和它的邻居是一个排法。笔者跑了两回，回回差的是 4，开头的一串倒是回回换的，缘由还是上一章说过的地址随机化。

末一行的 20，笔者拿它当要紧的证人：sizeof 量的是整排，整排的 20 个字节是 5 个 int 排出来的，数组名本身是算不上指针的。指针是装地址的变量，占的是 8 个字节，数组的身子里装的是 5 个成绩。不过数组名一进表达式，换上的就是排头的地址，%p 印它的时候，函数收它的时候，收到的都是排头的地址，所以数组名在大多数场合就是首元素的地址。sizeof 的位置是个例外，它量的是数组本身。&scores 也要提一句：&scores 指的是整排，&scores + 1 一步就跨过整排了。&scores[0] 指的是头一个格子，加 1 只跨过一格的宽度。您拿 %p 印它们，印出来的数倒是一模一样的。

## p + 1 走过一个元素

排头看清楚了，现在轮到 p 上场了。请您敲进 [pointer_step.c](../../examples/06-pointers/25-pointer-and-array/pointer_step.c)：

```c
#include <stdio.h>

int main(void) {
    int scores[4] = {10, 20, 30, 40};
    char word[4] = "abc";
    int* p = scores;
    char* q = word;

    printf("p     是 %p\n", (void*)p);
    printf("p + 1 是 %p\n", (void*)(p + 1));
    printf("p + 2 是 %p\n", (void*)(p + 2));
    printf("p + 3 是 %p\n", (void*)(p + 3));
    printf("q     是 %p\n", (void*)q);
    printf("q + 1 是 %p\n", (void*)(q + 1));
    printf("q + 2 是 %p\n", (void*)(q + 2));
    return 0;
}
```

```terminal 编译并运行，跑两回
$ gcc -std=c17 -Wall -Wextra pointer_step.c -o pointer_step
$ ./pointer_step
p     是 0x7ffe686249c0
p + 1 是 0x7ffe686249c4
p + 2 是 0x7ffe686249c8
p + 3 是 0x7ffe686249cc
q     是 0x7ffe686249d4
q + 1 是 0x7ffe686249d5
q + 2 是 0x7ffe686249d6
$ ./pointer_step
p     是 0x7ffd94093cc0
p + 1 是 0x7ffd94093cc4
p + 2 是 0x7ffd94093cc8
p + 3 是 0x7ffd94093ccc
q     是 0x7ffd94093cd4
q + 1 是 0x7ffd94093cd5
q + 2 是 0x7ffd94093cd6
```

咱们看卡片，四个 p 是同一次运行里的：p 站的是排头，p + 1 大了 4，p + 2 大了 8，p + 3 大了 12，一步走的是 4 个字节。4 不是凑巧的数，int 的一个元素占的是 4 个字节，指针加 1 加的是“一个元素”的距离，int 的一步是 4 个字节。下面的三行是 char 的：q 站的是排头，q + 1 只大了 1，q + 2 大了 2，char 的一个元素占的是 1 个字节，加 1 走的就是 1 个字节。

笔者录下来的两回是两组数，开头的一串换了，每一步的距离倒是没变的。加 1 的单位既然是元素，加 2 加的就是两个元素，加 i 加的就是 i 个元素，回头算下标的时候用的正是它。char 指针的这套步子在[讲字符串的那一章](../05-arrays-text/22-strings.md)有现成的用处，收尾记号的循环换成指针写是 `for (char* p = s; *p != '\0'; p = p + 1)`，认得这个样子就够用了。

## *(p + i) 和 p[i] 是一回事

p + i 到的是哪个格子，拿 * 走进去取数就知道了。scores[i] 取的和 *(p + i) 取的是不是同一个，卡片一比就比出来了。请您敲进 [subscript_vs_star.c](../../examples/06-pointers/25-pointer-and-array/subscript_vs_star.c)：

```c
#include <stdio.h>

int main(void) {
    int scores[5] = {78, 92, 85, 66, 41};
    int* p = scores;

    for (int i = 0; i < 5; i = i + 1) {
        printf("scores[%d] 是 %d，*(p + %d) 也是 %d\n", i, scores[i], i, *(p + i));
    }
    return 0;
}
```

```terminal 编译并运行
$ gcc -std=c17 -Wall -Wextra subscript_vs_star.c -o subscript_vs_star
$ ./subscript_vs_star
scores[0] 是 78，*(p + 0) 也是 78
scores[1] 是 92，*(p + 1) 也是 92
scores[2] 是 85，*(p + 2) 也是 85
scores[3] 是 66，*(p + 3) 也是 66
scores[4] 是 41，*(p + 4) 也是 41
```

五行是一一对应的：scores[2] 取到的是 85，*(p + 2) 取到的也是 85，咱们把两种写法比一比，到的是同一个格子。方括号的底细其实不长，p[i] 是 *(p + i) 的简写，编译器拿到的是 p[i]，翻成 *(p + i) 再去取数的话，走的是同一条路。所以用数组名写下标、用指针写下标，到内存里去的也是同一条路，p 装的是排头的地址，p + i 到的就是第 i 个元素的格子。

<LessonLab kind="pointer-array" />

## 用指针把数组走一遍

遍历的活指针也能接：p 的起点是排头，一步一步地往前加，停的地方是排尾的下一格。排尾的下一格是 scores + count，count 装的是格数，[讲数组的那一章](../05-arrays-text/20-arrays.md)的 sizeof 相除算过它了。请您敲进 [walk_pointer.c](../../examples/06-pointers/25-pointer-and-array/walk_pointer.c)：

```c
#include <stdio.h>

int main(void) {
    int scores[5] = {78, 92, 85, 66, 41};
    int count = sizeof(scores) / sizeof(scores[0]);

    for (int* p = scores; p != scores + count; p = p + 1) {
        printf("%d\n", *p);
    }
    return 0;
}
```

```terminal 编译并运行
$ gcc -std=c17 -Wall -Wextra walk_pointer.c -o walk_pointer
$ ./walk_pointer
78
92
85
66
41
```

循环的条件，咱们念一遍的话，写出来的是 `p != scores + count`，等 p 到了排尾的下一格，条件不成立了，循环收了场。取数用的是 *p，p 加过了，格子也跟着换掉了，五个成绩全印了出来。i 循环和指针循环走的是同一排格子，i 加 1 到的是下一个下标，p 加 1 到的是下一个地址，* 把地址变成格子里的数。

## 数组交给函数，sizeof 量的是指针

[讲越界的那一章](../05-arrays-text/21-out-of-bounds.md)留过一个对不上的数：数组递进函数以后 sizeof 量出来的是 8，跟整排的字节数对不上。8 是指针的个头，这半笔[讲地址的那一章](../06-pointers/24-addresses.md)已经结了，还没结的是另一半，就是函数手里为什么只剩地址。咱们把量大小的活搬进函数里试。请您把下面的程序敲进一个临时文件，存成的文件名是 array_in_function.c：

```c
#include <stdio.h>

void measure_in_function(int scores[]) {
    printf("函数里 sizeof 量的是 %zu\n", sizeof(scores));
}

int main(void) {
    int scores[10] = {78, 92, 85, 66, 41, 90, 73, 55, 88, 62};

    printf("main 里 sizeof 量的是 %zu\n", sizeof(scores));
    measure_in_function(scores);
    return 0;
}
```

```terminal 编译并运行
$ gcc -std=c17 -Wall -Wextra array_in_function.c -o array_in_function
array_in_function.c: In function ‘measure_in_function’:
array_in_function.c:4:48: warning: ‘sizeof’ on array function parameter ‘scores’ will return size of ‘int *’ [-Wsizeof-array-argument]
    4 |     printf("函数里 sizeof 量的是 %zu\n", sizeof(scores));
      |                                                ^
array_in_function.c:3:30: note: declared here
    3 | void measure_in_function(int scores[]) {
      |                          ~~~~^~~~~~~~
main 里 sizeof 量的是 40
函数里 sizeof 量的是 8
```

编译的时候看到警告是意料之中的，gcc 这回是替咱们把话挑明了的：警告说的是 sizeof 用在了数组的参数上，量出来的会是 int 指针的大小，note 把参数声明的地方也指了出来。卡片上的两个数摆在一块儿：main 里量的是 40，10 个 int 合起来的是 40 个字节，函数里量的是 8，8 是一个指针的个头。

缘由是咱们开头说过的换法：数组名递进函数的时候，递过去的其实是排头的地址，函数手里接住的是一个 int* 的指针，它自己不知道后头跟着的一排有多长。sizeof 量的是手里的东西，指针量出来的是 8，整排的 40 是量不出来的，因为递过去的根本就不是整排，函数手里有的只是排头的地址。所以长度要咱们自己带，格数占的是另一个参数，递的时候跟着数组一块儿过去，[讲越界的那一章](../05-arrays-text/21-out-of-bounds.md)的 find 收的就是长度，路数到这儿全接上了。

看见这个警告的时候，咱们该想起的就是长度没递进去。往后凡是把数组递给函数的场合，参数里都留一个格数的位置，[讲越界的那一章](../05-arrays-text/21-out-of-bounds.md)的 find，参数里留了一个放格数的位置，都是这么写的。

## 不用 [] 求一组数的和

请您新建一个程序，装一组数的数组声明好，加法用的全是指针，取格子求和的那一步不许带方括号，printf 印的得是总和。声明数组和用 sizeof 量大小的时候不在此限，照用的还是方括号。数组给您备好了，预期的总和是 452：

```c
int scores[6] = {78, 92, 85, 66, 41, 90};
```

```text
总和是 452
```

::: details 参考答案
答案的源文件是 [ex1_pointer_sum.c](../../examples/06-pointers/25-pointer-and-array/ex1_pointer_sum.c)，路数跟咱们在 walk_pointer 走过的是同一套：

```c
#include <stdio.h>

int main(void) {
    int scores[6] = {78, 92, 85, 66, 41, 90};
    int count = sizeof(scores) / sizeof(scores[0]);
    int sum = 0;

    for (int* p = scores; p != scores + count; p = p + 1) {
        sum = sum + *p;
    }
    printf("总和是 %d\n", sum);
    return 0;
}
```

```terminal 编译并运行
$ gcc -std=c17 -Wall -Wextra ex1_pointer_sum.c -o ex1_pointer_sum
$ ./ex1_pointer_sum
总和是 452
```

咱们让 p 从排头出发，条件查的是排尾的下一格，sum 攒的是 *p 取回来的数，攒的次数跟格数一样多，走到排尾的时候，452 就出来了。
:::

数组递到函数手里的时候，咱们到手的就只剩 8 了，格数是地址里查不出来的。
