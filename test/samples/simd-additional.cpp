#include <iostream>
#include <spy/spy.hpp>

int main()
{
  if constexpr(spy::supports::fma_) std::cout << "This code is compiled with FMA3 support.\n";

  if constexpr(spy::supports::fma4_) std::cout << "This code is compiled with FMA4 support.\n";

  if constexpr(spy::supports::xop_) std::cout << "This code is compiled with XOP support.\n";

  if constexpr(spy::supports::avx512::cd_)
    std::cout << "This code is compiled with the AVX-512 CD subset.\n";

  if constexpr(spy::simd_instruction_set == spy::avx512_ && spy::supports::avx512::bw_)
    std::cout << "This code is compiled with AVX-512 and its BW subset.\n";

  if constexpr(spy::supports::arm::bf16_)
    std::cout << "This code is compiled with ARM BF16 support.\n";
}
