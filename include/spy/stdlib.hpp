//==================================================================================================
/*
  SPY - C++ Informations Broker
  Copyright : SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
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
  //! @ingroup spy_standards
  //! @brief C++ Standard Library version reporting value
  //!
  //! The `spy::stdlib` object can be compared to any other stdlib related value to verify
  //! if the code being compiled with a specific version of the C++ standard library.
  //!
  //! Any stdlib related value can be checked for equality or ordering for a given version. The
  //! targeted version is then specified using a stdlib-dependent literal.
  //!
  //! Additionally, any stdlib related value is convertible to `bool`. It evaluates to `true` if it
  //! matches the standard library currently used.
  //!
  //! @groupheader{Supported Value}
  //!
  //! Name              | Vendor                   | Macro
  //! ----------------- | ------------------------ | -----------------------
  //! `spy::libcpp_`    | Clang libcpp             | `SPY_STDLIB_IS_LIBCPP`
  //! `spy::gnucpp_`    | GNU C++ standard library | `SPY_STDLIB_IS_GLIBCXX`
  //!
  //! @groupheader{Example}
  //! @godbolt{samples/stdlib.cpp}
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
  // STDLIBs detector stand-alone instances
  //================================================================================================
  constexpr inline auto libcpp_ = _::libcpp_t<-1, 0, 0> {};
  constexpr inline auto gnucpp_ = _::gnucpp_t<-1, 0, 0> {};
}

namespace spy::literal
{
  //! @ingroup spy_standards
  //! @brief User-defined suffix for the libc++ version definition
  //!
  //! `17'0_libcpp` is `spy::libcpp_` at version 17.0.0, compared to `spy::stdlib`.
  template<char... c> consteval auto operator""_libcpp()
  {
    return _::literal_wrap<_::libcpp_t, c...>();
  }

  //! @ingroup spy_standards
  //! @brief User-defined suffix for the libstdc++ version definition
  //!
  //! `2024'9'4_gnucpp` is `spy::gnucpp_` at version 2024.9.4, the release date that `__GLIBCXX__`
  //! gives, compared to `spy::stdlib`.
  template<char... c> consteval auto operator""_gnucpp()
  {
    return _::literal_wrap<_::gnucpp_t, c...>();
  }
}
