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

#if defined(__LP64__) || defined(_LP64) || defined(__ILP32__) || defined(_ILP32) || defined(_WIN64)
TTS_CASE("spy::data_model names the target data model")
{
#if defined(__LP64__) || defined(_LP64)
  TTS_CONSTEXPR_EXPECT_NOT(spy::data_model == spy::ilp32_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::data_model == spy::lp32_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::data_model == spy::silp64_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::data_model == spy::ilp64_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::data_model == spy::llp64_);
  TTS_CONSTEXPR_EXPECT(spy::data_model == spy::lp64_);
#endif

#if defined(__ILP32__) || defined(_ILP32)
  TTS_CONSTEXPR_EXPECT(spy::data_model == spy::ilp32_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::data_model == spy::lp32_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::data_model == spy::silp64_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::data_model == spy::ilp64_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::data_model == spy::llp64_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::data_model == spy::lp64_);
#endif

#if defined(_WIN64)
  TTS_CONSTEXPR_EXPECT_NOT(spy::data_model == spy::ilp32_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::data_model == spy::lp32_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::data_model == spy::silp64_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::data_model == spy::ilp64_);
  TTS_CONSTEXPR_EXPECT(spy::data_model == spy::llp64_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::data_model == spy::lp64_);
#endif
};
#endif

TTS_CASE("a data model prints its name")
{
  TTS_EQUAL(spy_test::text(spy::ilp32_), "ILP32");
  TTS_EQUAL(spy_test::text(spy::lp32_), "LP32");
  TTS_EQUAL(spy_test::text(spy::silp64_), "SILP64");
  TTS_EQUAL(spy_test::text(spy::ilp64_), "ILP64");
  TTS_EQUAL(spy_test::text(spy::llp64_), "LLP64");
  TTS_EQUAL(spy_test::text(spy::lp64_), "LP64");
};
