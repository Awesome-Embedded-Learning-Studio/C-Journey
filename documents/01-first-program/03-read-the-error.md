---
title: "出错的时候从哪里读起"
description: "读懂 gcc 的报错，找到出错的文件、行号和列号。"
chapter: 3
order: 3
tags: [toolchain, debugging]
difficulty: beginner
platform: host
c_standard: 17
---

# 出错的时候从哪里读起

上一章你把引号里的字换掉，重新编了一次，屏幕上的句子跟着变了。这一章我从漏掉一个引号开始，把新手常犯的几个错挨个试一遍。你把这几段报错读一遍，再遇到 `error:` 的时候，你能翻到那个文件的那一行，你把引号补上再编一次。

你已经会写 hello.c 了，给它编出程序的那一步也走过了。工具还是 WSL 里的 gcc 和 VS Code 的终端。

## 漏掉一个引号

你在终端里把 hello.c 复制成 broken.c，敲的是下面一行命令：

```bash
cp hello.c broken.c
```

你在 VS Code 里打开 broken.c。第 4 行的 printf 里，字符串的末尾有一对引号，你把 `\n` 后面的右引号删掉，按 Ctrl+S 存了文件。字符串就没有收尾的引号了。

你回到终端，把 broken.c 交给 gcc 编了一次。gcc 没有生成可执行的文件，它印出的话比平常多，我原样贴在下面。

```bash
gcc broken.c -o broken
```

```text
broken.c: In function ‘main’:
broken.c:4:12: warning: missing terminating " character
    4 |     printf("你好，C 语言，我改了这一行\n);
      |            ^
broken.c:4:12: error: missing terminating " character
    4 |     printf("你好，C 语言，我改了这一行\n);
      |            ^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
broken.c:5:5: error: expected expression before ‘return’
    5 |     return 0;
      |     ^~~~~~
broken.c:5:14: error: expected ‘;’ before ‘}’ token
    5 |     return 0;
      |              ^
      |              ;
    6 | }
      | ~
```

## 一段报错分成几层

你要一层一层往下读报错。头一行 `broken.c: In function ‘main’:` 说明 gcc 挑错的地方在 main 里，出错的文件叫 broken.c。

你在第二行会看到 `broken.c:4:12`，它给出确切的位置，三段中间用冒号隔开了。前面的 4 是行号，后面的 12 是列号，位置落在第 4 行的左引号上。

你在 `warning:` 后面读到 `missing terminating " character`，紧接着的 `error:` 后面是同一句话。gcc 说的是第 4 行的字符串缺了收尾的引号。warning 只是提醒你，拦住编译的是 error。

你能看到 `^` 指在左引号下面，后面的一长串 `~~~~~~` 把没读完的一段圈了进去。缺的引号在行尾，报错的位置却在行首，你补的时候要看到行尾去。

第 5 行的两条 error 是连带的。gcc 被没结尾的字符串带偏了，把后面的 return 也读错了。你把引号补回去再编一次，它们就都没了。

## 花括号少一个的时候

你把 hello.c 复制成 unclosed.c，删掉了文件末尾的 `}`，再按 Ctrl+S 存了文件。unclosed 是我取的名字，说的是括号没关上的样子。

你让 gcc 编 unclosed.c，它只报了一条错。

```bash
gcc unclosed.c -o unclosed
```

```text
unclosed.c: In function ‘main’:
unclosed.c:5:5: error: expected declaration or statement at end of input
    5 |     return 0;
      |     ^~~~~~
```

你看到的报错指到了 unclosed.c 第 5 行第 5 列。error 后面的话说，gcc 读到了文件末尾，还没等到收尾的语句。

第 5 行只是 gcc 停下来的地方，缺的右花括号要补在 `return 0;` 的下一行，那儿才是文件的末尾。gcc 报的行号不一定是你该动手的位置。

你数一遍左花括号和右花括号。两个数目对不上的话，缺的一个就得补上。

## 中文输入法把标点换掉了

你把 hello.c 复制成 fullwidth.c 以后，把第 4 行末尾的分号换成了中文的 `；`。你在中文输入法下敲 `;` 会得到全角的 `；`，两个符号的样子几乎一样，gcc 却只认半角的英文分号。

你让 gcc 编 fullwidth.c，报错指到了第 4 行第 43 列。

```bash
gcc fullwidth.c -o fullwidth
```

```text
fullwidth.c: In function ‘main’:
fullwidth.c:4:43: error: expected ‘;’ before ‘；’
    4 |     printf("你好，C 语言，我改了这一行\n")；
      |                                           ^~
      |                                           ;
```

你在 gcc 的输出里能看到，中文分号整个印在了引号里，那是它认不得的字符。它要的是一个英文分号，于是空出了一格，把该补的东西印在下面。

你把 printf 外面的英文引号换成中文的 “ 和 ”，gcc 会连着给你报好几条错误，最上面的一条是 `stray ‘\342’ in program`，意思是它读到了认不得的字节。你得从最上面一条读起，改完了一处再重编一次。

## 修好，再编一次

三份坏文件各缺了一点东西，你补上就行。broken.c 在行尾补回了右引号，第 5 行的两条报错跟着就没了。unclosed.c 在 `return 0;` 下面补上了 `}`，fullwidth.c 把中文分号换回英文的 `;`。

你逐个编译，也逐个跑了一遍。三个程序印出来的字一模一样，因为你改的都是写法，printf 要送出去的内容一个字没动。

```bash
gcc broken.c -o broken && ./broken
gcc unclosed.c -o unclosed && ./unclosed
gcc fullwidth.c -o fullwidth && ./fullwidth
```

```text
你好，C 语言，我改了这一行
你好，C 语言，我改了这一行
你好，C 语言，我改了这一行
```

仓库里的 [hello.c](../../examples/01-first-program/03-read-the-error/hello.c) 就是最后该有的样子，你可以拿它对照自己的文件。

## 从上往下改，一次改一处

gcc 有时候会一口气给你报好几条，后面的报错常常是前面一条带出来的。你补回引号的时候已经见过一回。把最上面的一条改掉，下面两条就跟着没了。

你从最上面一条读起，每改完一处你都要重新编一次。

报错变短了，说明你改对了方向。报错换了一种说法，说明你碰上了下一个问题。

你要是从上往下一次改到底，中间有一处改错了，新的报错就会盖住旧的，你只能从头再猜。

## 编译器换了，措辞也会换

你的版本可能比我新，比我旧的情况也很常见。你换一个版本，它印出来的话就会跟着变：有的版本不印单独一行的分号建议，有的把 expected 后面的说明写得更长。

你有时候会看到 gcc 把中文印成 `\U0000ff1b` 一类的码位，那是终端的编码不对。位置和意思还是原来的，只是显示换了样子。

你看到的不必和我这里一字不差。认住三样东西就够了：出错文件的名字、行号、列号，error 后面的话，还有下面指过来的源码行。

下一章我们跟着 gcc 走一趟，看一份文本从你敲下命令，到变成能跑的程序，中间经历了哪几步。
