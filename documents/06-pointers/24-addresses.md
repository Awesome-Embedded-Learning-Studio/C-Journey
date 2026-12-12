---
title: "地址是什么"
description: "打印一个变量的地址，声明指着它的指针，用 * 读出它指着的值，也能顺着指针把值改掉。"
chapter: 24
order: 24
tags: [pointers]
difficulty: beginner
platform: host
c_standard: 17
---

# 地址是什么

您敲下 `int age = 20;`，age 就成了内存里的一个格子。咱们问得出它安在哪一格：& 是管取地址的，%p 是管印地址的，两样凑齐了，屏幕上就是地址了。

内存是一长串的字节，每个字节有自己的编号，编号是从 0 起一路排上去的。您声明一个变量的时候，它安身占的是其中几个字节，age 占了 4 个，正好是 int 的大小，[讲类型的那一章](../02-data/06-types.md)量过它了。变量占了哪几个编号，地址答的就是它。

addresses 是本章的家，回程的头三行还是单独写出来：上一章收了工，终端停的地方还是 records，您不敲 cd 的话，addresses 就建到 records 的里面去了。

```bash
cd ~/c-journey
mkdir addresses
cd addresses
```

## 把 age 的地址印出来

请您敲进 [print_address.c](../../examples/06-pointers/24-addresses/print_address.c)，编译了跑两回：

```c
#include <stdio.h>

int main(void) {
    int age = 20;

    printf("age 装的是 %d\n", age);
    printf("age 的地址是 %p\n", (void*)&age);
    printf("一个 int 占 %zu 个字节\n", sizeof(int));
    return 0;
}
```

```terminal 编译并运行，跑两回
$ gcc -std=c17 -Wall -Wextra print_address.c -o print_address
$ ./print_address
age 装的是 20
age 的地址是 0x7ffeed3b0b24
一个 int 占 4 个字节
$ ./print_address
age 装的是 20
age 的地址是 0x7ffc0c41c7d4
一个 int 占 4 个字节
```

& 站在 age 的前头，交出来的是 age 的编号，卡片上的 0x7ffeed3b0b24 就是它交的。咱们在第 8 章的 scanf 那儿借过它（[讲输入的那一章](../02-data/08-scanf.md)），当时的白话是告诉 scanf 数要放进哪个格子，它干的就是把格子的位置报出来。%p 是占位记号里专管地址的，它认的形状是 `void*`，也就是不限定指向什么的地址，(void*) 做的就是把 int 的地址换算成 %p 认的形状。笔者试过去掉它再编，gcc 13 是一个字都不说的，不过 %p 的定义写明要的是 `void*`，也就是不限定指向什么的地址，照定义写是靠得住的。

第三行的 4 说的是 age 的个头，age 用的是挨着的 4 个编号。地址开头的 0x 是十六进制的记号，十六进制怎么算这儿不铺开，您把它当成一串编号念过去就够用了。

跑了两回，印出来的地址是两个不同的数，笔者录下的卡片上是一对，您的屏幕上多半是另外一对，因为地址每回启动的时候都会换。换的缘由照实说：现在的操作系统在程序启动的时候故意把地址随机化一下（英文资料里的名字是 ASLR），图的是让想乱写内存的程序猜不准地方。

## 指针是装地址的变量

装地址的变量有自己的名字，写出来的是“指针”。咱们把 `int* p = &age;` 分成三段来看。头一段的 int* 说的是 p 能装哪一类地址，它装的是地址，指的还得是 int 的格子。第二段的 &age 交出来的是 age 的地址。第三段的 = 把地址存进 p，存的路数跟 `int age = 20;` 是同一套。

容易忘的一层是，p 自己也是一个装地址的变量。变量是要占地方的，指针占的地方也是能问出数的，它的字节数和它安身的地址，[pointer_size.c](../../examples/06-pointers/24-addresses/pointer_size.c) 一份程序全给您印出来。请您敲进去，编译了跑：

```c
#include <stdio.h>

int main(void) {
    int age = 20;
    int* p = &age;

    printf("age 占 %zu 个字节，p 占 %zu 个字节\n", sizeof(age), sizeof(p));
    printf("age 的地址是 %p\n", (void*)&age);
    printf("p 自己的地址是 %p\n", (void*)&p);
    return 0;
}
```

```terminal 编译并运行
$ gcc -std=c17 -Wall -Wextra pointer_size.c -o pointer_size
$ ./pointer_size
age 占 4 个字节，p 占 8 个字节
age 的地址是 0x7fffb2aaf1ec
p 自己的地址是 0x7fffb2aaf1f0
$ ./pointer_size
age 占 4 个字节，p 占 8 个字节
age 的地址是 0x7fffb325d6cc
p 自己的地址是 0x7fffb325d6d0
```

卡片上 age 占的是 4 个字节，p 占了 8 个。8 的缘由在机器的位数上：笔者机器是 64 位的，地址本身的长度是 64 个二进制位，一个字节是 8 个二进制位凑起来的，64 除以 8 得的是 8，装一个地址就要 8 个字节。所以 64 位的机器上，指针的个头一律是 8 个字节，指的不管是 int 还是 struct student。

笔者录的两回里，p 自己的地址都比 age 的大 4，编译器把 p 安在了 age 的隔壁，不过格子的排法是编译器定的，C 语言没有规定过指针得住在谁的隔壁，您机器上要是隔着别的数，也是对的。[讲越界的那一章](../05-arrays-text/21-out-of-bounds.md)留过一个对不上的数，数组交给函数以后 sizeof 量出来的是 8，量的就是指针的个头，答案到这儿有了。

## *p 从地址走回格子

p 的手里装的是地址，地址怎么变回 age 里的 20？* 干的就是这个：*p 走的是 p 装的地址，到的是 age 的格子，取回来的是格子里的数。请您敲进 [pointer_read.c](../../examples/06-pointers/24-addresses/pointer_read.c)：

```c
#include <stdio.h>

int main(void) {
    int age = 20;
    int* p = &age;

    printf("p 里装的是 %p\n", (void*)p);
    printf("*p 取回来的是 %d\n", *p);
    return 0;
}
```

```terminal 编译并运行
$ gcc -std=c17 -Wall -Wextra pointer_read.c -o pointer_read
$ ./pointer_read
p 里装的是 0x7fff31b3cd8c
*p 取回来的是 20
```

头一行印的是 p 里装的地址，跟 &age 交出来的是同一个数，两条路到的是同一个格子。第二行的 *p 印出来的是 20：* 从 p 的手里接过地址，走到 age 的格子，把 20 取了回来。咱们把 & 和 * 摆在一起看，它们是一对朝相反方向走的记号，& 从变量走到它的地址，* 从地址走回的是变量。*(&age) 您分成两步看的话，& 交出去的是地址，* 拿着地址又走了回去，两步正好是抵消的，剩下的就是 age 自己。

读走的是取数的路，写走的是存数的路，存入的写法是把 *p 摆在 = 的左边。`*p = 99;` 您读起来是“往 p 指着的格子里存入 99”，p 指着的格子是 age 的，存进去的 99 落的就是 age 的格子，*p 在 = 的左边，干的就是 age 的活。请您敲进 [pointer_write.c](../../examples/06-pointers/24-addresses/pointer_write.c)：

```c
#include <stdio.h>

int main(void) {
    int age = 20;
    int* p = &age;

    printf("改之前 age 是 %d\n", age);
    *p = 99;
    printf("改之后 age 是 %d\n", age);
    return 0;
}
```

```terminal 编译并运行
$ gcc -std=c17 -Wall -Wextra pointer_write.c -o pointer_write
$ ./pointer_write
改之前 age 是 20
改之后 age 是 99
```

改之前的数是 20，改之后的数是 99，动的是 age 本尊：printf 印的名字是 age 而不是 *p，99 是从 age 那儿印出来的。[讲函数的那一章](../04-functions/16-parameters.md)留的话在这儿接上了头：想让函数改到调用的人手里的值，换的递法是把地址递进去，地址递进去以后怎么用，swap 在[讲指针做参数的那一章](26-pointer-parameters.md)等着咱们。

## 没装地址的指针用不得

指针是变量里的一种，声明管到的只是划格子，存入的活是自己的。`int* p;` 划下了格子，地址是没存进去的，没存过地址的 p，手里装的是内存里剩下的旧数。旧数拿来当地址使唤的话，*p 走到的是哪一格，谁能说得准呢？咱们拿一个会出事的程序试一回，请您存成临时文件 uninit_ptr.c，验完了就删：

```c
#include <stdio.h>

int main(void) {
    int age = 20;
    int* p;

    printf("age 的地址是 %p\n", (void*)&age);
    printf("*p 取回来的是 %d\n", *p);
    return 0;
}
```

```terminal 编译 uninit_ptr.c，警告出场
$ gcc -std=c17 -Wall -Wextra uninit_ptr.c -o uninit_ptr
uninit_ptr.c: In function ‘main’:
uninit_ptr.c:8:5: warning: ‘p’ is used uninitialized [-Wuninitialized]
    8 |     printf("*p 取回来的是 %d\n", *p);
      |     ^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
uninit_ptr.c:5:10: note: ‘p’ was declared here
    5 |     int* p;
      |          ^
```

```terminal 跑三回，每回的数都不同
$ ./uninit_ptr
age 的地址是 0x7fffd966670c
*p 取回来的是 483778688
$ echo $?
0
$ ./uninit_ptr
age 的地址是 0x7fff289eb3fc
*p 取回来的是 -526200704
$ echo $?
0
$ ./uninit_ptr
age 的地址是 0x7ffffa4e892c
*p 取回来的是 -1313791872
$ echo $?
0
```

gcc 指的是第 8 行，挂的标签是 -Wuninitialized，note 把第 5 行的声明位置也报了出来。[讲报错的那一章](../01-first-program/03-read-the-error.md)分过 error 和 warning 的分量，warning 是拦不住编译的，可它说的是真会出事的场合。笔者的沙箱是 Ubuntu 24.04 的 gcc 13.3.0，-O 是一个都没开的，警告照样冒了出来，您在自己的 gcc 13 上跑，看到的该是同一句话。

跑了三回，三回是都不炸的，印出来的却是三个不同的数。p 的旧数碰巧还是一个能当地址使的数，*p 顺着它走到的就是别人家的地方，取回来的数是什么，C 语言是不管的。照实说的话，前面印的是笔者机器上、这一回编译踩到的样子。笔者把同一个文件加了 -O1 再编再跑，程序当场就 Segmentation fault 了，退出码打出来的是 139。换了机器的话，也可能是照样不炸的：有的回取回来的是一个来历不明的数，有的回看着一切正常，像是什么都没发生过。真把 age 或者旁边的变量改坏，那是顺着野地址往里写才有的下场，这个实验里的 *p 只取数、没有往里写，所以出不了场，往里写的情形等到后面讲内存用错的章再说。C 语言管这样的情形叫未定义行为（undefined behavior），标准对下场是一个字都不担保的。[讲循环的那一章](../03-control/12-while.md)里的 no_start.c 是 int 的格子拿旧数充数，指针的格子是拿旧数充地址的，动的地方就大得多了。

::: warning 未定义行为没有担保
*p 走进一个没装过地址的指针，跑出什么样子，标准都是不担保的。笔者加 -O1 编的时候踩着的是段错误，不加优化的话多半是取回一个来历不明的数，或者看着一切正常得像什么都没发生过，换了编译器的话，换出来的样子又不一样了。
:::

地址在声明的时候就装上，写法是您见过的 `int* p = &age;`。p 从出生起就有确定的身份，手里空着的阶段短了，出事的机会也就小了。

## NULL 是什么都不指

NULL 的意思是“什么都不指”。`int* p = NULL;` 存进 p 的就是它，p 一声明就有了明确的身份，手里暂时没有地址，身份倒是清楚的。危险的动作是拿 *p 去走 NULL，所以用 *p 以前，咱们把检查做在前头。请您敲进 [null_check.c](../../examples/06-pointers/24-addresses/null_check.c)：

```c
#include <stdio.h>

int main(void) {
    int* p = NULL;

    printf("p 里装的是 %p\n", (void*)p);
    if (p != NULL) {
        printf("*p 取回来的是 %d\n", *p);
    } else {
        printf("p 什么都不指，*p 用不得\n");
    }
    return 0;
}
```

```terminal 编译并运行
$ gcc -std=c17 -Wall -Wextra null_check.c -o null_check
$ ./null_check
p 里装的是 (nil)
p 什么都不指，*p 用不得
```

卡片上 %p 把 NULL 印成了 (nil)，nil 的意思是“什么都没有”，笔者录卡用的 Ubuntu 的 libc 给 NULL 的记号是它，您看到 (nil)，认出来的就是空指针。程序走的是 if 的另一边，*p 的活儿没有轮上。判断的写法是 `if (p != NULL)`，p 的手里真有地址才走 *p，往后凡是接住一个可能不指东西的指针，检查就照 `if (p != NULL)` 的样子做。到[讲动态内存的那一章](27-malloc.md)申请内存的时候，malloc 交回来的是不是 NULL，看的也是同一道检查。

## 记录的字段挨着排

[上一章](../05-arrays-text/23-structs.md)排好的成绩表里，一条记录的几个字段是挨着住的，挨着住的是哪几个编号，把地址印出来就看见了。struct student 的定义照旧，请您敲进 [record_address.c](../../examples/06-pointers/24-addresses/record_address.c)：

```c
#include <stdio.h>

struct student {
    char name[20];
    int score;
};

int main(void) {
    struct student a = {"Li Lei", 92};

    printf("整条记录的地址是 %p\n", (void*)&a);
    printf("name 的地址是 %p\n", (void*)&a.name);
    printf("score 的地址是 %p\n", (void*)&a.score);
    printf("两个地址隔着 %ld 个字节\n", (long)((char*)&a.score - (char*)&a.name));
    printf("整条记录占 %zu 个字节，name 占 %zu，score 占 %zu\n", sizeof(a), sizeof(a.name),
           sizeof(a.score));
    return 0;
}
```

```terminal 编译并运行
$ gcc -std=c17 -Wall -Wextra record_address.c -o record_address
$ ./record_address
整条记录的地址是 0x7ffc17945810
name 的地址是 0x7ffc17945810
score 的地址是 0x7ffc17945824
两个地址隔着 20 个字节
整条记录占 24 个字节，name 占 20，score 占 4
$ ./record_address
整条记录的地址是 0x7ffcd56618e0
name 的地址是 0x7ffcd56618e0
score 的地址是 0x7ffcd56618f4
两个地址隔着 20 个字节
整条记录占 24 个字节，name 占 20，score 占 4
```

咱们把头两个地址对一下，它们是一个字都不差的：一条记录的地址就是它头一个字段的地址，&a 印的是它，&a.name 印的也是它。score 的地址比 name 的大 20，20 正好是 name 占的字节数，name 的 20 个字节走完，score 一步就接了上来，中间是紧挨着的，没有垫的空档。

咱们看卡片的第四行，隔着 20 个字节是它自己算出来的：地址相减减出来的是隔着几个同类型的东西，两个地址都换成 char* 以后再减，数的就是字节数，char 的个头是 1 个字节，减一步走的就是一个字节。这行的 %ld 是印 long 用的占位记号，long 装得下比 int 更宽的整数，外面套的 (long) 做的是把相减出来的结果换成普通的整数，%ld 印的就是换好的这个数。地址的减法这儿只是开了个头，[讲指针指向数组的那一章](25-pointer-and-array.md)还会接着算。

最后一行报的是三个大小：整条占的是 24，name 占的是 20，score 占的是 4，20 加上 4 加出来的是 24，整条记录里是没有零碎的。有的结构体会在字段的中间垫进空档，为的是让每个字段都站在整数倍的编号上，student 的定义里没垫，name 和 score 是贴着住的，卡片上印的就是凭据。笔者跑了两回，地址开头的一段是回回换的，score 比 name 大的 20 是一回都没变过的。多跑上几回的话，一直变下去的是地址，一直不变的是 20 的差数。

## 一个 int、一个 char、一条记录，各自的地址和大小

请您新建一个程序，声明一个 int、一个 char、一条 struct student 的记录，三个的地址和大小都印出来，跑了还不止一回，把回回一样的数和回回变的数分开说清楚。%zu 印的是大小，%p 印的是地址，路数全是本章练过的。印出来的地址是您自己的，大小的样子该是下面这样的：

```text
int 的地址是 0x7ffec1cd3f0c，占 4 个字节
char 的地址是 0x7ffec1cd3f0b，占 1 个字节
struct student 的地址是 0x7ffec1cd3f10，占 24 个字节
```

::: details 参考答案
答案的源文件是 [ex1_addresses_sizes.c](../../examples/06-pointers/24-addresses/ex1_addresses_sizes.c)，咱们把三个格子装进了一份程序：

```c
#include <stdio.h>

struct student {
    char name[20];
    int score;
};

int main(void) {
    int n = 7;
    char c = 'A';
    struct student a = {"Li Lei", 92};

    printf("int 的地址是 %p，占 %zu 个字节\n", (void*)&n, sizeof(n));
    printf("char 的地址是 %p，占 %zu 个字节\n", (void*)&c, sizeof(c));
    printf("struct student 的地址是 %p，占 %zu 个字节\n", (void*)&a, sizeof(a));
    return 0;
}
```

```terminal 编译并运行
$ gcc -std=c17 -Wall -Wextra ex1_addresses_sizes.c -o ex1_addresses_sizes
$ ./ex1_addresses_sizes
int 的地址是 0x7ffec1cd3f0c，占 4 个字节
char 的地址是 0x7ffec1cd3f0b，占 1 个字节
struct student 的地址是 0x7ffec1cd3f10，占 24 个字节
$ ./ex1_addresses_sizes
int 的地址是 0x7ffccfb5829c，占 4 个字节
char 的地址是 0x7ffccfb5829b，占 1 个字节
struct student 的地址是 0x7ffccfb582a0，占 24 个字节
```

您跑两回的话，大小是回回一样的，int 的 4、char 的 1、student 的 24，两回是同一组的数。大小是编译的时候定下来的，笔者的机器上它回回是同一个数，换了机器的话，数本身也可能是要换的。地址倒是回回变的，两回启动拿到的是两批编号，变的缘由还是地址随机化。
:::

您把 p 领到数组的地址上以后，p + 1 一步跨过的就不止 1 个字节了。
