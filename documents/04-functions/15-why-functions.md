---
title: "为什么要写函数"
description: "把一段抄了几遍的代码收进有名字的函数里，分清定义、声明和调用的用法，参数和返回值各管什么也有个准话。"
chapter: 15
order: 15
tags: [functions]
difficulty: beginner
platform: host
c_standard: 17
---

# 为什么要写函数

[scores.c](../03-control/14-loop-bounds.md) 把人数、平均分和最高分都算了出来，可算好的数挤在屏幕一角，您要贴进班群的话，还得排成一张看得过去的表。印表的活儿不难，麻烦在改版式的时候才冒出来：同一段代码抄了好几遍，改的时候漏了一处，表就歪了。

本章的家安在 functions 子目录里，回程的头三行就写在下面的代码块里：您从上一章的文件夹回到 `c-journey`，建好了 functions 再进去，然后新建一个叫 report.c 的文件，下面的内容请您敲进去。它是本章的临时文件，练完就可以删了：

```bash
cd ~/c-journey
mkdir functions
cd functions
```

```c
#include <stdio.h>

int main(void) {
    printf("期中成绩\n");
    printf("--------------------------------\n");
    printf("姓名        成绩\n");
    printf("张晓航      92\n");
    printf("李心怡      87\n");
    printf("王大山      78\n");
    printf("--------------------------------\n");
    printf("期末成绩\n");
    printf("--------------------------------\n");
    printf("姓名        成绩\n");
    printf("张晓航      95\n");
    printf("李心怡      90\n");
    printf("王大山      84\n");
    printf("--------------------------------\n");
    return 0;
}
```

```terminal 抄出来的成绩单印出来了
$ gcc -std=c17 -Wall -Wextra report.c -o report
$ ./report
期中成绩
--------------------------------
姓名        成绩
张晓航      92
李心怡      87
王大山      78
--------------------------------
期末成绩
--------------------------------
姓名        成绩
张晓航      95
李心怡      90
王大山      84
--------------------------------
```

您跑一遍，两张表就印出来了，名字和成绩之间隔的几格是空格敲出来的。分隔线的长短就是表的宽窄，现在跟内容的长度正配得刚刚好。

## 四条分隔线要一起加长，漏了一条

名次的列一添，表的宽度就得上去，四条分隔线您也就得一条一条地从 32 个减号改成 40 个。这样的改动本身不难，难在四条线是一模一样的，改到第三条的时候谁的手都容易滑。笔者把四条里的三条改成了 40 个减号，最底下的一条漏了，存回 report.c 重新编了一遍，跑出来的表是这样的：

```terminal 改漏了一条线，表歪了
$ gcc -std=c17 -Wall -Wextra report.c -o report
$ ./report
期中成绩
----------------------------------------
姓名        成绩
张晓航      92
李心怡      87
王大山      78
----------------------------------------
期末成绩
----------------------------------------
姓名        成绩
张晓航      95
李心怡      90
王大山      84
--------------------------------
```

三条线都长到了 40 个减号，最底下的一条还是 32 个，期末的表呢，底边短了一截。您瞧，gcc 对这样的改动一个字没提，报错一栏干干净净的，错处就在眼前的表上。病根是抄出来的：同一段画线的 printf 存了四份，改一份就得记得另外的三份，咱们抄得越多，漏的机会也就越大了。表头的两行也是抄出来的，隐患是一样的。函数治的就是这个病：一段活只存一份的写法，起了名字，用的地方喊一声就是了。

## 把画线的事交给一个函数

画线的活收进函数，办法是这样的：在 include 的下面、main 的上面开一块新地方，把画线的 printf 装进去，再起上一个响亮的名字。名字是有讲究的，要能说出它是干什么的才配得上，print_divider 说的就是画分隔线。起了 func1 之类的名字，过两天连您自己都猜不出它干什么。请您把 report.c 改成下面的样子，改的是覆盖，用的还是它这个文件：

```c
#include <stdio.h>

void print_divider(void) {
    printf("----------------------------------------\n");
}

int main(void) {
    printf("期中成绩\n");
    print_divider();
    printf("姓名        成绩\n");
    printf("张晓航      92\n");
    printf("李心怡      87\n");
    printf("王大山      78\n");
    print_divider();
    printf("期末成绩\n");
    print_divider();
    printf("姓名        成绩\n");
    printf("张晓航      95\n");
    printf("李心怡      90\n");
    printf("王大山      84\n");
    print_divider();
    return 0;
}
```

咱们把新面孔挨个认一遍。`void print_divider(void)` 占的一整行叫函数头，咱们把它分成三段来看。前面的 void 说的是这个函数不交回东西，线印出去就完了，没有数要带回来的。中间的一段是它的名字。括号里的 void 说的是它不收条子，条子是调用的人递过去的数，正式的名字叫参数，后面有一节专门讲它的。花括号和里头的句子是函数的正文。main 里的四行 `print_divider();` 是调用，您喊一声名字，函数的正文就从头到尾跑一遍，跑完了回到喊它的地方，main 又接着往下走了。

```terminal 函数版编出来，四条线齐了
$ gcc -std=c17 -Wall -Wextra report.c -o report
$ ./report
期中成绩
----------------------------------------
姓名        成绩
张晓航      92
李心怡      87
王大山      78
----------------------------------------
期末成绩
----------------------------------------
姓名        成绩
张晓航      95
李心怡      90
王大山      84
----------------------------------------
```

四条线全长 40 个减号了。往后您想改成 46 个，动的也只是 print_divider 正文里的 printf，main 里的字一个都不用碰。画线的活只存了一份，想漏一回都没处漏了。

## 表头那一行照这个办法办

表头是抄出来的第二样，咱们同样办。print_header 只管表头的事，一个函数干一件事的讲究就在这儿，起名字的道理也就多了一层：print_divider 不管表头的事，print_header 是不管画线的，谁也别替谁把活干了。活儿分得细有细的好处，往后您想单独改哪一段、单独查哪一段，都容易了。改好了还是存回 report.c：

```c
#include <stdio.h>

void print_divider(void) {
    printf("----------------------------------------\n");
}

void print_header(void) {
    printf("姓名        成绩\n");
}

int main(void) {
    printf("期中成绩\n");
    print_divider();
    print_header();
    printf("张晓航      92\n");
    printf("李心怡      87\n");
    printf("王大山      78\n");
    print_divider();
    printf("期末成绩\n");
    print_divider();
    print_header();
    printf("张晓航      95\n");
    printf("李心怡      90\n");
    printf("王大山      84\n");
    print_divider();
    return 0;
}
```

```terminal 编译干干净净，一张警告都没有
$ gcc -std=c17 -Wall -Wextra report.c -o report
```

gcc 其实一个字都没提，编译是干干净净的。您再跑一遍 `./report`，印出来的表应当跟上一张卡片一模一样，一个字符的差别都找不出来，笔者这边是拿 diff 比过的。改结构而不改行为，改动的把握就在这儿了，[讲整理成函数版的那一章](19-refactor.md)改 scores.c 的时候要把整个程序改成函数版，靠的就是同样的纪律：挪完了一段就编一遍，编完了就跑一遍，跑完了就把输出对上一遍。

## 定义放在调用的后面，gcc 说什么

函数摆的位置呢，刚才定在了 main 的上面，这么摆是有一层硬道理的。咱们做个实验看反面：把 print_divider 挪到 main 的后面去，看编译器会说些什么。请您存一个临时文件，存成 late.c（名字取的就是定义来晚了的意思），练完就把它删了，内容是这样的：

```c
#include <stdio.h>

int main(void) {
    print_divider();
    return 0;
}

void print_divider(void) {
    printf("----------------\n");
}
```

```terminal 定义来晚了，gcc 提了两条警告
$ gcc -std=c17 -Wall -Wextra late.c -o late
late.c: In function ‘main’:
late.c:4:5: warning: implicit declaration of function ‘print_divider’ [-Wimplicit-function-declaration]
    4 |     print_divider();
      |     ^~~~~~~~~~~~~
late.c: At top level:
late.c:8:6: warning: conflicting types for ‘print_divider’; have ‘void(void)’
    8 | void print_divider(void) {
      |      ^~~~~~~~~~~~~
late.c:4:5: note: previous implicit declaration of ‘print_divider’ with type ‘void(void)’
    4 |     print_divider();
      |     ^~~~~~~~~~~~~
$ ./late
----------------
```

跑下来的是两条 warning 带一条 note，咱们按[第 3 章](../01-first-program/03-read-the-error.md)的老办法只看第一条。`implicit declaration of function ‘print_divider’` 说的是有个函数没打过招呼就被调用了，implicit 的意思就是没声明。缘由在读的顺序上：编译器从上往下读源文件，读到第 4 行的 `print_divider()` 的时候，print_divider 这个名字是还没登记过的。往下读到第 8 行正式的定义，gcc 把两处的说法合在一块儿比了比，比出来是不合的，第二条 `conflicting types` 就来了。note 是 gcc 补的备注，把两处的位置都点到了行上。警告是拦不住编译的，程序照样编了出来，跑起来线也画对了，不过这是运气：更新的 gcc 从 GCC 14 起已经把没声明的调用直接算成 error（第 3 章认过的 error），一步都不放的。

修的办法有两个，都是合法的，挑顺手的用就是了。头一个是 report.c 现在的摆法：定义写在 main 的前面，编译器读到调用的时候，名字早就登记好了。另一个办法是往 include 的下面加一行声明，请您在 late.c 里补上它，存好了再编一遍：

```c
void print_divider(void);
```

```terminal 加了一行声明，警告没了
$ gcc -std=c17 -Wall -Wextra late.c -o late
$ ./late
----------------
```

声明的样子就是刚才补的一行：末尾是带分号的，花括号是没有的，正文是一个字都没有的。它的名字叫声明，咱们也管它叫函数原型。声明跟定义的分工用白话说得出来：声明是只报个名号的，报的是交回什么、叫什么、收不收参数，定义是把正文本身交出来的。编译器读到声明就把名字登记上了，读到调用就不再提没打招呼的事，读到真正的定义，两头的说法正好合上了。

还有一个老问题顺手就能答了：printf 和 scanf 用了这么多章，咱们谁也没给它们写过声明，gcc 怎么就一声没吭呢？缘故呢，出在 stdio.h 里：它里面住着标准库一大批函数的声明，`#include <stdio.h>` 干的就是把整批声明搬进您的程序，printf 的名字早就登记好了。

## 您其实一直在调用函数

调用这个词用了半章了，咱们把两个老面孔正式认一遍。printf 是标准库里的函数，`printf("期中成绩\n")` 的意思是喊 printf 干一回活，把引号里的那一串印到屏幕上，引号里的格式串、里面的占位记号，都是递给它的东西。scanf 其实也是函数，干完读数的活还交回一个数：交回的是读到了几个格子，读到了就是 1，给的不是数就是 0，读到了尽头就是 EOF。[第 9 章](../02-data/09-check-input.md)存进 got 的数，到这儿才有了正式的名字，叫的是返回值，您当时就在收它了。

[第 11 章](../03-control/11-conditions.md)借来的 witness 也该正名了。当时咱们管它叫长得像 main 的小同伴，话说了半截，其实它压根就是函数，咱们把它的样子再摆一回：

```c
int witness(void) {
    printf("右边跑过了。\n");
    return 1;
}
```

咱们看它的函数头 `int witness(void)`：前面的 int 说的是交回的数装在 int 格子里，括号里的 void 说的是它不收条子，正文里的 `return 1;` 干的是把 1 交回到喊它的地方。当时 if 拿它交回的 1 当条件使，喊不喊它是第 11 章讲过的短路的事。喊到了以后它怎么干活，就是本章讲的定义加调用的内容了。

## 线多长，让调用的人说了算

抄出来的段落，到这儿都进了函数了，可 print_divider 画的线还是写死的 40 个减号。两张表一样宽是凑巧的安排，真要印一张窄的表出来，难道再写一个画窄线的函数不成？参数就是干这个用的：调用的人把数递过去，函数是照着数办事的。光说不算数的，请您存成 lines.c 试一下：

```c
#include <stdio.h>

void print_divider(int width) {
    for (int i = 0; i < width; i = i + 1) {
        printf("-");
    }
    printf("\n");
}

int main(void) {
    print_divider(10);
    print_divider(20);
    print_divider(10);
    return 0;
}
```

```terminal 同一个函数，三种长短
$ gcc -std=c17 -Wall -Wextra lines.c -o lines
$ ./lines
----------
--------------------
----------
```

同一个函数喊了三回，线有 10 个减号的，有 20 个减号的，长短全看括号里递的数。调用的地方括号里的 10，跟定义的地方括号里的 width，接的是同一件事：您递 10 过去，函数里的 width 就拿着 10 用，函数里的句子是一个字都不用改的。

report.c 也照咱们刚才的样子来升级：print_divider 的函数头改成 `void print_divider(int width)`，正文换成画 width 个减号的循环（for 是[第 13 章](../03-control/13-for.md)教过的老手法了），main 里的四回调用都写成 `print_divider(40)`，print_header 的括号里的 void 保持原样，它还是不收条子的。改好了存回，编译好了跑一遍，印出来的表应当跟上一回的输出逐字一样，笔者这边是拿 diff 验过的。定稿的全文住进了示例目录，链接给您放在 [report.c](../../examples/04-functions/15-why-functions/report.c) 了。

参数管的是递进来的，返回值管的是交回去的，两头是各管各的一头的。您见过的返回值已经有三处了：witness 交回的 1、scanf 交回的个数，还有 main 末尾交回的数，下一节说的就是它。递进去的数在函数里是怎么存的，改了它外头跟不跟着变，这些细节在[下一章](16-parameters.md)有整章的工夫慢慢算。

## main 自己也是一个函数

最后咱们把 main 本人的身份说全。`int main(void)` 跟 print_divider 的函数头是同一种写法：int 说的是 main 交回的数装在 int 格子里，括号里的 void 说的是它不收条子（从命令行收参数是另外的事，咱们的书里用不上它），花括号里装的是正文。[第 1 章](../01-first-program/01-start-with-a-program.md)说 main 是程序开始执行的地方，这话到这儿能补全了：把 main 叫起来的是 gcc 埋在程序开头的一段启动代码，名字咱们不用记，反正您的程序一跑起来，头一个被喊的就是 main。

正文末尾的 `return 0;` 干的事跟 witness 的 `return 1;` 是同一件，交回去的都是数。交回去的数就是退出码，[第 9 章](../02-data/09-check-input.md)拿 `echo $?` 验过一回的：0 是办成了，别的数就是没办成。咱们拿手边的 late.c 再收一回尾：

```terminal 退出码收到 main 头上了
$ ./late
----------------
$ echo $?
0
```

late.c 的 main 交回了 0，您用 `echo $?` 一问，收到的就是 0。从调用到退出码的一整趟走法是这样的：

```mermaid
flowchart TD
    start["系统把程序交到 main 手里"] --> call1["main 调用 print_divider(40)"]
    call1 --> draw["print_divider 画线换行"]
    draw --> back1["画完，控制权交回 main"]
    back1 --> call2["main 调用 print_header()"]
    call2 --> head["print_header 印表头那一行"]
    head --> back2["印完，控制权交回 main"]
    back2 --> ret["main 走到 return 0，把 0 交给系统"]
```

图里的每一层走的手续不完全一样。print_divider 和 print_header 都是 void 开头的，它们把线画完了、表头也印完了，控制权就交回到 main 的手里，数是一个都没有的。交回数的是哪一层呢，是末尾的 main 自己走到 `return 0` 的那一步，把 0 交给了系统，就是您刚才用 `echo $?` 收到的那个。main 跟 print_divider 在这样的手续里没有身份的差别，差别只在于谁是头一个被喊的，交回去的数又是给谁看的。

width 递进去了以后，函数里拿到的数跟 main 手里的还是不是同一个格子，count 和 sum 递给了函数，您在里头改上一笔，外头的数跟不跟着动，拿下一章的 copy.c 一试就知道。

## 把 scores.c 的报告打印抽成一个函数

[第 14 章](../03-control/14-loop-bounds.md)的 scores.c 收尾的时候印三行报告，印的是人数、平均分和最高分。这三行是 main 里一段独立的小活，正好请您拿来练本章的手艺：把它抽成一个能用的函数，印出来的字一个都不变。手边找不着 scores.c 的话也不要紧，本章的示例目录里备了一份 [ex1_scores.c](../../examples/04-functions/15-why-functions/ex1_scores.c)，就是您在第 14 章亲手做出来的 scores.c，拿它起头一样的。

```terminal 改之前的样子，拿它当比对的标准
$ gcc -std=c17 -Wall -Wextra ex1_scores.c -o ex1_scores
$ ./ex1_scores
请输入成绩（0 到 100，输入 -1 结束）：88
95
61
120
成绩要在 0 到 100 之间，这一个数不算。
-1
人数：3
平均分：81.3
最高分：95
```

练的时候您拷一份出来，或者另存成一份新的都行，原来的 scores.c 别动，第 19 章还要拿它当改之前的样子。做法是这样的：

- 函数的名字就叫 print_report，void 开头的，括号里收的是 `count`、`sum` 和 `max` 三个参数。
- 函数体就是 main 末尾算平均分的 if 加印三行报告的 printf，整段搬过去就是了，average 的格子也跟着搬进函数里。
- main 里原来的报告段呢，换成一句 `print_report(count, sum, max);` 就成了。

::: tip 搬就整段搬
算平均分的 if 和印报告的三行 printf 是连在一起的一段活，搬的时候整段一起进函数。留下半段在 main 里的话，编译是能过的，跑起来两头的输出却对不上，您从代码上还不容易一眼看出岔子来。搬完了就对一遍输出，对了再收工。
:::

抽完了就编译跑一遍，喂的是卡片里同一组数，印出来的三行报告要跟它逐字一样，一个数的差别都不许有。拿越界的数和 abc 分别逗它一回，提示都跟改之前的一个字不差，笔者都跑过了。参考答案也是备好了一份在示例目录里的，名字取的是 [ex1_scores_fn.c](../../examples/04-functions/15-why-functions/ex1_scores_fn.c)。

::: details 参考答案

```c
void print_report(int count, int sum, int max) {
    double average = 0.0;
    if (count > 0) {
        average = (double)sum / count;
    }
    printf("人数：%d\n", count);
    printf("平均分：%.1f\n", average);
    printf("最高分：%d\n", max);
}
```

main 里的调用是 `print_report(count, sum, max);`。笔者拿同一组输入把改之前改之后各跑了一遍，diff 下来的结果是逐字相同的，越界的 120 和字母 abc 那两组，两个文件停下的地方也是一个字不差的。

:::
