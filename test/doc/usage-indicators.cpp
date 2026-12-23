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
  if constexpr(spy::supports::posix_) std::cout << "POSIX\n";

  if constexpr(spy::supports::fma_) std::cout << "FMA3\n";
}
//! [snippet]
