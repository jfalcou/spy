//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#include <spy/spy.hpp>

#include <iostream>

int main()
{
  std::cout << "This code is compiled with " << spy::cpp_standard << ".\n";

  using namespace spy::literal;
  if constexpr(spy::cpp_standard == 20_cpp) std::cout << "This code is compiled with C++20.\n";
  if constexpr(spy::cpp_standard == 20) std::cout << "This code is compiled with C++20.\n";
  if constexpr(spy::cpp_standard >= 23_cpp)
    std::cout << "This code is compiled with C++23 or later.\n";
  if constexpr(spy::cpp_standard >= 23) std::cout << "This code is compiled with C++23 or later.\n";
}
//! [snippet]
