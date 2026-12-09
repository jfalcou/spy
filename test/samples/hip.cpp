#include <iostream>
#include <spy/spy.hpp>

int main()
{
  if constexpr(spy::supports::hip) std::cout << "Compiling with " << spy::supports::hip << '\n';
  else std::cout << "No accelerator supports\n";
}
