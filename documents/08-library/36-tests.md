---
title: "给数据结构写测试"
description: "把正常、边界、失败的三种情况写成二十一项检查，改了 list.c 就重跑一遍，坏了它指给您看是哪一项。"
chapter: 36
order: 36
tags: [testing]
difficulty: beginner
platform: host
c_standard: 17
---

# 给数据结构写测试

改到能用的代码，手都是轻的。list.c 明明跑得好好的，想把扩容的翻倍换成加 4，又怕 list_get、list_size 的哪一处跟着遭殃，下手以前没有一个人能给您打包票。这样的忙 try_push.c 是帮不上的，它是[讲谁负责释放的那一章](35-ownership.md)里敲的那个文件，它走的只有一条路，放了五个数、印了一行就收场，改坏的地方但凡不在它的路上，屏幕就半个字都不给您。

缺的其实是一份替您把库摸一遍的检查单（本书把 test_list.c 这样的测试程序叫检查单），把正常、边界、失败的三种情况各写成一条检查，改了一回 list.c 就得跑一回检查单，两件事是拴在一起的。结课范例里的 [test_list.c](../../examples/08-library/38-deliver/test_list.c) 就是这么一份检查单，它肚子里排了二十一项检查，跑完给的话只有两种，不对的项它指给您看，报不出不对就是全过了。

```bash
cd ~/c-journey/list
```

## 把检查单敲进目录

检查单的全文在下面，请您原样敲进 list 目录里的 test_list.c，它跟 [示例目录里备好的同一份](../../examples/08-library/36-tests/test_list.c) 一个字的差别都没有：

```c
#include <stdio.h>

#include "list.h"

static int checks = 0;
static int failures = 0;

static void check_int(const char* what, int got, int expected) {
    checks++;
    if (got != expected) {
        printf("不对：%s，期望 %d，实际 %d\n", what, expected, got);
        failures++;
    }
}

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

static void test_edges(void) {
    struct list* numbers = list_new();
    if (numbers == NULL) {
        printf("列表没建起来。\n");
        failures++;
        return;
    }

    check_int("空表读第 0 个", list_get(numbers, 0), 0);
    check_int("空表读第 -1 个", list_get(numbers, -1), 0);

    /* list.c 开始时把容量定成 4，这里放满 4 个，再放第 5 个。 */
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

看着长的文件，排布其实就三层：头上两个数数的变量，中间一个管检查的函数加两个管场景的函数，底下收尾的 main。三层各管各的一段，底下咱们一层一层认。

## check_int：一项检查怎么记

咱们看 check_int，它收的是三样东西，名号、实际的值、期望的值。checks 记的是查到第几项了，每查一道就长一格的是它。值对不上的时候，printf 就把不对的一行印了出来，名号、期望、实际全都在这一行的里面，failures 也跟着加了一。对上了呢，它就静悄悄地放行。过了不出声、不过才说话，是测试这行的老习惯，二十一项要是项项都印出来的话，真出了事的那行反倒淹在里头，只有不对的才开口，您扫一眼就知道有没有事。

main 把两个场景的函数挨个跑了一遍，跑完回头看 failures 的数，它是 0 的话，印的就是全过的那句话，交回的数是 0。不是 0 的话，印的是总数和不对数，交回的数是 1。交回的数您在[讲输入检查的那一章](../02-data/09-check-input.md)里是见过的，跑完了敲 `echo $?`，看到 0 就是全过了，看到 1 就是有不对的。

## 二十一项查的什么

二十一项不是拍脑袋凑的数，两个场景函数各有各的分工，test_three_numbers 走的是正常路，test_edges 挑的全是边上的路，咱们一段一段数给您：

| 场景 | 查的事 | 项数 |
| --- | --- | --- |
| 正常（test_three_numbers） | 空表的大小是 0，放 10、20、30 各交回 1，放完大小是 3，读第 0、1、2 个是 10、20、30 | 8 |
| 边界·空表 | 空表读第 0 个、第 -1 个，都交回 0 | 2 |
| 边界·放满 | 放 1 到 4 各交回 1，放满以后大小是 4 | 5 |
| 边界·扩容 | 第 5 个交回 1，大小是 5，换块以后第 0 个还是 1，第 4 个是 5 | 4 |
| 边界·越界 | 越过头的第 5 个、负的第 -1 个，都交回 0 | 2 |

五段的数目是 8、2、5、4、2，加出来的总数是二十一，这就是表里数目的来路。扩容的一组排在放满以后，放满了 4 个再放第 5 个，扩容出在放第 5 个数的时候，这是 [讲谁负责释放的那一章](35-ownership.md) 定下的说法。搬家的循环有专盯它的检查，题目写的是“换过地方以后，第 0 个还在”，待到咱们弄坏 list.c 的时候，挂的就是它。

## 编出来跑一遍

检查单在您的目录里了，咱们编它跟编普通的程序是一个路数，两个 .c 是一起递给 gcc 的，&& 把编和跑串成了一条线，编不过的话，后半截就不动了：

```terminal 检查单跑起来
$ gcc -std=c17 -Wall -Wextra list.c test_list.c -o test_list && ./test_list
21 项检查都过了。
```

头一回跑下来的时候，印出来的就是全过的那句话。您顺手敲个 `echo $?`，看到的 0 就是全过的凭证。这样的检查单也值得请检测工具看一遍，[讲内存用错的那一章](../06-pointers/28-memory-bugs.md) 用过的 `-fsanitize=address` 加上[讲单查函数的那一章](../04-functions/18-check-one-function.md)的 `-g`，咱们重编一遍重跑一遍：

```terminal 检测工具在场再跑一回
$ gcc -std=c17 -Wall -Wextra -g -fsanitize=address list.c test_list.c -o test_list
$ ./test_list
21 项检查都过了。
```

印的还是那一行，这一回 ASan 在咱们这儿是没话说的，放满、扩容、越界、空表的边角一样不落地跑了一遍，它挑出来的毛病是零个。

## 弄坏一处，看它喊不喊

测试的价值不在全过的那一回，在它逮得住坏的那一回。笔者把 list.c 里搬家的循环删掉试过，您也来一回。要删的就是 list.c 中间段的这三行：

```c
        for (int i = 0; i < l->size; i++) {
            bigger[i] = l->data[i];
        }

```

三行一起删掉或者注释掉都是一样的，您存了盘，把检查单重跑一遍就是了：

```terminal 搬家的循环没了
$ gcc -std=c17 -Wall -Wextra list.c test_list.c -o test_list && ./test_list
不对：换过地方以后，第 0 个还在，期望 1，实际 0
21 项检查里有 1 项不对。
```

挂的正是表格里专盯搬家的一项，别的二十项是一项都没动的。新块领到了手，旧的数一个都没搬过去，读回来的 0 是新格子里没写过的空，咱们存进去的 1 早就不在了。这个 0 是当不得保证的，[讲申请内存的那一章](../06-pointers/27-malloc.md)说领来的格子一律当成里头有旧数，换了机器、换了时刻之后，读出来的就未必是 0 了，这些检查是不管的，读回来的不是 1，它就报一笔不对了。test_three_numbers 一项都没挂是对的，放的三个数根本碰不到扩容，搬家的循环删了，它的三个数照样好好读回来，所以这项检查是抓不到它的。五个数的 try_push 走的正是扩容的路，坏了它其实印得出来，笔者删了搬家的循环拿它跑过，印的是“0 0 0，一共 5 个”，三个数变了它是看得见的。可看得见不等于判得了对错，它没有用来比对的期望值，看着印出来的“0 0 0”也说不出哪一项错了、错的名目是什么，检查单就不同了，“换过地方以后，第 0 个还在，期望 1，实际 0”把名号、期望、实际一笔一笔都报了出来。真要论 try_push.c 的盲区也有，笔者把扩容的翻倍换成加 4 试过，五个数照样是全放得进去的，印出来的还是“10 20 30，一共 5 个”，跟好的那版一个字不差，坏在扩容、别处都好好的话，try_push.c 就是一声不吭的。

改回来的办法就是把三行原样贴回去，咱们存了盘再跑，全过的那句话就回来了：

```terminal 改回来了
$ gcc -std=c17 -Wall -Wextra list.c test_list.c -o test_list && ./test_list
21 项检查都过了。
```

::: warning 玩坏了记得还原
弄坏的 list.c 要是没还原，后面章节用的就是带伤的库。改完了把三行贴回原处，检查单重跑一遍是您必须做的，看到 21 项检查都过了的话，这一章才算干净地合上了。
:::

## 给 list_size 添一项检查，把总数抬到 22

检查单的长法就是这么个长法，添的是一项检查，末尾的数就涨一格。请您往 test_three_numbers 里添一项查 list_size 的检查，查什么由您定，添完了重编一遍重跑一遍，末尾印的是 22 项检查都过了，这件事就算做成了。

::: details 参考答案
答案的文件是 [ex1_test_list.c](../../examples/08-library/36-tests/ex1_test_list.c)，跟 test_list.c 比就多了一行，咱们把它搁在“读第 2 个”的检查后头：

```c
    check_int("读完以后的大小没变", list_size(numbers), 3);
```

查的是一条常理，get 的活儿只是读数，size 不是它该动的，读完了三个数以后，size 还得是原来的 3。咱们编出来跑，末尾的数目就涨到了 22：

```terminal 练习的验收
$ gcc -std=c17 -Wall -Wextra list.c ex1_test_list.c -o ex1_test_list && ./ex1_test_list
22 项检查都过了。
```
:::

二十一项检查只看住写进检查单的事，没排进检查的行为，检查单就一个字也不替 list.c 说的，想多护几处的话，咱们就得让它一行一行地长。
