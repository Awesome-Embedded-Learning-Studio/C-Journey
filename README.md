# C-Journey

> 嘿！这里是 [Awesome Embedded Learning Studio](https://github.com/Awesome-Embedded-Learning-Studio)（AELS）的 C 语言教程。最近这里正在大改版，欢迎您来试读，也欢迎告诉笔者哪一步没讲明白！
>
> 如果 C 是您学的第一门编程语言，咱们就从一个空文件夹开始。第 1 章，您让电脑打出「你好，C 语言」。第 38 章，换同学来用您写的代码了。

<p align="center">
  <a href="https://awesome-embedded-learning-studio.github.io/C-Journey/"><strong>在线阅读</strong></a> ·
  <a href="documents/index.md">全书目录</a> ·
  <a href="examples/README.md">示例与练习答案</a> ·
  <a href="https://github.com/Awesome-Embedded-Learning-Studio/C-Journey/issues">提问与反馈</a>
</p>

<p align="center">
  <a href="https://awesome-embedded-learning-studio.github.io/C-Journey/">
    <picture>
      <source media="(prefers-color-scheme: dark)" srcset="documents/images/screenshots/home-dark.png">
      <img src="documents/images/screenshots/home.png" width="860" alt="C-Journey 首页：背着行囊的橘猫、八站旅行地图和章节任务板。点击进入教程。">
    </picture>
  </a>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C-17-A8421D?logo=c&logoColor=white" alt="C17">
  <a href="documents/index.md"><img src="https://img.shields.io/badge/8_个单元-38_章-966334" alt="8 个单元，共 38 章"></a>
  <a href="https://github.com/Awesome-Embedded-Learning-Studio/C-Journey/actions/workflows/ci.yml"><img src="https://github.com/Awesome-Embedded-Learning-Studio/C-Journey/actions/workflows/ci.yml/badge.svg?branch=main" alt="主分支检查状态"></a>
  <a href="https://github.com/Awesome-Embedded-Learning-Studio/C-Journey/actions/workflows/deploy.yml"><img src="https://github.com/Awesome-Embedded-Learning-Studio/C-Journey/actions/workflows/deploy.yml/badge.svg?branch=main" alt="站点部署状态"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/License-MIT-53765B" alt="MIT 许可证"></a>
</p>

## 第一次来，从哪儿出发？

- **还没装工具**：跟着[《把工具装好》](https://awesome-embedded-learning-studio.github.io/C-Journey/setup/wsl2)，在 Windows 上装好 WSL2、Ubuntu 24.04 和 VS Code。装不上 WSL，可以走 [MSYS2 路线](https://awesome-embedded-learning-studio.github.io/C-Journey/setup/msys2)。两条路选一条就好。
- **已经能用 GCC**：直接进[第 1 章《从一个能跑的程序开始》](https://awesome-embedded-learning-studio.github.io/C-Journey/01-first-program/01-start-with-a-program)。想对照笔者的代码，可以[下载示例所在的仓库](https://github.com/Awesome-Embedded-Learning-Studio/C-Journey/archive/refs/heads/main.zip)，解压后打开 `examples` 文件夹。
- **写过一点 C，正卡在某个地方**：比如[改了代码，运行时还是老样子](documents/01-first-program/02-edit-and-run-again.md)，或是[只写错一处，编译器却报了一串错](documents/01-first-program/03-read-the-error.md)，可以从手头的问题读起。

点上面的封面就能进站。地图上的每一站对应一个单元，点一下「书房」，旁边的任务板就会列出头四章。做完一章，您可以亲手打个勾。下次用同一个浏览器回来，点「继续阅读」就能回到上次读的小节。

## 有些地方，点两下比读两遍管用

<table>
  <tr>
    <td width="50%" valign="top">
      <h3>跟着对话读，切回文章查</h3>
      <a href="https://awesome-embedded-learning-studio.github.io/C-Journey/01-first-program/01-start-with-a-program"><img src="documents/images/screenshots/dialogue.png" alt="第 1 章开场，读者和橘猫作者的对话" width="100%"></a>
      <p>两篇准备页和第一单元的四章都有对话版。读到一半想查命令，点顶栏的「文章」就能在原处接着看。只有文章的章节会直接显示正文。</p>
    </td>
    <td width="50%" valign="top">
      <h3>编译完，怎么没动静？</h3>
      <a href="https://awesome-embedded-learning-studio.github.io/C-Journey/01-first-program/01-start-with-a-program#打开终端-把源文件变成程序"><img src="documents/images/screenshots/terminal.png" alt="终端回放：编译 hello.c、列出文件，再运行 hello" width="100%"></a>
      <p>点两次「单步」，第一步用 <code>gcc</code> 编译，第二步用 <code>ls</code> 看文件夹里多了什么。再点一次，屏幕上才出现那句问候。</p>
    </td>
  </tr>
  <tr>
    <td valign="top">
      <h3>循环明明只数到 5，哪来的 6？</h3>
      <a href="https://awesome-embedded-learning-studio.github.io/C-Journey/03-control/13-for#数数的三样东西-搬进一行括号"><img src="documents/images/screenshots/loop.png" alt="第 13 章，循环走到第 9 步，number 的值是 3" width="100%"></a>
      <p>在第 13 章点一下「下一步」，就能用左右方向键来回看。屏幕印出 5 以后，<code>number</code> 什么时候又加了 1？程序又在什么时候检查条件？</p>
    </td>
    <td valign="top">
      <h3>指针加 1，走了多远？</h3>
      <a href="https://awesome-embedded-learning-studio.github.io/C-Journey/06-pointers/25-pointer-and-array#p-i-和-p-i-是一回事"><img src="documents/images/screenshots/pointer.png" alt="第 25 章，p 加 2 指向数组第三个元素，值为 85" width="100%"></a>
      <p>在第 25 章，让 <code>p</code> 留在数组开头，动一动 <code>i</code>。看箭头落在哪一格，再对照 <code>scores[i]</code> 和 <code>*(p + i)</code> 取到的数。</p>
    </td>
  </tr>
</table>

## 学到最后，能交给同学什么？

假设同学要写个统计成绩的程序，开学时还不知道班上有多少人。数组预留了 30 个位置，第 31 份成绩往哪儿放？

从[第 34 章](documents/08-library/34-interface.md)起，咱们把这个问题做成一个叫 `list` 的小库。用它的人只管往末尾添数，空间不够时，库会申请一块更大的内存，把原来的数搬过去。至于谁来释放内存、申请失败时原来的成绩还在不在，都要写进[接口说明](examples/08-library/38-deliver/list.h)，还得有[测试](examples/08-library/38-deliver/test_list.c)来检查。

到了[第 38 章](documents/08-library/38-deliver.md)，同学拿到[完整目录](examples/08-library/38-deliver/)就能照着说明运行示例。想提前看看成品？装好 GCC 和 Make 后，在仓库根目录执行 `make -C examples/08-library/38-deliver test`，最后会看到「21 项检查都过了。」

## 想一起写这本教程？

欢迎来改一个例子、画一张插图，或者把您第一次学 C 时想问的问题写进对话里。

| 想做的事 | 从这里动手 |
| --- | --- |
| 纠正文中的一处错误 | [正文](documents/)和[示例](examples/)按单元和章名对应。例如，第 1 章的第一份程序是 [hello.c](examples/01-first-program/01-start-with-a-program/hello.c)。 |
| 给某一章补对话 | 先看[对话稿约定与进度](documents/dialog/README.md)。在 `documents/dialog/` 下沿用文章的单元目录和文件名，参考[第 1 章文章稿](documents/01-first-program/01-start-with-a-program.md)和[对话稿](documents/dialog/01-first-program/01-start-with-a-program.md)。 |
| 改进阅读体验 | [站点主题](site/.vitepress/theme/)负责页面布局和互动组件，[Markdown 插件](site/.vitepress/plugins/)负责识别对话、终端记录等内容。 |

<details>
<summary>对话稿怎么写？</summary>

沿用文章的文档头，标题的层级和顺序也要对应。每句对白单独成段，开头写 `作者：` 或 `读者：`。比如：

```markdown
读者：按了回车，终端怎么一句话也没回？

作者：咱们敲个 `ls` 看看，原来只有 `hello.c`，现在旁边多了谁？
```

代码和终端记录单独写在代码块里。两版在同一小节里用到相同的代码块时，保留相同的语言标记、标题和内容，这样切换版本时就能共用同一张卡片。

相对链接从对话稿所在的目录算起。目标章节已有对话稿时，链接到那份稿子。还没有时，先链接到原文章。网站会把两种链接都指向对应的章节页。

</details>

<details>
<summary>在本地预览网站和检查改动</summary>

阅读教程和运行 C 示例不需要搭建网站。要修改站点，请准备 Git、Node.js、pnpm 和 Python 3。仓库的[持续集成配置](.github/workflows/ci.yml)使用 Node.js 22 和 Python 3.12，pnpm 版本见 [package.json](package.json)。

```bash
git clone https://github.com/Awesome-Embedded-Learning-Studio/C-Journey.git
cd C-Journey
pnpm install --frozen-lockfile
pnpm dev
```

打开终端显示的本地地址即可预览。下面的命令都在仓库根目录执行。

| 命令 | 用途 |
| --- | --- |
| `pnpm check:links` | 检查教程里的本地链接和图片路径 |
| `pnpm check:frontmatter` | 检查文档头里的章号、标签等信息，需要安装 PyYAML |
| `pnpm build:examples` | 把单独的 C 源文件编译成目标文件，不链接或运行这些程序 |
| `pnpm build` | 检查链接并构建 VitePress 站点 |
| `pnpm preview` | 在本地预览刚构建好的网站 |

</details>

如果跟着教程做不下去，欢迎[提一个 Issue](https://github.com/Awesome-Embedded-Learning-Studio/C-Journey/issues/new)。请带上章节链接、使用的环境、敲过的命令和完整报错。要是某句解释读了几遍还是不明白，直接贴出那句话也很有帮助。

## 致谢与许可

感谢参与[编写和维护](https://github.com/Awesome-Embedded-Learning-Studio/C-Journey/graphs/contributors)的朋友，也感谢为对话版写下第一批稿子、画出阅读页原型的朋友。学完 C 想接着读现代 C++，可以去同一团队的 [Awesome Modern C++](https://awesome-embedded-learning-studio.github.io/Tutorial_AwesomeModernCPP/) 看看。

C-Journey 采用 [MIT 许可证](LICENSE)。
