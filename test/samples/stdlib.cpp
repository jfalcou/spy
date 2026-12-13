#include <iostream>
#include <spy/spy.hpp>

int main()
{
  // Comparison to a value
  if constexpr(spy::stdlib == spy::gnucpp_) std::cout << "This code is compiled with libstdc++.\n";
  else if constexpr(spy::stdlib == spy::libcpp_)
    std::cout << "This code is compiled with libc++.\n";

  // Conversion of a value to bool
  if constexpr(spy::gnucpp_) std::cout << "This code is compiled with libstdc++.\n";
  else if constexpr(spy::libcpp_) std::cout << "This code is compiled with libc++.\n";
}
