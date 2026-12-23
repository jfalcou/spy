//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

// Make sure the proper header is included to detect libstd
#include <spy/detail.hpp>

#include <cstddef>

namespace spy::_
{
  enum class stdlib
  {
    undefined_ = -1,
    libcpp_,
    gnucpp_
  };

  template<stdlib Lib, int M, int N, int P> struct stdlib_info
  {
    static constexpr stdlib              vendor  = Lib;
    static constexpr version_id<M, N, P> version = {};

    constexpr explicit                   operator bool() const noexcept;

    template<stdlib C2, int M2, int N2, int P2>
    friend constexpr bool operator==(stdlib_info, stdlib_info<C2, M2, N2, P2>) noexcept
    {
      return C2 == vendor && (M == -1 || M2 == -1 || version == version_id<M2, N2, P2> {});
    }

    template<stdlib C2, int M2, int N2, int P2>
    friend constexpr std::partial_ordering operator<=>(stdlib_info,
                                                       stdlib_info<C2, M2, N2, P2>) noexcept
    {
      if constexpr(vendor != C2) return std::partial_ordering::unordered;
      else if constexpr(M == -1 || M2 == -1) return std::partial_ordering::equivalent;
      else return version <=> version_id<M2, N2, P2> {};
    }

    template<_::stream OS> friend auto& operator<<(OS& os, stdlib_info const&)
    {
      if(Lib == stdlib::libcpp_) return os << "libc++ Standard C++ Library " << version;
      if(Lib == stdlib::gnucpp_) return os << "GNU Standard C++ Library " << version;

      return os << "Undefined Standard C++ Library";
    }
  };

  template<int M, int N, int P> using libcpp_t = stdlib_info<stdlib::libcpp_, M, N, P>;
  template<int M, int N, int P> using gnucpp_t = stdlib_info<stdlib::gnucpp_, M, N, P>;
}

namespace spy
{
#if defined(_LIBCPP_VERSION)
#define SPY_STDLIB_IS_LIBCPP
#if _LIBCPP_VERSION >= 160000
  using stdlib_type =
      _::libcpp_t<_LIBCPP_VERSION / 10000, (_LIBCPP_VERSION / 100) % 100, _LIBCPP_VERSION % 100>;
#else
  using stdlib_type = _::libcpp_t<_LIBCPP_VERSION / 1000, 0, 0>;
#endif
#elif defined(__GLIBCXX__)
#define SPY_STDLIB_IS_GLIBCXX
#define SPY0 (__GLIBCXX__ / 100)
  using stdlib_type = _::gnucpp_t<(SPY0 / 100) % 10000, SPY0 % 100, __GLIBCXX__ % 100>;
#undef SPY0
#else
#define SPY_STDLIB_IS_UNKNOWN
  using stdlib_type = _::stdlib_info<_::stdlib::undefined_, -1, 0, 0>;
#endif

  //================================================================================================
  //! @defgroup spy_stdlib spy::stdlib
  //! @ingroup spy_standards
  //! @brief Detected C++ standard library
  //================================================================================================
  //! @ingroup spy_stdlib
  //!
  //! `spy::stdlib` can be compared to the values in the table with `==` and `!=`. It can also be
  //! compared to a [version](@ref tutorial-versions), such as `17'0_libcpp`, with `==`, `!=`, `<`,
  //! `<=`, `>`, and `>=`.
  //!
  //! The version of libstdc++ is its release date, given by `__GLIBCXX__`.
  //!
  //! A value in the table converts to `true` if it is the C++ standard library of the build.
  //!
  //! @groupheader{Supported Values}
  //!
  //! Name              | Library                  | Macro
  //! ----------------- | ------------------------ | -----------------------
  //! `spy::libcpp_`    | LLVM libc++              | `SPY_STDLIB_IS_LIBCPP`
  //! `spy::gnucpp_`    | GNU libstdc++            | `SPY_STDLIB_IS_GLIBCXX`
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/stdlib.cpp,snippet}
  //================================================================================================
  constexpr inline auto stdlib = stdlib_type {};
}

namespace spy::_
{
  template<stdlib SLib, int M, int N, int P>
  constexpr stdlib_info<SLib, M, N, P>::operator bool() const noexcept
  {
    return spy::stdlib == *this;
  }
}

namespace spy
{
  //================================================================================================
  //! @defgroup spy_stdlib_values C++ Standard Library Values
  //! @ingroup spy_standards
  //! @brief Named values of `spy::stdlib` and their macros
  //================================================================================================

  //! @defgroup spy_libcpp spy::libcpp_
  //! @ingroup spy_stdlib_values
  //! @brief LLVM libc++ library

  //! @ingroup spy_libcpp
  //!
  //! `spy::libcpp_` converts to `true`, and is equal to `spy::stdlib`, when the C++ standard
  //! library is libc++. It is equivalent to every [version](@ref tutorial-versions) of libc++.
  constexpr inline auto libcpp_ = _::libcpp_t<-1, 0, 0> {};

  //! @defgroup spy_gnucpp spy::gnucpp_
  //! @ingroup spy_stdlib_values
  //! @brief GNU libstdc++ library

  //! @ingroup spy_gnucpp
  //!
  //! `spy::gnucpp_` converts to `true`, and is equal to `spy::stdlib`, when the C++ standard
  //! library is libstdc++. It is equivalent to every [version](@ref tutorial-versions) of
  //! libstdc++. Its versions are release dates, such as `2024'9'4_gnucpp`.
  constexpr inline auto gnucpp_ = _::gnucpp_t<-1, 0, 0> {};
}

namespace spy::literal
{
  //! @defgroup spy_literal_libcpp spy::literal::_libcpp
  //! @ingroup spy_standards
  //! @brief User-defined literal for libc++ versions

  //! @ingroup spy_literal_libcpp
  //!
  //! `17'0_libcpp` is [version](@ref tutorial-versions) 17.0.0 of libc++. It can be compared to
  //! `spy::stdlib`.
  template<char... c> consteval auto operator""_libcpp()
  {
    return _::literal_wrap<_::libcpp_t, c...>();
  }

  //! @defgroup spy_literal_gnucpp spy::literal::_gnucpp
  //! @ingroup spy_standards
  //! @brief User-defined literal for libstdc++ versions

  //! @ingroup spy_literal_gnucpp
  //!
  //! `2024'9'4_gnucpp` is the libstdc++ [release](@ref tutorial-versions) of 2024-09-04. It can be
  //! compared to `spy::stdlib`.
  template<char... c> consteval auto operator""_gnucpp()
  {
    return _::literal_wrap<_::gnucpp_t, c...>();
  }
}
