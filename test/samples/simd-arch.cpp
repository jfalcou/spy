#include <iostream>
#include <spy/spy.hpp>

int main()
{
  if constexpr(spy::simd_instruction_set == spy::x86_simd_)
  {
    std::cout << "This code has been compiled with some x86 SIMD instructions set.\n";
  }

  if constexpr(spy::simd_instruction_set == spy::arm_simd_)
  {
    std::cout << "This code has been compiled with some ARM NEON or ASIMD instructions set.\n";
  }

  if constexpr(spy::simd_instruction_set == spy::sve_simd_)
  {
    std::cout << "This code has been compiled with some ARM SVE instructions set.\n";
  }

  if constexpr(spy::simd_instruction_set == spy::ppc_simd_)
  {
    std::cout << "This code has been compiled with some Power PC SIMD instructions set.\n";
  }

  if constexpr(spy::simd_instruction_set == spy::wasm_simd_)
  {
    std::cout << "This code has been compiled with WASM enabled.\n";
  }

  if constexpr(spy::simd_instruction_set == spy::riscv_simd_)
  {
    std::cout << "This code has been compiled with some RISC-V vector instructions set.\n";
  }
}
