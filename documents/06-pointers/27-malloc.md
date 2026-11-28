---
title: "需要多少就申请多少"
description: "按键盘敲进来的个数申请一块内存，拿指针当数组用，最后 free 掉，也认出申请失败的样子。"
chapter: 27
order: 27
tags: [dynamic-memory, pointers]
difficulty: beginner
platform: host
c_standard: 17
---

# 需要多少就申请多少

上一章收尾我留了个问题：人数要等程序跑起来才知道，怎么办。到这儿你已经会声明指针、把地址传给函数、拿指针走过数组，也用 `sizeof` 量过东西的大小。这一章我给出答案：你按运行时才知道的个数要一块内存，你把它当数组存数、读数，你用完了再还回去。申请失败的样子，你也跑一次看。

两边的结果一样，量到的字节数会跟着机器走，我会说清自己量到多少。

## 一百个位置，是我猜的

[第 20 章](../05-arrays-text/20-arrays.md)里你读五个分数，方括号里写的就是 5。这次班级人数是你从键盘敲进来的，我写代码的时候不知道是 3 个还是 300 个。

方括号里没法写一个刚好的数，我只能猜一个够大的。我把上限写成 100，人数超过 100 的时候，程序就会把你拦下来：

```c
#include <stdio.h>

#define MAX_SCORES 100

int main(void) {
    int scores[MAX_SCORES];
    int n = 0;

    printf("这个班有几个学生？\n");
    scanf("%d", &n);

    if (n > MAX_SCORES) {
        printf("最多只能放 %d 个，多了装不下。\n", MAX_SCORES);
        return 1;
    }

    printf("输入 %d 个分数：\n", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &scores[i]);
    }

    int total = 0;
    for (int i = 0; i < n; i++) {
        total += scores[i];
    }

    printf("总分 %d\n", total);

    return 0;
}
```

文件我放在 [scores_fixed.c](../../examples/06-pointers/27-malloc/scores_fixed.c)，你编译运行，你敲 5 个分数进去。

```bash
gcc -std=c17 -Wall -Wextra scores_fixed.c -o scores_fixed
./scores_fixed
```

```text
这个班有几个学生？
5
输入 5 个分数：
88 92 79 95 61
总分 415
```

100 是我随手挑的。你把人数敲成 101，程序就会告诉你最多只能放 100 个。你猜小了，它装不下你的数。你猜大了，多出来的地方就白占着。写的上限还得在编译之前就定下来，你改一次就要重编一次。

## 跟系统要一块地方

`malloc` 是标准库里的函数，你 `include <stdlib.h>` 就能用。你给它一个字节数，它从系统那儿要来了一块内存，把那块地方的开头地址交给你。你要几个 `int`，你得把个数折成字节数，`n` 个 `int` 的字节数就是 `n * sizeof(int)`。

为什么不能直接写 4？C 的标准只保证 `int` 至少有 16 位，具体多宽得看你用的机器和编译器。我这边 `sizeof(int)` 量到 4 个字节。你把 `int` 换成 `long`，或者你换台机器，你写的 4 就对不上了。`sizeof(int)` 是编译器当场量的，你换一次类型，它就跟着换了。

`malloc` 交回的是 `void *`，它只说了“这是那块地方的开头”，没跟你说里面装什么。C 允许你把 `void *` 直接赋给 `int *`，你不用写强制转换：

```c
int n = 0;
scanf("%d", &n);

int* scores = malloc(n * sizeof(int));
```

你写的 `n * sizeof(int)` 算的是总字节数，`malloc` 要的正是字节数。`scores` 接到的是那块地方的开头地址，你按 `int` 的类型收下之后，你就能把它当数组用。你平时管这块地方叫堆。

`sizeof` 算出来的类型是 `size_t`，它是一个无符号的整数类型。你拿 `printf` 印它，用的格式是 `%zu`，写成 `%d` 印出来的数就不对了。

## 申请不到的时候

系统手里的内存不是无限的。你要的块太大了，`malloc` 就交不回地址了，它给你一个空指针 `NULL`。你不检查就往下写，程序会照着你给的地址去存数，你根本没拿到那块地方。

我拿 `SIZE_MAX` 试一次。`SIZE_MAX` 是 `size_t` 能放下的最大值，我把它除以 2，我再拿它去要内存：

```c
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    size_t bytes = SIZE_MAX / 2;

    printf("想申请 %zu 个字节\n", bytes);

    int* scores = malloc(bytes);
    if (scores == NULL) {
        printf("没申请下来，scores 是 NULL\n");
        return 1;
    }

    free(scores);

    return 0;
}
```

文件我放在 [scores_too_big.c](../../examples/06-pointers/27-malloc/scores_too_big.c)，你编译运行。

```bash
gcc -std=c17 -Wall -Wextra scores_too_big.c -o scores_too_big
./scores_too_big
```

```text
想申请 9223372036854775807 个字节
没申请下来，scores 是 NULL
```

它比我这边的内存和硬盘加起来还大得多，系统当然拿不出来。64 位机器上它印出来的数固定是 9223372036854775807，32 位机器上印出来的数会小一半，没申请下来的那一行照旧出现。

申请失败不只发生在这么离谱的数上。你一次要装几百万条记录，或者别的程序已经把内存吃得差不多，`malloc` 都可能给你交回 `NULL`。你接到地址之后要拿 `if` 判一下：

```c
if (scores == NULL) {
    printf("内存没申请下来，程序到此为止。\n");
    return 1;
}
```

## 拿指针当数组用

申请下来的地方跟数组一样，是一段连着的内存。`scores` 指着那块地方的开头，`scores[0]` 占的是开头那几个字节，`scores[1]` 就落在下一个 `int` 上了，往后的元素按 `sizeof(int)` 一个个排开。你把[第 20 章](../05-arrays-text/20-arrays.md)那段读入、打印、求和的代码搬过来，把 `int scores[5]` 换成 `malloc` 交回的 `scores`，人数从你敲的 `n` 来：

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n = 0;

    printf("这个班有几个学生？\n");
    scanf("%d", &n);

    printf("每个 int 占 %zu 个字节，%d 个一共要 %zu 个字节\n", sizeof(int), n, n * sizeof(int));

    int* scores = malloc(n * sizeof(int));
    if (scores == NULL) {
        printf("内存没申请下来，程序到此为止。\n");
        return 1;
    }

    printf("输入 %d 个分数：\n", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &scores[i]);
    }

    int total = 0;
    for (int i = 0; i < n; i++) {
        printf("第 %d 个分数是 %d\n", i + 1, scores[i]);
        total += scores[i];
    }

    printf("总分 %d\n", total);

    free(scores);
    scores = NULL;

    return 0;
}
```

文件我放在 [scores_malloc.c](../../examples/06-pointers/27-malloc/scores_malloc.c)，你编译运行，敲的还是五个分数。

```bash
gcc -std=c17 -Wall -Wextra scores_malloc.c -o scores_malloc
./scores_malloc
```

```text
这个班有几个学生？
5
每个 int 占 4 个字节，5 个一共要 20 个字节
输入 5 个分数：
88 92 79 95 61
第 1 个分数是 88
第 2 个分数是 92
第 3 个分数是 79
第 4 个分数是 95
第 5 个分数是 61
总分 415
```

你把人数换成 300，程序就跟你要 1200 个字节，它读进了 300 个分数，算完了照样印出总分。方括号里写死的上限没有了。

`scores` 的类型是 `int *`，你拿它当数组使没问题，可你别忘了它是个指针。`sizeof scores` 量到的是指针自己占的字节数，我这边量到 8 个字节。你真正要的那 1200 个字节，`sizeof` 可不会告诉你。你要知道申请了多少字节，你就得自己把 `n * sizeof(int)` 记下来。

## 用完还回去

程序最后调用了 `free(scores)`，你接着把 `NULL` 写进 `scores`。`free` 把那块地方还给了系统，系统收回去的这块地方，就能分给别的程序了。

你为什么非得还？它不挂在任何函数的身上，函数返回了它还在，你不还，它就一直被你占着。你的程序跑得越久，攒下的地方越多，能用的内存就越少。不还的后果下一章讲。

`free` 只认 `malloc` 交回的原地址。你把 `scores` 传进去，它就把整块地方一起收走了。你传 `scores + 1`，`free` 拿到的不是开头，行为就不对了。

`free` 收走了那块地方，`scores` 还留着原来的地址，那块地方已经不归你了。你再去读 `scores[0]`，读到的可能是别人的数，你的程序可能当场挂掉，也可能装成没事的样子。把 `NULL` 写进 `scores` 是常见的做法，写完之后你拿它解引用，你的程序多半会立刻崩掉，错误你一眼就能看到。

借了东西不还，你的程序一直跑下去，占的地方越来越多，这就是内存泄漏了。你把同一块地方还两次，或者你还完之后又拿旧指针去写，程序坏起来就没有规律了。

下一章我把这几类错真跑一遍，你看看它们跑起来是什么样子，也看看有什么工具能替你发现。
