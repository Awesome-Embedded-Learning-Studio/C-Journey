---
title: "循环的边界"
description: "处理循环多一次、少一次、一次都不进的情况，做出后面十几章都要用的 scores.c。"
chapter: 14
order: 14
tags: [control-flow]
difficulty: beginner
platform: host
c_standard: 17
---

# 循环的边界

一条 100 米长的小路，起点处立了头一根柱子，往后的每 10 米再立上一根，一路立到路的尽头。心算的话，您多半会拿 100 除以 10，算出来的答案是 10 根，多数人头一回都是这么算的。等真把柱子搬过去立完了，一数出来的却是 11 根，起点的那一根立在 0 米的位置上，做除法的谁都没把它算进去。

数目进了循环，就是一行条件的事，错起来偏偏最难察觉，因为程序不报一个字的错，它把全程跑完了才交数，交出来的数却是不对的。咱们就拿立柱子这件事开个头，把一个只管数柱子的小程序故意写坏一回，看看毛病长什么样，病根出在了哪一格，把它修好了，收成绩、数人数、算平均、记最高的 scores.c 也就有了底子。

动手的地方还是两步，咱们回到 c-journey 的家目录，建本章的文件夹再进去：

```bash
cd ~/c-journey
mkdir loop-bounds
cd loop-bounds
```

您做完上一章的时候，终端还停在 for-loop 的里面，回大本营靠的就是 `cd ~/c-journey`，它要是被省掉了，新建的 loop-bounds 就会落进 for-loop 的里面。

## 百米的路，11 根柱子

[fence.c](../../examples/03-control/14-loop-bounds/fence.c) 把立柱子的活儿交给了循环，meter 是当前的刻度，起步的地方是 0，每轮的间隔是 10 米，写法是咱们认识的 for：

```c
#include <stdio.h>

int main(void) {
    for (int meter = 0; meter <= 100; meter = meter + 10) {
        printf("柱子立在 %d 米\n", meter);
    }
    return 0;
}
```

把源码敲进 loop-bounds 的文件夹，您编译了再运行，数一数打印出来的行数：

```terminal 编译并运行 fence.c
$ gcc -std=c17 -Wall -Wextra fence.c -o fence
$ ./fence
柱子立在 0 米
柱子立在 10 米
柱子立在 20 米
柱子立在 30 米
柱子立在 40 米
柱子立在 50 米
柱子立在 60 米
柱子立在 70 米
柱子立在 80 米
柱子立在 90 米
柱子立在 100 米
```

打印出来的是 11 行，咱们搬柱子的时候数过的也是 11 根，两边是对上了的。多出来的那一根，就出在条件的那个等号上，`meter <= 100` 的意思是 100 米的刻度也放行，条件到了 meter 是 110 的时候才头一回不成立，循环也就是在那里才收场的。所以从 0、10、一路到 100，每个刻度都进了门，数出来的总数是 11 个。

咱们把条件改成 `meter < 100` 的写法，重新编译了再跑一遍：

```terminal 条件改成 < 以后
$ gcc -std=c17 -Wall -Wextra fence.c -o fence
$ ./fence
柱子立在 0 米
柱子立在 10 米
柱子立在 20 米
柱子立在 30 米
柱子立在 40 米
柱子立在 50 米
柱子立在 60 米
柱子立在 70 米
柱子立在 80 米
柱子立在 90 米
```

少的就是 100 米那根。`<` 和 `<=` 的差别就是一个等号，是 100 进不进得了门的事。数刻度的时候，`<= 100` 才是对的，因为 100 本身也是要立柱子的位置，数段的时候，对的就成了 `< 100`，因为从 0 到 90 的十个刻度正好是一段一段的起点。落笔的事咱们提前做，把手里的数问一遍，手上的是刻度，还是段呢？初学的循环里，边界多算一次是笔者见得最多的一种错，`<` 和 `<=` 的一步之差，落笔的时候，最值得停一停的就是它。

看完了的话，咱们把条件改回 `<=`，fence.c 的差事也就到头了，删了它还是留着，都随您高兴。

## 从 0 起数的循环，数目怎么数

C 的世界习惯从 0 数起，循环里常见的是一样的起法，咱们看一个从 0 起步的例子：

```c
#include <stdio.h>

int main(void) {
    for (int n = 0; n <= 5; n = n + 1) {
        printf("n 是 %d\n", n);
    }
    return 0;
}
```

您把源码存成了 [rounds_zero.c](../../examples/03-control/14-loop-bounds/rounds_zero.c)，跑起来的就是六轮：

```terminal 从 0 数到 5
$ gcc -std=c17 -Wall -Wextra rounds_zero.c -o rounds_zero
$ ./rounds_zero
n 是 0
n 是 1
n 是 2
n 是 3
n 是 4
n 是 5
```

数的是从 0 到 5 的话，头尾都是要算的，数出来的个数是 6，循环跑的就是 6 轮。轮数的算法不是拿 5 减 0 就完了，还得把起点的位置补上去，写成了算式就是 5 - 0 + 1。把规律推广开了的话，从 a 数到 b、两头都算的情形，轮数的算式就是 b - a + 1，咱们后面写循环的时候是绕不开它的。

两套写法咱们任挑一套，都是能用的，要避开的就是混着用。从 0 跑到 n - 1 的写法，条件配的就是 `<`。从 1 跑到 n 的写法，条件配的就是 `<=`。两套的轮数一样，跑出来的都是 n 轮。混起来的情形刚才在 fence.c 上见过了，从 0 起步配上了 `<=`，多出来的就是一根柱子，要是从 1 起步配上了 `<`，少的又是一轮。往后数组的下标从 0 起，`<` 的写法在那时候还会大量出场，现在把两套都认熟了就行。

## 循环一次都不进，统计交出什么

多一次、少一次的错法之外，还有一关是一次都不进的。咱们设一个收成绩的活儿吧，成绩是一行一个地敲，读到了 -1 就收工，-1 本身是不算成绩的，收工的时候要报出来的是人数、总分和最高的分数。count 数的是人数，sum 攒的是总分，max 记的是到目前见过的最高分，三个格子各管的是一样的事。

咱们把 stats_v1.c 敲了出来，样子是这样的：

```c
#include <stdio.h>

int main(void) {
    int score;
    int count;
    int sum;
    int max;
    int got;
    printf("请输入成绩（输入 -1 结束）：");
    while (1) {
        got = scanf("%d", &score);
        if (got != 1) {
            printf("没读到要的数，程序停下。\n");
            return 1;
        }
        if (score == -1) {
            break;
        }
        count = count + 1;
        sum = sum + score;
        if (score > max) {
            max = score;
        }
    }
    printf("人数：%d\n", count);
    printf("总分：%d\n", sum);
    printf("最高分：%d\n", max);
    return 0;
}
```

count、sum、max 三个格子声明了，值是一个都没放的。把源码敲进了 stats_v1.c 以后，咱们一上手就给它最刁的一组输入，一组什么都不收的输入，直接就把 -1 敲了进去：

```terminal stats_v1 什么都没收就收工
$ gcc -std=c17 -Wall -Wextra stats_v1.c -o stats_v1
$ ./stats_v1
请输入成绩（输入 -1 结束）：-1
人数：2004269792
总分：30344
最高分：129979488
```

打印出来的数全乱了。-1 进门就让 break 收了场，count 加一的活儿是一次都没干过的，而 count 从头到尾没存过值，printf 打出来的是格子里原本留着的数，内存里留下的旧痕迹，值是什么是没有保障的。笔者这边是 2004269792，您那边多半是别的数，每次运行的结果还不一样，这一回见到的不是 0，换台机器换个时刻就没有保证了。

::: warning 没存过值的格子，数不能用
[第 5 章](../02-data/05-variables.md)说过了，声明了没放值的变量，里面的数没有意义，当时是编译器的警告，眼前就是亲眼见到的乱数。碰上了空输入，循环是一轮都没进去的，几行打印全交给了乱数，程序也不报一个字的错。要交出去的数，值得由咱们亲手放进去才行。
:::

## 清零的位置，决定攒下的数在不在

补初值的办法好像不难，咱们把 `count = 0;` 的句子加进去就行。位置要是放错了，数照样是不对的。stats_v2.c 把清零搬进了循环体，三个格子的清零是每轮进门都来一遍的：

```c
#include <stdio.h>

int main(void) {
    int score;
    int count;
    int sum;
    int max;
    int got;
    printf("请输入成绩（输入 -1 结束）：");
    while (1) {
        count = 0;
        sum = 0;
        max = 0;
        got = scanf("%d", &score);
        if (got != 1) {
            printf("没读到要的数，程序停下。\n");
            return 1;
        }
        if (score == -1) {
            break;
        }
        count = count + 1;
        sum = sum + score;
        if (score > max) {
            max = score;
        }
    }
    printf("人数：%d\n", count);
    printf("总分：%d\n", sum);
    printf("最高分：%d\n", max);
    return 0;
}
```

源码敲进了 stats_v2.c，咱们喂的真成绩是 90 和 72：

```terminal stats_v2 收了两个成绩，报出来是 0
$ gcc -std=c17 -Wall -Wextra stats_v2.c -o stats_v2
$ ./stats_v2
请输入成绩（输入 -1 结束）：90
72
-1
人数：0
总分：0
最高分：0
```

真成绩收了两个，报出来的却是全 0。咱们拿[第 12 章](12-while.md)的跟踪表走一遍，count 的格子是这样的：

| 轮次 | 进门时 count 被清成 | scanf 读到 | 这一轮收工时 count |
| ---- | ------------------- | ---------- | ------------------ |
| 1 | 0 | 90 | 1 |
| 2 | 0 | 72 | 1 |
| 3 | 0 | -1 | 0，break，循环收场 |

跟踪表的第三轮咱们拎了出来，进门的时候把 count 抹回了 0，读到的又是 -1，break 把循环收了场，前两轮攒下的数全在进门的时候没了，sum 和 max 走的是同一个命运。清零属于循环三样东西里的“开始前的准备”，准备是只该做一次的，放进了循环体，就成了每轮都重来一遍的动作。

笔者自己在这上头栽过一回。scores.c 的前身刚写成了，清零放的就是循环体里，喂了三个真成绩，报出来的是三个 0，对着屏幕把三行输出看了好几遍，才想起清零是每轮进门都来一遍的动作。

修法是咱们把清零搬回循环的外面，搬完了顺手把值写进了声明行，一句顶了两句：

```c
#include <stdio.h>

int main(void) {
    int score;
    int count = 0;
    int sum = 0;
    int max = 0;
    int got;
    printf("请输入成绩（输入 -1 结束）：");
    while (1) {
        got = scanf("%d", &score);
        if (got != 1) {
            printf("没读到要的数，程序停下。\n");
            return 1;
        }
        if (score == -1) {
            break;
        }
        count = count + 1;
        sum = sum + score;
        if (score > max) {
            max = score;
        }
    }
    printf("人数：%d\n", count);
    printf("总分：%d\n", sum);
    printf("最高分：%d\n", max);
    return 0;
}
```

stats_v3.c 是存好了的，咱们把刚才的同一组输入再喂一遍：

```terminal stats_v3 人数、总分、最高分都对了
$ gcc -std=c17 -Wall -Wextra stats_v3.c -o stats_v3
$ ./stats_v3
请输入成绩（输入 -1 结束）：90
72
-1
人数：2
总分：162
最高分：90
```

2 个人、162 分、最高的 90，咱们要的数是对上了的。空输入的情形再试一回，直接就把 -1 敲了进去：

```terminal stats_v3 空输入
$ ./stats_v3
请输入成绩（输入 -1 结束）：-1
人数：0
总分：0
最高分：0
```

空输入咱们也试了一回，交出来的就是循环外备好的初值，报出来的是 0 个人、0 分。空输入报出来的 0 是个合理的数。初值放哪想清楚了，最空的情形下程序也是站得住的。

max = 0 的放法能行，靠的是咱们收的成绩不会是负数，成绩的范围是 0 到 100，0 当了起点，负数是一个都挤不进来的。要是收的数可能是负的呢，比如温度之类的数，max = 0 就把负数全压住了，放的就得是一个更小的数，或者放读到的头一个成绩。前提变了的话，初值也就跟着变了。

stats_v1.c、stats_v2.c、stats_v3.c 是咱们摆出来看位置差别的，看完了就可以删了，stats_v3.c 的骨架马上要接着用。

## break 跳出整个循环，continue 跳过一轮

break 在[第 12 章](12-while.md)出过场了，咱们配着 `while (1)` 用过它。它的落点是值得单独看一眼的：

```c
#include <stdio.h>

int main(void) {
    int n;
    for (n = 1; n <= 5; n = n + 1) {
        if (n == 3) {
            break;
        }
        printf("n 是 %d\n", n);
    }
    printf("循环后面，n 是 %d\n", n);
    return 0;
}
```

源码存成了 [break_demo.c](../../examples/03-control/14-loop-bounds/break_demo.c)，咱们跑了一遍：

```terminal break 在 3 的地方收场
$ gcc -std=c17 -Wall -Wextra break_demo.c -o break_demo
$ ./break_demo
n 是 1
n 是 2
循环后面，n 是 3
```

n 走到 3 的那一轮，break 把循环当场收了场，落点落在了花括号的外面，咱们在输出里看到的正是这个样子。循环收在 n 是 3 的地方，第三格的 `n = n + 1` 没来得及跑，break 的脚步是比它急的。

continue 是本章新出场的，咱们要看的是它的落点，收场的事是轮不到它的，跳过去的只是一轮里剩下的活儿：

```c
#include <stdio.h>

int main(void) {
    int n;
    for (n = 1; n <= 5; n = n + 1) {
        if (n == 3) {
            continue;
        }
        printf("n 是 %d\n", n);
    }
    printf("循环后面，n 是 %d\n", n);
    return 0;
}
```

源码存成了 [continue_demo.c](../../examples/03-control/14-loop-bounds/continue_demo.c)，咱们跑了一遍：

```terminal continue 跳过了 3 那一轮
$ gcc -std=c17 -Wall -Wextra continue_demo.c -o continue_demo
$ ./continue_demo
n 是 1
n 是 2
n 是 4
n 是 5
循环后面，n 是 6
```

n 到了 3 的时候，printf 被跳过了，别的活儿是照旧的，`n = n + 1` 照样地执行，所以 4、5 都在，咱们在收场的输出里看到的 n 是 6。

::: warning while 里用 continue，改变容易被跳过去
for 的第三格不在循环体里，continue 是跳不掉它的。while 的身上没有三格，改变多半写在了循环体末尾，continue 一跳嘛，把末尾的改变也跳了过去，n 就停在原地不动了，条件就永远成立了，循环就出不来了，收场的办法就只剩 ++ctrl+c++ 了。把 for 改写成 while 的活儿，[第 13 章](13-for.md)是练过互改的，您改的时候，这里的留神是少不了的。
:::

## 里外两层一起收场，举一面旗

[第 13 章](13-for.md)留的话头就是它，里层的 break 只收里层，外层是接着跑的，里外两层一起收场怎么办呢？乘法表是现成的，咱们拿它试一下，里外两层把 1 到 5 的乘法挨个算过去，想停在头一个乘积超过 10 的地方：

```c
#include <stdbool.h>
#include <stdio.h>

int main(void) {
    bool found = false;
    for (int a = 1; a <= 5; a = a + 1) {
        for (int b = 1; b <= 5; b = b + 1) {
            if (a * b > 10) {
                printf("%d 乘 %d 第一次超过 10\n", a, b);
                found = true;
                break;
            }
            printf("%d × %d = %d\n", a, b, a * b);
        }
        if (found) {
            break;
        }
    }
    printf("两层循环都停了。\n");
    return 0;
}
```

源码存成了 [nested_flag.c](../../examples/03-control/14-loop-bounds/nested_flag.c)，咱们跑了一遍：

```terminal 一面旗收住两层循环
$ gcc -std=c17 -Wall -Wextra nested_flag.c -o nested_flag
$ ./nested_flag
1 × 1 = 1
1 × 2 = 2
1 × 3 = 3
1 × 4 = 4
1 × 5 = 5
2 × 1 = 2
2 × 2 = 4
2 × 3 = 6
2 × 4 = 8
2 × 5 = 10
3 × 1 = 3
3 × 2 = 6
3 × 3 = 9
3 乘 4 第一次超过 10
两层循环都停了。
```

轮到 3 × 4 的那一轮，乘积 12 超过了 10，打印的那一句就是“3 乘 4 第一次超过 10”，found 存入了 true，里层 break 了。外层剩下的活儿只有 `if (found)` 一句，旗是举着的，外层也 break 了，两层就一起收了场，咱们要的正是这个效果。

办法用的是一面旗，咱们从 bool found 看起。bool found 是在循环的外面备好的，放的是 false。里层发现了该停的事，把旗举了起来，跟着执行了 break。外层在里层的后面看一眼旗，旗是举着的就跟着 break。break 只收它所在的层，捎消息的差事得交给一个变量，[第 11 章](11-conditions.md)的 bool 在这儿正好派上了用场。

## 少了哪一轮，把 n 打出来看

循环打算印的是 10 轮，咱们跑起来数一数：

```c
#include <stdio.h>

int main(void) {
    int n;
    for (n = 1; n < 10; n = n + 1) {
        printf("第 %d 轮\n", n);
    }
    return 0;
}
```

源码敲进了 offby_buggy.c，咱们编译了也运行了：

```terminal offby_buggy 只印了九轮
$ gcc -std=c17 -Wall -Wextra offby_buggy.c -o offby_buggy
$ ./offby_buggy
第 1 轮
第 2 轮
第 3 轮
第 4 轮
第 5 轮
第 6 轮
第 7 轮
第 8 轮
第 9 轮
```

输出数了一遍，咱们看到的是 1 到 9 的九轮，少的是一轮。源码也对着看了一遍，`for (n = 1; n < 10; n = n + 1)` 每个字都是认识的，毛病就是看不出来的。靠猜是不行的，用[第 12 章](12-while.md)的老办法，把格子搬到亮的地方，在 `return 0;` 的前面加一句，把循环收场以后的 n 打出来：

```c
printf("循环收场的时候，n 是 %d\n", n);
```

您加完另存成了 offby_probe.c（另存的，别覆盖了原文件），重跑了以后，屏幕上打出来的是：

```terminal 探针版看收场时候的 n
$ gcc -std=c17 -Wall -Wextra offby_probe.c -o offby_probe
$ ./offby_probe
第 1 轮
第 2 轮
第 3 轮
第 4 轮
第 5 轮
第 6 轮
第 7 轮
第 8 轮
第 9 轮
循环收场的时候，n 是 10
```

探针打出来的 n 是 10，咱们一看就明白了，n 加到了 10 以后，条件 `n < 10` 头一回不成立了，循环把 10 拦在了门外，少的就是 n 等于 10 的一轮。收尾的两行添进了跟踪表，看得就更清楚了：

| n 的值 | n < 10 成立吗 | 发生的事 |
| ------ | ------------- | -------- |
| 9 | 成立 | 印第 9 轮，n 加到 10 |
| 10 | 不成立 | 循环收场，n 停在 10 |

条件改成了 `<=`，这就是咱们要的修法了：

```c
#include <stdio.h>

int main(void) {
    int n;
    for (n = 1; n <= 10; n = n + 1) {
        printf("第 %d 轮\n", n);
    }
    printf("循环收场的时候，n 是 %d\n", n);
    return 0;
}
```

修好的源码咱们存成了 offby_fixed.c：

```terminal 修好以后十轮齐了
$ gcc -std=c17 -Wall -Wextra offby_fixed.c -o offby_fixed
$ ./offby_fixed
第 1 轮
第 2 轮
第 3 轮
第 4 轮
第 5 轮
第 6 轮
第 7 轮
第 8 轮
第 9 轮
第 10 轮
循环收场的时候，n 是 11
```

把输出数完了，咱们要的十轮是齐的。收场的时候，n 上的数是 11，第 10 轮跑完了以后，n 加到了 11，`11 <= 10` 就不成立了，循环也就在这里收了场。printf 是没有换过的，放在的位置不一样的话，看到的值也不同，收场时的 n 总是头一个被条件拦下的数。

查毛病的路数就一句，咱们疑心的格子是哪一个，打出来的就是哪一个。塞进循环体的 printf，看的是每一轮怎么走，放在循环后面的 printf，看的是收场时候的值。次数不对的毛病，放在后面的写法往往就够定位了。

## scores.c，边读边统计

接下来是正事了。stats_v3.c 的骨架已经能收成绩、数人数、攒总分、记最高分，往 scores.c 长的路上，成绩的范围还没有人把关，平均分的事也还没有着落，咱们这就一样一样地补。

平均分是值得单独看一眼的，它的身上藏着一个险处。咱们把 stats_v3.c 的骨架拿过来，average 也加上了，提示行也添上了 0 到 100，算平均的句子直接写，不去管 count 的值是多少：

```c
#include <stdio.h>

int main(void) {
    int score = 0;
    int count = 0;
    int sum = 0;
    int max = 0;
    int got = 0;
    double average;
    printf("请输入成绩（0 到 100，输入 -1 结束）：");
    while (1) {
        got = scanf("%d", &score);
        if (got != 1) {
            printf("没读到要的数，程序停下。\n");
            return 1;
        }
        if (score == -1) {
            break;
        }
        if (score < 0 || score > 100) {
            printf("成绩要在 0 到 100 之间，这一个数不算。\n");
            continue;
        }
        count = count + 1;
        sum = sum + score;
        if (score > max) {
            max = score;
        }
    }
    average = (double)sum / count;
    printf("人数：%d\n", count);
    printf("平均分：%.1f\n", average);
    printf("最高分：%d\n", max);
    return 0;
}
```

这里的范围检查已经加上了，`score < 0 || score > 100` 是[第 10 章](10-if-else.md) grade.c 用过的条件，出了范围的数提示一句以后 continue，统计的活儿就跳了过去。源码敲进了 scores_naive.c，咱们试的还是空输入：

```terminal 平均分没设防，空输入交出 -nan
$ gcc -std=c17 -Wall -Wextra scores_naive.c -o scores_naive
$ ./scores_naive
请输入成绩（0 到 100，输入 -1 结束）：-1
人数：0
平均分：-nan
最高分：0
```

-nan 是咱们头一回见面的，sum 和 count 都是 0 的情形，0 除以 0 是没有答案的，浮点的世界给没有答案的算式备了一个专门的值，值的名字叫 nan，它的意思是“不是数”，printf 把它打成了 -nan，前头的负号只是打印的样子，不用管也就是了。这一回印出的 -nan，是笔者的机器加 gcc 13 给的样子，按 C 标准的话，除以零的结果是没有定义的，换了环境就得另看，整数除以零的时候连这个值都没有。[第 6 章](../02-data/06-types.md)见过浮点数存不准的一面，nan 是它的另一面。count 是 0 的情形，除法的步骤得绕开，不然人数是 0 的成绩单会交出一个不是数的平均分。

scores.c 把设防加上了，咱们看它的全貌：

```c
#include <stdio.h>

int main(void) {
    int score = 0;
    int count = 0;
    int sum = 0;
    int max = 0;
    int got = 0;
    double average = 0.0;
    printf("请输入成绩（0 到 100，输入 -1 结束）：");
    while (1) {
        got = scanf("%d", &score);
        if (got != 1) {
            printf("没读到要的数，程序停下。\n");
            return 1;
        }
        if (score == -1) {
            break;
        }
        if (score < 0 || score > 100) {
            printf("成绩要在 0 到 100 之间，这一个数不算。\n");
            continue;
        }
        count = count + 1;
        sum = sum + score;
        if (score > max) {
            max = score;
        }
    }
    if (count > 0) {
        average = (double)sum / count;
    }
    printf("人数：%d\n", count);
    printf("平均分：%.1f\n", average);
    printf("最高分：%d\n", max);
    return 0;
}
```

把源码存成了 [scores.c](../../examples/03-control/14-loop-bounds/scores.c)，咱们跟 scores_naive.c 一比，多的是一道 `if (count > 0)`，count 是 0 的情形，除法就整个跳过了，average 顶着声明时的 0.0 交出去。`(double)sum` 是[第 7 章](../02-data/07-expressions.md)的强制转换，sum 和 count 的类型都是 int，直接除的话，扔掉的就是小数部分，把它转成了 double，除出来的数才带着小数。

scores.c 手上的六个格子是各管一样事的，咱们一个个过，score 装的是当前读到的数，count 数的是人数，sum 攒的是总分，max 记的是最高分，average 放的是平均分，got 接的是 scanf 的返回值。初值全在循环的外面备好了，score 和 average 也给了值，因为空输入的时候它们要照原样交出去。

实跑的活儿咱们来几组，对的时候照的是输出的样子：

```terminal 收三个成绩
$ gcc -std=c17 -Wall -Wextra scores.c -o scores
$ ./scores
请输入成绩（0 到 100，输入 -1 结束）：90
85
76
-1
人数：3
平均分：83.7
最高分：90
```

90、85、76 加起来的和是 251，251 除以 3 的结果是 83.66…，`%.1f` 把它打成了 83.7，咱们手算的也是这个数。第二组混进一个出了范围的 200：

```terminal 混进一个 200
$ ./scores
请输入成绩（0 到 100，输入 -1 结束）：90
200
成绩要在 0 到 100 之间，这一个数不算。
85
76
-1
人数：3
平均分：83.7
最高分：90
```

喂进去的 200，过范围检查的时候被拦下了，咱们看到提示打完了就 continue，统计是一点没沾它的边的，结果和上一组是一模一样的。第三组试的是空输入：

```terminal 什么都不收，直接 -1
$ ./scores
请输入成绩（0 到 100，输入 -1 结束）：-1
人数：0
平均分：0.0
最高分：0
```

count 是 0 的情形，平均分的步骤整个跳过了，咱们看到的就是初值 0.0 而不是 -nan。第四组喂的是字母：

```terminal 喂一个字母
$ ./scores
请输入成绩（0 到 100，输入 -1 结束）：90
abc
没读到要的数，程序停下。
$ echo $?
1
```

咱们喂的 90 是收下了的，轮到了 abc 的时候，scanf 就认不出了，got 就不是 1 了，进门的第一道检查把它拦下了，提示完就执行了 `return 1;`。echo $? 打出来的就是 1，退出码和[第 9 章](../02-data/09-check-input.md)看的对上了。

scores_naive.c 是咱们拿来看 -nan 的。scores.c 的输出格式就照上面实跑的样子固定下来，后面拿它开刀的章（第 19 章要把它改成函数版）会拿同一组输入逐字比对，格式的每一处都动不得。scores.c 是留着的，往后的十几章都要接着改它。

## 把 1 到 100 加一遍，再故意错一次边界

从 1 加到 100 的总和，高斯的算法是头尾配对，算出来的答案是 5050。循环算的版本咱们也来一遍，再把边界故意地写坏一次，差了多少，由您亲眼来验一验。

[ex1_sum_to_100.c](../../examples/03-control/14-loop-bounds/ex1_sum_to_100.c) 是咱们新建的，for 的 n 从 1 跑到 100，条件写的就是 `<=`，sum 是从 0 起攒的：

```c
#include <stdio.h>

int main(void) {
    int n;
    int sum = 0;
    for (n = 1; n <= 100; n = n + 1) {
        sum = sum + n;
    }
    printf("总和是 %d\n", sum);
    return 0;
}
```

编译过了就运行，和手算的数对一对。然后把条件改成了 `n < 100`，重新编译了再跑一遍，看看差出来的数是多少，少的是哪一次加法呢，您想一想。试完了的话，把条件改回了原样。

::: details 参考答案
您跑正确版的话，打出来的是：

```text
总和是 5050
```

条件改成了 `n < 100` 以后，[ex1_wrong.c](../../examples/03-control/14-loop-bounds/ex1_wrong.c) 就是坏掉的版本，您看到的是：

```text
总和是 4950
```

咱们数出来的差是 100，少的正是 n 等于 100 的一次加法，和 fence.c 少掉的柱子是同一回事，条件把最后一个数拦在了门外。
:::

## 单元三自查

单元三的路是从 if 走到两层循环的，咱们走完了的话，下面的题就是收尾的活儿。每题给的输入和预期输出都写好了，答案文件都在本章的示例目录里，拷进了 loop-bounds 里编译，答案是能对上的。

### 分档的程序，90 和 89 各落哪一档

您把 [ex2_grade_check.c](../../examples/03-control/14-loop-bounds/ex2_grade_check.c) 拷进了 loop-bounds，编译过了以后，输入的是 90，第二回输入的是 89。两个数各走到了哪个分支呢，A 的门槛含不含 90？想清楚了再跑。

::: details 参考答案
咱们拿 90 的判断来看，`score >= 90` 是成立的，走的是等级 A，所以 A 的门槛含 90，A 的范围就是 90 到 100。89 是进不了 A 的门的，`score >= 80` 是成立的，走的是等级 B。两次预期的输出是：

```text
等级 A
```

```text
等级 B
```

:::

### 出了范围的 200 走到哪一步

您用的还是 ex2_grade_check.c，输入的是 200。程序走到了哪个分支呢，退出码是几呢？

::: details 参考答案
咱们是分开看条件的，`score < 0` 是不成立的，`score > 100` 是成立的，`||` 两边是一边真就整句真的，范围检查把它拦下了，打印完就执行了 `return 1;`。预期的输出是：

```text
成绩要在 0 到 100 之间，程序停下。
```

您拿 echo $? 查一下的话，打出来的就是 1。
:::

### 偶数打印到 10，收场时数到了几

您把 [ex3_even_while.c](../../examples/03-control/14-loop-bounds/ex3_even_while.c) 拷了进来，输入的是 10。打印出来的是哪几个数呢？循环收场的时候，number 停在了几上？条件里写的是 `<=`，把 12 的情形也想一遍再跑。

::: details 参考答案
咱们看 number 的走法，它是从 2 起步的，每轮加的是 2，条件 `number <= limit` 让 10 进得了门，12 是进不了的。预期的输出是：

```text
2
4
6
8
10
循环收场，number 是 12
```

收场的时候，number 停下的地方是 12，咱们熟悉的规律又应验了，它是头一个被条件拦下的数。
:::

### 三行方阵的两层循环

您把 [ex4_square_for.c](../../examples/03-control/14-loop-bounds/ex4_square_for.c) 拷了进来，输入的是 3。屏幕上打出来的是什么样子呢？里层的循环跑几轮，外层的轮数又是几呢？

::: details 参考答案
外层管的是行，里层管的是列，咱们在屏幕上看到的是 3 行、每行 3 个星的样子，里层整个跑下来的轮数是 3 × 3 共 9 轮，外层跑的是 3 轮。预期的输出是：

```text
***
***
***
```

:::

### && 的右边，哪几回喊出声

您把 [ex5_short_circuit.c](../../examples/03-control/14-loop-bounds/ex5_short_circuit.c) 拷了进来，输入的是 76，第二回换成了 60，第三回换的是 50。&& 和 || 的右边各站着一个会喊话的 witness，三回跑下来的话，右边的喊声各印了没有呢？哪几回是左边一个人就把结果定下来的呢？想清楚了再跑。

::: details 参考答案
咱们按 && 的大门看，76 和 60 的左边 `score >= 60` 都是成立的，结果还得问右边，witness 就被叫到了，喊声印了出来。50 的左边不成立，左边把结果定成了假，右边连被叫的机会都没有，这正是[第 11 章](11-conditions.md)讲过的短路。|| 的脾气又不一样，左边不成立的时候才轮到右边说话，所以 76 和 60 的喊声也出了口，50 的左边 `score < 60` 成立，右边就省掉了。76 和 60 的两回输出是：

```text
请输入成绩：76
&& 这一关开始。
右边跑过了。
及格，两关都过了。
|| 这一关开始。
右边跑过了。
这一关过去了。
```

```text
请输入成绩：60
&& 这一关开始。
右边跑过了。
及格，两关都过了。
|| 这一关开始。
右边跑过了。
这一关过去了。
```

咱们把输入 50 的场面录了出来，两声喊都没有了：

```terminal 输入 50，右边一声都没喊
$ ./ex5_short_circuit
请输入成绩：50
&& 这一关开始。
不及格。
|| 这一关开始。
这一关过去了。
```

:::

### 混进 101 的成绩单

您把 scores.c 拷了进来，按顺序把 88、92、59、101、-1 喂了进去。三行的报告里，人数、平均分、最高分各是多少呢？101 是去了哪儿呢？

::: details 参考答案
咱们对 101 的去向是有答案的，它过范围检查的时候被拦下了，是不算进统计的，算进统计的是 88、92、59 三个人，总分的和是 239，239 除以 3 的结果是 79.66…，`%.1f` 把它打成了 79.7。预期的输出是：

```text
成绩要在 0 到 100 之间，这一个数不算。
人数：3
平均分：79.7
最高分：92
```

:::

scores.c 是留不住成绩的，一组数算完了，count、sum、max 交出去的只是数出来的结果。您回头想再看一眼刚才输入的那几个成绩，程序里是找不着的，收进来的数是过一遍就扔的。
