---
title: "变量的作用范围"
description: "看清一个变量名在哪些代码里有效，两个函数里的同名变量各管各的，互不影响。"
chapter: 17
order: 17
tags: [functions]
difficulty: beginner
platform: host
c_standard: 17
---

# 变量的作用范围

上一章收工的时候，我留了一句话：形参只在函数的花括号里有效，`main` 里的变量也进不去函数里。这一章我把边界讲清楚。

我们从最容易误会的情形看起。函数里声明的变量，`main` 认得出它吗？两个函数各写一个叫 `total` 的变量，它们会不会互相看见？我准备了三个能跑的示例，另外还留了一个故意编不过的小文件，把同一件事从四个方向各试了一遍。编译器认一个名字的时候，认的是它写在哪个花括号里，这一章你把这层关系看明白了。

## 同一个名字，两处各有一份

第一个例子最容易让你误会。`main` 里放了一个 `money`，`spend()` 里也放了一个 `money`，两个名字的拼法一模一样。你在 `spend()` 里把 100 减成 70，回到 `main` 里印了一次，印出来的 `money` 还是 100。

```c
#include <stdio.h>

void spend(void) {
    int money = 100;
    money = money - 30;
    printf("函数里剩 %d 元\n", money);
}

int main(void) {
    int money = 100;
    spend();
    printf("main 里还是 %d 元\n", money);
    return 0;
}
```

我把示例写在 [local_money.c](../../examples/04-functions/17-scope/local_money.c) 里，你编译出来跑一遍。

```bash
gcc -std=c17 -Wall -Wextra local_money.c -o local_money
./local_money
```

```text
函数里剩 70 元
main 里还是 100 元
```

`spend()` 里的 `money` 减掉了 30，`main` 里的 `money` 一分没动。这不是编译器算错了，两个 `money` 本来就是两个不同的变量，各自待在自己那对花括号的范围里。函数里的 `money` 是局部变量，从声明的那一行起存在，函数跑完的时候，你再也找不到它了。

## 两个函数各算各的

你可以在两个函数里都用 `total` 当变量名。`add_three()` 里 `total` 从 0 加到了 3，`add_five()` 里 `total` 从 0 加到了 5，两边的起算点都是 0。

```c
#include <stdio.h>

void add_three(void) {
    int total = 0;
    total = total + 3;
    printf("add_three 的 total 是 %d\n", total);
}

void add_five(void) {
    int total = 0;
    total = total + 5;
    printf("add_five 的 total 是 %d\n", total);
}

int main(void) {
    add_three();
    add_five();
    add_three();
    return 0;
}
```

我把示例写在 [two_totals.c](../../examples/04-functions/17-scope/two_totals.c) 里，你跑出来会看到三行。

```bash
gcc -std=c17 -Wall -Wextra two_totals.c -o two_totals
./two_totals
```

```text
add_three 的 total 是 3
add_five 的 total 是 5
add_three 的 total 是 3
```

`add_three()` 被叫了两次，两次印出来的都是 3。中间夹着的那次 `add_five()`，印的是 5。你再看 `add_three()` 第二次跑的时候，`total` 又从 0 起算了，它不记得上一回的 3。

你每次调用函数，那些变量都重新建了一份，函数返回的时候再丢掉。两个函数里的 `total` 各是各的，两边谁也看不见对方的值。

## 出了花括号，名字就没了

函数不是花括号唯一的用处，你在函数里还能再套一对。里面声明的变量，出了这对括号，编译器就认不得了。

这一段没放进仓库的示例里，你把它敲进一个临时文件，文件名你自己取作 `block_scope.c`。

```c
#include <stdio.h>

int main(void) {
    {
        int inner = 7;
        printf("块里 %d\n", inner);
    }
    printf("块外 %d\n", inner);
    return 0;
}
```

你把它编一次，gcc 就会停下来报错了，可执行的文件没有生成。

```bash
gcc -std=c17 -Wall -Wextra block_scope.c -o block_scope
```

```text
block_scope.c: In function 'main':
block_scope.c:8:25: error: 'inner' undeclared (first use in this function)
    8 |     printf("块外 %d\n", inner);
      |                         ^~~~~
block_scope.c:8:25: note: each undeclared identifier is reported only once for each function it appears in
```

`undeclared` 的意思是没声明过。编译器读到 `printf` 里的 `inner` 时，包住它的那对花括号已经关上了。编译器认不得 `inner` 了，编译就停在了这一行。底下跟出来的 note 说的是，没声明的名字在一个函数里只报一次。你后面再写几行 `inner`，报错的行数也不会跟着变多。

`inner` 的作用范围只有那对花括号，你出了括号再叫它，编译器就认不得它了。一个名字能被认出来的那段代码，就是它的作用范围。函数体那对花括号围出了一块地方，`main` 的花括号也围出了一块，它们各管各的。

## 形参是函数手里的一份

上一章你已经知道形参活在函数里，下面我们看看它和实参是什么关系。你在 `main` 里放了一个 `score`，它的值是 10。你把它交给 `double_it()`，函数收到的是 10 的一份复制品。

```c
#include <stdio.h>

void double_it(int n) {
    n = n * 2;
    printf("函数里 n 变成 %d\n", n);
}

int main(void) {
    int score = 10;
    double_it(score);
    printf("main 里 score 还是 %d\n", score);
    return 0;
}
```

我把示例写在 [param_change.c](../../examples/04-functions/17-scope/param_change.c) 里，你跑一遍会看到两行输出。

```bash
gcc -std=c17 -Wall -Wextra param_change.c -o param_change
./param_change
```

```text
函数里 n 变成 20
main 里 score 还是 10
```

你看 `double_it()` 把收到的 10 乘成 20，改的是自己手里复制出来的值。`main` 的 `score` 留在原地，还是原来的 10。

实参是你写的那一句 `double_it(score)`，形参是函数里接住它的 `n`。调用的时候，`score` 的值被复制进 `n`，从此两份各过各的。函数改了形参，改到的只是自己手里复制出来的值，调用处的变量一动不动。想让它真的改掉调用处的变量，你得把变量的地址传进去，那是讲指针的时候才做的事。

## 写在函数外面的名字

你也能把变量写在所有函数的外面，那样的变量叫全局变量，文件里的函数都认得它。全局变量牵扯的事多，它不在这一章的范围里。

下一章我们换一个问题：一个函数写完了，你怎么知道它算得对？你给它喂几组输入，把中间的值印出来，对着印出来的值一行行看。一个函数守住自己的范围，你检查的时候就有地方下手。我下一章带你做一遍。
