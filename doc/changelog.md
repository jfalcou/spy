Changelog {#changelog}
=========

# Upcoming version

## Breaking Changes

  * Require CMake 3.24 to configure the project

## Features

  * Add spy::version and spy::codename, the release number and name

## Documentation

  * Reorganize the documentation into the Installation, Tutorial, Testing, and Contributing pages

# Version 4.0.0 - Cecily Lefort

- **Breaking Changes**
  - Report nvc++ as `spy::nvhpc_` (`SPY_COMPILER_IS_NVHPC`) instead of `spy::gcc_`.
  - Detect `spy::bsd_` and `spy::macos_` from compiler macros only.
  - Order SVE sets above NEON and ASIMD sets: `spy::sve_ >= spy::asimd_` is true.
  - Rename `spy::supports::avx512::vpintersect_` to `spy::supports::avx512::vp2intersect_`.
  - Leave different C libraries unordered: `spy::cloudabi_ < spy::gnu_` is false.
  - Define `SPY_COMPILER_IS_EMSCRIPTEN` for Emscripten instead of `SPY_COMPILER_IS_CLANG`.
  - Leave VSX sets unordered with VMX sets from a higher Power ISA level:
    `spy::vsx_2_06_ >= spy::vmx_3_01_` is false.

- Features:
  - Detect the NVIDIA HPC SDK (`spy::nvhpc_`, `_nvhpc`).
  - Detect HIP (`spy::supports::hip`, `SPY_ACCELERATOR_SUPPORTS_HIP`).
  - Define `SPY_ACCELERATOR_DEVICE_PASS` during the device passes of CUDA and HIP.
  - Add `SPY_SIMD_SUPPORTS_<SET>`, defined if a SIMD set or a higher one is enabled.
  - Add literals for CUDA, HIP, and SYCL versions: `spy::supports::cuda >= 12'0_cuda`.
  - Add `spy::accelerator`, which can be compared to `spy::cuda_`, `spy::hip_`, or `spy::sycl_`.
    The macros are `SPY_ACCELERATOR_IS_CUDA`, `SPY_ACCELERATOR_IS_HIP`, `SPY_ACCELERATOR_IS_SYCL`.
  - Add `spy::sve_simd_` for the SVE and SVE2 sets.
  - Detect ARM bfloat16 instructions (`spy::supports::arm::bf16_`, `SPY_SIMD_SUPPORTS_ARM_BF16`).
  - Add `SPY_SIMD_IS_UNKNOWN`, defined in a build without a SIMD set.
  - Detect AVX-VNNI, GFNI, VAES, and VPCLMULQDQ, such as `spy::supports::gfni_`.
  - Detect `_Float16` and the packed half-precision conversions on PowerPC.
  - Add the CMake option `SPY_EXTERNAL_DEPENDENCIES`, for taking copacabana from `COPACABANA_SOURCE_DIR`.

- Bugs:
  - Fix compilation when `<spy/accelerator.hpp>` is included alone.
  - Fix compilation with a compiler that **SPY** does not detect.
  - Fix `spy::supports::cuda` for CUDA versions with a minor number of 0.
  - Fix ordering of a SIMD set and its family: `spy::avx2_ <= spy::x86_simd_` is true.
  - Fix NEON detection for 32-bit ARMv8-A.
  - Fix ARM and ASIMD detection with MSVC for ARM64.
  - Fix `spy::supports::fp16` for ARM and RISC-V builds with g++ 11 or 12, which have no `_Float16`:
    its indicators are `false`.
  - Fix `spy::supports::fp16::scalar_ops` for RISC-V builds with Zhinx.
  - Fix `spy::supports::fp16::vector_ops` and `spy::supports::fp16::vector_conversion` for ARM builds
    with the floating-point instructions of MVE.
  - Fix RVV detection for RISC-V builds with a Zve subset only.
  - Fix comparison of a value without a version, such as `spy::clang_`: `==` is symmetric, and `<=>`
    returns `equivalent` for every version of its vendor.
  - Fix output of a disabled accelerator, which is now `Undefined CUDA version` for CUDA.
  - Fix ASIMD detection for AArch64 builds with `+nosimd`.
  - Fix the version reported for libc++ 10 and later.
  - Fix `spy::llp64_` for 64-bit Windows, and the printed names of ILP64 and SILP64.
  - Fix `SPY_DISABLE_SANITIZERS` under clang, and define the sanitizer macros for every compiler with
    their attributes.
  - Fix `spy::supports::fp16::type` for x86 compilers without `_Float16`.
  - Fix half-precision conversion detection for AVX-512F, 32-bit x86, 32-bit NEON, and AArch64
    without Advanced SIMD.
  - Fix output of SIMD sets. Power ISA levels are printed as `v2.07`, sets without a fixed vector
    length as `(scalable)`. FMA3, FMA4, and XOP are printed after an x86 set only.
  - Fix SVE and SVE2 detection for 2048-bit vectors.
  - Fix Power ISA level detection when the compiler flags disable vector instructions.
  - Disable unit tests by default when **SPY** is built from another project.
  - Reject invalid version literals, such as `14.2_gcc` or `1'2'3'4_gcc`.
  - Fix output of `spy::ios_`, `spy::macos_`, `spy::clangcl_`, and SIMD families.

## Our SPY:

[Cecily Lefort](https://en.wikipedia.org/wiki/Cecily_Lefort)

# Version 3.0.0 - Andrée Borrel

- **Breaking Changes**
  - Report Clang-CL as `spy::clangcl_` (`SPY_COMPILER_IS_CLANGCL`) instead of `spy::msvc_`.
  - Report MINGW32 as `spy::mingw32_` (`SPY_COMPILER_IS_MINGW32`) and MINGW64 as `spy::mingw64_`
    (`SPY_COMPILER_IS_MINGW64`) instead of `spy::gcc_`.

- Features:
  - Detect the C++ standard (`spy::cpp_standard`, `_cpp`).
  - Detect half-precision support (`spy::supports::fp16`): `_Float16` type, scalar and vector
    arithmetic, packed conversions.
  - Detect F16C (`spy::supports::f16c_`).
  - Emit an error that names the required standard when compiling below C++20.

- Bugs:
  - Fix `SPY_DISABLE_ADDRESS_SANITIZERS` and `SPY_DISABLE_THREAD_SANITIZERS` for MINGW.
  - Lower the minimum MINGW version in unit tests to 7.2, as for g++.
  - Fix linkage of `spy::supports` indicators: each one is a single object in a program.
  - Support version macros of Emscripten 5.
  - Fix `-Wshadow` warnings.

- Infrastructure:
  - Vendor CPM.cmake v0.43.1 instead of downloading it.
  - Use CMake presets and copacabana v8 workflows in CI: coverage, sanitizers, standalone generation,
    pre-commit checks.
  - Add Clang-CL and MINGW64 to the Windows CI, and test every compiler tag.
  - Check unit tests in Release builds, where `assert` is disabled by `NDEBUG`.

## Our SPY:

[Andrée Borrel](https://en.wikipedia.org/wiki/Andr%C3%A9e_Borrel)

# Version 2.0.0 - Denise Bloch

- Features:
  - **[BREAKING CHANGE]** Move to C++20 to improve compile times.
  - Detect RISC-V and RISC-V SIMD instructions sets.
  - Update SIMD detection by upstreaming EVE recent changes.

- Bugs:
  - Fix #55 - Properly detect version for Clang CUDA.
  - Use <=> instead of macros for comparisons.
  - Fix streaming issues of SPY objects.

- Infrastructure:
  - Update CI to g++ 13 and clang 18.
  - Make doxygen generate a spy.tag in the doc files.
  - Added a proper clang format settings.

## Our SPY:

[Denise Bloch](https://en.wikipedia.org/wiki/Denise_Bloch)

# Version 1.1.0 - Julienne Aisner

- Features:
  - Split PPC VMX/VSX detection to take PPC ISA into account.
  - Separate ARM and ARM SVE tags and add SVE2 detectors.
  - Detect and supports sanitizers detection/disabling.
  - Implements SVE detection.
  - Add detections for ICPX and SYCL.
  - Add detections for NVIDIA CUDA usage.

- Bugs:
  - Fix int width for the LLP64 data model by [\@jmgorius](https://github.com/jmgorius)
  - Add missing whitespace in stdlib output by [\@ahoarau](https://github.com/ahoarau)

- Infrastructure:
  - Reorganize standalone header location & process.
  - Add Emscripten CI targets.
  - Now tests and supports Clang-CL.

## New Contributors
* [\@ahoarau](https://github.com/ahoarau) made their first contribution in https://github.com/jfalcou/spy/pull/40
* [\@jmgorius](https://github.com/jmgorius) made their first contribution in https://github.com/jfalcou/spy/pull/44

## Our SPY:

[Julienne Aisner](https://en.wikipedia.org/wiki/Julienne_Aisner)

# Version 1.0.0 - Alix d'Unienville

- **Breaking Changes**
  - ARM Neon and ASIMD discrimination are in line with SSE-like extensions. `spy::asimd_` is now a descendant of `spy::neon_`. This leads to the removal of `spy::supports_aarch64`

- Bugs:
  - Fix #12 : Remove `<iostream>` from public headers

- Infrastructure:
   - Fix Circle CI uses a new Docker with more cross-compiler and setup

## Our SPY:

[Alix d'Unienville](https://en.wikipedia.org/wiki/Alix_d%27Unienville)

# Version 0.0.4 - Eileen Nearne

- Infrastructure:
  - Fix Circle CI use of compilers and proper dockers
  - More strict warnings handling in test
- Bugs:
  - No more ALL_CAPS template parameters (Issue #10)
  - Fix duplicate macros in AVX512 detection

## Our SPY:

[Eileen Nearne](https://en.wikipedia.org/wiki/Eileen_Nearne)

# Version 0.0.3 - Virginia Hall

- Infrastructure:
  - Fixed #5 - SPY now provide a Conan package recipe
  - Documentation now uses [Markdeep](https://casual-effects.com/markdeep/)
- Features
  - AVX512 detection and sub-ISA detection
  - SIMD ISA objects now provide member to access the actual ISA and version number
  - Added some macros to help to detect SPY successful detection. This is alas still required for some use cases.
  - Added detectors for POSIX

## Our SPY:

[Virginia Hall](https://en.wikipedia.org/wiki/Virginia_Hall)

# Version 0.0.2 - Blanche Charlet

 - Support for Continuous Integration
 - Fixed #2 - detecting compile-time support for SIMD instructions sets
 - Added detectors for data model (LP64, LP32, and all that jazz)
 - Added detectors for architecture brand

## Our SPY:

[Blanche Charlet](https://en.wikipedia.org/wiki/Blanche_Charlet)

# Version 0.0.1 - Peggy Knight

## First public release.

Support for:
 - OS vendor
 - Compilers version & vendor
 - libc version & vendor
 - stdlib version & vendor

## Our SPY:
[Peggy Knight](https://en.wikipedia.org/wiki/Peggy_Knight)
