Tutorial {#tutorial}
========

Each property that **SPY** detects is a `constexpr` object of namespace `spy`, such as `spy::compiler` or
`spy::operating_system`.

# Comparison {#tutorial-comparison}

A property can be printed to a `std::ostream`, and compared to the named values listed in its entry. For example,
`spy::compiler` can be compared to `spy::gcc_`, and `spy::operating_system` to `spy::linux_`.
A toolchain built on another compiler is [reported as itself](@ref spy_compilers): with Clang-CL, ICPX, or
Emscripten, `spy::compiler == spy::clang_` is `false`.

A named value converts to `bool`, except for the SIMD instruction sets. The result is `true` when this value is
detected, `false` otherwise:

@godbolt{doc/usage-comparison.cpp,snippet}

The SIMD instruction sets are ordered: `spy::simd_instruction_set >= spy::avx2_` is `true` when AVX2 or a higher set
is enabled. The C++ standards are ordered as well, and have no named value: `spy::cpp_standard` is compared to a
number, such as `20`, or to a literal, such as `20_cpp`.

# Versions {#tutorial-versions}

The version of a compiler, a standard library, or an accelerator programming model is written with a user-defined
literal from `spy::literal`. Its major, minor, and patch numbers are separated by `'`, and omitted numbers are 0:
`16'0_clang` and `16_clang` are both clang 16.0.0.

Versions of the same compiler, library, or programming model are ordered by major, minor, then patch number. Versions
of different compilers, libraries, or programming models are unordered, in which case `!=` is `true`, while `==`,
`<`, `<=`, `>`, and `>=` are `false`:

@godbolt{doc/usage-versions.cpp,snippet}

A value without a version, such as `spy::clang_`, is equivalent to every version of clang.

# Printed form {#tutorial-printing}

The printed form of a property has its name, then its version if it has one. For example, with g++ 14.2 on Ubuntu
24.04 and the options `-std=c++20 -mavx2 -mfma`:

| Property                    | Printed form                                           |
| --------------------------- | ------------------------------------------------------ |
| `spy::operating_system`     | `Linux`                                                |
| `spy::architecture`         | `AMD64`                                                |
| `spy::data_model`           | `LP64`                                                 |
| `spy::compiler`             | `g++ v14.2.0`                                          |
| `spy::cpp_standard`         | `C++20`                                                |
| `spy::libc`                 | `GNU Standard C Library v2.39.0`                       |
| `spy::stdlib`               | `GNU Standard C++ Library v2024.9.8`                   |
| `spy::simd_instruction_set` | `X86 AVX2 (with FMA3 support)`                         |
| `spy::accelerator`          | `Undefined Accelerator`                                |

The printed form of a SIMD set also includes:

- the Power ISA level of a PowerPC set: `PPC VSX with ISA v3.0`.
- the register width of an SVE, SVE2, or RVV set: `ARM SVE (512 bits)`, or `ARM SVE (scalable)` without a fixed
  vector length.
- the FMA3, FMA4, or XOP support of an x86 set, in parentheses: `X86 AVX2 (with FMA3 support)`. No other
  supplemental set is printed.

`spy::simd_instruction_set` prints as `Undefined SIMD instruction set` in a build without a SIMD set.

# Macros {#tutorial-macros}

Names that do not depend on a template parameter are still looked up in the discarded branch of `if constexpr`. Code
that only one toolchain can compile, such as a call to clang's `__builtin_assume`, must be guarded by a macro.

Each named value has a macro, except for the data models. A macro has no value, so it is tested with `#if defined`. For example, `SPY_COMPILER_IS_CLANG` is defined when the
compiler is clang:

@godbolt{doc/usage-macros.cpp,snippet}

A version can only be tested in `#if` with the compiler's own macros, as in
`#if defined(SPY_COMPILER_IS_CLANG) && __clang_major__ >= 15`.

`SPY_SIMD_IS_X86_AVX2` is not defined when a higher set is enabled, while `SPY_SIMD_SUPPORTS_AVX2` is defined for
AVX2 and the higher sets.

# Indicators {#tutorial-indicators}

[`spy::supports`](@ref spy::supports) contains indicators for:

- POSIX.
- the sanitizers.
- the accelerators.
- half precision.
- the [supplemental instruction sets](@ref spy_isa_supplemental).

An indicator is `true` when its feature is enabled. Its macro, such as `SPY_SIMD_SUPPORTS_FMA` for
`spy::supports::fma_`, is defined under the same condition:

@godbolt{doc/usage-indicators.cpp,snippet}
