<img src="https://raw.githubusercontent.com/jfalcou/spy/refs/heads/main/doc/logo.svg" alt="SPY logo: a hat and glasses reading an open book, in a green disc" data-canonical-src="https://jfalcou.github.io/spy/doc/logo.svg" width="8%" align="left"/>

# SPY: C++ Information Broker

[![Release](https://img.shields.io/github/v/release/jfalcou/spy?style=plastic&label=release)](https://github.com/jfalcou/spy/releases/latest)
[![License](https://img.shields.io/badge/license-BSL-green?style=plastic)](./LICENSE.md)
[![DOI](https://img.shields.io/badge/DOI-10.5281%2Fzenodo.16492079-blue?style=plastic)](https://doi.org/10.5281/zenodo.16492079)
[![Discord](https://img.shields.io/discord/692734675726237696?style=plastic)](https://discord.gg/8A4Q4HkhcW)
[![Integration](https://github.com/jfalcou/spy/actions/workflows/integration.yml/badge.svg)](https://github.com/jfalcou/spy/actions/workflows/integration.yml)
[![Coverage](https://img.shields.io/endpoint?url=https://jfalcou.github.io/spy/coverage/badge.json&style=plastic&cacheSeconds=1800)](https://jfalcou.github.io/spy/coverage/)
[![CI](https://github.com/jfalcou/spy/actions/workflows/ci.yml/badge.svg?event=schedule)](https://github.com/jfalcou/spy/actions/workflows/ci.yml?query=event%3Aschedule)

<br clear="left"/>

## Purpose

**SPY** is a C++20 library that detects the operating system, the architecture, the compiler, the standard libraries, and the SIMD instruction set of a build. Each property is a `constexpr` object, which can be tested with `if constexpr` instead of the predefined macros of each compiler.

## Quick Start

```cpp
#include <spy/spy.hpp>
#include <iostream>

int main()
{
  // Compiler
  if constexpr( spy::compiler == spy::clang_ )
  {
    std::cout << "Compiled with clang " << spy::compiler.version << "\n";
  }

  // Architecture
  if constexpr( spy::architecture == spy::amd64_ )
  {
    std::cout << "Compiled for x86-64\n";
  }

  // SIMD instruction set, AVX2 or a higher one
  if constexpr( spy::simd_instruction_set >= spy::avx2_ )
  {
    std::cout << "Compiled with AVX2 or a higher set\n";
  }
}
```

## Supported Features

| Category | Detected values |
| --- | --- |
| **Compilers** | g++, clang, MSVC, Clang-CL, MinGW, Intel ICC and ICPX, NVCC, NVIDIA HPC SDK, Emscripten |
| **Architectures** | x86, AMD64, ARM and AArch64, PowerPC, RISC-V, WebAssembly |
| **SIMD** | SSE to SSE4.2, AVX, AVX2, AVX-512, NEON, ASIMD, SVE, SVE2, VMX, VSX, RVV, SIMD128 |
| **C standard libraries** | GNU libc, uClibc, CloudABI, VMS, z/OS |
| **C++ standard libraries** | libstdc++, libc++ |
| **Operating systems** | Windows, Linux, macOS, Android, iOS, BSD, Cygwin, UNIX |
| **Accelerators** | CUDA, HIP, SYCL |

## Integration

### Standalone header

The `standalone` branch contains the whole library as a single header. Download it into `include/spy`, where `include` is in the include path of the project:

```bash
wget -P include/spy https://raw.githubusercontent.com/jfalcou/spy/refs/heads/standalone/spy.hpp
```

### CMake FetchContent

```cmake
include(FetchContent)
FetchContent_Declare(
  spy
  GIT_REPOSITORY https://github.com/jfalcou/spy.git
  GIT_TAG        v3.0.0
)
set(SPY_BUILD_TEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(spy)

target_link_libraries(your_target PRIVATE spy::spy)
```

### CPM

```cmake
CPMAddPackage(
  NAME spy
  GITHUB_REPOSITORY jfalcou/spy
  GIT_TAG v3.0.0
  OPTIONS "SPY_BUILD_TEST OFF"
)

target_link_libraries(your_target PRIVATE spy::spy)
```

## Documentation

The API is described in the [reference documentation](https://jfalcou.github.io/spy).

## Talk

**SPY** was presented in a lightning talk at CppCon 2019:
- [Slides](https://docs.google.com/presentation/d/1nSBhU4pr5EWznni0MYsyDkMCr3O3q2XS-KQdz2_BRRI/edit?usp=sharing)
- [Video](https://www.youtube.com/watch?v=t406o2EhG-A)

## License

**SPY** is licensed under the [Boost Software License 1.0](LICENSE.md).
