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
  if constexpr(spy::stdlib == spy::gnucpp_) std::cout << "This code is compiled with libstdc++.\n";
  else if constexpr(spy::stdlib == spy::libcpp_)
    std::cout << "This code is compiled with libc++.\n";

  if constexpr(spy::gnucpp_) std::cout << "This code is compiled with libstdc++.\n";
  else if constexpr(spy::libcpp_) std::cout << "This code is compiled with libc++.\n";
}
//! [snippet]
