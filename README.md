# Pi Calculator (圆周率计算器)

本项目是一个基于 C++ 和 GMP（GNU 多精度算术库）实现的高性能圆周率计算工具。利用 **Chudnovsky 算法** 和 **二分分裂法 (Binary Splitting)**，程序可以在极短的时间里计算出任意指定位数的圆周率。

## 功能特性
- **极限极速**：通过数学界最高效的 Chudnovsky 级数计算 $\pi$。
- **大数运算优化**：采用二分分裂法将时间复杂度降至逼近 $O(N \log^3 N)$。
- **动态精度**：通过命令行参数轻松指定您想计算到十进制后多少位。
- **时间度量**：集成 `std::chrono`，自动输出统计划毫秒级的高精度耗时时长。

## 系统与依赖环境
- **C++ 编译器**：支持 C++ 17 及以上标准 (如 `g++`)
- **构建工具**：`CMake` (最低版本 3.10)
- **GMP 高精度库**：请确保已经安装 GMP。
  - Windows 环境如果使用 MSYS2/MinGW，执行：`pacman -S mingw-w64-x86_64-gmp`
  - Ubuntu/Debian 环境执行：`sudo apt-get install libgmp-dev`

## 构建说明

本项目使用 CMake 生成构建文件。对于 Windows下 `g++` (MinGW) 用户：

```bash
# 1. 生成 MinGW 构建文件进入 build 文件夹
cmake -B build -G "MinGW Makefiles"

# 2. 编译项目
cmake --build build
```

## 运行说明

构建完成后，程序将在 `build` 目录下生成名为 `pi_calc.exe` 的可执行程序。您可以直接运行并传递计算所需的位数。

```bash
# 默认执行，计算到小数点后 1000 位
.\build\pi_calc.exe

# 传入参数指定计算位数为 5000 位
.\build\pi_calc.exe 5000
```

## 进阶算法指南

如果您对本项目底层的代码实现和原理感兴趣，请参阅 `docs/algorithm.md` 获取关于 Chudnovsky 公式及二叉分裂逻辑的详细技术说明。
