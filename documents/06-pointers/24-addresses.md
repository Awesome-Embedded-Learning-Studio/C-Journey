---
title: "地址是什么"
description: "打印一个变量的地址，声明一个指针指着它，用星号读出它指着的值，也能顺着指针把那个值改掉。"
chapter: 24
order: 24
tags: [pointers]
difficulty: beginner
platform: host
c_standard: 17
---

# 地址是什么

上一章收尾时我说，下一章我讲地址，`&a` 拿到的就是记录那段地方的起点。这一章我把地址讲清楚，讲完你可以自己印一下 `&a` 和 `&a.score`，看看记录的字段在内存里怎么排。

你已经会用变量存一个值，把数组和 struct 里的数据装在一起，还把一段过程拆成了函数。scanf 那一章你写过 `&n`，我当时说讲到地址的时候你会看到它还能怎么用。

你走完这一章，能把变量的地址打印出来，能声明一个指着它的指针，用星号读出它的值，你也能顺着指针改掉它。

地址的数字和 gcc 的措辞会有些出入，那不是你弄错了。

## 每个变量都占住一块地方

你给变量起了名字，也让它占住了内存里的一块地方。内存是排成长长一串的字节，每个字节有自己的编号，编号从 0 一直排到了末尾。你的 `int` 占 4 个字节，也就是连着的 4 个编号，`&age` 报给你的是头一个。

scanf 那一章要你写 `&n`，要的就是它。它拿到了编号，才知道读到的数该往哪儿放。你当时照着写，其实也没人讲 `&` 拿到的是什么。现在你可以问一句：地址长什么样？

## 把编号打印出来

`&` 取到的地址能打印出来，`printf` 的 `%p` 就是给地址用的格式符，按十六进制印给你看。

```c
#include <stdio.h>

int main(void) {
    int age = 25;

    printf("age 的值是 %d\n", age);
    printf("age 占 %zu 个字节\n", sizeof(age));
    printf("age 的地址是 %p\n", (void*)&age);

    return 0;
}
```

我把示例存成了 [print_address.c](../../examples/06-pointers/24-addresses/print_address.c)，你把它拷到自己干活的目录里就行。

`%p` 要的地址类型是 `void*`，所以我在 `&age` 前面加了一次 `(void*)` 转换。

```bash
gcc -std=c17 -Wall -Wextra print_address.c -o print_address
./print_address
```

```text
age 的值是 25
age 占 4 个字节
age 的地址是 0x7fff114ab254
```

开头的 `0x` 表示这是十六进制数，你不用把它换算成十进制。

你拿到的数字多半和我的不同，两台机器上变量住的地方很少一样。

我又跑了一遍同一个程序：

```text
age 的值是 25
age 占 4 个字节
age 的地址是 0x7ffd22f8e444
```

你把同一个程序跑两次，地址就可能变了。开着地址随机化的时候，操作系统每次装程序都会给它安排一个不同的位置，别人就猜不到你的变量住在哪儿。你把它当常态就好，`age` 住的编号只在这次运行里作准。

## p 自己也是一个变量

你把 `int* p = &age;` 分层来读。这样的变量叫指针，它装着另一个变量的地址。你跑一遍就会发现，输出的四行正好一层对一行。

```c
#include <stdio.h>

int main(void) {
    int age = 25;
    int* p = &age;

    printf("&age 是 %p\n", (void*)&age);
    printf("p 里装着 %p\n", (void*)p);
    printf("p 自己住在 %p，占 %zu 个字节\n", (void*)&p, sizeof(p));
    printf("*p 读出来是 %d\n", *p);

    return 0;
}
```

示例我放在 [pointer_read.c](../../examples/06-pointers/24-addresses/pointer_read.c)。

```bash
gcc -std=c17 -Wall -Wextra pointer_read.c -o pointer_read
./pointer_read
```

```text
&age 是 0x7ffcd011637c
p 里装着 0x7ffcd011637c
p 自己住在 0x7ffcd0116380，占 8 个字节
*p 读出来是 25
```

你从前两行看到的是同一个数，`p` 里装着的就是 `age` 的地址。声明里那个 `=` 做的事，是把 `&age` 交出来的编号放进 `p`。

第三行是 `p` 自己的住址，和它装着的地址不是一个数。你看到的是两个不同的地址，`p` 自己也占了一块地方，`&p` 是它那块地方的编号。64 位的系统上，它占了 8 个字节，正好装得下一个地址的编号。

你再看第四行，读出来的是 25。星号做的是解引用，从 `p` 装着的地址出发，走到它指着的地方。走到的就是 `age`。

声明开头的 `int*` 告诉你，`p` 指着的地方放着一个 int。装地址的是 `p`，它指着的是 `age`。

## 从指针那头改掉 age

读有读的那一头，写有写的那一头。你把 `*p` 放在等号左边，星号那一头就成了落脚的地方，30 就进了 `age`。

```c
#include <stdio.h>

int main(void) {
    int age = 25;
    int* p = &age;

    printf("改之前，age 是 %d\n", age);
    *p = 30;
    printf("改之后，age 是 %d\n", age);

    return 0;
}
```

我把示例放在了 [pointer_write.c](../../examples/06-pointers/24-addresses/pointer_write.c)。

```bash
gcc -std=c17 -Wall -Wextra pointer_write.c -o pointer_write
./pointer_write
```

```text
改之前，age 是 25
改之后，age 是 30
```

`p` 其实一步也没动，变的是它指着的地方。你把 `age` 交给 `p` 之后，两条路通到的是同一块地方，你从哪一头改都作数。

## & 和 * 是一对反向操作

你写 `&age` 是从变量走到它的地址，写 `*p` 是从地址走回它指着的变量。两条路的方向正好相反，走的是同一段路：`*&age` 得到的还是 `age`，`&*p` 得到的还是 `p`。

你记成一句话：`&` 把变量换成它的地址，`*` 把地址换回它指着的变量。

你会看到声明里的星号贴着 `int`，那是类型的一部分。`*p = 30;` 里的星号站在变量前面，做的是解引用。

## 记录里的字段也挨着排

[上一章](../05-arrays-text/23-structs.md)我提过，一条记录的字段在内存里挨着排。你把 `&a` 和两个字段的地址各印一次，就看见它们的位置了。

```c
#include <stdio.h>

struct student {
    char name[20];
    int score;
};

int main(void) {
    struct student a = {"Li Lei", 92};

    printf("a 住在 %p\n", (void*)&a);
    printf("a.name 住在 %p\n", (void*)&a.name);
    printf("a.score 住在 %p\n", (void*)&a.score);

    return 0;
}
```

示例我放在 [struct_address.c](../../examples/06-pointers/24-addresses/struct_address.c)。

```bash
gcc -std=c17 -Wall -Wextra struct_address.c -o struct_address
./struct_address
```

```text
a 住在 0x7ffd05e94cc0
a.name 住在 0x7ffd05e94cc0
a.score 住在 0x7ffd05e94cd4
```

你从输出里看到，`a.name` 和 `a` 的地址相同，`a.score` 比它大了 20 个字节。名字占了 20 个字节，分数接在名字的后面，中间一个字节的空档都没有。结构体的地址和它第一个字段的地址相同，后面的字段按声明的次序往下排。

地址的具体数字每次运行都不一样，你那边看到的会和我的不同，两个字段之间差 20 个字节是不变的。

## 指针指错了地方

`age` 有地址，是因为你声明了它。`p` 里装着地址，是因为你写了 `= &age`，把编号交给了它。要是你只写 `int* p;`，不写后面的 `= &age` 呢？

`p` 声明出来了，里面装的却是内存里原来剩下来的几个字节，你也没往里放地址。它指向的地方，你根本不知道是哪儿。这时候你对 `*p` 做任何事，都是让程序顺着一个来历不明的编号去读写。

我把这段敲进临时文件 `bad_pointer.c`：

```c
#include <stdio.h>

int main(void) {
    int* p;
    *p = 30;
    printf("写进去了 %d\n", *p);
    return 0;
}
```

你别照着跑。

它是能编过的，gcc 会给你一条警告，说 `p` 没初始化就用上了：

```text
bad_pointer.c: In function 'main':
bad_pointer.c:5:8: warning: 'p' is used uninitialized [-Wuninitialized]
    5 |     *p = 30;
      |     ~~~^~~~
bad_pointer.c:4:10: note: 'p' was declared here
    4 |     int* p;
      |          ^
```

你那边 gcc 13 的措辞和引号可能不同，警告指到的行号一样。它拦不住你，程序照样编了出来，可执行文件就在你手里。我在自己电脑上跑过一次，进程当场就停了，终端只给你留了一句 Segmentation fault。

它有时候其实没做什么，只悄悄动了旁边一块你没碰过的地方，把别的变量改坏了。后一种更让你难受，程序其实没崩，你盯着输出也看不出错在哪儿。

你用指针之前，得让它指着一个有效的、真能读写的地方。它可以是 `&age` 这样一块变量的地址，也可以是往后讲数组、讲 malloc 时你拿到的地方。指针没指着地方的时候，你别用它前面的星号。

gcc 给出的警告救不了所有情况。指向已经失效的地方，gcc 一句话都不会提醒你。

你现在有了一个指着 `age` 的指针，能用 `*` 读出它的值，你也能用 `*p = 30` 把它改掉。数组是一排挨着的 `int`，指针加一会往前跨过几个字节？下一章我用指针把数组走一遍，你就看到加一跨了多远。
