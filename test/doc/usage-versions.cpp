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
  using namespace spy::literal;

  if constexpr(spy::compiler >= 15'0_clang) std::cout << "clang 15 or later\n";

  if constexpr(spy::compiler >= 13'2_gcc) std::cout << "g++ 13.2 or later\n";
}
//! [snippet]
