---
title: "一次编译多个文件"
description: "写一份最小的 Makefile，一句 make 就把程序编好，改一个文件只重编一个，clean 一敲目录就干净。"
chapter: 33
order: 33
tags: [multi-file]
difficulty: beginner
platform: host
c_standard: 17
---

# 一次编译多个文件

三个文件的程序，从头编一遍要敲的是三条命令，改了 stats.c 以后，哪条能省、哪条不能省的事，就得您自己记着了，省错了对象，跑出来的就是上一回的旧程序。手续全在您的脑子里装着，文件少的时候还兜得住，再往后添 `.c` 的时候，心就操不过来了。咱们把清单写进了文件里，交给一个叫 make 的工具去办，清单文件的名字叫 Makefile，是它认的写法，头一个字母是大写的，后缀是一个都没有的。

家当从 headers 的目录里搬，咱们安的新家是 make 子目录。回程是这样的：

```bash
cd ~/c-journey
mkdir make
cp headers/main.c headers/stats.c headers/stats.h make/
cd make
```

## 目标、依赖、命令，三样各管一段

Makefile 的内容是一份清单，清单上的每条规则要分三段来读。下面的内容请您敲进 [Makefile](../../examples/07-files-modules/33-makefile/Makefile)：

```makefile
stats: main.o stats.o
	gcc main.o stats.o -o stats

main.o: main.c stats.h
	gcc -std=c17 -Wall -Wextra -c main.c

stats.o: stats.c stats.h
	gcc -std=c17 -Wall -Wextra -c stats.c

clean:
	rm -f *.o stats

.PHONY: clean
```

冒号前面的名字是目标（target），要造出来的东西就叫这个名字。冒号后面的文件是依赖（prerequisite），造目标要用的原料全列在这儿。Tab 开头的一行是命令（recipe），写的是怎么从依赖把目标造出来。第一条规则说的是 stats 这个程序靠 main.o 和 stats.o 两个文件拼成，拼的命令就是您手敲过的链接命令。第二条说 main.o 是从 main.c 翻译出来的，第三条说的是 stats.o 的翻译，用的原料是 stats.c。两条 `-c` 命令的写法，您都敲得出来。

依赖里的 stats.h 值得停一下，main.o 和 stats.o 的原料清单里都写着它。缘故是头文件改了以后，包它的 `.c` 编出来的 `.o` 就全是旧的了，两个都是要重翻的。清单的末尾还有一条 clean 规则，它管的是清场，rm 的命令敲下去以后，`.o` 和程序就都没了，用处跟一块橡皮是一样的。`.PHONY` 这一行是给 clean 上户口的，户口本上登记的身份是假目标，说清了目录里的文件名单跟它没有关系，它的用处，咱们在后头的实验里见。

## 命令前面站着的必须是一个 Tab

清单的敲法有一个要命的讲究：命令一行的开头必须是一个真正的 Tab（键盘上大写字母旁边那个键敲出来的制表符），空格是一个都不行的。空格要是混了进去，您就等着 make 当场翻脸吧：

```terminal 命令行用了空格
$ make
Makefile:2: *** missing separator.  Stop.
```

`missing separator`（缺分隔符）说的是第 2 行的命令前头没有它认的记号，make 是一个上了年头的工具，这门认 Tab 不认空格的做派它守了几十年。敲的时候在 VS Code 里按 Tab 键，落进文件的就是真 Tab，不放心的话，`cat -A Makefile` 能替您验货（`-A` 会把看不见的字符显形）：

```terminal cat -A 显出 Tab 的真身
$ cat -A Makefile
stats: main.o stats.o$
^Igcc main.o stats.o -o stats$
$
main.o: main.c stats.h$
^Igcc -std=c17 -Wall -Wextra -c main.c$
$
stats.o: stats.c stats.h$
^Igcc -std=c17 -Wall -Wextra -c stats.c$
$
clean:$
^Irm -f *.o stats$
$
.PHONY: clean$
```

咱们数一数：命令行的条数是四条，每条的头一个字符都是 `^I`，清单就是没敲错的。空格换回了 Tab 再敲 make，三条命令一口气就跑完了，stats 也跟着编出来了。

## 一句 make，三条命令的事它全办了

头一回在干净的目录里敲 make，它的动作是这样的，您看：

```terminal 头一回 make
$ make
gcc -std=c17 -Wall -Wextra -c main.c
gcc -std=c17 -Wall -Wextra -c stats.c
gcc main.o stats.o -o stats
$ ./stats
人数：10
总分：730
最高分：95
平均分：73.0
```

敲进去的是一个词，打出来的是三条命令加一个能跑的程序。make 拿到清单以后干的事是排好了次序的：目标的名字是一个都没报的，它做的就是清单上的头一个目标 stats。stats 要用的两个 `.o` 在目录里是找不到的，那就照着各自的规则去造。造 `.o` 用的原料是 `.c` 和 stats.h，这些是现成的源文件，于是两条 `-c` 的命令跑完以后，链接的一步跟上，stats 就落了地。您报上去的只有一个词，路上的步骤是清单替您记的。

编完的目录里您再敲一回 make，这回它一条命令都不跑了，说的话就剩一句 `make: 'stats' is up to date.`，意思是 stats 已经是新的了：

```terminal 第二回 make
$ make
make: 'stats' is up to date.
```

这回命令的影子一条都没见着，您说它怎么就知道都是新的？这就要说到 make 看家的本事了。

## 改了哪份，make 比时间就知道

上一节的头一回是好办的，满目录都是新的文件，一路编过去就成了。真正的功夫在改动以后，请您给 stats.c 的尾巴上添一行注释，改完了再敲 make：

```terminal 改了 stats.c 以后
$ make
gcc -std=c17 -Wall -Wextra -c stats.c
gcc main.o stats.o -o stats
$ ./stats
人数：10
总分：730
最高分：95
平均分：73.0
```

您改了 stats.c 的话，跑的是两条命令，一条是 stats.o 的重编，另一条是链接的活儿，main.o 是提都没被提到的。make 会把文件最后改动的时间记下来，造 main.o 用的是那时的 main.c，眼下的 main.c 没有比 main.o 更新的动静，它就跳过去了。改了 stats.h 再敲 make，场面就不同了：

```terminal 改了 stats.h 以后
$ make
gcc -std=c17 -Wall -Wextra -c main.c
gcc -std=c17 -Wall -Wextra -c stats.c
gcc main.o stats.o -o stats
$ ./stats
人数：10
总分：730
最高分：95
平均分：73.0
```

这回两个 `.o` 都重编了。头文件进了依赖的名单，功效就在这儿：stats.h 动了，包它的两个 `.c` 编出来的 `.o` 全旧了，谁都是躲不掉的。忘了把 stats.h 写进依赖的清单，make 是会认为两个 `.o` 还新鲜着的，头文件改了也是白改的，程序里跑的还是老接口，这就是依赖要列全的缘故。笔者多一句自己的偏心：依赖名单里 stats.h 的一行是最容易被漏写的，写上了它，头文件的每一次改动都有 make 替您盯着。改 main.c 的结果您自己都能报出来了，重编的对象换成了 main.o，stats.o 是不动的。拿不准哪几条要跑的时候，您就给 make 的后面跟一个 `-n`，它把要执行的命令念一遍给您听，一条都是不真跑的。这回拿的还是 stats.c，往它的尾巴上再添一行注释，改好了就敲 make -n：

```terminal make -n 只念不做
$ make -n
gcc -std=c17 -Wall -Wextra -c stats.c
gcc main.o stats.o -o stats
```

念出来的两条算不算数，您紧跟着敲一回真 make 就知道了：

```terminal 真 make 跟上
$ make
gcc -std=c17 -Wall -Wextra -c stats.c
gcc main.o stats.o -o stats
```

真 make 跑的也是两条，跟 `-n` 念的一模一样。大的改动要做的时候，咱们拿 `-n` 探一遍路，心里就有数了。

## make clean 和 .PHONY

编出来的 `.o` 和 stats 免不了要清场重来，您手上有 clean 的规则当橡皮使，make clean 的命令敲下去：

```terminal make clean 抹平目录
$ make clean
rm -f *.o stats
$ ls
Makefile  main.c  stats.c  stats.h
```

`.o` 和 stats 没了，留下的是四个源文件，一句 make 就又能从头编一遍了。橡皮也有闹脾气的时候，咱们看：目录里要是冒出来一个叫 clean 的文件（敲错命令造出来的、下载来的，什么来路都有可能），把带 `.PHONY` 的行删掉再敲 make clean，make 说的就是 `'clean' is up to date.`。它把目录里那个叫 clean 的文件当成了要造的目标，一看它是最新的文件，就认定活儿是早干完了的。`.PHONY: clean` 这一行就是防这个的，它跟 make 讲明了 clean 的身份是假目标，跟目录里的文件没有关系，牌子挂上了，make clean 照样抹它的目录，同名文件是搅不了局的。

## 添上 run 目标，编和跑就是一句话的事

编完了顺手跑一遍是常有的动作，这样的动作也能写进清单。Makefile 的末尾请您把下面两条添上去：

```makefile
run: stats
	./stats
```

run 这个目标要的原料是 stats，命令的事就是把 stats 跑起来。添完了您就敲 `make run`（从干净的目录起头）：

```terminal make run 连编带跑
$ make run
gcc -std=c17 -Wall -Wextra -c main.c
gcc -std=c17 -Wall -Wextra -c stats.c
gcc main.o stats.o -o stats
./stats
人数：10
总分：730
最高分：95
平均分：73.0
```

您敲下 make run 的时候，stats 在目录里是找不到的，make 就照着清单把它造了出来，造完接着执行 run 自己的命令，编和跑的事一口气全办完了。程序是现成的，make run 跑的只有最后一行，编的功夫都省下了。

## 单元七自查

单元七收的是第 29 到 33 章的活儿，下面的题目一章一道，每一道都请您自己动手验。

数据是存进文件里才留得住的。请您从空的目录起步，编一个把 98、85、72 的三个成绩写进 unit.txt 的程序，一行一个的放法，写完了用 `cat unit.txt` 验收，三行的顺序和数字都对了才算过。

::: details 参考答案
答案的文件是 [ex1_write_three.c](../../examples/07-files-modules/33-makefile/ex1_write_three.c)。`fopen("unit.txt", "w")` 拿到 `NULL` 的时候报一句并且 `return 1;`，三个的成绩用循环 `fprintf` 写进去，收尾的 `fclose` 不能忘。编出来跑了一遍，您用 `cat unit.txt` 验收，打出来的是三行：

```text
98
85
72
```
:::

读不到的文件要有像样的下场。请您写一个去读 `nope.txt` 的程序，文件是不存在的，程序要有一条说得清的提示，收场的时候返回 1。验的办法是跑完敲 `echo $?`。

::: details 参考答案
答案的文件是 [ex2_read_missing.c](../../examples/07-files-modules/33-makefile/ex2_read_missing.c)。`fopen("nope.txt", "r")` 拿到的是 `NULL`，印出来的一句是 `nope.txt 打不开，名字和位置都要看一眼。` 然后 `return 1;`。跑完了敲 `echo $?`，您看到的是 `1`。

```terminal 跑一遍的样子
$ ./ex2_read_missing
nope.txt 打不开，名字和位置都要看一眼。
$ echo $?
1
```
:::

链接这一步认的是名单，请您在 make 目录里把链接命令敲成 `gcc main.o -o stats`（stats.o 是没递的），报错是哪一句？缺的实现在哪个文件里？

::: details 参考答案
您看到的报错是 `undefined reference to ‘summarize’`，嗓子是从 `/usr/bin/ld` 起的，是链接器的嗓子。缺的实现在 stats.c 里，stats.o 是不递过去的，summarize 就是没有着落的，补上了它，链接就过得去了。

```terminal 少递一个 .o
$ gcc main.o -o stats
/usr/bin/ld: main.o: in function `main':
main.c:(.text+0x75): undefined reference to `summarize'
collect2: error: ld returned 1 exit status
```
:::

头文件里放的是名号，请您想一想 stats.h 为什么只放声明的、不放函数体？把函数体搬进 stats.h 的时候，两个 `.c` 都包了它，报错的步子在哪儿、说的是哪一句？

::: details 参考答案
咱们把道理串一遍：声明是只报名号的，报几遍也都不出事的。函数体是正文的部分，谁包了谁就得带一份，两个 `.c` 是一人一份的，链接器对名字的时候，一对重复的名字就现了形。报错出来的位置是链接这一步，起头的是 `/usr/bin/ld`，说的是 `multiple definition of ‘summarize’`，编译那一步反而是无声的。

```terminal 函数体进了头文件
$ gcc main.o stats.o -o stats
/usr/bin/ld: stats.o: in function `summarize':
stats.c:(.text+0x0): multiple definition of `summarize'; main.o:main.c:(.text+0x0): first defined here
collect2: error: ld returned 1 exit status
```

实验做完了，把现场还原了再往下走，因为下一题用的还是同一个目录。把 stats.h 里的函数体删掉，放回 stats.c 里原来的位置（`#include "stats.h"` 的下面），然后您敲一回 make，它就把两个 `.o` 都重新编了一遍，链接也过得去了。
:::

make 比的是时间，请您往 stats.c 的末尾添一行注释，`make -n` 敲下去看它预告的是什么，再敲一回真的 make，两回的命令各是哪几条？

::: details 参考答案
您做下来会发现，两回的命令都是两条，第一条的活儿是编译 stats.o，另一条是链接的 `gcc main.o stats.o -o stats`。stats.c 是比 stats.o 新的，重编的只有它，main.c 是不动的，main.o 就跳过去了。`make -n` 念的和真 make 做的一字不差，差别是 `-n` 的那回一条都不真跑。

```terminal 先念后做
$ make -n
gcc -std=c17 -Wall -Wextra -c stats.c
gcc main.o stats.o -o stats
$ make
gcc -std=c17 -Wall -Wextra -c stats.c
gcc main.o stats.o -o stats
```
:::

make clean 把目录抹平了，一句 make 让 stats 站了回来，三条命令是 make 替您敲的，您敲的只有 make 一个词。
