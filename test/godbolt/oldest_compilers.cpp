//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <iostream>
#include <spy/spy.hpp>

#if defined(SPY_COMPILER_IS_UNKNOWN)
#error "The compiler is not detected"
#endif

int main()
{
  std::cout << spy::operating_system << '\n' << spy::architecture << '\n';
  std::cout << spy::compiler << '\n' << spy::cpp_standard << '\n';
  std::cout << spy::libc << '\n' << spy::stdlib << '\n' << spy::data_model << '\n';
  std::cout << spy::simd_instruction_set << '\n' << spy::accelerator << '\n';
}
