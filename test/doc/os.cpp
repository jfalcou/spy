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
  if constexpr(spy::operating_system == spy::bsd_) std::cout << "This code is compiled for BSD.\n";
  else if constexpr(spy::operating_system == spy::linux_)
    std::cout << "This code is compiled for Linux.\n";
  else if constexpr(spy::operating_system == spy::windows_)
    std::cout << "This code is compiled for Windows.\n";

  if constexpr(spy::bsd_) std::cout << "This code is compiled for BSD.\n";
  else if constexpr(spy::linux_) std::cout << "This code is compiled for Linux.\n";
  else if constexpr(spy::windows_) std::cout << "This code is compiled for Windows.\n";
}
//! [snippet]
