---
title: "读文件时要检查什么"
description: "用 fopen 的 r 模式和 fgets 一行一行读回成绩表，行长和坏行都有像样的提示，算出平均分。"
chapter: 30
order: 30
tags: [files]
difficulty: beginner
platform: host
c_standard: 17
---

# 读文件时要检查什么

写出去的东西得读回来对过才算数。scores.txt 里的成绩是 save_scores 写的，cat 是能看一眼的，可程序自己是一个字都读不到的，您想算个平均分就得自己到终端里抄数。读文件的函数在 stdio.h 里备着，跟写文件是配套的一对，fopen 和 fclose 在读的时候原样上岗，管读的换成了 fgets。

[讲字符串的那一章](../05-arrays-text/22-strings.md)末尾留过一句话，“到了讲读文件的那一章，用的还是 fgets，stdin 换成文件就是了，读行的路数是一个样子的”，兑现的地方就是这一章。模式换成了 `"r"`，r 是 read 的头一个字母，读的路上要过的检查比写的时候多，行长是不是超了格、行的格式对不对，样样都是要有人把关的，咱们就一样一样把它们补齐。

read-file 是本章自己的家，块里的四条是一条都不能少的。前三条干的是回程的活：cd 把您送回 c-journey，mkdir 在它的底下建 read-file，cd 进到 read-file 的里面，要是省了头一条，read-file 就建进 write-file 的里面了，末一条的 cp 也就找不到 scores.txt 了。成绩表不用您重新手敲的，write-file 里的原件拷一份过来就是，本章的程序就是对着它跑的：

```bash
cd ~/c-journey
mkdir read-file
cd read-file
cp ../write-file/scores.txt .
```

## "r" 开的是要读的文件

fopen 还是咱们认识的那个 fopen，收的参数是没有变的，模式是变了的。`"r"` 说出的是打开它要读的打算，跟 `"w"` 是两副脾气的。碰上文件不在的情形，`"w"` 是顺手新建一个空文件的，`"r"` 是什么都不开、直接交回 NULL 的。文件在的情形就不一样了，`"w"` 一打开就把旧内容清了，`"r"` 是旧内容原样留着等 fgets 来取的。

判空还是[讲写文件的那一章](29-files-write.md)立的老样子，咱们把它照搬过来，`perror` 括号里递的东西换成了文件名：

```c
FILE* f = fopen("scores.txt", "r");
if (f == NULL) {
    perror("scores.txt");
    return 1;
}
```

递给 perror 的字会印在冒号的前头，文件名是站在报错的最前面的，您回头翻错的时候一眼认出的就是哪个文件的事。打不开长的是什么样，您在本章末尾的实验里亲眼看它。

## fgets 一行一行地读

fgets 是咱们在[讲字符串的那一章](../05-arrays-text/22-strings.md)就见过面的，收的三样东西是数组、大小、输入源，现在的输入源填的是 fopen 交回来的 f。读到头或者读出了错的时候，fgets 交回来的值就是 NULL，一行一行读的循环就是这么写的：

```c
char line[64];
while (fgets(line, sizeof(line), f) != NULL) {
    /* 拆行、检查、累加都在这儿做 */
}
```

循环的条件是交给 fgets 本身来撑的，读到一行的时候它交回来的是一个真地址，条件是成立的，循环体处理的就是 line 里的内容。读到头的时候它交回来的就是 NULL，条件是站不住的，循环干干净净地停下来，这就是咱们要的结果。

还有一种写法看着是更顺理成章的：`while (!feof(f))`。feof 是 stdio.h 里的函数，问的是“读到头了没有”，拿它当条件写出来的就是“还没到头就接着读”，话是通顺的，跑起来却要多走一回的。请您存一个临时文件 feof_demo.c，验完了就删：

```c
#include <stdio.h>

int main(void) {
    FILE* f = fopen("scores.txt", "r");
    if (f == NULL) {
        perror("scores.txt");
        return 1;
    }

    char line[64];
    int count = 0;

    while (!feof(f)) {
        fgets(line, sizeof(line), f);
        count = count + 1;
        printf("第 %d 回读到 %s", count, line);
    }

    fclose(f);
    return 0;
}
```

```terminal 编译并运行
$ gcc -std=c17 -Wall -Wextra feof_demo.c -o feof_demo
$ ./feof_demo
第 1 回读到 Li Lei 78
第 2 回读到 Wang Fang 92
第 3 回读到 Chen Lin 85
第 4 回读到 Chen Lin 85
```

三行的文件是被拆出了四回的，Chen Lin 85 是被拆了两遍的。feof 是读完才翻脸的记号，fgets 读走的是第三行，文件却是还没有被多看一眼的，feof 就不知道已经到头了，循环就这么又进去了一回。这一回 fgets 是一个字符都没读到的，交回来的就是 NULL，它对 line 里的旧内容是不管不顾的，line 里留的还是上一行，Chen Lin 85 就被当成了新的一行。循环的条件是交给 fgets 自己的，它交 NULL 的那一刻才是真的到头了，咱们认的就是这个信号。

## 一行太长，fgets 拦腰截成两段

fgets 的大小参数给的是 64，line 也就是 64 格的容量，行要是比 64 长了（空格和数全是算上的），fgets 装得下的是 63 个字符，末格是留给收尾记号的，剩下的字符就等着下一回再读了。一条行就这样被截成了两段，第二段的开头是什么就全看运气了，这样的行咱们这就造一条来验。

请您用编辑器新建 long_name.txt，敲的是一行字母凑满 60 个的长度，字母用的是 a（别的字母也是一样管用的），后面跟的是一个空格和一个 78，敲完回车把文件保存了。读它的程序是笔者写好的 [long_line_demo.c](../../examples/07-files-modules/30-files-read/long_line_demo.c)，数组只开了 32 格，每一段的长度和末尾都要印出来看：

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    FILE* f = fopen("long_name.txt", "r");
    if (f == NULL) {
        perror("long_name.txt");
        return 1;
    }

    char line[32];
    while (fgets(line, sizeof(line), f) != NULL) {
        int length = strlen(line);
        if (line[length - 1] == '\n') {
            printf("这一段长 %d，末尾是换行：%s", length, line);
        } else {
            printf("这一段长 %d，末尾没有换行：%s\n", length, line);
        }
    }

    fclose(f);
    return 0;
}
```

```terminal 编译并运行
$ gcc -std=c17 -Wall -Wextra long_line_demo.c -o long_line_demo
$ ./long_line_demo
这一段长 31，末尾没有换行：aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa
这一段长 31，末尾没有换行：aaaaaaaaaaaaaaaaaaaaaaaaaaaaa 7
这一段长 2，末尾是换行：8
```

咱们把卡上的三段挨个看过去，64 个字符的一条行是被截成了三段的。头一段装的是 31 个字母，末尾是没有换行的。第二段装的是剩下的 29 个字母，跟的是空格和一个 7，末尾也是没有换行的。第三段就只剩一个 8 和换行符了。第二段要是被拿去拆数了，从行尾找到的空格拆出来的就是 7，成绩 78 就变成了 7，错是悄没声地犯下的。

::: warning 末格没有换行符的段有两种来历
fgets 交回来的段，末格不是 '\n' 的，背后的来历是两种里的一个。一种是文件的最后一行没写换行符就完了的，它的姓名和数都是全的，咱们手头的程序是把它当整行收下的（笔者拿末行没写换行的 scores.txt 跑过一回，三行是被全收下的，印出来的人数是 3，平均分算出来的是 85.0）。另一种是真的被截断了的段，拆出来的是碎的姓名和碎的数，尾巴上带着数的段会被悄没声地收错（拿 61 个 a 带一个空格带一个 78 的一行喂它，收进去的成绩就是 7），尾巴上不是数的段才被报“行不对”。段是完整的行还是碎的，从程序的输出里是看不出来的，发现的路数是您已经会了的 strlen 量长加末格查 '\n'。
:::

真要读完一条完整的长行，办法是有的，本章是点到为止的，说的是数组开大一点，或者读完一段接一段地往下读，读到了换行就收手，扔的是末格的换行符。scores.txt 自己是不会有长行的，姓名是 19 格封顶的，一条行的极限是 24 个字符，咱们给 line 开的 64 格是富余的。

## 从行尾拆出名字和数

拆之前是有一件小事要办的，办法是[讲字符串的那一章](../05-arrays-text/22-strings.md)立过的：fgets 把换行符也是收进数组里的，拆数以前是得把它摘掉的，strlen 量长是第一步的，末格装的是 '\n' 就把 '\0' 存进去。咱们摘它是有硬性的理由的，马上要查的就是“数的后面还挂着什么”，换行符要是留在末尾的，每一行都要被白冤枉成格式不对了。

scanf 家族里是有一个 sscanf 的，读的源是咱们递给它的字符串，跟 fprintf 要您指去处是一个模子，sscanf 要您指来处。它的返回值说的是读到了几样，`"%19s %d"` 是要读满两样才算读全的。看着是正合身的？请您把下面的程序存成 sscanf_test.c，拿咱们自己的行去试一回就知道了：

```c
#include <stdio.h>

int main(void) {
    char name[20];
    int score;
    int got = sscanf("Li Lei 78", "%19s %d", name, &score);
    printf("got 是 %d，name 是 %s\n", got, name);
    return 0;
}
```

```terminal 编译并运行
$ gcc -std=c17 -Wall -Wextra sscanf_test.c -o sscanf_test
$ ./sscanf_test
got 是 1，name 是 Li
```

got 打出来的是 1，读到样子的只有 Li。姓名 Li Lei 自己是带着空格的，%19s 吃到头一个空格就收了工，轮到 %d 了，它面前站着的是 Lei，数是一个都读不到的。毛病出在咱们自己定的格式里，“Li Lei 78”里是有两个空格的，程序是分不清哪一个是姓名和成绩的分界的。sscanf 是有它的用武之地的，一行里每样数据都只有一个词的时候它是好用的，比如 78 92 85 这样的一行，三个 %d 是一拆就开的。

靠得住的分界是行里最后一个空格，咱们从行尾往回走，碰见空格就站住了，左边的是姓名，右边的是数。往回走是[讲字符串的那一章](../05-arrays-text/22-strings.md)练过的字符数组的走法，下标是从长度的前一格倒着往 0 走的：

```c
int cut = -1;
for (int i = length - 1; i >= 0; i = i - 1) {
    if (line[i] == ' ') {
        cut = i;
        break;
    }
}
```

cut 存的是分界空格的位置，找不到的时候它留的是 -1。数是交给 strtol 来转的，它的家在 stdlib.h 里，咱们要递给它的三个部件是这样的：

```c
char* digits = line + cut + 1;
char* end;
long value = strtol(digits, &end, 10);
```

digits 指着数部分的头一个字符（就是空格的下一格，您在[讲指针指向数组的那一章](../06-pointers/25-pointer-and-array.md)练过地址加下标），end 是 strtol 替咱们填好的指针，转完以后它指着的是数后面剩下的头一个字符，最后的 10 说的是按十进制转。end 的门道在这儿值半句：递给 `strtol` 的是指针的地址（[讲指针做参数的那一章](../06-pointers/26-pointer-parameters.md)提过同样的递法），咱们在这里只借它用一回。转出来的数是 long 类型的，比 int 大一号的整数，int 装不下的大数它是装得下的。检查是有四道的，前三道是 strtol 自己带的，第四道是咱们自己立的：

- `end == digits`，一个字符都没有转成的，数的位置上是空的，站着的是字母。
- `*end != '\0'`，数的后面还挂着别的，“85.5”转出来的是 85，end 指着的就是那个点。
- `errno == ERANGE`，数大到 long 都是装不下的。errno 是 C 备着的一块公用的记号处，库函数出了错是往里写一个号的，ERANGE 对应的是数超出范围，转之前是得把 errno 存成 0 的，咱们读到的才是这一回的。
- `value < 0 || value > 100`，头三道过了的是干干净净的数，不过数未必是成绩，成绩的地盘是 0 到 100，超了范围的行也是跳过去的，范围检查是[讲分支的那一章](../03-control/10-if-else.md) grade.c 立下的口径。

长行的程序看的是行，strtol 的三样检查看的是数，咱们看 [strtol_demo.c](../../examples/07-files-modules/30-files-read/strtol_demo.c) 是怎么把四条不同成色的行挨个递给它的：

```c
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char* rows[4] = {"85", "85.5", "abc", "99999999999999999999999"};

    for (int i = 0; i < 4; i = i + 1) {
        char* p = rows[i];
        char* end;
        errno = 0;
        long n = strtol(p, &end, 10);

        if (end == p) {
            printf("“%s”：一个字符都没转成。\n", p);
        } else if (*end != '\0') {
            printf("“%s”：转出来的是 %ld，后面还挂着“%s”。\n", p, n, end);
        } else if (errno == ERANGE) {
            printf("“%s”：数太大了，long 装不下。\n", p);
        } else {
            printf("“%s”：干干净净的 %ld。\n", p, n);
        }
    }

    return 0;
}
```

```terminal 编译并运行
$ gcc -std=c17 -Wall -Wextra strtol_demo.c -o strtol_demo
$ ./strtol_demo
“85”：干干净净的 85。
“85.5”：转出来的是 85，后面还挂着“.5”。
“abc”：一个字符都没转成。
“99999999999999999999999”：数太大了，long 装不下。
```

四条行是三种下场的，全被三道检查接住了。sscanf 的 %d 在这几条上能看见的是一半，“85.5”它读到 85 就收工了，.5 是没人管的，返回值照样报的是 2，麻烦是错也查不出来的。strtol 的 end 是把 .5 明明白白指给咱们看的。顺带把另一条路也点一句的，fscanf 是能直接对着文件读的（`fscanf(f, "%d", &score)` 这样递），可它眼里是只有空白的，行的概念是没有的，坏了哪一行它是说不出来的，逐行验格式的活儿，稳当的还是 fgets 加拆行。

## 把 scores.txt 读回来算平均分

零件是齐了的，完整的程序是把它们排在一起的。请您敲进 [read_scores.c](../../examples/07-files-modules/30-files-read/read_scores.c)：

```c
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    FILE* f = fopen("scores.txt", "r");
    if (f == NULL) {
        perror("scores.txt");
        return 1;
    }

    char line[64];
    int count = 0;
    int sum = 0;
    int lineno = 0;

    while (fgets(line, sizeof(line), f) != NULL) {
        lineno = lineno + 1;

        int length = strlen(line);
        if (length > 0 && line[length - 1] == '\n') {
            line[length - 1] = '\0';
            length = length - 1;
        }

        int cut = -1;
        for (int i = length - 1; i >= 0; i = i - 1) {
            if (line[i] == ' ') {
                cut = i;
                break;
            }
        }

        if (cut <= 0) {
            printf("第 %d 行不是“姓名 成绩”的样子，跳过了。\n", lineno);
            continue;
        }

        char* digits = line + cut + 1;
        errno = 0;
        char* end;
        long value = strtol(digits, &end, 10);

        if (end == digits || *end != '\0' || errno == ERANGE) {
            printf("第 %d 行不是“姓名 成绩”的样子，跳过了。\n", lineno);
            continue;
        }

        if (value < 0 || value > 100) {
            printf("第 %d 行的成绩不在 0 到 100 之间，跳过了。\n", lineno);
            continue;
        }

        sum = sum + value;
        count = count + 1;
    }

    fclose(f);

    if (count == 0) {
        printf("一行都没读成，平均分算不出来。\n");
        return 1;
    }

    printf("人数：%d\n", count);
    printf("平均分：%.1f\n", (double)sum / count);
    return 0;
}
```

```terminal 编译并运行
$ gcc -std=c17 -Wall -Wextra read_scores.c -o read_scores
$ ./read_scores
人数：3
平均分：85.0
```

三行成绩是读回来了的，三行的和是 255，除以 3 算出来的平均分是 85.0，跟[讲循环边界的那一章](../03-control/14-loop-bounds.md)算的口径是一样的，(double)sum / count 的写法也是那一章立的。程序里是有三道关口的，头一道拦的是格式上的事，cut 是 -1 的时候整行是一个空格都没有的，cut 是 0 的时候空格站在了行首、姓名是空的，姓名是空的行是算不出成绩来的。strtol 的三道检查接的是数找得到但不是真数的行。第三道守的是成绩的地盘，数是干干净净的了也未必是成绩，笔者把第二行改成 Wang Fang 3000000000 跑过一回，印出来的是“第 2 行的成绩不在 0 到 100 之间，跳过了。”，人数算的是剩下的两行，平均分算出来的是 81.5。头两道关口共用的是一句提示，第三道用的是自己的提示，报出来的都是行号，接着读的是下一行，您可以看得清丢的是哪一行。

跳过不停是咱们挑的，理由是这样的。[讲输入检查的那一章](../02-data/09-check-input.md)读键盘的数要停，是因为 stdin 坏了以后整条输入都是信不过的，文件是不一样的，行和行是各自独立的，一行坏了是跳过去的，剩下的行照样是有用的，报出行号是让您看得见丢的是哪一行。全读完了还一行都没读成的（文件是空的，或者每行都是坏的），平均分是算不出来的，程序印出的是一句提示，跟着就 `return 1;` 了。

fclose 是站在循环的后头的，[讲写文件的那一章](29-files-write.md)说过的用完就关，咱们读文件的时候是一样算数的。

坏行长的是什么样，改一回就看见了。请您用编辑器把 scores.txt 里的 Wang Fang 92 改成 Wang Fang，删的就是那个 92，改完跑出来的样子是这样的：

```terminal 第二行只有名字没有数
$ ./read_scores
第 2 行不是“姓名 成绩”的样子，跳过了。
人数：2
平均分：81.5
```

第 2 行是被报了行号跳过去的，剩下两行是照算的，(78 + 85) 除以 2 算出来的是 81.5。验完了是要把 92 补回去的，您补完 scores.txt 恢复的就是原样。

等文件不在了，perror 递文件名的好处就显出来了。mv 是改名的命令，您把 scores.txt 改名成 scores_backup.txt，fopen 的眼前就没有这个文件了：

```terminal 文件不在
$ mv scores.txt scores_backup.txt
$ ./read_scores
scores.txt: No such file or directory
$ mv scores_backup.txt scores.txt
```

您在报错最前头看见的就是文件名，哪一路查错都是不会认错门的。验完了是拿 mv 改回来的，write-file 里的原件是一直好的。

## 读一张带坏行的成绩表

练习的表是您自己的，用编辑器新建的是 my_table.txt，四行照的是下面的样子敲，第二行的成绩是 abc，是故意放进去的坏行：

```
Han Meimei 88
Jim Green abc
Lily King 95
Tom Smith 60
```

您要写的是读它的程序，存成的文件名是 ex1_read_table.c，坏行是报出行号跳过的，读完印出来的是人数和平均分。跑出来的样子该是这样的：

```terminal 预期的样子
$ gcc -std=c17 -Wall -Wextra ex1_read_table.c -o ex1_read_table
$ ./ex1_read_table
第 2 行不是“姓名 成绩”的样子，跳过了。
人数：3
平均分：81.0
```

::: details 参考答案
骨架跟 read_scores.c 是一样的，换的只有文件名，源文件的名字是 [ex1_read_table.c](../../examples/07-files-modules/30-files-read/ex1_read_table.c)，笔者把它整个放在这儿了：

```c
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    FILE* f = fopen("my_table.txt", "r");
    if (f == NULL) {
        perror("my_table.txt");
        return 1;
    }

    char line[64];
    int count = 0;
    int sum = 0;
    int lineno = 0;

    while (fgets(line, sizeof(line), f) != NULL) {
        lineno = lineno + 1;

        int length = strlen(line);
        if (length > 0 && line[length - 1] == '\n') {
            line[length - 1] = '\0';
            length = length - 1;
        }

        int cut = -1;
        for (int i = length - 1; i >= 0; i = i - 1) {
            if (line[i] == ' ') {
                cut = i;
                break;
            }
        }

        if (cut <= 0) {
            printf("第 %d 行不是“姓名 成绩”的样子，跳过了。\n", lineno);
            continue;
        }

        char* digits = line + cut + 1;
        errno = 0;
        char* end;
        long value = strtol(digits, &end, 10);

        if (end == digits || *end != '\0' || errno == ERANGE) {
            printf("第 %d 行不是“姓名 成绩”的样子，跳过了。\n", lineno);
            continue;
        }

        if (value < 0 || value > 100) {
            printf("第 %d 行的成绩不在 0 到 100 之间，跳过了。\n", lineno);
            continue;
        }

        sum = sum + value;
        count = count + 1;
    }

    fclose(f);

    if (count == 0) {
        printf("一行都没读成，平均分算不出来。\n");
        return 1;
    }

    printf("人数：%d\n", count);
    printf("平均分：%.1f\n", (double)sum / count);
    return 0;
}
```
:::

read_scores.c 眼下是七十行上下的，咱们翻起来是不费什么劲的。split 是下一章要建的文件夹，动刀的是 scores.c 统计程序，它要拆成的是 main.c 和 stats.c 两个文件。
