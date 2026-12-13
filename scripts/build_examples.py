#!/usr/bin/env python3
"""编译 examples/ 下的全部示例,保证文章里引用的每个示例都能编过。

两类示例:
  - CMake 工程(examples/ 下任意深度的 CMakeLists.txt):配置、构建、跑 ctest。
  - 单文件 .c(不属于任何 CMake 工程的):用 cc 编译成目标文件,不链接、不运行。

构建产物统一放在 CJ_BUILD_ROOT(默认 /tmp/cj-build-examples),不落进仓库。
编译器用环境变量 CC 指定,默认 cc;C 标准用 CJ_CSTD 指定,默认 c17。
退出码:0 全过;1 有失败;2 缺 cmake 或 cc。
"""

import os
import pathlib
import shutil
import subprocess
import sys

REPO = pathlib.Path(__file__).resolve().parent.parent
EXAMPLES = REPO / "examples"
BUILD_ROOT = pathlib.Path(os.environ.get("CJ_BUILD_ROOT", "/tmp/cj-build-examples"))
CC = os.environ.get("CC", "cc")
CSTD = os.environ.get("CSTD", "c17")
WARN_FLAGS = ["-Wall", "-Wextra", f"-std={CSTD}"]

CMAKE = shutil.which("cmake")
CTEST = shutil.which("ctest")
GEN = "Ninja" if shutil.which("ninja") else "Unix Makefiles"


def run(cmd, cwd=None):
    """跑一条命令,输出透传;返回退出码。"""
    return subprocess.run(cmd, cwd=cwd).returncode


def cmake_projects():
    return sorted(p.parent for p in EXAMPLES.rglob("CMakeLists.txt")) if EXAMPLES.exists() else []


def loose_sources(projects):
    """不属于任何 CMake 工程目录的 .c 文件。"""
    if not EXAMPLES.exists():
        return []
    return sorted(
        p for p in EXAMPLES.rglob("*.c")
        if not any(project in p.parents for project in projects)
    )


def build_cmake(project):
    rel = project.relative_to(REPO)
    bdir = BUILD_ROOT / rel
    print(f"\n=== CMake {rel} ===")
    rc = run(["cmake", "-S", str(project), "-B", str(bdir), "-G", GEN,
              f"-DCMAKE_C_FLAGS={' '.join(WARN_FLAGS)}",
              "-DCMAKE_EXPORT_COMPILE_COMMANDS=ON"])
    if rc:
        return False
    rc = run(["cmake", "--build", str(bdir)])
    if rc:
        return False
    if CTEST:
        rc = run(["ctest", "--test-dir", str(bdir), "--output-on-failure"])
        if rc:
            return False
    return True


def compile_loose(src):
    rel = src.relative_to(REPO)
    out = BUILD_ROOT / rel.with_suffix(".o")
    out.parent.mkdir(parents=True, exist_ok=True)
    rc = run([CC, *WARN_FLAGS, "-c", str(src), "-o", str(out)])
    return rc == 0


def main():
    if BUILD_ROOT.exists():
        shutil.rmtree(BUILD_ROOT)

    projects = cmake_projects()
    if projects and not CMAKE:
        print("未找到 cmake", file=sys.stderr)
        sys.exit(2)
    if not shutil.which(CC):
        print(f"未找到编译器 {CC}", file=sys.stderr)
        sys.exit(2)

    failed = []
    for project in projects:
        if not build_cmake(project):
            failed.append(str(project.relative_to(REPO)))

    sources = loose_sources(projects)
    if sources:
        print(f"\n=== 单文件 {len(sources)} 个 ===")
    for src in sources:
        ok = compile_loose(src)
        print(f"[{'OK' if ok else 'FAIL'}] {src.relative_to(REPO)}")
        if not ok:
            failed.append(str(src.relative_to(REPO)))

    print(f"\nCMake 工程 {len(projects)} 个,单文件 {len(sources)} 个。")
    if failed:
        print("失败:", ", ".join(failed), file=sys.stderr)
        sys.exit(1)


if __name__ == "__main__":
    main()
