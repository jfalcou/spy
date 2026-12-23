//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#include <iostream>
#include <spy/spy.hpp>

#if defined(SPY_ACCELERATOR_DEVICE_PASS)
#define SAMPLE_TABLE __device__
#else
#define SAMPLE_TABLE
#endif

namespace sample
{
  // A device variable in the device pass, a host variable in the host pass
  SAMPLE_TABLE constexpr int table[] = {1, 2, 3};
}

int main() { std::cout << "Last entry: " << sample::table[ 2 ] << '\n'; }
//! [snippet]
