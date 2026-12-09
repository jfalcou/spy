#include <iostream>
#include <spy/spy.hpp>

int main()
{
  if constexpr(spy::supports::cuda) std::cout << "Compiling with " << spy::supports::cuda << '\n';
  else std::cout << "No accelerator support\n";
}
