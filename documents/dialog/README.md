# C-Journey 对话式教学重构工作区

本目录（`documents/dialog/`）用于存放 **C-Journey 对话式教学版本** 的全部文档，与原教程各单元目录保持隔离，**不修改原文档**，暂不改动 `site/` 站点配置。

## 目录结构

目录划分与原 `documents/` 各单元一一对应，便于对照重构与后续按需接入站点：

```text
documents/dialog/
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

## 风格参考与约定（已定稿）

- **角色设定**：双人对话，统一使用 `读者：` 和 `作者：` 作为发言前缀。读者是热情、好奇、偶尔装傻活跃气氛的零基础萌新；作者是靠谱、爱接梗、善用生活比喻的开源前辈。
- **语气与表现形式**：
  - **风格基调**：二次元 + 活泼 + 可爱 + 颜文字 + 整活 + 一点梗，搭配括号动作描写（如 `(乖乖坐好，呈听讲姿态)`），**严禁使用任何 emoji**。
  - **真人聊天感**：每次发言尽可能少、简洁、准确，把长段说明拆成自然的一来一回，像真人在聊天。
  - **长短句与口语化**：句子长短要有明显变化，多用口语化表达，允许轻微的自然不完美，保留原意不丢技术准确度。**文字可以活泼，但绝不能造成阅读障碍**（不用生僻怪梗、不乱造词，术语准确，前后比喻要呼应）。
  - **去 AI 书面腔**：删掉“首先、其次、最后、值得注意的是、综上所述”这类词；少用排比；**严禁使用任何破折号**（包括中文双破折号与英文长短破折号）。
- **人设与对话连贯性**：
  - **读者不超纲**：零基础读者不提前懂未讲过的命令或术语，首次出现的命令（如 `ls`、`cp`、`-o` 等）由读者发问或作者顺手科普含义。
  - **对话不断档**：不让 `::: warning` 等提示卡片代替 `作者：` 接话，每次提问都由角色亲自回应；注意说话对象不串台。
- **技术与教学结构**：
  - 完整保留原文档的 frontmatter、知识点、代码示例、终端卡片、报错排查与章末练习折叠块，确保技术准确无遗漏。
  - 尚未重构的跨章链接先指到 `documents/` 原版对应章节，待对应对话版章节完成后再切回 `documents/dialog/` 内部链接，保证全站链接校验持续通过。

## 重构进度清单

### 准备（setup）

- [x] [setup/wsl2.md](setup/wsl2.md)：把工具装好（WSL2）
- [x] [setup/msys2.md](setup/msys2.md)：装不上 WSL 就用 MSYS2

### 单元一：走进第一个程序

- [x] [01-first-program/01-start-with-a-program.md](01-first-program/01-start-with-a-program.md)：从一个能跑的程序开始
- [x] [01-first-program/02-edit-and-run-again.md](01-first-program/02-edit-and-run-again.md)：改一行，再运行一次
- [x] [01-first-program/03-read-the-error.md](01-first-program/03-read-the-error.md)：出错的时候从哪里读起
- [x] [01-first-program/04-what-gcc-does.md](01-first-program/04-what-gcc-does.md)：编译器替您做了哪些事

### 单元二：用数据表达问题

- [ ] `02-data/05-variables.md`：变量是一个有名字的格子
- [ ] `02-data/06-types.md`：类型决定这个格子装什么
- [ ] `02-data/07-expressions.md`：表达式与运算顺序
- [ ] `02-data/08-scanf.md`：把数据读进来
- [ ] `02-data/09-check-input.md`：输入不对就停下

### 单元三：让程序作出选择并重复工作

- [ ] `03-control/10-if-else.md`：让程序分岔
- [ ] `03-control/11-conditions.md`：条件里的常见写法
- [ ] `03-control/12-while.md`：重复做同一件事
- [ ] `03-control/13-for.md`：计数循环
- [ ] `03-control/14-loop-bounds.md`：循环的边界

### 单元四：用函数组织处理过程

- [ ] `04-functions/15-why-functions.md`：为什么要写函数
- [ ] `04-functions/16-parameters.md`：参数与返回值
- [ ] `04-functions/17-scope.md`：变量的作用范围
- [ ] `04-functions/18-check-one-function.md`：一次只检查一个函数
- [ ] `04-functions/19-refactor.md`：把已有程序改成函数版

### 单元五：处理一组数据和文字

- [ ] `05-arrays-text/20-arrays.md`：一组同类型的值
- [ ] `05-arrays-text/21-out-of-bounds.md`：下标越界
- [ ] `05-arrays-text/22-strings.md`：字符串是字符数组
- [ ] `05-arrays-text/23-structs.md`：一条记录几个字段

### 单元六：理解地址、对象与动态内存

- [ ] `06-pointers/24-addresses.md`：地址是什么
- [ ] `06-pointers/25-pointer-and-array.md`：指针指向数组
- [ ] `06-pointers/26-pointer-parameters.md`：指针做参数
- [ ] `06-pointers/27-malloc.md`：需要多少就申请多少
- [ ] `06-pointers/28-memory-bugs.md`：内存用错的样子

### 单元七：保存数据并组织多个源文件

- [ ] `07-files-modules/29-files-write.md`：把数据写进文件
- [ ] `07-files-modules/30-files-read.md`：读文件时要检查什么
- [ ] `07-files-modules/31-multiple-files.md`：把程序分成多个源文件
- [ ] `07-files-modules/32-headers.md`：头文件里放什么
- [ ] `07-files-modules/33-makefile.md`：一次编译多个文件

### 单元八：把程序中的能力整理成库

- [ ] `08-library/34-interface.md`：这个库对外承诺什么
- [ ] `08-library/35-ownership.md`：谁负责释放
- [ ] `08-library/36-tests.md`：给数据结构写测试
- [ ] `08-library/37-static-library.md`：让另一个程序用它
- [ ] `08-library/38-deliver.md`：交出一个能用的小库
