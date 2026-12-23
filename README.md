<img src="doc/logo.svg" alt="SPY logo: a hat and glasses reading an open book, in a green disc" width="8%" align="left"/>

# SPY - C++ Information Broker

[![Integration](https://github.com/jfalcou/spy/actions/workflows/integration.yml/badge.svg)](https://github.com/jfalcou/spy/actions/workflows/integration.yml)
[![Coverage](https://img.shields.io/endpoint?url=https://jfalcou.github.io/spy/coverage/badge.json&style=plastic&cacheSeconds=1800)](https://jfalcou.github.io/spy/coverage/)
[![CI](https://github.com/jfalcou/spy/actions/workflows/ci.yml/badge.svg?event=schedule)](https://github.com/jfalcou/spy/actions/workflows/ci.yml?query=event%3Aschedule)

[![Release](https://img.shields.io/github/v/release/jfalcou/spy?style=plastic&label=release)](https://github.com/jfalcou/spy/releases/latest)
[![License](https://img.shields.io/badge/license-BSL-green?style=plastic)](./LICENSE.md)
[![DOI](https://img.shields.io/badge/DOI-10.5281%2Fzenodo.16492079-blue?style=plastic)](https://doi.org/10.5281/zenodo.16492079)
[![Discord](https://img.shields.io/discord/692734675726237696?style=plastic)](https://discord.gg/8A4Q4HkhcW)

<br clear="left"/>

**SPY** is a C++20 library that detects the target platform and the toolchain of a build, from the operating system to
the SIMD instruction set. Each property is a `constexpr` object, which can be tested with
`if constexpr` instead of the predefined macros of each compiler.

## Features

- **Header-only**: the header `<spy/spy.hpp>` contains the whole library, and the CMake target `spy::spy`
  sets its include path and its C++ standard.
- **Version**: `spy::version` gives the major and minor version numbers, and `spy::codename` the release name.

Each property takes one of these values:

| Property | Detected values |
|---|---|
| Compilers | g++, clang, MSVC, Clang-CL, MinGW, Intel ICC and ICPX, NVCC, NVIDIA HPC SDK, Emscripten |
| Architectures | x86, AMD64, ARM and AArch64, PowerPC, RISC-V, WebAssembly |
| SIMD | SSE to SSE4.2, AVX, AVX2, AVX-512, NEON, ASIMD, SVE, SVE2, VMX, VSX, RVV, SIMD128 |
| C standard libraries | GNU libc, uClibc, CloudABI, VMS, z/OS |
| C++ standard libraries | libstdc++, libc++ |
| Operating systems | Windows, Linux, macOS, Android, iOS, BSD, Cygwin, UNIX |
| Accelerators | CUDA, HIP, SYCL |

## Example

The program prints the properties of its build:

```cpp
#include <iostream>
#include <spy/spy.hpp>

int main()
{
  std::cout << "Operating system: " << spy::operating_system << '\n';
  std::cout << "Architecture: " << spy::architecture << '\n';
  std::cout << "SIMD instruction set: " << spy::simd_instruction_set << '\n';
  std::cout << "Compiler: " << spy::compiler << '\n';
  std::cout << "C standard library: " << spy::libc << '\n';
  std::cout << "C++ standard library: " << spy::stdlib << '\n';
}
```

Run this program on [Compiler Explorer](https://godbolt.org/z/vd8ezeoY8).

## Installation

With [CPM.cmake](https://github.com/cpm-cmake/CPM.cmake):

```cmake
CPMAddPackage(NAME spy GITHUB_REPOSITORY jfalcou/spy GIT_TAG v4.0.0)
add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE spy::spy)
```

**SPY** can also be fetched by [FetchContent](https://jfalcou.github.io/spy/setup.html#setup-fetchcontent), installed by
[vcpkg](https://jfalcou.github.io/spy/setup.html#setup-vcpkg), [cloned with Git](https://jfalcou.github.io/spy/setup.html#setup-git-clone), or downloaded as a
[single header](https://jfalcou.github.io/spy/setup.html#setup-standalone).

## Supported Compilers

**SPY** compiles as C++20 with one of these compilers:

| Compiler | Minimum version |
|---|---|
| GCC | 11 |
| Clang | 13 |
| Apple Clang | macOS 15 default |
| MSVC | Visual Studio 2019 16.11 |
| clang-cl | Visual Studio 2022 |
| Intel ICPX | 2021.4 |

## Documentation

The **SPY** documentation is online at [https://jfalcou.github.io/spy](https://jfalcou.github.io/spy).

## Talk

**SPY** was presented in a lightning talk at CppCon 2019:
- [Slides](https://docs.google.com/presentation/d/1nSBhU4pr5EWznni0MYsyDkMCr3O3q2XS-KQdz2_BRRI/edit?usp=sharing)
- [Video](https://www.youtube.com/watch?v=t406o2EhG-A)

## Building and Testing

```bash
cmake -S . -B build -G Ninja
cmake --build build --target spy-test
ctest --test-dir build
```

`cmake --list-presets` lists the presets in `CMakePresets.json`, one per compiler and configuration.

| Option | Default | Effect |
|---|---|---|
| `SPY_BUILD_TEST` | `ON` in the top-level project, `OFF` in a subproject | builds the tests |
| `SPY_BUILD_DOCUMENTATION` | `OFF` | adds the target `spy-doxygen` |
| `SPY_ENABLE_SANITIZERS` | `OFF` | builds the tests with ASan and UBSan |
| `SPY_ENABLE_COVERAGE` | `OFF` | adds the target `spy-coverage-report` |
| `SPY_COMPILE_COST` | `OFF` | measures the peak memory and the CPU time that each test takes to compile |
| `SPY_EXTERNAL_DEPENDENCIES` | `OFF` | uses the installed dependencies, and **COPACABANA** from `COPACABANA_SOURCE_DIR`, without fetching them |

## Contributing

Bug reports and feature requests are filed as [issues](https://github.com/jfalcou/spy/issues), and changes are submitted as pull
requests.
A pull request follows the [contribution guide](CONTRIBUTING.md).

The project's [pre-commit](https://pre-commit.com/) hooks format the code before each commit, once
`cmake --build build --target spy-setup-hooks` installs them.

Every participant follows the [code of conduct](CODE_OF_CONDUCT.md).

## License

**SPY** is distributed under the [Boost Software License, Version 1.0](https://opensource.org/licenses/BSL-1.0):

```text
Boost Software License - Version 1.0 - August 17th, 2003

Copyright : SPY Project Contributors

Permission is hereby granted, free of charge, to any person or organization obtaining a copy of the
software and accompanying documentation covered by this license (the "Software") to use, reproduce,
display, distribute, execute, and transmit the Software, and to prepare derivative works of the
Software, and to permit third-parties to whom the Software is furnished to do so, all subject to the
following:

The copyright notices in the Software and this entire statement, including the above license grant,
this restriction and the following disclaimer, must be included in all copies of the Software, in
whole or in part, and all derivative works of the Software, unless such copies or derivative works
are solely in the form of machine-executable object code generated by a source language processor.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT
NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE, TITLE AND
NON-INFRINGEMENT. IN NO EVENT SHALL THE COPYRIGHT HOLDERS OR ANYONE DISTRIBUTING THE SOFTWARE
BE LIABLE FOR ANY DAMAGES OR OTHER LIABILITY, WHETHER IN CONTRACT, TORT OR OTHERWISE, ARISING
FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
```
