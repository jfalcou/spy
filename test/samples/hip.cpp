#include <iostream>
#include <spy/spy.hpp>

int main()
{
  using namespace spy::literal;

  if constexpr(spy::supports::hip) std::cout << "Compiling with " << spy::supports::hip << '\n';
  else std::cout << "Not compiled as HIP\n";

  if constexpr(spy::supports::hip >= 6'0_hip) std::cout << "HIP 6.0 or later\n";
}
