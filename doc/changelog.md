Change Log {#changelog}
==========

# Upcoming version

## Changelog

- **BREAKING CHANGES**
  - Report the NVIDIA HPC SDK as `spy::nvhpc_` with `SPY_COMPILER_IS_NVHPC`.
  - Detect the BSD systems from the macros the compiler predefines, so that macOS reports
    `spy::macos_` and FreeBSD and OpenBSD report `spy::bsd_` whatever `<sys/param.h>` defines.
  - Order every SVE set above the NEON and ASIMD sets, so that `spy::sve_ >= spy::asimd_` is true.
  - Rename `spy::supports::avx512::vpintersect_` to `spy::supports::avx512::vp2intersect_`, the name
    of the AVX512_VP2INTERSECT extension.
  - Compare two C libraries as unordered, as two compilers are, so that `spy::cloudabi_ < spy::gnu_`
    is false.
  - Define `SPY_COMPILER_IS_EMSCRIPTEN` under Emscripten, in place of `SPY_COMPILER_IS_CLANG`.
  - Order a VSX set above the VMX sets up to its Power ISA level and leave it unordered with the
    higher ones, so that `spy::vsx_2_06_ >= spy::vmx_3_01_` is false.

- Features:
  - Detect the NVIDIA HPC SDK, which `spy::nvhpc_` and the `_nvhpc` literal name, and HIP, which
    `spy::supports::hip` reports with its version and `SPY_ACCELERATOR_SUPPORTS_HIP` marks. Define
    `SPY_ACCELERATOR_DEVICE_PASS` while CUDA or HIP compiles the device code.
  - Define `SPY_SIMD_SUPPORTS_<SET>` with a SIMD set and every set above it, so that an AVX-512
    build defines `SPY_SIMD_SUPPORTS_AVX2` and every AArch64 build with Advanced SIMD, SVE included,
    defines `SPY_SIMD_SUPPORTS_ASIMD`.
  - Compare the CUDA, HIP, and SYCL versions with the `_cuda`, `_hip`, and `_sycl` literals,
    as in `spy::supports::cuda >= 12'0_cuda`.
  - Report the accelerator model in use as `spy::accelerator`, compared to `spy::cuda_`,
    `spy::hip_`, and `spy::sycl_`, with `SPY_ACCELERATOR_IS_CUDA`, `SPY_ACCELERATOR_IS_HIP`, and
    `SPY_ACCELERATOR_IS_SYCL`.
  - Add `spy::sve_simd_`, the family marker of the SVE and SVE2 sets.
  - Add `spy::supports::arm::bf16_`, the indicator of the ARM bfloat16 instructions, with
    `SPY_SIMD_SUPPORTS_ARM_BF16`.

- Bugs:
  - Compile `<spy/accelerator.hpp>` included alone, which missed the declarations of
    `<spy/detail.hpp>`.
  - Report CUDA 12.0 and 13.0 through `spy::supports::cuda`, which converted to `false` on a minor
    version of 0.
  - Compare a SIMD set as equivalent to its family marker, so that `spy::avx2_ <= spy::x86_simd_`
    agrees with `==`.
  - Report `spy::neon_` on a 32-bit ARMv8-A build with NEON, which reported no SIMD set.
  - Report no SIMD set on a RISC-V build with a Zve subset alone, which reported `spy::rvv_`
    without the V extension.
  - Compare a value without a version, such as `spy::clang_`, the same on either side of `==`,
    and as equivalent to every version of its vendor under `<=>`.
  - Print an accelerator that is off as `Undefined CUDA version`, `Undefined HIP version`, or
    `Undefined SYCL version`, which printed a version of -1.-1.
  - Report no SIMD set on an AArch64 build without Advanced SIMD, `+nosimd`, which reported
    `spy::asimd_`.
  - Report the version of libc++ 10 and later correctly.
  - Report `spy::supports::fp16::type` on x86 only where the compiler accepts `_Float16`, the
    half-precision conversions of AVX-512F, of 32-bit x86, and of 32-bit NEON, and no conversion on
    an AArch64 build without Advanced SIMD.
  - Print the Power ISA level of a SIMD set as `v2.07` or `v3.1`, a set without a fixed vector
    length as `(scalable)`, and the FMA3, FMA4, and XOP support after an x86 set alone.
  - Detect the SVE and SVE2 sets of 2048 bits.
  - Report the Power ISA level of the instructions that the compiler flags enable. Every build
    without VSX reported `spy::vmx_`, with a width of -1.

# Version 3.0.0 - Andrée Borrel

## Changelog

- **BREAKING CHANGES**
  - Clang-CL now reports as `spy::clangcl_` and defines `SPY_COMPILER_IS_CLANGCL`. It reported as
    `spy::msvc_` up to 2.0.0.
  - MINGW32 and MINGW64 now report as `spy::mingw32_` and `spy::mingw64_` and define
    `SPY_COMPILER_IS_MINGW32` or `SPY_COMPILER_IS_MINGW64`. They reported as `spy::gcc_` up to
    2.0.0.

- Features:
  - Report the C++ standard version through `spy::cpp_standard` and the `_cpp` literal.
  - Detect half-precision support through `spy::supports::fp16`, covering the `_Float16` type,
    scalar and vector arithmetic, and packed conversions.
  - Detect the x86 F16C extension through `spy::supports::f16c_`.
  - Compiling below C++20 now stops on a diagnostic that names the required standard.

- Bugs:
  - Restore `SPY_DISABLE_ADDRESS_SANITIZERS` and `SPY_DISABLE_THREAD_SANITIZERS` under MINGW, where
    the compiler reclassification had left them empty.
  - Lower the MINGW version floors of the unit tests to the one gcc has, `7'2`. They asked for 15.2,
    which no runner carries, and the assertion had never run.
  - Give every `spy::supports` indicator one object per program. The `fp16` ones were declared
    `static` and the sanitizer ones had no `inline`, so each translation unit held its own copy at
    its own address.
  - Accept both spellings of the Emscripten version macros, renamed in Emscripten 5.
  - Compile cleanly under `-Wshadow`.

- Infrastructure:
  - Vendor CPM.cmake at v0.43.1, so a configure step no longer downloads it.
  - Drive the CI from CMake presets and the copacabana v8 shared workflows, with coverage,
    sanitizers, standalone generation and pre-commit checks.
  - Add Clang-CL and MINGW64 jobs to the Windows matrix, and cover every compiler tag in the unit
    tests.
  - Check what a test claims under `NDEBUG` too: `assert` is compiled out in Release, so half the
    matrix only ever checked that the tests build. `test/assert.hpp` holds a `spy::check` that takes
    the condition as a template argument and names what it looked at either way.

## Our SPY:

[Andrée Borrel](https://en.wikipedia.org/wiki/Andr%C3%A9e_Borrel)

# Version 2.0.0 - Denise Bloch

## Changelog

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

## Changelog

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

## Changelog
- **BREAKING CHANGES**
  - ARM Neon and ASIMD discrimination are in line with SSE-like extensions. `spy::asimd_` is now a descendant of `spy::neon_`. This leads to the removal of `spy::supports_aarch64`

- Bugs:
  - Fix #12 : Remove `<iostream>` from public headers

- Infrastructure:
   - Fix Circle CI uses a new Docker with more cross-compiler and setup

## Our SPY:

[Alix d'Unienville](https://en.wikipedia.org/wiki/Alix_d%27Unienville)

# Version 0.0.4 - Eileen Nearne

## Changelog
- Infrastructure:
  - Fix Circle CI use of compilers and proper dockers
  - More strict warnings handling in test
- Bugs:
  - No more ALL_CAPS template parameters (Issue #10)
  - Fix duplicate macros in AVX512 detection

## Our SPY:

[Eileen Nearne](https://en.wikipedia.org/wiki/Eileen_Nearne)

# Version 0.0.3 - Virginia Hall

## Changelog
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

## Changelog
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
