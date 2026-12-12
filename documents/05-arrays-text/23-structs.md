---
title: "一条记录几个字段"
description: "用 struct student 把姓名和成绩装进一条记录，打印成绩表，看清按值传递的拷贝，用选择排序按成绩排好整张表。"
chapter: 23
order: 23
tags: [records]
difficulty: beginner
platform: host
c_standard: 17
---

# 一条记录几个字段

您要是动手排成绩表，名字是得跟着成绩一起挪的，Li Lei 的 78 分要挪去末尾，他的名字也就跟着过去了。名字住在 char 的数组里，成绩住在 int 的数组里，两边各排各的，全凭人心里记着的两个下标，[上一章末尾说的险情](22-strings.md)正是出在这儿。

名字和成绩本来就是一个学生的两样，C 语言给这样的两样备了一个装法：一个变量装的就是一条记录，名字和成绩是全在里头的。这样的装法有个名字叫结构体，记录里的每一样叫一个字段，源代码里写出来的是 struct。卡片照旧是笔者在 Ubuntu 24.04 的 gcc 13.3.0 里录的，跟您装的是同一套环境。

records 是本章的家。您做完上一章的时候终端还待在 strings 里，回程的 cd ~/c-journey 还是省不得的，不然 records 就建到 strings 的里面去了。

```bash
cd ~/c-journey
mkdir records
cd records
```

## 一条记录装进一个变量

结构体的定义是全书统一的写法，名字写的是 `struct student`，花括号里排的是它的两个字段，花括号后面的分号是定义收尾用的，少了它 gcc 是要说话的。请您敲进 [record_basics.c](../../examples/05-arrays-text/23-structs/record_basics.c)：

```c
#include <stdio.h>

struct student {
    char name[20];
    int score;
};

int main(void) {
    struct student a = {"Li Lei", 92};
    struct student b = a;
    b.score = 88;
    printf("%s：%d\n", a.name, a.score);
    printf("%s：%d\n", b.name, b.score);
    return 0;
}
```

```terminal 编译并运行
$ gcc -std=c17 -Wall -Wextra record_basics.c -o record_basics
$ ./record_basics
Li Lei：92
Li Lei：88
```

定义写在 main 的外面，往后凡是装学生的函数都够得着它。`struct student` a 声明的是一条记录，等号后面的初始化列表照字段的顺序进值，“Li Lei” 进了 name，92 进了 score，这个路数您在[讲数组的那一章](20-arrays.md)的 int 数组上走过一遍。取字段用的是点，a.name 取的是 name，a.score 取的是 score，%s 印的是 char 数组，%d 印的是 int，两个字段是各印各的。

b = a 这一句交出去的是整条记录，名字和成绩是一起过去的，相当于把一条记录原样抄了一份。跟着的 `b.score = 88` 用 = 往 b 的字段里存入新值，动的是 b 手里的抄本，a 的 92 是分毫没动的，您在卡片上看见的两行正是这么来的。字段的字节在内存里是挨着排的，排在了哪个格子上，[讲地址的那一章](../06-pointers/24-addresses.md)有它自己的讲法。

## 三个学生排成一张成绩表

一条记录装下了，一桌学生的记录就开一个结构体的数组，初始化列表的里头又套着一层初始化列表，外层的一条是一条记录，里层的是记录里的字段。请您敲进 [class_table.c](../../examples/05-arrays-text/23-structs/class_table.c)：

```c
#include <stdio.h>

struct student {
    char name[20];
    int score;
};

int main(void) {
    struct student class[3] = {{"Li Lei", 78}, {"Wang Fang", 92}, {"Chen Lin", 85}};
    int count = sizeof(class) / sizeof(class[0]);
    for (int i = 0; i < count; i = i + 1) {
        printf("%10s %d\n", class[i].name, class[i].score);
    }
    return 0;
}
```

```terminal 三个学生一张表
$ gcc -std=c17 -Wall -Wextra class_table.c -o class_table
$ ./class_table
    Li Lei 78
 Wang Fang 92
  Chen Lin 85
```

class 的每一格装的是一条完整的记录，三个花括号是按报名的顺序进格子的。class[i] 用下标取到的是一条记录，跟着的点再取到字段，class[i].name 和 class[i].score 就是这么两层走下来的。格数还是拿 sizeof 相除算的，[讲数组的那一章](20-arrays.md)立的办法在结构体的数组上一样使。印表用的 %10s 是域宽，您在[讲计数循环的那一章](../03-control/13-for.md)印乘法表用的 %4d 是它的小号，名字都是按 10 格的宽度靠右站齐的，成绩是跟在后头的，表才是齐整的。

## 函数拿到的是整条记录的拷贝

记录交给函数会怎么样，实跑一回就有数了。add_five 干的活是把 score 加 5，请您敲进 [copy_argument.c](../../examples/05-arrays-text/23-structs/copy_argument.c)：

```c
#include <stdio.h>

struct student {
    char name[20];
    int score;
};

void add_five(struct student s) {
    s.score = s.score + 5;
}

int main(void) {
    struct student a = {"Li Lei", 92};
    add_five(a);
    printf("函数跑完，%s 的成绩是 %d\n", a.name, a.score);
    return 0;
}
```

```terminal 函数里加了 5，出来还是 92
$ gcc -std=c17 -Wall -Wextra copy_argument.c -o copy_argument
$ ./copy_argument
函数跑完，Li Lei 的成绩是 92
```

add_five 的形参写的是 `struct student` s，函数收到的是 a 的整条记录抄出来的一份。[讲参数的那一章](../04-functions/16-parameters.md)立过的说法在这里也得使上了，形参交到手里的就是一份拷贝，只不过单个的数换成了整条的记录，名字和成绩是全在里头的。`s.score = s.score + 5` 加的是抄本里的成绩，加完函数就收工了，抄本跟着一起销了号，您看卡片上的那一行，a 手里的记录还是 92，一分也是没有涨的。想让函数改到原来的记录，递法就得换一种了，[讲指针做参数的那一章](../06-pointers/26-pointer-parameters.md)讲的就是它。

## 按成绩从高到低，换的是整条记录

开头说的排序现在能办了。路数用的是选择排序，每一轮从没排定的格子里挑出成绩最大的，跟排头的换位置，一格是一轮定下来的，几轮下来整张表就齐了。请您敲进 [sort_desc.c](../../examples/05-arrays-text/23-structs/sort_desc.c)：

```c
#include <stdio.h>

struct student {
    char name[20];
    int score;
};

int main(void) {
    struct student class[3] = {{"Li Lei", 78}, {"Wang Fang", 92}, {"Chen Lin", 85}};
    int count = sizeof(class) / sizeof(class[0]);
    printf("排之前\n");
    for (int i = 0; i < count; i = i + 1) {
        printf("%10s %d\n", class[i].name, class[i].score);
    }
    for (int i = 0; i < count - 1; i = i + 1) {
        int biggest = i;
        for (int j = i + 1; j < count; j = j + 1) {
            if (class[j].score > class[biggest].score) {
                biggest = j;
            }
        }
        struct student temp = class[i];
        class[i] = class[biggest];
        class[biggest] = temp;
    }
    printf("排之后\n");
    for (int i = 0; i < count; i = i + 1) {
        printf("%10s %d\n", class[i].name, class[i].score);
    }
    return 0;
}
```

```terminal 排序前后的两张表
$ gcc -std=c17 -Wall -Wextra sort_desc.c -o sort_desc
$ ./sort_desc
排之前
    Li Lei 78
 Wang Fang 92
  Chen Lin 85
排之后
 Wang Fang 92
  Chen Lin 85
    Li Lei 78
```

外层的 i 盯的是该定下来的位置，内层的 j 把 i 后头的格子挨个看过去，biggest 记的是成绩最大的那个格子的下标。笔者在这里多说一句：biggest 记的是格子的下标，成绩本身它是不记的，这个弯是选择排序最容易绕错的地方，记了成绩就找不回格子了。比到了头，一轮就算完了，交换的三行把 i 和 biggest 两条记录对调，temp 是照 b = a 的路数整条抄的中转站，换下去的是带着名字的整条记录，名字跟着成绩一起到了它该在的位置上。排之后的表是从高到低站好的，开头的那个险情到这里就除了根。

## 按姓名的字典序排一排

排序的比较要是换成名字，strcmp 是现成的家伙，负数说的就是前一个排在前面，这正是[讲字符串的那一章](22-strings.md)立的说法。请您把 sort_desc.c 另存成 [ex1_name_sort.c](../../examples/05-arrays-text/23-structs/ex1_name_sort.c)，把记下标的 biggest 换名成 first，比成绩的 if 再换成比名字的，骨架是不动的，文件开头的 include 那几行里要添上 `#include <string.h>`，strcmp 是从那里来的：

```text 换上去的比较
if (strcmp(class[j].name, class[first].name) < 0) {
    first = j;
}
```

first 记的照样是下标，这回记的是名字排最前的那个格子。输入是没有变的，还是报名顺序的三条记录，排完的表是按名字的字典序站好的，您跑出来的该是下面这样：

```text 按名字排好的成绩表
  Chen Lin 85
    Li Lei 78
 Wang Fang 92
```

有一处得跟您交代一声：答案里把“排之前”“排之后”两个标题和排序前的表格都去掉了，只印排完的一张。您要是照指令把标题和表格留着，跑出来的时候前头就会多出几行，跟答案的卡不同，不算您的错。

::: details 参考答案
答案的源文件是 [ex1_name_sort.c](../../examples/05-arrays-text/23-structs/ex1_name_sort.c)，跟 sort_desc.c 用的是同一副骨架，您要改的只有比较的 if 和记下标的变量名：

```c
#include <stdio.h>
#include <string.h>

struct student {
    char name[20];
    int score;
};

int main(void) {
    struct student class[3] = {{"Li Lei", 78}, {"Wang Fang", 92}, {"Chen Lin", 85}};
    int count = sizeof(class) / sizeof(class[0]);
    for (int i = 0; i < count - 1; i = i + 1) {
        int first = i;
        for (int j = i + 1; j < count; j = j + 1) {
            if (strcmp(class[j].name, class[first].name) < 0) {
                first = j;
            }
        }
        struct student temp = class[i];
        class[i] = class[first];
        class[first] = temp;
    }
    for (int i = 0; i < count; i = i + 1) {
        printf("%10s %d\n", class[i].name, class[i].score);
    }
    return 0;
}
```

```terminal 真终端里跑一遍
$ gcc -std=c17 -Wall -Wextra ex1_name_sort.c -o ex1_name_sort
$ ./ex1_name_sort
  Chen Lin 85
    Li Lei 78
 Wang Fang 92
```
:::

## 单元五自查

单元五的这一路练下来，一组数是装进数组里的，下标出格的事是亲手抓过的，一句话是装进 char 的数组里的，一条记录是装进结构体里的。章末的家底用四道题给您盘一遍，第 20 到 23 章是各对着一道的，每题都给了输入和预期输出，答案是折在 details 里的，源文件都在示例目录里存好了。

数组的遍历是单元的开手活。请您新建一个程序存成 ex2_average5.c，把五门课的成绩装进数组求和，成绩是数组里的 `{72, 85, 60, 91, 78}`，平均分是拿一位小数印出来的，预期看到的是下面这一行：

```text
平均分：77.2
```

::: details 参考答案
答案的源文件是 [ex2_average5.c](../../examples/05-arrays-text/23-structs/ex2_average5.c)，求和走的是[讲数组的那一章](20-arrays.md)的循环，除的时候您得把 sum 转成 double，整数相除丢小数的事是[讲类型的那一章](../02-data/06-types.md)说过的：

```c
#include <stdio.h>

int main(void) {
    int scores[5] = {72, 85, 60, 91, 78};
    int count = sizeof(scores) / sizeof(scores[0]);
    int sum = 0;
    for (int i = 0; i < count; i = i + 1) {
        sum = sum + scores[i];
    }
    printf("平均分：%.1f\n", (double)sum / count);
    return 0;
}
```

```terminal 编译运行 ex2_average5.c
$ gcc -std=c17 -Wall -Wextra ex2_average5.c -o ex2_average5
$ ./ex2_average5
平均分：77.2
```
:::

查下标的牌子还得立得住。请您新建一个程序存成 ex3_check_index.c，数组开的是 5 格，成绩用的还是 `{72, 85, 60, 91, 78}` 五个数，下标是读进来的，访问之前的范围检查是省不得的，0 到 4 的照实印，出了范围的印提示不取。输入给的是 3，预期看到的是下面这一行：

```text
scores[3] 是 91
```

第二回您喂的是 7，预期看到的是下面这一行：

```text
7 出了 0 到 4 的范围，不取。
```

::: details 参考答案
答案的源文件是 [ex3_check_index.c](../../examples/05-arrays-text/23-structs/ex3_check_index.c)，scanf 的返回值您是要查的，范围查完了才碰数组，两道关是[讲越界的那一章](21-out-of-bounds.md)立的：

```c
#include <stdio.h>

int main(void) {
    int scores[5] = {72, 85, 60, 91, 78};
    int i = 0;
    int got = 0;
    printf("要看几号格子（0 到 4）：");
    got = scanf("%d", &i);
    if (got != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    if (i >= 0 && i < 5) {
        printf("scores[%d] 是 %d\n", i, scores[i]);
    } else {
        printf("%d 出了 0 到 4 的范围，不取。\n", i);
    }
    return 0;
}
```

```terminal 输入 3 的实录
$ gcc -std=c17 -Wall -Wextra ex3_check_index.c -o ex3_check_index
$ ./ex3_check_index
要看几号格子（0 到 4）：3
scores[3] 是 91
```

```terminal 输入 7 的实录
$ ./ex3_check_index
要看几号格子（0 到 4）：7
7 出了 0 到 4 的范围，不取。
```
:::

strcmp 的读法是[讲字符串的那一章](22-strings.md)立的。请您新建一个程序存成 ex4_earlier_word.c，单词是收两个进来的，比出排前面的那个印出来。头一个喂的单词是 wang，第二个喂的是 chen，预期看到的是下面这一行，第二个输入反倒是排在前面：

```text
排前面的是 chen
```

::: details 参考答案
答案的源文件是 [ex4_earlier_word.c](../../examples/05-arrays-text/23-structs/ex4_earlier_word.c)，读单词用的是报了宽度的 %19s（宽度比格数小 1，是您上一章练过的），比较交回来的负数说的是头一个排前面，所以走的是 <= 0 的分支，印出去的是 a。

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    char a[20];
    char b[20];
    printf("头一个单词：");
    scanf("%19s", a);
    printf("第二个单词：");
    scanf("%19s", b);
    if (strcmp(a, b) <= 0) {
        printf("排前面的是 %s\n", a);
    } else {
        printf("排前面的是 %s\n", b);
    }
    return 0;
}
```

```terminal 真终端里跑一遍
$ gcc -std=c17 -Wall -Wextra ex4_earlier_word.c -o ex4_earlier_word
$ ./ex4_earlier_word
头一个单词：wang
第二个单词：chen
排前面的是 chen
```
:::

结构体的数组也能走一遍挑出最大的。请您新建一个程序存成 ex5_top_student.c，三条记录照本章的报名顺序装进结构体的数组，成绩最高的学生是遍历找出来的，名字和成绩是一起印出来的，预期看到的是下面这一行：

```text
成绩最高的是 Wang Fang，92 分
```

::: details 参考答案
答案的源文件是 [ex5_top_student.c](../../examples/05-arrays-text/23-structs/ex5_top_student.c)，挑最大的路数是您在 sort 里练过的，位置是不用换的，top 记的是下标，走完了再印：

```c
#include <stdio.h>

struct student {
    char name[20];
    int score;
};

int main(void) {
    struct student class[3] = {{"Li Lei", 78}, {"Wang Fang", 92}, {"Chen Lin", 85}};
    int count = sizeof(class) / sizeof(class[0]);
    int top = 0;
    for (int i = 1; i < count; i = i + 1) {
        if (class[i].score > class[top].score) {
            top = i;
        }
    }
    printf("成绩最高的是 %s，%d 分\n", class[top].name, class[top].score);
    return 0;
}
```

```terminal 真终端里跑一遍
$ gcc -std=c17 -Wall -Wextra ex5_top_student.c -o ex5_top_student
$ ./ex5_top_student
成绩最高的是 Wang Fang，92 分
```
:::

排好的成绩表是一条记录一条记录码出来的，一条记录的几个字段在内存里是挨着排的，挨着排的它们占了内存的哪个格子，您取个地址拿 %p 一印就现了形。
