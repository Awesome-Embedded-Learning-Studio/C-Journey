---
title: "一次编译多个文件"
description: "写一份最小的 Makefile，让 make 一条命令编出程序，改一个文件只重编它。"
chapter: 33
order: 33
tags: [build, multi-file]
difficulty: beginner
platform: host
c_standard: 17
---

# 一次编译多个文件

到这儿你已经会把程序拆成三个文件：main.c、stats.c 和 stats.h。你也习惯了三步分开走：每个 .c 编成 .o，你把 .o 链接成可执行文件。这一章我让你少敲键盘。等这一章的 Makefile 写好，你敲一次 make 就能把整个程序编出来，你只改一个文件的时候，它只重编你改过的那个。

## 每次改完，三条命令都要重敲

上一章你把声明搬进了 stats.h，main.c 里只剩下了 main，stats.c 里放着 summarize 的定义。这一章我把读文件换成了写死的一组数，这样你在哪儿都能跑这个例子。你把三个文件编成可执行文件 stats，敲的是下面三条命令：

```bash
gcc -std=c17 -Wall -Wextra -c main.c
gcc -std=c17 -Wall -Wextra -c stats.c
gcc main.o stats.o -o stats
```

三条命令你一条也不能少。你改了 stats.c，你得把三条从头再敲一遍，哪怕 main.c 里你一个字都没改。你一天改上几十次，你的键盘就受不了了。

三个源文件我放在这一章的示例目录里。你要跟着敲，就把 [main.c](../../examples/07-files-modules/33-makefile/main.c)、[stats.c](../../examples/07-files-modules/33-makefile/stats.c) 和 [stats.h](../../examples/07-files-modules/33-makefile/stats.h) 复制进你自己的目录。

## 把规则写进 Makefile

我把 Makefile 写成一份普通的文本文件，你把它放在源码旁边，它的文件名就叫 Makefile。make 是装在你系统里的一个程序，它照 Makefile 里的规则决定跑哪条命令。它读到你写的文件，就知道每个 .o 该用你写的哪条命令生成，最后怎么把 .o 链接成你手里的 stats。我写的 Makefile 长这样：

```make
stats: main.o stats.o
	gcc main.o stats.o -o stats

main.o: main.c stats.h
	gcc -std=c17 -Wall -Wextra -c main.c

stats.o: stats.c stats.h
	gcc -std=c17 -Wall -Wextra -c stats.c

.PHONY: clean

clean:
	rm -f main.o stats.o stats
```

你在第一行能看到冒号把一行分成了两半。冒号前面写的是 stats，它是你要生成的东西。冒号后面写的是 main.o 和 stats.o，它们是生成 stats 靠的东西。make 会看你目录里的 main.o 和 stats.o 在不在，再看它们是不是比你上次编出的 stats 新。

make 不给目标名的时候，做的是第一个目标，你把链接规则写在最前面，你一敲 make 就会编出 stats。

冒号下面的链接命令，把两个 .o 链接成你手里的 stats。命令前面你得留一个制表符，它才算 Makefile 的命令。制表符这件事你最容易错，我放到后面单独说。

make 还要知道每个 .o 是怎么来的，你在下面给它写两条规则。main.o 靠的是 main.c 和 stats.h，对应的命令只编译 main.c。stats.o 靠的是 stats.c 和 stats.h，对应的命令也只编译 stats.c。

stats.h 写在两个 .o 的依赖里，你改了它，两个 .o 都会给你重编，因为它们的依赖更新了。你不写它，你改了头文件，make 就不知道你的头文件动了。

## 跑一次 make

你在源码目录里敲 make，它就会把你的三条命令依次跑一遍：

```bash
make
```

```text
gcc -std=c17 -Wall -Wextra -c main.c
gcc -std=c17 -Wall -Wextra -c stats.c
gcc main.o stats.o -o stats
```

make 会把你的每一条命令打印出来，打印完了再执行，所以你看到的和手敲时一样。编完你运行 stats：

```bash
./stats
```

```text
总分 415
最高分 95
平均分 83.0
```

stats 打印的分数来自 main.c 里的数组，总分、最高分和平均分都是你在 stats.c 里算的。

你再敲一次 make，它什么都不会给你做：

```bash
make
```

```text
make: 'stats' is up to date.
```

你手里的 stats 比两个 .o 都新，make 看一遍时间就收工了。

## 目标和依赖

冒号前面的那半，是你想生成的目标。冒号后面的那半，是它靠着的依赖。

make 把每个目标的修改时间和依赖的修改时间放在一起比。只要有一个依赖比你的目标新，它就会重做你的目标。依赖都比你的目标旧，make 就什么都不给你做。

依赖是传递的。你改了 stats.c，你的 stats.o 就比它旧，make 就会给你重编 stats.o。新的 stats.o 又比 stats 新，make 就得把你的 stats 再链接一遍。你的 main.o 还在那儿，因为 main.c 和 stats.h 你都没碰。

## 只改 stats.c

我在 stats.c 顶上加了一行注释，函数一行你也没动。你再敲 make，看它的反应：

```bash
make
```

```text
gcc -std=c17 -Wall -Wextra -c stats.c
gcc main.o stats.o -o stats
```

只有 stats.o 重编了，你的 main.o 一动没动，因为你没碰 main.c 和 stats.h。

make 不看你改了哪一行，它只看文件的时间。你改一行注释和改一处真代码，它分不出你改的是注释还是代码。

你改 stats.h 试试，make 会把两个 .o 都给你重编一遍，也会跟着给你重新链接。你把 stats.h 写在两个 .o 的依赖里，make 才知道你的头文件改过了。

## clean 删掉编出来的文件

你编的次数多了，你的目录里会攒下 .o 和 stats。我加一个 clean 目标，你敲 make clean，它就把编出来的 .o 和 stats 删掉：

```make
.PHONY: clean

clean:
	rm -f main.o stats.o stats
```

我给 clean 安排的不是一个文件，它只是一串你要 make 执行的动作。你的目录里真有一个叫 clean 的文件时，make 会以为目标已经在了，它就不会给你跑命令。

`.PHONY: clean` 这一行你写给 make 看，它替你告诉 make，clean 不是你要生成的文件。你写上它，你的目录里有没有 clean 这个文件，make 都会执行你写的命令。

你敲一次 `make clean`，看它的输出：

```bash
make clean
```

```text
rm -f main.o stats.o stats
```

这一行也是 make 打印给你的，它把每条命令读给你听，读完了才执行。

## 命令前面必须是一个制表符

你在编辑器里敲规则的时候，最容易出错的是命令前面那个字符。它必须是一个真正的制表符，你按一下 Tab 键打出来的那个。

你拿四个空格开头，make 就不认你敲的空格，它会给你报 missing separator。有的编辑器会把 Tab 键自动换成几个空格，你改完存盘之前，你把它的缩进设置检查一遍。

我把 Makefile 里的制表符全换成空格，你再跑一次 make，它停在了第 2 行：

```bash
make
```

```text
Makefile:2: *** missing separator.  Stop.
```

第 2 行写的是链接命令。make 读到行首的空格，它知道这里该是你的命令，可它找不到你敲的制表符，就停下了。

你把编辑器里显示空白字符的开关打开，你能一眼分开制表符和空格。你改完存盘，make 认了，你接着往下编。你机器上的 make 版本略低，报的是同一句。

你写的 Makefile 只认目录里的三个源文件。下一章你换一个更像是题目的活：把能装整数的动态数组做成一个小库，编译和链接的那部分你还会用上。
