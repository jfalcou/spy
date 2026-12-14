//==================================================================================================
/**
  SPY - C++ Information Broker
  Copyright : SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
**/
//==================================================================================================
#include <spy/spy.hpp>

int main()
{
  static_assert(spy::compiler == spy::msvc_);
  static_assert(spy::architecture == spy::arm_);
}
