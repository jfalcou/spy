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
  if constexpr(spy::supports::posix_)
  {
    std::cout << "This code is compiled for a POSIX system.\n";
  }
}
//! [snippet]
