---
title: "在 WSL2 里装好工具链"
description: "在 Windows 上装 WSL2、Ubuntu 和 gcc，把写代码要用的环境备齐。"
order: 0
tags: [toolchain]
difficulty: beginner
platform: host
---

# 在 WSL2 里装好工具链

这一页写给用 Windows 的读者。你手上得有 Windows 10 的 2004 版或更新的版本、Windows 11，你还得能打开管理员 PowerShell。你跟着走完这一页，就有了一个 Ubuntu 窗口、一个能用的 gcc，还有能打开 Linux 文件夹的 VS Code。

## 装 WSL

你在开始菜单里搜 PowerShell，选中右键菜单里的“以管理员身份运行”。你把下面这行命令敲进窗口，按回车就行了。

```bash
wsl --install -d Ubuntu-24.04
```

`-d` 后面写的是要装哪个发行版。我们装 24.04 这个长期支持版，书里的截图和报错都对得上它，仓库的自动检查也跑在同一个版本上。它下载的是 Linux 内核和一个 Ubuntu，装完会要求你重启电脑。重启以后 Ubuntu 的窗口会自己打开，你按提示设一个用户名和密码。你输入密码的时候，屏幕上是不显示字符的，这是正常的现象。你输完按回车就行了。

## 装编译器

Ubuntu 窗口里你输入下面两行命令。第一行是更新软件列表用的，第二行装的是 gcc 和 make。

```bash
sudo apt update
sudo apt install -y build-essential
```

装完你敲 `gcc --version`，终端就打出它的版本号了。第一行的开头是 gcc，就说明装上了。版本号跟你以后看到的可能不一样，能打出来就算成功了。

## 装 VS Code

你到 code.visualstudio.com 下载 Windows 版，装的时候按默认选项来。打开以后你在扩展面板里搜 WSL，装微软发布的 WSL 扩展，它会让你从 VS Code 里连上 Ubuntu。

连上的用法在[下一章](../01-first-program/01-start-with-a-program.md)里，这里你不用管。

## 装不上的时候

如果它提示你需要开启虚拟化，你得进 BIOS 把它打开。Intel 平台的选项叫 VT-x，AMD 平台的选项叫 SVM。不同主板的位置不一样，你需要翻一下自己电脑的说明书。

你的系统要是开在 S 模式，或者电脑是公司发的，装不了 WSL 的话，你就走 MSYS2 的路。它的步骤写在[其他环境入口](msys2.md)里。

这几步按微软官方的安装说明写，你机器上的界面可能跟文字略有出入。哪一步跟你看到的不一样，你把它记下来。

书里的输出是我在另一台 Linux 机器上跑出来的，编译器用的是 gcc 16.2.1。你按这一页装的是 Ubuntu 24.04 自带的 gcc 13，两边算出来的数一样，编译器提示的文字和行号可能差几个字。你看到的不必和我一字不差。
