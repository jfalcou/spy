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
  std::cout << "== the accelerator names the model in use\n";
  {
#if defined(__CUDACC__)
    SPY_ASSERT("the accelerator is cuda", spy::accelerator == spy::cuda_);
    SPY_ASSERT("cuda_ converts to true", spy::cuda_);
    SPY_ASSERT("the accelerator is the cuda indicator", spy::accelerator == spy::supports::cuda);
#elif defined(__HIP__)
    SPY_ASSERT("the accelerator is hip", spy::accelerator == spy::hip_);
    SPY_ASSERT("hip_ converts to true", spy::hip_);
    SPY_ASSERT("the accelerator is the hip indicator", spy::accelerator == spy::supports::hip);
#elif defined(SYCL_LANGUAGE_VERSION) && defined(__INTEL_LLVM_COMPILER)
    SPY_ASSERT("the accelerator is sycl", spy::accelerator == spy::sycl_);
    SPY_ASSERT("sycl_ converts to true", spy::sycl_);
    SPY_ASSERT("the accelerator is the sycl indicator", spy::accelerator == spy::supports::sycl);
#else
    SPY_ASSERT("no accelerator converts to false", !spy::accelerator);
    SPY_ASSERT("the accelerator is not cuda", !(spy::accelerator == spy::cuda_));
    SPY_ASSERT("cuda_ converts to false", !spy::cuda_);
    SPY_ASSERT("no accelerator is unordered", !(spy::accelerator <= spy::cuda_));
#endif
    std::cout << "Accelerator: " << spy::accelerator << "\n";
  }
  {
    using namespace spy::literal;

    SPY_ASSERT("cuda_ == 12.4", spy::cuda_ == 12'4_cuda);
    SPY_ASSERT("cuda_ <= 12.4", spy::cuda_ <= 12'4_cuda);
    SPY_ASSERT("cuda_ >= 12.4", spy::cuda_ >= 12'4_cuda);
    SPY_ASSERT("cuda_ is not hip_", !(spy::cuda_ == spy::hip_));
    SPY_ASSERT("cuda_ and hip_ are unordered", !(spy::cuda_ <= spy::hip_));
    SPY_ASSERT("no cuda is not cuda_", !(spy::supports::cuda_t<-1, -1, -1> {} == spy::cuda_));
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

#if defined(SPY_ACCELERATOR_IS_CUDA) != defined(SPY_ACCELERATOR_SUPPORTS_CUDA) ||                  \
    defined(SPY_ACCELERATOR_IS_HIP) != defined(SPY_ACCELERATOR_SUPPORTS_HIP) ||                    \
    defined(SPY_ACCELERATOR_IS_SYCL) != defined(SPY_ACCELERATOR_SUPPORTS_SYCL)
#error "SPY_ACCELERATOR_IS_* does not follow the model in use"
#endif
