//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

// Make sure the proper header is included to detect GNU libc
#include <spy/detail.hpp>

#include <compare>
#include <cstddef>

namespace spy::_
{
  enum class libC
  {
    undefined_ = -1,
    cloudabi_,
    uc_,
    vms_,
    zos_,
    gnu_
  };

  template<libC Lib, int M, int N, int P> struct libc_info
  {
    static constexpr libC                vendor  = Lib;
    static constexpr version_id<M, N, P> version = {};

    constexpr explicit                   operator bool() const noexcept;

    template<libC C2, int M2, int N2, int P2>
    friend constexpr bool operator==(libc_info, libc_info<C2, M2, N2, P2>) noexcept
    {
      return C2 == vendor && (M == -1 || M2 == -1 || version == version_id<M2, N2, P2> {});
    }

    template<libC C2, int M2, int N2, int P2>
    friend constexpr std::partial_ordering operator<=>(libc_info,
                                                       libc_info<C2, M2, N2, P2>) noexcept
    {
      if constexpr(vendor != C2) return std::partial_ordering::unordered;
      else if constexpr(M == -1 || M2 == -1) return std::partial_ordering::equivalent;
      else return version <=> version_id<M2, N2, P2> {};
    }

    template<_::stream OS> friend auto& operator<<(OS& os, libc_info const&)
    {
      using enum libC;
      if(vendor == cloudabi_) return os << "CloudABI Standard C Library " << version;
      if(vendor == uc_) return os << "uClibc Standard C Library " << version;
      if(vendor == vms_) return os << "VMS Standard C Library " << version;
      if(vendor == zos_) return os << "z/OS Standard C Library " << version;
      if(vendor == gnu_) return os << "GNU Standard C Library " << version;

      return os << "Undefined Standard C Library";
    }
  };

  template<int M, int N, int P> using cloudabi_t = libc_info<libC::cloudabi_, M, N, P>;
  template<int M, int N, int P> using uc_t       = libc_info<libC::uc_, M, N, P>;
  template<int M, int N, int P> using vms_t      = libc_info<libC::vms_, M, N, P>;
  template<int M, int N, int P> using zos_t      = libc_info<libC::zos_, M, N, P>;
  template<int M, int N, int P> using gnu_t      = libc_info<libC::gnu_, M, N, P>;
}

namespace spy
{
  //================================================================================================
  // LIBC detection object type
  //================================================================================================
#if defined(__cloudlibc__)
#define SPY_LIBC_IS_CLOUDABI
  using libc_type = _::cloudabi_t<__cloudlibc_major__, __cloudlibc_minor__, 0>;
#elif defined(__GLIBC__)
#define SPY_LIBC_IS_GNU
  using libc_type = _::gnu_t<__GLIBC__, __GLIBC_MINOR__, 0>;
#elif defined(__GNU_LIBRARY__)
#define SPY_LIBC_IS_GNU
  using libc_type = _::gnu_t<__GNU_LIBRARY__, __GNU_LIBRARY_MINOR__, 0>;
#elif defined(__UCLIBC__)
#define SPY_LIBC_IS_UCLIBC
  using libc_type = _::uc_t<__UCLIBC_MAJOR__, __UCLIBC_MINOR__, __UCLIBC_SUBLEVEL__>;
#elif defined(__CRTL_VER)
#define SPY_LIBC_IS_VMS
#define SPY0 (__CRTL_VER / 100)
  using libc_type = _::vms_t<(SPY0 / 100000) % 100, (SPY0 / 1000) % 100, (SPY0) % 100>;
#undef SPY0
#elif defined(__LIBREL__)
#define SPY_LIBC_IS_ZOS
  using libc_type = _::zos_t < (__LIBREL__ & 0xF000000) >> 24, (__LIBREL__ & 0xFF0000) >> 16,
        (__LIBREL__ & 0xFFFF) > ;
#else
#define SPY_LIBC_IS_UNKNOWN
  using libc_type = _::libc_info<_::libC::undefined_, -1, 0, 0>;
#endif

  //================================================================================================
  //! @defgroup spy_libc spy::libc
  //! @ingroup spy_standards
  //! @brief Detected C standard library
  //================================================================================================
  //! @ingroup spy_libc
  //!
  //! `spy::libc` can be compared to the values in the table with `==` and `!=`. It can also be
  //! compared to a [version](@ref tutorial-versions), such as `2'35_gnu`, with `==`, `!=`, `<`,
  //! `<=`,
  //! `>`, and `>=`.
  //!
  //! A value in the table converts to `true` if it is the C standard library of the build.
  //!
  //! @groupheader{Supported Values}
  //!
  //! Name              | Library  | Macro
  //! ----------------- | -------- | ----------------------
  //! `spy::cloudabi_`  | CloudABI | `SPY_LIBC_IS_CLOUDABI`
  //! `spy::uc_`        | uClibc   | `SPY_LIBC_IS_UCLIBC`
  //! `spy::vms_`       | VMS      | `SPY_LIBC_IS_VMS`
  //! `spy::zos_`       | z/OS     | `SPY_LIBC_IS_ZOS`
  //! `spy::gnu_`       | GNU      | `SPY_LIBC_IS_GNU`
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/libc.cpp,snippet}
  //================================================================================================
  constexpr inline auto libc = libc_type {};
}

namespace spy::_
{
  template<libC C, int M, int N, int P>
  constexpr libc_info<C, M, N, P>::operator bool() const noexcept
  {
    return spy::libc == *this;
  }
}

namespace spy
{
  //================================================================================================
  //! @defgroup spy_libc_values C Standard Library Values
  //! @ingroup spy_standards
  //! @brief Named values of `spy::libc` and their macros
  //================================================================================================

  //! @defgroup spy_cloudabi spy::cloudabi_
  //! @ingroup spy_libc_values
  //! @brief CloudABI C library

  //! @ingroup spy_cloudabi
  //!
  //! `spy::cloudabi_` converts to `true`, and is equal to `spy::libc`, when the C standard library
  //! is the CloudABI libc. It is equivalent to every [version](@ref tutorial-versions) of the
  //! CloudABI libc.
  constexpr inline auto cloudabi_ = _::cloudabi_t<-1, 0, 0> {};

  //! @defgroup spy_uc spy::uc_
  //! @ingroup spy_libc_values
  //! @brief uClibc C library.

  //! @ingroup spy_uc
  //!
  //! `spy::uc_` converts to `true`, and is equal to `spy::libc`, when the C standard library is
  //! uClibc. It is equivalent to every [version](@ref tutorial-versions) of uClibc.
  constexpr inline auto uc_       = _::uc_t<-1, 0, 0> {};

  //! @defgroup spy_vms spy::vms_
  //! @ingroup spy_libc_values
  //! @brief VMS C library

  //! @ingroup spy_vms
  //!
  //! `spy::vms_` converts to `true`, and is equal to `spy::libc`, when the C standard library is
  //! the VMS libc. It is equivalent to every [version](@ref tutorial-versions) of the VMS libc.
  constexpr inline auto vms_      = _::vms_t<-1, 0, 0> {};

  //! @defgroup spy_zos spy::zos_
  //! @ingroup spy_libc_values
  //! @brief z/OS C library.

  //! @ingroup spy_zos
  //!
  //! `spy::zos_` converts to `true`, and is equal to `spy::libc`, when the C standard library is
  //! the z/OS libc. It is equivalent to every [version](@ref tutorial-versions) of the z/OS libc.
  constexpr inline auto zos_      = _::zos_t<-1, 0, 0> {};

  //! @defgroup spy_gnu spy::gnu_
  //! @ingroup spy_libc_values
  //! @brief GNU C library

  //! @ingroup spy_gnu
  //!
  //! `spy::gnu_` converts to `true`, and is equal to `spy::libc`, when the C standard library is
  //! the GNU libc. It is equivalent to every [version](@ref tutorial-versions) of the GNU libc.
  constexpr inline auto gnu_      = _::gnu_t<-1, 0, 0> {};
}

namespace spy::literal
{
  //! @defgroup spy_literal_cloud spy::literal::_cloud
  //! @ingroup spy_standards
  //! @brief User-defined literal for CloudABI libc versions

  //! @ingroup spy_literal_cloud
  //!
  //! `0'1_cloud` is [version](@ref tutorial-versions) 0.1.0 of the CloudABI libc. It can be
  //! compared to `spy::libc`.
  template<char... c> consteval auto operator""_cloud()
  {
    return _::literal_wrap<_::cloudabi_t, c...>();
  }

  //! @defgroup spy_literal_uc spy::literal::_uc
  //! @ingroup spy_standards
  //! @brief User-defined literal for uClibc versions

  //! @ingroup spy_literal_uc
  //!
  //! `1'0'45_uc` is [version](@ref tutorial-versions) 1.0.45 of uClibc. It can be compared to
  //! `spy::libc`.
  template<char... c> consteval auto operator""_uc() { return _::literal_wrap<_::uc_t, c...>(); }

  //! @defgroup spy_literal_vms spy::literal::_vms
  //! @ingroup spy_standards
  //! @brief User-defined literal for VMS libc versions

  //! @ingroup spy_literal_vms
  //!
  //! `8'4_vms` is [version](@ref tutorial-versions) 8.4.0 of the VMS libc. It can be compared to
  //! `spy::libc`.
  template<char... c> consteval auto operator""_vms() { return _::literal_wrap<_::vms_t, c...>(); }

  //! @defgroup spy_literal_zos spy::literal::_zos
  //! @ingroup spy_standards
  //! @brief User-defined literal for z/OS libc versions

  //! @ingroup spy_literal_zos
  //!
  //! `2'5_zos` is [version](@ref tutorial-versions) 2.5.0 of the z/OS libc. It can be compared to
  //! `spy::libc`.
  template<char... c> consteval auto operator""_zos() { return _::literal_wrap<_::zos_t, c...>(); }

  //! @defgroup spy_literal_gnu spy::literal::_gnu
  //! @ingroup spy_standards
  //! @brief User-defined literal for GNU libc versions

  //! @ingroup spy_literal_gnu
  //!
  //! `2'35_gnu` is [version](@ref tutorial-versions) 2.35.0 of the GNU libc. It can be compared to
  //! `spy::libc`.
  template<char... c> consteval auto operator""_gnu() { return _::literal_wrap<_::gnu_t, c...>(); }
}
