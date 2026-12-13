#include <iostream>
#include <spy/spy.hpp>

int main()
{
  // Comparison to a named value
  if constexpr(spy::compiler == spy::gcc_) std::cout << "g++\n";

  // Conversion of a named value to bool
  if constexpr(spy::linux_) std::cout << "Linux\n";

  // Name of the detected architecture
  std::cout << spy::architecture << '\n';
}
