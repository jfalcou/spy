//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#if defined(SPY_ARCH_IS_ARM)
#if defined(__ARM_FP16_FORMAT_IEEE) && __ARM_FP16_FORMAT_IEEE == 1 &&                              \
    (!defined(__ARM_FP16_FORMAT_ALTERNATIVE) || __ARM_FP16_FORMAT_ALTERNATIVE == 0) &&             \
    (!defined(__GNUC__) || defined(__clang__) || __GNUC__ >= 13)
#define SPY_SUPPORTS_FP16_TYPE

#if defined(__ARM_FEATURE_FP16_SCALAR_ARITHMETIC)
#define SPY_SUPPORTS_FP16_SCALAR_OPS
#endif

#if defined(__ARM_FEATURE_FP16_VECTOR_ARITHMETIC) ||                                               \
    (defined(__ARM_FEATURE_MVE) && (__ARM_FEATURE_MVE & 2) != 0)
#define SPY_SUPPORTS_FP16_VECTOR_OPS
#define SPY_SUPPORTS_FP16_VECTOR_CONVERSION
#elif (defined(__aarch64__) && defined(__ARM_NEON)) ||                                             \
    (defined(__ARM_NEON_FP) && (__ARM_NEON_FP & 2) != 0)
#define SPY_SUPPORTS_FP16_VECTOR_CONVERSION
#endif
#endif
#elif defined(SPY_ARCH_IS_X86) || defined(SPY_ARCH_IS_AMD64)
#if defined(__SSE2__) && defined(__FLT16_MANT_DIG__)
#define SPY_SUPPORTS_FP16_TYPE

#if defined(__AVX512FP16__)
#define SPY_SUPPORTS_FP16_SCALAR_OPS
#define SPY_SUPPORTS_FP16_VECTOR_OPS
#define SPY_SUPPORTS_FP16_VECTOR_CONVERSION
#elif defined(__F16C__) || defined(__AVX512F__)
#define SPY_SUPPORTS_FP16_VECTOR_CONVERSION
#endif
#endif
#elif defined(SPY_ARCH_IS_RISCV)
#if defined(__FLT16_MANT_DIG__)
#define SPY_SUPPORTS_FP16_TYPE

#if defined(__riscv_zfh) || defined(__riscv_zhinx)
#define SPY_SUPPORTS_FP16_SCALAR_OPS
#endif

#if defined(__riscv_zvfh)
#define SPY_SUPPORTS_FP16_VECTOR_OPS
#define SPY_SUPPORTS_FP16_VECTOR_CONVERSION
#elif defined(__riscv_zvfhmin)
#define SPY_SUPPORTS_FP16_VECTOR_CONVERSION
#endif
#endif
#elif defined(SPY_ARCH_IS_PPC)
#if defined(__FLT16_MANT_DIG__)
#define SPY_SUPPORTS_FP16_TYPE

#if defined(__POWER9_VECTOR__)
#define SPY_SUPPORTS_FP16_VECTOR_CONVERSION
#endif
#endif
#endif

namespace spy::supports::fp16
{
#if defined(SPY_SUPPORTS_FP16_TYPE)
  constexpr inline bool type = true;
#elif defined(SPY_DOXYGEN_INVOKED)
  //================================================================================================
  //! @defgroup spy_supports_fp16_type spy::supports::fp16::type
  //! @ingroup spy_isa
  //! @brief Half-precision type indicator
  //================================================================================================
  //! @ingroup spy_supports_fp16_type
  //!
  //! Evaluates to `true` when the compiler provides the `_Float16` type:
  //! - x86: SSE2 (`__SSE2__`) and a compiler that defines `__FLT16_MANT_DIG__`.
  //! - ARM: the IEEE-754 format of half-precision (`__ARM_FP16_FORMAT_IEEE`), with clang, or with
  //!   g++ 13 or later.
  //! - PowerPC and RISC-V: a compiler that defines `__FLT16_MANT_DIG__`.
  //!
  //! If it is `false`, the other indicators of `spy::supports::fp16` are `false` as well.
  //!
  //! Code that names `_Float16` is guarded by the macro `SPY_SUPPORTS_FP16_TYPE`, since the
  //! discarded branch of `if constexpr` is [still checked](@ref tutorial-macros).
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/fp16.cpp,snippet}
  //================================================================================================
  constexpr inline bool type = _::implementation_defined {};
#else
  constexpr inline bool type = false;
#endif

#if defined(SPY_SUPPORTS_FP16_SCALAR_OPS)
  constexpr inline bool scalar_ops = true;
#elif defined(SPY_DOXYGEN_INVOKED)
  //================================================================================================
  //! @defgroup spy_supports_fp16_scalar_ops spy::supports::fp16::scalar_ops
  //! @ingroup spy_isa
  //! @brief Half-precision scalar arithmetic indicator
  //================================================================================================
  //! @ingroup spy_supports_fp16_scalar_ops
  //!
  //! Evaluates to `true` when `spy::supports::fp16::type` is `true` and one of these extensions
  //! provides scalar arithmetic in IEEE-754 half precision:
  //! - x86: AVX512-FP16 (`__AVX512FP16__`).
  //! - ARM: the optional half-precision extension of Armv8.2-A and Armv8.1-M
  //!   (`__ARM_FEATURE_FP16_SCALAR_ARITHMETIC`).
  //! - RISC-V: Zfh (`__riscv_zfh`) or Zhinx (`__riscv_zhinx`).
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/fp16.cpp,snippet}
  //================================================================================================
  constexpr inline bool scalar_ops = _::implementation_defined {};
#else
  constexpr inline bool scalar_ops = false;
#endif

#if defined(SPY_SUPPORTS_FP16_VECTOR_CONVERSION)
  constexpr inline bool vector_conversion = true;
#elif defined(SPY_DOXYGEN_INVOKED)
  //================================================================================================
  //! @defgroup spy_supports_fp16_vector_conversion spy::supports::fp16::vector_conversion
  //! @ingroup spy_isa
  //! @brief Half-precision packed conversion indicator
  //================================================================================================
  //! @ingroup spy_supports_fp16_vector_conversion
  //!
  //! Evaluates to `true` when `spy::supports::fp16::type` is `true` and one of these extensions
  //! provides packed conversions between half and single precision, in both directions:
  //! - x86: AVX512-FP16 (`__AVX512FP16__`), AVX-512F (`__AVX512F__`), or F16C (`__F16C__`).
  //! - AArch64: Advanced SIMD (`__ARM_NEON`).
  //! - 32-bit ARM: the optional FP16 extension of Armv8.2-A
  //!   (`__ARM_FEATURE_FP16_VECTOR_ARITHMETIC`), the half-precision extension of NEON
  //!   (`__ARM_NEON_FP & 2`), or the floating-point instructions of MVE (`__ARM_FEATURE_MVE & 2`).
  //! - PowerPC: VSX of Power ISA 3.0 (`__POWER9_VECTOR__`).
  //! - RISC-V: Zvfh (`__riscv_zvfh`) or Zvfhmin (`__riscv_zvfhmin`).
  //!
  //! It is always `true` when `spy::supports::fp16::vector_ops` is `true`.
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/fp16.cpp,snippet}
  //================================================================================================
  constexpr inline bool vector_conversion = _::implementation_defined {};
#else
  constexpr inline bool vector_conversion = false;
#endif

#if defined(SPY_SUPPORTS_FP16_VECTOR_OPS)
  constexpr inline bool vector_ops = true;
#elif defined(SPY_DOXYGEN_INVOKED)
  //================================================================================================
  //! @defgroup spy_supports_fp16_vector_ops spy::supports::fp16::vector_ops
  //! @ingroup spy_isa
  //! @brief Half-precision vector arithmetic indicator
  //================================================================================================
  //! @ingroup spy_supports_fp16_vector_ops
  //!
  //! Evaluates to `true` when `spy::supports::fp16::type` is `true` and one of these extensions
  //! provides vector arithmetic in IEEE-754 half precision:
  //! - x86: AVX512-FP16 (`__AVX512FP16__`).
  //! - ARM: the optional FP16 extension of Armv8.2-A (`__ARM_FEATURE_FP16_VECTOR_ARITHMETIC`) or
  //!   the floating-point instructions of MVE (`__ARM_FEATURE_MVE & 2`).
  //! - RISC-V: Zvfh (`__riscv_zvfh`).
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/fp16.cpp,snippet}
  //================================================================================================
  constexpr inline bool vector_ops = _::implementation_defined {};
#else
  constexpr inline bool vector_ops = false;
#endif
}
