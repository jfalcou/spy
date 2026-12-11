//==================================================================================================
/*
  SPY - C++ Informations Broker
  Copyright : SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#pragma once

#include <spy/detail.hpp>

namespace spy::supports
{
  template<int M, int N, int P> struct sycl_t
  {
    explicit constexpr                  operator bool() const noexcept { return M > 0 && N > 0; }

    template<_::stream OS> friend auto& operator<<(OS& os, sycl_t)
    {
      if constexpr(M < 0) os << "Undefined SYCL version";
      else
      {
        os << "SYCL v" << M << '.' << N;
        if(P > 0) os << '.' << P;
      }
      return os;
    }

    template<int M1, int N1, int P1>
    constexpr bool operator==(sycl_t<M1, N1, P1> const&) const noexcept
    {
      return M == M1 && N == N1 && P == P1;
    }

    template<int M1, int N1, int P1>
    friend constexpr std::partial_ordering operator<=>(sycl_t, sycl_t<M1, N1, P1>) noexcept
    {
      if constexpr(M < 0 || M1 < 0) return std::partial_ordering::unordered;
      else return _::version_id<M, N, P> {} <=> _::version_id<M1, N1, P1> {};
    }
  };

  template<int M, int N, int P> struct cuda_t
  {
    explicit constexpr operator bool() const noexcept { return M >= 0; }

    template<int M1, int N1, int P1>
    constexpr bool operator==(cuda_t<M1, N1, P1> const&) const noexcept
    {
      return M == M1 && N == N1 && P == P1;
    }

    template<int M1, int N1, int P1>
    friend constexpr std::partial_ordering operator<=>(cuda_t, cuda_t<M1, N1, P1>) noexcept
    {
      if constexpr(M < 0 || M1 < 0) return std::partial_ordering::unordered;
      else return _::version_id<M, N, P> {} <=> _::version_id<M1, N1, P1> {};
    }

    template<_::stream OS> friend auto& operator<<(OS& os, cuda_t)
    {
      if constexpr(M < 0) os << "Undefined CUDA version";
      else
      {
#if defined(__NVCC__)
        os << "NVCC ";
#elif defined(__NVCOMPILER)
        os << "NVHPC ";
#elif defined(__clang__)
        os << "Clang ";
#endif
        os << "CUDA v" << M << '.' << N;
        if(P > 0) os << '.' << P;
      }
      return os;
    }
  };

  template<int M, int N, int P> struct hip_t
  {
    explicit constexpr operator bool() const noexcept { return M >= 0; }

    template<int M1, int N1, int P1>
    constexpr bool operator==(hip_t<M1, N1, P1> const&) const noexcept
    {
      return M == M1 && N == N1 && P == P1;
    }

    template<int M1, int N1, int P1>
    friend constexpr std::partial_ordering operator<=>(hip_t, hip_t<M1, N1, P1>) noexcept
    {
      if constexpr(M < 0 || M1 < 0) return std::partial_ordering::unordered;
      else return _::version_id<M, N, P> {} <=> _::version_id<M1, N1, P1> {};
    }

    template<_::stream OS> friend auto& operator<<(OS& os, hip_t)
    {
      if constexpr(M < 0) os << "Undefined HIP version";
      else
      {
        os << "HIP v" << M << '.' << N;
        if(P > 0) os << '.' << P;
      }
      return os;
    }
  };

#if defined(SYCL_LANGUAGE_VERSION) && defined(__INTEL_LLVM_COMPILER)
#define SPY_ACCELERATOR_SUPPORTS_SYCL
  constexpr inline auto sycl =
      sycl_t<SYCL_LANGUAGE_VERSION / 100, SYCL_LANGUAGE_VERSION % 100, 0> {};
#elif defined(SPY_DOXYGEN_INVOKED)
  //================================================================================================
  //! @ingroup spy_accelerator
  //! @brief SYCL usage indicator.
  //!
  //! Evaluates to `true` when the current file is compiled as SYCL by the Intel oneAPI DPC++/C++
  //! compiler, and prints the SYCL version. The version compares with a
  //! [`_sycl` literal](@ref api).
  //!
  //! `SPY_ACCELERATOR_SUPPORTS_SYCL` is defined when the indicator is `true`.
  //!
  //! @groupheader{Example}
  //! @godbolt{samples/sycl.cpp}
  //================================================================================================
  constexpr inline auto sycl = _::implementation_defined {};

#else
  constexpr inline auto sycl = sycl_t<-1, -1, -1> {};
#endif

#if defined(__CUDACC__)
#if defined(__CUDACC_VER_MAJOR__)
#define SPY_ACCELERATOR_SUPPORTS_CUDA
  constexpr inline auto cuda = cuda_t<__CUDACC_VER_MAJOR__, __CUDACC_VER_MINOR__, 0> {};
#elif defined(CUDA_VERSION)
#define SPY_ACCELERATOR_SUPPORTS_CUDA
  constexpr inline auto cuda =
      cuda_t<CUDA_VERSION / 1000, (CUDA_VERSION % 1000) / 10, CUDA_VERSION % 10> {};
#endif
#elif defined(SPY_DOXYGEN_INVOKED)
  //================================================================================================
  //! @ingroup spy_accelerator
  //! @brief CUDA usage indicator.
  //!
  //! Evaluates to `true` when the current file is compiled as CUDA, by NVCC, by clang, or by
  //! `nvc++ -%cuda`, and prints the CUDA Toolkit version. The version compares with a
  //! [`_cuda` literal](@ref api).
  //!
  //! `SPY_ACCELERATOR_SUPPORTS_CUDA` is defined when the indicator is `true`.
  //!
  //! @groupheader{Example}
  //! @godbolt{samples/cuda.cpp}
  //================================================================================================
  constexpr inline auto cuda = _::implementation_defined {};
#else
  constexpr inline auto cuda = cuda_t<-1, -1, -1> {};
#endif

#if defined(__HIP__)
#define SPY_ACCELERATOR_SUPPORTS_HIP
#if defined(HIP_VERSION_MAJOR)
  constexpr inline auto hip = hip_t<HIP_VERSION_MAJOR, HIP_VERSION_MINOR, HIP_VERSION_PATCH> {};
#else
  constexpr inline auto hip = hip_t<0, 0, 0> {};
#endif
#elif defined(SPY_DOXYGEN_INVOKED)
  //================================================================================================
  //! @ingroup spy_accelerator
  //! @brief HIP usage indicator.
  //!
  //! Evaluates to `true` when the current file is compiled as HIP by clang, and prints the HIP
  //! version that `<hip/hip_version.h>` defines. Its version is 0.0 under `-nogpuinc` or
  //! `-nohipwrapperinc`, unless the file includes `<hip/hip_version.h>` before SPY. The version
  //! compares with a [`_hip` literal](@ref api).
  //!
  //! HIP on NVIDIA compiles as CUDA through NVCC, so `spy::supports::cuda` is `true` there and
  //! `spy::supports::hip` is `false`.
  //!
  //! `SPY_ACCELERATOR_SUPPORTS_HIP` is defined when the indicator is `true`.
  //!
  //! @groupheader{Example}
  //! @godbolt{samples/hip.cpp}
  //================================================================================================
  constexpr inline auto hip = _::implementation_defined {};
#else
  constexpr inline auto hip = hip_t<-1, -1, -1> {};
#endif
}

#if (defined(__CUDACC__) && defined(__CUDA_ARCH__)) || defined(__HIP_DEVICE_COMPILE__)
#define SPY_ACCELERATOR_DEVICE_PASS
#elif defined(SPY_DOXYGEN_INVOKED)
//==================================================================================================
//! @ingroup spy_accelerator
//! @brief Defined during each [device
//! pass](https://docs.nvidia.com/cuda/cuda-compiler-driver-nvcc/index.html#the-cuda-compilation-trajectory)
//! of a CUDA or a HIP compilation.
//!
//! @groupheader{Example}
//! @godbolt{samples/device-pass.cpp}
//==================================================================================================
#define SPY_ACCELERATOR_DEVICE_PASS
#endif

namespace spy::literal
{
  //! @ingroup spy_accelerator
  //! @brief User-defined suffix for CUDA version definition
  template<char... c> consteval auto operator""_cuda()
  {
    return _::literal_wrap<supports::cuda_t, c...>();
  }

  //! @ingroup spy_accelerator
  //! @brief User-defined suffix for HIP version definition
  template<char... c> consteval auto operator""_hip()
  {
    return _::literal_wrap<supports::hip_t, c...>();
  }

  //! @ingroup spy_accelerator
  //! @brief User-defined suffix for SYCL version definition
  template<char... c> consteval auto operator""_sycl()
  {
    return _::literal_wrap<supports::sycl_t, c...>();
  }
}
