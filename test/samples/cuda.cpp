#include <iostream>
#include <spy/spy.hpp>

int main()
{
  using namespace spy::literal;

  if constexpr(spy::supports::cuda) std::cout << "Compiling with " << spy::supports::cuda << '\n';
  else std::cout << "Not compiled as CUDA\n";

  if constexpr(spy::supports::cuda >= 12'0_cuda) std::cout << "CUDA 12.0 or later\n";
}
