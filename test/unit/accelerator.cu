//==================================================================================================
/**
  SPY - C++ Informations Broker
  Copyright : SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
**/
//==================================================================================================
#include <spy/spy.hpp>

#include <iostream>

#include "assert.hpp"

__global__ void probe_device_pass(int* seen)
{
#if defined(SPY_ACCELERATOR_DEVICE_PASS)
  *seen = 1;
#else
  *seen = 0;
#endif
}

int main()
{
  std::cout << "== specified accelerator is supported\n";
  {
    #if defined(SYCL_LANGUAGE_VERSION) && defined (__INTEL_LLVM_COMPILER)
    SPY_ASSERT("sycl is reported", spy::supports::sycl);
    std::cout << "Compiled with " << spy::supports::sycl << "\n";
    #else
    SPY_ASSERT("sycl is not reported", !spy::supports::sycl);
    #endif
  }
  {
    #if defined (__CUDACC__)
    SPY_ASSERT("cuda is reported", spy::supports::cuda);
    std::cout << "Compiled with " << spy::supports::cuda << "\n";
    #else
    SPY_ASSERT("cuda is not reported", !spy::supports::cuda);
    #endif
  }
  {
    int* seen = nullptr;
    bool const allocated = cudaMallocManaged(&seen, sizeof(int)) == cudaSuccess;
    if(allocated)
    {
      *seen = -1;
      probe_device_pass<<<1, 1>>>(seen);
    }
    int const result = allocated && cudaDeviceSynchronize() == cudaSuccess ? *seen : -1;
    cudaFree(seen);

    std::cout << "the device pass defines SPY_ACCELERATOR_DEVICE_PASS: ";
    if(result != 1)
    {
      std::cout << "ERROR : the kernel reported " << result << std::endl;
      std::abort();
    }
    std::cout << "OK" << std::endl;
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
    #elif defined(SYCL_LANGUAGE_VERSION) && defined (__INTEL_LLVM_COMPILER)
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
    #if defined(__HIP__)
    SPY_ASSERT("hip is reported", spy::supports::hip);
    std::cout << "Compiled with " << spy::supports::hip << "\n";
    #else
    SPY_ASSERT("hip is not reported", !spy::supports::hip);
    #endif
  }
}

#if (defined(__CUDACC__) && defined(__CUDA_ARCH__)) != defined(SPY_ACCELERATOR_DEVICE_PASS)
#error "SPY_ACCELERATOR_DEVICE_PASS does not follow the device pass"
#endif

#if defined(SPY_ACCELERATOR_IS_CUDA) != defined(SPY_ACCELERATOR_SUPPORTS_CUDA) ||                  \
    defined(SPY_ACCELERATOR_IS_HIP) != defined(SPY_ACCELERATOR_SUPPORTS_HIP) ||                    \
    defined(SPY_ACCELERATOR_IS_SYCL) != defined(SPY_ACCELERATOR_SUPPORTS_SYCL)
#error "SPY_ACCELERATOR_IS_* does not follow the model in use"
#endif
