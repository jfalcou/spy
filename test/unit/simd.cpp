//==================================================================================================
/**
  SPY - C++ Informations Broker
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

#if defined(__aarch64__) && defined(__ARM_NEON) && !defined(SPY_SIMD_SUPPORTS_ASIMD)
#error "SPY_SIMD_SUPPORTS_ASIMD is missing on an AArch64 build with Advanced SIMD"
#endif
