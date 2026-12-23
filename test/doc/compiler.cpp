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
  std::cout << spy::compiler << '\n';

  if constexpr(spy::compiler == spy::gcc_) std::cout << "This code is compiled with g++.\n";
  else if constexpr(spy::compiler == spy::clang_)
    std::cout << "This code is compiled with clang.\n";
  else if constexpr(spy::compiler == spy::dpcpp_) std::cout << "This code is compiled with ICPX.\n";

  if constexpr(spy::gcc_) std::cout << "This code is compiled with g++.\n";
  else if constexpr(spy::clang_) std::cout << "This code is compiled with clang.\n";
  else if constexpr(spy::dpcpp_) std::cout << "This code is compiled with ICPX.\n";

  using namespace spy::literal;
  if constexpr(spy::compiler == 16'0'0_clang)
    std::cout << "This code is compiled with clang 16.0.0.\n";
  if constexpr(spy::compiler >= 15'0_clang)
    std::cout << "This code is compiled with clang 15 or later.\n";
}
//! [snippet]
