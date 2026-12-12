---
title: "编译器替您做了哪些事"
description: "用 -E、-S、-c 亲手留住三样中间文件，说出预处理、编译、汇编、链接各做了什么，见到报错能判断它出在哪一步。"
chapter: 4
order: 4
tags: [toolchain]
difficulty: beginner
platform: host
c_standard: 17
---

# 编译器替您做了哪些事

咱们写下的 hello.c 一共八十八个字节，编出来的 hello 有一万五千九百多个字节，多出来的部分全是 gcc 干活时添的。它不爱解释自己的活儿：咱们敲一行命令进去，出来的是能跑的程序，中间做过什么，终端上是一个字都不提的。两个数都是笔者在 Ubuntu 24.04、gcc 13.3.0 的环境里量出来的，跟您按准备页装出来的是同款，屏幕上的数字差一点不碍事。

从源文件到程序的路上，gcc 其实要走四道工序，咱们用三个开关让它一道一道停，咱们停到哪一站，哪一站的产物就留下来给咱们看。四道都见过面了以后，报错再冒出来的时候，您就能认出它出自哪一道工序，知道查的时候该回到哪儿。

## 四道工序藏在一条命令里

平时咱们敲的 `gcc -std=c17 -Wall -Wextra hello.c -o hello`，其实是四道工序连着干完的：把头文件搬了进来，把 C 翻成了汇编，把汇编装成了目标文件，把目标文件接上了标准库。每道工序的活儿，gcc 手里都有专门的工具，平时一道干完了就交给下一道，中间产物用完就丢掉了，所以 ls 里从来只见着 hello.c 和 hello。

中间的活儿要现形，咱们就得让 gcc 半道停站，`-E`、`-S`、`-c` 三个开关就是三个停位：`-E` 停在头一道工序的后面，`-S` 停在第二道的后面，`-c` 停在第三道的后面，三个全不带的话，gcc 才把四道全走完了。停下来的产物都拿 `-o` 存成文件，后缀也是跟着工序走的，.i、.s、.o 就是三样中间产物的记号。分步的命令不带 `-std` 和 `-Wall` 也不碍事，开关管的是检查多少和认哪个标准，工序本身是不受影响的，笔者把 `-S` 一步带开关、不带开关各跑了一遍，编出来的汇编一个字节都不差。

## 预处理把头文件整份搬进来

碰到的头一道工序叫预处理，# 打头的行全归它管。hello.c 里咱们写过一行这样的，写的就是 `#include <stdio.h>`。预处理见到它的时候，就把 stdio.h 整份搬进了文件，搬完的成品存进 hello.i。行数咱们也点一下吧，数行数的工具叫 wc：

```terminal 第一站，预处理完点行数
$ gcc -E hello.c -o hello.i
$ wc -l hello.c hello.i
    6 hello.c
  819 hello.i
  825 total
```

六行的文件，一转眼变成了八百一十九行。多出来的八百多行全来自头文件，stdio.h 自己又包着好几个别的头文件，一层一层全展开了。您那边的行数未必还是 819，装的头文件版本不同，行数也就不同了，比的是六行对几百行的悬殊，精确的数倒在其次。

hello.i 咱们拿编辑器打开就能看。开头一排 # 打头的行不过是行标记，管的是后面的内容抄自哪个文件第几行，咱们不用去动。翻到末尾去看的时候，自己写的那几行原样待在那儿，倒是一个字符都没动，只有 `#include` 那行不见了，它的位置换成了展开进来的八百多行头文件。预处理只搬文件、只处理 # 开头的指令，咱们的句子它一个字符都不碰。

练习这就来了，趁 hello.i 还在手边做：您翻到 hello.i 的末尾，亲眼把自己写的那几行找出来，其实数下来就四行，然后您回答一个问题，多出来的八百多行是哪来的？原来那行 `#include` 去了哪儿？为什么笔者这边报 819，您那边报的数未必跟它一样？写下两句自己的解释，写完了再展开答案对一对。

::: details 参考答案

多出来的行全来自头文件：预处理把 stdio.h 整份搬了进来，stdio.h 自己又包着好几个别的头文件，一层套一层全数展开了，八百多行就是这么堆出来的。想看末尾的话，还有个叫 tail 的工具，它专门看文件的最后几行，不加参数打的是十行，打出来的头几行又是行标记，所以拿 `-n 6` 只要末尾六行，打出来的是下面几行，末尾就是咱们自己写的程序：

```text

# 3 "hello.c"
int main(void) {
    printf("你好，C 语言\n");
    return 0;
}
```

行标记里的数字跟着头文件的版本走，您那边未必也是 3。行数对不上的原因也在头文件那边：Ubuntu 的头文件会随更新挪动，走 MSYS2 路线的读者用的是另一套头文件，所以 wc 的数字各人各份，要紧的是六行对几百行这个悬殊的差距。

:::

## 编译把 C 代码翻成汇编

碰到的第二道工序叫编译，干的是翻译的活：把 hello.i 里的 C 代码翻成汇编。汇编得跟您交代一句，CPU 认的动作只有搬数、算数、跳转这几样，汇编就是把这些动作一行一条写下来的文本，这样的文本您还读得懂，离机器就近了一大步。翻译完的产物存进 hello.s：

```terminal 第二站，看两眼汇编
$ gcc -S hello.i -o hello.s
$ head -12 hello.s
	.file	"hello.c"
	.text
	.section	.rodata
.LC0:
	.string	"\344\275\240\345\245\275\357\274\214C \350\257\255\350\250\200"
	.text
	.globl	main
	.type	main, @function
main:
.LFB0:
	.cfi_startproc
	endbr64
```

head 看的是文件开头几行，-12 的意思就是十二行。花括号没了，printf 也没了，剩下的行是另一种记法。挑两处认一认就够了。`.string` 那一行装着咱们的句子，换了一身写法，`\344\275\240` 这一串是句子头一个字的字节记法，中文在机器里本来就是按字节存的，一个汉字占了三个字节。您往下翻几行，能碰见的是一行 `call puts@PLT`，咱们源文件里写的是 printf，gcc 一看引号里没有 % 打头的占位记号，就把 printf 换成了 puts。puts 是标准库里专职打印一整行的函数，连换行都替咱们做了，所以 `.string` 里连 \n 都不见了。笔者这边是 puts，走 MSYS2 路线的读者可能见到 `printf@PLT`，两种都是能跑的，干的是同一个活。开头那些 .cfi 打头的行是给调试器看的记号，眼下咱们不用管。

自己写的 return 0 也翻在里面，只是换了模样认不出来。第二站您要收下的就一条：咱们的程序还在，只是换成了机器喜欢的写法。

## 汇编把指令装进目标文件

碰到的第三道工序叫汇编。汇编器把 hello.s 里的每行指令翻成 CPU 直接执行的机器码，翻好的机器码装进 hello.o，您拿到的就是第三样产物：

```terminal 第三站，问一下 hello.o 的身份
$ gcc -c hello.s -o hello.o
$ file hello.o
hello.o: ELF 64-bit LSB relocatable, x86-64, version 1 (SYSV), not stripped
```

hello.o 咱们拿编辑器打开，见着的就是一屏乱码，咱们一个字也认不出来，它已经不是给人读的了。file 是问文件身份的工具，回答里挑两个词认一下就够用了。ELF 是 Linux 上程序文件的标准格式，等会儿编出来的 hello 也是这个格式。relocatable 这个词的意思是可重定位，说的是机器码已经在手，printf 的实现还没搬进来，文件里只记了名字，住址还是空着的，补地址的活儿留给最后一道工序。眼下的 hello.o 是个半成品，倒是谁也没法跑它。

## 链接把半成品和标准库接成程序

碰到的最后一道工序叫链接。gcc 把 hello.o 交给了链接器，工具的名字叫 ld，一会儿的报错里它还出面。链接器照着 hello.o 里空着的名字，到标准库里把 printf 的实现找出来接上，还把程序开工前的准备代码一并装进来，系统跑 main 之前有一小段准备工作要做的，干的也是它的活。成品 hello 就是这样交到您手上的：

```terminal 第四站，链接完接着跑
$ gcc hello.o -o hello
$ ./hello
你好，C 语言
```

四站咱们走完了，跑出来的还是那一行字。新 hello 把上一章编的那个顶了岗，源文件里的字一个都没变，程序自然还是原来的样子。

五份文件咱们摆在一起看，开章的疑问就有了下落：

```terminal 五份文件比个头
$ ls -l hello.c hello.i hello.s hello.o hello
-rwxrwxr-x 1 student student 15960 Dec 11 16:27 hello
-rw-rw-r-- 1 student student    88 Dec 11 16:27 hello.c
-rw-rw-r-- 1 student student 21320 Dec 11 16:27 hello.i
-rw-rw-r-- 1 student student  1504 Dec 11 16:27 hello.o
-rw-rw-r-- 1 student student   717 Dec 11 16:27 hello.s
```

ls -l 的栏目里，属主那栏您的屏幕上是自己的用户名，日期是干活当时的时间，咱们都不用管，看的是中间的字节数。hello.c 进站的时候是八十八个字节，预处理完就涨到了两万一千多，几百行头文件全进来了。翻成汇编就瘦回了七百多字节，hello.o 里的机器码是一千五百个字节，链接完又涨回了一万五千九百多，链接器搬进来的远不止 printf 一个函数，启动代码、跟标准库接驳要用的表都是体积。头一栏的权限也有个眼熟的记号，hello 的比别的多了三个 x，x 的意思是能执行，./hello 是跑得起来的，./hello.o 就跑不动了，差的就是这几个 x。字节数是跟着 gcc 的版本走的，您跟笔者的数字有出入，比的是大小关系。

## 平时的一条命令就是四步连走

画成图的话，咱们看见的是一条直线：

```mermaid
flowchart LR
    pp["预处理<br/>gcc -E hello.c -o hello.i<br/>产物 hello.i"]
    cc["编译<br/>gcc -S hello.i -o hello.s<br/>产物 hello.s"]
    asm["汇编<br/>gcc -c hello.s -o hello.o<br/>产物 hello.o"]
    ld["链接<br/>gcc hello.o -o hello<br/>产物 hello"]
    pp --> cc --> asm --> ld
```

平时咱们敲的命令干的就是图上这四步，一口气就从 hello.c 走到了 hello。中间产物 gcc 写进临时的目录里，每道工序交完货就把它删了，所以平常 ls 里看不见它们的影子。今天咱们分四遍敲，是为了把每一站看得清清楚楚，平时就用不着这么麻烦了。分步的真正用处攒在报错的时候：程序出毛病的时候，您心里知道流水线一共几站、毛病爱在哪几站冒头，找起来就不用把整份文件都翻一遍了。

## 头文件写岔一个字母，头一站就停

报错的样子跟着出事的工序走。[读报错的那一章](03-read-the-error.md)见过的报错全都带着文件名、行号、列号，分号漏了、引号缺了半边，毛病全落在了第二道工序，是翻译 C 代码的时候查出来的。头文件和链接的报错是另外两副模样，咱们各造一个出来看。

头一个实验动的是头文件。您把 hello.c 头一行的 stdio.h 改成 stdoi.h，少了一个字母，存好了盘。编的命令就用带 -E 的，只跑头一道工序给您看：

```terminal 只跑预处理，看它停不停
$ gcc -E hello.c -o hello.i
hello.c:1:10: fatal error: stdoi.h: No such file or directory
    1 | #include <stdoi.h>
      |          ^~~~~~~~~
compilation terminated.
```

它当场就停了。查头文件的活儿就这样归到了预处理名下，-E 干的只有头一道工序，它停下了，毛病就出在咱们走的第一道。fatal error 的意思是致命错误，比第 3 章的 error 还要重，gcc 见到它就不往下走了，跟在后面的 compilation terminated，说的是“编译终止”，是它收工前留的最后一句话。报错的模样倒是眼熟，文件名、行号、列号您都认得了。笔者拿平时敲的完整命令也编过一遍，报的字是相同的，停的地方也一样。您把 stdoi.h 改回 stdio.h，存好了盘再编一遍，终端安静了再往下。

分号归哪一站也能用同样的法子验。您把 printf 行尾的分号删掉，拿 -E 编了一遍，它一声不吭就过了：预处理是不查语法的，语法全是第二道工序的事，第 3 章那些带行号的报错全出自那里。验完了把分号补回去。

## 用了不存在的函数，最后一站才拦

咱们要碰的最后一种毛病是另一副模样。您把下面的程序敲进 link_broken.c，故意出错的程序不进示例目录，敲进临时的文件里练，练完了就删：

```c
#include <stdio.h>

int main(void) {
    say_hi();
    return 0;
}
```

main 里调了一个叫 say_hi 的函数，不过整个文件里谁都没写过它。函数是[讲函数的那一章](../04-functions/15-why-functions.md)细讲的，这里只借它引出链接时的错。咱们拿平时的命令编：

```terminal 编一个调用落空的程序
$ gcc -std=c17 -Wall -Wextra link_broken.c -o link_broken
link_broken.c: In function ‘main’:
link_broken.c:4:5: warning: implicit declaration of function ‘say_hi’ [-Wimplicit-function-declaration]
    4 |     say_hi();
      |     ^~~~~~
/usr/bin/ld: /tmp/ccmFpXF1.o: in function `main':
link_broken.c:(.text+0xe): undefined reference to `say_hi'
collect2: error: ld returned 1 exit status
```

两段话咱们分开看。带行号的那段是 warning，第 3 章见过同款的：gcc 翻译的时候发现 say_hi 没人声明过，提了一笔就放行了，gcc 13 是这样的脾气，更新的 gcc 到编译就把同样的毛病判成了 error。真正拦下程序的是下面几行，打头的是 /usr/bin/ld，链接器本人出面了。undefined reference to `say_hi` 的意思是：叫 say_hi 的函数有人用，没地方找得到它的实现。预处理、编译、汇编三站全放了行，走到了链接，hello.o 里空着的住址没人填，程序停在了最后一站。/tmp/ccmFpXF1.o 是 gcc 干活用的临时文件，名字每回都是随机的，您屏幕上的不会跟笔者同一个。

咱们再验一回，把流水线停在倒数第二站的位置：

```terminal 停在目标文件，路居然是通的
$ gcc -std=c17 -Wall -Wextra -c link_broken.c -o link_broken.o
link_broken.c: In function ‘main’:
link_broken.c:4:5: warning: implicit declaration of function ‘say_hi’ [-Wimplicit-function-declaration]
    4 |     say_hi();
      |     ^~~~~~
$ gcc link_broken.o -o link_broken
/usr/bin/ld: link_broken.o: in function `main':
link_broken.c:(.text+0xe): undefined reference to `say_hi'
collect2: error: ld returned 1 exit status
```

-c 把流水线停在了汇编后面，警告还是提了，link_broken.o 照样编出来了，前三道工序是一路放行的。走到了链接，链接器拿着 link_broken.o 去兑现 say_hi 的住址，翻遍了库也找不着，这才把程序拦下了。两张卡里报错的文件名还值得对一对：拿 .o 手动链接的时候，报错里写的是它的本名。平时的编法是一条命令编到底，中间文件待在临时的目录里，报错里就是那个随机的名字。到这儿的时候，三类报错的模样就分清了：预处理和编译的报错带着文件名行号列号，指到的是要改哪一行。链接的报错开口的是 ld，话里点的是名字，行号是回不去的，行号在翻译的工序里就用完了，链接器手里有的只是目标文件。往后您见到 undefined reference，想的就该是“哪个函数只写了名字没写实现”，不用回到源文件里翻行号了。

## 中间文件看完就可以删

hello.i、hello.s、hello.o 是今天上课用的道具，程序是用不着它们的，留着占的是咱们的地盘。link_broken.c 和 link_broken.o 也请您一起清掉：

```terminal 清掉道具
$ rm hello.i hello.s hello.o link_broken.c link_broken.o
```

rm 是删除用的命令，删了不进回收站，敲之前您把名字看准。删完了以后，跟 hello 有关的又只剩 hello.c 和 hello 两份。哪天您想再看中间产物，重敲一遍今天的四条命令就有了。

## 单元一自查

单元一您是从装环境起步的，练到了现在，会的已经是下面这些：源文件会建了，程序会编会跑了，报错认下来了，中间的四道工序也亲手走过了。下面的题给您备好了，做法和该看到的现象都写在题面里，答案是折起来的，做完了再展开对。

### 新建一份源文件，编出来跑起来

您在 c-journey 里新建一份 fresh.c，打出来的要是两行字，头一行的内容是 `单元一自查`，第二行的内容是 `四步都走通了`。用全书的编译命令把 fresh 编出来，跑给您自己看，跟下面的预期对一对：

```text
单元一自查
四步都走通了
```

::: details 参考答案

fresh.c 照着 hello.c 的模子写就行，printf 写了两行，输出就有了两行，编和跑的活儿您都熟了，示例目录里存了一份 [ex1_fresh.c](../../examples/01-first-program/04-what-gcc-does/ex1_fresh.c)：

```c
#include <stdio.h>

int main(void) {
    printf("单元一自查\n");
    printf("四步都走通了\n");
    return 0;
}
```

编译、运行的命令还是您熟的那一套，把名字换成 fresh 就是了：

```terminal
$ gcc -std=c17 -Wall -Wextra fresh.c -o fresh
$ ./fresh
单元一自查
四步都走通了
```

:::

### 改完源文件不重新编译，看看谁没跟上

把 hello.c 引号里的句子改成 `单元一走完了`，保存好了。编的动作忍住，您直接敲 `./hello`，记下屏幕上的话。然后您补一遍编译再跑，记下第二回的现象。做完了把句子改回 `你好，C 语言`，重新编的那一遍也别省，hello 就回到原样了。

::: details 参考答案

省了编译直接跑，出来的是老句子。hello 是上一回编出来的程序，里面装的字在编译那一刻就定下了。改的是 hello.c，gcc 是没被叫到的，就不知道文件变过了。补了一遍编译再跑以后，您看到的才是 `单元一走完了`。把句子改回了原样再编，./hello 打出来的又回到 `你好，C 语言`。改完了就要编，编完了才能跑，往后这个节奏一天都离不了。

:::

### 按报错一条一条修，修到终端安静

敲进 fix_me.c 的是下面这段程序，里头的毛病不止一处，您挨个把它们揪出来：

```c
#include <stdio.h>

int main(void) {
    printf("第三题修完了\n);
    return 0
}
```

全书的编译命令您照旧用，改的只按第一条报错来（读报错的办法就是只看第一条），改好了一条就编一遍，到终端安静了为止。跑出来的结果跟下面的预期对一对：

```text
第三题修完了
```

::: details 参考答案

咱们数一数：printf 的右引号缺了半边是一处，return 0 后面的分号漏了是另一处。第一条报错引着您到引号上找毛病，缺的是收尾的那半边引号，补上了就重编。补上了重编一遍，报错就转到 return 附近了，`expected ‘;’` 说的就是缺分号，补好了再编，终端就安静下来了。`./fix_me` 打出来的是 `第三题修完了`。修好的程序在示例目录里存了一份 [ex3_fixed.c](../../examples/01-first-program/04-what-gcc-does/ex3_fixed.c)。

:::

### 从 hello.c 出发，手敲四步把 hello 造回来

中间文件要是还留着的话，您把它们删掉，连 hello 也删了，文件夹里跟 hello 有关的就只剩 hello.c。然后您手敲四条命令，四条敲完了，hello 就从 hello.c 造回来了，每一站都用今天的办法点验。等着您的现象是这几个：预处理完了，hello.i 的行数比 hello.c 多出几百行。汇编完了，file 会告诉您 hello.o 是 ELF 打头的可重定位文件。链接完了，`./hello` 打出的是 `你好，C 语言`。

::: details 参考答案

您按下面的次序敲四条命令：

```bash
gcc -E hello.c -o hello.i
wc -l hello.c hello.i
gcc -S hello.i -o hello.s
head -12 hello.s
gcc -c hello.s -o hello.o
file hello.o
gcc hello.o -o hello
./hello
```

您逐站看到的现象跟正文一样：wc 报出来的 hello.i 比 hello.c 多几百行，数字是各人各份的。file 的回答以 ELF 打头，带着 relocatable 的字样。./hello 跑出来的还是 `你好，C 语言`。四条命令走完了，文件夹里 hello.c 和 hello 又都回来了。

:::

四道工序如今全缩回了平时敲的一条命令里，只有程序出了毛病、报错看不懂的时候，才值得咱们把它拆回四条，然后咱们逐站停下来看。hello.c 引号里的那句 `你好，C 语言` 是写死的，编出来的 hello 每次跑都只说这一句，想让程序换个时候打出别的字，代码里还缺一个装数的格子。
