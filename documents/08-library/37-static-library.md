---
title: "让另一个程序用它"
description: "把 list.c 编成目标文件，用 ar 打成一个静态库 liblist.a，再写一个只有头文件的程序，用 -L 和 -l 把库接上跑起来。"
chapter: 37
order: 37
tags: [library, build]
difficulty: beginner
platform: host
c_standard: 17
---

# 让另一个程序用它

这一章你接着这个小库往下走。上一章你给它写了一组测试，那组测试你还得再用一次。你把库打好包以后，你再拿那组测试跑一遍，才知道包里装的东西有没有变。我默认你已经会用 gcc 把几个源文件编到一起了，头文件你也写过，Makefile 里的那几行你也读得懂。这一章的收尾，是你手上多出一个 liblist.a。另一个程序只要接上了库，就能跑起来了。你也清楚改了库以后该重做哪几步。

链接器报错里带的临时文件名和偏移量，换一台电脑就不一样了，你读起来的意思是相同的。

## 每开一个新项目，我都要拖两个文件过去

你在[第 34 章](./34-interface.md)把五条函数收进了 list.h 和 list.c。库是有了，我用它的办法还很笨：哪个练习要用列表，我就把 list.h 和 list.c 复制进练习的目录，再跟练习自己的 .c 一起编。

我上周写了三个练习，每个练习的目录里都放了一份 list.h 和一份 list.c，抄的都是同一份源码。后来我给第二个练习的 list_push 加了一处判断，另外两份副本就留在了旧版本上。第三个练习算出来的数不对，我查了半天才想到，又把三份 list.c 摆到了一起。

我复制出去的副本越多，要养活的数量就越多。我要的是另一种用法：list.c 只编一次，编出来的东西攒成一个文件，有项目要用的时候，把库文件拿过去就够了。

C 语言给的方案叫静态库。它是一个装着目标文件的档案，链接的时候，链接器从里面把用得上的目标文件取出来，我们把它接进自己的程序。

## 把 list.c 编成目标文件

前面几章你用 gcc 编程序，一步就把 .c 变成了能跑的程序。中间其实走了两步：一步编成目标文件，另一步做的是链接。我把 `-c` 加进命令，gcc 就停在了编目标文件那一步。

```bash
gcc -c list.c -o list.o
```

list.o 里是 list.c 的机器码。你把 list.o 单独拿出来，它是跑不起来的，你也找不到能调用的入口，可 list_new 这些名字和它们在文件里的位置都留着。后面链接器要靠的也是这些名字。

你在自己的目录里照着敲的时候，我省了 -std=c17 和 -Wall -Wextra 两个参数。你把它们加上去也照样跑，编出来的东西一样。

## ar 把目标文件装进一个包里

我用的 ar 就是打包工具，它的名字来自 archiver。它收了几个目标文件，我就把它们装进了一个文件，装出来的后缀是 .a。我拿到的 liblist.a 是一包目标文件，里面没有别的东西，C 的静态库都是这么装的。

```bash
ar rcs liblist.a list.o
```

三个字母我挨个说。r 管的是往包里加东西，包里已经有同名的就换成新的。c 是包不存在的时候新建一个。s 管的是写索引，ar 把每个函数在哪个 .o 里都记了下来。索引是给链接器省时间的，它拿着函数名就翻到了该去的位置。

包打好了，我看一眼里面装了什么：

```bash
ar t liblist.a
```

```text
list.o
```

包里我就放了一个目标文件。

库文件的名字有格式：开头是 lib，末尾的 .a 说明它是静态库，中间那一段就是库的名字，这次我用了 list。

## 另写一个程序，只认头文件

我另写了 use_list.c，它是另一个程序用的文件。我只在文件开头写了一句 `#include "list.h"`，它没有见过 list.c 的样子，也不知道里面怎么写的。

```c
#include <stdio.h>

#include "list.h"

int main(void) {
    struct list* squares = list_new();
    if (squares == NULL) {
        printf("列表没建起来。\n");
        return 1;
    }

    for (int i = 1; i <= 5; i++) {
        if (list_push(squares, i * i) == 0) {
            printf("第 %d 个数没能放进去。\n", i);
            list_free(squares);
            return 1;
        }
    }

    printf("列表里现在有 %d 个数：", list_size(squares));
    for (int i = 0; i < list_size(squares); i++) {
        printf("%d", list_get(squares, i));
        if (i < list_size(squares) - 1) {
            printf(" ");
        }
    }
    printf("\n");

    list_free(squares);
    return 0;
}
```

我在里面建了一个列表，把 1 到 5 的平方放了进去，印的时候照着下标来。它用的五个函数，全是从 list.h 里看来的。我把它跟 .h、.a 放在一起，它就有活干了。它认的只有 list.h 和 liblist.a。

## 接上库再编一次

这次编译的时候，我多写了两个参数：

```bash
gcc use_list.c -o use_list -L. -llist
```

我在命令里写 -L.，就是用来告诉 gcc 去哪儿找库文件的。L 后面跟的点表示当前目录。我不写这一项，gcc 只在系统自带的那几个目录里翻，它找不到我编出来的 liblist.a。

-llist 说的是我要连上名字叫 list 的库。它把这个名字拼成了 liblist.a。拼不上的时候，它报出来的是错。`-l` 后面写的只能是 `list`，写成 `-lliblist.a` 的话，它找的就是 libliblist.a。

两个参数的顺序也有讲究，我按顺序写给你看。源文件的参数写在前头，库的参数写在后头。链接器是从左往右扫的，扫到 use_list.c 编出来的代码时，它就把 list_new 这些名字记了下来。扫到 -llist 的时候，它才到包里把这些名字补上了。库写在前面的时候，它扫库的当口还没有人要东西，这些名字就留在空里了。

我编完跑了一下：

```bash
./use_list
```

```text
列表里现在有 5 个数：1 4 9 16 25
```

我编出来的程序跑起来了。它自己没有编 list.c 的代码。list.c 的机器码是链接器从 liblist.a 里取出来的，接进了 use_list。

上一章的 test_list.c 还能用。我把编译命令里的 list.c 拿掉，又加上了 -L. -llist 两个参数，测试的代码一行都不用改。

我把命令写出来，跑了一次：

```bash
gcc test_list.c -o test_list -L. -llist
./test_list
```

```text
21 项检查都过了。
```

你手上的测试程序没有重新编 list.c，它用到的 list_new、list_push 都从 liblist.a 里取。

## 把 -llist 拿掉看看

我把 -L. 和 -llist 摘掉，又编了一次同样的程序：

```bash
gcc use_list.c -o use_list
```

```text
/usr/bin/ld: /tmp/cc2SCNTd.o: in function `main':
use_list.c:(.text+0x9): undefined reference to `list_new'
/usr/bin/ld: use_list.c:(.text+0x4c): undefined reference to `list_push'
/usr/bin/ld: use_list.c:(.text+0x75): undefined reference to `list_free'
/usr/bin/ld: use_list.c:(.text+0x95): undefined reference to `list_size'
/usr/bin/ld: use_list.c:(.text+0xc7): undefined reference to `list_get'
/usr/bin/ld: use_list.c:(.text+0xeb): undefined reference to `list_size'
/usr/bin/ld: use_list.c:(.text+0x10d): undefined reference to `list_size'
/usr/bin/ld: use_list.c:(.text+0x128): undefined reference to `list_free'
collect2: error: ld returned 1 exit status
```

我得到的是八行 undefined reference。报错里打头的 /usr/bin/ld 就是链接器，它拿着 use_list.c 编出来的目标文件，把 main 里用过的名字一个个点过去。list_new、list_push 这几个名字都只在调用的一头出现，它找不到其中任何一个的定义。最后一行 collect2 是 gcc 收尾时交回的状态，它说的是链接这一步没走完。

我把头文件翻了一遍，它帮不上我的忙。list.h 里的声明告诉编译器这个名字收什么参数、交回什么，编出来的调用代码照着它摆。不过声明里没有一个字节的机器码，链接器要的是定义。

那行 /tmp/cc2SCNTd.o 是 gcc 编 use_list.c 时随手建的临时文件，每次的名字都不一样。括号里的 0x9、0x4c 是偏移量，你换一个编译器版本，它给出的数就变了。你那边看到的两样东西跟我这儿对不上，是正常的。

## 库改了，三件事得重做

我到这儿才明白，静态库的“静态”管的是链接那一刻。链接器把用到的目标文件从 liblist.a 里取出来，一份一份地拷进了 use_list。程序跑起来的时候，它已经不看 liblist.a 了。

我在 list.c 里改了一行，原来的几步就都得重走一遍。我得重新编 list.o，我得重新打包 liblist.a，我还得重新链接 use_list。

我把第三步漏掉，liblist.a 换了新的，use_list 里跑的仍是旧代码。我改一次库，用到它的每个程序都得重链接一次。

这一章的示例目录里我放了一份最小的 Makefile，这几步的顺序它替我管着，我敲一句 make 就行。make clean 把编出来的 .o、.a 和可执行文件清掉。我往仓库里只放了源码，liblist.a 和 list.o 都是编出来的，我没有把它们提交进去。

你的例子目录里现在躺着 list.h、list.c、list.o、liblist.a、use_list.c、use_list。把库交给别人的时候，我得挑一挑：哪些是他要的，哪些是我编出来的。

下一章你把目录理一遍。我还会写一份 README，说明库里的五条函数怎么用。收拾完了，我就能把它交到别人手上。
