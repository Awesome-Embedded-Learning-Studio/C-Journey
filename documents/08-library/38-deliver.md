---
title: "交出一个能用的小库"
description: "把列表库收拢成 list-lib 交付目录，README、独立示例、四目标的 Makefile 都齐了，别人拿到一句 make test 就能验收。"
chapter: 38
order: 38
tags: [library]
difficulty: beginner
platform: host
c_standard: 17
---

# 交出一个能用的小库

[上一章](37-static-library.md)把 `list.o` 包成了 `liblist.a`，库是能递出去了，可是真有人开口要的时候（比如同班同学的作业也要管一大串数，看中了您的列表），您交得出去的是什么？散在 `list` 目录里的几个文件，加一段口头的解释，说清哪个文件是干什么的、拿回去怎么编。人家拿回去能不能编过、测试过不过，就全得看运气了。交付要交的是一个别人拿到就能自己构建、自己测试、自己调用的文件夹，单个文件是顶不起来的，这样的东西一下子说不周全，咱们把它立成一份交付清单。

交付清单是下面这样的，咱们一样一样地看。

- 接口的说明，让人知道这个库是干什么的，每个函数收什么、交回什么、失败时怎么办。
- 构建的办法，最好是一条命令，敲下去库就出来。
- 一套测试，收库的人跑一遍就知道手里的库是不是好的。
- 一个独立的调用示例，不靠您的任何别的文件，编了就能跑。

头一样您有了，就是 [list.h](../../examples/08-library/38-deliver/list.h) 里写好的那五段注释，外加[讲接口的那一章](34-interface.md)正文里的承诺表的路数。构建和测试您也有了，散在[讲测试的那一章](36-tests.md)的 `test_list.c` 和[讲静态库的那一章](37-static-library.md)的 Makefile 里。缺的是把它们收拢进一个干净的文件夹，README 和示例是缺的两块。咱们的新家就叫 `list-lib`，它就是将来整个发出去的那个文件夹，练习的、试验过的一概不进来：

```bash
cd ~/c-journey
mkdir list-lib
cp list/list.h list/list.c list/test_list.c list-lib/
cd list-lib
```

## 收库的人头一份读的是 README

README 是收库的人打开文件夹以后读的头一份东西，人家不看您的源码，能靠的只有它和头文件里的注释。写什么，结课范例的 [README.md](../../examples/08-library/38-deliver/README.md) 给了样板，全文是下面这样的，请您把它敲进 `list-lib` 的 `README.md`：

```markdown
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

头一段是十秒钟的门口，人家读完了就决定用不用您的库，所以它只说一句话能说完的事。接口的表是把 [list.h](../../examples/08-library/38-deliver/list.h) 里的承诺搬了个家，收库的人翻表就够了，不用开着源码来回地查。表里 `list_size` 的格子写的是空表时的行为，它其实没有失败的情形。“编译怎么编”的那一段只给一条路的命令，路多了人家反而不知道走哪条。限制的那一段是最要紧的，用过不说限制的库的人（笔者就算一个）是吃过亏的，人家把库接了进去，跑着跑着出了怪事，回头一查的，文档里是压根没提的。这样的亏，README 是得替人挡住的。您往后写自己的库，限制的一栏照实写，写得越白是越好的。

## example.c 是给人看的用法

示例和测试的分工是不一样的，[test_list.c](../../examples/08-library/38-deliver/test_list.c) 证明的是库对不对，示例演给人看这个库怎么用，咱们两个都要。[example.c](../../examples/08-library/38-deliver/example.c) 就是这么一个演法的文件了，全文在下面了，请您把它也存进 `list-lib`，存成的名字是 `example.c`：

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

它靠的只有标准库和 `list.h`，`list-lib` 里别的东西是一个都不沾的，您编它跑它，不用知道库是怎么实现的。建列表、放数、读数、还内存的事，五个函数的次序也在这一段里演全了，人家的第一个程序照它的骨架改起来是最省事的。

## Makefile 把四个目标排好

构建的办法要一条命令，这个差事还是 make 的，咱们已经用过它两章了。请把下面的内容敲进 `list-lib` 里的 [Makefile](../../examples/08-library/38-deliver/Makefile)，命令行的开头要落真的 Tab，验 Tab 的办法照[讲 make 的那一章](../07-files-modules/33-makefile.md)来：

```makefile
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

四个目标各有各的门牌，`all` 是默认的，一句 make 就把库造出来的，收库的人头一回进门敲的就是它。`example` 造出的是示例程序，`test` 造出测试程序来还顺手跑一遍的。`clean` 把编出来的东西一扫光，交出去以前您敲一遍的，文件夹里就只剩六个源文件了。链程序的规则里库都排在了 `.o` 的后面，“库要写在用它的人后面”的话在这儿就落了地。

## 从干净目录走一遍

交付清单立好了，现在咱们当一回收库的人，验一验这个文件夹离了您的机器还转不转。头一步是把 `list-lib` 整个拷一份到别处去的：

```bash
cd ~/c-journey
cp -r list-lib try-list
cd try-list
```

拷出来的是六个源文件，编出来的东西是一个都没跟着的。下面的四步，命令是您敲的，活儿全是 make 干的：

```terminal make 造库
$ make
gcc -std=c17 -Wall -Wextra -c list.c
ar rcs liblist.a list.o
```

```terminal make test 跑测试
$ make test
gcc -std=c17 -Wall -Wextra -c test_list.c
gcc -std=c17 -Wall -Wextra test_list.o liblist.a -o test_list
./test_list
21 项检查都过了。
```

```terminal make example 造示例再跑
$ make example
gcc -std=c17 -Wall -Wextra -c example.c
gcc -std=c17 -Wall -Wextra example.o liblist.a -o example
$ ./example
列表里现在有 6 个数
第 0 个是 1
第 1 个是 4
第 2 个是 9
第 3 个是 16
第 4 个是 25
第 5 个是 36
下标 99 读出来是 0
```

```terminal make clean 清场
$ make clean
rm -f list.o example.o test_list.o liblist.a example test_list
```

`21 项检查都过了。`这一行是验收的凭据，收库的人看见了它，就知道手里的库跟您手里的是同一个。`try-list` 里走的每一步都只靠 gcc、ar、make 三样，您在自己的机器上打出来的，也该是一个字不差的。

## 拿自己的成品对范例

仓库的 `examples/08-library/38-deliver/` 里存了一份验过的结课范例。您的 `list-lib` 跟它对不对得上，拿 `diff -r` 一比就知道了（第二个路径换成您机器上放仓库的地方）：

```terminal diff -r 对账
$ diff -r ~/c-journey/list-lib ~/places/C-Journey/examples/08-library/38-deliver
```

什么都不打，就是对上了。`diff` 是一个沉默的工具，有分歧了它才开口。咱们这回比出来是空的，六个文件是一个字节都不差的。全书走到了这儿，您头一回拿自己的成品跟仓库里的范例对上了，对上的底气是从一章一章的敲打里攒下来的。

## 限制要白纸黑字

README 里的一串限制，咱们挑几条说一说它为什么要写在那儿。`list_get` 越界了交回 0，可 0 本身也是合法的数，人家读到 0 是分不出越界还是真值的，这个代价是[讲接口的那一章](34-interface.md)就写进承诺里的，README 里是再说一遍的，用库的人才不会意外的。`list_push`、`list_get`、`list_size` 传 `NULL` 都是未定义行为的，接口注释里的前提条件就是为此写的，库不替您查，图的是省下每次判空的开销，人家传错了崩了，README 是早就打过招呼的。只装 `int`、是不能删的，库的边界写得明白，人家才不会拿它去干它干不了的活。

还有一条是藏在扩容里的，装满再放的时候，新块和旧块是同时在内存里的，峰值占用到了扩容后的一倍半，内存紧的场合人家得知道。笔者把这些一条一条写进 README，图的是用库的人不遇到您知道、人家不知道的意外，把现象和条件写实了，人家用起来才是踏实的。

## 结课任务：给列表添一个 list_insert

轮到您给这个库收尾了。`list_push` 是只会往末尾放的，咱们结课的任务是添一个会插队的：

- 函数名 `list_insert`，收一个列表指针、一个下标 `index`、一个 `value`，交回 `int`。
- 它把 `value` 插到下标 `index` 的位置上，原来从 `index` 起的数往后挪一格，`index` 等于 `size` 的时候就是放到末尾。
- `index` 是负数或者比 `size` 大，交回 0，列表保持原样。内存不够也交回 0，同样的保持原样。
- 放满了要扩容，路子照 `list_push` 的来。
- [list.h](../../examples/08-library/38-deliver/list.h) 里添声明，注释照头文件里别的函数那个样式写。
- [test_list.c](../../examples/08-library/38-deliver/test_list.c) 里加一组检查，让总数超过 21 项，`make test` 一项都不许报不对。

::: details 参考答案
改动的文件是四个，都归在 [38-deliver-ex](../../examples/08-library/38-deliver-ex/list.h) 这个示例目录里的，改过的 `list.h`、`list.c`，加过检查的 `test_list.c`，还有咱们放进去的一份 [Makefile](../../examples/08-library/38-deliver-ex/Makefile)，`make test` 就是靠它跑的。

咱们把 `list.c` 里的新函数插在 `list_push` 的后面，头两道关跟它是一个路数的，查下标的关在头里，放满了扩容的事跟在后头。真正的新活儿是挪格子：

```c
for (int i = l->size; i > index; i--) {
    l->data[i] = l->data[i - 1];
}

l->data[index] = value;
l->size++;
return 1;
```

挪的方向是有讲究的，咱们从末尾往前挪，每个数挪去的位置都是空出来的，从前往后挪就会把还没搬的数盖掉。

咱们在 `test_list.c` 里添了一组 `test_insert`，检查添了八个的，插空表、插到头上、插到中间看别人挪没挪对、下标等于大小插到末尾、越界的一次插的是下标 9，末了核大小没变。负下标的插入没测到，留给您补上。装回去跑了 `make test`，笔者实测是这个样子的：

```terminal 答案目录的 make test
$ make test
gcc -std=c17 -Wall -Wextra -c test_list.c
gcc -std=c17 -Wall -Wextra -c list.c
ar rcs liblist.a list.o
gcc -std=c17 -Wall -Wextra test_list.o liblist.a -o test_list
./test_list
29 项检查都过了。
```

21 就变成了 29，咱们给新函数的每个承诺都配了一项检查看着。加的检查要是跟答案不一样，总数不同也是自然的，只要项项都过就行了。
:::

## 学完了，往哪儿走

这本书是从一行 `hello.c` 起步的，走到了今天，您手里是一个带说明、带测试、一句 `make test` 就能验收的库了。这一路上真学会的不光是 C 的语法，报错您会读了，内存您也会管了，改坏了没有，让 `make test` 来给您说话的。

往后的路咱们也交代一下：这套书给两个方向留了厚专题。一个讲的是对象与内存，把指针、`malloc` 和未定义行为往深处带的。另一个讲的是编译与链接，把这一章用过的 `-c`、`ar`、链接器从左往右扫的道理从头讲到底的。想换一门语言透口气的话呢，现代 C++ 的门在 tamcpp 的卷一。

## 单元八自查

单元八的五道自查题，从接口到交付是各占一道的，请您一道一道地过，答案都是折在下面的。自查排在结课任务的后头，做完了任务的您，`make test` 打出来的是 29 项，下面的答案按没做过任务的情形算，所以数出来是 21 项。

您只翻 [list.h](../../examples/08-library/38-deliver/list.h) 不翻别的，`list_push` 失败时交回什么？列表里原来的数动不动？调用的人得保证什么？

::: details 参考答案
头文件里能翻到的是，`list_push` 失败的时候交回 0，列表是原样的，列表里的数一个都不动，这些都写在了接口注释里。调用的人得保证传进来的列表指针是真的列表，`NULL` 一传就出了承诺的范围了，注释里写了 `l` 是不能为 `NULL` 的。这些承诺是全在头文件里的，咱们翻一遍就都拿到了，这就是接口该有的样子。
:::

请您写一个小程序，存成的文件名是 `ex_free_null.c`，`NULL` 是交给 `list_free` 的，拿 `-fsanitize=address` 编译了跑一遍，您看看会发生什么？

::: details 参考答案
什么都没发生，程序安安静静地跑完了。您在 `list-lib` 里是这么编这么跑的：

```terminal list_free(NULL) 安然无恙
$ gcc -std=c17 -Wall -Wextra -fsanitize=address ex_free_null.c -L. -llist -o ex_free_null
$ ./ex_free_null
list_free(NULL) 以后程序还在跑。
$ echo $?
0
```

缘故在 [list.c](../../examples/08-library/38-deliver/list.c) 靠前的 `list_free` 里，它一进来就拿 `if (l == NULL) return;` 把空指针挡在了外面，咱们看过的。答案的程序是 [ex_free_null.c](../../examples/08-library/38-deliver-ex/ex_free_null.c)。
:::

把 `test_list.c` 里随便哪一项的期望值改错了，再跑了 `make test`，报告在您眼里会变成什么样呢？

::: details 参考答案
末一行不再是项项都过的那句，改成 `21 项检查里有 1 项不对。`了，不对的那一项自己在前面占了一行，比如您把“读第 0 个”的期望改成 11，就多出这样的一行：

```text
不对：读第 0 个，期望 11，实际 10
```

哪一项错了、期望是什么、实际是什么，一行里全说清了，退出码也变成了 1。测试的能耐就在这儿，改坏了它比您知道得还早。
:::

手上只有 `liblist.a` 和 `list.h` 的，是没带着 `list.c` 的。`use_list.o` 是您拿自己的 `use_list.c` 编出来的目标文件，它在您的 `list` 目录里，是第 37 章编的，这道题您回 `list` 目录里做。`gcc use_list.o liblist.a -o use_list` 这样的链接在您手里能过吗？`nm liblist.a` 里 `list_get` 前头那个 `T` 又说了什么？

::: details 参考答案
能过的，一样是跑得起来的。`T` 说的是机器码就在这个文件里，链接器从库里取的正是它，源码在不在是根本不碍事的。头文件报了名号，库装了机器码，咱们两样都凑齐了，程序就这么成了。
:::

在交付目录里 `make clean` 了以后敲一句 `make test`，make 替您按的是哪几条命令？末了印的是什么？

::: details 参考答案
make 排出来的是五条命令：编 `test_list.c`、编 `list.c`、打包 `liblist.a`、链 `test_list`、跑程序。印的就是那一行凭据，`21 项检查都过了。`整条链不用您指，依赖是 make 自己顺着排的。
:::

谁想要这个库的话，您在 `list-lib` 里敲一遍 `make clean`，编出来的东西清掉了再整个文件夹发过去，收的人敲一句 `make test`，看见了项项都过的那一行，您的头一份交付就这样递出去了。往后人家把库用得深了，README 限制栏里写着的两条就躲不开了。库里装的是 `int`，`list_get` 越界了交回 0，读到 0 的人分不出是越界还是真值，哪天有人跟您要别的类型、要一个分得清越界的读法，那就是这个库接着长的时候了。
