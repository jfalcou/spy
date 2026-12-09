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
  {
    SPY_ASSERT("cuda 13.0 is reported", spy::supports::cuda_t<13, 0, 0> {});
    SPY_ASSERT("hip 0.0 is reported", spy::supports::hip_t<0, 0, 0> {});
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
