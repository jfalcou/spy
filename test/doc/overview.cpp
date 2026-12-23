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
  std::cout << "Operating system: " << spy::operating_system << '\n';
  std::cout << "Architecture: " << spy::architecture << '\n';
  std::cout << "SIMD instruction set: " << spy::simd_instruction_set << '\n';
  std::cout << "Compiler: " << spy::compiler << '\n';
  std::cout << "C standard library: " << spy::libc << '\n';
  std::cout << "C++ standard library: " << spy::stdlib << '\n';
}
//! [snippet]
