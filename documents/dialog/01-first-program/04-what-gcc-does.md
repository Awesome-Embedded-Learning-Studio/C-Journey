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

读者：作者大大！我刚才看文件大小吓了一跳：`hello.c` 才 88 字节，编出来的 `hello` 怎么涨到 15960 字节了？！它往里面塞了啥呀 O.o

作者：哈哈哈，多出来的一万五千多字节，全是 gcc 干活时悄悄添进去的！(这两个数是在 Ubuntu 24.04 的 gcc 13.3.0 上量的，你那边差一点很正常。)

作者：平时咱们敲一行命令进去，它闷声吐出一个能跑的程序，中间干了啥一字不提。今天咱们用三个开关逼它每走一站就停一下，把藏在里面的**四道工序**全揪出来看个明白！

## 四道工序藏在一条命令里

读者：四道工序？哪四道呀？

作者：平时那句 `gcc -std=c17 -Wall -Wextra hello.c -o hello`，其实是四步连着跑完的：搬头文件、把 C 翻成汇编、把汇编装成目标文件、再接上标准库。平时 gcc 用完中间产物随手就扔，所以 `ls` 里你只见过 `hello.c` 和 `hello`。

读者：等等！什么汇编啊、目标文件啊、标准库啊...我头有点晕晕的 (◎_◎;)

作者：哈哈哈别晕！先混个脸熟就行：汇编是比 C 更贴近 CPU 的底层写法，目标文件是翻成机器码后的半成品，标准库就是装满现成工具（比如 `printf`）的大工具箱。下面咱们一站一站亲眼看，一看就秒懂！

作者：想让中间产物现形，就用三个“刹车开关”：
- `-E`：可以记成 Expand（展开，只跑预处理），停在第一站后，产物后缀 `.i`（intermediate，预处理后的中间文件）。
- `-S`：对应 aSsembly（汇编），停在第二站后，产物后缀 `.s`（assembly，汇编文件）。
- `-c`：是 compile（只编译到目标文件、不链接）的缩写，停在第三站后，产物后缀 `.o`（object，目标文件）。

作者：三个都不带，gcc 才一口气跑完四站。今天分步演示时不带 `-std` 和 `-Wall` 也没事，它们只管检查严不严，不影响工序本身（我实测过，`-S` 带不带开关编出的汇编一个字节都不差）。

## 预处理把头文件整份搬进来

作者：第一站叫**预处理**，专门管 `#` 开头的行。咱们 `hello.c` 里写了 `#include <stdio.h>`，预处理见到它，就直接把 `stdio.h` 整份搬进来，存进 `hello.i`。来跑一遍并数数行数：

```terminal 第一站，预处理完点行数
$ gcc -E hello.c -o hello.i
$ wc -l hello.c hello.i
    6 hello.c
  819 hello.i
  825 total
```

读者：等等！`wc -l` 是啥？还有，我 6 行的代码怎么一瞬间变成 819 行了？！(っ °Д °;)っ

作者：`wc` 是 word count（统计字数行数）的缩写，`-l` 就是 lines（只数行数）。

作者：多出来的八百多行全是头文件展开的！`stdio.h` 自己还套着别的头文件，一层一层全展开堆进来了（不同系统头文件版本不同，你那边不一定是 819，感受下 6 行对几百行的悬殊就行）。

作者：拿编辑器打开 `hello.i` 瞅一眼，开头一排 `#` 开头的是行标记，记录内容来自哪个文件第几行，不用管。直接翻到最末尾，你写的那几行一个字没动，唯独 `#include` 不见了。预处理只搬文件、处理 `#` 指令，咱写的 C 代码它一根汗毛都不碰。

作者：趁热做个小练习！去翻 `hello.i` 末尾，亲眼找回自己写的那 4 行，然后自己试着回答：多出来的八百多行哪来的？`#include` 去哪了？为啥你那边的行数可能跟 819 不一样？想完再点开答案对一对！

读者：(拉滚动条拉到手酸) 找到了！我心里有答案了，点开对一对！(｀・ω・´)

::: details 参考答案

多出来的行全是头文件：`stdio.h` 以及它嵌套包含的其他头文件被一层层全部展开进了 `hello.i`，原来的 `#include` 行就被这些内容顶替了。顺便教你个偷懒看末尾的命令 `tail`（尾巴，专门看文件末尾几行，默认 10 行），用 `-n 6` 只看末尾 6 行就能直接见到咱们的代码：

```text

# 3 "hello.c"
int main(void) {
    printf("你好，C 语言\n");
    return 0;
}
```

行标记里的数字会随头文件版本变。行数对不上是因为 Ubuntu 更新或走 MSYS2 路线用的头文件版本不同，重点是 6 行对几百行的巨大差距。

:::

## 编译把 C 代码翻成汇编

作者：第二站叫**编译**，把 `hello.i` 里的 C 代码翻译成**汇编**。CPU 只懂搬数、算数、跳转这几样基础动作，汇编就是把这些动作一行一条写下来的文本，人还能勉强看懂，离机器近了一大步。来存进 `hello.s` 瞄几眼：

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

读者：`head -12` 是跟刚才 `tail` 反着来的吧，看文件开头 12 行？可里面完全看不见花括号和 `printf` 了，那串 `\344\275\240` 是啥加密火星文呀 O.o

作者：聪明，`head` 就是看开头！那串数字其实就是你的中文句子。中文在机器里按字节存，一个汉字占三个字节，`.string` 只是换了种字节记法把它存起来。

作者：你要是往下再翻几行，还会看到 `call puts@PLT`。咱们写的明明是 `printf`，gcc 一看引号里没用 `%` 占位符，顺手就帮你换成了标准库里专职打印一整行的 `puts`，连 `\n` 都省了（走 MSYS2 可能会看到 `printf@PLT`，干的是一样的活）。至于 `.cfi` 开头的是给调试器看的记号，眼下不管。

作者：`return 0` 也藏在里面，只是换了机器喜欢的写法。这一站你只要记住：程序还是那个程序，只是换装成汇编了。

## 汇编把指令装进目标文件

作者：第三站叫**汇编**。汇编器把 `hello.s` 的每条指令真正翻译成 CPU 能直接执行的机器码，装进目标文件 `hello.o`：

```terminal 第三站，问一下 hello.o 的身份
$ gcc -c hello.s -o hello.o
$ file hello.o
hello.o: ELF 64-bit LSB relocatable, x86-64, version 1 (SYSV), not stripped
```

读者：(手痒用编辑器点开 `hello.o`) 救命，满屏乱码！还有 `file` 命令是干嘛的？

作者：`hello.o` 已经不是给人读的了，当然全是乱码~ `file` 就是专门盘问一个文件真实身份的命令。回答里认俩词就够：
- `ELF`：Linux 上程序文件的标准格式，待会儿成品 `hello` 也是它。
- `relocatable`（可重定位）：意思是机器码有了，但 `printf` 的具体实现还没搬进来，只留了个名字占坑，地址还空着！所以 `hello.o` 还是半成品，现在谁也跑不动它。

## 链接把半成品和标准库接成程序

作者：第四站叫**链接**！gcc 会把 `hello.o` 交给链接器，它真名叫 `ld`，待会儿报错里还会亲自露脸。

读者：等等，`ld` 是啥呀 O.o 还有，前面不是已经翻成机器码了吗，为啥非得多这一步“链接”啊？

作者：`ld` 是 link editor / loader（链接器）的缩写。

作者：至于为啥非要链接，因为 `hello.o` 虽然是机器码，但还是个缺零件的半成品：你代码里调用的 `printf` 只有名字没有真正实现，而且程序跑 `main` 之前还得有一小段启动准备代码。**链接的作用**就是把你的 `hello.o`、标准库里真正的 `printf` 实现、还有启动准备代码全拼装在一起，把空着的地址全填实，变成能独立运行的成品 `hello`！

作者：来，敲命令把它接成成品再跑一遍：

```terminal 第四站，链接完接着跑
$ gcc hello.o -o hello
$ ./hello
你好，C 语言
```

读者：跑出来还是 `你好，C 语言`！现在把五份文件摆一起比比个头吧！

```terminal 五份文件比个头
$ ls -l hello.c hello.i hello.s hello.o hello
-rwxrwxr-x 1 student student 15960 Dec 11 16:27 hello
-rw-rw-r-- 1 student student    88 Dec 11 16:27 hello.c
-rw-rw-r-- 1 student student 21320 Dec 11 16:27 hello.i
-rw-rw-r-- 1 student student  1504 Dec 11 16:27 hello.o
-rw-rw-r-- 1 student student   717 Dec 11 16:27 hello.s
```

读者：破案了！！88 字节的 `hello.c` 预处理涨到两万多，变汇编瘦回七百多，变机器码一千五，链接完猛涨到一万五千九！

作者：对！链接器塞进来的不止 `printf`，还有启动代码和对接标准库的各种表。顺便看最左边的权限，只有 `hello` 带三个 `x` 能直接执行，`hello.o` 没有 `x`，所以 `./hello.o` 根本跑不动（各人 gcc 版本不同，字节数看大小关系就行）。

## 平时的一条命令就是四步连走

作者：把刚才走完的四站画成流水线，就是这样：

```mermaid
flowchart LR
    pp["预处理<br/>gcc -E hello.c -o hello.i<br/>产物 hello.i"]
    cc["编译<br/>gcc -S hello.i -o hello.s<br/>产物 hello.s"]
    asm["汇编<br/>gcc -c hello.s -o hello.o<br/>产物 hello.o"]
    ld["链接<br/>gcc hello.o -o hello<br/>产物 hello"]
    pp --> cc --> asm --> ld
```

读者：平时敲一条命令，gcc 就把这四步一口气全干完、顺手把临时目录里的中间文件删了！那我学会拆四步，平时除了炫技还有啥用呀？

作者：最大的用处就在**读报错**！以后程序报错，你一眼就能认出它卡在哪一站，查起问题快十倍！

## 头文件写岔一个字母，头一站就停

作者：[第 3 章](03-read-the-error.md)里缺分号、缺引号，都是第二站编译查语法时拦下的。现在咱看看头一站和第四站的报错长啥样！

作者：把 `hello.c` 第一行的 `stdio.h` 故意敲错成 `stdoi.h`，保存，只跑 `-E` 预处理：

```terminal 只跑预处理，看它停不停
$ gcc -E hello.c -o hello.i
hello.c:1:10: fatal error: stdoi.h: No such file or directory
    1 | #include <stdoi.h>
      |          ^~~~~~~~~
compilation terminated.
```

读者：当场就停了！还冒出个 `fatal error`！比 `error` 还吓人 (っ °Д °;)っ

作者：`fatal error` 是致命错误，比普通 `error` 更重，gcc 见到它直接收工，下面那句 `compilation terminated` 就是“编译终止”。用完整命令编也会卡在同一处。这说明找头文件归第一站预处理管！

作者：赶紧把 `stdoi.h` 改回 `stdio.h` 存盘。对了，要是你故意把 `printf` 的分号删掉再跑 `-E`，它会一声不吭直接放行，因为预处理根本不管语法，语法全归第二站编译管！验完记得把分号补回去哦。

## 用了不存在的函数，第四站才拦

作者：再看第四站的报错！新建一个临时文件 `link_broken.c`（故意出错的临时文件，练完就删），敲进这段调用了不存在函数 `say_hi()` 的代码（函数咱们到[第 15 章](../../04-functions/15-why-functions.md)细讲）：

```c
#include <stdio.h>

int main(void) {
    say_hi();
    return 0;
}
```

作者：用平时完整命令编一下：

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

读者：上面的 `warning` 我认得，跟第 3 章一样！下面冒出来的 `/usr/bin/ld:` 就是链接器本尊吧？

作者：答对了！gcc 13 编译时只提了句 warning 就放行（更新的 gcc 会直接判 error），前三站一路绿灯，直到第四站链接器 `ld` 去找 `say_hi` 的实现，翻遍全库都找不着，才喊出 `undefined reference to 'say_hi'`（未定义的引用）把程序拦下！里面的 `/tmp/ccmFpXF1.o` 是临时文件名，每次随机变。

作者：咱甚至能停在 `-c` 第三站验证一下：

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

读者：哇，`link_broken.o` 真编出来了，手动链接才被 `ld` 拦住！而且手动链接时报错里写的就是 `link_broken.o` 本名！

作者：所以三类报错彻底分清啦：预处理和编译报错带文件名和行号列号，指着改哪行；链接报错由 `ld` 开口，只点函数名字（行号在翻译阶段就用完了）。以后见到 `undefined reference`，直接想“哪个函数只写了名字没写实现”，别去源文件傻翻行号！

## 中间文件看完就可以删

作者：今天这些 `.i`、`.s`、`.o` 和临时坏文件都是上课道具，留着占地方，一起清掉吧：

```terminal 清掉道具
$ rm hello.i hello.s hello.o link_broken.c link_broken.o
```

读者：`rm` 是 remove（删除）的缩写吧？删了还能从回收站找回来吗？

作者：不能！`rm` 删了直接消失不进回收站，敲之前一定把文件名看准！删完就又只剩干净的 `hello.c` 和 `hello` 啦，哪天想看中间文件重敲四条命令就有。

## 单元一自查

作者：恭喜走到单元一末尾！装环境、建文件、编跑改、读报错、拆四步全过了一遍。来四道自查题验验身手，做完再点开答案对哦！(｀・ω・´)

### 新建一份源文件，编出来跑起来

作者：在 `c-journey` 里新建 `fresh.c`，用全书编译命令编出 `fresh` 并运行，印出下面两行就算过关：

```text
单元一自查
四步都走通了
```

::: details 参考答案

照着 `hello.c` 写两行 `printf` 就行，示例目录存了一份 [ex1_fresh.c](../../../examples/01-first-program/04-what-gcc-does/ex1_fresh.c)：

```c
#include <stdio.h>

int main(void) {
    printf("单元一自查\n");
    printf("四步都走通了\n");
    return 0;
}
```

编译运行命令如下：

```terminal
$ gcc -std=c17 -Wall -Wextra fresh.c -o fresh
$ ./fresh
单元一自查
四步都走通了
```

:::

### 改完源文件不重新编译，看看谁没跟上

作者：把 `hello.c` 引号里改成 `单元一走完了` 并保存，忍住别编译，直接跑 `./hello` 记下输出；再补编译跑一次对比。做完记得改回 `你好，C 语言` 并重新编译还原！

::: details 参考答案

不编译直接跑出来的还是老句子，因为 `hello` 停在上次编译的样子，没喊 gcc 它不知道 `hello.c` 变了。补编后再跑才会印出 `单元一走完了`。改回原句再编一次，`./hello` 又回到 `你好，C 语言`。改完就编、编完再跑，这个节奏以后天天用。

:::

### 按报错一条一条修，修到终端安静

作者：把下面这段带毛病的代码敲进 `fix_me.c`，用全书编译命令编，每次只盯第一条报错修一条再重编，直到印出 `第三题修完了`：

```c
#include <stdio.h>

int main(void) {
    printf("第三题修完了\n);
    return 0
}
```

```text
第三题修完了
```

::: details 参考答案

一共两处毛病：`printf` 缺右引号，`return 0` 后面缺分号。按第一条报错先补上右引号重编，再按下一条 `expected ';'` 补上分号重编，终端安静后跑 `./fix_me` 就会印出 `第三题修完了`。修好版见示例目录 [ex3_fixed.c](../../../examples/01-first-program/04-what-gcc-does/ex3_fixed.c)。

:::

### 从 hello.c 出发，手敲四步把 hello 造回来

作者：把中间文件和 `hello` 都删掉，只留 `hello.c`，亲手敲四条命令从头造回 `hello`，每站验一下：预处理后 `hello.i` 多几百行、汇编后 `file hello.o` 带 `ELF` 和 `relocatable`、链接后 `./hello` 印出 `你好，C 语言`。

::: details 参考答案

按顺序敲下面四站命令与验货命令：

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

逐站看到的现象跟正文一致：`hello.i` 比 `hello.c` 多几百行，`file hello.o` 显示 `ELF` 与 `relocatable`，`./hello` 印出 `你好，C 语言`，`hello` 又回到文件夹里了。

:::

读者：四道自查全通关啦！ヾ(≧▽≦*)o 不过作者大大，咱们的 `hello` 每次跑都只会复读同一句写死的话，什么时候能让它算点会变的数呀？

作者：这就对了！想让程序记住会变的数据，代码里还缺一个“有名字的格子”，咱们单元二马上揭晓！(｡･ω･｡)ﾉ♡
