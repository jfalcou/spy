//======================================================================================================================
/*
  SPY - C++ Information Broker
  Copyright : SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#ifndef SPY_SPY_HPP_INCLUDED
#define SPY_SPY_HPP_INCLUDED

//======================================================================================================================
//! @namespace spy
//! @brief Main **SPY** namespace
//======================================================================================================================

//======================================================================================================================
//! @defgroup api Main API
//! @brief Compile-time values for the properties of a build
//!
//! Each property is a `constexpr` object of namespace `spy`, which can be
//! [compared and printed](@ref spy_usage).
//!
//! @{
//!   @defgroup spy_platform Target Platforms
//!   @brief Operating system, processor architecture, and data model of the target
//!
//!   @defgroup spy_compilers Compilers
//!   @brief Compiler of the current translation unit, and literals for compiler versions
//!
//!   Each of these compilers has a value of its own:
//!   - Clang-CL: `spy::clangcl_`, with `spy::clang_` and `spy::msvc_` `false`.
//!   - MinGW: `spy::mingw32_` or `spy::mingw64_`, with `spy::gcc_` `false`.
//!   - ICPX: `spy::dpcpp_`, with `spy::clang_` `false`.
//!   - Emscripten: `spy::emscripten_`, with `spy::clang_` `false`.
//!
//!   @defgroup spy_standards Language Standards
//!   @brief C++ standard, C standard library, and C++ standard library of the build
//!
//!   @defgroup spy_isa Instruction Sets
//!   @brief SIMD instruction set and half-precision support enabled by the compiler flags
//!
//!   `spy::supports::fp16` contains the indicators of half precision:
//!   - the `_Float16` type.
//!   - scalar arithmetic.
//!   - vector arithmetic.
//!   - packed conversions.
//!   @{
//!     @defgroup spy_isa_supplemental Supplemental Instruction Sets
//!     @brief Indicators of the instructions that extend a SIMD instruction set
//!
//!     Each supplemental set has an indicator, which is `true` if the compiler flags enable it,
//!     such as `-mfma` for FMA3:
//!     - x86: FMA3, FMA4, XOP, F16C, AVX-VNNI, GFNI, VAES, and VPCLMULQDQ, in `spy::supports`.
//!     - AVX-512: its subsets, in `spy::supports::avx512`. The indicators of AVX512-FP16 are in
//!       `spy::supports::fp16`.
//!     - ARM: BF16, in `spy::supports::arm`.
//!   @}
//!
//!   @defgroup spy_accelerators Accelerators
//!   @brief Accelerator programming model of the current translation unit
//!
//!   Each model has an indicator, which is `true` in a translation unit compiled with this model.
//!   An indicator that is `false` is unordered with every version of its model.
//!
//!   **SPY** does not detect whether the machine has a device.
//!
//!   @defgroup spy_sanitizers Sanitizers
//!   @brief Indicators and function attributes for the address and thread sanitizers
//!
//!   The `SPY_DISABLE_*` macros exclude a function from the instrumentation of the
//!   [address](https://clang.llvm.org/docs/AddressSanitizer.html#disabling-instrumentation-with-attribute-no-sanitize-address)
//!   and [thread](https://clang.llvm.org/docs/ThreadSanitizer.html#attribute-no-sanitize-thread)
//!   sanitizers.
//! @}
//======================================================================================================================

//======================================================================================================================
//! @namespace spy::supports
//! @brief Indicators of the optional features enabled in a build
//======================================================================================================================

//======================================================================================================================
//! @namespace spy::supports::arm
//! @brief Indicators of the ARM extensions enabled by the compiler flags
//======================================================================================================================

//======================================================================================================================
//! @namespace spy::supports::avx512
//! @brief Indicators of the AVX-512 subsets enabled by the compiler flags
//======================================================================================================================

//======================================================================================================================
//! @namespace spy::supports::fp16
//! @brief Indicators of the half-precision support of the target
//======================================================================================================================

//======================================================================================================================
//! @namespace spy::literal
//! @brief User-defined literals for C++ standards and for the versions of compilers, standard
//! libraries, and accelerator programming models
//======================================================================================================================

#if defined(_MSC_VER)
#if _MSVC_LANG < 202002L
#error "SPY C++ version error"
#include "SPY requires C++20 or higher. Use /std:c++20 or higher to enable C++20 features."
#endif
#else
#if __cplusplus < 202002L
#error "SPY C++ version error"
#include "SPY requires C++20 or higher. Use -std=c++20 or higher to enable C++20 features."
#endif
#endif

#include <spy/detail.hpp>

#include <spy/accelerator.hpp>
#include <spy/arch.hpp>
#include <spy/compiler.hpp>
#include <spy/data_model.hpp>
#include <spy/libc.hpp>
#include <spy/os.hpp>
#include <spy/sanitizers.hpp>
#include <spy/simd.hpp>
#include <spy/standard.hpp>
#include <spy/stdlib.hpp>
#include <spy/types.hpp>

#endif
