---
title: "装不上 WSL 时用 MSYS2"
description: "Windows 上装不了 WSL 的读者，用 MSYS2 的 UCRT64 环境写 C。"
order: 1
tags: [toolchain]
difficulty: beginner
platform: host
---

# 装不上 WSL 时用 MSYS2

这一页给装不上 WSL2 的读者用。电脑开了 S 模式，或者你的 BIOS 不让改虚拟化，或者机器是公司统一管的，你都会在装 WSL 那一步卡住。MSYS2 是装在 Windows 上的，你不用开虚拟化，你一样能编出 C 程序。

## 装 MSYS2

你到 msys2.org 下载安装包，装的时候按默认路径来，它的默认路径是 C:\msys64。装完你在开始菜单里找到“MSYS2 UCRT64”，你把它打开。你看到的是一个跟 Ubuntu 不太一样的终端，敲的命令还是 bash 那一套。

## 装编译器

在 UCRT64 窗口里你输入：

```bash
pacman -Syu
```

它更新完会提示你关掉窗口，你关掉以后从开始菜单重新打开“MSYS2 UCRT64”。你把下面这行命令敲进去。

```bash
pacman -S --needed base-devel mingw-w64-ucrt-x86_64-gcc
```

装完你敲 `gcc --version`，终端打出版本号就说明装好了。

## 用 VS Code 打开

你装好 VS Code，你在扩展面板里装上 C/C++ 扩展。你把写代码的文件夹放在 C:\Users\你的用户名\ 下面，你再用 VS Code 把它打开。VS Code 的终端默认是 PowerShell，你在终端面板的加号旁边选 UCRT64，编出来的程序才找得到 gcc。

这一页的步骤按 MSYS2 官方文档写，我没能在你的机器上重装一遍。哪一步跟你看到的不一样，你把它记下来。
