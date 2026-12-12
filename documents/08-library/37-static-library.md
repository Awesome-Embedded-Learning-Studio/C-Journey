---
title: "让另一个程序用它"
description: "把 list.c 编成 list.o，用 ar 打成静态库 liblist.a，再让一个没见过源码的程序链接它跑起来，库要写在用它的人后面。"
chapter: 37
order: 37
tags: [library]
difficulty: beginner
platform: host
c_standard: 17
---

# 让另一个程序用它

`list.c` 编出来的东西到如今只伺候过您自己的程序，测试是拿它编的，练习也是拿它编的，谁要用上这个列表的，谁就得把整份的源文件拿走。拿了去还得读得懂、改得动，改的时候还得跟原来的旧版对版本，人家要的本来只是能放数、能取数的东西，结果连一屋子的源码也一起搬了。其实手上已经有更合用的货了，`list.c` 编出来的机器码就装在 `list.o` 里，咱们要做的是把它包成一件能递出去的成品，包好了以后，别人拿到的只有接口和一个文件，源码是一份都不用给的。

这包东西有自己的名字，它叫的是静态库，后缀是 `.a` 的，`a` 是档案（archive）的头一个字母，它就是一个装目标文件的包裹。链接的时候，链接器从包裹里把用得着的机器码取出来，拼进别人的程序里，拼完了，程序自己就带着那些机器码跑了，不再回来找包裹了，“静态”两个字说的就是这回事。回头到了[讲编译四步的那一章](../01-first-program/04-what-gcc-does.md)，`hello.o` 那样的目标文件咱们是编过的，它和这一回的 `.a` 走的其实是同一道工序，都是链接器的口粮，区别只是 `.a` 把好几个 `.o` 归拢在了一个文件里。

```bash
cd ~/c-journey/list
```

回程是不用走的，咱们这一章接着在 `list` 子目录里干活，上一章敲的 `test_list.c` 原样都在，而 `list.h` 和 `list.c` 也都在。

## 交出去的东西有两等

要把这个库交给别人的话，办法是有两等的。下等的办法是把 `list.c` 整份给人，人家拿到的是源码，能读的也能改的，可改出来的东西跟咱们手里的就对不上了，而且咱们自己费心写的实现细节，谁拿到谁就看光了。上等的办法是把编好的 `list.o` 包成库给人，人家拿到的是头文件加一个 `.a` 的，名号和用法是全在头文件里的，机器码是在库里的，里面是一行能读的源码都没有的。人家编自己的程序时把库递给链接器，这个列表就在别人的程序里跑起来了。

走的是上等的路。头文件照旧是咱们写过的 [list.h](../../examples/08-library/38-deliver/list.h) 的，它本来就是这个库对外的全部承诺的，机器码是一个字节都不在里面的。

## `-c` 停在目标文件那一步

编库的头一步，是把 `list.c` 编成一个目标文件的工序。前几章的编译命令是一口气走到能跑的程序的，中间其实过了两道的工序，头一道是把 `.c` 翻成目标文件的呢，第二道是由链接器把目标文件拼成程序的。咱们给 gcc 加上 `-c`（compile 的头一个字母），它就停在第一道工序上了，交出了 `list.o` 就收工。

```terminal 编出 list.o
$ gcc -std=c17 -Wall -Wextra -c list.c
$ ls -l list.o
-rw-rw-r-- 1 student student 2376 Dec 11 18:44 list.o
```

`list.o` 里装的是机器码，`list_new` 这些名号和它们各自在文件里的位置也都留着，可是它没有程序的入口，单独拿去跑是跑不起来的。`ls -l` 打出来的字节数出自笔者的沙箱，字节数是跟着 gcc 的版本走的，您跟笔者的数字有出入，比的是大小关系。日期是干活当时的时间，两边的多半不一样，咱们都不用管。拿 `nm` 看一眼它里面有什么吧，`nm` 是 binutils 里的一个工具，专管报目标文件里的名号，您一会儿还会拿它看库：

```terminal 看 list.o 里的名号
$ nm list.o
                 U free
0000000000000077 T list_free
00000000000001a7 T list_get
0000000000000000 T list_new
00000000000000ae T list_push
00000000000001e7 T list_size
                 U malloc
```

字母 `T` 标的名号，机器码就在这个文件里的。`U` 标的名号，文件里是只有名字的，机器码等着别人给的，`free` 和 `malloc` 都是来自标准库的。这套记号您在[分文件的那一章](../07-files-modules/31-multiple-files.md)里就见过了，如今再看就眼熟了。

## ar 把目标文件包成一个 `.a`

`list.o` 也是可以直接递给别人的，可是库往往是不会只有一个目标文件的，一个一个地发容易丢的。打包的工具叫 `ar`，也是 binutils 里的一员，交给它的是一批目标文件，它就替您归拢成一个 `.a` 的文件：

```terminal 打包
$ ar rcs liblist.a list.o
$ ls -l liblist.a
-rw-rw-r-- 1 student student 2576 Dec 11 18:44 liblist.a
```

`rcs` 三个字母各有各的差事。`r` 是往包裹里放东西的，同名的东西已经在了就换成新的。`c` 是包裹不存在的时候新建一个。`s` 是写索引的，每个函数是住在哪个 `.o` 里的，都记下来了，链接器拿着函数名一翻就到了，不用挨个拆包裹的。笔者头一回打包的时候，照着敲下来的也只有一件事：`ar rcs 包名 一串 .o`。

包裹的名字也不是随便起的，格式是 `lib` 打头的、`.a` 收尾的，中间夹着库的本名。起的名是 `liblist.a` 的，所以本名就是 `list`。这个格式眼下看着是讲究得没有道理的，等会儿链接器报缺库的时候，您就明白它省了多少事了。看看包裹里装了什么：

```terminal 看包裹里的成员
$ ar t liblist.a
list.o
```

`ar t` 报的就是包裹里装了谁，如今就只有 `list.o` 的。往后库长大了，比如把排序、查找各编了一个 `.o` 一起放进来，它报的就是一串名字了。咱们再拿 `nm` 看一回的，这回看的是整个的包裹：

```terminal 看库里的名号
$ nm liblist.a

list.o:
                 U free
0000000000000077 T list_free
00000000000001a7 T list_get
0000000000000000 T list_new
00000000000000ae T list_push
00000000000001e7 T list_size
                 U malloc
```

它把包裹里每个 `.o` 的名号挨个报了一遍，跟咱们单看 `list.o` 时见的一样。这个库能干什么、缺什么，`nm` 一看便知的。

## 一个没见过源码的程序

现在咱们换到收库的那一头去，写一个用它的程序。请把下面的内容存成 `use_list.c`（同款的[use_list.c](../../examples/08-library/37-static-library/use_list.c)在示例目录里也放了一份）：

```c
#include <stdio.h>

#include "list.h"

int main(void) {
    struct list* numbers = list_new();
    if (numbers == NULL) {
        printf("内存不够，列表没建起来。\n");
        return 1;
    }

    for (int i = 1; i <= 6; i++) {
        if (list_push(numbers, i * i) == 0) {
            printf("第 %d 个数没放进去。\n", i);
            list_free(numbers);
            return 1;
        }
    }

    printf("列表里现在有 %d 个数\n", list_size(numbers));
    for (int i = 0; i < list_size(numbers); i++) {
        printf("第 %d 个是 %d\n", i, list_get(numbers, i));
    }

    printf("下标 99 读出来是 %d\n", list_get(numbers, 99));

    list_free(numbers);
    return 0;
}
```

它把 1 到 6 的平方一个一个地放进去，报出了总数，再按下标把每个数都读出来的，您对这些函数名的用法全是从头文件里读来的，末尾故意读了一回下标 99，看看越界的时候交回什么。这一段代码跟列表的实现一星半点的关系都没有，它认得的只有 `list.h` 里的承诺，`list.c` 里那五段函数体是什么样子的，它是一个字都不知道的。这正是收库的那头该有的样子，拿到库的人是拿不到源码的，能靠的只有头文件里那几句承诺。

咱们把它编成目标文件，用的是同样的 `-c`：

```terminal 编出 use_list.o
$ gcc -std=c17 -Wall -Wextra -c use_list.c
$ ls -l use_list.o
-rw-rw-r-- 1 student student 2496 Dec 11 18:44 use_list.o
```

这一步是能过得成的，靠的是 `list.h` 的。编译器核对的是名号和类型，五次调用交出去的、收的、还的都是什么，头文件里都是写着的，它是不管机器码在哪儿找的。机器码的事，是下一道工序的，得咱们把库递给链接器才办得到。

## 链接，库写在后面

两份 `.o` 都齐了，咱们把程序拼起来：

```terminal 链接并运行
$ gcc use_list.o liblist.a -o use_list
$ ./use_list
列表里现在有 6 个数
第 0 个是 1
第 1 个是 4
第 2 个是 9
第 3 个是 16
第 4 个是 25
第 5 个是 36
下标 99 读出来是 0
```

程序跑起来了。`use_list` 这个文件里本来没有 `list_push` 的机器码，是链接器从 `liblist.a` 里把用到的几段取了出来，拼进了程序里。跑起来了以后，它连 `liblist.a` 都是不再看一眼的了，您把库文件挪走了，程序是照跑的（不信您试试，试完了再挪回来的），机器码在打包链接的那一刻就已经住进了程序里。

命令行上两个文件的次序是有讲究的，可不是随手写的。链接器是从左往右地扫的，扫到了 `use_list.o` 的，把里面缺的名号记下来了，再扫到了 `liblist.a` 的，就去包裹里把缺的几段补上。要是把库写在头里呢？笔者真试过一回：

```terminal 库写在头里
$ gcc liblist.a use_list.o -o use_list
/usr/bin/ld: use_list.o: in function `main':
use_list.c:(.text+0xd): undefined reference to `list_new'
/usr/bin/ld: use_list.c:(.text+0x50): undefined reference to `list_push'
/usr/bin/ld: use_list.c:(.text+0x79): undefined reference to `list_free'
/usr/bin/ld: use_list.c:(.text+0x99): undefined reference to `list_size'
/usr/bin/ld: use_list.c:(.text+0xc9): undefined reference to `list_get'
/usr/bin/ld: use_list.c:(.text+0xf4): undefined reference to `list_size'
/usr/bin/ld: use_list.c:(.text+0x10a): undefined reference to `list_get'
/usr/bin/ld: use_list.c:(.text+0x12c): undefined reference to `list_free'
collect2: error: ld returned 1 exit status
```

报错起头的 `/usr/bin/ld` 就是链接器本人，`undefined reference to ‘list_new’` 这样的话咱们在[分文件的那一章](../07-files-modules/31-multiple-files.md)已经读熟了，说的是某个名字只有人喊、没人应。缘故其实不在库的身上，库是好的，坏的就是次序了。链接器扫到 `liblist.a` 的时候还没有人喊 `list_new`，它就空着手过去了（包裹里的东西只在这一刻取，错过了不再回头），轮到 `use_list.o` 喊人的时候，货架已经走过去了。结尾的 `collect2` 一行是 gcc 替链接器收的尾，说的还是同一件事呀，链接是没有成的。笔者头一回把库写在头里的时候，也是被这一串的报错教会了的。

报错里的 `.text+0xd` 这些偏移量是每次编译都可能变样的，您对不上不必疑心自己敲错了。您真要留心的是次序，往后自己敲的时候，拿一句话压住手就行：库要写在用它的人的后面。数的是输入文件的次序，`-o` 挪到哪儿都不碍事的，`gcc use_list.o -o use_list liblist.a` 这么写的，库还是排在 `use_list.o` 的后面，笔者拿沙箱试过一回，链出来的程序照样能跑。

## `-L` 和 `-l` 的简写

库一多了呢，命令就越写越长的了，所以还有一套的简写。`-l` 后面接库的本名，链接器拿它拼出 `lib` 名 `.a` 的全名再去找，`-llist` 拼出来的正是 `liblist.a`。要是写成 `-lliblist` 的话，它去找的就是 `libliblist.a` 了，那样的文件是没有的。自家的库是不在系统找库的那几个目录里的，所以 `-L` 是负责把去处报给它的，`-L.` 里的点就是您眼下的目录：

```terminal 简写版链接
$ gcc use_list.o -L. -llist -o use_list
$ ./use_list
列表里现在有 6 个数
第 0 个是 1
第 1 个是 4
第 2 个是 9
第 3 个是 16
第 4 个是 25
第 5 个是 36
下标 99 读出来是 0
```

跑出来的东西跟上一回一字不差。简写归简写的呢，库排在后面的道理是不改的，`-llist` 在命令行上也得守着它的位置。上一章的测试程序这会儿也能吃库了，`list.c` 从命令里是拿掉了的，您换上的是简写的写法：

```terminal 测试也走库
$ gcc -std=c17 -Wall -Wextra test_list.c -L. -llist -o test_list
$ ./test_list
21 项检查都过了。
```

二十一项检查是全过了的呢，说明库里装的机器码跟 `list.c` 编出来的没有分别的。到这儿咱们实际上已经把库当成了外人交付的东西来用了，自己的程序是对着头文件写的，链接是对着 `.a` 来的，源文件反倒晾在了一边的。

## 把这几步写进 Makefile

手工敲的命令攒到三条往上，谁新谁旧就全靠脑子记了，这样的活儿正是 make 的本行。咱们要写进清单的工序其实就两级的，`list.o` 是从 `list.c` 来的，`liblist.a` 是从 `list.o` 来的。请把下面的内容敲进 `list` 目录里的 [Makefile](../../examples/08-library/37-static-library/Makefile)，命令行的开头要落一个真的 Tab，[讲 make 的那一章](../07-files-modules/33-makefile.md)验过 Tab 的那套办法，这会儿就正用得上了：

```makefile
CC = gcc
CFLAGS = -std=c17 -Wall -Wextra

all: liblist.a

liblist.a: list.o
	ar rcs liblist.a list.o

use_list: use_list.o liblist.a
	$(CC) $(CFLAGS) use_list.o liblist.a -o use_list

list.o: list.c list.h
	$(CC) $(CFLAGS) -c list.c

use_list.o: use_list.c list.h
	$(CC) $(CFLAGS) -c use_list.c

.PHONY: all clean

clean:
	rm -f list.o use_list.o liblist.a use_list test_list
```

跟第 33 章的清单比的，多出来的是包库的一条规则的，依赖是 `list.o` 的呢，命令是 `ar rcs` 那一行的。`list.o` 的依赖里是写着 `list.h` 的，头文件动了的话，`.o` 就得重编的了，包和链接是跟着连着走的，包是跟着走的，要编 `use_list` 的话链接也跟着走，整条链 make 自己排得清清楚楚的呢。您把 Makefile 存好了，头一句敲的是 `make clean`，把手编出来的东西清了个干净，`use_list` 也在被清的里头，过后想要它的话，敲一句 `make use_list` 就链回来了。跟着咱们再敲一句 make，它从 `list.c` 起步把工序重走了一遍，报出来的正是手敲过的两条命令：

```terminal 清干净再打包
$ make clean
$ make
gcc -std=c17 -Wall -Wextra -c list.c
ar rcs liblist.a list.o
```

您再来一句的话呢，它是动都不动的：

```terminal 再 make 一回
$ make
make: Nothing to be done for 'all'.
```

`liblist.a` 是比 `list.o` 新的呢，`list.o` 又是比 `list.c` 新的，哪一级都是不用重做的。咱们把 `list.c` 碰一下（`touch` 这个命令就是专干这件事的，它把文件的改动时间拨到现在，内容是一个字节都不动的），咱们再 make 一回的：

```terminal touch 以后再 make
$ touch list.c
$ make
gcc -std=c17 -Wall -Wextra -c list.c
ar rcs liblist.a list.o
```

`list.c` 一动了，重编、重包就连着走了两级，不过 `use_list` 还没链回来，而 `make` 也没去碰它。这里藏着静态库的一个要紧的讲究：库换新了，用它编出来的程序里装的还是旧的机器码，链接是取货的那一刻，货换了，取过的人手里的东西是不会自己变的。所以改了库以后，用到它的每个程序都是得重新链接一遍的，咱们把 `make use_list` 一敲，这一层就补上了。

::: warning 编好了别忘了链
改了 `list.c` 的话，只敲 `make` 到 `liblist.a` 就停了，`use_list` 里跑的还是旧的列表代码的，是错得一点声响都没有的呢。库有了变呀，您就顺手把 `make use_list` 也敲上，让链接的那一级跟着走一遍。
:::

## 练习：存十个平方数再打印

上一章的练习给测试数过数，这一回轮到您自己当家了。请写一个自己的程序，把 1 到 10 的平方放进列表里，再整整齐齐地一行一个打印出来的，印的是“N 的平方是 M”的样子，参考答案给的就是这么一种写法，存好的文件名叫 `ex1_squares.c`。库走现成的：`make` 敲出 `liblist.a` 以后，拿 `-L. -llist` 的这套简写链它，库的位置也别忘了压在源文件的后面。

::: details 参考答案
放数的那一截跟 `use_list.c` 是一个路数，只是循环改到了 10。打印是按下标来的，咱们一行印一个：

```c
for (int i = 0; i < list_size(squares); i++) {
    printf("%d 的平方是 %d\n", i + 1, list_get(squares, i));
}
```

完整的答案在 [ex1_squares.c](../../examples/08-library/37-static-library/ex1_squares.c) 里的。编法是 `gcc -std=c17 -Wall -Wextra ex1_squares.c -L. -llist -o ex1_squares` 一行的事，库照样是得压在源文件后面的。咱们跑起来看到的是十行的，头一行印的是 `1 的平方是 1` 呀，末一行印的是 `10 的平方是 100` 的。
:::

每一行里印出来的平方数，都是链接器从 `liblist.a` 里取出来的机器码算的，`ex1_squares.c` 自己可是一句算平方的代码都没有，这就是您交给别人一个库以后，人家的程序里发生的事。
