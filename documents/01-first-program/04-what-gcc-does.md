---
title: "编译器替你做了哪些事"
description: "预处理、编译、汇编、链接四步，每一步留下什么文件。"
chapter: 4
order: 4
tags: [toolchain]
difficulty: beginner
platform: host
c_standard: 17
---

# 编译器替你做了哪些事

你已经会写 hello.c、用 gcc 编译、跑程序，简单的报错你也看得懂。你在[第 1 章](01-start-with-a-program.md)看见的是两个文件，一个是你写下的文本，一个是跑得起来的程序。它们之间其实隔了四步，gcc 平时一口气就把它们做完了，你看不见中间发生了什么。

我陪你把四步分开走。你每走完一步，都停下来看看它留下了什么文件。你挨个跑一遍，它们各自做的是什么你就说得出，每一步的产物你也翻得到。

## 一份文本走到一个程序

你把仓库里的 [hello.c](../../examples/01-first-program/04-what-gcc-does/hello.c) 复制到工作目录，再把它编译成 hello 就行了。前者是你写下的六行 C 代码，后者是机器读得懂的文件。gcc 把前者变成了后者，中间其实走了四步，每一步都交出了一个中间文件。

平时你只看见开头和结尾，是因为 gcc 把中间文件放进了临时目录，用完就删掉了。你想看，你就得让它停下来，你一步一步地跟着看。

## 预处理把头文件搬进你的文件

你在 hello.c 里写了 `#include <stdio.h>`，预处理就把 stdio.h 的内容原样搬进了你的文件。

```bash
gcc -E hello.c -o hello.i
```

你打开 hello.i，就能看见它交出的结果。你数一数 hello.i 的行数，它比 hello.c 多了几百行。

```bash
wc -l hello.i
```

```text
844 hello.i
```

这是我这边的数字，行数取决于你机器上的编译器和头文件，你那边的行数会差几行，多出来的几百行都来自头文件。

hello.i 的开头，是一片以井号打头的行。它们是预处理器留下的行标记，你写 C 代码时不用管。行标记的作用是告诉编译器，接下来的内容来自哪个文件，数字是这些内容所在文件的行号，hello.i 的行号是另一套。

```bash
head -n 12 hello.i
```

```text
# 0 "hello.c"
# 0 "<built-in>"
# 0 "<command-line>"
# 1 "/usr/include/stdc-predef.h" 1 3
# 0 "<command-line>" 2
# 1 "hello.c"
# 1 "/usr/include/stdio.h" 1 3
# 28 "/usr/include/stdio.h" 3
# 1 "/usr/include/bits/libc-header-start.h" 1 3
# 33 "/usr/include/bits/libc-header-start.h" 3
# 1 "/usr/include/features.h" 1 3
# 431 "/usr/include/features.h" 3
```

引号里出现 `/usr/include/stdio.h` 的行，说的是 stdio.h 从这里开始。stdio.h 自己又引用了别的头文件，所以展开出来的行越来越多。你写下的代码还在最后，前面全是标准库的声明。

```bash
tail -n 12 hello.i
```

```text
extern int __overflow (FILE *, int);
# 977 "/usr/include/stdio.h" 3

# 2 "hello.c" 2

# 3 "hello.c"
int main(void) {
    printf("你好，C 语言\n");
    return 0;
}
```

你在最后几行里认出了自己的 main。上面几百行都是头文件带来的声明，你一行都没有写。

## 编译把 C 代码换成汇编

你做完预处理，gcc 接着把 C 代码翻成了汇编。汇编是 CPU 指令的文本写法。

```bash
gcc -S hello.c -o hello.s
```

你打开 hello.s，看到的是另一种文本。

```asm
	.file	"hello.c"
	.text
	.section	.rodata
.LC0:
	.base64	"5L2g5aW977yMQyDor63oqIAA"
	.text
	.globl	main
	.type	main, @function
main:
.LFB0:
	.cfi_startproc
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register 6
	leaq	.LC0(%rip), %rax
	movq	%rax, %rdi
	call	puts@PLT
	movl	$0, %eax
	popq	%rbp
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE0:
	.size	main, .-main
	.ident	"GCC: (GNU) 16.2.1 20260810"
	.section	.note.GNU-stack,"",@progbits
```

hello.s 里已经没有你熟悉的 printf 调用，也没有花括号了。你看到的是 pushq、movq、call 一类指令，一条指令对应 CPU 的一个动作。较新的 gcc 把非 ASCII 的字符串编码成 .base64，上面那串编码解出来的就是这一行中文。

你在 main 标签下面会看到一行 `call puts@PLT`。你源文件里写的是 printf，编译器发现你只输出一整行字、没有格式符，就把 printf 换成了更省事的 puts。

你那边看到的这一行，可能写的是 `call puts@PLT`，也可能写的是 `call printf@PLT`。老一点的编译器也可能把 printf 换成 puts。两种写法都能让你跑起来，调用的都是 libc 里的函数。

换的只是名字，它还是从标准库 libc 里来的。末尾的 `movl $0, %eax` 和 `ret`，对应的就是你写的 `return 0`。

## 汇编器翻出目标文件

你加上 `-c`，gcc 做完汇编就停了。它把 hello.s 翻成了机器码，写出了 hello.o。

```bash
gcc -c hello.s -o hello.o
```

你用 file 看它的类型。

```bash
file hello.o
```

```text
hello.o: ELF 64-bit LSB relocatable, x86-64, version 1 (SYSV), not stripped
```

ELF 是 Linux 上目标文件和执行文件的格式，relocatable 是可重定位的意思。里面的机器码已经生成，但调用外部函数的地方还没有填上真正的地址，你得等链接器来补。

你不妨用 nm 看一眼 hello.o 里的符号。

```bash
nm hello.o
```

```text
0000000000000000 T main
                 U puts
```

你在 nm 的输出里会看到 T 和 U 两个字母。T 表示 main 已经在 hello.o 里定义好了。U 表示 puts 的实现还没找到。你那边这一行写的可能是 U printf，意思是一样的。puts 的代码在标准库里，hello.o 里只留下了一个名字。地址是空的。

## 链接器把库里的函数接进来

你走到最后一步，该链接了。你把 hello.o 交给链接器，剩下的活儿它来干。

```bash
gcc hello.o -o hello
```

链接器读到 hello.o 里的 U puts，去 libc 里找到了它，把两边的名字对上了。你写的 printf 已经改叫 puts，接上的是同一个函数。它还会把程序启动需要的东西一并装好。你得到了 hello，一个完整的可执行文件。

你拿 ldd 看一眼，就能确认 hello 和标准库的关系。

```bash
ldd hello
```

```text
	linux-vdso.so.1 (0x00007c737f2db000)
	libc.so.6 => /usr/lib/libc.so.6 (0x00007c737f000000)
	/lib64/ld-linux-x86-64.so.2 => /usr/lib64/ld-linux-x86-64.so.2 (0x00007c737f2dd000)
```

你从 libc.so.6 出现的地方能看出，hello 跑起来要用的是 libc，puts 就是它里面的一个函数。括号里写的是加载地址，每次运行的地址都不一样，你不需要管它。你机器上的库文件可能在别的目录里，你认出 libc.so.6 就行。

你跑一下。

```bash
./hello
```

```text
你好，C 语言
```

屏幕上的字，是 libc 里的 puts 印出来的。你写下的文本经过了四步，变成了跑得动的程序。

## 一条命令做完四步

平时你只敲 `gcc hello.c -o hello`，一条命令就把四步走完了。中间文件被放进了临时目录，做完就删掉了，你根本看不见它们。

你想把中间文件留在文件夹里，加上 `-save-temps` 就行了。

```bash
gcc -save-temps hello.c -o hello
```

```bash
ls -1
```

```text
hello
hello.c
hello.i
hello.o
hello.s
```

文件夹里并排放好了 hello.i、hello.s 和 hello.o，它们和你分开做出来的文件是一回事。`-save-temps` 只是让 gcc 把临时文件留在你身边。你平时不必这么敲，分开做只是为了让你看清楚，知道四步都发生了什么就够了。

## 四步各自留下的文件

你现在能说清 gcc hello.c -o hello 背后的四步，也亲眼看过每一步留下的文件。头文件在预处理里被搬进了 hello.i，C 代码在编译里变成了 hello.s，汇编器把 hello.s 翻成了 hello.o，链接器再把 hello.o 和 libc 接成了 hello。

下一章你开始用变量存数据，程序就不只会说一句固定的话了。
