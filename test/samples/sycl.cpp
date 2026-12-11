#include <iostream>
#include <spy/spy.hpp>

int main()
{
  using namespace spy::literal;

  if constexpr(spy::supports::sycl) std::cout << "Compiling with " << spy::supports::sycl << '\n';
  else std::cout << "Not compiled as SYCL\n";

  if constexpr(spy::supports::sycl >= 2020_sycl) std::cout << "SYCL 2020 or later\n";
}
