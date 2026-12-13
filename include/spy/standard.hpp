//==================================================================================================
/*
  SPY - C++ Informations Broker
  Copyright : SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#pragma once

// Make sure the proper header is included to detect GNU libc
#include <spy/detail.hpp>

#include <compare>
#include <cstddef>

namespace spy::_
{
  template<int Year> struct cpp_standard_t
  {
    static constexpr int                   year = Year;

    template<int OtherYear> constexpr auto operator<=>(cpp_standard_t<OtherYear>) const
    {
      return year <=> OtherYear;
    }

    template<int OtherYear> constexpr bool operator==(cpp_standard_t<OtherYear>) const
    {
      return year == OtherYear;
    }

    constexpr auto operator<=>(int other_year) const { return year <=> other_year; }

    constexpr bool operator==(int other_year) const { return year == other_year; }

    template<_::stream OS> friend auto& operator<<(OS& os, cpp_standard_t const&)
    {
      if constexpr(Year != 0) return os << "C++" << Year;
      else return os << "Unknown C++ standard version";
    }
  };
}

namespace spy
{
  //================================================================================================
  // C++ Standard detection object type
  //================================================================================================
#if defined(_MSVC_LANG)
#define SPY_RAW_CXX_STANDARD _MSVC_LANG
#else
#define SPY_RAW_CXX_STANDARD __cplusplus
#endif

#if SPY_RAW_CXX_STANDARD > 202302L
#define SPY_CXX_VERSION 26
#elif SPY_RAW_CXX_STANDARD >= 202302L
#define SPY_CXX_VERSION 23
#elif SPY_RAW_CXX_STANDARD >= 202002L
#define SPY_CXX_VERSION 20
#else
#define SPY_CXX_VERSION 0
#endif

  //================================================================================================
  //! @defgroup spy_cpp_standard spy::cpp_standard
  //! @ingroup spy_standards
  //! @brief Detected C++ standard
  //================================================================================================
  //! @ingroup spy_cpp_standard
  //!
  //! `spy::cpp_standard` is C++20, C++23, or C++26. It can be compared to an integer, such as `20`,
  //! or to a literal, such as `20_cpp`, with `==`, `!=`, `<`, `<=`, `>`, and `>=`.
  //!
  //! `SPY_CXX_VERSION` is defined as 20, 23, or 26, and as 0 for an unknown standard.
  //!
  //! @groupheader{Example}
  //! @godbolt{samples/standard.cpp}
  //================================================================================================
  inline constexpr _::cpp_standard_t<SPY_CXX_VERSION> cpp_standard {};
}

namespace spy::literal
{
  //! @defgroup spy_literal_cpp spy::literal::_cpp
  //! @ingroup spy_standards
  //! @brief User-defined literal for C++ standards

  //! @ingroup spy_literal_cpp
  //!
  //! `20_cpp` is C++20. It can be compared to `spy::cpp_standard`. The literal has two digits.
  template<char... c>
    requires(sizeof...(c) == 2)
  consteval auto operator""_cpp()
  {
    return _::cpp_standard_t<_::parse<c...>(0, 2)> {};
  }
}
