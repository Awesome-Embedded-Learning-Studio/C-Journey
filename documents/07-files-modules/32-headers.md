---
title: "头文件里放什么"
description: "把抄在两个文件里的声明抽进 stats.h，说清 include 的查找规矩和头文件保护的用处，讲明函数体为什么留在外面。"
chapter: 32
order: 32
tags: [multi-file]
difficulty: beginner
platform: host
c_standard: 17
---

# 头文件里放什么

上一章把隐患留在了 split 的目录里。`struct ScoreSummary` 的定义和 `summarize` 的原型在 main.c 和 stats.c 里各放着一份，您哪天改接口的时候改了一处忘了另一处，程序多半还是编得过也链得过的，错就落在跑出来的结果上。

收走它的家当还是从 split 里搬，咱们给它们安的新家在 headers 子目录里。回程是这样的：

```bash
cd ~/c-journey
mkdir headers
cp split/main.c split/stats.c headers/
cd headers
```

## 声明和定义各管一句什么话

分清了两个词，后面的路才好走。[讲函数的那一章](../04-functions/15-why-functions.md)给过准话：声明是只报名号的，报的是交回什么、叫什么、收不收参数，末尾是带着分号的，正文是一个字都没有的。定义是把正文本身交出来的，函数体就住在它的肚子里。结构体的字段表咱们也照这个口径看：`struct ScoreSummary` 的字段表也是要两个文件都见到的东西，它写的就是一条记录占多少字节，要装它、取它字段的文件，就得见过表上的内容。

咱们照这个口径清点 main.c 和 stats.c 的开头，重复的有两处：字段表抄了两份，`summarize` 的原型也抄了两份。原型重复了还办得下去，编译器对多报的名号是不挑理的。字段表重复就过不去了，同一个 `.c` 的眼里它只认一份。既然两份的内容一字不差，那就抄出来放在单独的一个文件里，两个 `.c` 都来拿的是同一份。放声明的文件有自己的名字，叫的是头文件，后缀的 `.h` 来自 header（头的意思）。

下面的几行请您敲进 [stats.h](../../examples/07-files-modules/32-headers/stats.h)：

```c
#ifndef STATS_H
#define STATS_H

struct ScoreSummary {
    int sum;
    int max;
    double average;
};

struct ScoreSummary summarize(int* scores, int count);

#endif
```

头上的三行和末尾的一行，您眼下权当摆设放着就好，它们是头文件的门卫，防的是一个后头要演示的毛病，讲到了咱们再回头认它们。中间的字段表和原型，就是从 main.c 和 stats.c 的开头搬出来的原句，一个字都是原样搬来的。

## 把两处重复的声明搬进 stats.h

头文件立好了，两个 `.c` 开头的重复就可以退场了。拿头文件的写法是 `#include "stats.h"`（include 是包含的意思），请您把 [main.c](../../examples/07-files-modules/32-headers/main.c) 改成这个样子：

```c
#include "stats.h"
#include <stdio.h>

int main(void) {
    int scores[] = {72, 95, 60, 88, 45, 79, 91, 63, 87, 50};
    int count = 10;

    struct ScoreSummary report = summarize(scores, count);

    printf("人数：%d\n", count);
    printf("总分：%d\n", report.sum);
    printf("最高分：%d\n", report.max);
    printf("平均分：%.1f\n", report.average);
    return 0;
}
```

main.c 开头的字段表和原型（原来的八行）删干净了，站进去的是 `#include "stats.h"`。头两行 include 的位置是格式化工具按字母排的，编译的时候哪个放在头一行都不碍事，您从上一章过来的话，不用纳闷它们换了位置。stats.c 的改法是一样的，字段表同样退了场，`#include "stats.h"` 顶到了第一行，请您把 [stats.c](../../examples/07-files-modules/32-headers/stats.c) 也照着改好：

```c
#include "stats.h"

struct ScoreSummary summarize(int* scores, int count) {
    int sum = 0;
    for (int i = 0; i < count; i = i + 1) {
        sum = sum + scores[i];
    }

    int max = scores[0];
    for (int i = 1; i < count; i = i + 1) {
        if (scores[i] > max) {
            max = scores[i];
        }
    }

    struct ScoreSummary report;
    report.sum = sum;
    report.max = max;
    report.average = (double)sum / count;
    return report;
}
```

原来抄两遍的声明，现在就只有 stats.h 一份了。编译的命令咱们照上一章的样子来，还是两步的老路子：

```terminal 编译链接运行
$ gcc -std=c17 -Wall -Wextra -c main.c
$ gcc -std=c17 -Wall -Wextra -c stats.c
$ gcc main.o stats.o -o stats
$ ./stats
人数：10
总分：730
最高分：95
平均分：73.0
```

您看到的四行报告照旧。从今往后接口要改的话，动的地方只有 stats.h 一个：字段表添上一行，两个 `.c` 重新编一遍就都认了新的。省下来的不光是敲字的功夫，还有改了一处忘了另一处的那个心事。

## gcc -E 看一眼抄进来的样子

`#include` 干的活儿说出来是朴素的：把文件的原文一字不改地抄进来，抄的位置就是 `#include` 写在的地方。[gcc 的四道工序](../01-first-program/04-what-gcc-does.md)讲过 `-E` 这个停站开关，它让 gcc 停在抄录工序的后面，抄好的成品存成 `.i` 的文件。空口的说法不算数，咱们跑一遍看：

```terminal 抄录之后的 main.i
$ gcc -E main.c -o main.i
$ wc -l main.i
839 main.i
$ sed -n '1,18p' main.i
# 0 "main.c"
# 0 "<built-in>"
# 0 "<command-line>"
# 1 "/usr/include/stdc-predef.h" 1 3 4
# 0 "<command-line>" 2
# 1 "main.c"
# 1 "stats.h" 1



struct ScoreSummary {
    int sum;
    int max;
    double average;
};

struct ScoreSummary summarize(int* scores, int count);
# 2 "main.c" 2
```

`wc -l` 数出来的是 839 行，您的数字多半不是这个。`stdio.h` 展开有多厚是跟着系统走的，对数的事就不必了。咱们看开头的一段就够用了：`sed -n '1,18p'` 干的是把 main.i 的第 1 到 18 行打出来，别的行一概不看。`#` 开头、引号里带文件名的行是编译器记路程用的记号，`# 1 "stats.h" 1` 的意思是“下面的内容来自 stats.h”，紧跟着的就是 stats.h 的原文，字段表和原型一字没动地站在那里。走到 `# 2 "main.c" 2` 的记号处，抄录回到 main.c 自己的正文。stats.h 里写下的每个字，两个 `.c` 就各得一份什么样的拷贝，这就是头文件生效的全部原理。

## 引号和尖括号，找的地方不一样

`#include` 后面的文件名有两种包法，包法是不一样的，找文件的路径也不一样。`"stats.h"` 用的是引号，gcc 拿到它的时候，迈的头一步是去写 `#include` 的那个文件所在的目录里找（`main.c` 待的地方，跟您敲 gcc 命令时站的目录是两回事），这一步没找着的话，接着才去系统的目录里找。`<stdio.h>` 用的是尖括号，gcc 不看当前的目录，直接去系统的目录里找，`/usr/include` 就是这一类的地方，gcc 装好的时候自带了一批公共的头文件，`stdio.h` 的家就在那里。

gcc 真是这么找的吗，咱们挪一次试试。把 stats.h 暂时挪出 headers 的目录，编 main.c 的命令敲下去：

```terminal stats.h 不在，编译当场停下
$ mv stats.h /tmp/stats.h.hidden
$ gcc -std=c17 -Wall -Wextra -c main.c
main.c:1:10: fatal error: stats.h: No such file or directory
    1 | #include "stats.h"
      |          ^~~~~~~~~
compilation terminated.
$ mv /tmp/stats.h.hidden stats.h
```

报错带着自己的行号列号，是编译器的嗓子：`fatal error`（致命错误）比普通的 error 更狠，头文件找不到的话，后面的活儿没法干，编译当场就停了。您挪回来重新编，是一声不吭的，一切还是照旧的。

## 同一个头文件被包两次，编译器当场拦下

现在每个 `.c` 都只包了 stats.h 一回，看着是太平的。不过将来的头文件也会包头文件，咱们把将来的场面摆出来：a.h 的肚子里写上 `#include "b.h"`，两个 `.c` 又各自都包了 a.h 和 b.h，b.h 的内容就在一个 `.c` 里出现了两回。这样的事在小程序里可以躲，在像样的程序里是躲不开的，所以头文件得有防身的办法。

防身的道理要拿事故讲。请您把 stats.h 头上的三行和末尾的一行删掉，留下的只有字段表和原型，再把 main.c 的第一行复制一份贴在它的后面，让 main.c 里接连的两行都是 `#include "stats.h"`，编的命令敲下去：

```terminal 没有保护的 stats.h 被包两次
$ gcc -std=c17 -Wall -Wextra -c main.c
In file included from main.c:2:
stats.h:2:8: error: redefinition of ‘struct ScoreSummary’
    2 | struct ScoreSummary {
      |        ^~~~~~~~~~~~
In file included from main.c:1:
stats.h:2:8: note: originally defined here
    2 | struct ScoreSummary {
      |        ^~~~~~~~~~~~
stats.h:8:21: error: conflicting types for ‘summarize’; have ‘struct ScoreSummary(int *, int)’
    8 | struct ScoreSummary summarize(int* scores, int count);
      |                     ^~~~~~~~~
stats.h:8:21: note: previous declaration of ‘summarize’ with type ‘struct ScoreSummary(int *, int)’
    8 | struct ScoreSummary summarize(int* scores, int count);
      |                     ^~~~~~~~~
```

咱们照[讲读报错办法的章](../01-first-program/03-read-the-error.md)教的只看第一条：`redefinition of ‘struct ScoreSummary’`，说的一件事是重复定义。来龙去脉 gcc 写得很直白：`In file included from main.c:2` 挂的是第二回的包，`originally defined here`（最初定义在这儿）的注记挂在 `main.c:1` 的名下，同一份的原文抄了两遍，字段表就在一个文件里立了两次，编译器是当场拦下的。这是编译这一步的报错，跟上一章链接器的 `multiple definition`（两个 `.o` 各带一份，拼的时候才冲突）不是一站的事，两处叫的都是重复定义，站的位置是不一样的。第二条 error 是带出来的：同一个名字各立了一遍定义，编译器把它们当成两个不同的类型，第二个原型里的类型跟着对不上号了。

stats.h 开头的三行就是防身的办法，请您把它们装回去，动作是下面的：

```c
#ifndef STATS_H
#define STATS_H

struct ScoreSummary {
    int sum;
    int max;
    double average;
};

struct ScoreSummary summarize(int* scores, int count);

#endif
```

连着末一行的 `#endif`，头上的三行合起来叫 include guard（guard 是门卫的意思），全套的本事都写在名字里，咱们挨个看过去。`#ifndef` 是 if not defined 的缩写，讲的是“没登记过 STATS_H 这块牌子的时候，就往下走”。`#define STATS_H` 干的是登记的活儿，挂的就是 STATS_H 的牌子。从这儿到 `#endif` 之间的内容，只在没登记过的时候才被抄进文件。头文件头一回被包的时候，牌子是还没有挂上的，内容抄了进去，牌子也挂上了。第二回再被包的时候，牌子已经在墙上了，`#ifndef` 一看就认了出来，带着编译器跳到 `#endif` 的后面，内容是一行都不抄的。牌子名字 STATS_H 的来历是文件名：字母全换成大写的，中间的点换成下划线，stats.h 就成了 STATS_H。

门卫的本事管不管用，您拿同一副担子再压一遍就知道了。main.c 里连着的两行 `#include "stats.h"` 这回是不动的，编的命令敲下去：

```terminal 有保护，包两次也不怕
$ gcc -std=c17 -Wall -Wextra -c main.c
```

这回是一声不吭的。第二回包的时候内容根本没进来，重复定义自然是无从谈起的。验证完了，请您把 main.c 恢复成一行 `#include "stats.h"`。

## 函数体为什么不放进 stats.h

声明进了头文件，下一个顺理成章的念头是函数体也搬进去，好不好？答案就藏在上一章的词里，“缺一份、多一份”。“多一份”的样子，咱们做个实验把它请出来给您看。

请您把 `summarize` 的函数体从 stats.c 挪进 stats.h，贴的位置在原型的后面、`#endif` 的前面，stats.c 里的函数体删掉，留下的就是 `#include "stats.h"`。改完的头文件是这样的：

```c
#ifndef STATS_H
#define STATS_H

struct ScoreSummary {
    int sum;
    int max;
    double average;
};

struct ScoreSummary summarize(int* scores, int count);

struct ScoreSummary summarize(int* scores, int count) {
    int sum = 0;
    for (int i = 0; i < count; i = i + 1) {
        sum = sum + scores[i];
    }

    int max = scores[0];
    for (int i = 1; i < count; i = i + 1) {
        if (scores[i] > max) {
            max = scores[i];
        }
    }

    struct ScoreSummary report;
    report.sum = sum;
    report.max = max;
    report.average = (double)sum / count;
    return report;
}

#endif
```

编两个 `.c` 的命令您敲下去，各是各的翻译，都是一声不吭的：

```terminal 函数体进了头文件的链接
$ gcc -std=c17 -Wall -Wextra -c main.c
$ gcc -std=c17 -Wall -Wextra -c stats.c
$ gcc main.o stats.o -o stats
/usr/bin/ld: stats.o: in function `summarize':
stats.c:(.text+0x0): multiple definition of `summarize'; main.o:main.c:(.text+0x0): first defined here
collect2: error: ld returned 1 exit status
```

报的又是 `multiple definition`，这回的来路值得咱们看清楚。头文件的身份是“每个 `.c` 都要看的话”，gcc 把它原样抄进了 main.c，也原样抄进了 stats.c。函数体就在它们的里面，于是两个 `.o` 各带一份 `summarize` 的机器码，链接器对名字的时候，一对重复的名字就现了形。声明放在头文件里是没事的，因为名号报上几遍也都不算数的，函数体放进去的时候，干的事就是给每个 `.c` 都发一份的正文，正文是只能有一份的。函数体的家在 `.c` 文件里，头文件管的只是名号，这个分工就是头文件的用法。

笔者在这里也交个底：当时是手懒了，把函数体抄进了 stats.h，stats.c 里自己的一份没有删，同一个文件里立了两份正文，编译器当场报的是 `redefinition of ‘summarize’`，根本没有走到链接的跟前。一份的正文放一个文件，两边就都犯不着了。

实验做完了，请您把函数体从 stats.h 里删掉，放回 stats.c 里原来的位置（`#include "stats.h"` 的下面），两个 `.o` 重新编了，链接和运行的活儿跟着补上，四行的报告照旧回来。

## 去掉 stats.h 的保护，再听一回编译器的报错

门卫的本事看过一遍了，轮到您亲手把它卸下来再装回去。做法是下面的三句命令，都是在 headers 的目录里做的：

```bash
sed -i '/#ifndef STATS_H/d; /#define STATS_H/d; /#endif/d' stats.h
sed -i '1a #include "stats.h"' main.c
gcc -std=c17 -Wall -Wextra -c main.c
```

头一句把 stats.h 里的三行门卫删掉了（`sed -i` 是直接改文件的命令，斜杠中间写的是删行的条件）。第二句往 main.c 的头上再添一行 `#include "stats.h"`，凑成同一个文件包两回的样子。第三句干的活儿是编它。报的会是哪一句，请您猜一猜，猜完了动手看。

::: details 参考答案
您看到的报错是 `redefinition of ‘struct ScoreSummary’`，跟前面的一回一字不差，`conflicting types for ‘summarize’` 的连带也是跟着来的。

门卫卸掉了以后，第二行 `#include` 把 stats.h 的原文又抄了一遍，字段表在同一个文件里立了两次，编译器就在编译这一步拦下了，上一章链接器的 `multiple definition` 管不到这儿，因为程序压根还没走到链接的跟前。装回去的办法您也是见过的，一共三句：往 stats.h 的开头放回 `#ifndef STATS_H` 和 `#define STATS_H`，末尾的地方放回 `#endif`，把 main.c 恢复成一行 include 的写法，两个 `.o` 重新编了，链接和运行的活儿跟着补上，四行的报告照旧回来。
:::

改一个 stats.c 的时候，两步编译只重编它的 `.o`，不过哪份改过、哪份没改，还得靠您自己记。下一章建 make 目录的时候，记性和手艺都交给一个叫 make 的工具，记手续的活儿就归 make 了。
