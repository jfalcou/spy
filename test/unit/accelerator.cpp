//==================================================================================================
/**
  SPY - C++ Informations Broker
  Copyright : SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
**/
//==================================================================================================
#include <iostream>
#include <spy/spy.hpp>
#include <sstream>

#include "assert.hpp"

int main()
{
  std::cout << "== specified accelerator is supported\n";
  {
#if defined(SYCL_LANGUAGE_VERSION) && defined(__INTEL_LLVM_COMPILER)
    SPY_ASSERT("sycl is reported", spy::supports::sycl);
    std::cout << "Compiled with " << spy::supports::sycl << "\n";
#else
    SPY_ASSERT("sycl is not reported", !spy::supports::sycl);
#endif
  }
  {
#if defined(__CUDACC__)
    SPY_ASSERT("cuda is reported", spy::supports::cuda);
    std::cout << "Compiled with " << spy::supports::cuda << "\n";
#else
    SPY_ASSERT("cuda is not reported", !spy::supports::cuda);
#endif
  }
  {
    SPY_ASSERT("cuda 13.0 is reported", spy::supports::cuda_t<13, 0, 0> {});
    SPY_ASSERT("hip 0.0 is reported", spy::supports::hip_t<0, 0, 0> {});
  }
  {
    using namespace spy::literal;

    SPY_ASSERT("cuda 12.4 >= 12.0", spy::supports::cuda_t<12, 4, 0> {} >= 12'0_cuda);
    SPY_ASSERT("cuda 12.4 < 13.0", spy::supports::cuda_t<12, 4, 0> {} < 13'0_cuda);
    SPY_ASSERT("cuda 12.4 == 12.4", spy::supports::cuda_t<12, 4, 0> {} == 12'4_cuda);
    SPY_ASSERT("hip 6.2 >= 6.0", spy::supports::hip_t<6, 2, 0> {} >= 6'0_hip);
    SPY_ASSERT("sycl 2020.12 >= 2020.1", spy::supports::sycl_t<2020, 12, 0> {} >= 2020'1_sycl);
    SPY_ASSERT("no cuda is unordered", !(spy::supports::cuda_t<-1, -1, -1> {} < 12'0_cuda));
    SPY_ASSERT("no cuda is unordered", !(spy::supports::cuda_t<-1, -1, -1> {} >= 12'0_cuda));
    SPY_ASSERT("no hip is unordered", !(spy::supports::hip_t<-1, -1, -1> {} < 6'0_hip));
    SPY_ASSERT("no sycl is unordered", !(spy::supports::sycl_t<-1, -1, -1> {} < 2020_sycl));
  }
  {
    std::ostringstream os;
    os << spy::supports::cuda_t<-1, -1, -1> {} << ", " << spy::supports::hip_t<-1, -1, -1> {}
       << ", " << spy::supports::sycl_t<-1, -1, -1> {};
    std::cout << "An accelerator that is off prints: " << os.str() << "\n";
    if(os.str() != "Undefined CUDA version, Undefined HIP version, Undefined SYCL version")
      std::abort();
  }
  {
#if defined(__HIP__)
    SPY_ASSERT("hip is reported", spy::supports::hip);
    std::cout << "Compiled with " << spy::supports::hip << "\n";
#else
    SPY_ASSERT("hip is not reported", !spy::supports::hip);
#endif
  }
}

#if ((defined(__CUDACC__) && defined(__CUDA_ARCH__)) || defined(__HIP_DEVICE_COMPILE__)) !=        \
    defined(SPY_ACCELERATOR_DEVICE_PASS)
#error "SPY_ACCELERATOR_DEVICE_PASS does not follow the device pass"
#endif
