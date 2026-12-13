---
title: "把程序分成多个源文件"
description: "把一个统计程序拆成 main.c 和 stats.c，分别编译再链接成一个程序，读懂链接器开口时报的错。"
chapter: 31
order: 31
tags: [multi-file]
difficulty: beginner
platform: host
c_standard: 17
---

# 把程序分成多个源文件

一个 `.c` 文件从几十行长到几百行的时候，毛病是慢慢显出来的：想看统计怎么算的，您得滚过一屏的打印。想改一行打印的字的时候，又得越过几段的循环。文件越大的时候，找东西花的时间越多，改东西的时候心里越没底，因为谁也说不准一次改动会碰坏的地方在哪。办这个难处的路子，是把一个大的 `.c` 分成几个小的，每个小的管一件事，编译的时候也是各编各的。

拆分的对象咱们已经备好了，就是一个把一组成绩统计出总分、最高分、还有平均分的单文件程序。[上一章收尾时](30-files-read.md)说要动刀的，是 `scores.c` 这样的统计程序，动刀的地方就在马上要建的 split 里。要从头敲的程序名字是定好的 `scores_before.c`，`_before` 记的是拆分前的样子。它是 `scores.c` 本尊的缩小版：成绩写死在数组里，报表多的是一行总分，拆分的戏在结构上。成绩是写死在数组里的（读文件要做的检查上一章刚练过，搬来用也是接得上的，不过眼下的戏在拆分上，读数就用了最简单的写法），您把它照着敲进 split 里就是了，重点全在把它分开的手续上。还有一件得提醒的事：上一章收了工，咱们手里的终端还停在 read-file 里，不敲 cd 的话 split 会建进它的里面。回程的路子还是老样子，三句是这样的：

```bash
cd ~/c-journey
mkdir split
cd split
```

## 统计和打印挤在同一个 main 里

头一个版本是完整的单文件程序，请您敲进 [scores_before.c](../../examples/07-files-modules/31-multiple-files/scores_before.c)，文件名是定好了的：

```c
#include <stdio.h>

int main(void) {
    int scores[] = {72, 95, 60, 88, 45, 79, 91, 63, 87, 50};
    int count = 10;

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

    double average = (double)sum / count;

    printf("人数：%d\n", count);
    printf("总分：%d\n", sum);
    printf("最高分：%d\n", max);
    printf("平均分：%.1f\n", average);
    return 0;
}
```

数据是排在最上头的，统计的循环居中，打印垫在了最后，全都在 main 的肚子里。编出来跑了一遍，笔者录下的输出是这样的：

```terminal 编译并运行单文件版
$ gcc -std=c17 -Wall -Wextra scores_before.c -o scores_before
$ ./scores_before
人数：10
总分：730
最高分：95
平均分：73.0
```

程序是对的，四行的报告一个数都不差。不过咱们看这个 main 的结构：真正算数的部分是中间两段的循环，头尾都是伺候它们的，数据是喂给循环的原料，打印是把循环的结果报出来的。算法和流程挤在一个函数的肚子里，两个都挪不动：以后您想把统计拿去给另一个程序用，得从 main 的肚子里把统计的循环挖出来。想改打印报告的格式的时候，又得小心别碰着上头的循环。等这个文件再长下去的时候，往里加算不及格的人数、按成绩排序之类的功能，main 就更难找了。

拆的刀口咱们就用在这儿了：把统计的循环搬出去，装进一个自己的 `.c`，main 留下的就只有数据和打印。

## 统计搬进 stats.c，main 留下数据和打印

拆出来的程序有两个文件。`stats.c` 管的是统计，它对外交出的函数是 `summarize`。`main.c` 管的是数据和打印，咱们要用统计的时候，喊的名字是 `summarize`。

接口是这么定的：`summarize` 收两个参数，一个是数组头一个元素的地址 `int* scores`，一个是成绩的个数 `int count`。交回的数有三个，跟 struct 里的三个字段是对上号的：sum 装的是总分，max 装的是最高分，average 装的是平均分。麻烦就在这儿出现了。函数的 `return` 一次只能带回一个值，三个数是带不动的。打包的办法是这样的：把三个数装进一条记录里，交回去的是整条记录。这个记录的类型，就是咱们定的新结构体：

```c
struct ScoreSummary {
    int sum;
    int max;
    double average;
};
```

结构体是把几个值捆成一条记录的办法，咱们在[讲结构体的章](../05-arrays-text/23-structs.md)里见过它的用法，`b = a` 的整条拷贝对它也管用。`summarize` 的返回值就是一整条的 `ScoreSummary`，main 收下的是整条记录，打印的时候从里面取字段。

请您敲进 [main.c](../../examples/07-files-modules/31-multiple-files/main.c)：

```c
#include <stdio.h>

struct ScoreSummary {
    int sum;
    int max;
    double average;
};

struct ScoreSummary summarize(int* scores, int count);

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

main 里的调用咱们看一下：跟从前调 `printf` 是一个路数，不过数组名字 `scores` 递给收 `int*` 的参数，递过去的是头一个元素的地址，指针指向数组的办法在[讲指针指向数组的那一章](../06-pointers/25-pointer-and-array.md)练过了。打印的项里有三个字段带着 `report.` 的前缀，因为四个数里有三个装在 `summarize` 交回来的记录里。

请您留神看 main 的开头：`struct ScoreSummary` 的定义和 `summarize` 的原型在 main.c 里也放了一份，跟 stats.c 里的重复了。这个安排一眼看着是别扭的，其实是躲不掉的，等编译讲完了，咱们专门做一个实验来验证它为什么躲不掉。

接着请您敲进 [stats.c](../../examples/07-files-modules/31-multiple-files/stats.c)，统计的两段循环就住在它的肚子里：

```c
struct ScoreSummary {
    int sum;
    int max;
    double average;
};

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

咱们再看 stats.c 的头上：连 `#include <stdio.h>` 都没有，原因是它不打印任何的字。算好的三个值装进 `report` 这个记录里，`return` 回去的是整条记录。求和跟找最高分照的是 scores_before.c 里的老写法，一个字都是原样搬来的，只是搬了个家。

## 各编各的，再把 .o 接成程序

咱们从[第 3 章引入警告选项的那天](../01-first-program/03-read-the-error.md)说起，编译命令的样子就没有变过：`gcc -std=c17 -Wall -Wextra 文件.c -o 程序`，一条命令从源码直达能跑的程序。[把 gcc 的一道命令分成四道工序来看的那篇](../01-first-program/04-what-gcc-does.md)交代过，这样的命令其实是四道工序连着干完的，平时中间的产物用完就丢，所以 `ls` 里从来只见着 `.c` 和程序。现在命令要换个样子了，手续就分成了两步来走。

您要敲的头一步是编译的工序，`-c` 让 gcc 在第三道工序的后面停站，把翻译好的机器码存成 `.o` 文件：

```terminal 把两个 .c 各编成 .o
$ gcc -std=c17 -Wall -Wextra -c main.c
$ gcc -std=c17 -Wall -Wextra -c stats.c
$ ls -l
total 36
-rw-rw-r-- 1 student student   494 Dec 11 18:30 main.c
-rw-rw-r-- 1 student student  2048 Dec 11 18:30 main.o
-rwxrwxr-x 1 student student 16024 Dec 11 18:30 scores_before
-rw-rw-r-- 1 student student   573 Dec 11 18:30 scores_before.c
-rw-rw-r-- 1 student student   512 Dec 11 18:30 stats.c
-rw-rw-r-- 1 student student  1448 Dec 11 18:30 stats.o
```

清单里的 `main.o` 和 `stats.o` 就是两个目标文件（`.o` 的 `o` 来自 object，目标是它的意思，它早在 [gcc 的四道工序](../01-first-program/04-what-gcc-does.md)编 `hello.o` 的时候露过一面）。它们的权限是 `-rw-rw-r--`，跟 scores_before 的 `-rwxrwxr-x` 差一个 `x`：目标文件是个半成品，机器码是在手的，可是还接不上别家的实现，拿去运行的话系统会拒收。日期和时间每台机器每回编译出来的都不一样，看的办法是认列不认字。属主名一列写的是 student，那是沙箱里的用户，您那边是您自己的用户名。

您要敲的下一步是链接，把两份 `.o` 拼成一个能跑的程序：

```terminal 链接并运行
$ gcc main.o stats.o -o stats
$ ./stats
人数：10
总分：730
最高分：95
平均分：73.0
```

四行的报告跟单文件版一个字不差。干拼装活儿的是链接器，咱们在 [gcc 的四道工序](../01-first-program/04-what-gcc-does.md)里听过它的名字，它的大名是 `ld`，报错的时候它就会出面。`summarize` 的实现在 stats.o 里，用到它的代码在 main.o 里，链接器把两个文件对到了一起，把 main.o 里空着的名字补上住址，程序才落了地。

## nm 看看两个 .o 里记了哪些名字

链接器拼装靠的是文件里记的名字。有个工具 `nm` 能把 `.o` 里记的名字清单摆出来（nm 是 names 的缩写），咱们对着两份的清单看：

```terminal nm 列出两个目标文件的名字
$ nm main.o
                 U __stack_chk_fail
0000000000000000 T main
                 U printf
                 U summarize
$ nm stats.o
0000000000000000 T summarize
```

每行开头的字母是名字的身份，咱们一行一行地认过去：`U` 的意思是 undefined，说的是这个文件用到了这个名字，可是实现不在自己的肚子里，等着别人给的。`T` 是 text（代码段的名字），意思是这个函数的机器码就在这个文件里。main.o 的清单上，`printf` 和 `summarize` 都是挂 `U` 的，`printf` 的实现由标准库出，`summarize` 的实现由 stats.o 出。`__stack_chk_fail` 也是挂着 `U` 的，它是编译器默认往 main 里加的一道保护（[第 21 章越界时](../05-arrays-text/21-out-of-bounds.md)报的护栏干的正是它的活儿），检查用的函数同样是借来的，所以也挂着 `U`。

stats.o 的清单咱们再看一眼，上面写着的只有一行，写的是 `T summarize`。它自己不用别家的任何东西，它只管交自己的货。链接器干的活儿，就是把一份清单上的 `U` 跟别的清单上的 `T` 一个一个对上号，对不上的，就是一会儿要看的报错。

## main.c 开头那份声明，删了会怎样

咱们说声明为什么要在 main.c 里再放一份，答案在编译器看世界的范围上：编译器编 main.c 的时候，眼里的文件只有一个 main.c，stats.c 里有什么、`summarize` 长什么样，它是一个字都不知道的。main.c 里的调用要过编译器的眼，它就得知道 `ScoreSummary` 这个名字下的记录占多少字节、`summarize` 收的是什么交的是什么，开头的定义和原型就是干这个用的。

咱们做个实验。请您复制一份 `main.c` 另存成 `no_decl.c`，在编辑器里把开头的 struct 定义和原型（第 3 到第 9 行）整个删掉，编了一遍，报错是笔者录下的样子：

```terminal 编删掉声明的版本
$ cp main.c no_decl.c
$ gcc -std=c17 -Wall -Wextra -c no_decl.c
no_decl.c: In function ‘main’:
no_decl.c:8:12: error: variable ‘report’ has initializer but incomplete type
    8 |     struct ScoreSummary report = summarize(scores, count);
      |            ^~~~~~~~~~~~
no_decl.c:8:34: warning: implicit declaration of function ‘summarize’ [-Wimplicit-function-declaration]
    8 |     struct ScoreSummary report = summarize(scores, count);
      |                                  ^~~~~~~~~
no_decl.c:8:25: error: storage size of ‘report’ isn’t known
    8 |     struct ScoreSummary report = summarize(scores, count);
      |                         ^~~~~~
no_decl.c:8:25: warning: unused variable ‘report’ [-Wunused-variable]
```

照[讲读报错办法的章](../01-first-program/03-read-the-error.md)教的只看第一条：`variable ‘report’ has initializer but incomplete type`，说的是 `report` 这个变量不完整。定义删了以后，`ScoreSummary` 这个名字对编译器来说是听过的，一条记录占的字节数它说不出来，`report` 就没法落地了。第二行的 warning 也是同根的：没人跟它打过 `summarize` 的招呼，编译器就自作主张地假定这个函数返回 `int`（[讲函数为什么值得写的那一章](../04-functions/15-why-functions.md)提过一句：GCC 14 起，这样没声明的调用是直接算 error 的，warning 都轮不上了）。后面两条都是连带的回声。笔者头一回看这样一份报错的时候，还当是出了四个独立的错，其实四条都指着同一件事：声明的纸条没递到编译器的手上。

四条的报错咱们归拢一下：全部出在编译这一步，每条都带着自己的文件名和行号，是编译器的嗓音。实验做完了把 `no_decl.c` 删掉就行，main.c 是原封没动的。

隐患也是从这儿来的：同一份声明抄在两个文件里，哪天 `summarize` 的接口改了（比如加了一个参数），您改了 stats.c 里的一份，忘了改 main.c 里放着的另一份，两份声明就对不上了。对不上的错眼下还防不住，收走它的钥匙是头文件，那是[下一章](32-headers.md)的活儿。咱们把这个隐患记下了，往下走的时候心里有数就行。

## 漏了一个 .o，链接器开口

链接这一步的报错实验咱们来做，故意漏一个 `.o`：递过去的只有 `main.o`，stats.o 是扣着不给的，看的是链接器的反应：

```terminal 漏掉 stats.o 的链接
$ gcc main.o -o stats
/usr/bin/ld: main.o: in function `main':
main.c:(.text+0x75): undefined reference to `summarize'
collect2: error: ld returned 1 exit status
```

报错的头一个词就是 `/usr/bin/ld`，链接器出面了，名字在 [gcc 的四道工序](../01-first-program/04-what-gcc-does.md)里是留过的。中间的 `undefined reference to ‘summarize’` 翻过来是“summarize 没有着落”：main.o 的清单上记着要借 `summarize`，链接器把您递过去的 `.o` 翻遍了，一份实现的影子都没有。`main.c:(.text+0x75)` 是这个名字在 main.o 里的位置记号，您那边的数字多半不一样，不过位置的意思是一样的。末尾的 `collect2` 是 gcc 替链接器跑腿的助手，把链接器的失败转成一行 error 报上来。

咱们把报错的两副嗓子分开听：编译器的报错带着自己的文件名和行号，说的是某个文件的某一行写错了。链接器的报错从 `/usr/bin/ld` 起，说的是对名字的事，跟哪一行代码的笔误没有关系。见到 `undefined reference` 的时候，要查的是有没有哪个 `.o` 没递过去、有没有哪个函数只声明了没实现，要查的不是某一行代码的分号。

修好的办法就是把货补齐，咱们把两个 `.o` 一起递：

```terminal 补上 stats.o，链接成了
$ gcc main.o stats.o -o stats
$ ./stats
人数：10
总分：730
最高分：95
平均分：73.0
```

偷懒的路咱们也走一条：两个 `.c` 一起递给 gcc，直达程序的命令是一条。

```bash
gcc -std=c17 -Wall -Wextra main.c stats.c -o stats
```

gcc 替咱们按顺序办了编译加链接的两步，中间的 `.o` 用完就丢，`ls` 里是见不着它们的。跑出来的输出跟刚才的一样，四行的报告贴在下面：

```terminal 一条命令直达
$ gcc -std=c17 -Wall -Wextra main.c stats.c -o stats
$ ./stats
人数：10
总分：730
最高分：95
平均分：73.0
```

笔者平时的用法是这样的：从头全编的时候一条命令省事，改了单个文件单独调的时候两步走得快，因为两步能省下半截的活儿。省的到底是哪一段，下面改文件的实验里有答案。

## summarize 写了两份，链接器又开口

缺一份的实现链接器要报错，多一份的时候它也报。请您把下面这段函数体整个粘到 `main.c` 的尾巴上（原型的后面跟着实现，main.c 就是自己也在交货的了）：

```c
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

编译和链接的两条命令，咱们接着敲：

```terminal 两份 summarize 的链接
$ gcc -std=c17 -Wall -Wextra -c main.c
$ gcc main.o stats.o -o stats
/usr/bin/ld: stats.o: in function `summarize':
stats.c:(.text+0x0): multiple definition of `summarize'; main.o:main.c:(.text+0x10c): first defined here
collect2: error: ld returned 1 exit status
```

咱们看编译的那一步，是一声不吭的：编译器一个文件一个文件地看，main.c 里的 `summarize` 只有一份完整的实现，stats.c 里的也只有一份，各自都是合规的，谁也不欠谁的。对不上号的事出在链接这一步：链接器把所有的 `.o` 摆到一张桌子上对名字，`summarize` 的实现冒出来两份，它不知道该接的是哪一份，报的错是 `multiple definition`（多重定义），`first defined here` 指的出处是最早的一份（`.text+0x10c` 的数字是跟着粘贴位置走的，您看着不一样是正常的）。

咱们把两个实验摆在一起看，是一对：缺一份的实现它报 `undefined reference`，多一份的实现它报 `multiple definition`。两处的报错都出在链接这一步，编译器是一道也拦不住的，因为它压根看不见隔壁的文件。

实验做完了，请您把 main.c 尾巴上粘的函数体删干净，重编 main.o 的命令还是老样子（`gcc -std=c17 -Wall -Wextra -c main.c`），程序就回到能跑的样子。

## 改了一个文件，只重编它

两步编译的价值要拿实验来看。请您往 stats.c 动一下手，头一件的事是在头上加 `#include <stdio.h>`，然后给 `summarize` 的开头（`int sum = 0;` 的上面）加一句打印：

```c
printf("summarize 收到 %d 个数\n", count);
```

您改完了以后只重编 stats.c 的 `.o`，链接和运行的样子如下：

```terminal 只重编 stats.o 再链接
$ gcc -std=c17 -Wall -Wextra -c stats.c
$ gcc main.o stats.o -o stats
$ ./stats
summarize 收到 10 个数
人数：10
总分：730
最高分：95
平均分：73.0
```

您看见报告的前面多出一行，是 stats.c 里新加的一句话说的。整个的手续里，main.c 和 main.o 没挨着一根手指：main.o 是上一回编好的成品，stats.c 没改它的任何东西，拿来接着用是可以的。省下的是 main.c 的一遍翻译，程序小的时候省不了几秒，一个程序几十个 `.c` 的时候，省的就是几十遍的翻译了。

看完把 stats.c 里加的话和头上的 `#include <stdio.h>` 删掉，删完了把 stats.o 重编一遍再链接，输出回到原来的四行。改了的源文件要重编对应的 `.o`，改了没编，程序还是旧的，这跟[第 2 章改 hello.c 忘了重编](../01-first-program/02-edit-and-run-again.md)是同一个道理，只不过现在文件多了，哪一份改过了、哪一份还没动，得您自己心里有数。手续的清单可以写出来，工具拿着它就能自动地办，[写 Makefile 的章](33-makefile.md)干的就是这件事。

## 把 stats.o 换成一个空文件编出来的 .o

链接器认名字的脾气，咱们拿一个空的文件就能试出来。做法是下面的三条命令，都是在 split 目录里做的：

```bash
printf '' > empty.c
gcc -std=c17 -Wall -Wextra -c empty.c
gcc main.o empty.o -o stats
```

`printf ''` 敲出来的是空文件，`empty.c` 里是一个字节都没有的。编成 `empty.o` 的过程是一声不吭的，再拿 `main.o` 配这个两手空空的 `empty.o` 去链接。请您猜一猜链接器会报什么，猜完了动手跑，看报错跟您猜的一样不一样。

::: details 参考答案
报的是 `undefined reference to ‘summarize’`，跟您漏掉 stats.o 的报错一字不差。

文件的名字链接器是不看的，它看的是您递过去的 `.o` 里面的内容：`empty.o` 虽然递过去了，可它的清单上一个名字都没有，`summarize` 的实现还是没有着落。把 `stats.o` 换成任何名字的空 `.o`，报的都是同一个错，名字是顶不了用的，救场的靠山是清单里写着的 `T summarize`。

修好的办法您已经知道了，改回去的命令是：`gcc main.o stats.o -o stats`。
:::

有一件事还悬着的：`struct ScoreSummary` 的定义和 `summarize` 的原型在两个文件里各放着一份，您哪天改了接口、改了一处忘了另一处，程序多半还是编得过也链得过的，编译和链接都不报错的，错落在跑出来的结果上（沙箱里实测了一回，给 `summarize` 的定义多加了一个参数，`main.c` 原封没动的，编译的时候一个警告都没有，链接照常过了，跑出来的总分多了 100）。上面说过的，对不上的错眼下还防不住，这个隐患眼下还留在 split 的目录里。
