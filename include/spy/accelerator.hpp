//==================================================================================================
/*
  SPY - C++ Informations Broker
  Copyright : SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#pragma once

#include <spy/detail.hpp>

namespace spy::_
{
  enum class accelerators
  {
    undefined_ = -1,
    cuda_,
    hip_,
    sycl_
  };

  template<accelerators Model, int M, int N, int P> struct accelerator_info
  {
    static constexpr accelerators        vendor  = Model;
    static constexpr version_id<M, N, P> version = {};

    constexpr explicit                   operator bool() const noexcept;

    template<accelerators A2, int M2, int N2, int P2>
    friend constexpr bool operator==(accelerator_info, accelerator_info<A2, M2, N2, P2>) noexcept
    {
      if constexpr(N < 0 || N2 < 0) return false;
      else return A2 == vendor && (M == -1 || M2 == -1 || version == version_id<M2, N2, P2> {});
    }

    template<accelerators A2, int M2, int N2, int P2>
    friend constexpr std::partial_ordering operator<=>(accelerator_info,
                                                       accelerator_info<A2, M2, N2, P2>) noexcept
    {
      if constexpr(vendor != A2 || N < 0 || N2 < 0) return std::partial_ordering::unordered;
      else if constexpr(M == -1 || M2 == -1) return std::partial_ordering::equivalent;
      else return version <=> version_id<M2, N2, P2> {};
    }

    template<_::stream OS> friend auto& operator<<(OS& os, accelerator_info const&)
    {
      using enum accelerators;
      if constexpr(vendor == undefined_) return os << "Undefined Accelerator";
      else if constexpr(M < 0)
      {
        if constexpr(vendor == cuda_) return os << "Undefined CUDA version";
        else if constexpr(vendor == hip_) return os << "Undefined HIP version";
        else return os << "Undefined SYCL version";
      }
      else
      {
        if constexpr(vendor == cuda_)
        {
#if defined(__NVCC__)
          os << "NVCC ";
#elif defined(__NVCOMPILER)
          os << "NVHPC ";
#elif defined(__clang__)
          os << "Clang ";
#endif
          os << "CUDA v";
        }
        else if constexpr(vendor == hip_) os << "HIP v";
        else os << "SYCL v";

        os << M << '.' << N;
        if(P > 0) os << '.' << P;
        return os;
      }
    }
  };
}

namespace spy::supports
{
  template<int M, int N, int P> using cuda_t = _::accelerator_info<_::accelerators::cuda_, M, N, P>;
  template<int M, int N, int P> using hip_t  = _::accelerator_info<_::accelerators::hip_, M, N, P>;
  template<int M, int N, int P> using sycl_t = _::accelerator_info<_::accelerators::sycl_, M, N, P>;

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

namespace spy
{
#if defined(SPY_ACCELERATOR_SUPPORTS_CUDA)
#define SPY_ACCELERATOR_IS_CUDA
  constexpr inline auto accelerator = supports::cuda;
#elif defined(SPY_ACCELERATOR_SUPPORTS_HIP)
#define SPY_ACCELERATOR_IS_HIP
  constexpr inline auto accelerator = supports::hip;
#elif defined(SPY_ACCELERATOR_SUPPORTS_SYCL)
#define SPY_ACCELERATOR_IS_SYCL
  constexpr inline auto accelerator = supports::sycl;
#elif defined(SPY_DOXYGEN_INVOKED)
  //================================================================================================
  //! @ingroup spy_accelerator
  //! @brief Accelerator programming model reporting value
  //!
  //! `spy::accelerator` names the accelerator programming model the current file is compiled
  //! with, and its version. It compares to a model, `spy::accelerator == spy::cuda_`, and to a
  //! version of a model written with a literal, `spy::accelerator >= 12'0_cuda`. It prints the
  //! model and its version, `NVCC CUDA v12.4`, and `Undefined Accelerator` without a model.
  //!
  //! It converts to `true` when the file is compiled under a model, and `spy::cuda_`, `spy::hip_`,
  //! and `spy::sycl_` convert to `true` in a file compiled under their model. Without a model,
  //! `spy::accelerator` is unordered with every value of a model.
  //!
  //! The macro of the model in use is defined with the `SPY_ACCELERATOR_SUPPORTS_*` macro of its
  //! indicator. Code that the toolchain of one model alone accepts goes under `#if` with that
  //! macro, since outside a template the compiler checks the discarded branch of `if constexpr`.
  //!
  //! @groupheader{Supported Value}
  //!
  //! Name         | Model | Macro
  //! ------------ | ----- | -------------------------
  //! `spy::cuda_` | CUDA  | `SPY_ACCELERATOR_IS_CUDA`
  //! `spy::hip_`  | HIP   | `SPY_ACCELERATOR_IS_HIP`
  //! `spy::sycl_` | SYCL  | `SPY_ACCELERATOR_IS_SYCL`
  //!
  //! @groupheader{Example}
  //! @godbolt{samples/accelerator.cpp}
  //================================================================================================
  constexpr inline auto accelerator = _::implementation_defined {};
#else
  constexpr inline auto accelerator =
      _::accelerator_info<_::accelerators::undefined_, -1, -1, -1> {};
#endif

  constexpr inline auto cuda_ = supports::cuda_t<-1, 0, 0> {};
  constexpr inline auto hip_  = supports::hip_t<-1, 0, 0> {};
  constexpr inline auto sycl_ = supports::sycl_t<-1, 0, 0> {};
}

namespace spy::_
{
  template<accelerators Model, int M, int N, int P>
  constexpr accelerator_info<Model, M, N, P>::operator bool() const noexcept
  {
    return spy::accelerator == *this;
  }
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
  //!
  //! `12'4_cuda` is `spy::cuda_` at version 12.4.0, compared to `spy::accelerator` and
  //! `spy::supports::cuda`.
  template<char... c> consteval auto operator""_cuda()
  {
    return _::literal_wrap<supports::cuda_t, c...>();
  }

  //! @ingroup spy_accelerator
  //! @brief User-defined suffix for HIP version definition
  //!
  //! `6'2_hip` is `spy::hip_` at version 6.2.0, compared to `spy::accelerator` and
  //! `spy::supports::hip`.
  template<char... c> consteval auto operator""_hip()
  {
    return _::literal_wrap<supports::hip_t, c...>();
  }

  //! @ingroup spy_accelerator
  //! @brief User-defined suffix for SYCL version definition
  //!
  //! `2020'12_sycl` is `spy::sycl_` at version 2020.12.0, compared to `spy::accelerator` and
  //! `spy::supports::sycl`.
  template<char... c> consteval auto operator""_sycl()
  {
    return _::literal_wrap<supports::sycl_t, c...>();
  }
}
