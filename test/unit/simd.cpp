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
  std::cout << "== an SVE set compares above every NEON and ASIMD set\n";
  {
    SPY_ASSERT("sve_ > asimd_", spy::sve_ > spy::asimd_);
    SPY_ASSERT("sve2_ >= neon_", spy::sve2_ >= spy::neon_);
    SPY_ASSERT("asimd_ < fixed_sve_", spy::asimd_ < spy::fixed_sve_);
    SPY_ASSERT("asimd_ >= sve_ is false", !(spy::asimd_ >= spy::sve_));
    SPY_ASSERT("sve_ is not avx2_", !(spy::sve_ >= spy::avx2_));
  }

  std::cout << "== a fixed-length RVV set compares above the scalable one\n";
  {
    SPY_ASSERT("rvv_ < fixed_rvv_", spy::rvv_ < spy::fixed_rvv_);
    SPY_ASSERT("fixed_rvv_ <= rvv_ is false", !(spy::fixed_rvv_ <= spy::rvv_));
  }

  std::cout << "== a VSX set compares above the VMX of its level and below\n";
  {
    SPY_ASSERT("vsx_2_06_ >= vmx_2_06_", spy::vsx_2_06_ >= spy::vmx_2_06_);
    SPY_ASSERT("vmx_2_05_ < vsx_2_06_", spy::vmx_2_05_ < spy::vsx_2_06_);
    SPY_ASSERT("vsx_2_06_ >= vmx_2_07_ is false", !(spy::vsx_2_06_ >= spy::vmx_2_07_));
    SPY_ASSERT("vsx_2_06_ < vmx_2_07_ is false", !(spy::vsx_2_06_ < spy::vmx_2_07_));
    SPY_ASSERT("vsx_ >= vmx_2_07_ is false", !(spy::vsx_ >= spy::vmx_2_07_));
    SPY_ASSERT("vsx_3_01_ >= vmx_3_01_", spy::vsx_3_01_ >= spy::vmx_3_01_);
  }

  std::cout << "== a family marker is equivalent to every set of its family\n";
  {
    SPY_ASSERT("avx2_ == x86_simd_", spy::avx2_ == spy::x86_simd_);
    SPY_ASSERT("avx2_ <= x86_simd_", spy::avx2_ <= spy::x86_simd_);
    SPY_ASSERT("avx2_ >= x86_simd_", spy::avx2_ >= spy::x86_simd_);
    SPY_ASSERT("x86_simd_ <= avx2_", spy::x86_simd_ <= spy::avx2_);
    SPY_ASSERT("avx2_ < x86_simd_ is false", !(spy::avx2_ < spy::x86_simd_));
    SPY_ASSERT("avx2_ > x86_simd_ is false", !(spy::avx2_ > spy::x86_simd_));
    SPY_ASSERT("neon_ is not a x86 set", !(spy::neon_ >= spy::x86_simd_));
    SPY_ASSERT("sve_ > arm_simd_", spy::sve_ > spy::arm_simd_);
    SPY_ASSERT("sve_ == sve_simd_", spy::sve_ == spy::sve_simd_);
    SPY_ASSERT("fixed_sve_ == sve_simd_", spy::fixed_sve_ == spy::sve_simd_);
    SPY_ASSERT("sve2_ == sve_simd_", spy::sve2_ == spy::sve_simd_);
    SPY_ASSERT("fixed_sve2_ == sve_simd_", spy::fixed_sve2_ == spy::sve_simd_);
    SPY_ASSERT("asimd_ is not an SVE set", !(spy::asimd_ == spy::sve_simd_));
#if defined(SPY_SIMD_IS_ARM_SVE) || defined(SPY_SIMD_IS_ARM_SVE2)
    SPY_ASSERT("sve_simd_ is detected", spy::simd_instruction_set == spy::sve_simd_);
#else
    SPY_ASSERT("sve_simd_ is not detected", !(spy::simd_instruction_set == spy::sve_simd_));
#endif
  }

  std::cout << "== SPY_SIMD_SUPPORTS_* follows the order of the sets\n";
  {
#if defined(SPY_SIMD_SUPPORTS_SSE)
    SPY_ASSERT("SPY_SIMD_SUPPORTS_SSE", spy::simd_instruction_set >= spy::sse1_);
#else
    SPY_ASSERT("SPY_SIMD_SUPPORTS_SSE", !(spy::simd_instruction_set >= spy::sse1_));
#endif
#if defined(SPY_SIMD_SUPPORTS_SSE2)
    SPY_ASSERT("SPY_SIMD_SUPPORTS_SSE2", spy::simd_instruction_set >= spy::sse2_);
#else
    SPY_ASSERT("SPY_SIMD_SUPPORTS_SSE2", !(spy::simd_instruction_set >= spy::sse2_));
#endif
#if defined(SPY_SIMD_SUPPORTS_SSE3)
    SPY_ASSERT("SPY_SIMD_SUPPORTS_SSE3", spy::simd_instruction_set >= spy::sse3_);
#else
    SPY_ASSERT("SPY_SIMD_SUPPORTS_SSE3", !(spy::simd_instruction_set >= spy::sse3_));
#endif
#if defined(SPY_SIMD_SUPPORTS_SSSE3)
    SPY_ASSERT("SPY_SIMD_SUPPORTS_SSSE3", spy::simd_instruction_set >= spy::ssse3_);
#else
    SPY_ASSERT("SPY_SIMD_SUPPORTS_SSSE3", !(spy::simd_instruction_set >= spy::ssse3_));
#endif
#if defined(SPY_SIMD_SUPPORTS_SSE4_1)
    SPY_ASSERT("SPY_SIMD_SUPPORTS_SSE4_1", spy::simd_instruction_set >= spy::sse41_);
#else
    SPY_ASSERT("SPY_SIMD_SUPPORTS_SSE4_1", !(spy::simd_instruction_set >= spy::sse41_));
#endif
#if defined(SPY_SIMD_SUPPORTS_SSE4_2)
    SPY_ASSERT("SPY_SIMD_SUPPORTS_SSE4_2", spy::simd_instruction_set >= spy::sse42_);
#else
    SPY_ASSERT("SPY_SIMD_SUPPORTS_SSE4_2", !(spy::simd_instruction_set >= spy::sse42_));
#endif
#if defined(SPY_SIMD_SUPPORTS_AVX)
    SPY_ASSERT("SPY_SIMD_SUPPORTS_AVX", spy::simd_instruction_set >= spy::avx_);
#else
    SPY_ASSERT("SPY_SIMD_SUPPORTS_AVX", !(spy::simd_instruction_set >= spy::avx_));
#endif
#if defined(SPY_SIMD_SUPPORTS_AVX2)
    SPY_ASSERT("SPY_SIMD_SUPPORTS_AVX2", spy::simd_instruction_set >= spy::avx2_);
#else
    SPY_ASSERT("SPY_SIMD_SUPPORTS_AVX2", !(spy::simd_instruction_set >= spy::avx2_));
#endif
#if defined(SPY_SIMD_SUPPORTS_AVX512)
    SPY_ASSERT("SPY_SIMD_SUPPORTS_AVX512", spy::simd_instruction_set >= spy::avx512_);
#else
    SPY_ASSERT("SPY_SIMD_SUPPORTS_AVX512", !(spy::simd_instruction_set >= spy::avx512_));
#endif
#if defined(SPY_SIMD_SUPPORTS_VMX)
    SPY_ASSERT("SPY_SIMD_SUPPORTS_VMX", spy::simd_instruction_set >= spy::vmx_);
#else
    SPY_ASSERT("SPY_SIMD_SUPPORTS_VMX", !(spy::simd_instruction_set >= spy::vmx_));
#endif
#if defined(SPY_SIMD_SUPPORTS_VMX_2_03)
    SPY_ASSERT("SPY_SIMD_SUPPORTS_VMX_2_03", spy::simd_instruction_set >= spy::vmx_2_03_);
#else
    SPY_ASSERT("SPY_SIMD_SUPPORTS_VMX_2_03", !(spy::simd_instruction_set >= spy::vmx_2_03_));
#endif
#if defined(SPY_SIMD_SUPPORTS_VMX_2_05)
    SPY_ASSERT("SPY_SIMD_SUPPORTS_VMX_2_05", spy::simd_instruction_set >= spy::vmx_2_05_);
#else
    SPY_ASSERT("SPY_SIMD_SUPPORTS_VMX_2_05", !(spy::simd_instruction_set >= spy::vmx_2_05_));
#endif
#if defined(SPY_SIMD_SUPPORTS_VMX_2_06)
    SPY_ASSERT("SPY_SIMD_SUPPORTS_VMX_2_06", spy::simd_instruction_set >= spy::vmx_2_06_);
#else
    SPY_ASSERT("SPY_SIMD_SUPPORTS_VMX_2_06", !(spy::simd_instruction_set >= spy::vmx_2_06_));
#endif
#if defined(SPY_SIMD_SUPPORTS_VMX_2_07)
    SPY_ASSERT("SPY_SIMD_SUPPORTS_VMX_2_07", spy::simd_instruction_set >= spy::vmx_2_07_);
#else
    SPY_ASSERT("SPY_SIMD_SUPPORTS_VMX_2_07", !(spy::simd_instruction_set >= spy::vmx_2_07_));
#endif
#if defined(SPY_SIMD_SUPPORTS_VMX_3_00)
    SPY_ASSERT("SPY_SIMD_SUPPORTS_VMX_3_00", spy::simd_instruction_set >= spy::vmx_3_00_);
#else
    SPY_ASSERT("SPY_SIMD_SUPPORTS_VMX_3_00", !(spy::simd_instruction_set >= spy::vmx_3_00_));
#endif
#if defined(SPY_SIMD_SUPPORTS_VMX_3_01)
    SPY_ASSERT("SPY_SIMD_SUPPORTS_VMX_3_01", spy::simd_instruction_set >= spy::vmx_3_01_);
#else
    SPY_ASSERT("SPY_SIMD_SUPPORTS_VMX_3_01", !(spy::simd_instruction_set >= spy::vmx_3_01_));
#endif
#if defined(SPY_SIMD_SUPPORTS_VSX)
    SPY_ASSERT("SPY_SIMD_SUPPORTS_VSX", spy::simd_instruction_set >= spy::vsx_);
#else
    SPY_ASSERT("SPY_SIMD_SUPPORTS_VSX", !(spy::simd_instruction_set >= spy::vsx_));
#endif
#if defined(SPY_SIMD_SUPPORTS_VSX_2_06)
    SPY_ASSERT("SPY_SIMD_SUPPORTS_VSX_2_06", spy::simd_instruction_set >= spy::vsx_2_06_);
#else
    SPY_ASSERT("SPY_SIMD_SUPPORTS_VSX_2_06", !(spy::simd_instruction_set >= spy::vsx_2_06_));
#endif
#if defined(SPY_SIMD_SUPPORTS_VSX_2_07)
    SPY_ASSERT("SPY_SIMD_SUPPORTS_VSX_2_07", spy::simd_instruction_set >= spy::vsx_2_07_);
#else
    SPY_ASSERT("SPY_SIMD_SUPPORTS_VSX_2_07", !(spy::simd_instruction_set >= spy::vsx_2_07_));
#endif
#if defined(SPY_SIMD_SUPPORTS_VSX_3_00)
    SPY_ASSERT("SPY_SIMD_SUPPORTS_VSX_3_00", spy::simd_instruction_set >= spy::vsx_3_00_);
#else
    SPY_ASSERT("SPY_SIMD_SUPPORTS_VSX_3_00", !(spy::simd_instruction_set >= spy::vsx_3_00_));
#endif
#if defined(SPY_SIMD_SUPPORTS_VSX_3_01)
    SPY_ASSERT("SPY_SIMD_SUPPORTS_VSX_3_01", spy::simd_instruction_set >= spy::vsx_3_01_);
#else
    SPY_ASSERT("SPY_SIMD_SUPPORTS_VSX_3_01", !(spy::simd_instruction_set >= spy::vsx_3_01_));
#endif
#if defined(SPY_SIMD_SUPPORTS_NEON)
    SPY_ASSERT("SPY_SIMD_SUPPORTS_NEON", spy::simd_instruction_set >= spy::neon_);
#else
    SPY_ASSERT("SPY_SIMD_SUPPORTS_NEON", !(spy::simd_instruction_set >= spy::neon_));
#endif
#if defined(SPY_SIMD_SUPPORTS_ASIMD)
    SPY_ASSERT("SPY_SIMD_SUPPORTS_ASIMD", spy::simd_instruction_set >= spy::asimd_);
#else
    SPY_ASSERT("SPY_SIMD_SUPPORTS_ASIMD", !(spy::simd_instruction_set >= spy::asimd_));
#endif
#if defined(SPY_SIMD_SUPPORTS_SVE)
    SPY_ASSERT("SPY_SIMD_SUPPORTS_SVE", spy::simd_instruction_set >= spy::sve_);
#else
    SPY_ASSERT("SPY_SIMD_SUPPORTS_SVE", !(spy::simd_instruction_set >= spy::sve_));
#endif
#if defined(SPY_SIMD_SUPPORTS_SVE2)
    SPY_ASSERT("SPY_SIMD_SUPPORTS_SVE2", spy::simd_instruction_set >= spy::sve2_);
#else
    SPY_ASSERT("SPY_SIMD_SUPPORTS_SVE2", !(spy::simd_instruction_set >= spy::sve2_));
#endif
#if defined(SPY_SIMD_SUPPORTS_RVV)
    SPY_ASSERT("SPY_SIMD_SUPPORTS_RVV", spy::simd_instruction_set >= spy::rvv_);
#else
    SPY_ASSERT("SPY_SIMD_SUPPORTS_RVV", !(spy::simd_instruction_set >= spy::rvv_));
#endif
  }

  std::cout << "== undefined_simd_ is the set of a build without SIMD\n";
  {
#if defined(SPY_SIMD_IS_UNKNOWN)
    SPY_ASSERT("no set is detected", spy::simd_instruction_set == spy::undefined_simd_);
    SPY_ASSERT("no family is detected", spy::simd_instruction_set != spy::x86_simd_);
#else
    SPY_ASSERT("a set is detected", spy::simd_instruction_set != spy::undefined_simd_);
    SPY_ASSERT("a set is unordered with undefined_simd_",
               !(spy::simd_instruction_set >= spy::undefined_simd_));
#endif
  }

  std::cout << "== a set prints its family, its name, and its level or its width\n";
  {
    spy::expect_name(spy::undefined_simd_, "Undefined SIMD instruction set");
    spy::expect_name(spy::x86_simd_, "X86 SIMD");
    spy::expect_name(spy::ppc_simd_, "PPC SIMD");
    spy::expect_name(spy::arm_simd_, "ARM SIMD");
    spy::expect_name(spy::sve_simd_, "ARM SVE");
    spy::expect_name(spy::wasm_simd_, "WASM SIMD");
    spy::expect_name(spy::riscv_simd_, "RISC-V SIMD");
    spy::expect_name(spy::neon_, "ARM NEON");
    spy::expect_name(spy::sve_, "ARM SVE (scalable)");
    spy::expect_name(spy::sve2_, "ARM SVE2 (scalable)");
    spy::expect_name(spy::rvv_, "RISC-V RVV (scalable)");
    spy::expect_name(spy::vmx_, "PPC VMX");
    spy::expect_name(spy::vmx_2_07_, "PPC VMX with ISA v2.07");
    spy::expect_name(spy::vsx_3_00_, "PPC VSX with ISA v3.0");
    spy::expect_name(spy::vsx_3_01_, "PPC VSX with ISA v3.1");
#if defined(SPY_SIMD_SUPPORTS_FMA)
    spy::expect_name(spy::avx2_, "X86 AVX2 (with FMA3 support)");
#else
    spy::expect_name(spy::avx2_, "X86 AVX2");
#endif
  }

  std::cout << "== a Power set reports the level of the instructions enabled\n";
  {
    SPY_ASSERT("vmx_ has registers of 128 bits", spy::vmx_.width == 128);
#if defined(__VSX__) && defined(__POWER9_VECTOR__)
    SPY_ASSERT("the level is at least 3.0", spy::simd_instruction_set >= spy::vsx_3_00_);
#elif defined(__VSX__) && defined(__POWER8_VECTOR__)
    SPY_ASSERT("the level is 2.07", spy::simd_instruction_set == spy::vsx_2_07_);
#elif defined(__VSX__)
    SPY_ASSERT("the level is 2.06", spy::simd_instruction_set == spy::vsx_2_06_);
#elif defined(__ALTIVEC__) && defined(_ARCH_PWR7)
    SPY_ASSERT("the level without VSX is 2.06", spy::simd_instruction_set == spy::vmx_2_06_);
#elif defined(__ALTIVEC__) && !defined(_ARCH_PWR5)
    SPY_ASSERT("a VMX set before ISA 2.03 has no level", spy::simd_instruction_set == spy::vmx_);
#endif
  }

  std::cout << "== a fixed SVE set reports the width of the build\n";
  {
#if defined(__ARM_FEATURE_SVE_BITS) && __ARM_FEATURE_SVE_BITS > 0
    SPY_ASSERT("the width is fixed", spy::simd_instruction_set.has_fixed_cardinal());
    SPY_ASSERT("the width is the one of the build",
               spy::simd_instruction_set.width == __ARM_FEATURE_SVE_BITS);
#endif
  }

  std::cout << "== the x86 indicators follow the macros of the compiler\n";
  {
#if defined(__AVXVNNI__)
    SPY_ASSERT("avxvnni_ is enabled", spy::supports::avxvnni_);
#else
    SPY_ASSERT("avxvnni_ is not enabled", !spy::supports::avxvnni_);
#endif
#if defined(__GFNI__)
    SPY_ASSERT("gfni_ is enabled", spy::supports::gfni_);
#else
    SPY_ASSERT("gfni_ is not enabled", !spy::supports::gfni_);
#endif
#if defined(__VAES__)
    SPY_ASSERT("vaes_ is enabled", spy::supports::vaes_);
#else
    SPY_ASSERT("vaes_ is not enabled", !spy::supports::vaes_);
#endif
#if defined(__VPCLMULQDQ__)
    SPY_ASSERT("vpclmulqdq_ is enabled", spy::supports::vpclmulqdq_);
#else
    SPY_ASSERT("vpclmulqdq_ is not enabled", !spy::supports::vpclmulqdq_);
#endif
  }

  std::cout << "== spy::supports::arm::bf16_ follows the bfloat16 macros of ARM\n";
  {
#if defined(__ARM_FEATURE_BF16) || defined(__ARM_FEATURE_BF16_VECTOR_ARITHMETIC)
    SPY_ASSERT("bf16_ is enabled", spy::supports::arm::bf16_);
#else
    SPY_ASSERT("bf16_ is not enabled", !spy::supports::arm::bf16_);
#endif
  }

  std::cout << "Supported SIMD instructions set: " << spy::simd_instruction_set << std::endl;
  std::cout << "Supported SIMD instructions set: " << typeid(spy::simd_instruction_set).name()
            << std::endl;
  std::cout << "Check that X86 SIMD extension detection is correct: " << std::endl;
  {
    std::cout << "X86 SIMD status: " << std::boolalpha
              << (spy::simd_instruction_set == spy::x86_simd_) << std::endl;
    std::cout << "SSE1     status: " << std::boolalpha << (spy::simd_instruction_set >= spy::sse1_)
              << std::endl;
    std::cout << "SSE2     status: " << std::boolalpha << (spy::simd_instruction_set >= spy::sse2_)
              << std::endl;
    std::cout << "SSE3     status: " << std::boolalpha << (spy::simd_instruction_set >= spy::sse3_)
              << std::endl;
    std::cout << "SSE4.1   status: " << std::boolalpha << (spy::simd_instruction_set >= spy::sse41_)
              << std::endl;
    std::cout << "SSE4.2   status: " << std::boolalpha << (spy::simd_instruction_set >= spy::sse42_)
              << std::endl;
    std::cout << "AVX      status: " << std::boolalpha << (spy::simd_instruction_set >= spy::avx_)
              << std::endl;
    std::cout << "AVX2     status: " << std::boolalpha << (spy::simd_instruction_set >= spy::avx2_)
              << std::endl;
    std::cout << "FMA3    support: " << std::boolalpha << (spy::supports::fma_) << std::endl;
    std::cout << "FMA4    support: " << std::boolalpha << (spy::supports::fma4_) << std::endl;
    std::cout << "XOP     support: " << std::boolalpha << (spy::supports::xop_) << std::endl;
    std::cout << "AVX512   status: " << std::boolalpha
              << (spy::simd_instruction_set >= spy::avx512_) << std::endl;
    std::cout << "|-BW          support: " << std::boolalpha << (spy::supports::avx512::bw_)
              << std::endl;
    std::cout << "|-CD          support: " << std::boolalpha << (spy::supports::avx512::cd_)
              << std::endl;
    std::cout << "|-DQ          support: " << std::boolalpha << (spy::supports::avx512::dq_)
              << std::endl;
    std::cout << "|-ER          support: " << std::boolalpha << (spy::supports::avx512::er_)
              << std::endl;
    std::cout << "|-IFMA        support: " << std::boolalpha << (spy::supports::avx512::ifma_)
              << std::endl;
    std::cout << "|-PF          support: " << std::boolalpha << (spy::supports::avx512::pf_)
              << std::endl;
    std::cout << "|-VL          support: " << std::boolalpha << (spy::supports::avx512::vl_)
              << std::endl;
    std::cout << "|-POPCNTDQ    support: " << std::boolalpha << (spy::supports::avx512::popcntdq_)
              << std::endl;
    std::cout << "|-4FMAPS      support: " << std::boolalpha << (spy::supports::avx512::_4fmaps_)
              << std::endl;
    std::cout << "|-VNNIW       support: " << std::boolalpha << (spy::supports::avx512::vnniw_)
              << std::endl;
    std::cout << "|-VBMI        support: " << std::boolalpha << (spy::supports::avx512::vbmi_)
              << std::endl;
    std::cout << "|-BF16        support: " << std::boolalpha << (spy::supports::avx512::bf16_)
              << std::endl;
    std::cout << "|-BITALG      support: " << std::boolalpha << (spy::supports::avx512::bitalg_)
              << std::endl;
    std::cout << "|-VBMI2       support: " << std::boolalpha << (spy::supports::avx512::vbmi2_)
              << std::endl;
    std::cout << "|-VNNI        support: " << std::boolalpha << (spy::supports::avx512::vnni_)
              << std::endl;
    std::cout << "|-VP2INTERSECT support: " << std::boolalpha
              << (spy::supports::avx512::vp2intersect_) << std::endl;
  }
  std::cout << std::endl;

  std::cout << "Check that ARM SIMD extension detection is correct: " << std::endl;
  {
    std::cout << "ARM SIMD status: " << std::boolalpha
              << (spy::simd_instruction_set == spy::arm_simd_) << std::endl;
    std::cout << "NEON     status: " << std::boolalpha << (spy::simd_instruction_set >= spy::neon_)
              << std::endl;
    std::cout << "ASIMD    status: " << std::boolalpha << (spy::simd_instruction_set >= spy::asimd_)
              << std::endl;

    std::cout << "BF16    support: " << std::boolalpha << (spy::supports::arm::bf16_) << std::endl;

    std::cout << "SVE          status: " << std::boolalpha
              << (spy::simd_instruction_set == spy::sve_) << std::endl;
    std::cout << "SVE (fixed)  status: " << std::boolalpha
              << (spy::simd_instruction_set == spy::fixed_sve_) << std::endl;
    std::cout << "SVE2         status: " << std::boolalpha
              << (spy::simd_instruction_set == spy::sve2_) << std::endl;
    std::cout << "SVE2 (fixed) status: " << std::boolalpha
              << (spy::simd_instruction_set == spy::fixed_sve2_) << std::endl;
    if constexpr(spy::simd_instruction_set >= spy::sve_)
    {
      if constexpr(spy::simd_instruction_set.has_fixed_cardinal())
      {
        std::cout << "SVE register size: " << spy::simd_instruction_set.width << " bits"
                  << std::endl;
      }
    }
  }
  std::cout << std::endl;

  std::cout << "Check that PPC SIMD extension detection is correct: " << std::endl;
  {
    std::cout << "PPC SIMD status: " << std::boolalpha
              << (spy::simd_instruction_set == spy::ppc_simd_) << std::endl;
    std::cout << "VMX (Any ISA)   status: " << std::boolalpha
              << (spy::simd_instruction_set >= spy::vmx_) << std::endl;
    std::cout << " |- ISA v2.03 support : " << std::boolalpha
              << (spy::simd_instruction_set >= spy::vmx_2_03_) << std::endl;
    std::cout << " |- ISA v2.05 support : " << std::boolalpha
              << (spy::simd_instruction_set >= spy::vmx_2_05_) << std::endl;
    std::cout << " |- ISA v2.06 support : " << std::boolalpha
              << (spy::simd_instruction_set >= spy::vmx_2_06_) << std::endl;
    std::cout << " |- ISA v2.07 support : " << std::boolalpha
              << (spy::simd_instruction_set >= spy::vmx_2_07_) << std::endl;
    std::cout << " |- ISA v3.00 support : " << std::boolalpha
              << (spy::simd_instruction_set >= spy::vmx_3_00_) << std::endl;
    std::cout << " |- ISA v3.01 support : " << std::boolalpha
              << (spy::simd_instruction_set >= spy::vmx_3_01_) << std::endl;
    std::cout << "VSX (Any ISA)   status: " << std::boolalpha
              << (spy::simd_instruction_set >= spy::vsx_) << std::endl;
    std::cout << " |- ISA v2.06 support : " << std::boolalpha
              << (spy::simd_instruction_set >= spy::vsx_2_06_) << std::endl;
    std::cout << " |- ISA v2.07 support : " << std::boolalpha
              << (spy::simd_instruction_set >= spy::vsx_2_07_) << std::endl;
    std::cout << " |- ISA v3.00 support : " << std::boolalpha
              << (spy::simd_instruction_set >= spy::vsx_3_00_) << std::endl;
    std::cout << " |- ISA v3.01 support : " << std::boolalpha
              << (spy::simd_instruction_set >= spy::vsx_3_01_) << std::endl;
  }
  std::cout << std::endl;

  std::cout << "Check that WASM SIMD extension detection is correct: " << std::endl;
  {
    std::cout << "WASM     status: " << std::boolalpha
              << (spy::simd_instruction_set == spy::wasm_simd_) << std::endl;
    std::cout << "SIMD128  status: " << std::boolalpha
              << (spy::simd_instruction_set >= spy::simd128_) << std::endl;
  }
  std::cout << std::endl;

  std::cout << "Check that RISC-V SIMD extension detection is correct: " << std::endl;
  {
    std::cout << "RISC-V      status: " << std::boolalpha
              << (spy::simd_instruction_set == spy::riscv_simd_) << std::endl;
    std::cout << "RVV         status: " << std::boolalpha
              << (spy::simd_instruction_set >= spy::rvv_) << std::endl;
    std::cout << "RVV (fixed) status: " << std::boolalpha
              << (spy::simd_instruction_set >= spy::fixed_rvv_) << std::endl;
    if constexpr(spy::simd_instruction_set >= spy::rvv_)
    {
      if constexpr(spy::simd_instruction_set.has_fixed_cardinal())
      {
        std::cout << "RVV register size: " << spy::simd_instruction_set.width << " bits"
                  << std::endl;
      }
    }
  }
  std::cout << std::endl;
}

#if ((defined(__aarch64__) && defined(__ARM_NEON)) || defined(_M_ARM64)) &&                        \
    !defined(SPY_SIMD_SUPPORTS_ASIMD)
#error "SPY_SIMD_SUPPORTS_ASIMD is missing on an AArch64 build with Advanced SIMD"
#endif
