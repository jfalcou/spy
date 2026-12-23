//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <spy/spy.hpp>
#include <tts/tts.hpp>

TTS_CASE("spy::architecture names the target architecture")
{
#if defined(i386) || defined(__i386__) || defined(__i486__) || defined(__i586__) ||                \
    defined(__i686__) || defined(__i386) || defined(_M_IX86) || defined(_X86_) ||                  \
    defined(__THW_INTEL__) || defined(__I86__) || defined(__INTEL__)
  TTS_CONSTEXPR_EXPECT(spy::architecture == spy::x86_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::amd64_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::ppc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::arm_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::wasm_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::riscv_);
#elif defined(__x86_64) || defined(__x86_64__) || defined(__amd64__) || defined(__amd64) ||        \
    defined(_M_X64)
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::x86_);
  TTS_CONSTEXPR_EXPECT(spy::architecture == spy::amd64_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::ppc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::arm_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::wasm_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::riscv_);
#elif defined(__powerpc) || defined(__powerpc__) || defined(__POWERPC__) || defined(__ppc__) ||    \
    defined(_M_PPC) || defined(_ARCH_PPC) || defined(__PPCGECKO__) || defined(__PPCBROADWAY__) ||  \
    defined(_XENON)
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::x86_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::amd64_);
  TTS_CONSTEXPR_EXPECT(spy::architecture == spy::ppc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::arm_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::wasm_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::riscv_);
#elif defined(__arm__) || defined(__arm64) || defined(__thumb__) || defined(__TARGET_ARCH_ARM) ||  \
    defined(__TARGET_ARCH_THUMB) || defined(_M_ARM) || defined(_M_ARM64) ||                        \
    defined(__ARM_ARCH_ISA_A64)
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::x86_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::amd64_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::ppc_);
  TTS_CONSTEXPR_EXPECT(spy::architecture == spy::arm_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::wasm_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::riscv_);
#elif defined(__wasm__)
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::x86_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::amd64_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::ppc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::arm_);
  TTS_CONSTEXPR_EXPECT(spy::architecture == spy::wasm_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::riscv_);
#elif defined(__riscv)
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::x86_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::amd64_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::ppc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::arm_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::wasm_);
  TTS_CONSTEXPR_EXPECT(spy::architecture == spy::riscv_);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::x86_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::amd64_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::ppc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::arm_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::wasm_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::architecture == spy::riscv_);
#endif
};
