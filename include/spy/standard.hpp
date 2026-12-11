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
  //! @ingroup spy_standards
  //! @brief C++ standard version reporting value
  //!
  //! The `spy::cpp_standard` object can be compared to any other C++ standard related value to
  //! verify if the code being compiled with a specific version of the C++ standard. It reports
  //! `20`, `23` or `26`, and `0` when the standard version is unknown.
  //!
  //! The targeted version is specified either as an integer or with the `_cpp` literal.
  //!
  //! `SPY_CXX_VERSION` is defined to the same number.
  //!
  //! @groupheader{Example}
  //! @godbolt{samples/standard.cpp}
  //================================================================================================
  inline constexpr _::cpp_standard_t<SPY_CXX_VERSION> cpp_standard {};
}

namespace spy::literal
{
  //! @ingroup spy_standards
  //! @brief User-defined suffix for C++ standard definition
  //!
  //! `20_cpp` is C++20, compared to `spy::cpp_standard`. The literal takes two digits.
  template<char... c>
    requires(sizeof...(c) == 2)
  consteval auto operator""_cpp()
  {
    return _::cpp_standard_t<_::parse<c...>(0, 2)> {};
  }
}
