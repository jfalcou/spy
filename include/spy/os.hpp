//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#if defined(__APPLE__) || defined(__APPLE_CC__) || defined(macintosh)
#include <AvailabilityMacros.h>
#endif

namespace spy::_
{
  enum class systems
  {
    undefined_ = -1,
    android_,
    bsd_,
    cygwin_,
    ios_,
    linux_,
    macos_,
    unix_,
    windows_
  };

  template<systems OpSys> struct os_info
  {
    static constexpr systems            vendor = OpSys;

    constexpr explicit                  operator bool() const noexcept;

    template<systems C2> constexpr bool operator==(os_info<C2> const&) const noexcept
    {
      return C2 == vendor;
    }

    template<_::stream OS> friend auto& operator<<(OS& os, os_info const&)
    {
      using enum systems;
      if(OpSys == android_) return os << "Android";
      if(OpSys == bsd_) return os << "BSD";
      if(OpSys == cygwin_) return os << "Cygwin";
      if(OpSys == ios_) return os << "iOS";
      if(OpSys == linux_) return os << "Linux";
      if(OpSys == macos_) return os << "macOS";
      if(OpSys == unix_) return os << "UNIX";
      if(OpSys == windows_) return os << "Windows";

      return os << "Undefined Operating System";
    }
  };
}

namespace spy
{
#if defined(__ANDROID__)
#define SPY_OS_IS_ANDROID
  using os_type = _::os_info<_::systems::android_>;
#elif defined(__FreeBSD__) || defined(__NetBSD__) || defined(__OpenBSD__) ||                       \
    defined(__DragonFly__) || defined(_SYSTYPE_BSD)
#define SPY_OS_IS_BSD
  using os_type = _::os_info<_::systems::bsd_>;
#elif defined(__CYGWIN__)
#define SPY_OS_IS_CYGWIN
  using os_type = _::os_info<_::systems::cygwin_>;
#elif defined(__APPLE__) && defined(__MACH__) &&                                                   \
    defined(__ENVIRONMENT_IPHONE_OS_VERSION_MIN_REQUIRED__)
#define SPY_OS_IS_IOS
  using os_type = _::os_info<_::systems::ios_>;
#elif defined(linux) || defined(__linux)
#define SPY_OS_IS_LINUX
  using os_type = _::os_info<_::systems::linux_>;
#elif defined(macintosh) || defined(Macintosh) || (defined(__APPLE__) && defined(__MACH__))
#define SPY_OS_IS_MACOS
  using os_type = _::os_info<_::systems::macos_>;
#elif defined(unix) || defined(__unix) || defined(_XOPEN_SOURCE) || defined(_POSIX_SOURCE)
#define SPY_OS_IS_UNIX
  using os_type = _::os_info<_::systems::unix_>;
#elif defined(_WIN32) || defined(_WIN64) || defined(__WIN32__) || defined(__TOS_WIN__) ||          \
    defined(__WINDOWS__)
#define SPY_OS_IS_WINDOWS
  using os_type = _::os_info<_::systems::windows_>;
#else
#define SPY_OS_IS_UNKNOWN
  using os_type = _::os_info<_::systems::undefined_>;
#endif

  //================================================================================================
  //! @defgroup spy_operating_system spy::operating_system
  //! @ingroup spy_platform
  //! @brief Detected operating system
  //================================================================================================
  //! @ingroup spy_operating_system
  //!
  //! `spy::operating_system` can be compared to the values in the table with `==` and `!=`.
  //!
  //! A value in the table converts to `true` if it is the operating system of the target.
  //!
  //! @groupheader{Supported Values}
  //!
  //! Name            | Operating System | Macro
  //! --------------- | ---------------- | ------------------
  //! `spy::android_` | Android          | `SPY_OS_IS_ANDROID`
  //! `spy::bsd_`     | BSD              | `SPY_OS_IS_BSD`
  //! `spy::cygwin_`  | Cygwin           | `SPY_OS_IS_CYGWIN`
  //! `spy::ios_`     | iOS              | `SPY_OS_IS_IOS`
  //! `spy::linux_`   | Linux            | `SPY_OS_IS_LINUX`
  //! `spy::macos_`   | macOS            | `SPY_OS_IS_MACOS`
  //! `spy::unix_`    | Other UNIX       | `SPY_OS_IS_UNIX`
  //! `spy::windows_` | Windows          | `SPY_OS_IS_WINDOWS`
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/os.cpp,snippet}
  //================================================================================================
  constexpr inline os_type operating_system;
}

namespace spy::_
{
  template<systems OS> constexpr os_info<OS>::operator bool() const noexcept
  {
    return spy::operating_system == *this;
  }
}

namespace spy
{
  //================================================================================================
  //! @defgroup spy_operating_system_values Operating System Values
  //! @ingroup spy_platform
  //! @brief Named values of `spy::operating_system` and their macros
  //================================================================================================

  //! @defgroup spy_android spy::android_
  //! @ingroup spy_operating_system_values
  //! @brief Android operating system

  //! @ingroup spy_android
  //!
  //! `spy::android_` converts to `true`, and is equal to `spy::operating_system`, when the
  //! operating system is Android.
  constexpr inline auto android_ = _::os_info<_::systems::android_> {};

  //! @defgroup spy_bsd spy::bsd_
  //! @ingroup spy_operating_system_values
  //! @brief BSD operating systems

  //! @ingroup spy_bsd
  //!
  //! `spy::bsd_` converts to `true`, and is equal to `spy::operating_system`, when the operating
  //! system is FreeBSD, NetBSD, OpenBSD, or DragonFly BSD.
  constexpr inline auto bsd_     = _::os_info<_::systems::bsd_> {};

  //! @defgroup spy_cygwin spy::cygwin_
  //! @ingroup spy_operating_system_values
  //! @brief Cygwin environment

  //! @ingroup spy_cygwin
  //!
  //! `spy::cygwin_` converts to `true`, and is equal to `spy::operating_system`, when the operating
  //! system is Cygwin.
  constexpr inline auto cygwin_  = _::os_info<_::systems::cygwin_> {};

  //! @defgroup spy_ios spy::ios_
  //! @ingroup spy_operating_system_values
  //! @brief iOS operating system.

  //! @ingroup spy_ios
  //!
  //! `spy::ios_` converts to `true`, and is equal to `spy::operating_system`, when the operating
  //! system is iOS.
  constexpr inline auto ios_     = _::os_info<_::systems::ios_> {};

  //! @defgroup spy_linux spy::linux_
  //! @ingroup spy_operating_system_values
  //! @brief Linux operating system

  //! @ingroup spy_linux
  //!
  //! `spy::linux_` converts to `true`, and is equal to `spy::operating_system`, when the operating
  //! system is Linux.
  constexpr inline auto linux_   = _::os_info<_::systems::linux_> {};

  //! @defgroup spy_macos spy::macos_
  //! @ingroup spy_operating_system_values
  //! @brief macOS operating system.

  //! @ingroup spy_macos
  //!
  //! `spy::macos_` converts to `true`, and is equal to `spy::operating_system`, when the operating
  //! system is macOS.
  constexpr inline auto macos_   = _::os_info<_::systems::macos_> {};

  //! @defgroup spy_unix spy::unix_
  //! @ingroup spy_operating_system_values
  //! @brief Other UNIX operating systems

  //! @ingroup spy_unix
  //!
  //! `spy::unix_` converts to `true`, and is equal to `spy::operating_system`, when the operating
  //! system is a UNIX without a value of its own.
  constexpr inline auto unix_    = _::os_info<_::systems::unix_> {};

  //! @defgroup spy_windows spy::windows_
  //! @ingroup spy_operating_system_values
  //! @brief Windows operating system

  //! @ingroup spy_windows
  //!
  //! `spy::windows_` converts to `true`, and is equal to `spy::operating_system`, when the
  //! operating system is Windows.
  constexpr inline auto windows_ = _::os_info<_::systems::windows_> {};
}

namespace spy::supports
{
#if defined(SPY_DOXYGEN_INVOKED)
  //================================================================================================
  //! @defgroup spy_supports_posix spy::supports::posix_
  //! @ingroup spy_platform
  //! @brief POSIX indicator
  //================================================================================================
  //! @ingroup spy_supports_posix
  //!
  //! Evaluates to `true` when `_POSIX_C_SOURCE` or `_XOPEN_SOURCE` selects POSIX.1-2001 or later,
  //! or when the target is macOS 10.9 or later. The GNU C library defines `_POSIX_C_SOURCE` by
  //! default.
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/posix.cpp,snippet}
  //================================================================================================
  constexpr inline auto posix_ = _::implementation_defined {};
#else
#if (MAC_OS_X_VERSION_MIN_REQUIRED >= 1090) || (_POSIX_C_SOURCE >= 200112L) ||                     \
    (_XOPEN_SOURCE >= 600)
#define SPY_SUPPORTS_POSIX
  constexpr inline auto posix_ = true;
#else
  constexpr inline auto posix_ = false;
#endif
#endif
}
