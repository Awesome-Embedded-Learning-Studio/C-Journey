---
title: "出错的时候从哪里读起"
description: "故意改坏程序制造报错，读懂文件名、行号、列号和 error、warning 的分量，按第一条报错把程序修回来。"
chapter: 3
order: 3
tags: [toolchain]
difficulty: beginner
platform: host
c_standard: 17
---

# 出错的时候从哪里读起

咱们把 hello.c 改坏几回，每回改完了就编译一遍，把 gcc 的话一句一句认下来。报错是 gcc 写给您的信，信上有毛病所在的文件、行号、列号，有它的判断，还常常附带它想到的修法。认得信的格式，出了错您就知道从哪一行读起、该回代码改哪儿。

实验用的 hello.c 是第 1 章的原版，印 `你好，C 语言` 的原版。上一章把句子改成了新话，咱们现在把它换回去，引号里的字写回 `你好，C 语言`，改完了存好再往下走。仓库的示例目录里也存了一份 [hello.c](../../examples/01-first-program/03-read-the-error/hello.c)，改乱了随时能对。

## 编译命令从本章起换了样子

编译命令在本章换了样子，咱们往后全书都用下面这一行：

```bash
gcc -std=c17 -Wall -Wextra hello.c -o hello
```

比上一章多出了三个开关。`-std=c17` 让 gcc 按 C 语言的 2017 版标准来检查，年份定了，能过不能过的标准就定了，书里的结果才能都对得上。`-Wall` 把常见的疑点检查打开，疑点指的是程序编得过、多半却写得不对的地方。`-Wextra` 在 `-Wall` 之外再多开一些不常见的检查。前两章没带它们是有原因的，那时候要记的东西已经够多，眼下咱们开始读报错了，就得让 gcc 把它的话都说出来，它肚子里还存着不少没开的检查，开关也就是它们了。顺带交代一句的是，本章后面贴的报错和警告，都是笔者在 Ubuntu 24.04 的 gcc 13.3.0 上把 hello.c 逐个改坏、逐个编译敲出来的，跟您准备页里装的是同一个版本，所以您屏幕上的原文能跟书里对上。

hello.c 已经是原版的样子，咱们拿新命令跑一遍，看看它的反应：

```terminal 新命令编一遍
$ gcc -std=c17 -Wall -Wextra hello.c -o hello
$ ./hello
你好，C 语言
```

gcc 编完了不出声，终端把提示符还给咱们，这就是没有毛病的意思。

## 少一个分号，报错指到哪儿

实验开始了。头一个动的是分号：您在 VS Code 里把 printf 行尾的分号删掉，存好了再编译：

```bash
gcc -std=c17 -Wall -Wextra hello.c -o hello
```

这回 gcc 开口了，您在屏幕上看到的是下面几行：

```text
hello.c: In function ‘main’:
hello.c:4:29: error: expected ‘;’ before ‘return’
    4 |     printf("你好，C 语言\n")
      |                             ^
      |                             ;
    5 |     return 0;
      |     ~~~~~~                   
```

头一行 `hello.c: In function ‘main’:` 说的是毛病登记在 main 的地盘里，它常在报错的最前面。要紧的是第二行，冒号把它隔成了四样东西。`hello.c` 是打头的文件名，说的是毛病出在哪份文件里。4 说的是行号，从文件的头一行往下数，它落在了 printf 那一行。29 说的是列号，指本行里的位置，gcc 还在下面用 `^` 把它画了出来。error 后面是它的判断，`expected ‘;’ before ‘return’` 的意思是这儿想要一个分号，位置在 return 的前面。英文代码里列号数的是第几个字符，行里掺了中文的时候数字就会偏，您不用去数它，看行号、看 `^` 画在了哪儿就够用了。

还有一处细节要看：位置说的是第 4 行的行尾，话里提的却是 return。gcc 读代码是从上往下走的，printf 的行读完了，收尾的分号没见着，它不敢断定咱们写完了。接着读到下一行的 return，它才回过头确定上一条语句少了个收尾。所以行号归 printf，话里的理由带着 return，^ 画在了缺分号的地方。

您把分号补回去，存好了重新编译，gcc 就不吭声了。`./hello` 再跑一遍的话，印出来的还是那句 `你好，C 语言`。

## 一个错能带出一串

第二回咱们下手重一点：把 printf 的右引号删掉，左边的半个留着不动：

```c
#include <stdio.h>

int main(void) {
    printf("你好，C 语言\n);
    return 0;
}
```

咱们编译一遍，屏幕上冒出来的有下面这些：

```text
hello.c: In function ‘main’:
hello.c:4:12: warning: missing terminating " character
    4 |     printf("你好，C 语言\n);
      |            ^
hello.c:4:12: error: missing terminating " character
    4 |     printf("你好，C 语言\n);
      |            ^~~~~~~~~~~~~~~~~
hello.c:5:5: error: expected expression before ‘return’
    5 |     return 0;
      |     ^~~~~~
hello.c:5:14: error: expected ‘;’ before ‘}’ token
    5 |     return 0;
      |              ^
      |              ;
    6 | }
      | ~             
```

一屏的报错看着挺吓人，咱们分开看，真的只有一处毛病。头两条说的是同一件事，行号列号指的都是同一个 4:12，`missing terminating " character` 的意思是有个引号找不到跟它配对的另一半。右引号没了，gcc 就把后面的字全当成引号里的内容，一路往下找字符串的结尾，找着找着整个 main 都乱了套，return 附近跟着冒出来的两条 error 是被牵连的，是它在乱局里猜出来的话。真要修的只有第一条。您把右引号补回去，存了盘重新编译：

```terminal 修好重编
$ gcc -std=c17 -Wall -Wextra hello.c -o hello
$ ./hello
你好，C 语言
```

一串报错全没了，程序也照常跑起来了。读报错最要紧的一条就在这儿：咱们只看第一条，改完了就重编，后面跟风的报错多半自己就消失了。

<LessonLab kind="diagnostic" />

## 花括号不配对

第三回咱们把文件末尾的 } 删掉，别的地方都不动：

```c
#include <stdio.h>

int main(void) {
    printf("你好，C 语言\n");
    return 0;
```

```text
hello.c: In function ‘main’:
hello.c:5:5: error: expected declaration or statement at end of input
    5 |     return 0;
      |     ^~~~~~
```

这回的报错只有一条。位置指的是 return 那里，话里说的却是另一回事。`end of input` 的意思是，gcc 把整个文件从头读到了结尾，也没等到它等着的东西。花括号是成对的，main 用 { 开了头，收尾的就是 }，少了它，main 就收不了尾。收尾的不见了，gcc 只能站在 return 的位置喊话。认它们的诀窍在 `end of input` 的字样上：它们指的不是毛病出在哪儿，指的是 gcc 走到头断掉的地方，毛病多半在文件的末尾，咱们回头把花括号数一遍就清楚了。

## 一次只修一条，修完就重编

报错多起来的时候，节奏就成了比眼力更要紧的事。这回咱们一次弄坏两处，printf 行尾的分号删掉，文件末尾的 } 也删掉：

```c
#include <stdio.h>

int main(void) {
    printf("你好，C 语言\n")
    return 0;
```

```text
hello.c: In function ‘main’:
hello.c:4:29: error: expected ‘;’ before ‘return’
    4 |     printf("你好，C 语言\n")
      |                             ^
      |                             ;
    5 |     return 0;
      |     ~~~~~~                   
hello.c:5:5: error: expected declaration or statement at end of input
    5 |     return 0;
      |     ^~~~~~
```

冒出来的是两条 error。咱们只看第一条，把缺的分号补回了原位，别的地方咱们一概不动，存了盘重编：

```text
hello.c: In function ‘main’:
hello.c:5:5: error: expected declaration or statement at end of input
    5 |     return 0;
      |     ^~~~~~
```

报错少了一条，剩下的就是花括号的事。等咱们把 } 补回文件末尾再编，终端就安静了，./hello 出来的还是那句 `你好，C 语言`。改一条、重编一次的好处，是每一轮的报错都只说一个新的毛病，您永远不用同时对付两个问题。

## error 拦程序，warning 提个醒

分号和花括号都是 gcc 拦着不放的错，不修完它们的话程序就编不出来，通报它们的词是 error。gcc 的肚子里还有另一种话，说了不拦，用的词是 warning。咱们做一个对比实验：在 hello.c 的 main 里加一行 `int unused;`，定义一个存着不用的变量。变量的正经讲法在[单元二](../02-data/05-variables.md)才有，这里咱们照样子敲就行：

```c
#include <stdio.h>

int main(void) {
    int unused;
    printf("你好，C 语言\n");
    return 0;
}
```

gcc 连一个字的提示都没给您，程序就安安静静编出来了：

```bash
gcc hello.c -o hello
```

您再拿新命令编一遍：

```text
hello.c: In function ‘main’:
hello.c:4:9: warning: unused variable ‘unused’ [-Wunused-variable]
    4 |     int unused;
      |         ^~~~~~
```

这回它开口了，说的还是 warning 而不是 error。新旧命令的输出一对比，`-Wall -Wextra` 的用处就清楚了：不开这些检查的话，gcc 就把疑点咽回了肚里。开了它们，它就把疑点提前告诉您。`unused variable` 说的是定义了的变量从头到尾没被用过，多半是名字敲错了，或者有一段该写的代码写漏了。error 和 warning 的分量在这儿就分开了：error 是拦路的，不修完的话程序就出不来。warning 是提个醒的，程序照样给您编出来，可它提的事多半值得回头处理，看见了的话就别放着不管。

## 比 error 更阴的一种

比 error 更阴的话也有，gcc 给的同样是 warning，程序照样编出来了，跑起来的样子一切正常。您把 hello.c 的头一行 `#include <stdio.h>` 整行删掉，存了盘，编的时候还是用新命令：

```text
hello.c: In function ‘main’:
hello.c:3:5: warning: implicit declaration of function ‘printf’ [-Wimplicit-function-declaration]
    3 |     printf("你好，C 语言\n");
      |     ^~~~~~
hello.c:1:1: note: include ‘<stdio.h>’ or provide a declaration of ‘printf’
  +++ |+#include <stdio.h>
    1 | 
```

`implicit declaration` 的意思是，printf 的说明书没包进来，gcc 就只能靠猜了，猜它的样子、收不收参数。这一回它猜对了，程序照样编出来了。咱们拿 ./hello 跑一遍，跑出来的照样是那句话，看上去是一点事也没有的样子。阴就阴在这儿：猜对一回靠的是运气，回回猜对可就不敢保证了，隐患编进了程序里，换台机器、换个编译器的场合它就可能发作。[第 1 章](01-start-with-a-program.md)讲过 stdio.h 是标准库附带的说明书，`#include` 就是把它摆在 gcc 面前的动作，说明书抽走了，gcc 就只剩下瞎猜了。

这次的报错里还带了个新词 note。note 是 gcc 附带的说明条，写的是它想到的修法，它比 warning 的分量还要轻，拦是不拦的，跟疑点就更沾不上边了。这儿连要补哪一行都替您算好了：include ‘<stdio.h>’ 或者给出 printf 的声明，下面的 +++ 行就是它标出来的插入位置。error、warning、note 的分量到这儿就齐了：error 拦的是路，不修完的话程序就出不来。warning 提的是多半值得回头处理的疑点。note 的用处是陪着说话，读一读的话常有现成的答案。

这一回 gcc 13 只给了 warning 就放行，同样的毛病搁到有的编译器上，报出来的就直接是 error 了，所以丢了头文件更不能留着不管。这组输出后面还跟着一条说 printf 的声明跟内置版本对不上的 warning，外加一条重复的 note，根因都是同一个：您把 `#include <stdio.h>` 补回第一行，它们就全部消掉了。

## 终端打出中文报错的时候

书里的报错全部出自英文的环境。有的机器装了中文的语言包，gcc 的提示会打成中文，error 打出来的是错误，warning 打出来的是警告，话的意思是一样的，行号和列号打出来的还是数字，不用您翻译。本书后面贴的报错都是英文的，认着这些词就能对上号了。

## 把改坏的程序修回来

练习给您留了一段改坏过的程序，里面的毛病不止一处：

```c
#include <stdio.h>

int main(void) {
    printf("练习程序\n)
    return 0
}
```

您把它敲进 c-journey 里的新文件 exercise.c，练完了可以删。用本章的新命令编译，屏幕上冒出来的报错会有好几条。路数还是本章练过的：您照着来，认住第一条就把它的毛病修了，修完了马上重编，一直到终端安静了为止。跑出来的句子跟下面的预期输出对一对：

```text
练习程序
```

::: details 参考答案
里面的毛病一共有三处：printf 的右引号缺了半边，printf 行尾的分号缺着，return 0 后面的分号同样缺着。第一条报错会把您的注意力引到引号上，照着把缺的半边补回去。重编了以后，报错指到的是 return 附近，两处分号您挨个补回来。全修好的程序是下面的样子，示例目录里也存了一份 [ex1_fixed.c](../../examples/01-first-program/03-read-the-error/ex1_fixed.c)：

```c
#include <stdio.h>

int main(void) {
    printf("练习程序\n");
    return 0;
}
```

您编译完了再运行，打出来的就是 `练习程序`。
:::

改坏的 hello.c 到这儿已经修回了原样，终端也安静了，您手头又是一个能跑的 hello 了。
