#error DO NOT INCLUDE - DOCUMENTATION PURPOSE ONLY

//==================================================================================================
//! @page spy_usage Usage
//!
//! @tableofcontents
//!
//! Each property that **SPY** detects is a `constexpr` object of namespace `spy`, such as
//! `spy::compiler` or `spy::operating_system`.
//!
//! @section usage-comparison Comparison
//!
//! A property can be printed to a `std::ostream`, and compared to the named values listed in
//! [its entry](@ref api). For example, `spy::compiler` can be compared to `spy::gcc_`, and
//! `spy::operating_system` to `spy::linux_`.
//!
//! A named value converts to `bool`, except for the SIMD instruction sets. The result is `true`
//! when this value is detected, `false` otherwise:
//!
//! @godbolt{samples/usage-comparison.cpp}
//!
//! The SIMD instruction sets are ordered: `spy::simd_instruction_set >= spy::avx2_` is `true` when
//! AVX2 or a higher set is enabled. The C++ standards are ordered as well, and have no named value:
//! `spy::cpp_standard` is compared to a number, such as `20`.
//!
//! @section usage-versions Versions
//!
//! The version of a compiler, a standard library, or an accelerator programming model is written
//! with a user-defined literal from `spy::literal`. Its major, minor, and patch numbers are
//! separated by `'`, and omitted numbers are 0: `16'0_clang` and `16_clang` are both clang 16.0.0.
//!
//! Versions of the same compiler, library, or programming model are ordered by major, minor, then
//! patch number. Versions of different compilers, libraries, or programming models are unordered,
//! in which case `!=` is `true`, while `==`, `<`, `<=`, `>`, and `>=` are `false`:
//!
//! @godbolt{samples/usage-versions.cpp}
//!
//! A value without a version, such as `spy::clang_`, is equivalent to every version of clang.
//!
//! @section usage-printing Printed form
//!
//! The printed form of a property has its name, then its version if it has one. For example, with
//! g++ 14.2 on Ubuntu 24.04 and the options `-std=c++20 -mavx2 -mfma`:
//!
//! | Property                    | Printed form                                           |
//! | --------------------------- | ------------------------------------------------------ |
//! | `spy::operating_system`     | `Linux`                                                |
//! | `spy::architecture`         | `AMD64`                                                |
//! | `spy::data_model`           | `LP64`                                                 |
//! | `spy::compiler`             | `g++ v14.2.0`                                          |
//! | `spy::cpp_standard`         | `C++20`                                                |
//! | `spy::libc`                 | `GNU Standard C Library v2.39.0`                       |
//! | `spy::stdlib`               | `GNU Standard C++ Library v2024.9.8`                   |
//! | `spy::simd_instruction_set` | `X86 AVX2 (with FMA3 support)`                         |
//! | `spy::accelerator`          | `Undefined Accelerator`                                |
//!
//! The printed form of a SIMD set also includes:
//! - the Power ISA level of a PowerPC set: `PPC VSX with ISA v3.0`.
//! - the register width of an SVE, SVE2, or RVV set: `ARM SVE (512 bits)`, or `ARM SVE (scalable)`
//!   without a fixed vector length.
//! - FMA3, FMA4, and XOP for an x86 set, each between parentheses, and no other supplemental set.
//!
//! A build without a SIMD set prints `Undefined SIMD instruction set`.
//!
//! @section usage-macros Macros
//!
//! Names that do not depend on a template parameter are still looked up in the discarded branch of
//! `if constexpr`. Code that only one toolchain can compile, such as a call to the
//! `__builtin_assume` function of clang, must be guarded by a macro.
//!
//! Each named value has a macro, except for the data models. These macros are listed in the entry
//! of the property and have no value, so they are tested with `#if defined`. For example,
//! `SPY_COMPILER_IS_CLANG` is defined when the compiler is clang:
//!
//! @godbolt{samples/usage-macros.cpp}
//!
//! A version can only be tested in `#if` with the macros of the compiler itself, such as
//! `__clang_major__`.
//!
//! `SPY_SIMD_IS_X86_AVX2` is not defined when a higher set is enabled, while
//! `SPY_SIMD_SUPPORTS_AVX2` is defined for AVX2 and the higher sets.
//!
//! @section usage-indicators Indicators
//!
//! [`spy::supports`](@ref spy::supports) contains indicators for:
//!
//! - POSIX.
//! - the sanitizers.
//! - the accelerators.
//! - half precision.
//! - the [supplemental instruction sets](@ref spy_isa_supplemental).
//!
//! An indicator is `true` when its feature is enabled, and its entry gives the corresponding macro:
//!
//! @godbolt{samples/usage-indicators.cpp}
//==================================================================================================
