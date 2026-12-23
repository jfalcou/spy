//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#include <iostream>
#include <spy/spy.hpp>

int main()
{
  if constexpr(spy::accelerator == spy::cuda_) std::cout << "Compiled as CUDA\n";
  else if constexpr(spy::accelerator == spy::hip_) std::cout << "Compiled as HIP\n";
  else if constexpr(spy::accelerator == spy::sycl_) std::cout << "Compiled as SYCL\n";
  else std::cout << "Compiled without an accelerator model\n";

  std::cout << spy::accelerator << '\n';

  using namespace spy::literal;
  if constexpr(spy::accelerator >= 12'0_cuda) std::cout << "CUDA 12.0 or later\n";
}
//! [snippet]
