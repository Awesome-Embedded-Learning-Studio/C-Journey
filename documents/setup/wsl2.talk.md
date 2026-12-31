---
title: "把工具装好"
description: "在 Windows 上装好跑着 Ubuntu 的 WSL，再装上 gcc 和 VS Code，连上以后终端里能跑 gcc。"
order: 0
tags: [toolchain]
difficulty: beginner
platform: host
---

# 把工具装好

读者：作者大大！我想开始写 C 语言了，咱得先装些啥装备呀？o((>ω< ))o

作者：一共三样：跑着 Ubuntu 的 WSL、Ubuntu 里的 gcc，还有 Windows 上的 VS Code。

读者：等等，Ubuntu 和 WSL 都是啥呀？我电脑明明是 Windows 啊 O.o

作者：Ubuntu 是一种 Linux 系统，跟 Windows 算是平起平坐的另一种操作系统，咱们的编译器 gcc 就装在它里面。

作者：而 WSL 全名叫 Windows Subsystem for Linux，是 Windows 自带的功能。把它装好，Ubuntu 就能直接住在 Windows 里面跑起来啦 (=^･ω･^=)

读者：哇，相当于在 Windows 里开了个 Ubuntu 小房间！等这三样全装完，就能去写代码了吗？

作者：对！只要终端里敲 `gcc --version` 能正常蹦出版本号，[第 1 章](../01-first-program/01-start-with-a-program.md)的每一步都能顺顺当当跟着走。

作者：动手之前先核对个门槛。微软官方要求 Windows 10 得是 version 2004 及以上，内部版本号要到 19041。要是 Windows 11 就没门槛，直接冲就行！

读者：那万一我电脑是老版本 Windows 呢？

作者：老版本折腾 WSL 太绕了，咱不硬刚。直接去[准备页二（MSYS2 路线）](msys2.md)，那边有条不用 WSL 也能学全书的路。

## 看看您的 Windows 能不能装

读者：我咋知道自己电脑版本号够不够呀？

作者：按一下 ++win+r++，左下角会弹出一个“运行”小框。您在里面敲 `winver` 回车。

读者[开心]：(敲完回车) 弹出来一个小窗口！上面写着“版本”和“操作系统内部版本”。

作者：Windows 10 就看紧 Build（内部版本）后面那串数字。到了 19041 及以上就稳了，接着往下走！要是够不上，咱直接转战[准备页二](msys2.md)，装完一样回来学正文。

## 一条命令装好 WSL 和 Ubuntu

读者[开心]：查过了，版本号妥妥够用！下一步干啥？(｀・ω・´)

作者：来开一个管理员身份的 PowerShell，按这几步点：

1. 点左下角开始菜单（直接按 ++win++ 键也行），在搜索框里敲 `powershell`。
2. 右键点最上面的“Windows PowerShell”，选“以管理员身份运行”。
3. Windows 弹窗问允不允许，点“是”。

作者：顺手瞅一眼新窗口最顶上的标题栏，有没有写着“管理员”仨字？有才算开对，没有就关掉重开哦。

读者：有“管理员”仨字啦！接下来敲啥命令？

作者：敲这句，然后回车：

```bash
wsl --install -d Ubuntu-24.04
```

读者[疑惑]：等等，`-d Ubuntu-24.04` 是啥意思呀？不写行不行？

作者：`-d` 后面跟的是要装的**发行版**名字。Linux 各家打包出来的系统叫发行版，Ubuntu 是其中一家，24.04 是版本号。

作者：不带 `-d` 的话，微软会装眼下默认的新版本。书里的输出全是对着 Ubuntu 24.04 跑出来的，带上 `-d Ubuntu-24.04` 就能跟书完全对齐啦。

读者：(敲完回车) 它开始疯狂跑进度条了！要等多久呀？

作者：安装包几百 MB，网快几分钟，网慢就去倒杯水歇会儿~ 装完要是提示重启电脑，照着重启就行。

读者：对了，我有个朋友敲完这句，屏幕蹦出一整屏英文帮助文字，是翻车了吗 O.o

作者：不算翻车！微软文档专门提过，那样说明 WSL 本体早就在电脑里了，只缺 Ubuntu。把同一条命令原样再敲一遍，就能把 Ubuntu 补装上。

读者[吃惊]：(重启回来) 哇，刚进桌面就自动弹出来一个黑框框，让我输用户名和密码！

作者：没错！(要是不自动弹，点开始菜单搜 `ubuntu`，点开“Ubuntu 24.04 LTS”就行。) 照提示来：用户名用小写字母开头，输完回车。

读者[吃惊]：(输密码中) 救命！我键盘坏了吗？！输密码怎么屏幕上啥都不显示，连星号都没有！(っ °Д °;)っ

作者：哈哈哈别慌！Linux 终端输密码就是彻底隐身的，连星号都不给看。您盲打完直接回车，再输一遍确认就行。

作者：记住这对用户名和密码哦，它是您在 Ubuntu 里的身份，马上装 gcc 就要靠它授权！

## 给 Ubuntu 装上编译器

读者：用户名和密码都设好了！现在怎么把 gcc 请进来？

作者：在 Ubuntu 窗口里，把下面两行挨个敲进去，每行敲完回车：

```bash
sudo apt update
sudo apt install -y build-essential
```

读者[疑惑]：先等等！`sudo`、`apt`、`build-essential` 这一长串都是啥玩意儿啊，我听不懂喵！(=^･ω･^=)

作者：咱们从中间看。`apt` 是 Ubuntu 的软件管家，`update` 是请它取一份最新的软件清单。

作者：`sudo` 是临时借管理员权限用的。装软件要动系统，它就会问您要密码，输您刚设的那个（照样不显示，盲打回车）。等清单拉完，屏幕回到 `$` 提示符就完事了（提示符就是终端等您敲下一条命令的标记）。

读者：那第二行的 `build-essential` 和 `-y` 呢？

作者：`build-essential` 是 Ubuntu 打包好的一整套编译工具，里面有 `gcc`、`g++`、`make`、`dpkg-dev`，还有 C 标准库头文件（`libc6-dev`）。`-y` 的意思是遇到“是否继续”这类提问一律自动答 yes，省得您一直守着屏幕敲回车。

读者：(等屏幕滚完进度回到 `$`) 滚完了！怎么确认 gcc 真的装好了呀？

作者：敲一条命令验验货：

```terminal 确认 gcc 装好了
$ gcc --version
gcc (Ubuntu 13.3.0-6ubuntu2~24.04.1) 13.3.0
Copyright (C) 2023 Free Software Foundation, Inc.
This is free software; see the source for copying conditions.  There is NO
warranty; not even for MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
```

读者：第一行打出来是 `gcc (Ubuntu 13.3.0-...)` 开头的！后面括号里的小尾巴好像跟书上差了一丢丢，没事吧？

作者：完全没事，小尾巴会随 Ubuntu 更新变，认准 `gcc (Ubuntu 13` 开头就妥了！要是它回您 `command not found`（找不到命令），多半是 `build-essential` 拼错了，检查中间的连字符重敲一遍就行。

## 装 VS Code，连上 Ubuntu

读者：gcc 搞定啦！现在是不是该装 VS Code 了？

作者：对！VS Code 本体装在 Windows 上，干活时靠一个叫 WSL 的扩展连进 Ubuntu。按这三步走：

1. 浏览器打开 `code.visualstudio.com`，点“Download for Windows”，下完双击安装。一路下一步就行，唯独到“选择附加任务”那页瞅一眼，确认**“添加到 PATH”**是勾着的（默认本来就勾着），留着它以后终端里才能用 `code` 命令。
2. 打开 VS Code，点左边竖排像几个小方块叠在一起的“扩展”图标（或者按 ++ctrl+shift+x++），搜 `wsl`，找发布者是 `Microsoft`、名字就叫 `WSL` 的那个，点“安装”。
3. 按 ++ctrl+shift+p++ 调出命令面板，敲 `wsl`，选中 **“WSL: 连接到 WSL”**（英文界面叫 **“WSL: Connect to WSL”**）。

读者[疑惑]：(点完连接) 窗口重开了，而且右下角一直在转圈圈，卡住了吗？O.o

作者：头一回连接，VS Code 要往 Ubuntu 里装它自己的服务组件，等个一两分钟就好，以后秒连！

读者[开心]：停下来了！左下角多了个带 `WSL` 的徽标，鼠标放上去还写着 `Ubuntu-24.04`！(☆▽☆)

作者：大功告成！看到它就说明窗口已经稳稳连上 Ubuntu 了。要是没出现，多半是 WSL 扩展没装好或者 Ubuntu 没装成，回对应步骤查一遍就行。

## 装不上的时候

读者：作者大大，要是有小伙伴装 WSL 路上卡壳了咋办呀？

作者：最常见就三种情况，对号入座就能解：

作者：一种是报错里冒出 `virtualization`、`Virtual Machine Platform` 或 `hypervisor`。这多半是 CPU 的**虚拟化**功能在 BIOS（开机最先跑的那层底层设置）里关着。

读者：咋查虚拟化开没开呢？

作者：按 ++ctrl+shift+esc++ 打开任务管理器，切到“性能”再点 CPU，看右下角“虚拟化”那一行。要是写着“已禁用”，就得重启开机时按 `Del` 或 `F2`（看各家电脑说明书）进 BIOS，在 `CPU` 或 `Advanced` 页面里找 Intel 的 `VT-x`（或 `Intel Virtualization Technology`）或者 AMD 的 `SVM`，改成 `Enabled` 保存重启。

作者：怕动 BIOS 出错的话也别硬撑，直接走[准备页二（MSYS2 路线）](msys2.md)，那条路完全不靠虚拟化。

读者：还有另外两种情况呢？

作者：一种是电脑开着 **S 模式**（只许从微软商店装应用的精简模式，商店外的包和命令行工具全拦）。打开 Windows 设置搜“S 模式”或者去“激活”页就能看到状态。出路就两条：要么切出 S 模式（微软规定切换不可逆，拿不准先问老师或管电脑的人），要么换一台不受限的电脑。想试试 MSYS2 能不能过，[准备页二](msys2.md)里也写了它会卡在哪。

作者：还有一种是公司或学校配的电脑，您可能没有权限开虚拟化或安装软件。先问问管理员允许装哪些工具。要是只缺虚拟化，也可以试试[准备页二](msys2.md)里的 MSYS2。

## 延伸阅读

- 微软官方的 WSL 安装说明（书里的安装命令和系统要求都对着它写）：https://learn.microsoft.com/windows/wsl/install
- VS Code 官方的 WSL 文档（扩展和连接的详细说明）：https://code.visualstudio.com/docs/remote/wsl

读者：差点忘了问！书里的终端报错都是英文的，我这边会不会冒出中文报错啊？

作者：来，敲一句 `echo $LANG` 瞄一眼您现在的语言环境：

```terminal 看一眼语言环境
$ echo $LANG
C.UTF-8
```

作者：打出 `C.UTF-8` 或 `en_US.UTF-8` 就跟书完全一致。就算打出别的、以后冒出中文报错也别慌，报错里的关键字（`error`、`No such file`、`command not found`）长得都一样，认准关键字照样跟得上。

读者[开心]：全都齐活啦！终端里 `gcc --version` 已经稳稳亮出 `gcc (Ubuntu 13.3.0-...)` 了！

作者：棒极了！装备全部就位，快冲进[第 1 章](../01-first-program/01-start-with-a-program.md)写出您的第一个 C 程序吧！(｡･ω･｡)ﾉ♡
