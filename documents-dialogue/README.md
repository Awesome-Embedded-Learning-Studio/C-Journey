# C-Journey 对话式教学重构工作区

本目录（`documents-dialogue/`）用于存放 **C-Journey 对话式教学版本** 的全部文档，与原教程目录 `documents/` 保持平级完全隔离，**不修改原文档**，暂不改动 `site/` 站点配置。

## 目录结构

目录划分与原 `documents/` 一一对应，便于对照重构与后续按需接入站点：

```text
documents-dialogue/
├── README.md               # 本说明与重构进度清单
├── index.md                # 对话式教学版总览与目录入口
├── setup/                  # 准备（环境搭建）
├── 01-first-program/       # 单元一：走进第一个程序（01-04）
├── 02-data/                # 单元二：用数据表达问题（05-09）
├── 03-control/             # 单元三：让程序作出选择并重复工作（10-14）
├── 04-functions/           # 单元四：用函数组织处理过程（15-19）
├── 05-arrays-text/         # 单元五：处理一组数据和文字（20-23）
├── 06-pointers/            # 单元六：理解地址、对象与动态内存（24-28）
├── 07-files-modules/       # 单元七：保存数据并组织多个源文件（29-33）
└── 08-library/             # 单元八：把程序中的能力整理成库（34-38）
```

## 风格参考与约定（待示范定稿）

> 待用户提供首篇/片段示范后，在此固化角色设定、对话排版格式、代码块与练习呈现规范。

- **角色设定**：待定
- **对话格式**：待定
- **技术与示例基准**：沿用仓库 `examples/` 与原文档技术内容

## 重构进度清单

### 准备（setup）

- [ ] `setup/wsl2.md`（原：[documents/setup/wsl2.md](../documents/setup/wsl2.md)）
- [ ] `setup/msys2.md`（原：[documents/setup/msys2.md](../documents/setup/msys2.md)）

### 单元一：走进第一个程序

- [ ] `01-first-program/01-start-with-a-program.md` — 从一个能跑的程序开始
- [ ] `01-first-program/02-edit-and-run-again.md` — 改一行，再运行一次
- [ ] `01-first-program/03-read-the-error.md` — 出错的时候从哪里读起
- [ ] `01-first-program/04-what-gcc-does.md` — 编译器替您做了哪些事

### 单元二：用数据表达问题

- [ ] `02-data/05-variables.md` — 变量是一个有名字的格子
- [ ] `02-data/06-types.md` — 类型决定这个格子装什么
- [ ] `02-data/07-expressions.md` — 表达式与运算顺序
- [ ] `02-data/08-scanf.md` — 把数据读进来
- [ ] `02-data/09-check-input.md` — 输入不对就停下

### 单元三：让程序作出选择并重复工作

- [ ] `03-control/10-if-else.md` — 让程序分岔
- [ ] `03-control/11-conditions.md` — 条件里的常见写法
- [ ] `03-control/12-while.md` — 重复做同一件事
- [ ] `03-control/13-for.md` — 计数循环
- [ ] `03-control/14-loop-bounds.md` — 循环的边界

### 单元四：用函数组织处理过程

- [ ] `04-functions/15-why-functions.md` — 为什么要写函数
- [ ] `04-functions/16-parameters.md` — 参数与返回值
- [ ] `04-functions/17-scope.md` — 变量的作用范围
- [ ] `04-functions/18-check-one-function.md` — 一次只检查一个函数
- [ ] `04-functions/19-refactor.md` — 把已有程序改成函数版

### 单元五：处理一组数据和文字

- [ ] `05-arrays-text/20-arrays.md` — 一组同类型的值
- [ ] `05-arrays-text/21-out-of-bounds.md` — 下标越界
- [ ] `05-arrays-text/22-strings.md` — 字符串是字符数组
- [ ] `05-arrays-text/23-structs.md` — 一条记录几个字段

### 单元六：理解地址、对象与动态内存

- [ ] `06-pointers/24-addresses.md` — 地址是什么
- [ ] `06-pointers/25-pointer-and-array.md` — 指针指向数组
- [ ] `06-pointers/26-pointer-parameters.md` — 指针做参数
- [ ] `06-pointers/27-malloc.md` — 需要多少就申请多少
- [ ] `06-pointers/28-memory-bugs.md` — 内存用错的样子

### 单元七：保存数据并组织多个源文件

- [ ] `07-files-modules/29-files-write.md` — 把数据写进文件
- [ ] `07-files-modules/30-files-read.md` — 读文件时要检查什么
- [ ] `07-files-modules/31-multiple-files.md` — 把程序分成多个源文件
- [ ] `07-files-modules/32-headers.md` — 头文件里放什么
- [ ] `07-files-modules/33-makefile.md` — 一次编译多个文件

### 单元八：把程序中的能力整理成库

- [ ] `08-library/34-interface.md` — 这个库对外承诺什么
- [ ] `08-library/35-ownership.md` — 谁负责释放
- [ ] `08-library/36-tests.md` — 给数据结构写测试
- [ ] `08-library/37-static-library.md` — 让另一个程序用它
- [ ] `08-library/38-deliver.md` — 交出一个能用的小库
