---
title: "装不上 WSL 就用 MSYS2"
description: "在 Windows 上用 MSYS2 的 UCRT64 环境装好 gcc，跑通第一个程序，接着读后面的章节。"
order: 1
tags: [toolchain]
difficulty: beginner
platform: host
---

# 装不上 WSL 就用 MSYS2

读者：救命啊作者大大！我电脑装不上 WSL，是不是没法学 C 语言了 QAQ

作者：安啦，哪有这么容易劝退！上一页[《把工具装好》](wsl2.md)里装不上 WSL 的大多数情况，今天这页都能搞定（S 模式机器的情况下面也会单独交代）。

读者：啥神奇路线呀？

作者：叫 **MSYS2**，是一套直接装在 Windows 上的编译工具集。不用开虚拟化，也不走微软商店，编出来的直接就是 Windows 能跑的程序！

读者：那跟主线教程不会脱节吧？

作者：放心，一章一章照样跟。少数跟主线不一样的细节，这页末尾列了对照清单。咱今天一共做四件事：装 MSYS2 本体、更新到最新、装 gcc、再把 VS Code 终端接到 `UCRT64` 环境上。

读者：`UCRT64` 听着像什么高达型号 O.o

作者：哈哈哈，它是 MSYS2 里一套环境的名字，一会儿装 gcc 时我细说，眼下跟着点就行！

## 装 MSYS2 本体

作者：打开浏览器进 [msys2.org](https://www.msys2.org/)，首页最显眼的下载按钮会给你一个带日期的安装器，比如 `msys2-x86_64-20261120.exe`（日期就是版本号，你下到的多半更新，认准官网入口就对了）。

作者：顺便对一眼门槛：64 位 Windows 10（1809 及以上）或者更新的系统就行。上一页用 `winver` 查过的话，够得着那边就肯定够得着这边；要是比那边低但到了 1809，这边也稳过！

读者：(双击安装包，突然弹出蓝屏提示) 呜哇！Windows 弹了个蓝色警告拦住我了！(っ °Д °;)っ

作者：别慌，那是 Windows 的 SmartScreen 安全检查，拦它不熟的程序。照 MSYS2 官网说明点一下 **More info（更多信息）**，再点 **Run anyway（仍要运行）** 就过啦。

读者：安装路径可以随便改到 D 盘中文文件夹里吗？

作者：千万别！保持默认的 `C:\msys64` 最省心。官方要求路径要短、纯英文、不能带空格，改到别的歪地方，有些工具容易出怪毛病。

作者：剩下的一路点下去，中途弹管理员确认就点同意（如果公司或学校电脑连这个都不让点，那结局就跟 S 模式差不多了）。点完 Finish，屏幕上会自动弹出一个终端窗口，它就是 **UCRT64** 终端！

读者：等等，要是电脑开着 S 模式，连“仍要运行”都不给点怎么办？

作者：如果 S 模式拦得那么死，MSYS2 这条路也确实被堵住了。办法有仨：去学校机房或实验室电脑、换台不受限的家用电脑，或者按微软官方的[切换说明](https://support.microsoft.com/en-us/windows/experience/platform-variants/switching-out-of-s-mode-in-windows)切出 S 模式。不过切换是不可逆的，拿不准记得先问同学或老师再动手！

## 把 MSYS2 更新到最新

读者：UCRT64 终端弹出来啦！现在直接装 gcc 吗？

作者：先更新！咱下到的安装器只是某个日期的快照（打包好的旧版合集），得先让它追上最新进度。

作者：MSYS2 里管安装和更新的软件管家叫 `pacman`（跟上一页 Ubuntu 的 `apt` 是同行）。敲这句回车：

```bash
pacman -Suy
```

读者：`-Suy` 这仨字母又是啥暗号呀？

作者：拆开记超好懂：`-S` 是 sync（同步）的缩写，管下载安装和同步软件；`u` 可以记成 update / upgrade（更新升级）的缩写，负责把已经装好的旧包升到最新；`y` 则是刷新并拉一份最新的软件清单。

作者：合起来敲下去，屏幕就会开始滚进度。要是滚完打出 `there is nothing to do`（没啥可更的），说明你刚下的安装包已经够新啦，完全正常！

读者：(敲完一会儿突然停住弹英文) 欸？它提示说 `To complete this update all MSYS2 processes including this terminal will be closed`，让我敲 Y，是要把我窗口关了吗 O.o

作者：对！更新核心包时会让你关掉所有 MSYS2 窗口，这不是报错，是官方标准流程。你敲 `Y` 回车让它自己关，然后从开始菜单重新打开 **MSYS2 UCRT64**，再把 `pacman -Suy` 跑第二遍，把剩下的包补完就彻底搞定啦！

作者：以后隔阵子想升级 MSYS2，也是敲同一句。

## 给 UCRT64 装上 gcc

读者：两遍更新都跑完啦！快把 gcc 请出来吧！(｀・ω・´)

作者：MSYS2 里软件都是按“包”来装卸的，咱要装的包名字挺长，叫 `mingw-w64-ucrt-x86_64-gcc`。敲这句：

```bash
pacman -S mingw-w64-ucrt-x86_64-gcc
```

读者：好长一串！我能直接复制粘贴不？

作者：当然！顺便拆给你看懂：`mingw-w64` 是给 Windows 供 gcc 的项目，`ucrt` 是 Windows 10 起自带的 C 运行库，`x86_64` 就是 64 位。

作者：敲完后 `pacman` 会列出它依赖的十几个配套包（官网例子里是 17 个，数字会随版本变），问你继不继续，直接回车就是默认选 yes。等它装完回到 `$` 提示符就行！

读者：对了，我刚才在开始菜单里看到好多名字长得很像的入口，什么 MINGW64、MSYS、UCRT64，随便点一个行不行？

作者：绝对不行！认准 **MSYS2 UCRT64**！MSYS2 里备着好几套独立的工具箱，切错窗口就找不着刚装的 gcc。还有网上老教程常教 MINGW64，官方早在 2026 年 3 月就宣布弃用它了，咱别踩那个坑！

::: warning 认准 UCRT64
MSYS2 的一个软件里备着几套各自独立的工具箱，环境就是工具箱的名字：切到哪个环境，终端找命令的范围就跟着变，找到的 gcc 也不同。官方建议拿不准就选 UCRT64，本书用的也是它。开始菜单里认准 **MSYS2 UCRT64**（装完自动弹出的也是它）。要是敲命令回 `command not found`，多半开错了环境，关掉重开 MSYS2 UCRT64 就行。老教程里的 MINGW64 已被官方弃用（2026 年 3 月决定），不要跟着走。
:::

读者：记死了，认准 UCRT64！那现在敲啥验货呀？

作者：在 UCRT64 终端里敲：

```bash
gcc --version
```

读者：第一行打出来是 `gcc.exe (Rev3, Built by MSYS2 project) 16.2.0`！咦，怎么跟上一页 Ubuntu 的 `gcc (Ubuntu 13.3.0-...)` 长得不太一样？

作者：正常！Windows 这边带着 `.exe` 后缀，括号里写着 `Built by MSYS2 project` 就说明装对了（Rev 后的数字和版本号会随更新变）。要是回 `command not found`，就回上面的 warning 查查窗口是不是开成别的环境啦。

## VS Code 换用 UCRT64 的终端

读者：那我现在也要去装 WSL 扩展连 VS Code 吗？

作者：不用！走 MSYS2 这条路，代码和 gcc 全都在 Windows 这边，根本不用装 WSL 扩展，也不用连。

作者：唯一缺的一步是：VS Code 默认开出来的终端是 PowerShell，里面找不着咱刚装的 gcc。

读者：为什么 PowerShell 里找不着呀？

作者：因为终端找命令是按一份叫 `PATH` 的目录清单挨个翻的。UCRT64 环境的精髓就是把 gcc 所在的 `/ucrt64/bin` 排到 `PATH` 最前面，PowerShell 可没这么排。所以咱得把 VS Code 的默认终端换成 UCRT64！

读者：听起来有点高级，咋配呀？O.o

作者：VS Code 把每种能开的终端叫一个 `profile`（配置档案）。按 ++ctrl+shift+p++ 打开命令面板，搜 `settings json`，选 **打开用户设置（JSON）**（英文叫 `Preferences: Open User Settings (JSON)`）。

作者：把下面这段配置加进打开的 JSON 里（写法出自 MSYS2 和 VS Code 官方文档）：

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

作者：注意哦，要是你 `settings.json` 里本来就有东西，或者已经有 `terminal.integrated.profiles.windows` 这个键，把 `MSYS2 UCRT` 那一小段并进去就行，别把原有配置全覆盖了！

读者：改完保存啦！怎么让它生效？

作者：点终端面板右上角的 `+` 号新开一个终端，它就变成 UCRT64 啦！如果 VS Code 弹窗问允不允许用 `C:\msys64` 里的终端，点允许就行（官方机制会多问这么一句）。

读者：要是我懒得改 JSON，有临时办法吗？

作者：有，点终端面板右上角 `+` 号旁边的下拉箭头，手动选 `MSYS2 UCRT` 也行。缺点是下次新开终端又会变回 PowerShell，还是改完默认配置最省心！

读者：(在 VS Code 新终端里敲了 `gcc --version`) 耶！还是那行 `gcc.exe` 开头！接通啦！(ﾉ>ω<)ﾉ

## 跟主线对不上的地方

读者：那我看后面主线章节的时候，有哪些地方需要自己脑内换算一下呀？

作者：记好这五条对照表，看书完全不迷路 (=^･ω･^=)

- **程序多一个 `.exe` 后缀**：编译命令完全一样，但 MSYS2 编出来叫 `hello.exe`。书里运行写 `./hello` 的地方，你敲 `./hello.exe`。
- **路径写法不同**：MSYS2 终端里 C 盘写成 `/c/`，比如 Windows 里的 `C:\Users\你的用户名\c-journey` 在终端里是 `/c/Users/你的用户名/c-journey`。书里 `/home/` 和 `~` 的写法，在终端里换成 `/c/Users/...`，在 VS Code“打开文件夹”这类 Windows 对话框里换成 `C:\Users\...`。[第 1 章](../01-first-program/01-start-with-a-program.md)建 `c-journey` 时，直接建在 Windows 用户文件夹里最顺手。
- **报错路径长相不同**：书里是 `/home/...`，你这边可能冒出 `C:/msys64/...` 或 `C:\Users\...`，斜杠方向不用管，认清楚指着哪个文件就行。
- **没 WSL 徽标很正常**：书里说 WSL、Ubuntu、“在 Ubuntu 里”的地方，你全在 UCRT64 终端里干一样的活就行。VS Code 左下角没有 WSL 徽标是正常的，别纠结它！
- **报错措辞可能差几个字**：书里是 Ubuntu 的 gcc 13.3.0，你这边是 MSYS2 的 gcc 16.2.0，提示文字可能略微不同，但程序算出来的数一模一样，认准报错结构别逐字硬对。

## gdb 到第 18 章再装

读者：对了，后面学调试要用啥额外工具吗？

作者：[讲调试的第 18 章](../../04-functions/18-check-one-function.md)会用到 `gdb`，MSYS2 装 gcc 时默认不带它。到时候在 UCRT64 终端敲 `pacman -S mingw-w64-ucrt-x86_64-gdb` 补装就行，今天先记心里，不用动它！

## 延伸阅读

- MSYS2 官网首页（下载安装器、装 gcc 的步骤对着它写的）：https://www.msys2.org/
- MSYS2 的环境说明（UCRT64 是什么、为什么选它，MINGW64 弃用的决定也记在里面）：https://www.msys2.org/docs/environments/
- MSYS2 的更新指南（关掉终端重开再跑一遍的流程出自它）：https://www.msys2.org/docs/updating/
- gcc 的包页面（包名和现行版本对着它写的）：https://packages.msys2.org/packages/mingw-w64-ucrt-x86_64-gcc
- MSYS2 官方的 VS Code 接入说明（settings.json 里的 profile 写法出自它）：https://www.msys2.org/docs/ides-editors/
- VS Code 官方的终端 profile 文档（设默认终端和下拉选 profile 的做法出自它）：https://code.visualstudio.com/docs/terminal/profiles
- MSYS2 的路径说明（C 盘写成 /c/ 的出处）：https://www.msys2.org/docs/filesystem-paths/
- MSYS2 官方的安装说明（安装器的下载、SmartScreen 的应对和系统的门槛出自它）：https://www.msys2.org/docs/installer/

读者：终端里 `gcc.exe (Rev..., Built by MSYS2 project)` 已经稳稳亮出来啦！我现在也能去写第一个程序了对吧？o((>ω< ))o

作者：必须的！装备全部备齐，冲去[第 1 章](../01-first-program/01-start-with-a-program.md)开写吧！(｡･ω･｡)ﾉ♡
