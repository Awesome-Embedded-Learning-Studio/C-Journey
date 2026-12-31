---
title: "计数循环"
description: "写 for 和两层循环，把九九乘法表排齐印出来，还能把收不上数就停的输入检查改成一问再问。"
chapter: 13
order: 13
tags: [control-flow]
difficulty: beginner
platform: host
c_standard: 17
---

# 计数循环

咱们要印的是一张九九乘法表的方阵：每行的格子放九个积，九行走完了才算一张整表，格子的宽窄还得对得齐。手敲八十一个 printf 当然干不来，循环天生就是干这个的，不过光有 while 还欠些火候：数数的活儿，开始前的准备、继续的条件、每轮的改变散在三处，哪一处改漏了，编译器都是一声不吭的，程序就原地打转了。C 语言给数数的循环备了一个专用的写法，它的关键字是 for，开场要办的事全收进一对括号里。

[上一章](12-while.md)的 count_up.c 和 add_while.c 是现成的底子，咱们把它们改成 for 版，跑出来的输出要一个字都不变。一层循环改完了，再上两层的：乘法表得一行一行地走，一行里又一格一格地走，外层的循环管行，里层的管格子。章末还有[讲输入检查的那一章](../02-data/09-check-input.md)留的旧话要接：程序收不上数的时候，不再是停下来的老路，改成一问再问的路数，问到收着对的数为止。卡片是笔者在 Ubuntu 24.04 的 gcc 13.3.0 里录的，跟您装的是同一套环境。

## 数数的三样东西，搬进一行括号

for-loop 是本章的家，mkdir 和 cd 您已经练熟了。您做完上一章的时候终端还待在 while-loop 里，回程的 cd 不能省，省了文件夹就建进上一章的里面去了。count_up.c 和 add_while.c 还住在隔壁的 while-loop 里，请您把两份都拷过来当底子，重敲的工夫就省下了。

```bash
cd ~/c-journey
mkdir for-loop
cd for-loop
cp ../while-loop/count_up.c ../while-loop/add_while.c .
```

咱们头一个改的是 [count_up.c](../../examples/03-control/13-for/count_up.c)。count_up.c 里装 1 的动作，这一回搬进了括号，声明就留在了循环外头，这么改的缘由下一节讲。循环体是一个字都没动的，改完了是下面的样子：

```c
#include <stdio.h>

int main(void) {
    int number;
    for (number = 1; number <= 5; number = number + 1) {
        printf("number 是 %d\n", number);
    }
    printf("循环收场，number 是 %d\n", number);
    return 0;
}
```

```terminal 编译 count_up.c 并运行
$ gcc -std=c17 -Wall -Wextra count_up.c -o count_up
$ ./count_up
number 是 1
number 是 2
number 是 3
number 是 4
number 是 5
循环收场，number 是 6
```

咱们把括号里的三格挨个看过去，三格对上的正是数数的三样东西。第一格的 number = 1 是开始前的准备，往后整个循环就不再碰它了。第二格的 number <= 5 是继续的条件，每轮进门以前的头一件事就是查它，查过了才放行。第三格的 number = number + 1 是每轮的改变，= 干的活是存入，存的是加过的新数，一轮的活儿干完了才轮到它。

它的运转次序，咱们跟着 count_up 走一遍就看清了。开门的时候只办第一格一回，往后就转起来了：进门查的是条件，条件放行了才干一轮的活儿，活儿干完了过第三格，过完了回头再查条件。查不过了就收场，收场的时候第三格并不再跑，count_up 的收场是 6，原因是第 5 轮的改变把 6 存了进去，存进去的 6 让条件 6 <= 5 站不住，循环这才收的场。

还有一处容易手滑的地方，您敲的时候留意：第三格的后头没有分号。括号里的分号本来就只管隔格子，最后一个格子不用再隔了。

<LessonLab kind="for-loop" />

别处的教材里，第三格常见 i++ 的写法，它是 number = number + 1 的省写，意思是一个样的。++ 按什么顺序算，[讲运算顺序的那一章](../02-data/07-expressions.md)交代过了。本教程的例子，笔者一律照全写法来，加的是几都看得见。

## 在 for 里出生的变量，出了循环就没了

add_while.c 的改法就省事多了。加完了就收工，number 在循环外头是没人使的，咱们把声明干脆放进第一格，声明的活和装 1 的活一块儿干：

```c
#include <stdio.h>

int main(void) {
    int sum = 0;
    for (int number = 1; number <= 5; number = number + 1) {
        sum = sum + number;
    }
    printf("1 加到 5 的和是 %d\n", sum);
    return 0;
}
```

```terminal 编译 add_while.c 并运行
$ gcc -std=c17 -Wall -Wextra add_while.c -o add_while
$ ./add_while
1 加到 5 的和是 15
```

两份文件跑出来的输出，和上一章的同一个字都不差。改的只有循环的头，循环体是没动过的，输出的每一行自然原样。想亲眼对证的话，把上一章的程序也跑一遍，两张卡片您对下来是一个字都不差的。

number 是在 for 的括号里出生的，咱们出了循环就用不上它了。循环一收场这个名字就没了，循环后面的句子再喊它，编译器就把报错甩出来了。空口说的不算数，请您把下面的程序敲进 scope.c，练完了就删：

```c
#include <stdio.h>

int main(void) {
    for (int number = 1; number <= 5; number = number + 1) {
        printf("number 是 %d\n", number);
    }
    printf("循环收场，number 是 %d\n", number);
    return 0;
}
```

```terminal 出了循环再打印 number，编译拦下了
$ gcc -std=c17 -Wall -Wextra scope.c -o scope
scope.c: In function ‘main’:
scope.c:7:40: error: ‘number’ undeclared (first use in this function)
    7 |     printf("循环收场，number 是 %d\n", number);
      |                                        ^~~~~~
scope.c:7:40: note: each undeclared identifier is reported only once for each function it appears in
```

照[讲读报错的那一章](../01-first-program/03-read-the-error.md)立的只看第一条来读，头一句的 undeclared 说的是没声明：编译器读到第 7 行的 number，往前找它的声明，找到 for 的括号就断了，循环外头它是压根不存在的。行号 7、列 40 都给到了，您要是照原样敲，行号多半是对得上的，改动了行数的话，行号也就跟着挪了。

笔者是这么判断的：出了循环还用得着的变量，声明是留在循环外头的。只在循环里使的，声明就进了第一格，名字的寿命跟着用途走。count_up.c 的最后一句要拿 6 出来见人，add_while.c 的 sum 也要印出来，两处的声明就都留在了循环外头。哪天 count_up.c 的收场句子不印了，number 也就跟着搬进第一格了，跟 add_while.c 的写法一个模样。

## for 和 while，来回改

改写的时候，咱们把三格的内容按位置搬回去。while 改成 for 的话，准备的部分搬进第一格，条件的句子原样坐进第二格，改变的句子从循环体的末尾挪进第三格。反过来改也是一样的路数，三格里的东西按原路搬回去就是。

count_up.c 的两种样子摆在一块儿，分别在哪您一比就看出来了。while 版是上一章的老样子：

```c
int number = 1;
while (number <= 5) {
    printf("number 是 %d\n", number);
    number = number + 1;
}
```

for 版干的是一样的活儿，咱们换的只是家的位置：

```c
for (int number = 1; number <= 5; number = number + 1) {
    printf("number 是 %d\n", number);
}
```

轮数开口就能报出来的活儿，笔者一律 for 起手：从 1 数到 5 的活儿，跑满 10 回的活儿，印 9 行表格的活儿，括号里的三格一摆，齐不齐看一眼就有数了。轮数由输入说了算的活儿用 while，[上一章](12-while.md)的 grade_ask.c 问成绩，问到 0 到 100 之间的数才罢休，进门以前是谁也说不准要问几回的，第一格就没东西可放了。硬套上 for 的话，头一格空荡荡的，看着就别扭了。上一章的练习 ex1_sum_to_zero.c 也是一路货，读到 0 了才收手，while 是它的本色。

while (1) 的循环，for 也有对得上的写法，笔者把它摆出来给您看：

```c
for (;;)
```

两个分号是必须留着的，三格全空着就是它的样子，意思和 while (1) 是分毫不差的。grade_ask.c 想换装的话，您改一处就完事了。

## 两层循环，走行也走列

乘法表的方阵得两层循环来搭。外层的 for 管行，它的循环变量叫 row，row 走到几的时候，印的就是第几行。里层的 for 管一行里的格子，它的变量叫 col，里层干活的时候 row 是定住不动的，col 的活儿是从 1 数到 9，九个积是挨个印出来的。里层把一行走完了，外层才接着走它的下一行。两个变量的名字得分开起，都叫 col 的话，里层的会把外层的盖住，编是编得过的，读的人可就糊涂了，笔者不建议这么写。

[mult_table.c](../../examples/03-control/13-for/mult_table.c) 的头一版拿 %d 印，请您照下面的样子敲进去（表头的部分一会儿再讲）：

```c
#include <stdio.h>

int main(void) {
    for (int row = 1; row <= 9; row = row + 1) {
        for (int col = 1; col <= 9; col = col + 1) {
            printf("%d", row * col);
        }
        printf("\n");
    }
    return 0;
}
```

跟踪表您在上一章练过，轮数的预测就靠它：外层的头一轮，row 开场装的是 1，里层的 col 从 1 走到 9，走了 9 回。外层自己要走的是 9 轮，里层跟着走的是 9 个 9 回。总数就请您算在纸上，一会儿拿屏幕上的个数来对。

```terminal 挤成一团的乘法表
$ gcc -std=c17 -Wall -Wextra mult_table.c -o mult_table
$ ./mult_table
123456789
24681012141618
369121518212427
4812162024283236
51015202530354045
61218243036424854
71421283542495663
81624324048566472
91827364554637281
```

循环的骨架是对的，咱们数一数就知道，9 行都出来了，只是数全挤成了一团，两位数的混在一位数的堆里，眼睛连一行的头尾都找不着。%d 这个占位记号印数的时候，按的是数字本来的宽度，个位数的只占一格，两位数的就要占两格，同一列里的宽窄都不一样，表就糊了。

## 格子要一般宽

域宽这个词您是头一回见：%4d 还是印整数的占位记号，4 加在 % 和 d 的中间，说的是给数字留的格子宽度。width.c 把 %d 和 %4d 的差别摆在一块儿，差别一跑就出来了：

```c
#include <stdio.h>

int main(void) {
    printf("%d\n", 7);
    printf("%4d\n", 7);
    printf("%4d\n", 42);
    printf("%4d\n", 12345);
    return 0;
}
```

```terminal %d 和 %4d 各印一行
$ gcc -std=c17 -Wall -Wextra width.c -o width
$ ./width
7
   7
  42
12345
```

数字比四格窄的话，左边的空格自动补到四格为止，数字是靠着右边站的。真来了 12345 的话，四格装不下嘛，数就整个印出来了。咱们拿表里的积看，最大的积是 81，宽的也就两格，域宽给到 4 的话，每个积的左边都补足了空格，列就直了。

mult_table.c 眼下缺的是表头，数也挤成了一团。表头的那一层 for 请您加在两层循环的前面，它是单干的一层，不套别人：它的 col 从 1 走到 9，把每列的列号挨个印出来，一行印完了换到下一行。表头加进去了以后，main 里是下面的样子（里外三层，外层的 row 还没出场，表头单独占在头里的位置）：

```c
#include <stdio.h>

int main(void) {
    for (int col = 1; col <= 9; col = col + 1) {
        printf("%d", col);
    }
    printf("\n");
    for (int row = 1; row <= 9; row = row + 1) {
        for (int col = 1; col <= 9; col = col + 1) {
            printf("%d", row * col);
        }
        printf("\n");
    }
    return 0;
}
```

一层循环单干的场面也有，表头就是现成的例子。表头加好了，mult_table.c 里的 %d 一共两处，表头的一处和里层的一处，请您都改成 %4d，保存好了重新编译，再跑一回就是了：

```terminal 排齐的九九乘法表
$ gcc -std=c17 -Wall -Wextra mult_table.c -o mult_table
$ ./mult_table
   1   2   3   4   5   6   7   8   9
   1   2   3   4   5   6   7   8   9
   2   4   6   8  10  12  14  16  18
   3   6   9  12  15  18  21  24  27
   4   8  12  16  20  24  28  32  36
   5  10  15  20  25  30  35  40  45
   6  12  18  24  30  36  42  48  54
   7  14  21  28  35  42  49  56  63
   8  16  24  32  40  48  56  64  72
   9  18  27  36  45  54  63  72  81
```

纸上的预测，咱们现在就能对上号了：每行的 9 个数乘上 9 行，正是预测的 81 回，里层的 printf 跑的正是 81 回。

循环变量的名字，笔者是照 row 和 col 起的，行和列各有各的词，回头读的时候不用猜。别处的代码爱用 i 和 j，省是省了几个字母，读的人得自己记哪层是行哪层是列。

## 里层的 break，够不着外层

break 您在 grade_ask.c 里使唤过了，它跳的是自己所在的循环。两层套起来的时候，就有含糊的地方了：里层收场的时候，外层跟不跟着停？空口说不清的，咱们拿 [break_test.c](../../examples/03-control/13-for/break_test.c) 做个实验看，练完了可以删：

```c
#include <stdio.h>

int main(void) {
    for (int row = 1; row <= 9; row = row + 1) {
        for (int col = 1; col <= 9; col = col + 1) {
            if (row * col > 20) {
                break;
            }
            printf("%4d", row * col);
        }
        printf("\n");
    }
    return 0;
}
```

```terminal 里层一过 20 就收场
$ gcc -std=c17 -Wall -Wextra break_test.c -o break_test
$ ./break_test
   1   2   3   4   5   6   7   8   9
   2   4   6   8  10  12  14  16  18
   3   6   9  12  15  18
   4   8  12  16  20
   5  10  15  20
   6  12  18
   7  14
   8  16
   9  18
```

咱们给里层添的条件是 row * col > 20，积过了 20，里层就当场收场了，后头的格子不印了。头两行的积最大是 9 和 18，都是够不着 20 的，整行 9 格都印出来了。第 3 行从 21 起就收了，剩下的是 6 格，到第 9 行的时候，就只剩 9 和 18 两个了。外层倒是 9 轮走得整整齐齐的，短掉的部分全是里层干的。break 跳出的只有它待的里层，外层的事它管不着。

想里外两层一起收场的话，光靠 break 是办不到的，路数是下一章的事。眼下的用法您记一句就够：break 只对它所在的层生效。

## 让星号三角形的行数跟着输入走

两层的手法练到这儿，该您自己搭一个了。要印的是 * 摆出来的直角三角形，行数是输入说了算的，程序读到 4 的话，屏幕上得是下面的样子：

```text
*
**
***
****
```

骨架 mult_table.c 里都是现成的，有两处要您自己拿主意。里层的条件不能再写死成 col <= 9，第 1 行的星只有 1 个，到第 4 行就是 4 个了，条件就得跟着 row 走了。scanf 返回值的查法，[讲输入检查的那一章](../02-data/09-check-input.md)立过了，照它查就是了。参考答案是折在下面的，自己写完了再展开比。写下的文件照答案叫 ex1_triangle.c，练完了删留都随您。

::: details 参考答案
答案的源文件是 [ex1_triangle.c](../../examples/03-control/13-for/ex1_triangle.c)，咱们把里层的条件写成 star <= row，外层的 row 走到几的时候，里层的星就印到几为止：

```c
#include <stdio.h>

int main(void) {
    int rows = 0;
    int got = 0;
    printf("要几行？");
    got = scanf("%d", &rows);
    if (got != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    for (int row = 1; row <= rows; row = row + 1) {
        for (int star = 1; star <= row; star = star + 1) {
            printf("*");
        }
        printf("\n");
    }
    return 0;
}
```

```terminal 喂 4 行的答案，屏幕上的样子
$ gcc -std=c17 -Wall -Wextra ex1_triangle.c -o ex1_triangle
$ ./ex1_triangle
要几行？4
*
**
***
****
```
:::

## 收不上数就别停，问到对为止

[讲输入检查的那一章](../02-data/09-check-input.md)收尾的时候留过话：残留的换行、一行里多敲的字符，一个 getchar 是清不干净的，清到行尾的完整办法要靠循环。grade_ask.c 也留了个尾巴：scanf 的返回值不是 1 的话，它打印一句就停了，喂它 abc 的话，服务就到头了。循环到本章凑齐了，改的路子就顺理成章了：咱们把停下的老路换成重问，返回值不到 1 的话就再来一轮。

请您照下面的样子敲出 [reask.c](../../examples/03-control/13-for/reask.c)，清队伍的几句看着眼生没关系，讲解是放在后头的：

```c
#include <stdio.h>

int main(void) {
    int score = 0;
    int got = 0;
    while (got != 1) {
        printf("请输入一个成绩：");
        got = scanf("%d", &score);
        if (got == EOF) {
            printf("没读到要的数，程序停下。\n");
            return 1;
        }
        if (got == 0) {
            printf("没认出数来，请重新输一遍。\n");
            int ch = getchar();
            while (ch != '\n' && ch != EOF) {
                ch = getchar();
            }
        }
    }
    printf("读到了 %d\n", score);
    return 0;
}
```

```terminal abc 喂进去，重问到对为止
$ gcc -std=c17 -Wall -Wextra reask.c -o reask
$ ./reask
请输入一个成绩：abc
没认出数来，请重新输一遍。
请输入一个成绩：85
读到了 85
```

外头的 while (got != 1) 是重问的架子，三种下场咱们挨个看：返回值是 1 的话，数就收着了，循环就放行了。是 0 的话，队首的东西它是认不成的，剩下的活儿就是打印提示、清干净队伍、回头再问。0 的一路和第 9 章走的不是一条道了，数收不成它也不停车了，改成了清完队伍接着问的路子，提示语跟着换了词。是 EOF 的话，输入是到头了，停车的老路照旧，话也照旧是第 9 章的“没读到要的数，程序停下。”两道 if 把三种下场分好了。

清队伍的循环，接的就是第 9 章留的话头。getchar 交回的是队伍里的一个字符，队里没东西了它就等着，您敲一个它交一个。int ch = getchar() 把队首的字符接走，接到换行的话，一行就到头了，循环就地收了场。是别的字符的话，循环体的 ch = getchar() 再接下一个，abc 这样的字符一个个都过了它的手，换行自己也收了，队伍里就干干净净了。EOF 放进条件里是防一手的：敲完字符不敲回车、直接按 ++ctrl+d++ 的人也是有的，getchar 交回的就是 EOF，条件不认它的话，循环就出不来了。getchar 的返回类型本来是 int，为的是装得下字符也装得下 EOF，ch 跟着它走就是了。

::: warning 死循环了别慌
重问的循环写岔了，提示会刷个没完的。这时候您按 ++ctrl+c++，程序当场就收场了，文件都好好地待在原地，改好了再跑一回就是了。
:::

口说无凭的话，就做个对照的实验：把清队伍的句子整段删掉，重新编译过了，您再把 abc 喂一回：

```terminal 清队伍的句子删掉以后，提示刷个不停
$ gcc -std=c17 -Wall -Wextra reask.c -o reask
$ ./reask
请输入一个成绩：abc
没认出数来，请重新输一遍。
请输入一个成绩：没认出数来，请重新输一遍。
请输入一个成绩：没认出数来，请重新输一遍。
请输入一个成绩：没认出数来，请重新输一遍。
请输入一个成绩：没认出数来，请重新输一遍。
请输入一个成绩：没认出数来，请重新输一遍。
请输入一个成绩：没认出数来，请重新输一遍。
请输入一个成绩：没认出数来，请重新输一遍。
请输入一个成绩：没认出数来，请重新输一遍。
请输入一个成绩：没认出数来，请重新输一遍。
请输入一个成绩：没认出数来，请重新输一遍。
```

卡片只放了头上的几行，笔者是拿两秒的限时收的场，您屏幕上刷起来的时候，按 ++ctrl+c++ 就停了。病根在 scanf 的脾气上：队首的东西它认不成的时候，一个字都是不拿走的，a 是一直排在队首的。重问了一回，scanf 又碰上的还是 a，又交了一回 0，队伍是纹丝没动的，提示也就一回一回地刷起来了。清队伍的循环把 abc 接走，队里干净了，scanf 才碰得上新敲的数。删完的句子记得放回去，对照做完了，reask.c 照原样留着就是了。

EOF 的路数，笔者也录了一张卡。++ctrl+d++ 是不回显的，程序的下一句就黏在提示的后头，实录是什么样就是什么样：

```terminal 进门就按 ctrl+d 的实录
$ ./reask
请输入一个成绩：没读到要的数，程序停下。
```

数值范围 0 到 100 的把关，grade_ask.c 里有现成的，两道把关叠进同一个循环也放得下：出了范围的走出范围的提示，不认数的走清队伍的路。两道合一块儿的事，留给您闲下来试手。

还有一类让咱们头疼的事没算完：次数多跑了一回、少跑了一回，或者是一回都不进的，程序的输出就悄悄走了样，查的时候连下手的地方都难找。下一章建 [loop-bounds](14-loop-bounds.md) 的时候，scores.c 的活儿就动工，这类边界也就躲不过去了。
