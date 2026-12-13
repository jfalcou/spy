//==================================================================================================
/*
  SPY - C++ Informations Broker
  Copyright : SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#pragma once

namespace spy::_
{
  template<int Short, int Integer, int Long, int Pointer> struct data_model_info
  {
    constexpr explicit operator bool() const noexcept;

    template<int Short2, int Integer2, int Long2, int Pointer2>
    constexpr bool
    operator==(data_model_info<Short2, Integer2, Long2, Pointer2> const&) const noexcept
    {
      return (Short == Short2) && (Integer == Integer2) && (Long == Long2) && (Pointer == Pointer2);
    }

    template<_::stream OS> friend auto& operator<<(OS& os, data_model_info const&)
    {
      if constexpr(Pointer == 4 && Integer == 4) return os << "ILP32";
      else if constexpr(Pointer == 4 && Integer == 2) return os << "LP32";
      else if constexpr(Pointer == 8 && Long == 8 && Integer == 8 && Short == 8)
        return os << "SILP64";
      else if constexpr(Pointer == 8 && Long == 8 && Integer == 8 && Short == 2)
        return os << "ILP64";
      else if constexpr(Pointer == 8 && Long == 4 && Integer == 4 && Short == 2)
        return os << "LLP64";
      else if constexpr(Pointer == 8 && Long == 8 && Integer == 4 && Short == 2)
        return os << "LP64";
      else return os << "Unknown data model";
    }
  };
}

namespace spy
{
  using data_model_type =
      _::data_model_info<sizeof(short), sizeof(int), sizeof(long), sizeof(void*)>;

  //================================================================================================
  //! @defgroup spy_data_model spy::data_model
  //! @ingroup spy_platform
  //! @brief Detected data model
  //================================================================================================
  //! @ingroup spy_data_model
  //!
  //! `spy::data_model` identifies the sizes of `short`, `int`, `long`, and pointers. It can be
  //! compared to the values in the table with `==` and `!=`.
  //!
  //! A value in the table converts to `true` if it is the data model of the target.
  //!
  //! @groupheader{Supported Values}
  //!
  //! Name           | Sizes
  //! -------------- | -------------------------------------------------
  //! `spy::ilp32_`  | 32-bit `int`, `long`, and pointers
  //! `spy::lp32_`   | 16-bit `int`, 32-bit `long` and pointers
  //! `spy::silp64_` | 64-bit `short`, `int`, `long`, and pointers
  //! `spy::ilp64_`  | 64-bit `int`, `long`, and pointers
  //! `spy::llp64_`  | 32-bit `int` and `long`, 64-bit pointers
  //! `spy::lp64_`   | 32-bit `int`, 64-bit `long` and pointers
  //!
  //! @groupheader{Example}
  //! @godbolt{samples/data_model.cpp}
  //================================================================================================
  constexpr inline auto data_model = data_model_type {};
}

namespace spy::_
{
  template<int Short, int Integer, int Long, int Pointer>
  constexpr data_model_info<Short, Integer, Long, Pointer>::operator bool() const noexcept
  {
    return spy::data_model == *this;
  }
}

namespace spy
{
  //================================================================================================
  // Data model detector stand-alone instances
  //================================================================================================
  constexpr inline auto ilp32_  = _::data_model_info<2, 4, sizeof(long), 4> {};
  constexpr inline auto lp32_   = _::data_model_info<2, 2, sizeof(long), 4> {};
  constexpr inline auto silp64_ = _::data_model_info<8, 8, 8, 8> {};
  constexpr inline auto ilp64_  = _::data_model_info<2, 8, 8, 8> {};
  constexpr inline auto llp64_  = _::data_model_info<2, 4, 4, 8> {};
  constexpr inline auto lp64_   = _::data_model_info<2, 4, 8, 8> {};
}
