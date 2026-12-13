#error DO NOT INCLUDE - DOCUMENTATION PURPOSE ONLY

//==================================================================================================
//! @page setup Setup
//!
//! @tableofcontents
//!
//! **SPY** is a header-only library for C++20 and later. The standalone header only requires a
//! compiler, while the other installation methods also require CMake 3.22 or later.
//!
//! All of them provide the library as the header `<spy/spy.hpp>`.
//!
//! @section setup-standalone Standalone header
//!
//! The `standalone` branch of the repository contains the whole library as a single header.
//! Download it into `include/spy`, where `include` is in the include path of the project:
//!
//! @code{.sh}
//! wget -P include/spy https://raw.githubusercontent.com/jfalcou/spy/refs/heads/standalone/spy.hpp
//! @endcode
//!
//! @section setup-fetchcontent CMake FetchContent
//!
//! The CMake target of the library is `spy::spy`. It enables C++20 in the targets linked to it.
//!
//! The unit tests are enabled by default, and cannot be built from another project. Set
//! `SPY_BUILD_TEST` to `OFF`:
//!
//! @code{.cmake}
//! cmake_minimum_required(VERSION 3.22)
//! project(spy-fetch LANGUAGES CXX)
//!
//! include(FetchContent)
//! FetchContent_Declare(
//!   spy
//!   GIT_REPOSITORY https://github.com/jfalcou/spy.git
//!   GIT_TAG v3.0.0)
//! set(SPY_BUILD_TEST OFF CACHE BOOL "" FORCE)
//! FetchContent_MakeAvailable(spy)
//!
//! add_executable(test_spy main.cpp)
//! target_link_libraries(test_spy PRIVATE spy::spy)
//! @endcode
//!
//! @section setup-cpm CPM
//!
//! With [CPM](https://github.com/cpm-cmake/CPM.cmake#adding-cpm), `SPY_BUILD_TEST` is set in the
//! `OPTIONS` of `CPMAddPackage`:
//!
//! @code{.cmake}
//! cmake_minimum_required(VERSION 3.22)
//! project(spy-cpm LANGUAGES CXX)
//!
//! include(cpm.cmake)
//! CPMAddPackage(
//!   NAME spy
//!   GITHUB_REPOSITORY jfalcou/spy
//!   GIT_TAG v3.0.0
//!   OPTIONS "SPY_BUILD_TEST OFF")
//!
//! add_executable(test_spy main.cpp)
//! target_link_libraries(test_spy PRIVATE spy::spy)
//! @endcode
//!
//! @section setup-source Installation from source
//!
//! Clone the repository, then generate a build tree with CMake. Any generator can replace Ninja:
//!
//! @code{.sh}
//! git clone https://github.com/jfalcou/spy.git
//! cd spy
//! cmake -S . -B build -G Ninja
//! @endcode
//!
//! Build the `install` target. The headers are installed in `/usr/local` by default, which requires
//! root privileges:
//!
//! @code{.sh}
//! sudo cmake --build build --target install
//! @endcode
//!
//! To install in another directory, set `CMAKE_INSTALL_PREFIX` when generating the build tree:
//!
//! @code{.sh}
//! cmake -S . -B build -G Ninja -DCMAKE_INSTALL_PREFIX=path/to/install
//! cmake --build build --target install
//! @endcode
//!
//! `find_package` finds an installed **SPY**. If the installation directory is not a default one,
//! add it to `CMAKE_PREFIX_PATH`:
//!
//! @code{.cmake}
//! find_package(spy CONFIG REQUIRED)
//! target_link_libraries(test_spy PRIVATE spy::spy)
//! @endcode
//!
//! Without CMake, add the `include` subdirectory of the installation to the include path of the
//! compiler.
//==================================================================================================
