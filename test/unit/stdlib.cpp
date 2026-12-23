//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <spy/spy.hpp>
#include <tts/tts.hpp>

TTS_CASE("spy::stdlib names the standard library of the build")
{
#if defined(_LIBCPP_VERSION)
  TTS_CONSTEXPR_EXPECT(spy::stdlib == spy::libcpp_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::stdlib == spy::gnucpp_);
#elif defined(__GLIBCXX__)
  TTS_CONSTEXPR_EXPECT_NOT(spy::stdlib == spy::libcpp_);
  TTS_CONSTEXPR_EXPECT(spy::stdlib == spy::gnucpp_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::stdlib == spy::libcpp_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::stdlib == spy::gnucpp_);
#endif
};

#if defined(_LIBCPP_VERSION)
TTS_CASE("spy::stdlib decodes the libc++ version")
{
  using namespace spy::literal;

  TTS_CONSTEXPR_EXPECT(spy::stdlib >= 13'0_libcpp);
};
#endif

TTS_CASE("a value without a version matches every version of its vendor")
{
  using namespace spy::literal;

  TTS_CONSTEXPR_EXPECT(spy::libcpp_ == 17'0_libcpp);
  TTS_CONSTEXPR_EXPECT(17'0_libcpp == spy::libcpp_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::libcpp_ == 17'0_gnucpp);
  TTS_CONSTEXPR_EXPECT(spy::libcpp_ <= 17'0_libcpp);
  TTS_CONSTEXPR_EXPECT(spy::libcpp_ >= 17'0_libcpp);
  TTS_CONSTEXPR_EXPECT(17'0_libcpp <= spy::libcpp_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::libcpp_ < 17'0_libcpp);
  TTS_CONSTEXPR_EXPECT_NOT(spy::libcpp_ > 17'0_libcpp);
};

TTS_CASE("a standard library value selects a branch of if constexpr")
{
  using namespace spy::literal;

#if defined(_LIBCPP_VERSION)
  [[maybe_unused]] auto constexpr wrong_constexpr_behavior = 1'42'1337_libcpp;
#elif defined(__GLIBCXX__)
  [[maybe_unused]] auto constexpr wrong_constexpr_behavior = 1'42'1337_gnucpp;
#else
  [[maybe_unused]] auto constexpr wrong_constexpr_behavior = false;
#endif

  if constexpr(spy::stdlib)
  {
    TTS_CONSTEXPR_EXPECT_NOT(bool(wrong_constexpr_behavior));
  }
  else
  {
    TTS_CONSTEXPR_EXPECT(bool(wrong_constexpr_behavior));
  }
};
