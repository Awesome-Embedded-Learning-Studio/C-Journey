# 示例代码

这里的目录和正文一一对应，您在正文 `documents/01-first-program/01-start-with-a-program.md` 里看到的示例，就放在同名的 `examples/01-first-program/01-start-with-a-program/` 目录里，其余各章照着同样的办法对应。

每个章目录装的是那一章正文用到的全部文件，源代码的 `.c` 文件、声明用的 `.h` 文件都在里头。带 Makefile 的章也不少，第 33、37、38 章都有各自的 Makefile。练习答案的源文件以 `ex` 开头，您一看到 `ex` 前缀，就知道它对应的是章末的哪道练习。正文里故意写错的演示只留在正文里，不进这里的目录，免得您把错的当成能跑的。不过答案在折叠块里挂链接的对照版本（比如故意差一次的 `ex1_wrong.c`）是另一回事，它们算答案的同伴文件，也在您的目录里。

一条命令就能把全部的示例编完，命令的原文在下面。眼下的 `examples/` 里都是单文件示例，脚本做的只有编译，运行留给您自己动手（以后要有 CMake 工程了，它把配置、构建、跑测试全包了），编译的产物放在 `/tmp`，您的源码目录保持干净。

```bash
python3 scripts/build_examples.py
```

带 Makefile 的目录用 make 编，您在仓库根就能敲，`-C` 帮您把目录定好。

```bash
make -C examples/07-files-modules/33-makefile
```

编完了想清理产物，您敲的还是同一条 make，末尾补一个 `clean` 就收工了。

```bash
make -C examples/07-files-modules/33-makefile clean
```

第 31、32 章的目录没有 Makefile，每个源文件都得您亲手各编各的，`-c` 的意思是只编译、不链接。

```bash
cd examples/07-files-modules/31-multiple-files
gcc -std=c17 -Wall -Wextra -c main.c
gcc -std=c17 -Wall -Wextra -c stats.c
gcc -std=c17 -Wall -Wextra -c scores_before.c
```

第 32 章的 `main.c` 和 `stats.c` 您也照同样的办法各编一遍，链接成可执行文件的命令写在那一章的正文里。

第 34 到 38 章是同一个 `list` 库的五个阶段，每一章都各存了一份，您可以从任意一章的目录起步。第 34 章的库文件只有 `list.h`，往后的章把实现、测试和静态库一样一样补上。`34-interface/`、`35-ownership/`、`36-tests/`、`37-static-library/` 里的 `list.h`、`list.c`、`test_list.c`（有的章只有其中几样）和 `38-deliver/` 里的逐字相同，`Makefile` 倒是各章不一样。`38-deliver/` 是交出去的一份，还带着自己的 `README.md` 和示例 `example.c`，在里面跑 `make test` 的话，印出来的结果是“21 项检查都过了。”`38-deliver-ex/` 是结课任务的答案，库上多了一个 `list_insert`，跑 `make test` 的话，印出来的结果是“29 项检查都过了。”
