//==================================================================================================
/**
  SPY - C++ Informations Broker
  Copyright : SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
**/
//==================================================================================================
#include <iostream>
#include <spy/spy.hpp>

#include "assert.hpp"

int main()
{
  std::cout << "== detected stdlib is correct\n";
  {
#if defined(_LIBCPP_VERSION)
    {
      SPY_ASSERT("the standard library is libc++", spy::stdlib == spy::libcpp_);
      SPY_ASSERT("the standard library is not libstdc++", !(spy::stdlib == spy::gnucpp_));
    }
#elif defined(__GLIBCXX__)
    {
      SPY_ASSERT("the standard library is not libc++", !(spy::stdlib == spy::libcpp_));
      SPY_ASSERT("the standard library is libstdc++", spy::stdlib == spy::gnucpp_);
    }
#endif
  }
  std::cout << "Detected stdlib: " << spy::stdlib << std::endl;

#if defined(_LIBCPP_VERSION)
  std::cout << "== the version of libc++ is decoded\n";
  {
    using namespace spy::literal;

    SPY_ASSERT("libc++ is version 13 or later", spy::stdlib >= 13'0_libcpp);
  }
#endif

  std::cout << "== a value without a version matches every version of its vendor\n";
  {
    using namespace spy::literal;

    SPY_ASSERT("libcpp_ == 17'0_libcpp", spy::libcpp_ == 17'0_libcpp);
    SPY_ASSERT("17'0_libcpp == libcpp_", 17'0_libcpp == spy::libcpp_);
    SPY_ASSERT("libcpp_ is not 17'0_gnucpp", !(spy::libcpp_ == 17'0_gnucpp));
    SPY_ASSERT("libcpp_ <= 17'0_libcpp", spy::libcpp_ <= 17'0_libcpp);
    SPY_ASSERT("libcpp_ >= 17'0_libcpp", spy::libcpp_ >= 17'0_libcpp);
    SPY_ASSERT("17'0_libcpp <= libcpp_", 17'0_libcpp <= spy::libcpp_);
    SPY_ASSERT("libcpp_ < 17'0_libcpp is false", !(spy::libcpp_ < 17'0_libcpp));
    SPY_ASSERT("libcpp_ > 17'0_libcpp is false", !(spy::libcpp_ > 17'0_libcpp));
  }

  std::cout << "== detected constexpr selection on exact stdlib is correct\n";
  {
    using namespace spy::literal;

#if defined(_LIBCPP_VERSION)
    [[maybe_unused]] auto constexpr wrong_constexpr_behavior = 1'42'1337_libcpp;
#elif defined(__GLIBCXX__)
    [[maybe_unused]] auto constexpr wrong_constexpr_behavior = 1'42'1337_gnucpp;
#else
    [[maybe_unused]] auto constexpr wrong_constexpr_behavior = false;
#endif

    if constexpr(spy::stdlib)
    {
      SPY_ASSERT("a version that does not match is turned down", !bool(wrong_constexpr_behavior));
    }
    else
    {
      SPY_ASSERT("a version that does not match selects nothing", bool(wrong_constexpr_behavior));
    }
  }
}
