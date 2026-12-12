---
title: "把数据读进来"
description: "用 scanf 读整数和小数去计算，说清 & 在这里要的是什么，知道返回值是读到了几个。"
chapter: 8
order: 8
tags: [io]
difficulty: beginner
platform: host
c_standard: 17
---

# 把数据读进来

假如有个叫 add 的小程序，干的活是算两个数的和，它的数都是写死在代码里的：3 和 4 算出的是 7，同桌想算的却是 25 加 75，就得把源码改了再编，第三个人来了又得这么折腾一回。几回改的都是喂给程序的数，算的路子一点也没动。咱们让程序跑起来以后自己收数的话，同一份代码谁拿来都能算自己那一组的数，这个活 C 语言交给了一个叫 scanf 的函数。

## 程序开口要数了

子文件夹的建法您已经练了两回，回程也是老的样子，敲 `cd ~/c-journey` 回到c-journey 的根目录，`mkdir scanf` 建出本章的文件夹，`cd scanf` 走了进去。add_two.c 建好了以后，请您把下面的内容敲进去：

```c
#include <stdio.h>

int main(void) {
    int a = 0;
    int b = 0;
    printf("请输入两个整数，用空格隔开：");
    scanf("%d %d", &a, &b);
    printf("%d + %d = %d\n", a, b, a + b);
    return 0;
}
```

scanf 这一行是本章的新主角，咱们把它分成几段来读。它跟 printf 是一对搭档：printf 的活是把引号里的样子连着数送到屏幕上，scanf 的活是从键盘把数收进来。`"%d %d"` 这一段还是占位记号的用场，不过方向倒了个个儿：printf 里的 %d 是把数填进引号里印出来，scanf 里的 %d 是告诉它这里要收一个整数。printf 和 scanf 引号里的那一整串呢，有个统一的名字叫格式串。格式串里写了两个 %d 的话，scanf 收进来的也就是两个整数。

逗号后面的 `&a` 和 `&b` 是本章的生面孔，& 这个记号在前面几章里是没有露过面的。scanf 收到的数要装进格子里，装的位置它得知道。光有 a 这个名字的话，scanf 拿到的是 a 里装的数（此刻是 0），照着一个数是找不到格子的。带上 & 就不一样了，交给 scanf 的是 a 这个格子摆在哪，它照着位置把数装了进去。&a 叫 a 的地址，地址说的就是格子摆的位置，完整的故事在[讲地址的那一章](../06-pointers/24-addresses.md)才展开，这一章您借它的意思用就够了：& 交代的是把读到的数放进哪个格子。

```terminal 编译运行 add_two.c
$ gcc -std=c17 -Wall -Wextra add_two.c -o add_two
$ ./add_two
请输入两个整数，用空格隔开：3 4
3 + 4 = 7
```

卡片里 `请输入两个整数，用空格隔开：` 是程序打出来的提示，紧跟着的 3 4 是敲进去的，敲上去的字会被终端回显在提示后面。等您敲下回车，scanf 收数的动作才真正开始，3 和 4 分别装进了 a 和 b，末一行印出来的 7 就是 a + b。您在自己终端里跑的时候敲完 3 4 按回车，屏幕上出来的就跟卡片一模一样。

您把两个数敲成两行也行：

```terminal 数各占一行也能读
$ ./add_two
请输入两个整数，用空格隔开：3
4
3 + 4 = 7
```

%d 收数的时候一路跳过空格、回车这一类的空白，碰见下一个数了才停，所以 3 回车 4 回车读进来的还是 3 和 4，这您在两行输入的卡片里见过了。格式串里那个空格的用处跟这个是一路的，说的是这个位置上空白有几个都不要紧。

## 格式串里写了什么就得给什么

格式串里放的不光是占位记号，普通字符也是能放的，写了什么，输入就得原样配什么。comma.c 把空格换成了逗号，咱们跑一下看：

```c
#include <stdio.h>

int main(void) {
    int a = 0;
    int b = 0;
    printf("请输入两个整数，用逗号隔开：");
    scanf("%d,%d", &a, &b);
    printf("%d + %d = %d\n", a, b, a + b);
    return 0;
}
```

```terminal 逗号格式串配逗号输入
$ gcc -std=c17 -Wall -Wextra comma.c -o comma
$ ./comma
请输入两个整数，用逗号隔开：3,4
3 + 4 = 7
```

逗号是格式串里写的普通字符，scanf 收数的时候就得在输入里找它，找到了才接着装第二个数。咱们给 comma.c 喂两回输入。给进去的是 3,4 的话，两个数都装上了，印出来的和是 7。要是给进去的是 3 4，scanf 装完了 3 以后接着要找逗号，输入里跟着的不是逗号，找不着它就停了手，第二个 %d 其实连轮都没轮到，b 里装的还是声明时候的 0，印出来的和就成了下面的样子：

```terminal 空格输入喂给逗号格式串
$ ./comma
请输入两个整数，用逗号隔开：3 4
3 + 0 = 3
```

报错是一个都没有的，算的却是一组没凑齐的数。它收到了几个，scanf 自己心里是有数的，您问它就能问出来，下一节印的就是它报的数。

## 读到了几个，返回值说的就是几

scanf 把数收完了会交回来一个数，交回来的数有个名字，名字叫的是返回值，说的是这一趟读到了几个。咱们拿 howmany.c 把这个数接住印出来看看：

```c
#include <stdio.h>

int main(void) {
    int a = 0;
    int b = 0;
    int got = 0;
    printf("请输入两个整数：");
    got = scanf("%d %d", &a, &b);
    printf("读到了 %d 个\n", got);
    printf("a 是 %d，b 是 %d\n", a, b);
    return 0;
}
```

```terminal 返回值是读到的个数
$ gcc -std=c17 -Wall -Wextra howmany.c -o howmany
$ ./howmany
请输入两个整数：3 4
读到了 2 个
a 是 3，b 是 4
$ ./howmany
请输入两个整数：3
读到了 1 个
a 是 3，b 是 0
```

头一回两个数都到齐了，scanf 交回来的是 2。第二回您只给了一个数，回车敲完输入就到头了，scanf 还想收的数没有来，等来的是输入的结尾，交回来的就是 1，b 里装的还是声明时候的 0。您自己跑到这一步的话，敲完 3 按了回车程序会停在那儿等下一个数，把键盘上的 ++ctrl+d++ 敲下去，它就知道输入到头了，交回来的也是 1。笔者头一回跑到这儿的时候，回车敲完了就一直干等着，只当程序坏了，其实它是在等第二个数，等笔者把 ++ctrl+d++ 敲下去它才放手，这一下您就不用再等了。返回值对不上您要的个数，就是输入出了岔子的信号，顺着它查下去程序就不会被喂歪了，怎么查是[下一章](09-check-input.md)的正题，本章您把返回值认下来就够用了。

## 读小数得用 %lf

整数收进来用的是 %d、double 的格子用的是 %lf，收数的记号也得按格子的类型来配。price.c 收的是一件商品的价钱，咱们跑一遍：

```c
#include <stdio.h>

int main(void) {
    double price = 0.0;
    printf("请输入一件商品的价钱：");
    scanf("%lf", &price);
    printf("价钱是 %.2f\n", price);
    return 0;
}
```

```terminal 编译运行 price.c
$ gcc -std=c17 -Wall -Wextra price.c -o price
$ ./price
请输入一件商品的价钱：3.5
价钱是 3.50
```

敲进去的 3.5 装进 double 的格子，%.2f 印出来的是 3.50。float 的格子配的记号才是 %f，浮点数本书统一用的是 double，您把 %lf 跟 double 配成一对就够用了。

%f 和 %lf 交错着用会怎么样，亲手看一回就有数了。请您把 price.c 的内容敲进临时文件 bad_fmt.c，%lf 那里改成了 %f，反面教材看完就删了它：

```c
#include <stdio.h>

int main(void) {
    double price = 0.0;
    printf("请输入一件商品的价钱：");
    scanf("%f", &price);
    printf("价钱是 %.2f\n", price);
    return 0;
}
```

```bash
gcc -std=c17 -Wall -Wextra bad_fmt.c -o bad_fmt
```

```text
bad_fmt.c: In function ‘main’:
bad_fmt.c:6:13: warning: format ‘%f’ expects argument of type ‘float *’, but argument 2 has type ‘double *’ [-Wformat=]
    6 |     scanf("%f", &price);
      |            ~^   ~~~~~~
      |             |   |
      |             |   double *
      |             float *
      |            %lf
```

warning 说的是 format 那一段：%f 要的是 float 的地址，&price 给的是 double 的地址，两个尺寸是对不上的，警告末尾还把 %lf 给您标出来了。它归的是 warning 那一档，提个醒的那一类，分量在[讲读报错的那一章](../01-first-program/03-read-the-error.md)里分过了。提醒归提醒程序照样编了出来，可跑起来的话 scanf 会照 %f 的意思把数往 float 那么大的地方装，double 的格子的宽度是它的两倍，装完的样子没有人担保，这一手归在未定义行为的名下。bad_fmt.c 笔者在沙箱里真跑过一回，喂进去的是 3.5，印出来的是 0.00，读到的钱数整个丢了，而且换成别的机器不一定还是 0.00，未定义行为就是这个说不准的样子。这一章的用法您记成一对就行，%lf 配 double、%f 配 float 的搭配别搞反了。

## 输入是一串排队的字符

到现在为止咱们眼里的输入是 3 4 两个数，敲的时候是 3、空格、4 挨个进来的，末了还有回车自带的换行符。scanf 面对的这串字符，它是从头往后取的，取走的字符用完就没，没轮到的原地方排队等着。leftover.c 干的就是给这个模型找实证的活，咱们跑一遍：

| 输进来的字符 | scanf 怎么对它 | 它的下场 |
| --- | --- | --- |
| 3 | 装进 a | 取走了 |
| 空格 | 跳过，找下一个数 | 取走了 |
| 4 | 装进 b | 取走了 |
| 换行符（回车） | 没人碰它 | 留在原地 |

表里的换行符就是您敲回车时发进去的字符，scanf 装完两个数就收工了，这个换行符是它没碰的，字符就留在了输入里。干这个活的是 getchar()，它跟 scanf 一样是 `<stdio.h>` 里的函数，getchar 和输入的队伍是[讲计数循环的那一章](../03-control/13-for.md)细讲的，这一章只借它读走一个字符的本事，交回来的编号用 %d 印出来一看便知。leftover.c 在 scanf 后面跟了一句 getchar：

```c
#include <stdio.h>

int main(void) {
    int a = 0;
    int b = 0;
    int left = 0;
    printf("请输入两个整数：");
    scanf("%d %d", &a, &b);
    left = getchar();
    printf("留在输入里的字符，编号是 %d\n", left);
    return 0;
}
```

```terminal getchar 读到的是留下的换行符
$ gcc -std=c17 -Wall -Wextra leftover.c -o leftover
$ ./leftover
请输入两个整数：3 4
留在输入里的字符，编号是 10
```

印出来的是 10。[讲类型的那一章](06-types.md)印过的 65 是 'A' 的编号，10 也是同一张表上的号，对应的是换行符。笔者头一回对着 10 愣了半天，把编号表翻出来对照了才认出它。您敲下的回车变成换行符排在 4 的后面，scanf 带走了 3、空格、4，换行符留在了原地，getchar 一伸手就读到了它。留在输入里的东西不会自己消失，下一回 scanf 跟它们打交道的场合马上就来，怎么打交道才不出岔子的事，[下一章](09-check-input.md)干的就是这个。

## 读三个数算平均分

三个数的收法是练习的题。读三个整数、算出平均分的活，请您用一份新建的 average3.c 干出来，印的时候用 %.2f 留两位。给程序的输入是 82、90、76，一行给完的话最省事，程序印出来的样子在下面，对上了就算过关：

```text
平均分是 82.67
```

::: details 参考答案

答案咱们存了一份在 [ex1_average3.c](../../examples/02-data/08-scanf/ex1_average3.c) 里：

```c
#include <stdio.h>

int main(void) {
    int a = 0;
    int b = 0;
    int c = 0;
    printf("请输入三个整数，用空格隔开：");
    scanf("%d %d %d", &a, &b, &c);
    printf("平均分是 %.2f\n", (a + b + c) / 3.0);
    return 0;
}
```

```terminal 编译运行 ex1_average3.c
$ gcc -std=c17 -Wall -Wextra ex1_average3.c -o ex1_average3
$ ./ex1_average3
请输入三个整数，用空格隔开：82 90 76
平均分是 82.67
```

答案的门道咱们挨个看一遍。格式串里的三个 %d 一一对着三个格子。求平均的算式是 `(a + b + c) / 3.0`，除号右边写的 3.0 带了小数点，除法走的是浮点的路子，上一章的道理在这儿又用上了。输入是 82、90、76 的时候，对上的是 82.67。

:::

add_two 那儿还剩一个小实验：您再喂它一回 3 和 4，只是中间的空格换成了逗号，看看这一回 b 里装的是几。
