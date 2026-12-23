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
  if constexpr(spy::data_model == spy::ilp32_)
    std::cout << "This code is compiled for the ILP32 data model.\n";
  else if constexpr(spy::data_model == spy::ilp64_)
    std::cout << "This code is compiled for the ILP64 data model.\n";
  else if constexpr(spy::data_model == spy::lp64_)
    std::cout << "This code is compiled for the LP64 data model.\n";

  if constexpr(spy::ilp32_) std::cout << "This code is compiled for the ILP32 data model.\n";
  else if constexpr(spy::ilp64_) std::cout << "This code is compiled for the ILP64 data model.\n";
  else if constexpr(spy::lp64_) std::cout << "This code is compiled for the LP64 data model.\n";
}
//! [snippet]
