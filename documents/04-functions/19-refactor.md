---
title: "把已有程序改成函数版"
description: "从第 14 章的 scores.c 出发，一次只挪一段，把判断和统计的活儿分给五个小函数，四组输入跑下来输出逐字不变。"
chapter: 19
order: 19
tags: [functions]
difficulty: beginner
platform: host
c_standard: 17
---

# 把已有程序改成函数版

[讲循环边界的那一章](../03-control/14-loop-bounds.md)攒出来的 scores.c，您是见过它的样子的，main 把四样活儿挤在了一个函数里：读数的 scanf，拦越界的判断，更新人数、总和、最高分的加法，还有算平均分、印三行报告的 printf。

毛病是跟着挤来的：报告想改一行的印法，眼睛得从 scanf 一路看到末尾的 printf，谁的格子归谁管、谁的数据谁在动，咱们读到一半就得回头翻。四样活儿各有各的边界，咱们把它们一段一段挪进有名字的小函数，main 里剩下读数、收数、外加对几个函数的调用。不过光挪不算完，挪完了一段就得编译、重跑，拿原来的输出比对，差了一个字都不算过。

您那边的终端多半还停在上一章的子文件夹里，回程的路数照旧：回到c-journey 的根目录，建本章要用的文件夹 refactor，cd 进了 refactor，再把 scores.c 复制了一份过来，复制出来的叫 scores_before.c，往后当底的就是它。

```bash
cd ~/c-journey
mkdir refactor
cd refactor
cp ../loop-bounds/scores.c scores_before.c
```

## 改之前留证据

改之前的证据得留好，回头比对的全部本钱就在这儿：固定的四组输入，请您喂给 scores_before.c 一遍，屏幕上印的每一行都原样抄下来。这四组是挑过的，正常的、越界的、空手来的、读不出的各占一样，程序里的四条路各走了一回。

编译用的还是老三样，编完了屏幕上干干净净，第 1 组请您喂三个正常成绩加一个 -1：

```terminal
$ gcc -std=c17 -Wall -Wextra scores_before.c -o scores_before
$ ./scores_before
请输入成绩（0 到 100，输入 -1 结束）：90
85
76
-1
人数：3
平均分：83.7
最高分：90
```

第 2 组混了个 200 进去，您就看越界的数拦不拦得住：

```terminal
$ ./scores_before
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

第 3 组请您空着手来，敲进去的只有收工用的 -1：

```terminal
$ ./scores_before
请输入成绩（0 到 100，输入 -1 结束）：-1
人数：0
平均分：0.0
最高分：0
```

第 4 组请您喂完 90 以后改敲字母 abc，程序读不到要的数了：

```terminal
$ ./scores_before
请输入成绩（0 到 100，输入 -1 结束）：90
abc
没读到要的数，程序停下。
$ echo $?
1
```

笔者在末尾补了一行 `echo $?`，它印的是上一个命令留下的退出码，这一路走的是 `return 1`，所以屏幕上是 1。

上面四张卡就是 scores_before.c 的底，咱们每搬完一段都回来对一回，对上了才往下搬。

## 一次只挪一段

每一段走的都是同一条路：那段活儿挪进了函数，main 里的原句换成对它的调用，编译完了跑一回，拿 diff 跟留底的输出比一回。diff 是逐字比较两个文件的命令，比的两个文件一个字不差的时候它什么都不印，所以空空的输出就是一样的意思。这样的 diff 是笔者的存档办法：四组输入每跑一回，笔者把输出存一份，改之前的输出存成了 before-1.txt，改过之后存的是 after-1.txt，比对用的命令就是 `diff before-1.txt after-1.txt` 这个样子。存档是笔者的功课，您不用做这一步，每挪完一段就对着第一节的四张卡看一遍，就是一样的比法。

挪的照旧是最好认的一段：循环外头的那三行 printf，连着算平均分的活儿，一起打包成了 print_report，参数要的是人数、总和、最高分，平均分的算法也跟着搬了进去，main 的末尾就剩一句 `print_report(count, sum, max);`。这样的路数第 15 章的练习走过一回（[讲为什么要写函数的那一章](15-why-functions.md)），不过那回只挪一段，这回是连挪了四段，咱们每挪完一段就跑一回四组输入，拿输出的字跟留底逐字比对，一行的原样都不能动。scores_before.c 是留了底的原件，咱们把动手的拷贝另存一份（`cp scores_before.c scores.c`），存成了 scores.c，往后的刀都落在 scores.c 上，scores_before.c 从此就不动了。

第二段挪的是最高分：main 里的三行 if 换成了一句 `max = max_of(max, score);`，用的就是第 16 章练习里那个 max_of（[讲参数的那一章](16-parameters.md)），两个数里挑大的交回去。第 16 章练它的时候说过往后有大用，这儿就是兑现的地方了，代码跟那边的答案逐字同款，就不重贴了。笔者把 max 从 0 起步的写法留了下来，成绩没有负的，头一个合法成绩一来就把它顶了起来，空输入的时候印 0，跟原版印的对得上。

第三段是两个加法的活儿：人数加一收进了 `updated_count`，总和累加收进了 `updated_sum`，两个函数的 return 各占一行，交回去的都是算完的新值，咱们把 main 里对应的两行换成了 `count = updated_count(count);` 和 `sum = updated_sum(sum, score);`。

第四段挪的是合法性判断：原来的 `if (score < 0 || score > 100)` 收进了 `int score_ok(int score)`，在 0 到 100 之间的时候它交回 1，出了范围的交回 0，main 里的写法换成了 `if (!score_ok(score))`，开头的感叹号把交回来的值取了反，不合法的才轮得到印那句警告。感叹号取反是您在第 11 章用过的路数（[讲条件写法的那一章](../03-control/11-conditions.md)），这儿不算什么新东西。

四段都搬完了，main 里剩下的只有读数、收数、三个接值的调用，加上末尾的那一句 print_report。改好的 scores.c 全文在这儿，跟示例目录里的 [scores.c](../../examples/04-functions/19-refactor/scores.c) 逐字一样，您照着敲一份，或者对照着检查自己的也行：

```c
/* 成绩单程序的函数版：判断和统计的活儿分给了五个小函数，main 只管读数和收值 */
#include <stdio.h>

int score_ok(int score) {
    if (score >= 0 && score <= 100) {
        return 1;
    }
    return 0;
}

int updated_count(int count) {
    return count + 1;
}

int updated_sum(int sum, int score) {
    return sum + score;
}

int max_of(int a, int b) {
    if (a >= b) {
        return a;
    }
    return b;
}

void print_report(int count, int sum, int max) {
    double average = 0.0;
    if (count > 0) {
        average = (double)sum / count;
    }
    printf("人数：%d\n", count);
    printf("平均分：%.1f\n", average);
    printf("最高分：%d\n", max);
}

int main(void) {
    int score = 0;
    int count = 0;
    int sum = 0;
    int max = 0;
    int got = 0;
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
        if (!score_ok(score)) {
            printf("成绩要在 0 到 100 之间，这一个数不算。\n");
            continue;
        }
        count = updated_count(count);
        sum = updated_sum(sum, score);
        max = max_of(max, score);
    }
    print_report(count, sum, max);
    return 0;
}
```

编完了再跑，喂的还是第一节那四组输入，您拿新的输出跟第一节的四张卡一张一张地对：

```terminal
$ gcc -std=c17 -Wall -Wextra scores.c -o scores
$ ./scores
请输入成绩（0 到 100，输入 -1 结束）：90
85
76
-1
人数：3
平均分：83.7
最高分：90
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
$ ./scores
请输入成绩（0 到 100，输入 -1 结束）：-1
人数：0
平均分：0.0
最高分：0
$ ./scores
请输入成绩（0 到 100，输入 -1 结束）：90
abc
没读到要的数，程序停下。
```

比对笔者跑全了，四组各比了一回，四组合到一处又比了一回（`diff before-all.txt after-all.txt`），回回都是空的，空的就是一样，五个小函数换回来的报告，跟原来那个大 main 印的完全是一份。

## 统计变量怎么传

统计的三个函数都是只收值、交值的主儿，count、sum、max 的更新全靠 main 的格子自己接：`count = updated_count(count);` 把函数交回来的新数，用 = 存进 count 自己的格子里。函数收到的参数是拷贝，函数里改的只是手里的拷贝，main 里的原件动都不动，这是第 16 章实测过的。不信的话您把 `updated_count` 里的 return 改成 `return 99;` 跑一回，main 里接到的马上就歪了。

想在同一个函数里把三样一起改掉的话，眼下的路子还够不着，想让函数直接动 main 里的格子，得等讲结构体和指针参数的那两章（[讲结构体的那一章](../05-arrays-text/23-structs.md)、[讲指针参数的那一章](../06-pointers/26-pointer-parameters.md)），到了那儿，您就能让函数把外面的格子直接改了。

单查的法子第 18 章练过了（[讲单查函数的那一章](18-check-one-function.md)）：咱们写一个连 scanf 都不用碰的小驱动，直接喂 `updated_sum(10, 20)`、`max_of(87, 95)` 这样的调用，几组数喂了下去，函数算得对不对当场就见了分晓。

## 给成绩单添一行最低分

练习的活儿是这样：给成绩单的报告添一行“最低分：”，算最低分的活儿得交给新函数，所以 min_of 也得照 max_of 的样子写一个。咱们给 main 加一个叫 min 的格子，报告函数的参数多一个，更新成绩的地方加一个小判断。

这个判断您得想清楚了再动手：min 从 0 起步的话直接拿 `min_of(min, score)` 去比，min_of 会一直把 0 留在 min 的位置上，因为 min_of 的判断是 `a <= b`，起步的 0 跟收进来的成绩比，`0 <= score` 回回都是成立的，交回来的就一直是起步的 0，有成绩的时候最低分就错成了 0。所以头一个合法成绩直接存进 min，往后才两两地比，count 刚变成 1 的那一刻，正好就是刚收下头一个成绩的时候。

您跑完了拿下面的表对答案，喂的还是第一节的四组：

| 输入 | 人数 | 平均分 | 最高分 | 最低分 |
| --- | --- | --- | --- | --- |
| 90 85 76 -1 | 3 | 83.7 | 90 | 76 |
| 90 200 85 76 -1（200 越界，不算） | 3 | 83.7 | 90 | 76 |
| 直接 -1，一个成绩都没有 | 0 | 0.0 | 0 | 0 |
| 90 然后 abc，读不到要的数 | 程序停下，退出码 1 | — | — | — |

::: details 参考答案
改的四处都在这儿了，完整的文件是示例目录里的 [ex1_scores_min.c](../../examples/04-functions/19-refactor/ex1_scores_min.c)，您拿它跟自己的 scores.c 对着看：

```c
int min_of(int a, int b) {
    if (a <= b) {
        return a;
    }
    return b;
}
```

```c
if (count == 1) {
    min = score;
} else {
    min = min_of(min, score);
}
```

print_report 的参数从三个变四个，末尾照着最高分的样子多印一行“最低分：%d”，min 也一起传了进去，您那行报告就添上了。
:::

## 单元四自查

这个单元的五道自查题在这儿了，一道题对着的就是一章，排在前头的是前四道，第 5 道就是上面的最低分练习，答案各自折进了“参考答案”，您做完再翻开对。

### 印一行期中成绩的分隔线

这道题的起点是空文件，对的是第 15 章的活儿：写一个 `void banner(void)`，印出来的东西是一行 20 个减号加一个换行，main 里怎么调是您的事，调的两回中间夹一行“期中成绩”。跑出来的样子该是下面这样，减号有几个您可以亲手数一数：

```
--------------------
期中成绩
--------------------
```

::: details 参考答案
答案的文件是 [ex2_banner.c](../../examples/04-functions/19-refactor/ex2_banner.c)，for 循环管的是那 20 个减号，末了补一个换行，跟第 15 章 [report.c](../../examples/04-functions/15-why-functions/report.c) 里 print_divider 的写法一个路数，i 的加法您用 `i = i + 1` 一步一步来。
:::

### max_of 之外再配一个 min_of

这道题的起点是空文件，max_of 的定义原样搬过来，再写一个跟它对称的 min_of：小的交回去，并列的时候交回的是前一个。87 95、92 92、78 61 这三组数您来喂进 main，每一组要印的是两行，格式跟第 16 章练习的一样、max 与 min 一人一行。并列的那一组，两个函数该给的是同一个数。

```
max_of(87, 95) 是 95
min_of(87, 95) 是 87
max_of(92, 92) 是 92
min_of(92, 92) 是 92
max_of(78, 61) 是 78
min_of(78, 61) 是 61
```

::: details 参考答案
答案的文件是 [ex3_max_min.c](../../examples/04-functions/19-refactor/ex3_max_min.c)，min_of 的判断用的是 `a <= b`，跟 max_of 的 `a >= b` 正好对称，您排出来的六次调用一人一行。
:::

### 三处同名的 level，谁遮住谁

这道题的起点是空文件，对的是第 17 章的作用域（[讲作用域的那一章](17-scope.md)）：`int level = 1` 放在全局，函数 show 里的 level 是 2，show 里再套一块、块里的 level 是 3、三处同名，里层的遮住外层的。level 的句子您要印五回，进 show 的时候一回、在最深的块里一回、出了块一回、回到 main 前后各一回，数的顺序该是 1、2、3、2、1，措辞您来定，定的跟第 17 章的例子不一样才好，不过五句的数字顺序不能变，答案版印出来的是这样：

```
main 里，level 是 1
进了 show，level 是 2
show 里最深的那块，level 是 3
深的那块收了，show 里 level 是 2
show 回去了，main 里 level 是 1
```

::: details 参考答案
答案的文件是 [ex4_shadow.c](../../examples/04-functions/19-refactor/ex4_shadow.c)，三处 level 各归各的块管，最深那块收了以后，show 里的 level 又露了回来，等它回了全局 level 还是 1，您数一数正是 1、2、3、2、1。
:::

### 给 average 配一个能抓错的驱动

这道题的起点是空文件，对的是第 18 章的单查：average 沿用第 16 章练过的样子，只是精简了，收的是总和与人数，count 是 0 的时候交回 0.0，不然的话交回 `sum * 1.0 / count`。驱动还是定数对答案的路子，咱们写一个 `check_average(int sum, int count, double got, double expected)`，算出来的跟期望的不一样才出声，出声了还要交回一个数，对的交回 0，错的交回 1，查了几回、错了几处，计数器是搁在 main 里记的。您往 main 里放三组检查：`average(0, 0)`、`average(0, 6)`、`average(180, 3)`，期望的数依次是 0.0、0.0、60.0，全过的话印一句“3 项检查都过了。”，收场的退出码是 0。

答案交了还不算完：把好版的 average 改坏一回，除数改成了 `count - 1`，其余的地方一个字都不动，驱动里的三组检查原样留着。跑坏版的时候您留意看头两组，头两组是压不出这个错的，空表走的是 count == 0 的提前返回，全零的分子是 0，两回都过了，真正把坏 average 揪出来的是第三组。

```
3 项检查都过了。
```

```
average(180, 3) 算出来 90.0，期望 60.0
3 项检查里有 1 项不对。
```

::: details 参考答案
好版的答案在 [ex5_average_driver.c](../../examples/04-functions/19-refactor/ex5_average_driver.c)，坏版住在隔壁的 [ex5_average_broken.c](../../examples/04-functions/19-refactor/ex5_average_broken.c)，两个文件只差 average 里的一行。有错的收尾也定好了，印的末行是一句总数，您跑完坏版看到的退出码是 1。
:::

scores.c 到这儿是好用了，不过[讲循环边界的那一章](../03-control/14-loop-bounds.md)末尾提过的旧局限还在：它手里只有 count、sum、max 这几个格子，一组数算完了、报告也印了，中间收进来的 90、85、76 就没了去处，您回头想再看一眼，程序里还是没有存它们的地方。
