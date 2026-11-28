---
title: "一条记录几个字段"
description: "用 struct 造一种自己的类型，把姓名和分数装进一条记录，也看清传进函数的是复制品。"
chapter: 23
order: 23
tags: [records]
difficulty: beginner
platform: host
c_standard: 17
---

# 一条记录几个字段

上一章收尾的时候我留了一句话：名字、年龄和分数本该放在一起，眼下却散在你的三个变量里。这一章我给一个人造一种类型，把姓名和分数装进了同一条记录。你已经会写函数，也知道变量的作用范围。这一章你走完，就能声明一条记录、把姓名和分数填进去、取出字段里的值，还能看清一条记录传进函数的时候，函数手里拿到的是什么。

## 三个变量，配错没人拦

我把姓名、学号和分数分开存进了三个变量。存的时候一切正常，取的时候你就要留神了。代码我放在下面，括号里的次序是错的，你跑一次看看印出来什么。

```c
#include <stdio.h>

int main(void) {
    char name[20] = "Li Lei";
    int id = 2024001;
    int score = 92;

    printf("姓名：%s，学号：%d，分数：%d\n", name, score, id);

    return 0;
}
```

文件我放在 [three_vars.c](../../examples/05-arrays-text/23-structs/three_vars.c)，你编译运行一遍。

```bash
gcc -std=c17 -Wall -Wextra three_vars.c -o three_vars
./three_vars
```

```text
姓名：Li Lei，学号：92，分数：2024001
```

printf 里我把 `score` 写在了 `id` 前面，编译器不会替你看着。三个变量各自装的东西都对，凑到一行输出里就串了位。你隔两天回来改这段，括号里的次序你还得记着，谁配谁全靠你自己。你写错一次，屏幕上印出来的数照样整整齐齐，你根本看不出毛病来。

## 自己造一个类型

C 语言允许你自己造类型，`struct` 就是干这个的。我给一个人的信息造了一个类型，`struct student` 就是它的名字。

```c
struct student {
    char name[20];
    int score;
};
```

花括号里列出的 `name` 和 `score` 叫字段，你把几个字段拼起来，一条记录就装下了几样东西。`name` 你上一章见过，它给了你 19 个字符的位子，最后一位留给结尾的零。分数用的是 `int`，你要写 92 还是 96，随你。学号你也能装进去，你在 `name` 下面补一行 `int id;`，初始化的值跟着挪一位就行。

定义只说了记录长什么样，你写完它，手里还没有一条能用的记录。花括号后面的分号你容易漏，手一松就漏了。漏了它，gcc 报的错会出在下面那几行，说的是 expected `;`，你在报错的地方找半天，也找不出缺的是什么。

`struct student` 是一个完整的类型名，声明变量的时候，`struct` 那一截你写的时候不能省。你把 `struct` 省掉再写，gcc 就报错了。它报的是 `unknown type name`，末尾还提醒你加上 `struct` 关键字。

## 把名字和分数装进去

我照着定义声明了一条记录。花括号里的两个值按字段的次序对上去，排在前面的落进 `name`，排在后面的落进 `score`。

```c
struct student a = {"Li Lei", 92};
```

`a.name` 和 `a.score` 都是记录里的字段，名字和分数各归各的。你写 `a.score = 96;` 就能改分，改完了再印一次，印出来的就是 96。

文件我放在 [one_record.c](../../examples/05-arrays-text/23-structs/one_record.c)，你编译运行一遍。

```bash
gcc -std=c17 -Wall -Wextra one_record.c -o one_record
./one_record
```

```text
姓名：Li Lei
分数：92
改过以后：96 分
```

点号是你从记录里取字段的写法，你写 `a.name`，取到的就是 `a` 里装着的名字。你改 `a.score`，改的就是 `a` 自己的一份，跟别的记录没有关系。

## 三条记录，各管一个人

我声明了三条记录，每一条装的都是一个人。

```c
struct student a = {"Li Lei", 92};
struct student b = {"Han Meimei", 88};
struct student c = {"Wang Fang", 95};
```

`a`、`b`、`c` 三个变量的类型一样，各占了一份地方。你把它们各自的字段打出来。

```c
#include <stdio.h>

struct student {
    char name[20];
    int score;
};

int main(void) {
    struct student a = {"Li Lei", 92};
    struct student b = {"Han Meimei", 88};
    struct student c = {"Wang Fang", 95};

    printf("%s 考了 %d 分\n", a.name, a.score);
    printf("%s 考了 %d 分\n", b.name, b.score);
    printf("%s 考了 %d 分\n", c.name, c.score);

    b.score = 90;
    printf("改过 b 以后，a 还是 %d 分\n", a.score);

    return 0;
}
```

文件我放在 [two_records.c](../../examples/05-arrays-text/23-structs/two_records.c)，你编译运行一遍。

```bash
gcc -std=c17 -Wall -Wextra two_records.c -o two_records
./two_records
```

```text
Li Lei 考了 92 分
Han Meimei 考了 88 分
Wang Fang 考了 95 分
改过 b 以后，a 还是 92 分
```

三个人你还能一行一行地印。你要是带五十个学生，你就得声明五十个变量，再写五十行一样的 printf，改起来你自己都想跑。

`a`、`b`、`c` 是三条独立的记录，你把 `b.score` 改成 90，`a` 和 `c` 里的分一动不动。你改的是 `b` 自己的字段，别的记录一个都没动。

## 传进函数的是复制品

在[变量的作用范围](../04-functions/17-scope.md)那一章里，你把一个 `int` 传进 `double_it`，函数把形参改成了 20，`main` 里的 `score` 还是 10。记录传进函数的时候，走的也是同一条路。

```c
#include <stdio.h>

struct student {
    char name[20];
    int score;
};

void add_ten(struct student s) {
    s.score = s.score + 10;
    printf("函数里 %s 变成 %d 分\n", s.name, s.score);
}

int main(void) {
    struct student a = {"Li Lei", 92};

    add_ten(a);
    printf("main 里 %s 还是 %d 分\n", a.name, a.score);

    return 0;
}
```

文件我放在 [pass_record.c](../../examples/05-arrays-text/23-structs/pass_record.c)，你编译运行一遍。

```bash
gcc -std=c17 -Wall -Wextra pass_record.c -o pass_record
./pass_record
```

```text
函数里 Li Lei 变成 102 分
main 里 Li Lei 还是 92 分
```

`add_ten` 收下的是 `a` 的一整份复制品，它在函数里改的是自己手里的 `s.score`，`main` 的 `a.score` 留在原地。你回到 `main` 再印一次，印出来的还是 92。整条记录是按值传进去的，函数拿到的东西和外面的记录是两回事。

你要让函数改掉外面的记录，你得把地址传进去，那是讲指针的时候才做的事。

## 字段在内存里挨着排

一条记录的字段在内存里挨着排，`name` 的后面紧接着 `score`，你在讲地址的那一章会亲眼看到它。

我在自己机器上量过，`struct student` 占了 24 个字节，20 个字节给了名字，4 个给了分数，中间没有多出来的空档。

下一章我讲地址。你写好的一条记录摆在内存里，它占了内存里的一段地方，`&a` 拿到的就是这段地方的起点。有了地址，你在函数里改的就是外面记录本身。
