//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <spy/spy.hpp>
#include <tts/tts.hpp>

namespace fp16 = spy::supports::fp16;

TTS_CASE("_Float16 compiles where the type is reported")
{
#if defined(SPY_SUPPORTS_FP16_TYPE)
  constexpr auto half = static_cast<_Float16>(1.5f);
  TTS_CONSTEXPR_EXPECT(static_cast<float>(half) == 1.5f);
#else
  TTS_CONSTEXPR_EXPECT_NOT(fp16::type);
#endif
};

TTS_CASE("fp16::scalar_ops and fp16::vector_conversion imply fp16::type")
{
  TTS_CONSTEXPR_EXPECT(fp16::type || !fp16::scalar_ops);
  TTS_CONSTEXPR_EXPECT(fp16::type || !fp16::vector_conversion);
  TTS_CONSTEXPR_EXPECT(fp16::vector_conversion || !fp16::vector_ops);
};

#if defined(__riscv)
TTS_CASE("the scalar arithmetic follows the extensions of the build")
{
#if defined(__riscv) && (defined(__riscv_zfh) || defined(__riscv_zhinx))
  TTS_CONSTEXPR_EXPECT(fp16::scalar_ops == fp16::type);
#elif defined(__riscv)
  TTS_CONSTEXPR_EXPECT_NOT(fp16::scalar_ops);
#endif
};
#endif

#if (defined(__FLT16_MANT_DIG__) && (defined(__AVX512F__) || defined(__F16C__))) ||                \
    (defined(__ARM_NEON_FP) && defined(__ARM_FP16_FORMAT_IEEE)) || defined(__aarch64__) ||         \
    defined(__ARM_FEATURE_MVE) || defined(__powerpc__) ||                                          \
    (defined(__SSE2__) && !defined(__F16C__) && !defined(__AVX512F__))
TTS_CASE("the packed conversions follow the extensions of the build")
{
#if defined(__AVX512F__) && defined(__FLT16_MANT_DIG__)
  TTS_CONSTEXPR_EXPECT(fp16::vector_conversion);
#endif
#if defined(__F16C__) && defined(__FLT16_MANT_DIG__)
  TTS_CONSTEXPR_EXPECT(fp16::vector_conversion);
#endif
#if defined(__ARM_NEON_FP) && defined(__ARM_FP16_FORMAT_IEEE)
  TTS_CONSTEXPR_EXPECT(fp16::vector_conversion == (fp16::type && (__ARM_NEON_FP & 2) != 0));
#endif
#if defined(__aarch64__) && defined(__ARM_NEON)
  TTS_CONSTEXPR_EXPECT(fp16::vector_conversion == fp16::type);
#elif defined(__aarch64__)
  TTS_CONSTEXPR_EXPECT_NOT(fp16::vector_conversion);
#endif
#if defined(__ARM_FEATURE_MVE)
  TTS_CONSTEXPR_EXPECT(fp16::vector_conversion == (fp16::type && (__ARM_FEATURE_MVE & 2) != 0));
  TTS_CONSTEXPR_EXPECT(fp16::vector_ops == (fp16::type && (__ARM_FEATURE_MVE & 2) != 0));
#endif
#if defined(__POWER9_VECTOR__)
  TTS_CONSTEXPR_EXPECT(fp16::vector_conversion == fp16::type);
#elif defined(__powerpc__)
  TTS_CONSTEXPR_EXPECT_NOT(fp16::vector_conversion);
#endif
#if defined(__SSE2__) && !defined(__F16C__) && !defined(__AVX512F__)
  TTS_CONSTEXPR_EXPECT_NOT(fp16::vector_conversion);
#endif
};
#endif
