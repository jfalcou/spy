#include <iostream>
#include <spy/spy.hpp>

int main()
{
  if constexpr(spy::supports::fma_) std::cout << "This code has been compiled with FMA3 support.\n";
  else if constexpr(spy::supports::fma4_)
    std::cout << "This code has been compiled with FMA4 support.\n";
  else if constexpr(spy::supports::xop_)
    std::cout << "This code has been compiled with XOP support.\n";
  else if constexpr(spy::supports::avx512::cd_)
    std::cout << "This code has been compiled with AVX512-CD support.\n";

  if constexpr(spy::simd_instruction_set == spy::avx512_ && spy::supports::avx512::bw_)
    std::cout << "This code has been compiled with AVX512 and its BW subset.\n";

  if constexpr(spy::supports::arm::bf16_)
    std::cout << "This code has been compiled with ARM BF16 support.\n";
}
