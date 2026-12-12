//======================================================================================================================
/*
  SPY - C++ Informations Broker
  Copyright : SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#ifndef SPY_SPY_HPP_INCLUDED
#define SPY_SPY_HPP_INCLUDED

//======================================================================================================================
//! @namespace spy
//! @brief Main SPY namespace
//======================================================================================================================

//======================================================================================================================
//! @defgroup api Main API
//! @brief Everything spy reports about the target, the toolchain and the flags it was given
//!
//! Every axis spy detects is a `constexpr` object living in namespace `spy`, so a question the
//! preprocessor used to answer becomes a value any `constexpr` context can read. The six groups
//! below sort those values by the question they answer.
//!
//! A value is read in three ways, shown here on the compiler:
//!
//! @code{.cpp}
//! #include <iostream>
//! #include <spy/spy.hpp>
//!
//! int main()
//! {
//!   // compared to a named value
//!   if constexpr(spy::compiler == spy::gcc_) std::cout << "g++\n";
//!
//!   // or the named value itself, which converts to bool
//!   if constexpr(spy::gcc_) std::cout << "g++\n";
//!
//!   // and any of them prints
//!   std::cout << spy::compiler << '\n';
//! }
//! @endcode
//!
//! Versions are named by a user-defined literal per vendor, gathered in `spy::literal`, and the
//! ordering operators compare against them:
//!
//! @code{.cpp}
//! #include <iostream>
//! #include <spy/spy.hpp>
//!
//! int main()
//! {
//!   using namespace spy::literal;
//!   if constexpr(spy::compiler >= 15'0_clang) std::cout << "clang 15 or later\n";
//! }
//! @endcode
//!
//! A literal gives the major, the minor, and the patch number, separated by digit separators, and
//! a number left out is 0: `16'0_clang` and `16_clang` both name clang 16.0.0. `==` compares the
//! vendor and the three numbers: `spy::compiler == 16'0_clang` is true on clang 16.0.0 alone.
//! The ordering operators compare the major number, then the minor, then the patch.
//!
//! `spy::compiler` compared with a value without a version, such as `spy::clang_`, matches on the
//! vendor alone.
//!
//! Values of two different vendors compare as `std::partial_ordering::unordered`, which makes `<`,
//! `<=`, `>`, and `>=` all `false`.
//!
//! Outside a template, the compiler checks the discarded branch of `if constexpr` and looks up its
//! names. Code that one toolchain alone accepts goes under `#if`, with the macro that the table of
//! each value names:
//!
//! @code{.cpp}
//! #include <spy/spy.hpp>
//!
//! int f(int n)
//! {
//! #if defined(SPY_COMPILER_IS_CLANG)
//!   __builtin_assume(n > 0); // a clang builtin, which g++ rejects
//! #endif
//!   return n;
//! }
//! @endcode
//!
//! Capabilities that are not an axis of their own are in [`spy::supports`](@ref spy::supports).
//!
//! @{
//!   @defgroup spy_platform Target Platforms
//!   @brief The system, the processor and the data model the code is compiled for
//!
//!   Where the code will run. `spy::operating_system` names the system and
//!   `spy::supports::posix_` says whether it offers a POSIX interface, `spy::architecture` names
//!   the processor family, and `spy::data_model` gives the sizes the ABI hands the fundamental
//!   types, which the system and the architecture decide together.
//!
//!   @defgroup spy_compiler Compilers
//!   @brief The compiler processing the code, and the literals naming its versions
//!
//!   `spy::compiler` reports the toolchain as itself: a compiler that imitates another still
//!   answers with its own name. The literals gathered here name a version to compare it against.
//!
//!   @defgroup spy_standards Language Standards
//!   @brief The C++ standard in force, and the C and C++ standard library implementations
//!
//!   What the code is allowed to say and what it can call: the standard the compiler was told to
//!   follow, and the two library implementations behind the headers it includes.
//!
//!   @defgroup spy_isa Instruction Sets
//!   @brief The SIMD extensions the flags turn on, and what they can compute
//!
//!   `spy::simd_instruction_set` names the extension the flags enabled and the width of its
//!   registers, and the `spy::supports::fp16` indicators say what that unit does with
//!   half-precision under the same flags.
//!   @{
//!     @defgroup spy_isa_supplemental Supplemental Instruction Sets
//!     @brief The instructions some extensions add on top of an existing set
//!
//!     Each supplemental set has an indicator, which is `true` when the compiler flags enable the
//!     set:
//!     - The AVX family adds FMA3, FMA4, XOP, and F16C.
//!     - The NEON, ASIMD, and SVE sets add BF16.
//!     - The indicators of the AVX-512 subsets are in the namespace `spy::supports::avx512`.
//!   @}
//!
//!   @defgroup spy_accelerator Accelerators
//!   @brief The accelerator programming models the code is compiled with
//!
//!   They report how the current translation unit is compiled, and not which devices the machine
//!   has. Each indicator is true for a unit compiled under its own model, whatever device is
//!   present. A false indicator is unordered with every version of its model.
//!
//!   `spy::accelerator` names the model of the unit as one value, compared to `spy::cuda_`,
//!   `spy::hip_`, or `spy::sycl_`.
//!
//!   @defgroup spy_sanitizers Sanitizers
//!   @brief The sanitizers the code is compiled with
//!
//!   Whether the current translation unit carries the instrumentation of the address or the
//!   thread sanitizer, so that code which the instrumentation would slow down or trip can step
//!   aside at compile time.
//! @}
//======================================================================================================================

//======================================================================================================================
//! @namespace spy::supports
//! @brief Support detection SPY namespace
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
//! @brief SPY User-defined literal namespace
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
