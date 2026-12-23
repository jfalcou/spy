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
  if constexpr(spy::compiler == spy::gcc_) std::cout << "g++\n";

  if constexpr(spy::linux_) std::cout << "Linux\n";

  std::cout << spy::architecture << '\n';
}
//! [snippet]
