---
title: "C-Journey"
description: "面向第一次学习编程的读者的 C 语言教程。"
---

# C-Journey

这是一套从第一次编程开始的 C 语言教程。我们一起学习怎样把问题写成程序，逐步理解程序是怎样运行的，再把学到的知识用于可以测试、维护和交付的程序与库。

全书分了八个单元，每个单元写了四到五章。你只要会用电脑就能开始，别的编程语言你可以不懂。

## 准备

- [在 WSL2 里装好工具链](setup/wsl2.md)
- [装不上 WSL 时用 MSYS2](setup/msys2.md)

## 走进第一个程序

- [第 1 章 从一个能跑的程序开始](01-first-program/01-start-with-a-program.md)
- [第 2 章 改一行，再运行一次](01-first-program/02-edit-and-run-again.md)
- [第 3 章 出错的时候从哪里读起](01-first-program/03-read-the-error.md)
- [第 4 章 编译器替你做了哪些事](01-first-program/04-what-gcc-does.md)

## 用数据表达问题

- [第 5 章 变量是一个有名字的格子](02-data/05-variables.md)
- [第 6 章 类型决定这个格子装什么](02-data/06-types.md)
- [第 7 章 表达式与运算顺序](02-data/07-expressions.md)
- [第 8 章 把数据读进来](02-data/08-scanf.md)
- [第 9 章 输入不对就停下](02-data/09-check-input.md)

## 让程序作出选择并重复工作

- [第 10 章 让程序分岔](03-control/10-if-else.md)
- [第 11 章 条件里的常见写法](03-control/11-conditions.md)
- [第 12 章 重复做同一件事](03-control/12-while.md)
- [第 13 章 计数循环](03-control/13-for.md)
- [第 14 章 循环的边界](03-control/14-loop-bounds.md)

## 用函数组织处理过程

- [第 15 章 为什么要写函数](04-functions/15-why-functions.md)
- [第 16 章 参数与返回值](04-functions/16-parameters.md)
- [第 17 章 变量的作用范围](04-functions/17-scope.md)
- [第 18 章 一次只检查一个函数](04-functions/18-check-one-function.md)
- [第 19 章 把已有程序改成函数版](04-functions/19-refactor.md)

## 处理一组数据和文字

- [第 20 章 一组同类型的值](05-arrays-text/20-arrays.md)
- [第 21 章 下标越界](05-arrays-text/21-out-of-bounds.md)
- [第 22 章 字符串是字符数组](05-arrays-text/22-strings.md)
- [第 23 章 一条记录几个字段](05-arrays-text/23-structs.md)

## 理解地址、对象与动态内存

- [第 24 章 地址是什么](06-pointers/24-addresses.md)
- [第 25 章 指针指向数组](06-pointers/25-pointer-and-array.md)
- [第 26 章 指针做参数](06-pointers/26-pointer-parameters.md)
- [第 27 章 需要多少就申请多少](06-pointers/27-malloc.md)
- [第 28 章 内存用错的样子](06-pointers/28-memory-bugs.md)

## 保存数据并组织多个源文件

- [第 29 章 把数据写进文件](07-files-modules/29-files-write.md)
- [第 30 章 读文件时要检查什么](07-files-modules/30-files-read.md)
- [第 31 章 把程序分成多个源文件](07-files-modules/31-multiple-files.md)
- [第 32 章 头文件里放什么](07-files-modules/32-headers.md)
- [第 33 章 一次编译多个文件](07-files-modules/33-makefile.md)

## 把程序中的能力整理成库

- [第 34 章 这个库对外承诺什么](08-library/34-interface.md)
- [第 35 章 谁负责释放](08-library/35-ownership.md)
- [第 36 章 给数据结构写测试](08-library/36-tests.md)
- [第 37 章 让另一个程序用它](08-library/37-static-library.md)
- [第 38 章 交出一个能用的小库](08-library/38-deliver.md)
