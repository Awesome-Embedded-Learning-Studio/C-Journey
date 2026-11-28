---
title: "给数据结构写测试"
description: "给 list.h 这个库写一个能跑的测试程序，把正常、边界、失败三种情况都检查一遍，改坏了它替你喊出来。"
chapter: 36
order: 36
tags: [testing, library]
difficulty: beginner
platform: host
c_standard: 17
---

# 给数据结构写测试

这一章默认你会用指针、struct 和 malloc，你也已经把程序拆成 list.h 和 list.c 了。上一章你把内存的来去对清楚了。你还没专门核对过扩容以后每个位置上的数，list_get 越界的时候交回 0 对不对，你也没查过。你走完这一章，就能给这个库写出一个能跑的测试程序，正常、边界、失败三种情况都盖到了，哪一处改坏了，你都能从输出里看到的。

## 每次改完，我只能手点一遍

每次改完我只能手点一遍，记不住有没有弄坏别的。

list_push 里换内存的那段代码，我上个月动过一行。改完我编出 list_demo，跑了一遍，屏幕上还是原来的那几行，42 和 7 都在原来的位置上，我就去干别的了。过了两天，我往列表里放第五个数，程序印出来的结果少了一个。

手点的问题在于，点过什么我没记下来。这一次我看了空表，下一次我看了放满，第三次两个都忘了。改 list.c 的时候，我压根不知道有没有动到原来的地方。

能替我记着这些的，是一个写进文件的程序。我给一组输入，它拿结果跟我写的期望比，结果不一样的时候，它就把期望和实际都打印了出来。我改完就跑，跑完心里就有数了，我不用凭记忆。

## 把要检查的写进程序

比大小的活，assert 也是能用的。我写了一行 `assert(list_size(numbers) == 3)`，它自己会检查的。我没选它。

assert 只在没定义 NDEBUG 的时候有效，编程序的时候加一个 `-DNDEBUG`，整条语句就被删掉了，测试也跟着失效了。assert 报错的时候只说了断言失败，不告诉我实际算出来的数是多少。更麻烦的是，碰上一条没通过的断言，整个程序就停了，后面的检查一项都跑不到，我得改一处跑一次。

我自己写的比较叫 check_int，它收检查的名字、程序算出来的数、我期望的数。

```c
static int checks = 0;
static int failures = 0;

static void check_int(const char* what, int got, int expected) {
    checks++;
    if (got != expected) {
        printf("不对：%s，期望 %d，实际 %d\n", what, expected, got);
        failures++;
    }
}
```

每做一次比较的时候，它都把 checks 加了 1。相等的时候，它什么也不说。不相等的时候，它印了一行，把期望和实际都摆了出来，又把 failures 加了 1。名字我写成人话，“三个数放完以后的大小”这样的，报错的时候我一眼就知道是哪一处坏了。

## 三个数走一遍

这一段跑的是正常情况。放进了三个数，我又按位置把它们读出来。

```c
static void test_three_numbers(void) {
    struct list* numbers = list_new();
    if (numbers == NULL) {
        printf("列表没建起来。\n");
        failures++;
        return;
    }

    check_int("空表的大小", list_size(numbers), 0);

    check_int("放下第 1 个数", list_push(numbers, 10), 1);
    check_int("放下第 2 个数", list_push(numbers, 20), 1);
    check_int("放下第 3 个数", list_push(numbers, 30), 1);

    check_int("三个数放完以后的大小", list_size(numbers), 3);
    check_int("读第 0 个", list_get(numbers, 0), 10);
    check_int("读第 1 个", list_get(numbers, 1), 20);
    check_int("读第 2 个", list_get(numbers, 2), 30);

    list_free(numbers);
}
```

新建的列表大小是 0，放进了 10、20、30 以后，三次 push 的返回值都是 1。放完三个数以后的大小是 3。第 0 个位置读出来的是 10，第 1 个位置上放的是 20，第 2 个位置上放的是 30。三个位置上的数，跟我放进去的顺序一样。这一段把五条接口都用上了。

## 边界：空表、放满、越界

正常的路走通了，我把容易出事的几个位置也写进了 test_edges。

```c
static void test_edges(void) {
    struct list* numbers = list_new();
    if (numbers == NULL) {
        printf("列表没建起来。\n");
        failures++;
        return;
    }

    check_int("空表读第 0 个", list_get(numbers, 0), 0);
    check_int("空表读第 -1 个", list_get(numbers, -1), 0);

    /* list.c 开始时把容量定成 4，我放满 4 个，再放第 5 个。 */
    check_int("放下第 1 个数", list_push(numbers, 1), 1);
    check_int("放下第 2 个数", list_push(numbers, 2), 1);
    check_int("放下第 3 个数", list_push(numbers, 3), 1);
    check_int("放下第 4 个数", list_push(numbers, 4), 1);
    check_int("容量放满以后的大小", list_size(numbers), 4);

    check_int("第 5 个数还放得进去", list_push(numbers, 5), 1);
    check_int("第 5 个数进去以后的大小", list_size(numbers), 5);
    check_int("换过地方以后，第 0 个还在", list_get(numbers, 0), 1);
    check_int("换过地方以后，第 4 个是新的", list_get(numbers, 4), 5);

    check_int("越界读第 5 个", list_get(numbers, 5), 0);
    check_int("越界读第 -1 个", list_get(numbers, -1), 0);

    list_free(numbers);
}
```

空表上读了第 0 个和第 -1 个，list_get 都交回了 0。这个库不告诉你越界了，它只把 0 交回来了。一个真的 0 和一次越界在返回值里长得一模一样，我把越界的表现写进了测试。要是哪天有人给 list_get 加上了报错，测试就会跟着叫了。

list.c 给列表留的容量是 4。我放满了 4 个，又放进了第 5 个，交回来的值是 1，大小变成了 5。换内存的时候，第 0 个位置上的 1 还在，第 4 个位置上放的是新进来的 5。

列表里有 5 个数的时候，我读第 5 个和读第 -1 个，都交回了 0。

## 跑一遍，看退出码

两个函数都跑完了，我再去看 failures。failures 是 0 的，它印一行过关的话，交回的值是 0。不是 0 的，它印一行失败的话，交回的值是 1。

```c
int main(void) {
    test_three_numbers();
    test_edges();

    if (failures == 0) {
        printf("%d 项检查都过了。\n", checks);
        return 0;
    }

    printf("%d 项检查里有 %d 项不对。\n", checks, failures);
    return 1;
}
```

整份文件我放在 [test_list.c](../../examples/08-library/36-tests/test_list.c)，前面几段代码你都能在里面找到。把 [list.h](../../examples/08-library/36-tests/list.h)、[list.c](../../examples/08-library/36-tests/list.c)、[test_list.c](../../examples/08-library/36-tests/test_list.c) 放在了一个目录里，你敲下面两条命令就能跑：

```bash
gcc -std=c17 -Wall -Wextra list.c test_list.c -o test_list
./test_list
```

```text
21 项检查都过了。
```

21 是 checks 数出来的检查项数，你改了测试，数字就会跟着变了。有一项不对的时候，它印出来的行长这样，“不对：空表的大小，期望 0，实际 1”，退出码也跟着变成了 1。

## 失败：NULL 和交不出的 0

list.h 里写明了，list_push 收的列表指针不能是 NULL，list_get 和 list_size 的要求也一样。真把 NULL 递了进去，list_push 不会拦你，它直接去读了 `l->size`，机器就把程序停掉了。

我把列表还掉以后，手里只剩了一个 NULL，又把它交给了 list_push。

```bash
gcc -std=c17 -Wall -Wextra list.c crash_null.c -o crash_null
./crash_null
```

我一跑，程序就直接没了，终端上留下的是：

```text
Segmentation fault
```

core 文件是程序崩溃时系统留下的一份内存快照，我这边把它关掉了，只印出了半句。你那边可能多印半句 (core dumped)，退出码都是一样的。查退出码的时候，你再敲一句：

```bash
echo $?
```

```text
139
```

139 是 128 加 11 的结果，11 是 SIGSEGV 的编号，也就是内存访问出错时内核发给进程的信号。进程收到信号就死了，后面的代码我一行都跑不到。

malloc 要不到内存的时候，list_push 才交回了 0。我在普通的机器上耗不光内存，也不会为了它去改系统的设置，所以测试没盖到 push 返回 0 的情况。我只读了一遍 list.c，确认了 return 0 之前没有动 size 和 capacity。没盖到的地方，我在这一章里写明白，不装成全覆盖的样子。

## 故意让它失败一次

一个从来没失败过的测试，我没见过它失败的样子，就不知道它到底有没有在比了。我照着 test_list.c 写了一个 test_fail.c，里面放进了三个数，期望的数字偏要写 2，然后我就跑它。

```bash
gcc -std=c17 -Wall -Wextra list.c test_fail.c -o test_fail
./test_fail
```

```text
不对：三个数放完以后的大小，期望 2，实际 3
1 项检查里有 1 项不对。
```

这两行是 check_int 和 main 印出来的。期望 2、实际 3 都摆在了眼前。退出码 1 是我在 main 里写的返回值。拿到 1 的脚本，会把这一趟当作失败了。

我把期望改回 3，又跑了一遍，输出变成了“1 项检查都过了”，退出码也回到了 0。

## 测试不进产品

test_list.c 不是库的一部分。list.h 和 list.c 是交给别人的东西，test_list.c 是我自己用的。别人拿走这个库的时候，用不上我的测试，静态库里也不该有它的位置。

每次改完了 list.c，我都会把 list.c 和 test_list.c 一起编。我跑完看过退出码，才算收了工。产品代码里不留测试用的开关，像 `#ifdef TEST` 包起来的分支就没有。以后你想把它接进 make，退出码就是 make 判断成没成的依据。

下一章我把 list.c 编成目标文件，然后我用 ar 把它打进 liblist.a。别的程序拿到 list.h 和 liblist.a，就能链接出一个能跑的可执行文件。交出去的时候你可以只给 .a 和头文件，你想连源码一起给也可以，后面交库的那一章按后者算。

测试程序到了那时候，该改的只有链接那一步。你把链接的东西从 list.c 换成 liblist.a 以后，测试一行都不用改了。

到了那时候，你只把 list.h 和 liblist.a 交给别人就行了。
