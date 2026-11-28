---
title: "字符串是字符数组"
description: "把一段文字存进 char 数组，看清结尾的 0 怎样让 printf 停下来，再用 sizeof 和 strlen 量出两个不一样的数。"
chapter: 22
order: 22
tags: [strings]
difficulty: beginner
platform: host
c_standard: 17
---

# 字符串是字符数组

上一章你把循环写到了数组外面，读出来的数不是你放进去的。这一章你换 `char` 数组，它的每一格只装一个字符，你把文字存进去。C 里的字符串就是末尾带 0 的 `char` 数组，`printf` 就是靠它决定在哪儿停的。你已经会用下标取元素，你也会用 `sizeof` 数格数，你会看见循环怎么一路走到那个 0 就停，也能量出字符串到底装了几个字符。

我编正式示例的时候没碰到警告，你编的时候也看一眼终端。

## 把一段文字写进 char 数组

`char` 的每一格只装一个字符。存一个名字的时候，你把整串字符连引号写进声明：

```c
char name[8] = "Li Lei";
```

你数一下，双引号包住的是 6 个字符，编译器一格一格地填进数组，剩下的格子全填 0。

方括号空着的时候，你让编译器自己去数：

```c
char name[] = "Li Lei";
```

这样得到的数组是 7 格，你数一下，6 格装了字，最后 1 格装的是 0。

```c
#include <stdio.h>

int main(void) {
    char name[8] = "Li Lei";
    char nickname[] = "Xiao Lan";

    printf("名字：%s\n", name);
    printf("外号：%s\n", nickname);
    printf("sizeof(name) 是 %zu，sizeof(nickname) 是 %zu\n", sizeof(name), sizeof(nickname));

    return 0;
}
```

我把它写成了 [name_array.c](../../examples/05-arrays-text/22-strings/name_array.c)，你编出来跑：

```bash
gcc -std=c17 -Wall -Wextra name_array.c -o name_array
./name_array
```

```text
名字：Li Lei
外号：Xiao Lan
sizeof(name) 是 8，sizeof(nickname) 是 9
```

`%s` 是印字符串用的占位符。你把数组名交给它，它就从第一格开始一个字一个字地印到 0 为止。方括号空着的 nickname 被编译器数成 9 格，“Xiao Lan” 装的是 8 个字符，第 9 格装的是 0。

## 0 也占一格

`printf` 靠什么知道在哪儿停？它不看数组的大小，只看格子里的内容。双引号里那串字符写到结尾的时候，编译器替你补上了一个字符，它的写法是 `'\0'`，它的编码是 0。`printf` 沿数组的格子一路读下去，读到编码 0 的时候才收手。

`%c` 印的是一个字符，`%d` 印的是它的编码。你把 “Li Lei” 的每一格连编码一起印出来：

```c
#include <stdio.h>

int main(void) {
    char word[] = "Li Lei";
    int slots = (int)sizeof(word);

    for (int i = 0; i < slots; i++) {
        if (word[i] == '\0') {
            printf("word[%d] 是结尾的 0，编码 %d\n", i, word[i]);
        } else if (word[i] == ' ') {
            printf("word[%d] 是空格，编码 %d\n", i, word[i]);
        } else {
            printf("word[%d] 是 %c，编码 %d\n", i, word[i], word[i]);
        }
    }

    printf("sizeof 数出来一共 %d 格\n", slots);

    return 0;
}
```

我把它写成了 [dump_chars.c](../../examples/05-arrays-text/22-strings/dump_chars.c)，跑出来的结果是这样：

```bash
gcc -std=c17 -Wall -Wextra dump_chars.c -o dump_chars
./dump_chars
```

```text
word[0] 是 L，编码 76
word[1] 是 i，编码 105
word[2] 是空格，编码 32
word[3] 是 L，编码 76
word[4] 是 e，编码 101
word[5] 是 i，编码 105
word[6] 是结尾的 0，编码 0
sizeof 数出来一共 7 格
```

你看，上面 7 行对应的正是 7 格。下标 0 到 5 是看得见的字符，空格也有自己的编码 32。下标 6 装的是 0，`printf` 念到编码 0 的时候才会停下来。你的 6 个字符加 1 个结尾的 0，正好占了 7 格，`sizeof` 数出来的也是 7。

结尾的 0 也是要占一格的，你存 “Li Lei” 就至少占了 7 格。我把它写成 6 格，编译器当场就给了警告。例子请你自己敲进一个临时文件，别把它放进正式的程序里：

```c
#include <stdio.h>

int main(void) {
    char name[6] = "Li Lei";

    for (int i = 0; i < (int)sizeof(name); i++) {
        printf("name[%d] 编码 %d\n", i, name[i]);
    }

    return 0;
}
```

```bash
gcc -std=c17 -Wall -Wextra name.c -o name
```

我的文件叫 name.c，你换个名字，报错里的文件名也跟着换。

```text
name.c: In function 'main':
name.c:4:20: warning: initializer-string for array of 'char' truncates NUL terminator but destination lacks 'nonstring' attribute (7 chars into 6 available) [-Wunterminated-string-initialization]
    4 |     char name[6] = "Li Lei";
      |                    ^~~~~~~~
```

gcc 15 才加了这个警告，你按准备页装的 gcc 13 不会报它。你用 sizeof 或者运行结果核对，你别等编译器提醒。跑起来的结果是这样：

```bash
./name
```

```text
name[0] 编码 76
name[1] 编码 105
name[2] 编码 32
name[3] 编码 76
name[4] 编码 101
name[5] 编码 105
```

编译器拿 6 个字符把 6 格填满了，结尾要放的 0 就没地方给你留了。警告说的是 6 个字符加 1 个结尾的 0，一共占了 7 个字节，数组只开了 6 格。

0 没地方放的时候，印出来的东西可不只是少一个字。`printf` 拿着 `%s` 从第一格一路地读，读完了 6 格还没见到 0，就会顺着数组后面的内存往下走。运气好的时候，后面的内存里碰巧有个 0，你多看见几个乱码。运气不好的时候，程序就直接崩了。

## sizeof 数格子，strlen 数到 0

`sizeof` 和 `strlen` 给出的都是一个数，你量出来的却不是同一件事。

`sizeof` 在编译的时候就把数定下来了，数组声明了几格，它报出来的就是几。`strlen` 是运行的时候才去数的，它数的是从第一格到 0 前面那一段，算的是真装进去的字符数。它的声明在 `<string.h>` 里，用之前你得把它 include 进来。

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    char name[8] = "Li Lei";
    char short_name[] = "Li";
    char roomy[8] = "Li";

    printf("name：sizeof %zu，strlen %zu\n", sizeof(name), strlen(name));
    printf("short_name：sizeof %zu，strlen %zu\n", sizeof(short_name), strlen(short_name));
    printf("roomy：sizeof %zu，strlen %zu\n", sizeof(roomy), strlen(roomy));

    return 0;
}
```

我把它写成了 [measure.c](../../examples/05-arrays-text/22-strings/measure.c)，你把三种声明摆在一起比：

```bash
gcc -std=c17 -Wall -Wextra measure.c -o measure
./measure
```

```text
name：sizeof 8，strlen 6
short_name：sizeof 3，strlen 2
roomy：sizeof 8，strlen 2
```

name 的声明里写了 8 格，你装进去的是 6 个字符。`sizeof` 量的是格子总数，报出了 8。`strlen` 量的是字符个数，报出了 6。

short_name 的方括号空着，编译器把它数成了 3 格，`strlen` 只数出了 2，你可以对着输出比一比。roomy 的声明写了 8 格，实际只装了 “Li”，`sizeof` 报出来的还是 8，`strlen` 数出来的只有 2。后面 6 格装的全是 0，`strlen` 把它们全跳过了。

你要判断数组装不装得下某段文字，就该看它的 `sizeof`。你要知道一段文字有几个字，就该看它的 `strlen`。两个数差的那一截，就是结尾的 0 加上没装满的空格子。

## 用 scanf 读一个单词

```c
#include <stdio.h>

int main(void) {
    char word[16];

    printf("敲一个英文单词：\n");
    scanf("%15s", word);
    printf("你敲的是 %s\n", word);

    return 0;
}
```

`scanf` 读文字用的就是 `%s`。数组名本身就是第一格的地址，所以你不用写 &，写了反而对不上类型。`%15s` 里的 15 限住了读进来的字符数。你最多能读进 15 个字符，剩下的 1 格留给了 0，16 格的数组就正好够用了。

我把它写成了 [read_word.c](../../examples/05-arrays-text/22-strings/read_word.c)。我敲一个带空格的名字，它只交回了 “Li”，你跑一遍就懂：

```bash
gcc -std=c17 -Wall -Wextra read_word.c -o read_word
./read_word
```

```text
敲一个英文单词：
Li Lei
你敲的是 Li
```

`%s` 读到空白就停了，后面的 Lei 还留在输入里。你要读带空格的一整行，那是另一套读法了。

## 一个字符一个字符地改

字符串的底子就是数组，你能用循环一格一格地碰它。把输入的单词整个转成大写，做法是从开头一路走到 0 的位置，碰到小写字母的时候换掉它。

```c
#include <stdio.h>

int main(void) {
    char word[16];

    printf("敲一个英文单词：\n");
    scanf("%15s", word);

    for (int i = 0; word[i] != '\0'; i++) {
        if (word[i] >= 'a' && word[i] <= 'z') {
            word[i] = (char)(word[i] - 'a' + 'A');
        }
    }

    printf("大写是 %s\n", word);

    return 0;
}
```

我把它写成了 [to_upper.c](../../examples/05-arrays-text/22-strings/to_upper.c)，你编出来跑：

```bash
gcc -std=c17 -Wall -Wextra to_upper.c -o to_upper
./to_upper
```

```text
敲一个英文单词：
li lei
大写是 LI
```

你在循环的条件里写 `word[i] != '\0'`。走到结尾的 0，条件就不成立了，循环也就停了，结尾的 0 不会被当成字母改掉。

小写字母和大写字母在编码表里是挨着的。你拿小写字母的编码减去 `'a'`，算的是它离 a 的距离，再加上 `'A'` 的编码，就落到了大写字母的位置。你用 `>= 'a'` 和 `<= 'z'` 圈出范围，别的字符原样留着。

你手里的名字占一个数组，年龄占了一个 `int`，分数又占了一个。名字、年龄、分数本该是放在一起的，眼下却分散在三个变量里了，下标还得你自己对齐。

下一章你把它们装进一条记录，一个变量带走的是一整份资料。
