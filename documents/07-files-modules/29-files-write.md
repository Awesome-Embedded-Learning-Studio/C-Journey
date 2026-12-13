---
title: "把数据写进文件"
description: "用 fopen、fprintf、fclose 把一张成绩表写进文本文件，打不开会检查，写完在终端里亲眼看它。"
chapter: 29
order: 29
tags: [files]
difficulty: beginner
platform: host
c_standard: 17
---

# 把数据写进文件

印在屏幕上的成绩表是留不住的，程序一退那几个数就跟着没了，因为表是住在内存里的，程序跑完了，内存连着里面的成绩表一起还给了系统，再跑一回看见的还是源码里写死的三个数。咱们想把成绩留到明天，就得把它们写到磁盘上的一个文件里。

数据要住的地方得挑个程序结束了还在的，去的就是磁盘上的文件。文件跟变量的住法是两样的，变量是住在内存里的，程序没了它也就没了，文件是住在磁盘上的，程序没了它还留着，电脑关了它也照样留着。咱们要把成绩表写进一个文本文件 scores.txt，用的是 stdio.h 里的函数，fopen 干的是开门，fprintf 干的是往里递字，fclose 干的是关上门。

本章的文件夹叫 write-file，回程的三行是省不得的，上一章收了工，终端还停在 memory-bugs 的里面，您不敲 cd 的话，write-file 就建到那里面去了。

```bash
cd ~/c-journey
mkdir write-file
cd write-file
```

## fopen 把要写的文件开起来

往文件里写东西的头一步是把文件打开，干这件事的函数是 stdio.h 里的 fopen。它的参数里，头一个是文件名的字符串，写的就是 scores.txt 这样的名字，第二个参数管的是模式，`"w"` 的意思是打开它是要写的，w 是 write 的头一个字母，开起来就把原来的内容清掉，从文件的开头写。模式还有别的写法，本章用到的另一个在后面的小节里等着您。

fopen 干完了活儿是要交回来一样东西的，接它的声明写成 `FILE* f = fopen("scores.txt", "w");`。FILE 是 stdio.h 里备好的一种记录，里面装着写到哪儿了、往哪儿送字这些事，这些事眼下不用您管，FILE* 是指向它的指针，这一套咱们在[讲地址的那一章](../06-pointers/24-addresses.md)里见过面，fprintf 和 fclose 认的都是它。

fopen 是有打不开的时候的，交回来的就是“什么都不指”的 NULL，所以 fopen 的后面必须跟一道检查，写法照的是[讲地址的那一章](../06-pointers/24-addresses.md)判空的样子，咱们各程序里都照它写：

```c
FILE* f = fopen("scores.txt", "w");
if (f == NULL) {
    perror("fopen");
    return 1;
}
```

perror 是 stdio.h 里的又一个函数，干的活儿是报错，报的办法是把打不开的原因印在屏幕上，咱们在括号里递给它的字会印在最前头。`return 1;` 沿用的是[讲输入检查的那一章](../02-data/09-check-input.md)立的口径，没干成的事交回去的就是 1。打不开不是吓唬人的话头，真的情形下一节就有实测给您看。

## 打不开的样子，实测一回

请您敲进 [fopen_fail.c](../../examples/07-files-modules/29-files-write/fopen_fail.c)，它不去成心地弄坏什么，试的两个地方本来就是打不开的：

```c
#include <stdio.h>

int main(void) {
    FILE* f = fopen("no_such_dir/scores.txt", "w");
    if (f == NULL) {
        perror("fopen");
    }

    FILE* g = fopen("/proc/version", "w");
    if (g == NULL) {
        perror("fopen");
    }

    return 0;
}
```

```terminal 编译并运行
$ gcc -std=c17 -Wall -Wextra fopen_fail.c -o fopen_fail
$ ./fopen_fail
fopen: No such file or directory
fopen: Permission denied
```

两行报错都是 perror 印的，冒号前头的 fopen 是咱们递给它的字，后面的英文是系统给的原因，系统给的原因多半是英文的，要是您那边的终端说的是中文，认原因里的关键字也是一样的。头一行试的是 no_such_dir/scores.txt，no_such_dir 是一个不存在的文件夹，fopen 不会顺手把路上的文件夹替您建好，它直接交回来的就是 NULL。第二行试的是 /proc/version，它是系统自带的说明文件，权限是只许看不许写的，`"w"` 是要写的，一开就被拦下来了。perror 印的 Permission denied，翻成人话是权限不够的意思。

## fprintf 跟 printf 像在哪儿

文件开好了，往里递字的是 fprintf。它跟 printf 是一家的，格式串长得是一模一样的，占位记号也是同一套的，%s 接的是字符串，%d 接的是 int，这些用法跟 printf 是通用的。差别只在头一个参数上：printf 的字是固定送到屏幕的，fprintf 要您在头一个参数里指去处，f 在这儿派上用场了，写的是 f 指着的文件。

成绩表用的是[成绩表那一章](../05-arrays-text/23-structs.md)排过的三个学生（Li Lei 78、Wang Fang 92、Chen Lin 85），顺序还是按报名的顺序排的。完整的程序请您敲进 [save_scores.c](../../examples/07-files-modules/29-files-write/save_scores.c)：

```c
#include <stdio.h>

struct student {
    char name[20];
    int score;
};

int main(void) {
    struct student class[3] = {{"Li Lei", 78}, {"Wang Fang", 92}, {"Chen Lin", 85}};
    int length = sizeof(class) / sizeof(class[0]);

    FILE* f = fopen("scores.txt", "w");
    if (f == NULL) {
        perror("fopen");
        return 1;
    }

    for (int i = 0; i < length; i = i + 1) {
        fprintf(f, "%s %d\n", class[i].name, class[i].score);
    }

    fclose(f);
    printf("%d 条成绩已经写进 scores.txt\n", length);
    return 0;
}
```

```terminal 编译并运行
$ gcc -std=c17 -Wall -Wextra save_scores.c -o save_scores
$ ./save_scores
3 条成绩已经写进 scores.txt
```

main 里的骨架您都认得，class 数组是[成绩表那一章](../05-arrays-text/23-structs.md)的装法，length 是拿 sizeof 相除算出来的格数，循环替的是手写三遍 fprintf 的笨办法，人数变了它自己跟着变。值得看的是 fclose 的位置：printf 的报信排在 fclose 的后面，因为 fprintf 递出去的字还没有真的落到文件上，fclose 走完了才是真的写完。

写进 scores.txt 的格式是笔者定的，记录是一行一条的，排的是姓名、空格、成绩，顺序换了读回来就对不上。排得这么素不是随便挑的：[讲字符串的那一章](../05-arrays-text/22-strings.md)里讲 `fgets` 的小节留过一句，“到了讲读文件的那一章，用的还是 fgets，stdin 换成文件就是了，读行的路数是一个样子的。”排成一行一条的用意就是以后一行一行地读回来，兑现要到[讲读文件的那一章](30-files-read.md)，读的路上要查些什么，那一章接着说的。

## 写没写进去，终端里验一验

```terminal 看内容和大小
$ cat scores.txt
Li Lei 78
Wang Fang 92
Chen Lin 85
$ ls -l scores.txt
-rw-rw-r-- 1 student student 35 Dec 11 17:55 scores.txt
```

cat 干的是把文件里的内容整个印出来，三行成绩是一条一条都在的，顺序跟程序里排的是一样的。ls -l 打出来的列多，说的是用得上的几样，第一列的 -rw-rw-r-- 是权限，Ubuntu 给新建的文件记的就是它，它是九个字符分成的三组，每组管的是一类人，头一组是文件的主人，中间一组是同组的人，末一组是别的人，r 管的是许读，w 管的是许写，只许读的文件打出来就是三组都只剩 r 的 -r--r--r--，上一节试过的 /proc/version 是个现成的例子。中间的 student student 是属主的名字，笔者录卡的机器上登的是 student，您那边是您自己的用户名。35 在属主的后面，它是文件的字节数，咱们能把 35 数出来：Li Lei 78 占的是 10 个字符（换行也数在里头），Wang Fang 92 占的是 13 个，Chen Lin 85 占的是 12 个，加到一起的就是卡片上的 35。末尾的日期和时间是文件生成的那一刻，您跑出来的是您自己的时间。

## fclose 不走，字就丢在半路上

fclose(f) 在 save_scores 里是排在报信前头的，它不是走过场的。fprintf 递出去的字，落的地方是程序自己备着的一块内存，它的名字叫缓冲区，攒字的用处是省工夫，磁盘一趟一趟地跑是费时间的，攒一批送一趟才是省事的路子。fclose 干的事，是把缓冲区里还攒着的字全送到磁盘上，文件也是它关的。写了不关的后果在这儿就有了，程序要是半路上死掉了，攒在缓冲区里的字就跟着程序一起没了，磁盘上是一个字都收不到的，下场咱们马上就亲手验一回。

光听笔者说是不算数的，跑一回就有答案了。请您敲进 [slow_close.c](../../examples/07-files-modules/29-files-write/slow_close.c)，它安排了 8 秒钟的睡觉，fclose 排在睡觉的后面，这 8 秒是留给您按 ++ctrl+c++ 的空当，实验用的文件是 demo.txt，scores.txt 好端端地在一边待着。代码头上的包含列表里多了 unistd.h，sleep 就住在它的里面，要的就是它。

```c
#include <stdio.h>
#include <unistd.h>

int main(void) {
    FILE* f = fopen("demo.txt", "w");
    if (f == NULL) {
        perror("fopen");
        return 1;
    }

    fprintf(f, "Li Lei 78\n");
    fprintf(f, "Wang Fang 92\n");
    fprintf(f, "Chen Lin 85\n");
    printf("三行已经交给了 fprintf，文件要等 fclose 才关\n");

    sleep(8);

    fclose(f);
    printf("fclose 走完了，字落到 demo.txt 里了\n");
    return 0;
}
```

下面的卡片是笔者用 script 录下来的真终端，程序是被 ++ctrl+c++ 打断的（实录里替您按键的是 timeout，发出来的信号跟 ++ctrl+c++ 是一样的，您自己按的时候，屏幕上是带 ^C 的）：

```terminal 写了不关，Ctrl+C 打断
$ gcc -std=c17 -Wall -Wextra slow_close.c -o slow_close
$ ./slow_close
三行已经交给了 fprintf，文件要等 fclose 才关
$ cat demo.txt
$ ls -l demo.txt
-rw-rw-r-- 1 student student 0 Dec 11 17:57 demo.txt
```

屏幕上的提示是出来了的，文件里却是一个字都没有的，cat 什么都没印出来，ls -l 打出来的大小是 0，您看见的场面就是这样的。三行字是全在缓冲区里攒着的，程序死在了睡觉里，fclose 是没轮上的，缓冲区跟着程序一起没了。0 字节里还有一半的缘故在 fopen 上：前面说过 `"w"` 一打开就把文件清成空的，字是后来从缓冲区里一点一点搬进去的，一个搬进去的都没有，剩下的就是一个空文件。

程序还是没改过的，咱们让它把 8 秒钟的睡觉睡完，fclose 走到了，结局就换了：

```terminal 不打断，让它走完
$ ./slow_close
三行已经交给了 fprintf，文件要等 fclose 才关
fclose 走完了，字落到 demo.txt 里了
$ cat demo.txt
Li Lei 78
Wang Fang 92
Chen Lin 85
$ ls -l demo.txt
-rw-rw-r-- 1 student student 35 Dec 11 17:57 demo.txt
```

一样的程序，差的就是 fclose 有没有走到。缓冲区的容量是有数的（好几个 KB 的样子），写的字数要是超过了它的量，满了的一批会自己送出去，丢的是没攒满的零头，咱们手里的 35 个字远没到量，所以是整个一起丢的。别的死法也是一样的下场，崩溃了、断电了、被谁半路杀掉了，只要是没走到 fclose 的，攒着的字就都没了。

## "w" 回回都清空，"a" 是接着写

`"w"` 的脾气是清空文件，前面提过两回了，这回咱们单独验一遍。请您敲进两个小得可怜的程序 [mode_w.c](../../examples/07-files-modules/29-files-write/mode_w.c) 和 [mode_a.c](../../examples/07-files-modules/29-files-write/mode_a.c)，mode_w.c 用的是 `"w"`，写进 mode_demo.txt 的是一行 Li Lei 78，mode_a.c 用的是 `"a"`，添的一行是 Wang Fang 92，a 是 append 的头一个字母，append 说的就是接着文件的末尾写。

```c
#include <stdio.h>

int main(void) {
    FILE* f = fopen("mode_demo.txt", "w");
    if (f == NULL) {
        perror("fopen");
        return 1;
    }

    fprintf(f, "Li Lei 78\n");
    fclose(f);
    return 0;
}
```

```c
#include <stdio.h>

int main(void) {
    FILE* f = fopen("mode_demo.txt", "a");
    if (f == NULL) {
        perror("fopen");
        return 1;
    }

    fprintf(f, "Wang Fang 92\n");
    fclose(f);
    return 0;
}
```

```terminal w 清空，a 接着写
$ gcc -std=c17 -Wall -Wextra mode_w.c -o mode_w
$ gcc -std=c17 -Wall -Wextra mode_a.c -o mode_a
$ ./mode_w
$ cat mode_demo.txt
Li Lei 78
$ ./mode_a
$ cat mode_demo.txt
Li Lei 78
Wang Fang 92
$ ./mode_w
$ cat mode_demo.txt
Li Lei 78
```

mode_a 跑完了，文件里站着的是两行，`"a"` 把 Wang Fang 92 接在了 Li Lei 78 的后面，原来的 Li Lei 78 是一个字都没动的。mode_w 又跑了一回，文件里又只剩一行了，Wang Fang 92 是没了的，`"w"` 打开的那一下就把整个文件清成了空，然后才把自己的 Li Lei 78 写进去。两个模式的分界是咱们自己验出来的，从头写一份完整的，用的是 `"w"`，往已有的东西后面添，用的是 `"a"`。

::: warning 想留着的东西别用 "w" 开
fopen 的 `"w"` 是不问旧内容的，打开的那一下就清了，清掉的字没有地方找回来。文件里有您还想看的东西的时候，用的就该是 `"a"`，换一个新的文件名也是一条路。
:::

## 您自己的成绩表写进文件

save_scores 干的事，换一组数据就是您的练习了。练习的表是您自己的，三位同学的名字和成绩随您定，写的地方是 my_class.txt，排法还是一行一条的，姓名和成绩中间隔的还是一个空格。编译的命令还是老的，验的办法是 cat my_class.txt，该看见的是三行成绩，每行站的是一个名字跟一个数。

笔者替您编的表是 Han Meimei 88、Jim Green 74、Lily King 95，参考答案跑出来的是下面的样子：

```terminal 参考答案跑出来的样子
$ gcc -std=c17 -Wall -Wextra ex1_table_to_file.c -o ex1_table_to_file
$ ./ex1_table_to_file
3 条成绩已经写进 my_class.txt
$ cat my_class.txt
Han Meimei 88
Jim Green 74
Lily King 95
```

::: details 参考答案
骨架跟 save_scores 是一样的，换的只有数据和文件名，源文件的名字是 [ex1_table_to_file.c](../../examples/07-files-modules/29-files-write/ex1_table_to_file.c)，笔者把它整个放在这儿了：

```c
#include <stdio.h>

struct student {
    char name[20];
    int score;
};

int main(void) {
    struct student class[3] = {{"Han Meimei", 88}, {"Jim Green", 74}, {"Lily King", 95}};
    int length = sizeof(class) / sizeof(class[0]);

    FILE* f = fopen("my_class.txt", "w");
    if (f == NULL) {
        perror("fopen");
        return 1;
    }

    for (int i = 0; i < length; i = i + 1) {
        fprintf(f, "%s %d\n", class[i].name, class[i].score);
    }

    fclose(f);
    printf("%d 条成绩已经写进 my_class.txt\n", length);
    return 0;
}
```
:::

scores.txt 到这儿是真的留下来了，程序一结束它也是不走的，待的地方就是 write-file。只是看它得您亲手敲一下 cat，save_scores 自己是没有把它读回来的本事的。
