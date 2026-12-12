---
title: "把工具装好"
description: "在 Windows 上装好跑着 Ubuntu 的 WSL，再装上 gcc 和 VS Code，连上以后终端里能跑 gcc。"
order: 0
tags: [toolchain]
difficulty: beginner
platform: host
---

# 把工具装好

书里的 C 程序都跑在一个叫 Ubuntu 的 Linux 系统里，Linux 是跟 Windows 并排的另一种操作系统，gcc（把源代码翻译成程序的编译器）就装在它的里面。WSL 的全名是 Windows Subsystem for Linux，它是 Windows 自带的功能，装好了它，Ubuntu 就能在 Windows 里跑起来了。要装的工具是三样：跑着 Ubuntu 的 WSL、Ubuntu 里的 gcc、Windows 上的 VS Code，等这些都装完了，您在终端里敲 `gcc --version`，打出来的是它的版本号，后面[第 1 章](../01-first-program/01-start-with-a-program.md)的每一步都能照着做。

咱们动手之前，有一个前提得跟您确认。微软官方的安装说明写明了系统要求，Windows 10 得是 version 2004 及以上的版本，内部版本号的门槛是 19041。机器要是 Windows 11 的话，就没有版本的门槛，往下装就是了。老版本 Windows 的装法复杂得多，本书就不带着走了，走不了 WSL 的话，[准备页二](msys2.md)有一条不用 WSL 的路线。

## 看看您的 Windows 能不能装

运行框的开法是按 ++win+r++，屏幕左下角弹出来的就是它，您在里面敲 `winver` 回车，随后弹出的是一个小窗口，里面写着系统的版本和内部版本号（Build 后面跟着的那串数字）。Windows 10 的机器看内部版本号，Build 后面的数字到了 19041 及以上，下面的步骤就都能照着走。数字够不上的话，咱们就直接去[准备页二](msys2.md)，后面装好了再回来。

## 一条命令装好 WSL 和 Ubuntu

1. 点屏幕左下角的开始菜单（按一下 ++win++ 键也是一样的），在搜索框里直接敲 powershell，搜索结果最上面出现的就是 Windows PowerShell，您用鼠标右键点它，菜单里的“以管理员身份运行”点下去，跟着弹出来的窗口是 Windows 在问您允不允许，点了“是”，管理员身份的 PowerShell 就开了。窗口开没开对，看的是标题栏上有没有“管理员”两个字，有的话才是管理员身份，没有就是开错了，关掉重来一遍就是了。
2. 窗口开好了以后，您把下面的命令敲进去，回车：

```bash
wsl --install -d Ubuntu-24.04
```

`-d` 后面跟的是要装的发行版的名字。发行版是 Linux 各家打包出来的版本，Ubuntu 就是其中的一家，24.04 是它的版本号。`wsl --install` 不带 `-d` 的话，微软给的是默认的发行版，眼下默认的已经排到更新的版本去了，书里的输出全部对着 Ubuntu 24.04，所以咱们带上 `-d Ubuntu-24.04`，把版本固定在跟书一致的地方。

命令敲完了，PowerShell 就开始下载安装了，包的大小有几百 MB，网速快的几分钟就完，慢的要多等一会儿。结束的时候提示要重启电脑，您重启就是了。微软的说明里还交代了一种情形：敲下去弹出来的是一整屏的帮助文字，说明 WSL 本体早就在机器上了，缺的只是 Ubuntu，您把同一条命令再敲一遍，照样能把缺的发行版补上。

重启了以后，Ubuntu 的窗口多半会自己弹出来，让您建用户。没弹的话，您点开开始菜单、敲 ubuntu、点开列表里的“Ubuntu 24.04 LTS”就是了。窗口里的提示会一步一步带着您走：用户名得是小写字母开头的，您输完回车，然后就是设密码的环节。输密码的时候，屏幕上是一个字符都不显示的，连星号都是看不见的，这是 Linux 的老习惯，您照输就行，输完了回车，确认的办法是再输一遍。这对用户名和密码是您在 Ubuntu 里的用户身份，马上装 gcc 的时候就要拿它授权。

## 给 Ubuntu 装上编译器

打开 Ubuntu 的窗口，下面的两行命令您挨个敲进去，每行敲完了就回车：

```bash
sudo apt update
sudo apt install -y build-essential
```

头一行的 apt 是 Ubuntu 的软件管家，装软件的活都靠它办，update 是让它把最新的软件清单拉下来，清单里写的是去哪儿下载、有哪些版本。sudo 是借管理员权限用的工具，装软件是改系统的操作，得拿着管理员权限才动得了，每次问您要密码的就是它，您输的是刚设的那个，屏幕上照旧是不显示的，输完了回车。清单拉完了，提示符就回来了。终端是您敲命令的窗口，提示符是它等您敲下一条命令时显示的 `$`。

第二行的 build-essential 是 Ubuntu 把编译要用的工具打成的包，笔者在 Ubuntu 24.04 上查过它的清单，里面装的是 gcc、g++、make 和 dpkg-dev，外加 C 语言标准库的头文件（包名是 libc6-dev）。`-y` 的意思是，“是否继续”这样的提问，它一律替您答 yes，您就不用守在屏幕前了。下载加安装会滚一屏的进度，几分钟的事，滚完了回到提示符，就是装完了。

装好了没有，您敲一条命令验证一下就是：

```terminal 确认 gcc 装好了
$ gcc --version
gcc (Ubuntu 13.3.0-6ubuntu2~24.04.1) 13.3.0
Copyright (C) 2023 Free Software Foundation, Inc.
This is free software; see the source for copying conditions.  There is NO
warranty; not even for MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
```

打出来的第一行以 `gcc (Ubuntu 13` 开头就是装好了，后面括号里的那串后缀会随 Ubuntu 的更新变，您不用对着它改。终端回的是 `command not found`（找不到命令）的话，多半是第二行的单词拼错了，build-essential 的中间是连字符，您对着正文再敲一遍，重新验证就是了。

## 装 VS Code，连上 Ubuntu

VS Code 是微软出的代码编辑器，书里的代码都在它里面写。它的本体装在 Windows 上，干活的时候靠 WSL 扩展连到 Ubuntu 里，装和连的步骤咱们挨个走：

1. 浏览器里打开 code.visualstudio.com，点页面上的“Download for Windows”，下载完了双击安装包，安装向导一路点下去就是，唯独“选择附加任务”所在的页面要留意，您确认一下“添加到 PATH”是勾着的（默认是勾着的），保住这个勾，往后的终端里才能用 `code` 命令。
2. VS Code 打开以后，左侧竖排图标里方块叠加的那个就是扩展面板，点它或者按 ++ctrl+shift+x++ 都行，搜索框里敲 wsl，发布者写着 Microsoft、名字就叫 WSL 的那一项，您点“安装”。
3. 按 ++ctrl+shift+p++ 调出命令面板，敲 wsl，选“WSL: 连接到 WSL”，界面是英文的话，同名的一项叫 “WSL: Connect to WSL”。

连接的时候窗口会重新开一个。头一回连接的时候，VS Code 要往 Ubuntu 里装它自己的服务组件，您等上一两分钟，往后就快了。连上的标志是左下角的徽标带上了 WSL 字样，把鼠标悬在上面能看到 Ubuntu-24.04 的发行版名，您看到它，这个窗口里的活儿就都落在 Ubuntu 里了。徽标没出现的话，多半是 WSL 扩展没装好或者 Ubuntu 没装成的缘故，回到对应的步骤再查一遍就是了。

## 装不上的时候

提示里冒出 virtualization、Virtual Machine Platform 或者 hypervisor 这样的字样，多半是 CPU 的虚拟化功能在 BIOS 里关着，BIOS 是电脑开机时跑在最前面的那层设置。快速确认的入口在任务管理器：您按 ++ctrl+shift+esc++ 打开它，您再切进“性能”的页面里点开 CPU，右侧的数据里有“虚拟化”这样的一行，要是里面写的是“已禁用”，问题就出在它身上了。要打开它的话，得重启进 BIOS：开机自检的时候，您按 Del 或者 F2（各品牌的按键不一样，看自己电脑的说明书），在 CPU 或者 Advanced 一类的页面里，找 Intel 平台的 VT-x（有的机器叫 Intel Virtualization Technology）或者 AMD 平台的 SVM，把它的值改成了 Enabled，保存了重启。不想动 BIOS 的话，[准备页二](msys2.md)有一条不靠虚拟化的路线。

还有的机器开在 S 模式里。S 模式是只允许从微软商店装应用的精简模式，商店以外的安装包都会被它拦下，命令行的东西也装不了，[准备页二](msys2.md)里的 MSYS2 路线也未必装得上去。查的办法照旧在设置里：您打开设置应用，在设置的搜索框里敲 S 模式，或者您走进“激活”的页面，S 模式的状态就在那上面写着。您的出路有两条。一条是您把机器切出 S 模式，微软的切换流程是不可逆的，拿不定主意的话，您问问任课老师或者管电脑的人再动手。另一条是换一台不受限制的电脑。想试一试 MSYS2 路线的话，准备页二里写了它在 S 模式下会卡在哪一步，卡得过卡不过，要看您的电脑拦得多严。

公司或者学校发的电脑也常有装不上的：管理策略是关着虚拟化、锁着管理员权限的，有的机器连“以管理员身份运行”的入口都点不出来，或者安装到中途报出权限的错误。这样的电脑归 IT 部门管，您别自己硬改设置，咱们直接走[准备页二](msys2.md)，走完的效果跟主线是一样的。

## 延伸阅读

- 微软官方的 WSL 安装说明（书里的安装命令和系统要求都对着它写）：https://learn.microsoft.com/windows/wsl/install
- VS Code 官方的 WSL 文档（扩展和连接的详细说明）：https://code.visualstudio.com/docs/remote/wsl

书里贴的终端输出和报错都出自英文的环境，咱们敲一条 `echo $LANG` 就能看到眼下用的语言环境：

```terminal 看一眼语言环境
$ echo $LANG
C.UTF-8
```

敲出来的要是 `C.UTF-8` 或者 `en_US.UTF-8`，就跟书里的输出对得上。敲出来的是别的值、往后的报错冒出来的是中文的话，您也别慌，报错里的关键字（error、No such file、command not found）长得是一样的，认准了关键字就能跟着书走。

到了这一步，您在终端里敲 `gcc --version`，打出来的就是 `gcc (Ubuntu 13.3.0-…)` 那一行，装工具的活儿就算完了。
