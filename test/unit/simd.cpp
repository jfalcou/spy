//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <spy/spy.hpp>
#include <tts/tts.hpp>

#include "text.hpp"

TTS_CASE("an SVE set compares above every NEON and ASIMD set")
{
  TTS_CONSTEXPR_EXPECT(spy::sve_ > spy::asimd_);
  TTS_CONSTEXPR_EXPECT(spy::sve2_ >= spy::neon_);
  TTS_CONSTEXPR_EXPECT(spy::asimd_ < spy::fixed_sve_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::asimd_ >= spy::sve_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::sve_ >= spy::avx2_);
};

TTS_CASE("a fixed-length RVV set compares above the scalable one")
{
  TTS_CONSTEXPR_EXPECT(spy::rvv_ < spy::fixed_rvv_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::fixed_rvv_ <= spy::rvv_);
};

TTS_CASE("a VSX set compares above the VMX sets up to its ISA level")
{
  TTS_CONSTEXPR_EXPECT(spy::vsx_2_06_ >= spy::vmx_2_06_);
  TTS_CONSTEXPR_EXPECT(spy::vmx_2_05_ < spy::vsx_2_06_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::vsx_2_06_ >= spy::vmx_2_07_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::vsx_2_06_ < spy::vmx_2_07_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::vsx_ >= spy::vmx_2_07_);
  TTS_CONSTEXPR_EXPECT(spy::vsx_3_01_ >= spy::vmx_3_01_);
};

TTS_CASE("a family marker is equivalent to every set of its family")
{
  TTS_CONSTEXPR_EXPECT(spy::avx2_ == spy::x86_simd_);
  TTS_CONSTEXPR_EXPECT(spy::avx2_ <= spy::x86_simd_);
  TTS_CONSTEXPR_EXPECT(spy::avx2_ >= spy::x86_simd_);
  TTS_CONSTEXPR_EXPECT(spy::x86_simd_ <= spy::avx2_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::avx2_ < spy::x86_simd_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::avx2_ > spy::x86_simd_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::neon_ >= spy::x86_simd_);
  TTS_CONSTEXPR_EXPECT(spy::sve_ > spy::arm_simd_);
  TTS_CONSTEXPR_EXPECT(spy::sve_ == spy::sve_simd_);
  TTS_CONSTEXPR_EXPECT(spy::fixed_sve_ == spy::sve_simd_);
  TTS_CONSTEXPR_EXPECT(spy::sve2_ == spy::sve_simd_);
  TTS_CONSTEXPR_EXPECT(spy::fixed_sve2_ == spy::sve_simd_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::asimd_ == spy::sve_simd_);
#if defined(SPY_SIMD_IS_ARM_SVE) || defined(SPY_SIMD_IS_ARM_SVE2)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set == spy::sve_simd_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::simd_instruction_set == spy::sve_simd_);
#endif
};

TTS_CASE("SPY_SIMD_SUPPORTS_* follows the order of the sets")
{
#if defined(SPY_SIMD_SUPPORTS_SSE)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set >= spy::sse1_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::simd_instruction_set >= spy::sse1_);
#endif
#if defined(SPY_SIMD_SUPPORTS_SSE2)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set >= spy::sse2_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::simd_instruction_set >= spy::sse2_);
#endif
#if defined(SPY_SIMD_SUPPORTS_SSE3)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set >= spy::sse3_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::simd_instruction_set >= spy::sse3_);
#endif
#if defined(SPY_SIMD_SUPPORTS_SSSE3)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set >= spy::ssse3_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::simd_instruction_set >= spy::ssse3_);
#endif
#if defined(SPY_SIMD_SUPPORTS_SSE4_1)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set >= spy::sse41_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::simd_instruction_set >= spy::sse41_);
#endif
#if defined(SPY_SIMD_SUPPORTS_SSE4_2)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set >= spy::sse42_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::simd_instruction_set >= spy::sse42_);
#endif
#if defined(SPY_SIMD_SUPPORTS_AVX)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set >= spy::avx_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::simd_instruction_set >= spy::avx_);
#endif
#if defined(SPY_SIMD_SUPPORTS_AVX2)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set >= spy::avx2_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::simd_instruction_set >= spy::avx2_);
#endif
#if defined(SPY_SIMD_SUPPORTS_AVX512)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set >= spy::avx512_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::simd_instruction_set >= spy::avx512_);
#endif
#if defined(SPY_SIMD_SUPPORTS_VMX)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set >= spy::vmx_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::simd_instruction_set >= spy::vmx_);
#endif
#if defined(SPY_SIMD_SUPPORTS_VMX_2_03)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set >= spy::vmx_2_03_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::simd_instruction_set >= spy::vmx_2_03_);
#endif
#if defined(SPY_SIMD_SUPPORTS_VMX_2_05)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set >= spy::vmx_2_05_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::simd_instruction_set >= spy::vmx_2_05_);
#endif
#if defined(SPY_SIMD_SUPPORTS_VMX_2_06)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set >= spy::vmx_2_06_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::simd_instruction_set >= spy::vmx_2_06_);
#endif
#if defined(SPY_SIMD_SUPPORTS_VMX_2_07)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set >= spy::vmx_2_07_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::simd_instruction_set >= spy::vmx_2_07_);
#endif
#if defined(SPY_SIMD_SUPPORTS_VMX_3_00)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set >= spy::vmx_3_00_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::simd_instruction_set >= spy::vmx_3_00_);
#endif
#if defined(SPY_SIMD_SUPPORTS_VMX_3_01)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set >= spy::vmx_3_01_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::simd_instruction_set >= spy::vmx_3_01_);
#endif
#if defined(SPY_SIMD_SUPPORTS_VSX)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set >= spy::vsx_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::simd_instruction_set >= spy::vsx_);
#endif
#if defined(SPY_SIMD_SUPPORTS_VSX_2_06)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set >= spy::vsx_2_06_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::simd_instruction_set >= spy::vsx_2_06_);
#endif
#if defined(SPY_SIMD_SUPPORTS_VSX_2_07)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set >= spy::vsx_2_07_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::simd_instruction_set >= spy::vsx_2_07_);
#endif
#if defined(SPY_SIMD_SUPPORTS_VSX_3_00)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set >= spy::vsx_3_00_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::simd_instruction_set >= spy::vsx_3_00_);
#endif
#if defined(SPY_SIMD_SUPPORTS_VSX_3_01)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set >= spy::vsx_3_01_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::simd_instruction_set >= spy::vsx_3_01_);
#endif
#if defined(SPY_SIMD_SUPPORTS_NEON)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set >= spy::neon_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::simd_instruction_set >= spy::neon_);
#endif
#if defined(SPY_SIMD_SUPPORTS_ASIMD)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set >= spy::asimd_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::simd_instruction_set >= spy::asimd_);
#endif
#if defined(SPY_SIMD_SUPPORTS_SVE)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set >= spy::sve_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::simd_instruction_set >= spy::sve_);
#endif
#if defined(SPY_SIMD_SUPPORTS_SVE2)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set >= spy::sve2_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::simd_instruction_set >= spy::sve2_);
#endif
#if defined(SPY_SIMD_SUPPORTS_RVV)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set >= spy::rvv_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::simd_instruction_set >= spy::rvv_);
#endif
};

TTS_CASE("undefined_simd_ is the set of a build without SIMD")
{
#if defined(SPY_SIMD_IS_UNKNOWN)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set == spy::undefined_simd_);
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set != spy::x86_simd_);
#else
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set != spy::undefined_simd_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::simd_instruction_set >= spy::undefined_simd_);
#endif
};

TTS_CASE("a set prints its family, its name, and its level or its width")
{
  TTS_EQUAL(spy_test::text(spy::undefined_simd_), "Undefined SIMD instruction set");
  TTS_EQUAL(spy_test::text(spy::x86_simd_), "X86 SIMD");
  TTS_EQUAL(spy_test::text(spy::ppc_simd_), "PPC SIMD");
  TTS_EQUAL(spy_test::text(spy::arm_simd_), "ARM SIMD");
  TTS_EQUAL(spy_test::text(spy::sve_simd_), "ARM SVE");
  TTS_EQUAL(spy_test::text(spy::wasm_simd_), "WASM SIMD");
  TTS_EQUAL(spy_test::text(spy::riscv_simd_), "RISC-V SIMD");
  TTS_EQUAL(spy_test::text(spy::neon_), "ARM NEON");
  TTS_EQUAL(spy_test::text(spy::sve_), "ARM SVE (scalable)");
  TTS_EQUAL(spy_test::text(spy::sve2_), "ARM SVE2 (scalable)");
  TTS_EQUAL(spy_test::text(spy::rvv_), "RISC-V RVV (scalable)");
  TTS_EQUAL(spy_test::text(spy::vmx_), "PPC VMX");
  TTS_EQUAL(spy_test::text(spy::vmx_2_07_), "PPC VMX with ISA v2.07");
  TTS_EQUAL(spy_test::text(spy::vsx_3_00_), "PPC VSX with ISA v3.0");
  TTS_EQUAL(spy_test::text(spy::vsx_3_01_), "PPC VSX with ISA v3.1");
#if defined(SPY_SIMD_SUPPORTS_FMA)
  TTS_EQUAL(spy_test::text(spy::avx2_), "X86 AVX2 (with FMA3 support)");
#else
  TTS_EQUAL(spy_test::text(spy::avx2_), "X86 AVX2");
#endif
};

TTS_CASE("a Power set reports the level of the instructions enabled")
{
  TTS_CONSTEXPR_EXPECT(spy::vmx_.width == 128);
#if defined(__VSX__) && defined(__POWER9_VECTOR__)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set >= spy::vsx_3_00_);
#elif defined(__VSX__) && defined(__POWER8_VECTOR__)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set == spy::vsx_2_07_);
#elif defined(__VSX__)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set == spy::vsx_2_06_);
#elif defined(__ALTIVEC__) && defined(_ARCH_PWR7)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set == spy::vmx_2_06_);
#elif defined(__ALTIVEC__) && !defined(_ARCH_PWR5)
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set == spy::vmx_);
#endif
};

#if defined(__ARM_FEATURE_SVE_BITS) && __ARM_FEATURE_SVE_BITS > 0
TTS_CASE("a fixed SVE set reports the vector length of -msve-vector-bits")
{
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set.has_fixed_cardinal());
  TTS_CONSTEXPR_EXPECT(spy::simd_instruction_set.width == __ARM_FEATURE_SVE_BITS);
};
#endif

TTS_CASE("the x86 indicators follow the compiler macros")
{
#if defined(__AVXVNNI__)
  TTS_CONSTEXPR_EXPECT(spy::supports::avxvnni_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::supports::avxvnni_);
#endif
#if defined(__GFNI__)
  TTS_CONSTEXPR_EXPECT(spy::supports::gfni_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::supports::gfni_);
#endif
#if defined(__VAES__)
  TTS_CONSTEXPR_EXPECT(spy::supports::vaes_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::supports::vaes_);
#endif
#if defined(__VPCLMULQDQ__)
  TTS_CONSTEXPR_EXPECT(spy::supports::vpclmulqdq_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::supports::vpclmulqdq_);
#endif
};

TTS_CASE("spy::supports::arm::bf16_ follows the ARM bfloat16 macros")
{
#if defined(__ARM_FEATURE_BF16) || defined(__ARM_FEATURE_BF16_VECTOR_ARITHMETIC)
  TTS_CONSTEXPR_EXPECT(spy::supports::arm::bf16_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::supports::arm::bf16_);
#endif
};
