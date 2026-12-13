---
title: "装不上 WSL 就用 MSYS2"
description: "在 Windows 上用 MSYS2 的 UCRT64 环境装好 gcc，跑通第一个程序，接着读后面的章节。"
order: 1
tags: [toolchain]
difficulty: beginner
platform: host
---

# 装不上 WSL 就用 MSYS2

上一页[《把工具装好》](wsl2.md)里列出的装不上 WSL 的情形，多数在本页都有对应的走法，S 模式的机器要走哪条路，下文有单独的交代。路的名字叫 MSYS2，它是一套直接装在 Windows 上的编译工具集，您装它的时候不用开虚拟化的开关，也不用走微软商店的渠道，它的 gcc 编出来的直接就是 Windows 上能跑的程序。装好了它，后面的章节照样一章一章跟得下来，跟主线章节对不上的地方，本页末尾的清单里逐项列着。

要做的事跟上一页是平行的：把 MSYS2 的本体装上，把它更新到最新的状态，装好咱们的 gcc，再把 VS Code 的终端接到 UCRT64 的环境上。UCRT64 是 MSYS2 里一个环境的名字，白话的解释咱们到装 gcc 的时候再说，用到的时候您照着点就行。

## 装 MSYS2 本体

动手的入口在浏览器里，您打开 [msys2.org](https://www.msys2.org/)。首页最显眼处的下载按钮，指向的是一个名字带日期的安装器，眼下的文件名是 msys2-x86_64-20261120.exe 的样子，日期就是它的版本号，您看到的版本多半比笔者的新，认准官网的下载入口就对了。官网的安装说明还写着一条门槛，机器得是 64 位的 Windows 10（1809 及以上），或者更新的系统。上一页用 winver 查过版本号的话，够得着上一页的门槛，这里的门槛也就够了。版本号比上一页的门槛低、但是已经到了 1809 的话，这一页的路照样走得通。

双击下载好的安装器，Windows 多半会弹出蓝色的 SmartScreen 提示，那是系统的安全检查在拦它不认识的程序。MSYS2 官方的安装说明里写了应对，More info（更多信息）点了以后，跟着的那一步是 “Run anyway”，按钮上的字就是仍要运行的意思。安装的文件夹保持默认的 C:\msys64 就好，官方推荐的安装位置是短的、纯英文的、不带空格的路径，装进别的地方的话，有的工具会出毛病。剩下的页面您一路点下去就行，中间通常会弹一次管理员确认的窗口，点了同意才继续，公司或者学校的电脑要是连这个授权都给不了的话，结局就跟 S 模式的机器一样了。点完最后的 Finish，屏幕上自动弹出来的终端窗口就是 UCRT64 环境的终端，它马上就要派上用场了。

开着 S 模式的机器要单独交代一句。S 模式对商店外的程序拦得比 SmartScreen 更严，有的机器连 “Run anyway” 的按钮都不给，要是您的机器连这个入口都不给，MSYS2 的路也被堵住了。出路有三条：一是用学校机房或者实验室的电脑，二是不受限制的家里电脑，三是切出 S 模式（微软官方的[切换说明](https://support.microsoft.com/en-us/windows/experience/platform-variants/switching-out-of-s-mode-in-windows)里写了步骤，也写明了切换不可逆，上一页交代过它是不可逆的，您拿不定主意的话，跟同学或者任课老师商量好了再动）。

## 把 MSYS2 更新到最新

咱们拿到的安装器是某一个日期的快照（快照是把当时全套软件原样打包下来的一份），装完的头一件事是让它自己追上最新的版本。pacman 是 MSYS2 里管安装和更新的工具，角色跟上一页 Ubuntu 里的 apt 一样，您把下面的命令敲进去就启动了更新：

```bash
pacman -Suy
```

尾部的 y 是把软件清单拉到最新的意思，u 是把装好的包升级上去，打头的 S 是 pacman 安装或同步的大动作。您敲完回车，屏幕要滚上一阵子的进度，结尾要是打出 there is nothing to do 的话（意思是没得可更新），那也是正常的结果，说明您机器里的快照已经够新了。

要留神的是中途的提问。轮到核心包更新的时候，pacman 会提示要关闭所有 MSYS2 的窗口，弹出的原话是英文的 “To complete this update all MSYS2 processes including this terminal will be closed”，您敲 Y 回车以后，窗口自己就关了。这不算出了错，它是官方更新流程里的一环：重开 MSYS2 UCRT64 的终端，第二遍跑的还是同一条命令，剩下的包就补完了，官方更新指南里写的流程正是这样的。往后隔了一阵子回来，您还是用同一条命令，把整个 MSYS2 刷新成最新的。

## 给 UCRT64 装上 gcc

咱们要装的 gcc 在 MSYS2 里是一个包（包是打包好的一份软件，装和卸都是按包来办的），包的名字叫 mingw-w64-ucrt-x86_64-gcc，这是 MSYS2 包仓库里的现行名字。名字是长的，意思其实拼在明面上：mingw-w64 是给 Windows 供应 gcc 的项目，ucrt 是 Windows 的 C 运行库（Windows 10 起系统里自带的就是它），x86_64 表示的是 64 位。命令您照下面的敲：

```bash
pacman -S mingw-w64-ucrt-x86_64-gcc
```

pacman 会把它依赖的十几个包一起列出来（都是 gcc 的配套工具，官网现在的例子里是 17 个，数字是随版本变的），问您是否继续，您直接回车，就是替它答了 yes。下载加安装是几分钟的事，完了以后提示符回来。终端是您敲命令的窗口，提示符是它等您敲下一条命令时显示的 `$`。

::: warning 认准 UCRT64
MSYS2 的一个软件里备着几套各自独立的工具箱，环境就是工具箱的名字：您切到了哪个环境，终端找命令的范围就跟着变，找到的 gcc 也不同。官方的环境说明里写着拿不准就选 UCRT64，书里用的也是它。环境的名字跟着入口走：开始菜单里点的得是 MSYS2 UCRT64，装完时自动弹出来的那个也是它。要是您敲了命令，终端却回了 command not found 的话，多数是窗口开成了别的环境，您关掉它，重开 MSYS2 UCRT64 的窗口就行。网上还有不少老教程教的是 MINGW64，它已经被官方宣布了弃用（2026 年 3 月的决定），咱们别跟着它走。
:::

装好了没有，您在 UCRT64 的终端里敲下面的命令问一问：

```bash
gcc --version
```

您打出来的第一行要是长得像 `gcc.exe (Rev3, Built by MSYS2 project) 16.2.0`，就说明装好了。括号里 Rev 后面的数字、末尾的版本号都会随更新变，字样里固定的是 gcc.exe 的开头和 Built by MSYS2 project 的字眼。它的样子跟上一页 Ubuntu 的输出不一样：Ubuntu 那边第一行是 `gcc (Ubuntu 13.3.0-…)` 打头的，MSYS2 的命令带着 .exe 后缀，括号里说的是编译器由 MSYS2 出品。终端要是回了 command not found，您回到上面 warning 里说的环境问题去查就是了。

## VS Code 换用 UCRT64 的终端

走 MSYS2 的您用不着上一页的 WSL 扩展，也不存在连接的动作：VS Code 打开的文件夹就在 Windows 里，代码和 gcc 都是在 Windows 这边的。缺的环节只有一个，VS Code 新开的终端默认是 PowerShell，PowerShell 里没有咱们刚装的 gcc（UCRT64 环境的实质，是把 gcc 所在的 /ucrt64/bin 目录排到 PATH 的最前面，别的环境不这么排的。PATH 说的则是终端找命令时挨个翻的一份目录清单），所以要把 VS Code 的终端换成 UCRT64。

VS Code 把每种可以开的终端叫一个 profile（配置档案），咱们下面把 UCRT64 注册成一个 profile，再把它设成默认的。settings.json 的开法：咱们按 ++ctrl+shift+p++ 调出命令面板，搜的是 settings json，您选的是打开用户设置（JSON）的选项，英文的原名是 `Preferences: Open User Settings (JSON)`。往打开的 json 里加上下面的内容，profile 的写法出自 MSYS2 官方的 VS Code 说明，设默认用的键出自 VS Code 官方的终端文档：

```json
{
    "terminal.integrated.profiles.windows": {
        "MSYS2 UCRT": {
            "path": "cmd.exe",
            "args": [
                "/c",
                "C:\\msys64\\msys2_shell.cmd -defterm -here -no-start -ucrt64"
            ]
        }
    },
    "terminal.integrated.defaultProfile.windows": "MSYS2 UCRT"
}
```

settings.json 里已经有内容的话，profiles.windows 这个键要是已经有了，把 MSYS2 UCRT 的段落并进去就行，原有的配置您别整个覆盖掉。改完了以后新开一个终端（终端面板右上角的加号点一下），新终端就是 UCRT64 的了。VS Code 可能会弹出确认的提示，问的是允不允许用 C:\msys64 里的这个终端，装在不那么安全的位置的终端会多问这么一句（官方判据的说法是这样的），您点了允许就是了。

不想动设置的话也有临时的走法：终端面板右上角加号旁边有个下拉的箭头，您点开它，列表里选中的是 MSYS2 UCRT，这样开出来的终端就在 UCRT64 环境里了。它的短处是再开一个新终端时默认还是回到 PowerShell，每一回都得您手动选，笔者的建议还是把默认改掉，改一次就一劳永逸了。

验证的办法跟上一节一样：您在 VS Code 的终端里跑 `gcc --version`，还是那行 gcc.exe 开头的输出，终端就接通了。书里的章节从第 1 章起都假设终端里的 gcc 应答得出来，这个前提在您这边也成立了。

## 跟主线对不上的地方

书里的正文按 WSL 加 Ubuntu 写，走 MSYS2 的读者拿下面的清单换算，每一项都是值得对着查的：

- 编出来的程序多一个后缀。编译命令两边一模一样，MSYS2 的 gcc 编出来的程序叫 hello.exe（Windows 的可执行程序都带 .exe 后缀），所以书里运行命令写 `./hello` 的地方，您敲 `./hello.exe`。
- 路径的写法两边不同。MSYS2 的终端里 C 盘写成 /c/，Windows 里的 C:\Users\您的用户名\c-journey 到了终端里就是 /c/Users/您的用户名/c-journey。书里 /home/ 开头的路径（那是 Ubuntu 的家目录）和带 ~ 的写法，在您这边按场合换：MSYS2 的终端里换成 /c/Users/ 开头的完整路径，Windows 的文件对话框里（比如 VS Code 的“打开文件夹”）换成 C:\Users\ 开头的写法，换对了场合，照着敲一定到得了。[第 1 章](../01-first-program/01-start-with-a-program.md)建 c-journey 文件夹的时候，建议就建在 Windows 的用户文件夹里，资源管理器里看得见，VS Code 打开它也顺。
- 报错里的路径长得不同。书里的报错路径是 /home/ 开头的，MSYS2 的报错里冒出来的可能是 C:/msys64/… 或者 C:\Users\… 这样的 Windows 写法，分隔符用的是反斜杠。认它指的是哪个文件就行，斜杠的方向不用管。
- 书里凡是出现 WSL、Ubuntu、“在 Ubuntu 里”的地方，走 MSYS2 的您都在 UCRT64 的终端里做同样的事。VS Code 的左下角没有 WSL 徽标是正常的，那个徽标是主线读者的标记，您这边本来就不该有它。
- 终端输出的字样可能对不上。书里贴的输出全部出自 Ubuntu 的 gcc 13.3.0，MSYS2 现在的 gcc 是 16.2.0，编译器的提示文字可能差几个字（报错的措辞、警告的说法都有可能变），程序算出来的数是一样的。见到出入，认报错的结构，别逐字对。

## gdb 到第 18 章再装

[讲调试的那一章](../04-functions/18-check-one-function.md)用的 gdb，在 MSYS2 里是一个单独的包（包名 mingw-w64-ucrt-x86_64-gdb），装 gcc 的时候是不带它的。到了那一章，您在 UCRT64 的终端里跑 `pacman -S mingw-w64-ucrt-x86_64-gdb` 就行，装法跟今天的 gcc 一样。现在您不用动它，咱们把这件事记在心里就够了。

## 延伸阅读

- MSYS2 官网首页（下载安装器、装 gcc 的步骤对着它写的）：https://www.msys2.org/
- MSYS2 的环境说明（UCRT64 是什么、为什么选它，MINGW64 弃用的决定也记在里面）：https://www.msys2.org/docs/environments/
- MSYS2 的更新指南（关掉终端重开再跑一遍的流程出自它）：https://www.msys2.org/docs/updating/
- gcc 的包页面（包名和现行版本对着它写的）：https://packages.msys2.org/packages/mingw-w64-ucrt-x86_64-gcc
- MSYS2 官方的 VS Code 接入说明（settings.json 里的 profile 写法出自它）：https://www.msys2.org/docs/ides-editors/
- VS Code 官方的终端 profile 文档（设默认终端和下拉选 profile 的做法出自它）：https://code.visualstudio.com/docs/terminal/profiles
- MSYS2 的路径说明（C 盘写成 /c/ 的出处）：https://www.msys2.org/docs/filesystem-paths/
- MSYS2 官方的安装说明（安装器的下载、SmartScreen 的应对和系统的门槛出自它）：https://www.msys2.org/docs/installer/

您在终端里打出 `gcc.exe (Rev…, Built by MSYS2 project)` 那一行，环境就备好了，书里的命令都能照着敲。
