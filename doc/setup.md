Installation {#setup}
============

# Prerequisites

- C++ standard: C++20.
- Compilers, in these versions or later:
  - GCC 11
  - Clang 13
  - Apple Clang, on macOS 15
  - MSVC 19.29, with Visual Studio 2019 16.11
  - clang-cl, with Visual Studio 2022
  - Intel ICPX 2021.4
- CMake 3.24 or later, except for the single header, which needs only a compiler.
- Ninja, which `-G Ninja` selects as the CMake generator.

When it is configured, the **SPY** CMake project fetches the [**COPACABANA**](https://github.com/jfalcou/copacabana)
CMake functions it is built with, whether a project gets it through CPM, FetchContent, or a clone. When
[`SPY_EXTERNAL_DEPENDENCIES`](@ref testing-options) is on, the configure step takes them from `COPACABANA_SOURCE_DIR`
instead.

# Installation

Each method provides the library as the header `<spy/spy.hpp>`. The CMake target to link is `spy::spy`, which sets the
include path and enables C++20 in the targets linked to it.

## CPM {#setup-cpm}

With [CPM.cmake](https://github.com/cpm-cmake/CPM.cmake) included in the project:

```cmake
CPMAddPackage(NAME spy GITHUB_REPOSITORY jfalcou/spy GIT_TAG v4.0.0)
add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE spy::spy)
```

## FetchContent {#setup-fetchcontent}

FetchContent declares the library at a tag and makes its target available:

```cmake
include(FetchContent)
FetchContent_Declare(spy GIT_REPOSITORY https://github.com/jfalcou/spy.git GIT_TAG v4.0.0)
FetchContent_MakeAvailable(spy)
add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE spy::spy)
```

## vcpkg {#setup-vcpkg}

The library's [vcpkg](https://learn.microsoft.com/vcpkg/) port is `jfalcou-spy`. A project lists it in its
`vcpkg.json` manifest:

```json
{
  "dependencies": [ "jfalcou-spy" ]
}
```

`find_package` finds the library that vcpkg installs:

```cmake
find_package(spy CONFIG REQUIRED)
add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE spy::spy)
```

The vcpkg toolchain file installs the port when CMake generates the build tree:

```bash
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake
```

## Git clone {#setup-git-clone}

The library is header-only, so it installs without a build step. `cmake --install` copies the headers under the
install prefix. The default prefix is `/usr/local`, where writing requires root privileges:

```bash
git clone https://github.com/jfalcou/spy.git
cmake -S spy -B spy/build -G Ninja -DSPY_BUILD_TEST=OFF
sudo cmake --install spy/build
```

`--prefix <prefix>` installs under a directory of the user's choice:

```bash
cmake --install spy/build --prefix <prefix>
```

A project configured with `-DCMAKE_PREFIX_PATH=<prefix>` finds the library with:

```cmake
find_package(spy CONFIG REQUIRED)
add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE spy::spy)
```

Without CMake, the prefix's `include` subdirectory goes on the compiler's include path.

## Single header {#setup-standalone}

The repository's `standalone` branch contains the whole library as one header. The command downloads it into
`include/spy`, where `include` is on the project's include path:

```bash
wget -P include/spy https://raw.githubusercontent.com/jfalcou/spy/refs/heads/standalone/spy.hpp
```

The target `spy-standalone` writes the same header in the build directory:

```bash
cmake -S . -B build -G Ninja
cmake --build build --target spy-standalone
```

# First program {#setup-first}

The program prints the library version:

@godbolt{doc/version.cpp,snippet}
