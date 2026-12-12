---
title: "一次只检查一个函数"
description: "几组有准数的输入单独喂给一个函数,毛病收窄到了它身上,再拿 gdb 单步看变量,变量的一举一动看得见。"
chapter: 18
order: 18
tags: [debugging]
difficulty: beginner
platform: host
c_standard: 17
---

# 一次只检查一个函数

您给成绩单程序里的 average([第 16 章写过的那个求平均的函数](16-parameters.md))动了个小手术，想的是扣掉一个人再算，改出来的函数叫 average_wrong，跑起来的平均分是 90.0。班里的 3 个人加出总分 180，拿笔一除该是 60 吧？程序好端端的，编译平平安安地过了，可是数是不对的。

多数的毛病只藏在一个函数里，而满篇几十行，一行一行地找下去，结果也是白看。其余的搁在一边，咱们单独审 average_wrong 一个，喂它几组有准数的输入，答案自己走到屏幕上来给您看。

回程的写法全书一样，还是 `cd` 加 `mkdir` 加 `cd` 的三行，您从上一章的 `scope` 退出来，回到 `c-journey` 的根目录，建好了 `check-function` 再进去：

```bash
cd ~/c-journey
mkdir check-function
cd check-function
```

## 单独审函数的小台子

单独审一个函数的办法其实很朴素，写一个只干一件事的 `driver.c` 当台子，书上把这样的小程序叫作驱动程序，它不问您要任何输入，直接把三组算好了答案的输入塞给 average_wrong。屏幕上把函数交回来的和期望的并排印出来，数一数几组对上了，毛病在哪就有数了。

请您照下面的样子敲，存进去的文件名是 `driver.c`，和示例目录里的 [driver.c](../../examples/04-functions/18-check-one-function/driver.c) 是同一份：

```c
/* 第 18 章正文用的驱动程序:同一个函数喂三组输入,结果和期望值并排印 */
#include <stdio.h>

double average_wrong(int sum, int count) {
    double result = sum * 1.0 / (count - 1);
    return result;
}

int main(void) {
    double got = 0.0;
    got = average_wrong(180, 3);
    printf("average_wrong(180, 3) 算出来 %.1f,期望 60.0\n", got);
    got = average_wrong(240, 4);
    printf("average_wrong(240, 4) 算出来 %.1f,期望 60.0\n", got);
    got = average_wrong(171, 2);
    printf("average_wrong(171, 2) 算出来 %.1f,期望 85.5\n", got);
    return 0;
}
```

average_wrong 是从成绩单程序里原样搬来的，`main` 是围着自己搭的台子，`got` 这个格子存进去、印出来的用法您已经熟了。三组输入的手算答案是 60.0、60.0 和 85.5，全写在了 `printf` 的期望里。

```terminal 编译并跑一遍驱动程序
$ gcc -std=c17 -Wall -Wextra driver.c -o driver
$ ./driver
average_wrong(180, 3) 算出来 90.0,期望 60.0
average_wrong(240, 4) 算出来 80.0,期望 60.0
average_wrong(171, 2) 算出来 171.0,期望 85.5
```

咱们数一数：三组的期望是 60.0、60.0 和 85.5，交回来的却是 90.0、80.0 和 171.0，对上的组数是零。嫌疑人的名单其实很短：`main` 干的活儿只是把数印出来，`printf` 印的是 average_wrong 交回来的，把数算坏的是 average_wrong。范围收窄到了一个函数身上，案子就好办了。

到了[第 36 章讲测试](../08-library/36-tests.md)的时候，咱们会把台子盖得更大，今天写的 `driver.c` 就是种子。

## 塞进函数里的 printf

average_wrong 的正文拢共两行，两行里哪一行是坏的，咱们还说不准。[第 12 章塞 `printf` 看格子的办法](../03-control/12-while.md)搬过来就行：让函数在半路自己把值报出来。

改的只有 average_wrong，`main` 还是原来的样子，请您把它的正文改成下面的样子：

```c
double average_wrong(int sum, int count) {
    double result = sum * 1.0 / (count - 1);
    printf("进门 sum = %d,count = %d,出门 result = %.1f\n", sum, count, result);
    return result;
}
```

```terminal 添了 printf 再跑一遍
$ gcc -std=c17 -Wall -Wextra driver.c -o driver
$ ./driver
进门 sum = 180,count = 3,出门 result = 90.0
average_wrong(180, 3) 算出来 90.0,期望 60.0
进门 sum = 240,count = 4,出门 result = 80.0
average_wrong(240, 4) 算出来 80.0,期望 60.0
进门 sum = 171,count = 2,出门 result = 171.0
average_wrong(171, 2) 算出来 171.0,期望 85.5
```

进门报出来的 `sum` 和 `count`，三组都和您喂的一样，没有一组是错的。坏掉的是出门的那半句，`result` 一算出来就偏了，毛病出在中间的除法上，`(count - 1)` 这个分母比 `count` 少了一个人。

printf 的好处是现编现用，它的麻烦也是同一个：多看一个值的成本是多改一回 `driver.c`，编和跑的工序是从头再来的。所以下一节请调试器出场。塞进去的那句 `printf` 您记得删掉，存好了重新编，下一节 gdb 会话里的行号才和书上的对得上。

## 第一次用 gdb 的单步会话

调试器(debugger)是专门看着程序一步步跑的工具，思路和 printf 不一样：程序停在您指定的半路上，变量当场翻开给您看，您让它停在哪一步，它就停在哪一步给您看。Ubuntu 的软件仓库里备好了 gdb，装的命令是 `sudo apt install -y gdb`，装过了的您就跳过这步。

笔者头一回用 gdb 就栽在一件事上：加 `-g` 的事忘得干净，进门想看 `sum` 的值，gdb 回了一句硬邦邦的英文。您的 `driver` 现在正好是没带 `-g` 的（上一节编出来的），您跟着敲，看到的就是一样的回话。进 gdb 的命令是 `gdb ./driver`，敲下去之后 gdb 打出一段自己的版本和版权信息，底下等着您的是一行提示符 `(gdb)`，书里贴的会话从 `(gdb)` 起头。笔者录的会话带了 `-q`（gdb 的安静开关，开了就少一段开场白），您要是看到了开场白，跳过它就是了，后面的样子是一样的，源码行在 gdb 眼里是上了颜色的，书里贴的是黑白的样子。

```text
$ gdb -q ./driver
Reading symbols from ./driver...
(No debugging symbols found in ./driver)
(gdb) print sum
No symbol table is loaded.  Use the "file" command.
(gdb) quit
```

括号里的话是 gdb 在提醒，它没找到的是调试符号(就是 `-g` 塞进程序里的行号和变量名)。`-g` 干的活儿就是把行号和变量名塞进程序，塞好了 gdb 才认得 `sum` 是谁。请您带上 `-g` 重编一遍：

```terminal 带上 -g 重编一遍
$ gcc -std=c17 -Wall -Wextra -g driver.c -o driver
```

命令行安安静静的，对您来说就是好消息，同名的 `driver` 直接盖掉了旧的，删的功夫都省了。接下来咱们重新进去，照 average_wrong 的路走一遍：

`break` 是立断点的命令，`break average_wrong` 的意思是让 gdb 在 average_wrong 的门口设一道关卡，程序一到这里就停了下来。`run` 是把程序跑起来的命令，gdb 走到断点跟前就站住了，停下的位置报给您看。

```text
$ gdb -q ./driver
Reading symbols from ./driver...
(gdb) break average_wrong
Breakpoint 1 at 0x1157: file driver.c, line 5.
(gdb) run
Starting program: /home/student/c-journey/check-function/driver 
[Thread debugging using libthread_db enabled]
Using host libthread_db library "/lib/x86_64-linux-gnu/libthread_db.so.1".

Breakpoint 1, average_wrong (sum=180, count=3) at driver.c:5
5	    double result = sum * 1.0 / (count - 1);
(gdb) print sum
$1 = 180
(gdb) print count
$2 = 3
(gdb) next
6	    return result;
(gdb) print result
$3 = 90
(gdb) bt
#0  average_wrong (sum=180, count=3) at driver.c:6
#1  0x00005555555551a2 in main () at driver.c:11
(gdb) quit
A debugging session is active.

	Inferior 1 [process 58] will be killed.

Quit anyway? (y or n) y
```

gdb 停在了 average_wrong 的门口，括号里的 `sum=180, count=3` 是形参进门时拿的数，当场写在门口给您看。`print` 问的是一个格子里的值，回答里的 `$1` 是 gdb 给答案编的号，头一回的回答编号是 `$1`，后面的号是接着往下排的。`next` 的意思是走一步，走的是程序的一行，走完了停在下一行上，`next` 把程序推过了 `result` 所在的行，回头再问 `result` 的值，gdb 回的 `$3` 是 90：进门的 `sum` 是 180、`count` 是 3，夹在中间的除法把它算成了 90。

`bt` 是 backtrace 的缩写，报的是喊 average_wrong 到场的队伍：`#0` 的名字是 average_wrong，`#1` 的名字是 `main`，喊它的地方写在 `driver.c` 的第 11 行。哪个函数出了事，顺着 `bt` 的队伍往上找，喊它的人就找着了。`#1` 里的 `0x00005555555551a2` 是内存里的地址，前面 `Breakpoint 1 at 0x1157` 里那个地址也是，您机器上的数字多半和书上的不一样，它们都不是对答案用的。方括号里的 `58` 是系统给这个程序分的进程号，您那边的多半不是 58，`Inferior` 后面的 `1` 才是 gdb 自己编的号。`quit` 退场的时候 gdb 问了一句要不要真退(y or n)，您敲 `y`，它才真的退。

## next 和 step 的分工

`next` 和 `step` 的长相差不多，分工是不一样的：走到函数调用的地方，`next` 跨的是整个调用，`step` 钻的是函数里头。咱们把 average_wrong 的调用行当面走一遍，`break main` 在 `main` 的门口下了关卡，您敲下 `run`，程序就跑起来了，`next` 敲了两下：第一下走到调用行上，第二下是站在调用行上敲的，把整个调用跨了过去，停在了下一行的 `printf` 上：

```text
$ gdb -q ./driver
Reading symbols from ./driver...
(gdb) break main
Breakpoint 1 at 0x118a: file driver.c, line 10.
(gdb) run
Starting program: /home/student/c-journey/check-function/driver 
[Thread debugging using libthread_db enabled]
Using host libthread_db library "/lib/x86_64-linux-gnu/libthread_db.so.1".

Breakpoint 1, main () at driver.c:10
10	    double got = 0.0;
(gdb) next
11	    got = average_wrong(180, 3);
(gdb) next
12	    printf("average_wrong(180, 3) 算出来 %.1f,期望 60.0\n", got);
(gdb) print got
$1 = 90
(gdb) run
The program being debugged has been started already.
Start it from the beginning? (y or n) y
Starting program: /home/student/c-journey/check-function/driver 
[Thread debugging using libthread_db enabled]
Using host libthread_db library "/lib/x86_64-linux-gnu/libthread_db.so.1".

Breakpoint 1, main () at driver.c:10
10	    double got = 0.0;
(gdb) next
11	    got = average_wrong(180, 3);
(gdb) step
average_wrong (sum=180, count=3) at driver.c:5
5	    double result = sum * 1.0 / (count - 1);
(gdb) next
6	    return result;
(gdb) print result
$2 = 90
(gdb) quit
A debugging session is active.

	Inferior 1 [process 80] will be killed.

Quit anyway? (y or n) y
```

跑过一回的 gdb 再听 `run`，问的是要不要从头再来，您敲 `y`，程序从头跑了起来。`next` 是在调用行上敲的，gdb 跑完的是整个 average_wrong，答案放进了 `got`，gdb 停在了下一行上。咱们换 `step` 上去试，它领着您进到 average_wrong 里面，脚步停在了 `result` 行上，进了 average_wrong 以后，`next` 走到了 `return` 行，`print result` 问到的还是 90，毛病的下落和上一段会话对上了。

VS Code 的调试面板做的是同一件事：打断点的按钮、单步的按钮，背后对应的就是 `break`、`next`、`step` 几条命令，书里的办法走到了，面板您一看就会。

## 找到油钱出错的那一步

您算家里的油钱，写了个 `fuel_cost`，它的参数是公里数和油价，程序跑出来的油钱是 37440.0 元，油站的价目表上可没有这么大的数。请您把下面的程序敲进 `fuel_wrong.c`，编译好了跑一遍，看看数荒唐到了什么地步：

```c
#include <stdio.h>

double fuel_cost(int km, double price) {
    double liters = km * 8.0;
    return liters * price;
}

int main(void) {
    printf("开 600 公里,油价每升 7.8 元,油钱 %.1f 元\n", fuel_cost(600, 7.8));
    return 0;
}
```

手算的数是 48 升，48 乘 7.8 得的油钱是 374.4 元。现在轮到 gdb 上场了，它的毛病在 `fuel_cost` 里，请您用今天的办法把出错的那一步找出来。路子和今天走的一样：编 `fuel_wrong.c` 的命令带 `-g`，进去的命令是 `gdb ./fuel_wrong`，关卡下在 `fuel_cost` 的门口(`break fuel_cost`)，`run`、`print km`、`next`、`print liters` 一路问到了出错的那一步为止。

::: details 参考答案
错的那一步是 `liters`：`km * 8.0` 算的是 600 公里要烧 4800 升，可它该给的是百公里 8 升的量，600 公里的量是 48 升，少除了一个 100。您把 `liters` 行改成 `km / 100.0 * 8.0`，重编好了再跑，印出来的油钱是 374.4 元，和油站的数对上了。修好的 `fuel_cost` 加驱动放在示例目录的 [ex1_fuel_cost.c](../../examples/04-functions/18-check-one-function/ex1_fuel_cost.c) 里，跑起来的输出是：

```text
开 600 公里,油价每升 7.8 元,油钱 374.4 元
```
:::

## count 回来了，三组全对上

毛病的下落有了，改的是分母：您把 `(count - 1)` 改回 `count`，存好了重编，驱动重跑一遍给您看：

```terminal 改回 count 再跑
$ gcc -std=c17 -Wall -Wextra driver.c -o driver
$ ./driver
average_wrong(180, 3) 算出来 60.0,期望 60.0
average_wrong(240, 4) 算出来 60.0,期望 60.0
average_wrong(171, 2) 算出来 85.5,期望 85.5
```

三行全对上了，交回来的和期望的一字不差，数对的组数是 3，average_wrong 的案子结了。它的名字不改也不碍事，您想改回 average 就顺手改，`main` 里的三处调用跟着改就是了。

scores.c 的 37 行里，数人数、加总分、找最高分的活儿全挤在一个 `main` 花括号里，哪一环出了毛病都没处单拎。搬进函数的工程下一章动工，咱们动好了照今天的办法逐个查。
