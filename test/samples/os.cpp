#include <iostream>
#include <spy/spy.hpp>

int main()
{
  // Comparison to a value
  if constexpr(spy::operating_system == spy::bsd_) std::cout << "This code is compiled for BSD.\n";
  else if constexpr(spy::operating_system == spy::linux_)
    std::cout << "This code is compiled for Linux.\n";
  else if constexpr(spy::operating_system == spy::windows_)
    std::cout << "This code is compiled for Windows.\n";

  // Conversion of a value to bool
  if constexpr(spy::bsd_) std::cout << "This code is compiled for BSD.\n";
  else if constexpr(spy::linux_) std::cout << "This code is compiled for Linux.\n";
  else if constexpr(spy::windows_) std::cout << "This code is compiled for Windows.\n";
}
