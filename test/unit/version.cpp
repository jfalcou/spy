//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <spy/spy.hpp>
#include <tts/tts.hpp>

TTS_CASE("spy::version_type compares the major numbers, then the minor numbers")
{
  TTS_CONSTEXPR_EXPECT((spy::version_type {3, 9} < spy::version_type {4, 0}));
  TTS_CONSTEXPR_EXPECT((spy::version_type {4, 1} > spy::version_type {4, 0}));
  TTS_CONSTEXPR_EXPECT((spy::version_type {4, 0} == spy::version_type {4, 0}));
};

TTS_CASE("spy::version equals 4.0")
{
  TTS_CONSTEXPR_EXPECT((spy::version == spy::version_type {4, 0}));
};
