//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! @defgroup spy_platform Target Platforms
//! @brief Operating system, architecture, and data model of the target

//! @defgroup spy_compilers Compilers
//! @brief Compiler of the current translation unit, and literals for compiler versions
//!
//! Each of these compilers has a value of its own:
//! - Clang-CL: `spy::clangcl_`, with `spy::clang_` and `spy::msvc_` `false`.
//! - MinGW: `spy::mingw32_` or `spy::mingw64_`, with `spy::gcc_` `false`.
//! - ICPX: `spy::dpcpp_`, with `spy::clang_` `false`.
//! - Emscripten: `spy::emscripten_`, with `spy::clang_` `false`.

//! @defgroup spy_standards Language Standards
//! @brief C++ standard of the build, and its C and C++ standard libraries

//! @defgroup spy_isa Instruction Sets
//! @brief SIMD instruction set and half-precision support enabled by the compiler flags
//!
//! `spy::supports::fp16` contains the half-precision indicators:
//! - the `_Float16` type.
//! - scalar arithmetic.
//! - vector arithmetic.
//! - packed conversions.

//! @defgroup spy_isa_supplemental Supplemental Instruction Sets
//! @ingroup spy_isa
//! @brief Indicators of the instructions that extend a SIMD instruction set
//!
//! Each supplemental set has an indicator, which is `true` if the compiler flags enable the set, as `-mfma` does for
//! FMA3. The indicators are in these namespaces:
//!
//! - x86: FMA3, FMA4, XOP, F16C, AVX-VNNI, GFNI, VAES, and VPCLMULQDQ, in `spy::supports`.
//! - AVX-512: its subsets, in `spy::supports::avx512`. The AVX512-FP16 indicators are in `spy::supports::fp16`.
//! - ARM: BF16, in `spy::supports::arm`.

//! @defgroup spy_accelerators Accelerators
//! @brief Accelerator programming model of the current translation unit
//!
//! Each model has an indicator, which is `true` in a translation unit compiled with this model. An indicator that is
//! `false` is unordered with every version of its model. **SPY** does not detect whether the machine has a device.

//! @defgroup spy_sanitizers Sanitizers
//! @brief Indicators and function attributes for the address and thread sanitizers
//!
//! The `SPY_DISABLE_*` macros exclude a function from the instrumentation of the
//! [address](https://clang.llvm.org/docs/AddressSanitizer.html#disabling-instrumentation-with-attribute-no-sanitize-address)
//! and [thread](https://clang.llvm.org/docs/ThreadSanitizer.html#attribute-no-sanitize-thread) sanitizers.

//! @defgroup spy_configuration Configuration
//! @brief Values that describe the library build

//! @defgroup spy_version version
//! @ingroup spy_configuration
//! @brief The library's major and minor version numbers

//! @defgroup spy_codename codename
//! @ingroup spy_configuration
//! @brief The library release name
