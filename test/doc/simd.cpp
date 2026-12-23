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
  std::cout << spy::simd_instruction_set << "\n";

  if constexpr(spy::simd_instruction_set == spy::avx_)
  {
    std::cout << "This code is compiled with the AVX instruction set.\n";
  }

  if constexpr(spy::simd_instruction_set >= spy::sse41_)
  {
    std::cout << "This code is compiled with SSE4.1 or a higher set.\n";
  }

  if constexpr(spy::simd_instruction_set <= spy::sse2_)
  {
    std::cout << "This code is compiled with SSE2 at most.\n";
  }

  std::cout << "Register size: " << spy::simd_instruction_set.width << " bits\n";
}
//! [snippet]
