---
title: "字符串是字符数组"
description: "把文字装进 char 数组，认得结尾的收尾记号，分清 sizeof 和 strlen，挑安全的函数装文字，用 fgets 读一整行。"
chapter: 22
order: 22
tags: [strings]
difficulty: beginner
platform: host
c_standard: 17
---

# 字符串是字符数组

光有分数的成绩表是拿不出手的，所以名字也得跟着记下来。90 分是 Li Lei 的，85 分是 Wang Fang 的，分数您已经会装进 int 的数组了，名字也是要装的东西，装它的还是数组，不过是 char 的数组，装的是一格一个字符。

双引号包住的一串字符，C 语言里是叫字符串的，装它的还是 char 的数组，装在末格的是一个编码为 0 的收尾记号，什么字都不对应的就是它。卡片照旧是笔者在 Ubuntu 24.04 的 gcc 13.3.0 里录的，跟您装的是同一套环境。

strings 是本章的家。您做完上一章的时候终端还待在 bounds 里，回程的 cd ~/c-journey 还是省不得的，不然 strings 就建到 bounds 的里面去了。

```bash
cd ~/c-journey
mkdir strings
cd strings
```

## 把一句话装进 char 的数组

char 的每一格装的是一个字符，一句话装进数组靠的还是声明的老路，不过初值给的是一对双引号，花括号里的数是 int 数组的给法。请您敲进 [name_array.c](../../examples/05-arrays-text/22-strings/name_array.c)：

```c
#include <stdio.h>

int main(void) {
    char name[8] = "Li Lei";
    char city[] = "Hangzhou";
    printf("名字：%s\n", name);
    printf("城市：%s\n", city);
    printf("name 占 %zu 个字节，city 占 %zu 个字节\n", sizeof(name), sizeof(city));
    return 0;
}
```

```terminal 编译并运行
$ gcc -std=c17 -Wall -Wextra name_array.c -o name_array
$ ./name_array
名字：Li Lei
城市：Hangzhou
name 占 8 个字节，city 占 9 个字节
```

输出里的 `%zu` 是新面孔，它就是印 `sizeof` 这类计数用的占位记号，您往后照着写就成，计数的类型讲到的时候再细说。

双引号里的 6 个字符是照顺序进了 name 的格子的，编译器跟着补了一个收尾的记号，收尾记号的写法是 \0，它的编码是 0。printf 印文字用的是 %s，%s 也是占位记号的一种，数组名是交给它的，它就从第一格一路印到了收尾记号，记号自己是一个字都不印的。name 声明了 8 格，您数一数它装下的，其实是完整的一句话：6 个字符的字，一个收尾的记号，剩下的最后一格空着装的也是 0，初始化列表没给到的格子是一律补 0 的，int 的数组是这样，char 的数组也是这样。

city 的方括号是空着的，格数就是编译器数的：Hangzhou 的 8 个字符，加上收尾记号的一格，数出来的是 9 格，您在卡片上看见的 9 个字节就是这么来的。声明的时候方括号里写不写数，两条路都是走得通的，格子数给够了，写的那个数就得写对了。

## 一格一格看，末格装的是 0

收尾记号是编译器补的，补在了哪一格，咱们的眼睛得亲眼看过才算数。请您敲进 [dump_chars.c](../../examples/05-arrays-text/22-strings/dump_chars.c)，它把 word 的每一格连编号一起印出来，装的是编码：

```c
#include <stdio.h>

int main(void) {
    char word[] = "Li Lei";
    int slots = (int)sizeof(word);
    for (int i = 0; i < slots; i = i + 1) {
        printf("word[%d] 装的是 %d\n", i, word[i]);
    }
    return 0;
}
```

```terminal 每一格连编码一起印
$ gcc -std=c17 -Wall -Wextra dump_chars.c -o dump_chars
$ ./dump_chars
word[0] 装的是 76
word[1] 装的是 105
word[2] 装的是 32
word[3] 装的是 76
word[4] 装的是 101
word[5] 装的是 105
word[6] 装的是 0
```

char 您是认识的，‘A’ 是 65 就是[讲类型的那一章](../02-data/06-types.md)教您的，L 是排在它后面 11 位的，算出来的编码是 76，i 的编码是 105，e 对应的是 101，连空格都有自己的编码 32。六格装的是字，第七格装的是收尾，word[6] 装的正是 0，它就是双引号后面编译器补上的收尾记号，\0 是它在源代码里的写法。卡片上印出来的是七格，六格字带的是一格收尾，word 的 sizeof 量出来是 7，跟卡片是对得上的。

printf 的 %s 印到它就收手，strlen 数字符数到的也是它，往后 string.h 里的函数认的都是这个记号，它是字符串真正的边界，数组是几格它反而是不知道的。您在卡片上亲眼看见的 0，往后是一直要陪着咱们的。

## sizeof 量的是数组，strlen 数的是字符

摆在同一张卡片上的两个数，量的不是同一件事。sizeof 报的是声明里的格数，这个数在编译的时候就定下来了，strlen 是程序跑起来才去数的，从第一格数到收尾记号前面的部分，数的是真装进去的字符个数。strlen 的家在 string.h 里，请它进场的是文件顶上的 #include <string.h>。请您敲进 [measure.c](../../examples/05-arrays-text/22-strings/measure.c)，三种装法是摆在一块儿比的：

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    char name[8] = "Li Lei";
    char packed[] = "Li";
    char roomy[8] = "Li";
    printf("name：占 %zu，strlen 是 %zu\n", sizeof(name), strlen(name));
    printf("packed：占 %zu，strlen 是 %zu\n", sizeof(packed), strlen(packed));
    printf("roomy：占 %zu，strlen 是 %zu\n", sizeof(roomy), strlen(roomy));
    return 0;
}
```

```terminal sizeof 和 strlen 各量各的
$ gcc -std=c17 -Wall -Wextra measure.c -o measure
$ ./measure
name：占 8，strlen 是 6
packed：占 3，strlen 是 2
roomy：占 8，strlen 是 2
```

name 声明了 8 格，strlen 数出来的却是 6，差出来的是收尾记号加一格空格子。packed 的方括号是空着的，编译器数给它的是 2 个字符加收尾，3 格就是它要的全部。roomy 跟 packed 装的是同一串字，声明却写了 8 格，strlen 数出来的还是 2，因为 roomy 里排着头一个的收尾记号在第 2 格，后头 6 个空格子它是一格都不看的。咱们把三行输出对着声明念一遍，三个数就都对上了号。

strlen 交回来的数也是拿 %zu 印的，它跟 sizeof 交的是同一个计数类型。笔者是这么用的：要问数组装不装得下一段文字，看的是 sizeof，要问装了几个字符，看的是 strlen。两个数混着用是要出事的，后头的 strncpy 就坏在这个分寸上。

## 数一句话里有几个字母

格子是一个一个排的，处理文字的路子也就是一格一格地过。count_letters.c 的活是数一句话里有几个字母，请您敲进 [count_letters.c](../../examples/05-arrays-text/22-strings/count_letters.c)：

```c
#include <stdio.h>

int main(void) {
    char line[] = "practice makes perfect";
    int count = 0;
    for (int i = 0; line[i] != '\0'; i = i + 1) {
        if ((line[i] >= 'a' && line[i] <= 'z') || (line[i] >= 'A' && line[i] <= 'Z')) {
            count = count + 1;
        }
    }
    printf("这句话是 %s\n", line);
    printf("字母有 %d 个\n", count);
    return 0;
}
```

```terminal 字母挨个查一遍
$ gcc -std=c17 -Wall -Wextra count_letters.c -o count_letters
$ ./count_letters
这句话是 practice makes perfect
字母有 20 个
```

循环的条件是 `line[i] != '\0'`，您跟着 i 走到装收尾记号的格子，条件就不成立了，循环也就停了。成绩数组的循环靠长度收尾，长度是 sizeof 相除算出来的，那个遍历的写法在 [讲数组的那一章](20-arrays.md) 里，文字的循环靠收尾记号收尾，数组是几格它是根本不用知道的。字母的判断用的是编码的范围，小写的从 a 到 z，大写的从 A 到 Z，落进范围的格子才给 count 加上一，空格是不在范围里的，就从它身上走过去了。practice 出的是 8 个，makes 出的是 5 个，perfect 出的是 7 个，加起来正是卡片上的 20。

## 小写换大写，换的是格子里的编码

大写小写在编码表里是排成两段的，小写的一段在下面，比大写的正好高出 32：‘a’ 对应的是 97，‘A’ 对应的是 65。所以换的手续是减掉 32，或者照 [to_upper.c](../../examples/05-arrays-text/22-strings/to_upper.c) 的写法把它敲进来，存的名字也是 to_upper.c，它减掉的是 ‘a’ 的编码，加上的是 ‘A’ 的编码，一进一出抵掉的正是 32。您要验这个数的话，把 dump_chars 里的 word 换成 “a”，再跑出来的就是两行：word[0] 装的是 97，word[1] 装的是 0。第二行的 0 是收尾记号的编码，word 换成了 “a”，sizeof 数出来的格子数是 2，循环连收尾的格子也印了一遍。

```c
#include <stdio.h>

int main(void) {
    char motto[] = "score counts";
    printf("换之前是 %s\n", motto);
    for (int i = 0; motto[i] != '\0'; i = i + 1) {
        if (motto[i] >= 'a' && motto[i] <= 'z') {
            motto[i] = (char)(motto[i] - 'a' + 'A');
        }
    }
    printf("换之后是 %s\n", motto);
    return 0;
}
```

```terminal 小写全数换大写
$ gcc -std=c17 -Wall -Wextra to_upper.c -o to_upper
$ ./to_upper
换之前是 score counts
换之后是 SCORE COUNTS
```

算出来的新编码是用 = 存回格子的，`motto[i]` 就从装小写换成了装大写。空格的编码不在小写字母的范围里，if 把它放过去了，大写字母也是一样的放法，所以换完的是 SCORE COUNTS，您在卡片上还能找到空格，它是一步都没挪的。

## 搬文字的函数住在 string.h 里

一格一格的手工活是底子，常用的手续 string.h 里都备好了函数。strcpy 干的是把一串字搬进数组，strcat 干的是把一串字接到数组的末尾，strlen 您刚见过，strcmp 比的是两串字谁排在前面。请您敲进 [string_funcs.c](../../examples/05-arrays-text/22-strings/string_funcs.c)：

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    char cmd[16];
    strcpy(cmd, "hello");
    printf("strcpy 装进去的是 %s\n", cmd);
    strcat(cmd, ".c");
    printf("strcat 接上去的是 %s\n", cmd);
    printf("strlen 数出来是 %zu 个字符\n", strlen(cmd));

    char a[8] = "Li";
    char b[8] = "Wang";
    printf("strcmp(Li, Wang) 是 %d\n", strcmp(a, b));
    printf("strcmp(Wang, Li) 是 %d\n", strcmp(b, a));
    printf("strcmp(Li, Li) 是 %d\n", strcmp(a, a));
    return 0;
}
```

```terminal 四个函数各演一遍
$ gcc -std=c17 -Wall -Wextra string_funcs.c -o string_funcs
$ ./string_funcs
strcpy 装进去的是 hello
strcat 接上去的是 hello.c
strlen 数出来是 7 个字符
strcmp(Li, Wang) 是 -11
strcmp(Wang, Li) 是 11
strcmp(Li, Li) 是 0
```

strcpy 的两个参数，前头的是目的地，后头的是来源，hello 是这么搬进 cmd 的。strcat 接的是末尾，收尾记号是它的下手处，`.c` 是从那儿一路写下去的，写完了还得补一个新的收尾记号，cmd 里就凑出了 hello.c。这一对名字您是眼熟的，hello.c 和 hello 正是您在第 1 章的文件夹里见过的一对。

strcmp 交回来的数得学着读，0 是一模一样的意思，0 以外的数说的都是有差别的，头一个不相同的字符定的是谁排在前面，编码小的那串交回来的就是负数，大的那串交回来的就是正数。L 的编码是 76，W 的编码是 87，Li 对 Wang 交回的正是 76 减 87 的 -11。笔者在这里多说一句：担保得了的只有正负号，交回来的具体数是各家实现随自己定的，所以判断相等要写 `strcmp(a, b) == 0`，把返回值当成 1 和 -1 来比是靠不住的。

## strcpy 不看目的地多大，ASan 当场按住

strcpy 搬字的时候，来源是要一路送到收尾记号为止的，目的地的格子数它是一个字都不问的。目的地小了会出什么事，请您亲手抓一回。请您把下面的程序敲进一个存成 tight_copy.c 的临时文件，练完了就删：

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    char name[8];
    strcpy(name, "Maximilian");
    printf("存下的是 %s\n", name);
    return 0;
}
```

```terminal 编译带出警告，跑起来当场崩
$ gcc -std=c17 -Wall -Wextra tight_copy.c -o tight_copy
tight_copy.c: In function ‘main’:
tight_copy.c:6:5: warning: ‘__builtin_memcpy’ writing 11 bytes into a region of size 8 overflows the destination [-Wstringop-overflow=]
    6 |     strcpy(name, "Maximilian");
      |     ^~~~~~~~~~~~~~~~~~~~~~~~~~
tight_copy.c:5:10: note: destination object ‘name’ of size 8
    5 |     char name[8];
      |          ^~~~
$ ./tight_copy
存下的是 Maximilian
*** stack smashing detected ***: terminated
```

Maximilian 是 10 个字符长的名字，加上了收尾记号一共是 11 个字节，name 是只开得下 8 格的。gcc 在编译的时候就看不下去了，警告的原话是 writing 11 bytes into a region of size 8，可警告是拦不住运行的，程序是照编照跑的，您在卡片上看见的次序是 printf 把 Maximilian 印了出来，main 收尾的时候踩到了 Ubuntu 给每个程序垫的栈护栏，系统当场就把程序打死了。多出去的 3 个字节落到了格子外头，踩没踩着要紧的东西是看布局的运气，越界跑出来的数一回都当不得真，这句话在这里是照旧管用的。

请您照[讲越界的那一章](21-out-of-bounds.md)的法子，带上 -g 和 -fsanitize=address 的选项再编一回、跑一回：

```terminal ASan 按住了写出去的那一下
$ gcc -std=c17 -Wall -Wextra -g -fsanitize=address tight_copy.c -o tight_copy_asan
tight_copy.c: In function ‘main’:
tight_copy.c:6:5: warning: ‘__builtin_memcpy’ writing 11 bytes into a region of size 8 overflows the destination [-Wstringop-overflow=]
    6 |     strcpy(name, "Maximilian");
      |     ^~~~~~~~~~~~~~~~~~~~~~~~~~
tight_copy.c:5:10: note: destination object ‘name’ of size 8
    5 |     char name[8];
      |          ^~~~
$ ./tight_copy_asan
=================================================================
==139==ERROR: AddressSanitizer: stack-buffer-overflow on address 0x73a443900028 at pc 0x73a445efb303 bp 0x7ffe37db4270 sp 0x7ffe37db3a18
WRITE of size 11 at 0x73a443900028 thread T0
    #0 0x73a445efb302 in memcpy ../../../../src/libsanitizer/sanitizer_common/sanitizer_common_interceptors_memintrinsics.inc:115
    #1 0x5afbd1f442ca in main /home/student/c-journey/strings/tight_copy.c:6
    #2 0x73a445a2a1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #3 0x73a445a2a28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #4 0x5afbd1f44164 in _start (/home/student/c-journey/strings/tight_copy_asan+0x1164) (BuildId: f0cffe6ed13f88e2242e7e0c28ef7cff3441f954)

Address 0x73a443900028 is located in stack of thread T0 at offset 40 in frame
    #0 0x5afbd1f44238 in main /home/student/c-journey/strings/tight_copy.c:4

  This frame has 1 object(s):
    [32, 40) 'name' (line 5) <== Memory access at offset 40 overflows this variable
SUMMARY: AddressSanitizer: stack-buffer-overflow ../../../../src/libsanitizer/sanitizer_common/sanitizer_common_interceptors_memintrinsics.inc:115 in memcpy
```

ERROR 一栏说的是 stack-buffer-overflow，栈上的格子出了界。WRITE of size 11 说的是这回干的是写，写的是 11 个字节，10 个字符加收尾记号凑成的正好是 11。name 的 8 个字节在栈上占第 32 到 40 的位置，出事的地方在 40，正是多出去的头一个字节。#0 那一行挂的是 memcpy 的名字，gcc 把 strcpy 换成了一个等价的搬字节的函数来做，指到您程序的行是 tight_copy.c:6，正是 strcpy 干活的那一行。头上的 0x 开头的地址、139 这个进程号，还有括号里的 BuildId（一串十六进制，认的是编译的环境，换到您的机器上多半就是另一个值）是回回不同的，报告的后半段（影子字节、对照表和 HINT）跟这次的事关系不大，笔者没贴，路径里的 /home/student 换成您的用户名，就是您那边的样子。

::: warning strcpy 和 strcat 都不问目的地多大
strcpy 干的是把来源一路送到收尾记号为止，strcat 接在末尾也是一路写下去的，目的地的格子数它们是一个字都不问的。目的地装不下的来源，写出去的就是格子外头的内存。装文字的头一步是看目的地装不装得下，这个判断得您自己做，拿不准的场合，下面两节是现成的出路。
:::

## scanf 读单词，宽度要报上去

文字要收进来的话，scanf 也是办得了的，用的占位记号是 %s。scanf 读一个单词的写法，跟读整数是并排的，数组名是直接交过去的，& 是不写的，写了的话 gcc 倒是要挑刺的，数组的名字交出去的是什么，[讲地址的那一章](../06-pointers/24-addresses.md)会正面讲。请您敲进 [read_name.c](../../examples/05-arrays-text/22-strings/read_name.c)：

```c
#include <stdio.h>

int main(void) {
    char name[20];
    char again[20];
    printf("名字：");
    scanf("%19s", name);
    printf("存下的是 %s\n", name);
    printf("再读一个：");
    scanf("%19s", again);
    printf("第二个是 %s\n", again);
    return 0;
}
```

%19s 里的 19 是宽度，说的是这一回最多收 19 个字符。name 声明的是 20 格，收尾记号是要占一格的，所以宽度报的是格数减 1，这个减 1 办法是死的，数组声明的是几格，宽度就报比它小 1 的数。提示的末尾没带 \n，光标是停在冒号后面的，跟成绩程序是一个样式的。这回咱们喂它一个 29 个字符的长名字，名字是 29 个字符的 Maximilianfernandovonhabsburg：

```terminal 长名字喂进去，录的是真终端
$ gcc -std=c17 -Wall -Wextra read_name.c -o read_name
$ ./read_name
名字：Maximilianfernandovonhabsburg
存下的是 Maximilianfernandov
再读一个：第二个是 onhabsburg
```

再读一个：的后面紧贴着的就是结果，键盘是根本没轮到敲的。29 个字符的名字，前 19 个进了 name，剩下的 onhabsburg 这 10 个字符留在了输入里，第二个 scanf 一上来就把它们收走了。%d 读完数把换行符留在输入里的事，[讲输入检查的那一章](../02-data/09-check-input.md)说过，%s 也是同一副脾气的，它是读到空白就收手的，没读到的全留在输入里。拦腰截断是新添的麻烦，宽度报小 1 的数，截断是躲掉了，留下的尾巴还是要靠下一回的读取去消化，输入是没超长的，第二个 scanf 就安安分分地等您敲了。

::: warning %s 不报宽度，数组多大都拦不住
scanf 的 %s 也可以不报宽度地写，写成不报宽度的 %s，它对一行里有多长的词是没有概念的，多长它都是照收的，数组多大都是拦不住的。您写 %s 的每一回，宽度都是得跟着数组报上去的。
:::

## snprintf 挤不下就截短，收尾记号一定在

strcpy 的险处在于它不问目的地，snprintf 是问的。snprintf 的参数排的是四样：目的地、大小、格式串、来源。大小传的是 sizeof(name)，数组改了格数，这一句也是不用跟着改的。请您敲进 [safe_copy.c](../../examples/05-arrays-text/22-strings/safe_copy.c)：

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    char name[8];
    char full[] = "Maximilian";
    int written = snprintf(name, sizeof(name), "%s", full);
    printf("存下的是 %s\n", name);
    printf("本该写 %d 个字符，strlen 数出来是 %zu\n", written, strlen(name));
    return 0;
}
```

```terminal 装不下就截短，格子外头一步不迈
$ gcc -std=c17 -Wall -Wextra safe_copy.c -o safe_copy
$ ./safe_copy
存下的是 Maximil
本该写 10 个字符，strlen 数出来是 7
```

snprintf 写进格子的字节数是不超过大小这个数的，末位是留给收尾记号的，装得下的就全装，装不下的就截短。Maximilian 的 10 个字符只进去 7 个，收尾记号占的是第 8 格，格子里是一个完整的字符串。它交回来的数说的是不挤的话本该写多少个字符，您拿 10 对 7 一比，差出来的 3 个就是被截掉的，装没装完是比一下就知道的。往 char 数组里装文字的活，笔者给自己定下的路数是固定走 snprintf，截短丢的是尾巴，格子外头是一步都没迈出去的。

## strncpy 不担保收尾的记号

string.h 里还住着另一个搬字的函数，它的名字是 strncpy，比 strcpy 多出来的是字节数 n。来源比 n 短的情形，它搬完了来源还要把剩下的格子全补上收尾的 0，来源长过 n 的情形，它搬满了 n 个就收手，收尾记号是不补的。实际的用法里，来源长过 n 的情形才是常见的，请您把下面的程序敲进一个存成 trunc_copy.c 的临时文件，练完了就删：

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    char name[8];
    strncpy(name, "Maximilian", sizeof(name));
    printf("strlen 数出来是 %zu\n", strlen(name));
    return 0;
}
```

```terminal gcc 提了一句，裸跑看着是对的
$ gcc -std=c17 -Wall -Wextra trunc_copy.c -o trunc_copy
trunc_copy.c: In function ‘main’:
trunc_copy.c:6:5: warning: ‘strncpy’ output truncated copying 8 bytes from a string of length 10 [-Wstringop-truncation]
    6 |     strncpy(name, "Maximilian", sizeof(name));
      |     ^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
$ ./trunc_copy
strlen 数出来是 8
```

gcc 的警告到了，说的是搬进来的 8 个字节不带收尾，可程序跑起来是不崩的，strlen 交回来的 8 正好是格数，看着竟像是对的。口径在这儿又用上了：程序没崩是不等于对的。strlen 是不知道数组有几格的，它是一路数到 0 才收手的，8 格数完了还没见着 0，它就接着往格子外头数了下去，交回来的 8 是运气，挨着 name 的那个字节恰好装的是 0，运气是跟着布局换的，这个数是当不得证据的。请您照旧带上 -g 和 -fsanitize=address 的选项再编一回、跑一回：

```terminal ASan 抓到了伸出去的那一下
$ gcc -std=c17 -Wall -Wextra -g -fsanitize=address trunc_copy.c -o trunc_copy_asan
trunc_copy.c: In function ‘main’:
trunc_copy.c:6:5: warning: ‘strncpy’ output truncated copying 8 bytes from a string of length 10 [-Wstringop-truncation]
    6 |     strncpy(name, "Maximilian", sizeof(name));
      |     ^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
$ ./trunc_copy_asan
=================================================================
==153==ERROR: AddressSanitizer: stack-buffer-overflow on address 0x7e5150d00028 at pc 0x7e515327d96f bp 0x7ffe5a644500 sp 0x7ffe5a643ca8
READ of size 9 at 0x7e5150d00028 thread T0
    #0 0x7e515327d96e in strlen ../../../../src/libsanitizer/sanitizer_common/sanitizer_common_interceptors.inc:391
    #1 0x5a6f4f15b305 in main /home/student/c-journey/strings/trunc_copy.c:7
    #2 0x7e5152e2a1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #3 0x7e5152e2a28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #4 0x5a6f4f15b184 in _start (/home/student/c-journey/strings/trunc_copy_asan+0x1184) (BuildId: 5ddcce699ac946ee3ed49f29f5942f7bd4304c7e)

Address 0x7e5150d00028 is located in stack of thread T0 at offset 40 in frame
    #0 0x5a6f4f15b258 in main /home/student/c-journey/strings/trunc_copy.c:4

  This frame has 1 object(s):
    [32, 40) 'name' (line 5) <== Memory access at offset 40 overflows this variable
SUMMARY: AddressSanitizer: stack-buffer-overflow ../../../../src/libsanitizer/sanitizer_common/sanitizer_common_interceptors.inc:391 in strlen
```

这回 ERROR 挂在 strlen 的名下，说的是 READ of size 9，数字符的动作数了 9 个字节，8 格装满的后面那 1 个，正是它伸到格子外头摸的那一下，出事的位置在 40，贴着 name 的 8 个字节。地址、进程号照旧是回回不同的，BuildId 认的也是环境，到了您的机器上多半是另一个值，报告的后半段（影子字节、对照表和 HINT）是没贴的。真要留着 strncpy 用的，收尾记号就得您自己补，`name[7] = '\0';` 存入的是 0，代价是第 8 个字符让了位。笔者是宁愿走 snprintf 的，收尾一步就留死了，strncpy 的脾气怪，能不碰的就不碰。

## fgets 认的是一整行

scanf 的 %s 到空白就停，Li Lei 这样的名字它只肯交 Li，空格后面它是不要的。要一整行的话，fgets 是干这活合手的工具。请您敲进 [read_line.c](../../examples/05-arrays-text/22-strings/read_line.c)：

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    char name[20];
    printf("名字：");
    fgets(name, sizeof(name), stdin);
    printf("带换行量出来是 %zu 个字符\n", strlen(name));
    size_t len = strlen(name);
    if (len > 0 && name[len - 1] == '\n') {
        name[len - 1] = '\0';
    }
    printf("去了换行是 %s，%zu 个字符\n", name, strlen(name));
    return 0;
}
```

fgets 的三样东西是数组、大小、输入源。代码里的 `size_t` 就是前头说过的那个计数类型（`strlen` 和 `sizeof` 交的都是它），存长度的变量用它来声明是合身的。stdin 是输入的学名，键盘进来的就是它，[讲输入检查的那一章](../02-data/09-check-input.md)给它报过户口。您把 sizeof(name) 传进大小的位置，它最多收的是大小减 1 个字符，末格是留给收尾记号的，这一点跟 scanf 的宽度是同一个分寸。跟 %s 不一样的地方在两处：它认的是行，回车之前的一串字符连空格一起全收，回车符它自己也是收进字符串里的。Li Lei 是敲进去了，量出来的却是 7 个字符，第 7 个就是跟在 i 后面的换行符：

```terminal 读的是一整行，换行跟着进了数组
$ gcc -std=c17 -Wall -Wextra read_line.c -o read_line
$ ./read_line
名字：Li Lei
带换行量出来是 7 个字符
去了换行是 Li Lei，6 个字符
```

换行不摘的话是会碍事的，印出来多的是一行，量出来的多的是一个数，所以您在 read_line.c 里写下的 if 干的就是摘的活：量出来的数减 1 是末格的下标，末格装的是 \n，就把收尾的 \0 存了进去，换行就换成了收尾记号，strlen 再量就是 6 了。到了 [讲读文件的那一章](../07-files-modules/30-files-read.md)，用的还是 fgets，stdin 换成文件就是了，读行的路数是一个样子的。

## 把名字读进来，数一数再倒着印

练习的名字是要带空格的，Li Lei 是两个词凑成的，`%s` 是读不全的。请您新建一个程序，把带空格的名字读进来，把它的字符数印出来，再把倒过来的写法印一遍，输入给的是 Li Lei，预期看到的是下面这样：

```text 名字的字符数和倒过来的写法
名字：Li Lei
Li Lei 有 6 个字符
ieL iL
```

倒着印的路子提一句：strlen 量出来的数减 1 是末格的下标，您从那儿起头，一路减到 0 就收了，一格一个 `%c` 地印。

::: details 参考答案
答案的源文件是 [ex1_name_reverse.c](../../examples/05-arrays-text/22-strings/ex1_name_reverse.c)，读行的活是 fgets 干的，摘换行是 strlen 加 if 干的，您敲出来跑一遍，卡片上的三行就是验收的凭据：

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    char name[20];
    printf("名字：");
    fgets(name, sizeof(name), stdin);
    size_t len = strlen(name);
    if (len > 0 && name[len - 1] == '\n') {
        name[len - 1] = '\0';
    }
    len = strlen(name);
    printf("%s 有 %zu 个字符\n", name, len);
    for (int i = (int)len - 1; i >= 0; i = i - 1) {
        printf("%c", name[i]);
    }
    printf("\n");
    return 0;
}
```

```terminal 真终端里跑一遍
$ gcc -std=c17 -Wall -Wextra ex1_name_reverse.c -o ex1_name_reverse
$ ./ex1_name_reverse
名字：Li Lei
Li Lei 有 6 个字符
ieL iL
```
:::

名字有了 char 的数组，成绩有了 int 的格子，Li Lei 的两样东西是分住在两个变量里的，您要按名字去找成绩，靠的就是人记着的两个下标，对错了位，表就串了行。
