//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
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
  //! @defgroup spy_supports_sycl spy::supports::sycl
  //! @ingroup spy_accelerators
  //! @brief SYCL indicator
  //================================================================================================
  //! @ingroup spy_supports_sycl
  //!
  //! Converts to `true` when the current translation unit is compiled as SYCL by the Intel oneAPI
  //! DPC++/C++ compiler. Its version is the SYCL version, and can be compared to a
  //! [`_sycl` literal](@ref spy_literal_sycl).
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/sycl.cpp,snippet}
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
  //! @defgroup spy_supports_cuda spy::supports::cuda
  //! @ingroup spy_accelerators
  //! @brief CUDA indicator
  //================================================================================================
  //! @ingroup spy_supports_cuda
  //!
  //! Converts to `true` when the current translation unit is compiled as CUDA by NVCC, by clang, or
  //! by `nvc++ -%cuda`. Its version is the version of the CUDA Toolkit, and can be compared to a
  //! [`_cuda` literal](@ref spy_literal_cuda).
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/cuda.cpp,snippet}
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
  //! @defgroup spy_supports_hip spy::supports::hip
  //! @ingroup spy_accelerators
  //! @brief HIP indicator
  //================================================================================================
  //! @ingroup spy_supports_hip
  //!
  //! Converts to `true` when the current translation unit is compiled as HIP by clang. Its version
  //! is the HIP version defined by `<hip/hip_version.h>`, and can be compared to a
  //! [`_hip` literal](@ref spy_literal_hip).
  //!
  //! With `-nogpuinc` or `-nohipwrapperinc`, the version is 0.0 unless `<hip/hip_version.h>` is
  //! included before **SPY**.
  //!
  //! For an NVIDIA target, HIP code is compiled as CUDA by NVCC: `spy::supports::cuda` is `true`
  //! and `spy::supports::hip` is `false`.
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/hip.cpp,snippet}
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
  //! @defgroup spy_accelerator spy::accelerator
  //! @ingroup spy_accelerators
  //! @brief Detected accelerator programming model
  //================================================================================================
  //! @ingroup spy_accelerator
  //!
  //! `spy::accelerator` can be compared to the values in the table with `==` and `!=`. It can also
  //! be compared to a [version](@ref tutorial-versions), such as `12'0_cuda`, with `==`, `!=`, `<`,
  //! `<=`, `>`, and `>=`.
  //!
  //! A value in the table converts to `true` if it is the model of the current translation unit.
  //! Without a model, `spy::accelerator` converts to `false` and is unordered with every value in
  //! the table.
  //!
  //! `SPY_ACCELERATOR_SUPPORTS_<MODEL>` is also defined when `SPY_ACCELERATOR_IS_<MODEL>` is.
  //!
  //! @groupheader{Supported Values}
  //!
  //! Name         | Model | Macro
  //! ------------ | ----- | -------------------------
  //! `spy::cuda_` | CUDA  | `SPY_ACCELERATOR_IS_CUDA`
  //! `spy::hip_`  | HIP   | `SPY_ACCELERATOR_IS_HIP`
  //! `spy::sycl_` | SYCL  | `SPY_ACCELERATOR_IS_SYCL`
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/accelerator.cpp,snippet}
  //================================================================================================
  constexpr inline auto accelerator = _::implementation_defined {};
#else
  constexpr inline auto accelerator =
      _::accelerator_info<_::accelerators::undefined_, -1, -1, -1> {};
#endif

  //================================================================================================
  //! @defgroup spy_accelerator_values Accelerator Values
  //! @ingroup spy_accelerators
  //! @brief Named values of `spy::accelerator` and their macros
  //================================================================================================

  //! @defgroup spy_cuda spy::cuda_
  //! @ingroup spy_accelerator_values
  //! @brief CUDA programming model

  //! @ingroup spy_cuda
  //!
  //! `spy::cuda_` converts to `true`, and is equal to `spy::accelerator`, when the current
  //! translation unit is compiled as CUDA. It is equivalent to every [version](@ref
  //! tutorial-versions) of CUDA.
  constexpr inline auto cuda_ = supports::cuda_t<-1, 0, 0> {};

  //! @defgroup spy_hip spy::hip_
  //! @ingroup spy_accelerator_values
  //! @brief HIP programming model

  //! @ingroup spy_hip
  //!
  //! `spy::hip_` converts to `true`, and is equal to `spy::accelerator`, when the current
  //! translation unit is compiled as HIP. It is equivalent to every [version](@ref
  //! tutorial-versions) of HIP. HIP code for an NVIDIA target is reported as `spy::cuda_`.
  constexpr inline auto hip_  = supports::hip_t<-1, 0, 0> {};

  //! @defgroup spy_sycl spy::sycl_
  //! @ingroup spy_accelerator_values
  //! @brief SYCL programming model

  //! @ingroup spy_sycl
  //!
  //! `spy::sycl_` converts to `true`, and is equal to `spy::accelerator`, when the current
  //! translation unit is compiled as SYCL. It is equivalent to every [version](@ref
  //! tutorial-versions) of SYCL.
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
//! @defgroup spy_accelerator_device_pass SPY_ACCELERATOR_DEVICE_PASS
//! @ingroup spy_accelerators
//! @brief Defined during each [device
//! pass](https://docs.nvidia.com/cuda/cuda-compiler-driver-nvcc/index.html#the-cuda-compilation-trajectory)
//! of a CUDA or HIP compilation
//==================================================================================================
//! @ingroup spy_accelerator_device_pass
//!
//! @groupheader{Example}
//! @godbolt{doc/device-pass.cpp,snippet}
//==================================================================================================
#define SPY_ACCELERATOR_DEVICE_PASS
#endif

namespace spy::literal
{
  //! @defgroup spy_literal_cuda spy::literal::_cuda
  //! @ingroup spy_accelerators
  //! @brief User-defined literal for CUDA versions

  //! @ingroup spy_literal_cuda
  //!
  //! `12'4_cuda` is [version](@ref tutorial-versions) 12.4.0 of CUDA. It can be compared to
  //! `spy::accelerator` and to `spy::supports::cuda`.
  template<char... c> consteval auto operator""_cuda()
  {
    return _::literal_wrap<supports::cuda_t, c...>();
  }

  //! @defgroup spy_literal_hip spy::literal::_hip
  //! @ingroup spy_accelerators
  //! @brief User-defined literal for HIP versions

  //! @ingroup spy_literal_hip
  //!
  //! `6'2_hip` is [version](@ref tutorial-versions) 6.2.0 of HIP. It can be compared to
  //! `spy::accelerator` and to `spy::supports::hip`.
  template<char... c> consteval auto operator""_hip()
  {
    return _::literal_wrap<supports::hip_t, c...>();
  }

  //! @defgroup spy_literal_sycl spy::literal::_sycl
  //! @ingroup spy_accelerators
  //! @brief User-defined literal for SYCL versions

  //! @ingroup spy_literal_sycl
  //!
  //! `2020'12_sycl` is [version](@ref tutorial-versions) 2020.12.0 of SYCL. It can be compared to
  //! `spy::accelerator` and to `spy::supports::sycl`.
  template<char... c> consteval auto operator""_sycl()
  {
    return _::literal_wrap<supports::sycl_t, c...>();
  }
}
