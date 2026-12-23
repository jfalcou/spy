//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <iostream>

#if defined SPY_STANDALONE
#include "spy.hpp"
#else
#include <spy/spy.hpp>
#endif

int main()
{
  std::cout << "OS                : " << spy::operating_system << std::endl;
  std::cout << "CPU Architecture  : " << spy::architecture << std::endl;
  std::cout << "SIMD Instructions : " << spy::simd_instruction_set << std::endl;
  std::cout << "Compiler          : " << spy::compiler << std::endl;
  std::cout << "libc version      : " << spy::libc << std::endl;
  std::cout << "libstd            : " << spy::stdlib << std::endl;
  std::cout << "C++ version       : " << spy::cpp_standard << std::endl;
}
