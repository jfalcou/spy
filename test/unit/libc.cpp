//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <spy/spy.hpp>
#include <tts/tts.hpp>

TTS_CASE("spy::libc names the C library of the build")
{
#if defined(__cloudlibc__)
  TTS_CONSTEXPR_EXPECT(spy::libc == spy::cloudabi_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::libc == spy::uc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::libc == spy::vms_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::libc == spy::zos_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::libc == spy::gnu_);
#elif defined(__UCLIBC__)
  TTS_CONSTEXPR_EXPECT_NOT(spy::libc == spy::cloudabi_);
  TTS_CONSTEXPR_EXPECT(spy::libc == spy::uc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::libc == spy::vms_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::libc == spy::zos_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::libc == spy::gnu_);
#elif defined(__CRTL_VER)
  TTS_CONSTEXPR_EXPECT_NOT(spy::libc == spy::cloudabi_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::libc == spy::uc_);
  TTS_CONSTEXPR_EXPECT(spy::libc == spy::vms_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::libc == spy::zos_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::libc == spy::gnu_);
#elif defined(__LIBREL__)
  TTS_CONSTEXPR_EXPECT_NOT(spy::libc == spy::cloudabi_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::libc == spy::uc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::libc == spy::vms_);
  TTS_CONSTEXPR_EXPECT(spy::libc == spy::zos_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::libc == spy::gnu_);
#elif defined(__GLIBC__) || defined(__GNU_LIBRARY__)
  TTS_CONSTEXPR_EXPECT_NOT(spy::libc == spy::cloudabi_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::libc == spy::uc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::libc == spy::vms_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::libc == spy::zos_);
  TTS_CONSTEXPR_EXPECT(spy::libc == spy::gnu_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::libc == spy::cloudabi_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::libc == spy::uc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::libc == spy::vms_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::libc == spy::zos_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::libc == spy::gnu_);
#endif
};

TTS_CASE("a value without a version matches every version of its vendor")
{
  using namespace spy::literal;

  TTS_CONSTEXPR_EXPECT(spy::gnu_ == 2'35_gnu);
  TTS_CONSTEXPR_EXPECT(2'35_gnu == spy::gnu_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::gnu_ == 2'35_uc);
  TTS_CONSTEXPR_EXPECT(spy::gnu_ <= 2'35_gnu);
  TTS_CONSTEXPR_EXPECT(spy::gnu_ >= 2'35_gnu);
  TTS_CONSTEXPR_EXPECT(2'35_gnu <= spy::gnu_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::gnu_ < 2'35_gnu);
  TTS_CONSTEXPR_EXPECT_NOT(spy::gnu_ > 2'35_gnu);
};

TTS_CASE("two vendors are unordered")
{
  TTS_CONSTEXPR_EXPECT_NOT(spy::cloudabi_ < spy::gnu_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::cloudabi_ >= spy::gnu_);
};

TTS_CASE("a C library value selects a branch of if constexpr")
{
  using namespace spy::literal;

#if defined(__cloudlibc__)
  [[maybe_unused]] auto constexpr wrong_constexpr_behavior = 1'42'1337_cloud;
#elif defined(__UCLIBC__)
  [[maybe_unused]] auto constexpr wrong_constexpr_behavior = 1'42'1337_uc;
#elif defined(__CRTL_VER)
  [[maybe_unused]] auto constexpr wrong_constexpr_behavior = 1'42'1337_vms;
#elif defined(__LIBREL__)
  [[maybe_unused]] auto constexpr wrong_constexpr_behavior = 1'42'1337_zos;
#elif defined(__GLIBC__) || defined(__GNU_LIBRARY__)
  [[maybe_unused]] auto constexpr wrong_constexpr_behavior = 1'42'1337_gnu;
#else
  [[maybe_unused]] auto constexpr wrong_constexpr_behavior = false;
#endif

  if constexpr(spy::libc)
  {
    TTS_CONSTEXPR_EXPECT_NOT(bool(wrong_constexpr_behavior));
  }
  else
  {
    TTS_CONSTEXPR_EXPECT(bool(wrong_constexpr_behavior));
  }
};
