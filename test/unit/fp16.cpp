//==================================================================================================
/**
  SPY - C++ Information Broker
  Copyright : SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
**/
//==================================================================================================
#include <iostream>
#include <spy/spy.hpp>

#include "assert.hpp"

int main()
{
  namespace fp16 = spy::supports::fp16;

  std::cout << "== _Float16 compiles where the type is reported\n";
  {
#if defined(SPY_SUPPORTS_FP16_TYPE)
    constexpr auto half = static_cast<_Float16>(1.5f);
    SPY_ASSERT("_Float16 converts to float", static_cast<float>(half) == 1.5f);
#else
    SPY_ASSERT("type is false", !fp16::type);
#endif
  }

  std::cout << "== the other indicators require the type\n";
  {
    SPY_ASSERT("scalar_ops requires type", fp16::type || !fp16::scalar_ops);
    SPY_ASSERT("vector_conversion requires type", fp16::type || !fp16::vector_conversion);
    SPY_ASSERT("vector_ops requires vector_conversion",
               fp16::vector_conversion || !fp16::vector_ops);
  }

  std::cout << "== the scalar arithmetic follows the extensions of the build\n";
  {
#if defined(__riscv) && (defined(__riscv_zfh) || defined(__riscv_zhinx))
    SPY_ASSERT("Zfh and Zhinx have the scalar arithmetic", fp16::scalar_ops == fp16::type);
#elif defined(__riscv)
    SPY_ASSERT("RISC-V without Zfh and Zhinx has none", !fp16::scalar_ops);
#endif
  }

  std::cout << "== the packed conversions follow the extensions of the build\n";
  {
#if defined(__AVX512F__) && defined(__FLT16_MANT_DIG__)
    SPY_ASSERT("AVX-512F has the conversions", fp16::vector_conversion);
#endif
#if defined(__F16C__) && defined(__FLT16_MANT_DIG__)
    SPY_ASSERT("F16C has the conversions", fp16::vector_conversion);
#endif
#if defined(__ARM_NEON_FP) && defined(__ARM_FP16_FORMAT_IEEE)
    SPY_ASSERT("bit 1 of __ARM_NEON_FP marks the conversions",
               fp16::vector_conversion == (fp16::type && (__ARM_NEON_FP & 2) != 0));
#endif
#if defined(__aarch64__) && defined(__ARM_NEON)
    SPY_ASSERT("Advanced SIMD has the conversions", fp16::vector_conversion == fp16::type);
#elif defined(__aarch64__)
    SPY_ASSERT("AArch64 without Advanced SIMD has none", !fp16::vector_conversion);
#endif
#if defined(__ARM_FEATURE_MVE)
    SPY_ASSERT("bit 1 of __ARM_FEATURE_MVE marks the conversions",
               fp16::vector_conversion == (fp16::type && (__ARM_FEATURE_MVE & 2) != 0));
    SPY_ASSERT("bit 1 of __ARM_FEATURE_MVE marks the arithmetic",
               fp16::vector_ops == (fp16::type && (__ARM_FEATURE_MVE & 2) != 0));
#endif
#if defined(__POWER9_VECTOR__)
    SPY_ASSERT("Power ISA 3.0 has the conversions", fp16::vector_conversion == fp16::type);
#elif defined(__powerpc__)
    SPY_ASSERT("Power before ISA 3.0 has none", !fp16::vector_conversion);
#endif
#if defined(__SSE2__) && !defined(__F16C__) && !defined(__AVX512F__)
    SPY_ASSERT("SSE2 alone has no conversion", !fp16::vector_conversion);
#endif
  }
}
