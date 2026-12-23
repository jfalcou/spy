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
  if constexpr(spy::simd_instruction_set == spy::x86_simd_)
  {
    std::cout << "This code is compiled with an x86 SIMD instruction set.\n";
  }

  if constexpr(spy::simd_instruction_set == spy::arm_simd_)
  {
    std::cout << "This code is compiled with the ARM NEON or ASIMD instruction set.\n";
  }

  if constexpr(spy::simd_instruction_set == spy::sve_simd_)
  {
    std::cout << "This code is compiled with an ARM SVE instruction set.\n";
  }

  if constexpr(spy::simd_instruction_set == spy::ppc_simd_)
  {
    std::cout << "This code is compiled with a PowerPC SIMD instruction set.\n";
  }

  if constexpr(spy::simd_instruction_set == spy::wasm_simd_)
  {
    std::cout << "This code is compiled with the WASM SIMD instruction set.\n";
  }

  if constexpr(spy::simd_instruction_set == spy::riscv_simd_)
  {
    std::cout << "This code is compiled with the RISC-V vector instruction set.\n";
  }
}
//! [snippet]
