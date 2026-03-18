# Pi Calculator

This project is a high-performance Pi calculation tool implemented in C++ and GMP (GNU Multiple Precision Arithmetic Library). By utilizing the **Chudnovsky algorithm** alongside the **Binary Splitting** technique, this program is designed to calculate $\pi$ to any specified number of decimal places at extremely high speeds.

## Features
- **Extreme Speed**: Computes $\pi$ via the most efficient Chudnovsky series available in mathematical formulations.
- **Big Number Optimization**: Uses Binary Splitting to reduce the time complexity of the algorithm to approach $O(N \log^3 N)$.
- **Dynamic Precision**: Easily specify the number of decimal places you want to calculate via command-line arguments.
- **Time Profiling**: Features built-in execution timing utilizing the `std::chrono` library to output calculation duration in high-precision seconds.

## System & Dependencies
- **C++ Compiler**: A compiler supporting C++ 17 or higher (e.g., `g++`).
- **Build Tool**: `CMake` (version 3.10 minimum).
- **GMP Library**: Ensure the GNU Multiple Precision library is installed and linked.
  - Windows users with MSYS2/MinGW: `pacman -S mingw-w64-x86_64-gmp`
  - Ubuntu/Debian users: `sudo apt-get install libgmp-dev`

## Build Instructions

This project uses CMake to generate the build files. For a Windows user utilizing `g++` (MinGW Makefiles):

```bash
# 1. Generate MinGW build files inside the `build` directory
cmake -B build -G "MinGW Makefiles"

# 2. Compile the project
cmake --build build
```

## Running the Application

Once built, an executable named `pi_calc.exe` will be generated inside your `build` output directory. You can run it directly and pass the number of decimal places as an argument.

```bash
# Default execution (calculates to 1000 decimal places)
.\build\pi_calc.exe

# Execute with arguments (e.g., calculates to 5000 decimal places)
.\build\pi_calc.exe 5000
```

## Advanced Algorithm Documentation

If you're interested in the underlying code implementation, please check out `docs/algorithm.md` for detailed technical explanations (available in Chinese) regarding the Chudnovsky formula and the logic behind the Binary Splitting tree structure.
