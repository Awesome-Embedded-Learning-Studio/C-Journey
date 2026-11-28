---
title: "下标越界"
description: "让一个五元素数组的循环走到下标 5，看你读到什么、改掉谁，再用 sizeof 把循环的边界算出来。"
chapter: 21
order: 21
tags: [arrays, debugging]
difficulty: beginner
platform: host
c_standard: 17
---

# 下标越界

上一章你声明过数组，你用循环把每个元素走过一遍，你也用 sizeof 数过里面有几个元素。这一章我把边界弄错给你看。数组我只开五个格子，我把循环写成六趟，你看着它跑出来是什么样，我再往数组外面写一个数，你会看到它动到谁。

第六趟读到的那个数，就不属于这个数组了，越界写坏的地方，你也看得见，sizeof 数出来的个数，你也会直接拿去当循环条件。

你那边编出来也是一样的，编译器不会给你一行警告。越界那两段印出来的数，你那边可能跟我这边不同，差在哪儿我下面会说。

## 五个元素，循环走六趟

数组我只开五个格子，合法的下标是 0 到 4。我把循环写成 `i <= 5`，你看着它走了六趟。

```c
#include <stdio.h>

int main(void) {
    int scores[5] = {92, 88, 90, 76, 85};

    for (int i = 0; i <= 5; i++) {
        printf("scores[%d] = %d\n", i, scores[i]);
    }

    return 0;
}
```

整个文件我存成了 [read_past_end.c](../../examples/05-arrays-text/21-out-of-bounds/read_past_end.c)，你编出来跑一遍。

```bash
gcc -std=c17 -Wall -Wextra read_past_end.c -o read_past_end
./read_past_end
```

```text
scores[0] = 92
scores[1] = 88
scores[2] = 90
scores[3] = 76
scores[4] = 85
scores[5] = 0
```

前五行是你数组里的数，我把它们都对上了。第六行印的是 `scores[5]`，你的数组只有五个格子，下标 5 已经是第六个格子了，它站到数组外面去了。

我这边它读到的是 0。你那边可能也是 0，也可能变成了别的数，还可能每跑一次都换了样。你的数组里没有这个 0，那块地方本来放着别的东西，你的程序恰好读到了 0。

## 没崩，就是写对了？

你编它的时候没有警告，你跑完它交回 0，你的屏幕上也没有报错。你只看这三样，会以为你的循环写得没有问题。

编译器不替你数格子。`scores[5]` 是一个能编过的写法，`-Wall -Wextra` 也没有对你吭一声，因为编的时候编译器不知道你的 i 会走到几，语法对的 `scores[i]` 它都给你放行。等你真跑起来，`scores[5]` 被算成数组开头往后挪五个 int 的位置，那块地方不归你的数组管。

你读到的是那块地方的值。它可能读到了 0，可能读到了上一个函数留下的数，也可能只是读到了编译器排位置时留的空隙。你把机器换了，把编译器换了，你再跑一次，读到的数又会不一样。

C 标准把越界读写叫成未定义的行为，因为标准没有规定这时候该发生什么，也没有人答应你会报错。它可能安安静静地什么都不做，也可能让你的程序当场崩掉。所以“跑出来没崩”不能说明你写对了。一段越界的代码你跑十次都对，换个环境第十一次就变了，你没法拿运行结果给它担保。

## 往外面写，动的是别人的变量

你读到的还是数组里的数，往外面写就不一样了。你把 `scores[i] = 0` 写进去，改的是数组外面那块地方。

```c
#include <stdio.h>

int scores[5] = {92, 88, 90, 76, 85};
int total = 431;

int main(void) {
    for (int i = 0; i <= 5; i++) {
        scores[i] = 0;
    }

    printf("total 现在是 %d\n", total);

    return 0;
}
```

我把两个变量都声明在函数外面，编译出来的时候它们挨着放，scores 占了五个 int 的位置，total 就跟在它后头了。循环里只碰了 scores，我一句都没提 total。

整个文件我存成了 [write_past_end.c](../../examples/05-arrays-text/21-out-of-bounds/write_past_end.c)，你还是那么编，那么跑。

```bash
gcc -std=c17 -Wall -Wextra write_past_end.c -o write_past_end
./write_past_end
```

```text
total 现在是 0
```

431 变成 0 了。`scores[5]` 落下的位置正好是 total 存的地方，你往那儿写一个 0，total 就跟着变成了 0。

越界写难查的地方就在这里。你改的是一个不相干的变量，出问题的地方离你敲的代码很远，编译器也不会给你报错，你的程序不会崩，你只看见一个数莫名其妙变了。要是 `scores[5]` 那个地方放的是别的数组、一个计数器、一个地址，那就坏得更难看了。

我这边 total 排在 scores 后面，印出来的就是 0。你那边要是还印 431，那就是你的两个变量没有挨着，越界写出去的值落到别处去了。它落到哪里去了，是编译器排位置的时候决定的，你能保证的只有自己不写出去。

你用 `-O2` 编的时候，编译器可能干脆把这个循环删掉了，你看到的又是 431。所以优化下的结果，你更不能拿它当证据。

## 让程序自己数格子

你不要手写边界。那个 5 已经抄进了循环条件，数组哪天改成了六个元素，你就得记着改两处，漏掉一处就是越界的写法。

你把个数交给 sizeof 去算：`sizeof(scores) / sizeof(scores[0])`。`sizeof(scores)` 是整个数组占的字节数，`sizeof(scores[0])` 是一个元素占的字节数，你把两个一除，得到的就是元素个数。sizeof 在编译的时候就把结果算好了，你的程序运行时不用再数一遍。

```c
#include <stdio.h>

int main(void) {
    int scores[] = {92, 88, 90, 76, 85};
    int count = sizeof(scores) / sizeof(scores[0]);

    for (int i = 0; i < count; i++) {
        printf("scores[%d] = %d\n", i, scores[i]);
    }

    printf("一共有 %d 个元素\n", count);

    return 0;
}
```

方括号我空着，开多大是右边的初始值决定的。我把条件写成 `i < count`，count 是 5 的时候，i 走到 4 就停了，它正好落在了最后那个格子上。

整个文件我存成了 [count_elements.c](../../examples/05-arrays-text/21-out-of-bounds/count_elements.c)。

```bash
gcc -std=c17 -Wall -Wextra count_elements.c -o count_elements
./count_elements
```

```text
scores[0] = 92
scores[1] = 88
scores[2] = 90
scores[3] = 76
scores[4] = 85
一共有 5 个元素
```

我在初始化列表末尾添一个 99，别的地方我一个字没动，文件我存成 [count_elements_grown.c](../../examples/05-arrays-text/21-out-of-bounds/count_elements_grown.c)。

```bash
gcc -std=c17 -Wall -Wextra count_elements_grown.c -o count_elements_grown
./count_elements_grown
```

```text
scores[0] = 92
scores[1] = 88
scores[2] = 90
scores[3] = 76
scores[4] = 85
scores[5] = 99
一共有 6 个元素
```

count 跟着变成了 6，循环跟着多转了一圈，条件我一个字都没改。你要改数组大小，你只动初始值那一行。

你还会遇上一个限制。数组一旦交给了函数，sizeof 算出来的就是指针的大小，数组本身有多大它已经不知道了。眼下你把 count 算在同一个函数里，你不会遇上，到指针那一章我们再看。

到这里数组里装的都是整数。下一章我们换成 char 数组，我们把一段文字存进去。字符是一个字节一个字节地排进去的，你还得在末尾留出一格写 0。你会看到 `printf` 的 `%s` 怎么从那排字节里读出文字，也能解释数组开小了以后，印出来的字为什么会多出几个。
