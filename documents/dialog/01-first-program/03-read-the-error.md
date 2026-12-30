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

读者：作者大大！听说今天我们要故意把程序改坏？真的假的 o((>ω< ))o

作者：真的！咱们今天亲自造几个常见报错，把 gcc 的回信一句一句认熟。报错其实就是 gcc 写给你的信，上面写着文件名、行号、列号、它的判断，有时候还附赠修法。

作者：先把上一章改过的 `hello.c` 换回第 1 章的原版，引号里改回 `你好，C 语言`，保存好。仓库里也备了一份 [hello.c](../../../examples/01-first-program/03-read-the-error/hello.c)，改乱了随时对照。

## 编译命令从本章起换了样子

作者：从这一章起，全书的编译命令升级成下面这一句：

```bash
gcc -std=c17 -Wall -Wextra hello.c -o hello
```

读者：哇，一下子多了三个怪东西！快拆开给我讲讲！

作者：好嘞，都是帮咱排雷的好开关：
- `-std=c17`：`std` 是 standard（标准）的缩写，让 gcc 按 2017 版 C 语言标准检查，规矩统一了，书里的结果才能对得上。
- `-Wall`：`W` 是 warning（警告），`all` 是全部，把常见的疑点检查全打开（比如程序能编过、但多半写得不对劲的地方）。
- `-Wextra`：`extra` 是额外的意思，在 `-Wall` 之外再多开一批细节检查。

读者：前两章咋没加它们呢？

作者：前两章要记的东西已经够多了，怕你CPU过载 (=^･ω･^=) 现在开始练读报错，就得让 gcc 把肚子里的疑点全说出来。对了，本章贴的报错都是在 Ubuntu 24.04 的 gcc 13.3.0 上实测的，跟准备页装的一模一样，你屏幕上也能对上！

作者：先拿新命令编一遍完好的 `hello.c` 试试水：

```terminal 新命令编一遍
$ gcc -std=c17 -Wall -Wextra hello.c -o hello
$ ./hello
你好，C 语言
```

读者：终端干干净净啥也没说，说明完美通过！

## 少一个分号，报错指到哪儿

作者：破坏实验一号开始！把 `printf` 行尾的分号删掉，保存，用新命令编译：

```bash
gcc -std=c17 -Wall -Wextra hello.c -o hello
```

```text
hello.c: In function ‘main’:
hello.c:4:29: error: expected ‘;’ before ‘return’
    4 |     printf("你好，C 语言\n")
      |                             ^
      |                             ;
    5 |     return 0;
      |     ~~~~~~                   
```

读者：哇，一大串英文！该从哪一行看起呀？O.o

作者：头一行 `In function 'main'` 只是告诉你毛病出在 `main` 里面。关键看第二行，冒号把它切成了四块：
- `hello.c`：出事的文件名。
- `4`：第 4 行（正好是 `printf` 那行）。
- `29`：第 29 列，下面还画了个 `^` 小箭头帮你指出来（英文里按字符数，掺了中文列号会有点偏，不用傻数，盯紧行号和 `^` 就够）。
- `error: expected ';' before 'return'`：gcc 的判断，意思是“在 `return` 前面缺了个分号”。

读者：等等！缺分号明明在第 4 行，为啥它要提第 5 行的 `return` 呀？

作者：因为 gcc 是从上往下读代码的。读完第 4 行没见着分号，它不敢瞎断定你写完了；直到往下撞见 `return`，才反应过来上一句忘了收尾！所以行号给第 4 行，理由带着 `return`。

读者：(把分号补回去保存重编) 终端又安静了，`./hello` 也正常！原来报错也没那么吓人嘛 (｀・ω・´)

## 一个错能带出一串

作者：别得意太早，二号破坏实验加重剂量！把 `printf` 里的右引号删掉，左引号留着：

```c
#include <stdio.h>

int main(void) {
    printf("你好，C 语言\n);
    return 0;
}
```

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

读者：救命！我明明只删了一个引号，怎么炸出来四五条红字？！(っ °Д °;)っ

作者：稳住！其实真毛病只有一处。头两条都指着 `4:12`，说 `missing terminating " character`（有个引号找不到配对的另一半）。

作者：右引号没了，它后面的 `);` 也一起被吞进了字符串里，gcc 觉得第 4 行的 `printf(` 压根没写完！

读者：等等，那下面第 5 行两条 `error` 又是怎么冒出来的呀？我第 5 行明明写得好好的 O.o

作者：全是被第 4 行带偏的“假报错”！你看：
- `expected expression before 'return'`：gcc 以为你第 4 行的 `printf(` 括号还没关，结果下一行突然冒出 `return`，它就误以为括号里还缺个表达式。
- `expected ';' before '}' token`：前面的句子一直没收尾，gcc 彻底读乱了，一路糊涂到 `}` 前面，还在喊着缺分号。

读者：原来如此！那我以后怎么一眼认出哪些是假报错呀？

作者：看两点就行：一是第一条如果报了“缺引号、缺括号、缺分号”这种边界错，紧挨在它下面几行跟着炸出来的语法错，多半是连坐的；二是拿眼睛扫一眼它指的那行，像这里第 5 行 `return 0;` 分号明明好端端待在那儿，它却说缺分号，那八成就是被上面绕晕了！

读者：懂了！所以我根本不用理下面那两条，只把第 4 行的右引号补回去就行？

作者：对！补回去保存重编试试：

```terminal 修好重编
$ gcc -std=c17 -Wall -Wextra hello.c -o hello
$ ./hello
你好，C 语言
```

读者：一屏红字瞬间全没了！(☆▽☆)

作者：记住这条保命铁律：**读报错只盯第一条，改完立刻重编**，后面跟风炸出来的假报错多半自己就散了。

## 花括号不配对

作者：三号实验！把文件最末尾的 `}` 删掉，别处不动：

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

读者：这回只有一条，可它指着第 5 行 `return 0;`，我第 5 行明明没写错啊 O.o

作者：盯住句尾那三个词：`end of input`（输入到头了）。gcc 从头读到文件末尾，一直没等来跟 `{` 配对的 `}`，只能站在 `return` 这儿冲你喊话。

作者：以后见到 `end of input`，别死磕它指的那一行，大概率是文件末尾少了收尾的 `}`，回头数一遍花括号就破案了！

## 一次只修一条，修完就重编

作者：报错一多，节奏比眼力更重要。咱来个四号实验，一次弄坏两处：删掉 `printf` 的分号，也删掉末尾的 `}`：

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

读者：两条 `error`！那我按刚学的铁律，先只补第 4 行的分号，别的不动，保存重编！

```text
hello.c: In function ‘main’:
hello.c:5:5: error: expected declaration or statement at end of input
    5 |     return 0;
      |     ^~~~~~
```

读者：少了一条！现在只剩 `end of input` 了，我把 `}` 补回去重编，终端彻底安静！

作者：漂亮！改一条重编一次，每一轮都只专心对付一个毛病，脑子绝不会乱成浆糊 (=^･ω･^=)

## error 拦程序，warning 提个醒

作者：刚才的分号和花括号都是 `error`，gcc 会直接拦着不让出程序。但它还有一种不拦人的话，叫 `warning`（警告）。

作者：来做个对比实验！在 `main` 里加一行 `int unused;`（意思是定义一个存着不用的变量，变量咱到[单元二](../../02-data/05-variables.md)再细讲，今天先照敲）：

```c
#include <stdio.h>

int main(void) {
    int unused;
    printf("你好，C 语言\n");
    return 0;
}
```

作者：先用旧命令 `gcc hello.c -o hello` 编一下，你会发现它一声不吭就编好了。再换咱的新命令 `gcc -std=c17 -Wall -Wextra hello.c -o hello` 编一遍：

```text
hello.c: In function ‘main’:
hello.c:4:9: warning: unused variable ‘unused’ [-Wunused-variable]
    4 |     int unused;
      |         ^~~~~~
```

读者：哦！新命令把它揪出来了！`unused variable` 就是“定义了但从来没用过的变量”对吧？

作者：对！这就是 `-Wall -Wextra` 的威力。不开开关，gcc 就把疑点咽肚里了；开了，它就提前提醒你，是不是名字敲错了或者漏写了一段代码。

作者：分清分量：**`error` 拦路**，不修就出不来程序；**`warning` 提醒**，程序照样编出来，但十有八九藏着坑，看见了别装没看见！

## 比 error 更阴的一种

读者：居然还有比 `error` 更阴的？啥呀？

作者：把 `hello.c` 第一行的 `#include <stdio.h>` 整行删掉，保存，拿新命令编一遍：

```text
hello.c: In function ‘main’:
hello.c:3:5: warning: implicit declaration of function ‘printf’ [-Wimplicit-function-declaration]
    3 |     printf("你好，C 语言\n");
      |     ^~~~~~
hello.c:1:1: note: include ‘<stdio.h>’ or provide a declaration of ‘printf’
  +++ |+#include <stdio.h>
    1 | 
```

读者：它居然只给了 `warning`！我跑了一下 `./hello`，居然还正常印出 `你好，C 语言` 了？！那删掉好像也没事呀？

作者：阴就阴在这儿！`implicit declaration` 是“隐式声明”，说白了就是没翻说明书，gcc 只能瞎猜 `printf` 长啥样。这次它碰巧猜对了，可隐患已经埋进程序里，换台机器或换个编译器（有的编译器直接判 `error`）分分钟炸给你看！

读者：对了，下面还多了个叫 `note:` 的行，甚至连 `+#include <stdio.h>` 都替我写好了！

作者：`note` 是 gcc 附带的提示条，分量比 `warning` 还轻，专门给你递修法参考。所以三个词的分量凑齐了：`error` 拦路、`warning` 提醒疑点、`note` 陪着给建议。

作者：这组输出下面还跟着一条说 `printf` 跟内置版本对不上的 `warning` 和重复的 `note`，根源全是一个。把 `#include <stdio.h>` 补回第一行，它们全都会瞬间消失！

## 终端打出中文报错的时候

读者：对了，万一有小伙伴的电脑装了中文语言包，gcc 报错全是中文咋办？

作者：意思完全一样！`error` 会印成“错误”，`warning` 印成“警告”，行号列号还是阿拉伯数字。记住这俩对应词，照着书看一点不耽误。

## 随堂挑战：把改坏的程序修回来

作者：轮到你当医生啦！把下面这段浑身是毛病的程序敲进 `c-journey` 里的新文件 `exercise.c`（练完可以删）：

```c
#include <stdio.h>

int main(void) {
    printf("练习程序\n)
    return 0
}
```

作者：用新命令 `gcc -std=c17 -Wall -Wextra exercise.c -o exercise` 编译。记住节奏：盯住第一条报错，修一条、重编一次，直到终端彻底安静，跑出来印出下面这行就通关：

```text
练习程序
```

读者：(卷起袖子) 小意思！一次修一条，我这就开治！作者大大先别剧透，我修通了再来对答案！(ง •̀_•́)ง

::: details 参考答案
一共三处毛病：`printf` 缺右引号、`printf` 行尾缺分号、`return 0` 后面也缺分号。第一条报错会先指向缺引号，补上重编；接着报错会指到 `return` 附近，把两个分号挨个补齐即可。修好的版本示例目录也存了一份 [ex1_fixed.c](../../../examples/01-first-program/03-read-the-error/ex1_fixed.c)：

```c
#include <stdio.h>

int main(void) {
    printf("练习程序\n");
    return 0;
}
```

编译运行后就会印出 `练习程序`。
:::

读者：三处全揪出来修好啦！`hello.c` 也修回原样能跑了！(ﾉ>ω<)ﾉ

作者：干得漂亮！下章咱们就来掀开 gcc 的盖子，看看它把 `hello.c` 变成 `hello` 的路上到底偷偷干了哪四道工序！
