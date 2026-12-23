//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#include <iostream>
#include <spy/spy.hpp>

int main()
{
  // x86
  if constexpr(spy::supports::f16c_) std::cout << "F16C is enabled.\n";
  if constexpr(spy::supports::fma_) std::cout << "FMA3 is enabled.\n";
  if constexpr(spy::supports::fma4_) std::cout << "FMA4 is enabled.\n";
  if constexpr(spy::supports::xop_) std::cout << "XOP is enabled.\n";
  if constexpr(spy::supports::avxvnni_) std::cout << "AVX-VNNI is enabled.\n";
  if constexpr(spy::supports::gfni_) std::cout << "GFNI is enabled.\n";
  if constexpr(spy::supports::vaes_) std::cout << "VAES is enabled.\n";
  if constexpr(spy::supports::vpclmulqdq_) std::cout << "VPCLMULQDQ is enabled.\n";

  // AVX-512 subsets
  if constexpr(spy::supports::avx512::bf16_) std::cout << "AVX-512 BF16 is enabled.\n";
  if constexpr(spy::supports::avx512::bitalg_) std::cout << "AVX-512 BITALG is enabled.\n";
  if constexpr(spy::supports::avx512::bw_) std::cout << "AVX-512 BW is enabled.\n";
  if constexpr(spy::supports::avx512::cd_) std::cout << "AVX-512 CD is enabled.\n";
  if constexpr(spy::supports::avx512::dq_) std::cout << "AVX-512 DQ is enabled.\n";
  if constexpr(spy::supports::avx512::er_) std::cout << "AVX-512 ER is enabled.\n";
  if constexpr(spy::supports::avx512::_4fmaps_) std::cout << "AVX-512 4FMAPS is enabled.\n";
  if constexpr(spy::supports::avx512::ifma_) std::cout << "AVX-512 IFMA is enabled.\n";
  if constexpr(spy::supports::avx512::pf_) std::cout << "AVX-512 PF is enabled.\n";
  if constexpr(spy::supports::avx512::popcntdq_) std::cout << "AVX-512 VPOPCNTDQ is enabled.\n";
  if constexpr(spy::supports::avx512::vbmi_) std::cout << "AVX-512 VBMI is enabled.\n";
  if constexpr(spy::supports::avx512::vbmi2_) std::cout << "AVX-512 VBMI2 is enabled.\n";
  if constexpr(spy::supports::avx512::vl_) std::cout << "AVX-512 VL is enabled.\n";
  if constexpr(spy::supports::avx512::vnni_) std::cout << "AVX-512 VNNI is enabled.\n";
  if constexpr(spy::supports::avx512::vnniw_) std::cout << "AVX-512 4VNNIW is enabled.\n";
  if constexpr(spy::supports::avx512::vp2intersect_)
    std::cout << "AVX-512 VP2INTERSECT is enabled.\n";

  // ARM
  if constexpr(spy::supports::arm::bf16_) std::cout << "ARM BF16 is enabled.\n";
}
//! [snippet]
