---
title: "变量的作用范围"
description: "说得清一个变量从哪活到哪，同名变量为什么不互相影响，static 的格子怎么记数也练到了手。"
chapter: 17
order: 17
tags: [functions]
difficulty: beginner
platform: host
c_standard: 17
---

# 变量的作用范围

函数退了场，它手里的格子去了哪儿？空口猜的话不作数，咱们把格子喊一声试试，gcc 的回话当场就到。上一章的 average 正好当材料，它手里的 count 就是喊的对象。

建 scope 的三行命令还是老一套，就在下面：您从 params 退出来回到 `c-journey`，建好了 scope 再进去：

```bash
cd ~/c-journey
mkdir scope
cd scope
```

实验的材料是 average 照搬过来，main 里添一个 for 的小循环，再添两句存心出错的 printf。请您照下面的样子敲，存成 gone.c（存心出错的演示，练完了就删）：

```c
#include <stdio.h>

double average(int sum, int count) {
    return sum * 1.0 / count;
}

int main(void) {
    int total = 0;
    for (int i = 0; i < 3; i = i + 1) {
        int step = i * 10;
        total = total + step;
    }
    printf("合计是 %d\n", total);
    printf("最后一步是 %d\n", step);
    printf("average 手里的 count 是 %d\n", count);
    return 0;
}
```

多出来的句子有两处喊名字：for 收场以后喊循环里的 step，main 里喊 average 手里的 count。编译的命令咱们一敲，两条 error 一块儿冒了出来：

```terminal 编译 gone.c，两处喊名字都拦下了
$ gcc -std=c17 -Wall -Wextra gone.c -o gone
gone.c: In function ‘main’:
gone.c:14:31: error: ‘step’ undeclared (first use in this function)
   14 |     printf("最后一步是 %d\n", step);
      |                               ^~~~
gone.c:14:31: note: each undeclared identifier is reported only once for each function it appears in
gone.c:15:44: error: ‘count’ undeclared (first use in this function)
   15 |     printf("average 手里的 count 是 %d\n", count);
      |                                            ^~~~~
```

报错的读法照[讲读报错的那一章](../01-first-program/03-read-the-error.md)立的只看第一条来，咱们一条一条对，第一条说的是第 14 行的 step undeclared，undeclared 的意思是没声明。编译器从 printf 往前找 step 的声明，找到 for 的收尾花括号就断了，出了花括号的名字它不认。第二条是同款走法的 count：average 手里的形参出了 average 的花括号，main 里喊的就是一个它不认识的名字。第 16 章[讲 return 的那一段](16-parameters.md)问的问题，gcc 答完了，形参的拷贝跟着函数退了场，原地是不住的。

变量能活着、能被用到的地方，书上给它起的名字是作用范围。咱们把 C 的写法归成一句话：一对花括号圈出来的地方，就是一个变量的作用范围，出了花括号的话，名字跟着就没影了。[第 13 章](../03-control/13-for.md)讲过的在 for 里出生的变量出了循环就没了，正是它的一个例子，for 的括号是一对花括号，函数的正文是一对花括号，if 的块也是，谁也活不出自己的一对花括号。

刚才见过的格子，您数一数：main 里的 total 是一个，for 里的 step 是一个，average 里的形参也是，它们在书上的名字都叫局部变量。它们的日子跟着花括号走，括号收了，格子也就跟着收走了。上一章末尾那个 `count` 的实验，答案也在这儿：`main` 的 `count` 和 average 的形参 `count` 是两个格子，各在各自的花括号里，谁的括号也不罩着谁的，所以 gcc 连 `-Wshadow`（查同名变量的那个开关，下面的章节会讲到）都不报一声，印出来的 81.3 听的是形参的数。

既然出了花括号格子就收走了，同一个函数喊了三回，它每回手里的格子还是同一份吗？让函数自己交代一遍，咱们看着就明白了。

## 每回调用，格子都是新的一份

顶小的 add_one 最能说明白，写一个就知道：正文里的 n 一出生就存入 0，加了 1 印出来，main 一口气喊了三回。要是它记得上一回的数，三行的输出该是 1、2、3，要是每回都是新的一份，三行印的全是 1。请您把下面的内容敲进 scope 存成 fresh.c，定稿也备在 [fresh.c](../../examples/04-functions/17-scope/fresh.c) 里了：

```c
/* 每回调用 add_one，它手里的 n 都是重新出生的一份 */
#include <stdio.h>

void add_one(void) {
    int n = 0;
    n = n + 1;
    printf("这一回进函数，n 是 %d\n", n);
}

int main(void) {
    add_one();
    add_one();
    add_one();
    return 0;
}
```

```terminal 三回喊出来的全是 1
$ gcc -std=c17 -Wall -Wextra fresh.c -o fresh
$ ./fresh
这一回进函数，n 是 1
这一回进函数，n 是 1
这一回进函数，n 是 1
```

三行印的全是 1。每回进函数的时候，`int n = 0` 都重新跑了一遍，一份新的 n 存入了 0，加了 1，印完了就退场，数没地方搁了。形参的拷贝是一个道理，每回调用的时候，实参都递进来一份新的，上一回的拷贝早没了。第 16 章选读的 factorial 咱们看过它一层往里喊一层，每一层的 n 和 result 各是各的，靠的就是它。

## 里外起了同一个名字，里面的遮住外面的

一对花括号的里头和外头，能立两个同名的格子吗？立得住的，编译器是一声不吭的，跑起来是没错的，就是喊名字的时候，应声的是里头的。咱们拿一个买衣服的场景看：原价 100 的外套，满 50 的话打八折，打折的算法写进 if 的块里，块里另算一个八折的 price。请您敲进 scope 存成 shadow.c，定稿在 [shadow.c](../../examples/04-functions/17-scope/shadow.c) 里也有备着的：

```c
/* 两个 price 各归各的花括号，里头的把外头的遮住 */
#include <stdio.h>

int main(void) {
    int price = 100;
    printf("原价是 %d\n", price);
    if (price >= 50) {
        int price = 80;
        printf("打八折的价是 %d\n", price);
    }
    printf("出了打折块，price 又是 %d\n", price);
    return 0;
}
```

```terminal -Wall -Wextra 之下一个警告也没冒出来
$ gcc -std=c17 -Wall -Wextra shadow.c -o shadow
$ ./shadow
原价是 100
打八折的价是 80
出了打折块，price 又是 100
```

输出的三行，咱们对下来：打八折的价是里头的 price 印的，出了 if 的块，印的又是外头的 100。里外是两个不同的格子，碰巧叫了同一个名字，里头的只活在 if 的块里，块一收它就没了，外头的 price 分毫没动。里外同名的情形，书上的说法是遮住，里头的名字把外头的遮了一层，在块里喊 price 的时候，应声的永远是里头的。

两个格子只隔三行的时候，读代码的人一眼看得穿。隔了几百行呢？同名的一个立在文件的开头，一个立在文件的收尾，改外头的忘了里头的，数就错得没有来由了。gcc 有一个专门报它的开关 -Wshadow，咱们把它加上再编一遍：

```terminal -Wshadow 把遮住的事报了出来
$ gcc -std=c17 -Wall -Wextra -Wshadow shadow.c -o shadow
shadow.c: In function ‘main’:
shadow.c:8:13: warning: declaration of ‘price’ shadows a previous local [-Wshadow]
    8 |         int price = 80;
      |             ^~~~~
shadow.c:5:9: note: shadowed declaration is here
    5 |     int price = 100;
      |         ^~~~~
```

warning 说的是第 8 行的 price shadows a previous local，遮住的是前头的一个局部变量，note 把被遮的那个指到了第 5 行。error 是算不上的，提醒倒是算的，程序照编照跑就是了。刚才 -Wall -Wextra 之下的编译一个警告也没冒出来，因为 -Wshadow 不在它们的范围里，想知道有没有遮住的地方，得自己把它加到命令的尾巴上。笔者查错的时候会临时加上它，平时的编译照旧只用 -Wall -Wextra。

## 写在函数外头的变量，谁都能动

花括号的外头也能立格子，咱们把 `int balance = 500` 写在全部函数的前面，它就不属于任何一个函数了，从程序的开头一直活到程序的收场，哪个函数都能动它的。书上的名字是全局变量。

咱们拿一个存钱的场景试：balance 装的是余额，deposit 的活是往里存钱，charge 的本意是花钱，把花的数从余额里扣掉。写 charge 的时候手滑了，扣法写成了直接把一个八折的数存回去。请您敲进 scope 存成 global.c，定稿也备在 [global.c](../../examples/04-functions/17-scope/global.c) 里了：

```c
/* balance 写在函数外头，每个函数都能动它；charge 写错了算式，编译器一声不吭 */
#include <stdio.h>

int balance = 500;

void deposit(int amount) {
    balance = balance + amount;
}

/* 本意是扣掉 amount，写的时候把八折的数直接存回了 balance */
void charge(int amount) {
    balance = amount * 8 / 10;
    printf("这一笔花了 %d\n", amount);
}

int main(void) {
    deposit(200);
    charge(100);
    printf("余额是 %d\n", balance);
    return 0;
}
```

```terminal 存了 200 花了 100，余额印出来是 80
$ gcc -std=c17 -Wall -Wextra global.c -o global
$ ./global
这一笔花了 100
余额是 80
```

存进去的是 200，花了 100，余额按心里的算法该是 600，实际印出来的是 80。咱们找错的走法是把写过 balance 的地方挨个看：出生的时候存入了 500，deposit 加了 200，charge 把 80 直接存了回去。charge 的算式是写错了，可编译器从头到尾是一声没吭的。为什么编译器不吭声？因为 balance 是全局的，每个函数动它都是允许的。全局变量的麻烦在这儿了：谁都能动它的，动的人未必记得还有谁也在用，出了错的时候，找的人得把动过它的函数挨个翻一遍。

笔者写函数的时候能不用全局变量就不用：函数要的数，是让形参递进来的，要交回的数，走的就是 return。第 16 章的 average 就是这个写法，sum 和 count 全是它自己的形参，main 手里的数它碰不着。全局变量的方便是一眼看得见的，处处省了递参数的麻烦，代价是程序的每个角落都改得动它，改错了找起来是大海捞针。

## 想让格子活着不走，写 static

局部变量的日子短，可有的数，咱们真想让函数记着：greet 被喊了几回，喊一回记一回的。普通的 n 是做不到的，每回进函数它都是新出生的。声明的开头加上 static，格子的活法就换了：`static int times = 0` 只在头一回进函数的时候跑一遍，往后的每一回都接着用它，一直活到程序的收场。

请您敲进 scope 存成 counter.c（定稿也备在示例目录里的 [counter.c](../../examples/04-functions/17-scope/counter.c)），main 一口气连喊了三回 greet：

```c
/* static 的格子只在头一回进函数时存入，从那时活到程序收场 */
#include <stdio.h>

void greet(void) {
    static int times = 0;
    times = times + 1;
    printf("第 %d 次打招呼\n", times);
}

int main(void) {
    greet();
    greet();
    greet();
    return 0;
}
```

```terminal 三回喊出了三个数
$ gcc -std=c17 -Wall -Wextra counter.c -o counter
$ ./counter
第 1 次打招呼
第 2 次打招呼
第 3 次打招呼
```

三回喊出了三个数，数是留下来了。咱们把 static 去掉再跑一遍的话，三行印的全是 1，跟 fresh.c 是一个样子的。static 的格子依旧是 greet 私有的，它的作用范围还是 greet 的花括号，跟全局变量的分别一个是活多久的事，一个是谁能碰的事，static 的寿命是长的，能碰它的还是只有 greet 自己。

## 三层同名的 level，猜猜每一处印的是哪个

遮住的玩法两层见过了，三层也是同一个道理的。下面的程序把全局的、函数里的、函数里的块里的三个 level 摆在一起，请您把五行的输出在心里过一遍，把猜的五行写下来，编译运行完了，拿实际印出来的对着核。敲的时候存成 three_levels.c：

```c
/* 全局、函数、函数里的块，三处同名的 level 各管各的范围 */
#include <stdio.h>

int level = 1;

void show(void) {
    int level = 2;
    printf("show 里头，level 是 %d\n", level);
    if (level == 2) {
        int level = 3;
        printf("最里头的块里，level 是 %d\n", level);
    }
    printf("show 的块收了，level 是 %d\n", level);
}

int main(void) {
    printf("main 里头，level 是 %d\n", level);
    show();
    printf("show 回去了，level 是 %d\n", level);
    return 0;
}
```

::: details 参考答案

答案的程序存成了 [ex1_nested_names.c](../../examples/04-functions/17-scope/ex1_nested_names.c)，笔者跑出来的五行是这样的：

```text
main 里头，level 是 1
show 里头，level 是 2
最里头的块里，level 是 3
show 的块收了，level 是 2
show 回去了，level 是 1
```

咱们把五行对下来看：main 和 show 收场以后印的 1 是全局的 level，show 里头印的 2 是它自己声明的，最里头的块印的 3 是块里的。三层各归各的花括号，喊哪一声应的是哪一层的，全由所在的花括号说了算。把 -Wshadow 加上再编一遍的话，两处遮的全报了出来。

:::

counter 记下来的 3，出不了 greet 的花括号，您想把它拿去印在收场的句子上，手是伸不进别人的花括号的。
