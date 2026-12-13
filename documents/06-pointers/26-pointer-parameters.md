---
title: "指针做参数"
description: "写交换两个数的函数，说清为什么必须传地址，用指针把结果带出函数，用 const 承诺不改。"
chapter: 26
order: 26
tags: [pointers]
difficulty: beginner
platform: host
c_standard: 17
---

# 指针做参数

咱们想把两个数换一换的时候，函数的老招儿是不灵的：[讲函数的那一章](../04-functions/16-parameters.md)留过话，递进函数的数是一份拷贝，改拷贝改不到原来的。要换的是 x 和 y 本尊，递拷贝是办不成的，能办成的路只剩一条，走的是把地址递进去。

试的办法是老路数，拿一个换不动的版本跟一个换得动的版本对照。pointer-args 是本章的家。上一章收了工，咱们手里的终端还停在 pointer-array 里，头三行回程是单独写出来的，您直接敲的话，新文件夹会落进 pointer-array 的里面去。

```bash
cd ~/c-journey
mkdir pointer-args
cd pointer-args
```

## 按值递的 swap 换不动

头一个版本把 swap 写成了收 int 的样子，照的是第 16 章试拷贝的路数。请您存一个临时文件 swap_broken.c，验完了就删：

```c
#include <stdio.h>

void swap(int a, int b) {
    int tmp = a;
    a = b;
    b = tmp;
}

int main(void) {
    int x = 3;
    int y = 8;

    swap(x, y);
    printf("换过以后 x 是 %d，y 是 %d\n", x, y);
    return 0;
}
```

```terminal 编译并运行，数没换
$ gcc -std=c17 -Wall -Wextra swap_broken.c -o swap_broken
$ ./swap_broken
换过以后 x 是 3，y 是 8
```

笔者录下来的卡片上，编译是一声不吭的，跑起来也是安安静静的，x 和 y 还是原来的 3 和 8。函数手里的 a 和 b 是递进来的一份拷贝，tmp 换的是拷贝的值，函数退场的时候，拷贝就没了，main 手里的 x 和 y 从头到尾没被碰过。第 16 章试过一回的事，swap 又试了一回，下场是一样的，所以换得动的路只有把地址递进去。

## 地址递进去，swap 就换得动了

换得动的版本把参数改成了指针，函数收的是两份地址。请您敲进 [swap.c](../../examples/06-pointers/26-pointer-parameters/swap.c)，文件名是定好了的：

```c
#include <stdio.h>

void swap(int* a, int* b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

int main(void) {
    int x = 3;
    int y = 8;

    printf("换之前 x 是 %d，y 是 %d\n", x, y);
    swap(&x, &y);
    printf("换之后 x 是 %d，y 是 %d\n", x, y);
    return 0;
}
```

```terminal 编译并运行
$ gcc -std=c17 -Wall -Wextra swap.c -o swap
$ ./swap
换之前 x 是 3，y 是 8
换之后 x 是 8，y 是 3
```

咱们把两边的格子画出来，a 和 b 是两个装地址的格子，箭头走回去的是 main 的 x 和 y：

```mermaid
flowchart LR
    x["main 的格子 x，装着 3"]
    y["main 的格子 y，装着 8"]
    a["swap 的形参 a，装着 x 的地址"]
    b["swap 的形参 b，装着 y 的地址"]
    a -- "*a 走回 x" --> x
    b -- "*b 走回 y" --> y
```

a 和 b 是两份拷贝的形参，可是拷贝里装的是地址，顺着地址够得着的是 x 和 y 本尊，写回本尊的手法咱们在[讲地址的那一章](24-addresses.md)就拿 pointer_write.c 练熟了。那一章的中间留过话，说 swap 在讲指针做参数的这一章等着咱们，现在它算是到了。函数里的三行是换的手法：*a 取回来的是 x 的数，tmp 存的是它，*a = *b 把 y 的数存进 x 的格子，*b = tmp 把 x 的旧数存进 y 的格子，三步走完了，两个格子里的数对调了位子。不过的话，要是换成自己换自己的写法，swap 的三步就全落在同一格上了，会走出个什么样的结果，您把那三步在纸上走一遍就见分晓。函数退场的时候，a 和 b 没了，x 和 y 的新数是留在原地的，printf 印出来的就是换过的。第 16 章留的话到这儿兑了现，想让函数改到原来的值，换的递法就是把地址递进去。

## 一个函数带出两个结果

return 交回来的是区区一个数，商和余数要一起出的时候，return 就不够用了。指针参数补的正是这个位，格子是咱们递进去的，函数把要交的结果往里存就是了。请您敲进 [div_mod.c](../../examples/06-pointers/26-pointer-parameters/div_mod.c)：

```c
#include <stdio.h>

int divide(int total, int per, int* remainder) {
    *remainder = total % per;
    return total / per;
}

int main(void) {
    int quotient = 0;
    int remainder = 0;

    quotient = divide(17, 5, &remainder);
    printf("17 除以 5，商是 %d，余数是 %d\n", quotient, remainder);
    return 0;
}
```

```terminal 编译并运行
$ gcc -std=c17 -Wall -Wextra div_mod.c -o div_mod
$ ./div_mod
17 除以 5，商是 3，余数是 2
```

咱们看见的是一个函数走了两条交数的路：商是 return 交回来的，余数是由指针带出去的，*remainder 指着 main 递进来的格子，total % per 一算完就存进去了。交结果的写法，第 16 章预告过的名字，到这儿见着真身了，C 语言管它叫的是“输出参数”，结果是从调用的人的格子里出来的，return 上走的只有商。函数要改调用的人手里的指针本身的话，递过去的就得是指针的地址，那样的参数后面用到的时候再展开。

## scanf 的 & 回头再看一次

scanf 的参数里一直写着 &，当时借它的白话是告诉 scanf 数要放进哪个格子，咱们现在能把话说全了。`scanf("%d", &age)` 递过去的是 age 的地址，scanf 拿着的是地址，把读到的数写进 age 的格子，它改的是本尊，所以 main 里 age 是真的变了。要是把 age 直接递给它的话，scanf 手里就只有一个拷贝来的值，连个能写的地址都没有，读进来的数是没处存的，age 是一点都不会变的。scanf 是输出参数的老前辈，第 8 章用着它的时候，输出参数这个名字是还没有的。

## 数组递进函数，改得到的是本尊

数组的待遇跟单个 int 不一样，递进函数的数组是能被改到的。请您敲进 [array_change.c](../../examples/06-pointers/26-pointer-parameters/array_change.c)：

```c
#include <stdio.h>

void add_five(int scores[], int length) {
    for (int i = 0; i < length; i = i + 1) {
        scores[i] = scores[i] + 5;
    }
}

int main(void) {
    int scores[4] = {10, 20, 30, 40};

    add_five(scores, 4);
    printf("%d %d %d %d\n", scores[0], scores[1], scores[2], scores[3]);
    return 0;
}
```

```terminal 编译并运行
$ gcc -std=c17 -Wall -Wextra array_change.c -o array_change
$ ./array_change
15 25 35 45
```

笔者把两回实验摆在了一块儿，改得动的缘由是上一章立过的换法：数组名递进函数，递的是排头的地址，add_five 手里的 scores 指的是 main 的那排格子，scores[i] 改的是本尊，四格走完的时候，15、25、35、45 是函数改出来的。单个 int 就没这样的待遇，递过去的是一份拷贝，所以 swap 那儿写的是 &x，地址是补递进去的。递的是同一个动作，数组装的一批数改得动，单个的 int 改不动，您把两张卡片对着看就分清了。

## 整条记录递地址，拷贝就免了

结构体的个头大，按值递拷的是整条，指针递的是 8 个字节的地址，搬的东西轻多了。[讲记录的那一章](../05-arrays-text/23-structs.md)留过话，说想让函数改到原来的记录，递的法子就得换一种，copy_argument.c 里改不动的抄本，到这儿就免了。参数里挂着的 const 是个什么，下一节就有它的白话。请您敲进 [print_student.c](../../examples/06-pointers/26-pointer-parameters/print_student.c)：

```c
#include <stdio.h>

struct student {
    char name[20];
    int score;
};

void print_record(const struct student* p) {
    printf("%s：%d\n", p->name, p->score);
}

int main(void) {
    struct student a = {"Li Lei", 92};

    print_record(&a);
    printf("整条记录占 %zu 个字节，递过去的指针占 %zu 个字节\n", sizeof(a),
           sizeof(struct student*));
    return 0;
}
```

```terminal 编译并运行
$ gcc -std=c17 -Wall -Wextra print_student.c -o print_student
$ ./print_student
Li Lei：92
整条记录占 24 个字节，递过去的指针占 8 个字节
```

递的东西轻了一多半：整条记录占的是 24 个字节，指针占的是 8 个。print_record 里站了个新面孔 p->name，写全了它是 (*p).name，头一步拿 * 从地址走到整条记录，第二步用点取出来的是字段，C 语言把这两步打包成了尖头，念的时候咱们念“p 走到记录，取 name”，资料里也常见的是“p 箭头 name”的念法，认哪个都是行的。p->score 走的是同一个道理，走一回取到的是 score，括号那一步省了，点的活儿尖头一并干了，笔者自己写代码的时候用的也是尖头。

## const 是不改的承诺

地址递进去了，函数的手够得着外面的格子了，够得着的是一回事，该不该动的是另一回事。只读不改的参数有一个写法，是 const 挂在前头的写法。咱们拿一个故意的错试试，请您存成临时文件 const_test.c，编不过才是正常的：

```c
#include <stdio.h>

void try_change(const int* p) {
    *p = 100;
}

int main(void) {
    int score = 92;

    try_change(&score);
    printf("score 是 %d\n", score);
    return 0;
}
```

```terminal 编译 const_test.c，error 拦下
$ gcc -std=c17 -Wall -Wextra const_test.c -o const_test
const_test.c: In function ‘try_change’:
const_test.c:4:8: error: assignment of read-only location ‘*p’
    4 |     *p = 100;
      |        ^
```

const 的承诺，咱们念一遍，它管的是从 p 走过去的路，格子本身是它不管的。main 里的 score 自己想改几回还是改几回的，改不得的是走过去写数的动作。承诺是写在参数上的，递地址的人看得见，函数里想改也是改不了的，两边看的是同一行声明。

改不得的承诺用在成绩表上正合适，印表本来就是只看不动的事。请您敲进 [print_table.c](../../examples/06-pointers/26-pointer-parameters/print_table.c)：

```c
#include <stdio.h>

struct student {
    char name[20];
    int score;
};

void print_table(const struct student* class, int length) {
    for (int i = 0; i < length; i = i + 1) {
        printf("%10s：%d\n", class[i].name, class[i].score);
    }
}

int main(void) {
    struct student class[3] = {{"Li Lei", 78}, {"Wang Fang", 92}, {"Chen Lin", 85}};

    print_table(class, 3);
    return 0;
}
```

```terminal 编译并运行
$ gcc -std=c17 -Wall -Wextra print_table.c -o print_table
$ ./print_table
    Li Lei：78
 Wang Fang：92
  Chen Lin：85
```

print_table 收的是一排记录的排头地址和格数，length 是自己带的，第 25 章立的“长度要咱们自己带”在这儿用上了，这是咱们已经会的事。const struct student* 承诺的是经它走过去一条记录都改不得，每一条都护住了。class[i] 走的是数组的路子，class 是一排记录的排头地址，class[i] 是 *(class + i) 的简写，尖头在这儿是使不上的，class + i 到的是一条记录，取字段靠的还是点。

## 把分钟数拆成小时和分钟

请您新建一个程序，函数的活儿是把分钟数拆成小时和零头，两个结果走的都是指针参数，main 里印的是 135 分钟的样子。预期的输出是下面这一行：

```text
135 分钟是 2 小时 15 分钟
```

::: details 参考答案
答案的源文件是 [ex1_split_time.c](../../examples/06-pointers/26-pointer-parameters/ex1_split_time.c)，路数是咱们在 divide 里走过的：

```c
#include <stdio.h>

void split_time(int minutes, int* hours, int* rest) {
    *hours = minutes / 60;
    *rest = minutes % 60;
}

int main(void) {
    int hours = 0;
    int rest = 0;

    split_time(135, &hours, &rest);
    printf("135 分钟是 %d 小时 %d 分钟\n", hours, rest);
    return 0;
}
```

```terminal 编译并运行
$ gcc -std=c17 -Wall -Wextra ex1_split_time.c -o ex1_split_time
$ ./ex1_split_time
135 分钟是 2 小时 15 分钟
```

split_time 收的是分钟数和两个指针，*hours 存的是 minutes / 60 的商，*rest 存的是余数，咱们递的是 &hours 和 &rest，两个格子的数是函数填好的。
:::

还有一道眼下就能动手的：swap(&x, &x) 换的是自己跟自己，三步走完了，x 还是 3 吗？您跑一回对一对。
