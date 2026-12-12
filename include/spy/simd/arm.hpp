//==================================================================================================
/*
  SPY - C++ Informations Broker
  Copyright : SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#pragma once

#if defined(__ARM_FEATURE_SVE2)
// Flexible SVE2 has no SVE_BITS or SVE_BITS set at 0 and is set via -march=armv8-a+sve
#if !defined(__ARM_FEATURE_SVE_BITS) || (__ARM_FEATURE_SVE_BITS == 0)
#define SPY_SIMD_IS_ARM_FLEXIBLE_SVE2
#define SPY_SIMD_DETECTED ::spy::_::simd_version::sve2_
// Fixed-size SVE has SVE_BITS set at expected size via -msve-vector-bits
#elif defined(__ARM_FEATURE_SVE_BITS)
#if (__ARM_FEATURE_SVE_BITS == 128)
#define SPY_SIMD_IS_ARM_FIXED_SVE2
#define SPY_SIMD_DETECTED ::spy::_::simd_version::fixed_sve2_
#elif (__ARM_FEATURE_SVE_BITS == 256)
#define SPY_SIMD_IS_ARM_FIXED_SVE2
#define SPY_SIMD_DETECTED ::spy::_::simd_version::fixed_sve2_
#elif (__ARM_FEATURE_SVE_BITS == 512)
#define SPY_SIMD_IS_ARM_FIXED_SVE2
#define SPY_SIMD_DETECTED ::spy::_::simd_version::fixed_sve2_
#elif (__ARM_FEATURE_SVE_BITS == 1024)
#define SPY_SIMD_IS_ARM_FIXED_SVE2
#define SPY_SIMD_DETECTED ::spy::_::simd_version::fixed_sve2_
#else
#error "[SPY] - No support for non-power of 2 SVE-2 cardinals"
#endif
#endif
#endif

#if !defined(SPY_SIMD_DETECTED) && defined(__ARM_FEATURE_SVE)
// Flexible SVE has no SVE_BITS or SVE_BITS set at 0 and is set via -march=armv8-a+sve
#if !defined(__ARM_FEATURE_SVE_BITS) || (__ARM_FEATURE_SVE_BITS == 0)
#define SPY_SIMD_IS_ARM_FLEXIBLE_SVE
#define SPY_SIMD_DETECTED ::spy::_::simd_version::sve_
// Fixed-size SVE has SVE_BITS set at expected size via -msve-vector-bits
#elif defined(__ARM_FEATURE_SVE_BITS)
#if (__ARM_FEATURE_SVE_BITS == 128)
#define SPY_SIMD_IS_ARM_FIXED_SVE
#define SPY_SIMD_DETECTED ::spy::_::simd_version::fixed_sve_
#elif (__ARM_FEATURE_SVE_BITS == 256)
#define SPY_SIMD_IS_ARM_FIXED_SVE
#define SPY_SIMD_DETECTED ::spy::_::simd_version::fixed_sve_
#elif (__ARM_FEATURE_SVE_BITS == 512)
#define SPY_SIMD_IS_ARM_FIXED_SVE
#define SPY_SIMD_DETECTED ::spy::_::simd_version::fixed_sve_
#elif (__ARM_FEATURE_SVE_BITS == 1024)
#define SPY_SIMD_IS_ARM_FIXED_SVE
#define SPY_SIMD_DETECTED ::spy::_::simd_version::fixed_sve_
#else
#error "[SPY] - No support for non-power of 2 SVE cardinals"
#endif
#endif
#endif

#if defined(__ARM_FEATURE_SVE2)
#define SPY_SIMD_IS_ARM_SVE2
#define SPY_SIMD_VENDOR ::spy::_::simd_isa::arm_sve_
#elif defined(__ARM_FEATURE_SVE)
#define SPY_SIMD_IS_ARM_SVE
#define SPY_SIMD_VENDOR ::spy::_::simd_isa::arm_sve_
#endif

#if !defined(SPY_SIMD_DETECTED) && defined(__aarch64__) && defined(__ARM_NEON)
#define SPY_SIMD_IS_ARM_ASIMD
#define SPY_SIMD_DETECTED ::spy::_::simd_version::asimd_
#endif

#if !defined(SPY_SIMD_DETECTED) && (defined(__ARM_NEON) || defined(__ARM_NEON__) || defined(_M_ARM))
#define SPY_SIMD_IS_ARM_NEON
#define SPY_SIMD_DETECTED ::spy::_::simd_version::neon_
#endif

#if defined(SPY_SIMD_DETECTED) && !defined(SPY_SIMD_VENDOR)
#define SPY_SIMD_IS_ARM
#define SPY_SIMD_VENDOR ::spy::_::simd_isa::arm_
#endif

#if defined(SPY_SIMD_IS_ARM_SVE2)
#define SPY_SIMD_SUPPORTS_SVE2
#endif

#if defined(SPY_SIMD_SUPPORTS_SVE2) || defined(SPY_SIMD_IS_ARM_SVE)
#define SPY_SIMD_SUPPORTS_SVE
#endif

#if defined(__aarch64__) && defined(__ARM_NEON)
#define SPY_SIMD_SUPPORTS_ASIMD
#endif

#if defined(SPY_SIMD_SUPPORTS_ASIMD) || defined(SPY_SIMD_SUPPORTS_SVE) ||                          \
    defined(SPY_SIMD_IS_ARM_NEON)
#define SPY_SIMD_SUPPORTS_NEON
#endif

namespace spy::supports::arm
{
#if defined(__ARM_FEATURE_BF16) || defined(__ARM_FEATURE_BF16_VECTOR_ARITHMETIC)
#define SPY_SIMD_SUPPORTS_ARM_BF16
  constexpr inline bool bf16_ = true;
#elif defined(SPY_DOXYGEN_INVOKED)
  //================================================================================================
  //! @ingroup spy_isa_supplemental
  //! @brief ARM bfloat16 availability indicator
  //!
  //! Evaluates to `true` when the optional FEAT_BF16 of Armv8.2-A is enabled, in AArch32 or AArch64
  //! (`__ARM_FEATURE_BF16` or `__ARM_FEATURE_BF16_VECTOR_ARITHMETIC`).
  //!
  //! `SPY_SIMD_SUPPORTS_ARM_BF16` is defined when the indicator is `true`.
  //!
  //! @groupheader{Example}
  //! @godbolt{samples/simd-additional.cpp}
  //================================================================================================
  constexpr inline bool bf16_ = _::implementation_defined {};
#else
  constexpr inline bool bf16_ = false;
#endif
}
