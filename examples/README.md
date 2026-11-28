# 示例代码

目录和 `documents/` 一一对齐:正文 `documents/01-first-program/01-start-with-a-program.md` 的示例,就放在 `examples/01-first-program/01-start-with-a-program/` 里。

每个目录装的是那一章正文用到的全部文件:C 源文件、头文件,个别章还有 Makefile。正文里的 `gcc` 命令都在这一章的目录里敲。

```bash
cd examples/01-first-program/01-start-with-a-program
gcc -std=c17 -Wall -Wextra hello.c -o hello
./hello
```

全部示例可以一次编完,这个脚本只编译、不运行,编译产物放在 `/tmp`:

```bash
python3 scripts/build_examples.py
```

第 34 到 38 章是同一个 list 库的五个阶段,每章各存一份,你可以从任意一章的目录起步。
