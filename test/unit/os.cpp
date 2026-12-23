//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <spy/spy.hpp>
#include <tts/tts.hpp>

#include "text.hpp"

TTS_CASE("spy::operating_system names the target system")
{
#if defined(__ANDROID__)
  TTS_CONSTEXPR_EXPECT(spy::operating_system == spy::android_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::bsd_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::cygwin_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::ios_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::linux_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::macos_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::unix_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::windows_);
#elif defined(__FreeBSD__) || defined(__NetBSD__) || defined(__OpenBSD__) ||                       \
    defined(__DragonFly__) || defined(_SYSTYPE_BSD)
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::android_);
  TTS_CONSTEXPR_EXPECT(spy::operating_system == spy::bsd_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::cygwin_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::ios_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::linux_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::macos_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::unix_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::windows_);
#elif defined(__CYGWIN__)
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::android_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::bsd_);
  TTS_CONSTEXPR_EXPECT(spy::operating_system == spy::cygwin_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::ios_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::linux_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::macos_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::unix_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::windows_);
#elif defined(__APPLE__) && defined(__MACH__) &&                                                   \
    defined(__ENVIRONMENT_IPHONE_OS_VERSION_MIN_REQUIRED__)
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::android_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::bsd_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::cygwin_);
  TTS_CONSTEXPR_EXPECT(spy::operating_system == spy::ios_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::linux_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::macos_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::unix_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::windows_);
#elif defined(linux) || defined(__linux)
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::android_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::bsd_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::cygwin_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::ios_);
  TTS_CONSTEXPR_EXPECT(spy::operating_system == spy::linux_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::macos_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::unix_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::windows_);
#elif defined(macintosh) || defined(Macintosh) || (defined(__APPLE__) && defined(__MACH__))
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::android_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::bsd_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::cygwin_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::ios_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::linux_);
  TTS_CONSTEXPR_EXPECT(spy::operating_system == spy::macos_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::unix_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::windows_);
#elif defined(unix) || defined(__unix) || defined(_XOPEN_SOURCE) || defined(_POSIX_SOURCE)
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::android_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::bsd_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::cygwin_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::ios_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::linux_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::macos_);
  TTS_CONSTEXPR_EXPECT(spy::operating_system == spy::unix_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::windows_);
#elif defined(_WIN32) || defined(_WIN64) || defined(__WIN32__) || defined(__TOS_WIN__) ||          \
    defined(__WINDOWS__)
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::android_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::bsd_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::cygwin_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::ios_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::linux_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::macos_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::operating_system == spy::unix_);
  TTS_CONSTEXPR_EXPECT(spy::operating_system == spy::windows_);
#endif
};

TTS_CASE("an Apple system prints its name")
{
  TTS_EQUAL(spy_test::text(spy::ios_), "iOS");
  TTS_EQUAL(spy_test::text(spy::macos_), "macOS");
};
