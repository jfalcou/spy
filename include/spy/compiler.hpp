//==================================================================================================
/*
  SPY - C++ Informations Broker
  Copyright : SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#pragma once

#include <spy/detail.hpp>

#include <compare>

#if defined __has_include
#if __has_include(<emscripten/version.h>)
#include <emscripten/version.h>
#endif
#endif

namespace spy::_
{
  enum class compilers
  {
    undefined_ = -1,
    msvc_,
    intel_,
    clang_,
    gcc_,
    emscripten_,
    dpcpp_,
    nvcc_,
    clangcl_,
    mingw32_,
    mingw64_,
    nvhpc_
  };

  template<compilers Compiler, int M, int N, int P> struct compilers_info
  {
    static constexpr compilers           vendor  = Compiler;
    static constexpr version_id<M, N, P> version = {};

    constexpr explicit                   operator bool() const noexcept;

    template<compilers C2, int M2, int N2, int P2>
    friend constexpr bool operator==(compilers_info, compilers_info<C2, M2, N2, P2>) noexcept
    {
      return C2 == vendor && (M == -1 || M2 == -1 || version == version_id<M2, N2, P2> {});
    }

    template<compilers C2, int M2, int N2, int P2>
    friend constexpr std::partial_ordering operator<=>(compilers_info,
                                                       compilers_info<C2, M2, N2, P2>) noexcept
    {
      if constexpr(vendor != C2) return std::partial_ordering::unordered;
      else if constexpr(M == -1 || M2 == -1) return std::partial_ordering::equivalent;
      else return version <=> version_id<M2, N2, P2> {};
    }

    template<_::stream OS> friend auto& operator<<(OS& os, compilers_info const&)
    {
      using enum compilers;
      if(Compiler == nvcc_) return os << "NVIDIA CUDA Compiler " << version;
      if(Compiler == nvhpc_) return os << "NVIDIA HPC SDK " << version;
      if(Compiler == msvc_) return os << "Microsoft Visual Studio " << version;
      if(Compiler == intel_) return os << "Intel(R) C++ Compiler " << version;
      if(Compiler == dpcpp_) return os << "Intel(R) oneAPI DPC++/C++ Compiler " << version;
      if(Compiler == clang_) return os << "clang " << version;
      if(Compiler == gcc_) return os << "g++ " << version;
      if(Compiler == emscripten_) return os << "Emscripten " << version;
      if(Compiler == clangcl_) return os << "Clang with MSVC-like command-line" << version;
      if(Compiler == mingw32_) return os << "MINGW32 g++ " << version;
      if(Compiler == mingw64_) return os << "MINGW64 g++ " << version;

      return os << "Undefined " << version;
    }
  };

  template<int M, int N, int P> using msvc_t    = compilers_info<compilers::msvc_, M, N, P>;
  template<int M, int N, int P> using intel_t   = compilers_info<compilers::intel_, M, N, P>;
  template<int M, int N, int P> using dpcpp_t   = compilers_info<compilers::dpcpp_, M, N, P>;
  template<int M, int N, int P> using nvcc_t    = compilers_info<compilers::nvcc_, M, N, P>;
  template<int M, int N, int P> using nvhpc_t   = compilers_info<compilers::nvhpc_, M, N, P>;
  template<int M, int N, int P> using clang_t   = compilers_info<compilers::clang_, M, N, P>;
  template<int M, int N, int P> using gcc_t     = compilers_info<compilers::gcc_, M, N, P>;
  template<int M, int N, int P> using clangcl_t = compilers_info<compilers::clangcl_, M, N, P>;
  template<int M, int N, int P> using mingw32_t = compilers_info<compilers::mingw32_, M, N, P>;
  template<int M, int N, int P> using mingw64_t = compilers_info<compilers::mingw64_, M, N, P>;
  template<int M, int N, int P>
  using emscripten_t = compilers_info<compilers::emscripten_, M, N, P>;
}

namespace spy
{
  //================================================================================================
  // Compiler detection object type
  //================================================================================================
#if defined(__NVCC__)
#define SPY_COMPILER_IS_NVCC
  using compiler_type = _::nvcc_t<__CUDACC_VER_MAJOR__, __CUDACC_VER_MINOR__, 0>;
#elif defined(__NVCOMPILER)
#define SPY_COMPILER_IS_NVHPC
  using compiler_type =
      _::nvhpc_t<__NVCOMPILER_MAJOR__, __NVCOMPILER_MINOR__, __NVCOMPILER_PATCHLEVEL__>;
#elif defined(_MSC_VER) && !defined(__clang__)
#define SPY_COMPILER_IS_MSVC
  using compiler_type = _::msvc_t<_MSC_VER / 100, _MSC_VER % 100, _MSC_FULL_VER % 100000>;
#elif defined(__MINGW32__) && !defined(__MINGW64__)
#define SPY_COMPILER_IS_MINGW32
  using compiler_type = _::mingw32_t<__GNUC__, __GNUC_MINOR__, __GNUC_PATCHLEVEL__>;
#elif defined(__MINGW32__) && defined(__MINGW64__)
#define SPY_COMPILER_IS_MINGW64
  using compiler_type = _::mingw64_t<__GNUC__, __GNUC_MINOR__, __GNUC_PATCHLEVEL__>;
#elif defined(_MSC_VER) && defined(__clang__)
#define SPY_COMPILER_IS_CLANGCL
  using compiler_type = _::clangcl_t<__clang_major__, __clang_minor__, __clang_patchlevel__>;
#elif defined(__INTEL_LLVM_COMPILER)
#define SPY_COMPILER_IS_INTEL_DPCPP
#define SPY0 __INTEL_LLVM_COMPILER
  using compiler_type = _::dpcpp_t<SPY0 / 10000, (SPY0 / 100) % 100, SPY0 % 100>;
#undef SPY0
#elif defined(__INTEL_COMPILER) || defined(__ICL) || defined(__ICC) || defined(__ECC)
#define SPY_COMPILER_IS_INTEL
#define SPY0 __INTEL_COMPILER
  using compiler_type = _::intel_t<(SPY0 / 100) % 100, SPY0 % 100, __INTEL_COMPILER_UPDATE>;
#undef SPY0
#elif defined(__EMSCRIPTEN__)
#define SPY_COMPILER_IS_EMSCRIPTEN
// Emscripten 5 renamed these and marked the lower-case spelling deprecated, which -Werror turns
// into a build failure. 4.x knows only the lower-case one, so both spellings stay supported.
#if defined(__EMSCRIPTEN_MAJOR__)
  using compiler_type =
      _::emscripten_t<__EMSCRIPTEN_MAJOR__, __EMSCRIPTEN_MINOR__, __EMSCRIPTEN_TINY__>;
#else
  using compiler_type =
      _::emscripten_t<__EMSCRIPTEN_major__, __EMSCRIPTEN_minor__, __EMSCRIPTEN_tiny__>;
#endif
#undef SPY0
#elif defined(__clang__)
#define SPY_COMPILER_IS_CLANG
  using compiler_type = _::clang_t<__clang_major__, __clang_minor__, __clang_patchlevel__>;
#elif defined(__GNUC__)
#define SPY_COMPILER_IS_GCC
  using compiler_type = _::gcc_t<__GNUC__, __GNUC_MINOR__, __GNUC_PATCHLEVEL__>;
#else
#define SPY_COMPILER_IS_UNKNOWN
  using compiler_type = _::compilers_info<compilers::undefined_, -1, 0, 0>;
#endif

  //================================================================================================
  //! @ingroup spy_compiler
  //! @brief Compiler reporting value
  //!
  //! The `spy::compiler` object can be compared to any other compiler related value to verify
  //! if the code being compiled with a specific compiler.
  //!
  //! Any compiler related value can be checked for equality or ordering for a given version. The
  //! targeted version is then specified using a compiler-dependent literal.
  //!
  //! Additionally, any compiler related value is convertible to `bool`. It evaluates to `true` if
  //! it matches the compiler currently used.
  //!
  //! @groupheader{Supported Value}
  //!
  //! Name               | Compiler                              | Macro
  //! ------------------ | ------------------------------------- | -----------------------------
  //! `spy::clang_`      | Clang                                 | `SPY_COMPILER_IS_CLANG`
  //! `spy::clangcl_`    | Clang-CL, Clang on the MSVC toolchain | `SPY_COMPILER_IS_CLANGCL`
  //! `spy::dpcpp_`      | Intel DPC++/ICPX                      | `SPY_COMPILER_IS_INTEL_DPCPP`
  //! `spy::emscripten_` | Emscripten                            | `SPY_COMPILER_IS_EMSCRIPTEN`
  //! `spy::gcc_`        | G++                                   | `SPY_COMPILER_IS_GCC`
  //! `spy::intel_`      | Intel ICC                             | `SPY_COMPILER_IS_INTEL`
  //! `spy::mingw32_`    | MINGW32                               | `SPY_COMPILER_IS_MINGW32`
  //! `spy::mingw64_`    | MINGW64                               | `SPY_COMPILER_IS_MINGW64`
  //! `spy::msvc_`       | Microsoft Visual Studio               | `SPY_COMPILER_IS_MSVC`
  //! `spy::nvcc_`       | NVIDIA NVCC                           | `SPY_COMPILER_IS_NVCC`
  //! `spy::nvhpc_`      | NVIDIA HPC SDK nvc++                  | `SPY_COMPILER_IS_NVHPC`
  //!
  //! @groupheader{Example}
  //! @godbolt{samples/compiler.cpp}
  //================================================================================================
  constexpr inline compiler_type compiler;
}

namespace spy::_
{
  template<compilers C, int M, int N, int P>
  constexpr compilers_info<C, M, N, P>::operator bool() const noexcept
  {
    return spy::compiler == *this;
  }
}

namespace spy
{
  //================================================================================================
  // Compilers detector stand-alone instances
  //================================================================================================
  constexpr inline auto nvcc_       = _::nvcc_t<-1, 0, 0> {};
  constexpr inline auto nvhpc_      = _::nvhpc_t<-1, 0, 0> {};
  constexpr inline auto msvc_       = _::msvc_t<-1, 0, 0> {};
  constexpr inline auto intel_      = _::intel_t<-1, 0, 0> {};
  constexpr inline auto dpcpp_      = _::dpcpp_t<-1, 0, 0> {};
  constexpr inline auto clang_      = _::clang_t<-1, 0, 0> {};
  constexpr inline auto gcc_        = _::gcc_t<-1, 0, 0> {};
  constexpr inline auto emscripten_ = _::emscripten_t<-1, 0, 0> {};
  constexpr inline auto clangcl_    = _::clangcl_t<-1, 0, 0> {};
  constexpr inline auto mingw32_    = _::mingw32_t<-1, 0, 0> {};
  constexpr inline auto mingw64_    = _::mingw64_t<-1, 0, 0> {};
}

namespace spy::literal
{
  //! @ingroup spy_compiler
  //! @brief User-defined suffix for NVCC version definition
  //!
  //! `12'4_nvcc` is `spy::nvcc_` at version 12.4.0, compared to `spy::compiler`.
  template<char... c> consteval auto operator""_nvcc()
  {
    return _::literal_wrap<_::nvcc_t, c...>();
  }

  //! @ingroup spy_compiler
  //! @brief User-defined suffix for NVIDIA HPC SDK version definition
  //!
  //! `24'5_nvhpc` is `spy::nvhpc_` at version 24.5.0, compared to `spy::compiler`.
  template<char... c> consteval auto operator""_nvhpc()
  {
    return _::literal_wrap<_::nvhpc_t, c...>();
  }

  //! @ingroup spy_compiler
  //! @brief User-defined suffix for MSVC version definition
  //!
  //! `19'38_msvc` is `spy::msvc_` at version 19.38.0, compared to `spy::compiler`.
  template<char... c> consteval auto operator""_msvc()
  {
    return _::literal_wrap<_::msvc_t, c...>();
  }

  //! @ingroup spy_compiler
  //! @brief User-defined suffix for MINGW32 version definition
  //!
  //! `13'2_mingw32` is `spy::mingw32_` at version 13.2.0, compared to `spy::compiler`.
  template<char... c> consteval auto operator""_mingw32()
  {
    return _::literal_wrap<_::mingw32_t, c...>();
  }

  //! @ingroup spy_compiler
  //! @brief User-defined suffix for MINGW64 version definition
  //!
  //! `13'2_mingw64` is `spy::mingw64_` at version 13.2.0, compared to `spy::compiler`.
  template<char... c> consteval auto operator""_mingw64()
  {
    return _::literal_wrap<_::mingw64_t, c...>();
  }

  //! @ingroup spy_compiler
  //! @brief User-defined suffix for Intel ICC version definition
  //!
  //! `19'10_intel` is `spy::intel_` at version 19.10.0, the version of ICC 19.1, whose
  //! `__INTEL_COMPILER` is 1910, compared to `spy::compiler`.
  template<char... c> consteval auto operator""_intel()
  {
    return _::literal_wrap<_::intel_t, c...>();
  }

  //! @ingroup spy_compiler
  //! @brief User-defined suffix for Intel DPC++/ICPX version definition
  //!
  //! `2024'2_dpcpp` is `spy::dpcpp_` at version 2024.2.0, compared to `spy::compiler`.
  template<char... c> consteval auto operator""_dpcpp()
  {
    return _::literal_wrap<_::dpcpp_t, c...>();
  }

  //! @ingroup spy_compiler
  //! @brief User-defined suffix for Clang version definition
  //!
  //! `16'0_clang` is `spy::clang_` at version 16.0.0, compared to `spy::compiler`.
  template<char... c> consteval auto operator""_clang()
  {
    return _::literal_wrap<_::clang_t, c...>();
  }

  //! @ingroup spy_compiler
  //! @brief User-defined suffix for G++ version definition
  //!
  //! `13'2_gcc` is `spy::gcc_` at version 13.2.0, compared to `spy::compiler`.
  template<char... c> consteval auto operator""_gcc() { return _::literal_wrap<_::gcc_t, c...>(); }

  //! @ingroup spy_compiler
  //! @brief User-defined suffix for Emscripten version definition
  //!
  //! `3'1'50_em` is `spy::emscripten_` at version 3.1.50, compared to `spy::compiler`.
  template<char... c> consteval auto operator""_em()
  {
    return _::literal_wrap<_::emscripten_t, c...>();
  }

  //! @ingroup spy_compiler
  //! @brief User-defined suffix for ClangCL version definition
  //!
  //! `17'0_clangcl` is `spy::clangcl_` at version 17.0.0, compared to `spy::compiler`.
  template<char... c> consteval auto operator""_clangcl()
  {
    return _::literal_wrap<_::clangcl_t, c...>();
  }
}
