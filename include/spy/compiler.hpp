//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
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
      if(Compiler == clangcl_) return os << "Clang with MSVC-like command-line " << version;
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
  using compiler_type = _::compilers_info<_::compilers::undefined_, -1, 0, 0>;
#endif

  //================================================================================================
  //! @defgroup spy_compiler spy::compiler
  //! @ingroup spy_compilers
  //! @brief Detected compiler
  //================================================================================================
  //! @ingroup spy_compiler
  //!
  //! `spy::compiler` can be compared to the values in the table with `==` and `!=`. It can also be
  //! compared to a [version](@ref tutorial-versions), such as `16'0_clang`, with `==`, `!=`, `<`,
  //! `<=`, `>`, and `>=`.
  //!
  //! A value in the table converts to `true` if it is the compiler of the current translation unit.
  //!
  //! Apple Clang is reported as `spy::clang_`, with the Apple version number.
  //!
  //! @groupheader{Supported Values}
  //!
  //! Name               | Compiler                              | Macro
  //! ------------------ | ------------------------------------- | -----------------------------
  //! `spy::clang_`      | clang                                 | `SPY_COMPILER_IS_CLANG`
  //! `spy::clangcl_`    | Clang-CL, clang on the MSVC toolchain | `SPY_COMPILER_IS_CLANGCL`
  //! `spy::dpcpp_`      | Intel DPC++/ICPX                      | `SPY_COMPILER_IS_INTEL_DPCPP`
  //! `spy::emscripten_` | Emscripten                            | `SPY_COMPILER_IS_EMSCRIPTEN`
  //! `spy::gcc_`        | g++                                   | `SPY_COMPILER_IS_GCC`
  //! `spy::intel_`      | Intel ICC                             | `SPY_COMPILER_IS_INTEL`
  //! `spy::mingw32_`    | MINGW32                               | `SPY_COMPILER_IS_MINGW32`
  //! `spy::mingw64_`    | MINGW64                               | `SPY_COMPILER_IS_MINGW64`
  //! `spy::msvc_`       | Microsoft Visual Studio               | `SPY_COMPILER_IS_MSVC`
  //! `spy::nvcc_`       | NVIDIA NVCC                           | `SPY_COMPILER_IS_NVCC`
  //! `spy::nvhpc_`      | NVIDIA HPC SDK nvc++                  | `SPY_COMPILER_IS_NVHPC`
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/compiler.cpp,snippet}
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
  //! @defgroup spy_compiler_values Compiler Values
  //! @ingroup spy_compilers
  //! @brief Named values of `spy::compiler` and their macros
  //================================================================================================

  //! @defgroup spy_clang spy::clang_
  //! @ingroup spy_compiler_values
  //! @brief clang compiler.

  //! @ingroup spy_clang
  //!
  //! `spy::clang_` converts to `true`, and is equal to `spy::compiler`, when the compiler is clang.
  //! It is equivalent to every [version](@ref tutorial-versions) of clang.
  constexpr inline auto clang_      = _::clang_t<-1, 0, 0> {};

  //! @defgroup spy_clangcl spy::clangcl_
  //! @ingroup spy_compiler_values
  //! @brief Clang-CL compiler

  //! @ingroup spy_clangcl
  //!
  //! `spy::clangcl_` converts to `true`, and is equal to `spy::compiler`, when the compiler is
  //! Clang-CL. It is equivalent to every [version](@ref tutorial-versions) of Clang-CL.
  constexpr inline auto clangcl_    = _::clangcl_t<-1, 0, 0> {};

  //! @defgroup spy_dpcpp spy::dpcpp_
  //! @ingroup spy_compiler_values
  //! @brief Intel DPC++/ICPX compiler

  //! @ingroup spy_dpcpp
  //!
  //! `spy::dpcpp_` converts to `true`, and is equal to `spy::compiler`, when the compiler is Intel
  //! DPC++/ICPX. It is equivalent to every [version](@ref tutorial-versions) of Intel DPC++/ICPX.
  constexpr inline auto dpcpp_      = _::dpcpp_t<-1, 0, 0> {};

  //! @defgroup spy_emscripten spy::emscripten_
  //! @ingroup spy_compiler_values
  //! @brief Emscripten compiler

  //! @ingroup spy_emscripten
  //!
  //! `spy::emscripten_` converts to `true`, and is equal to `spy::compiler`, when the compiler is
  //! Emscripten. It is equivalent to every [version](@ref tutorial-versions) of Emscripten.
  constexpr inline auto emscripten_ = _::emscripten_t<-1, 0, 0> {};

  //! @defgroup spy_gcc spy::gcc_
  //! @ingroup spy_compiler_values
  //! @brief g++ compiler.

  //! @ingroup spy_gcc
  //!
  //! `spy::gcc_` converts to `true`, and is equal to `spy::compiler`, when the compiler is g++. It
  //! is equivalent to every [version](@ref tutorial-versions) of g++.
  constexpr inline auto gcc_        = _::gcc_t<-1, 0, 0> {};

  //! @defgroup spy_intel spy::intel_
  //! @ingroup spy_compiler_values
  //! @brief Intel ICC compiler

  //! @ingroup spy_intel
  //!
  //! `spy::intel_` converts to `true`, and is equal to `spy::compiler`, when the compiler is Intel
  //! ICC. It is equivalent to every [version](@ref tutorial-versions) of Intel ICC.
  constexpr inline auto intel_      = _::intel_t<-1, 0, 0> {};

  //! @defgroup spy_mingw32 spy::mingw32_
  //! @ingroup spy_compiler_values
  //! @brief MinGW compiler for 32-bit targets

  //! @ingroup spy_mingw32
  //!
  //! `spy::mingw32_` converts to `true`, and is equal to `spy::compiler`, when the compiler is
  //! MinGW for a 32-bit target. It is equivalent to every [version](@ref tutorial-versions) of
  //! MinGW for a 32-bit target.
  constexpr inline auto mingw32_    = _::mingw32_t<-1, 0, 0> {};

  //! @defgroup spy_mingw64 spy::mingw64_
  //! @ingroup spy_compiler_values
  //! @brief MinGW compiler for 64-bit targets

  //! @ingroup spy_mingw64
  //!
  //! `spy::mingw64_` converts to `true`, and is equal to `spy::compiler`, when the compiler is
  //! MinGW for a 64-bit target. It is equivalent to every [version](@ref tutorial-versions) of
  //! MinGW for a 64-bit target.
  constexpr inline auto mingw64_    = _::mingw64_t<-1, 0, 0> {};

  //! @defgroup spy_msvc spy::msvc_
  //! @ingroup spy_compiler_values
  //! @brief MSVC compiler

  //! @ingroup spy_msvc
  //!
  //! `spy::msvc_` converts to `true`, and is equal to `spy::compiler`, when the compiler is MSVC.
  //! It is equivalent to every [version](@ref tutorial-versions) of MSVC.
  constexpr inline auto msvc_       = _::msvc_t<-1, 0, 0> {};

  //! @defgroup spy_nvcc spy::nvcc_
  //! @ingroup spy_compiler_values
  //! @brief NVCC compiler

  //! @ingroup spy_nvcc
  //!
  //! `spy::nvcc_` converts to `true`, and is equal to `spy::compiler`, when the compiler is NVCC.
  //! It is equivalent to every [version](@ref tutorial-versions) of NVCC.
  constexpr inline auto nvcc_       = _::nvcc_t<-1, 0, 0> {};

  //! @defgroup spy_nvhpc spy::nvhpc_
  //! @ingroup spy_compiler_values
  //! @brief nvc++ compiler of the NVIDIA HPC SDK.

  //! @ingroup spy_nvhpc
  //!
  //! `spy::nvhpc_` converts to `true`, and is equal to `spy::compiler`, when the compiler is nvc++.
  //! It is equivalent to every [version](@ref tutorial-versions) of nvc++.
  constexpr inline auto nvhpc_      = _::nvhpc_t<-1, 0, 0> {};
}

namespace spy::literal
{
  //! @defgroup spy_literal_nvcc spy::literal::_nvcc
  //! @ingroup spy_compilers
  //! @brief User-defined literal for NVCC versions

  //! @ingroup spy_literal_nvcc
  //!
  //! `12'4_nvcc` is [version](@ref tutorial-versions) 12.4.0 of NVCC. It can be compared to
  //! `spy::compiler`.
  template<char... c> consteval auto operator""_nvcc()
  {
    return _::literal_wrap<_::nvcc_t, c...>();
  }

  //! @defgroup spy_literal_nvhpc spy::literal::_nvhpc
  //! @ingroup spy_compilers
  //! @brief User-defined literal for NVIDIA HPC SDK versions

  //! @ingroup spy_literal_nvhpc
  //!
  //! `24'5_nvhpc` is [version](@ref tutorial-versions) 24.5.0 of the NVIDIA HPC SDK. It can be
  //! compared to `spy::compiler`.
  template<char... c> consteval auto operator""_nvhpc()
  {
    return _::literal_wrap<_::nvhpc_t, c...>();
  }

  //! @defgroup spy_literal_msvc spy::literal::_msvc
  //! @ingroup spy_compilers
  //! @brief User-defined literal for MSVC versions

  //! @ingroup spy_literal_msvc
  //!
  //! `19'38_msvc` is [version](@ref tutorial-versions) 19.38.0 of MSVC. It can be compared to
  //! `spy::compiler`.
  template<char... c> consteval auto operator""_msvc()
  {
    return _::literal_wrap<_::msvc_t, c...>();
  }

  //! @defgroup spy_literal_mingw32 spy::literal::_mingw32
  //! @ingroup spy_compilers
  //! @brief User-defined literal for MINGW32 versions

  //! @ingroup spy_literal_mingw32
  //!
  //! `13'2_mingw32` is [version](@ref tutorial-versions) 13.2.0 of MINGW32. It can be compared to
  //! `spy::compiler`.
  template<char... c> consteval auto operator""_mingw32()
  {
    return _::literal_wrap<_::mingw32_t, c...>();
  }

  //! @defgroup spy_literal_mingw64 spy::literal::_mingw64
  //! @ingroup spy_compilers
  //! @brief User-defined literal for MINGW64 versions

  //! @ingroup spy_literal_mingw64
  //!
  //! `13'2_mingw64` is [version](@ref tutorial-versions) 13.2.0 of MINGW64. It can be compared to
  //! `spy::compiler`.
  template<char... c> consteval auto operator""_mingw64()
  {
    return _::literal_wrap<_::mingw64_t, c...>();
  }

  //! @defgroup spy_literal_intel spy::literal::_intel
  //! @ingroup spy_compilers
  //! @brief User-defined literal for Intel ICC versions

  //! @ingroup spy_literal_intel
  //!
  //! `19'10_intel` is [version](@ref tutorial-versions) 19.1 of Intel ICC, for which
  //! `__INTEL_COMPILER` is 1910. It can be compared to `spy::compiler`.
  template<char... c> consteval auto operator""_intel()
  {
    return _::literal_wrap<_::intel_t, c...>();
  }

  //! @defgroup spy_literal_dpcpp spy::literal::_dpcpp
  //! @ingroup spy_compilers
  //! @brief User-defined literal for Intel DPC++/ICPX versions

  //! @ingroup spy_literal_dpcpp
  //!
  //! `2024'2_dpcpp` is [version](@ref tutorial-versions) 2024.2.0 of Intel DPC++/ICPX. It can be
  //! compared to `spy::compiler`.
  template<char... c> consteval auto operator""_dpcpp()
  {
    return _::literal_wrap<_::dpcpp_t, c...>();
  }

  //! @defgroup spy_literal_clang spy::literal::_clang
  //! @ingroup spy_compilers
  //! @brief User-defined literal for clang versions

  //! @ingroup spy_literal_clang
  //!
  //! `16'0_clang` is [version](@ref tutorial-versions) 16.0.0 of clang. It can be compared to
  //! `spy::compiler`.
  template<char... c> consteval auto operator""_clang()
  {
    return _::literal_wrap<_::clang_t, c...>();
  }

  //! @defgroup spy_literal_gcc spy::literal::_gcc
  //! @ingroup spy_compilers
  //! @brief User-defined literal for g++ versions

  //! @ingroup spy_literal_gcc
  //!
  //! `13'2_gcc` is [version](@ref tutorial-versions) 13.2.0 of g++. It can be compared to
  //! `spy::compiler`.
  template<char... c> consteval auto operator""_gcc() { return _::literal_wrap<_::gcc_t, c...>(); }

  //! @defgroup spy_literal_em spy::literal::_em
  //! @ingroup spy_compilers
  //! @brief User-defined literal for Emscripten versions

  //! @ingroup spy_literal_em
  //!
  //! `3'1'50_em` is [version](@ref tutorial-versions) 3.1.50 of Emscripten. It can be compared to
  //! `spy::compiler`.
  template<char... c> consteval auto operator""_em()
  {
    return _::literal_wrap<_::emscripten_t, c...>();
  }

  //! @defgroup spy_literal_clangcl spy::literal::_clangcl
  //! @ingroup spy_compilers
  //! @brief User-defined literal for Clang-CL versions

  //! @ingroup spy_literal_clangcl
  //!
  //! `17'0_clangcl` is [version](@ref tutorial-versions) 17.0.0 of Clang-CL. It can be compared to
  //! `spy::compiler`.
  template<char... c> consteval auto operator""_clangcl()
  {
    return _::literal_wrap<_::clangcl_t, c...>();
  }
}
