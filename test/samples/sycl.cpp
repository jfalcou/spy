#include <iostream>
#include <spy/spy.hpp>

int main()
{
  if constexpr(spy::supports::sycl) std::cout << "Compiling with " << spy::supports::sycl << '\n';
  else std::cout << "No accelerator support\n";
}
