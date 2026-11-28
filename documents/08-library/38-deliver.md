---
title: "交出一个能用的小库"
description: "把这个动态数组收进一个能打包发出去的目录，配上 Makefile、说明和示例，再按清单自查一遍。"
chapter: 38
order: 38
tags: [library, testing]
difficulty: beginner
platform: host
c_standard: 17
---

# 交出一个能用的小库

这一章默认你写完了这个动态数组，会打静态库了，会写测试了，Makefile 也写过了。上一章收尾的时候，我的例子目录里还躺着 list.o、liblist.a 和 use_list。这次你不添新函数，把该交的挑出来，收进一个能交出去的目录，交给没见过这个库的人。走完你手上有一个能直接打包发出去的 list 目录，他看到的东西能编、能跑、也能看懂。

## 他解开包，问我该看哪个

上周我把这套文件压成一个包发给朋友。他解开后问我，你这目录里哪个是给我看的？

我打开自己留的目录看了一眼。我的目录里放着 list.c、list.h、use_list.c、list.o、liblist.a、use_list，还有我随手写的笔记。文件我一个都没丢。可换成你，你也分不出哪个文件是库，哪个是编出来的。你也不知道该敲哪条命令。

那天我把目录重新摆了一遍。这次我按陌生人打开目录会问的问题来排。他要问的无非是：哪个是库、怎么编、怎么用、有什么做不到。我摆完以后，你打开这个目录就能自己看明白。

## 目录里放六样东西

我最后交出去的是这样一层目录：

```text
list/
    list.h
    list.c
    test_list.c
    example.c
    Makefile
    README.md
```

我让六个文件各自管一件事：

- [list.h](../../examples/08-library/38-deliver/list.h) 是这个库的说明书，五条函数声明和注释都写在里面。
- [list.c](../../examples/08-library/38-deliver/list.c) 是那五条函数的实现，外面的人不用打开它。
- [test_list.c](../../examples/08-library/38-deliver/test_list.c) 是测试程序，跑一遍就知道库有没有坏。
- [example.c](../../examples/08-library/38-deliver/example.c) 是最小示例，上一章的 use_list.c 改了名，内容也收拾过。
- [Makefile](../../examples/08-library/38-deliver/Makefile) 把编库、编示例、跑测试、清理这四件事各收成一条命令。
- [README.md](../../examples/08-library/38-deliver/README.md) 是拿到手看的第一份材料，说清这个库干什么、怎么用、有什么限制。

list.c 和 test_list.c 是你自己留的底。list.h 和 README.md 给外面的人看，两边的说法得一样。

## Makefile 管四样活

上一章的 Makefile 主要编 use_list，liblist.a 是顺手带出来的。这次我把它改成四样活：出静态库、出示例、跑测试、清干净。我把 all 排在第一位，你敲 make 时不给名字，make 做的就是它，你拿到的是 liblist.a。

```make
CC = gcc
CFLAGS = -std=c17 -Wall -Wextra

all: liblist.a

liblist.a: list.o
	ar rcs liblist.a list.o

example: example.o liblist.a
	$(CC) $(CFLAGS) example.o liblist.a -o example

test_list: test_list.o liblist.a
	$(CC) $(CFLAGS) test_list.o liblist.a -o test_list

test: test_list
	./test_list

list.o: list.c list.h
	$(CC) $(CFLAGS) -c list.c

example.o: example.c list.h
	$(CC) $(CFLAGS) -c example.c

test_list.o: test_list.c list.h
	$(CC) $(CFLAGS) -c test_list.c

.PHONY: all test clean

clean:
	rm -f list.o example.o test_list.o liblist.a example test_list
```

liblist.a 靠的是 list.o，list.o 靠的是 list.c 和 list.h，你改了头文件，库也跟着重编了。

example 和 test_list 链接的都是 liblist.a，list.c 我只编了一次。我换了一次库，两个程序都跟着重新链接了。

test 是你写的一串动作，跑的是编好的 test_list。你跑的测试里只要有一项没过，test_list 就交回非零的退出码，make 就停下来了，报的是一句 Error。

all、test、clean 都不对应目录里的文件，我把它们写进 .PHONY，make 每次跑的都是它们。

我编库用的命令是这样的：

```bash
make
```

```text
gcc -std=c17 -Wall -Wextra -c list.c
ar rcs liblist.a list.o
```

我编出示例，也把它跑起来了：

```bash
make example
./example
```

```text
gcc -std=c17 -Wall -Wextra -c example.c
gcc -std=c17 -Wall -Wextra example.o liblist.a -o example
列表里现在有 6 个数
第 0 个是 1
第 1 个是 4
第 2 个是 9
第 3 个是 16
第 4 个是 25
第 5 个是 36
下标 99 读出来是 0
```

最后一行我读的是越界的下标，list_get 照注释里说的交回了 0。

我把测试跑起来，输出是这样的：

```bash
make test
```

```text
gcc -std=c17 -Wall -Wextra -c test_list.c
gcc -std=c17 -Wall -Wextra test_list.o liblist.a -o test_list
./test_list
21 项检查都过了。
```

## README 只写这个库真有的

README 是别人打开目录后读的第一份东西。我不写“欢迎使用”，我也不写“功能强大”。我只回答四个问题：这个库干什么、接口怎么用、怎么编、做不到什么。我交给别人的 README 长这样：

```text
# list

一个只装 int 的动态数组，C17 写的，只用标准库。

## 这个库干什么

list 按顺序存整数，装满了就把容量翻一倍，旧数一个都不丢。它只按位置读，不排序、不查重、不能删数。

## 接口怎么用

五个函数都在 list.h 里。

| 函数 | 收什么 | 交回什么 | 失败时 |
| --- | --- | --- | --- |
| list_new | 没有参数 | 指向新列表的指针 | 内存不够时交回 NULL |
| list_free | 一个列表指针 | 没有返回值 | 传 NULL 进来什么也不做 |
| list_push | 一个列表指针和一个 int | 1 | 内存不够时交回 0，列表保持原样 |
| list_get | 一个列表指针和一个下标 | 对应位置上的数 | 下标越界时交回 0 |
| list_size | 一个列表指针 | 现在装了几个数 | 空列表交回 0 |

用的时候按这个顺序走：list_new 建列表，list_push 逐个放数，list_get 按下标读，最后 list_free 还掉。

list_push 存的是 value 的拷贝，你改原变量不影响列表。

## 编译怎么编

敲 make 得到 liblist.a，make example 得到示例，make test 跑测试，make clean 删掉编出来的文件。

链接自己的程序时，库写在源文件后面：

`gcc -std=c17 -Wall -Wextra 你的程序.c liblist.a -o 你的程序`

## 有哪些限制

- 只装 int，别的类型要另写一份。
- list_get 越界时交回 0，你读到 0 分不出是越界还是真值。
- list_push、list_get、list_size 传 NULL 都是未定义行为，程序可能当场崩。
- 线程不安全，两个线程同时 push 会写坏数据，要自己加锁。
- 只能往末尾加，不能删、不能插。
- 扩容时新块和旧块同时存在，峰值占用是扩容后的 1.5 倍。
```

我写的六条限制，是我对着 list.c 一条条记下来的。我拿 list_get 来说，下标越界的时候它交回 0。示例里我特意读了下标 99，输出里写的就是 0，你分不出它是越界还是真的存了 0。我把六条限制都写进去，别人就不用到一半回来问我了。

## 交出去之前，我自己过一遍

交出去前我按四条自查，四条里只要有一条没过的，我就不发。

- 接口说明和实现一致。我把 list.h 的注释和 list.c 的函数体对着读，五条声明的参数、返回值、失败时的行为，跟代码里做的一样。编译器不管注释，这一条只能人看。
- 示例能跑。我把六个文件复制到一个空目录，敲 make example，再跑 ./example，输出跟我贴出来的一样。
- 测试能跑。make test 跑完，最后一行是“21 项检查都过了”，退出码是 0。
- 没有内存泄漏。我用 AddressSanitizer 把 list.c 和 example.c 一起编，跑完没有报错，退出码是 0。

我查内存泄漏用的命令是这样的：

```bash
gcc -std=c17 -Wall -Wextra -g -fsanitize=address list.c example.c -o example_asan
./example_asan
```

跑完的输出跟平时跑 ./example 一样，也没有多出来的报错。我看到这个结果，我就知道没有漏。真漏了，AddressSanitizer 会在最后打一份 LeakSanitizer 的清单，告诉你在哪个函数里借了内存没还。

## 你手上现在有什么

你走到这里，你手上有一个 list 目录。目录里放的是五条接口和一份实现。示例、测试、Makefile、README 也都是现成的。拿到压缩包的人解开它，敲一次 make 就有了库，再敲一次 make test 就把测试跑完了。他不用问你，也不用猜哪个文件是入口了。

这个库还能往哪儿长？往小里改的话，我加一个 list_remove，把中间的数挪掉。往大里改的话，我把 int 换成 void*，让它能装别的东西。两处都要动头文件里的承诺，你扩的时候，把测试和 README 也一起改了。
