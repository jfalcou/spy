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

TTS_CASE("spy::compiler names the compiler of the build")
{
#if defined(__NVCC__)
  TTS_CONSTEXPR_EXPECT(spy::compiler == spy::nvcc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::nvhpc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::msvc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::clangcl_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::intel_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::dpcpp_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::clang_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::gcc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::emscripten_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::mingw32_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::mingw64_);
#elif defined(__NVCOMPILER)
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::nvcc_);
  TTS_CONSTEXPR_EXPECT(spy::compiler == spy::nvhpc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::msvc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::clangcl_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::intel_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::dpcpp_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::clang_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::gcc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::emscripten_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::mingw32_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::mingw64_);
#elif defined(__MINGW32__) && !defined(__MINGW64__)
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::nvcc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::nvhpc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::msvc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::clangcl_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::intel_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::dpcpp_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::clang_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::gcc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::emscripten_);
  TTS_CONSTEXPR_EXPECT(spy::compiler == spy::mingw32_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::mingw64_);
#elif defined(__MINGW32__) && defined(__MINGW64__)
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::nvcc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::nvhpc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::msvc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::clangcl_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::intel_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::dpcpp_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::clang_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::gcc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::emscripten_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::mingw32_);
  TTS_CONSTEXPR_EXPECT(spy::compiler == spy::mingw64_);
#elif defined(_MSC_VER) && !defined(__clang__)
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::nvcc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::nvhpc_);
  TTS_CONSTEXPR_EXPECT(spy::compiler == spy::msvc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::clangcl_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::intel_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::dpcpp_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::clang_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::gcc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::emscripten_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::mingw32_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::mingw64_);
#elif defined(_MSC_VER) && defined(__clang__)
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::nvcc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::nvhpc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::msvc_);
  TTS_CONSTEXPR_EXPECT(spy::compiler == spy::clangcl_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::intel_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::dpcpp_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::clang_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::gcc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::emscripten_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::mingw32_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::mingw64_);
#elif defined(__INTEL_COMPILER) || defined(__ICL) || defined(__ICC) || defined(__ECC)
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::nvcc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::nvhpc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::msvc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::clangcl_);
  TTS_CONSTEXPR_EXPECT(spy::compiler == spy::intel_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::dpcpp_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::clang_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::gcc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::emscripten_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::mingw32_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::mingw64_);
#elif defined(__INTEL_LLVM_COMPILER)
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::nvcc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::nvhpc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::msvc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::clangcl_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::intel_);
  TTS_CONSTEXPR_EXPECT(spy::compiler == spy::dpcpp_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::clang_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::gcc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::emscripten_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::mingw32_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::mingw64_);
#elif defined(__EMSCRIPTEN__)
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::nvcc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::nvhpc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::msvc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::clangcl_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::intel_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::dpcpp_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::clang_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::gcc_);
  TTS_CONSTEXPR_EXPECT(spy::compiler == spy::emscripten_);
#elif defined(__clang__)
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::nvcc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::nvhpc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::msvc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::clangcl_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::intel_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::dpcpp_);
  TTS_CONSTEXPR_EXPECT(spy::compiler == spy::clang_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::gcc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::emscripten_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::mingw32_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::mingw64_);
#elif defined(__GNUC__)
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::nvcc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::nvhpc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::msvc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::clangcl_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::intel_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::dpcpp_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::clang_);
  TTS_CONSTEXPR_EXPECT(spy::compiler == spy::gcc_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::emscripten_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::mingw32_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler == spy::mingw64_);
#endif
};

TTS_CASE("spy::compiler gives the compiler version")
{
  using namespace spy::literal;

#if defined(__NVCC__)
  TTS_CONSTEXPR_EXPECT(spy::compiler >= 6'0_nvcc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 20'7_nvhpc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 19'5_msvc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'9_clangcl);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 19_intel);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 2023'1_dpcpp);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'9_clang);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 7'2_gcc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'1_em);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 7'2_mingw32);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 7'2_mingw64);
#elif defined(__NVCOMPILER)
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 6'0_nvcc);
  TTS_CONSTEXPR_EXPECT(spy::compiler >= 20'7_nvhpc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 19'5_msvc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'9_clangcl);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 19_intel);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 2023'1_dpcpp);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'9_clang);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 7'2_gcc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'1_em);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 7'2_mingw32);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 7'2_mingw64);
#elif defined(_MSC_VER) && !defined(__clang__)
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 6'0_nvcc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 20'7_nvhpc);
  TTS_CONSTEXPR_EXPECT(spy::compiler >= 19'5_msvc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'9_clangcl);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 19_intel);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 2023'1_dpcpp);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'9_clang);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 7'2_gcc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'1_em);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 7'2_mingw32);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 7'2_mingw64);
#elif defined(_MSC_VER) && defined(__clang__)
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 6'0_nvcc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 20'7_nvhpc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 19'5_msvc);
  TTS_CONSTEXPR_EXPECT(spy::compiler >= 3'9_clangcl);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 19_intel);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 2023'1_dpcpp);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'9_clang);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 7'2_gcc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'1_em);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 7'2_mingw32);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 7'2_mingw64);
#elif defined(__INTEL_COMPILER) || defined(__ICL) || defined(__ICC) || defined(__ECC)
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 6'0_nvcc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 20'7_nvhpc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 19'5_msvc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'9_clangcl);
  TTS_CONSTEXPR_EXPECT(spy::compiler >= 19_intel);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 2023'1_dpcpp);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'9_clang);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 7'2_gcc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'1_em);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 7'2_mingw32);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 7'2_mingw64);
#elif defined(__INTEL_LLVM_COMPILER)
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 6'0_nvcc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 20'7_nvhpc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 19'5_msvc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'9_clangcl);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 19_intel);
  TTS_CONSTEXPR_EXPECT(spy::compiler >= 2023'1_dpcpp);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'9_clang);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 7'2_gcc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'1_em);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 7'2_mingw32);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 7'2_mingw64);
#elif defined(__EMSCRIPTEN__)
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 6'0_nvcc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 20'7_nvhpc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 19'5_msvc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'9_clangcl);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 19_intel);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 2023'1_dpcpp);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'9_clang);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 7'2_gcc);
  TTS_CONSTEXPR_EXPECT(spy::compiler >= 3'1_em);
#elif defined(__clang__) && !defined(_MSC_VER)
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 6'0_nvcc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 20'7_nvhpc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 19'5_msvc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'9_clangcl);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 19_intel);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 2023'1_dpcpp);
  TTS_CONSTEXPR_EXPECT(spy::compiler >= 3'9_clang);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 7'2_gcc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'1_em);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 7'2_mingw32);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 7'2_mingw64);
#elif defined(__MINGW32__) && !defined(__MINGW64__)
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 6'0_nvcc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 20'7_nvhpc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 19'5_msvc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'9_clangcl);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 19_intel);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 2023'1_dpcpp);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'9_clang);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'1_em);
  TTS_CONSTEXPR_EXPECT(spy::compiler >= 7'2_mingw32);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 7'2_mingw64);
#elif defined(__MINGW32__) && defined(__MINGW64__)
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 6'0_nvcc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 20'7_nvhpc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 19'5_msvc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'9_clangcl);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 19_intel);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 2023'1_dpcpp);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'9_clang);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 7'2_gcc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'1_em);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 7'2_mingw32);
  TTS_CONSTEXPR_EXPECT(spy::compiler >= 7'2_mingw64);
#elif defined(__GNUC__)
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 6'0_nvcc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 20'7_nvhpc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 19'5_msvc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'9_clangcl);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 19_intel);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 2023'1_dpcpp);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'9_clang);
  TTS_CONSTEXPR_EXPECT(spy::compiler >= 7'2_gcc);
  TTS_CONSTEXPR_EXPECT_NOT(spy::compiler >= 3'1_em);
#endif
};

TTS_CASE("a value without a version matches every version of its vendor")
{
  using namespace spy::literal;

  TTS_CONSTEXPR_EXPECT(spy::clang_ == 16'0_clang);
  TTS_CONSTEXPR_EXPECT(16'0_clang == spy::clang_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::clang_ == 16'0_gcc);
  TTS_CONSTEXPR_EXPECT(spy::clang_ <= 16'0_clang);
  TTS_CONSTEXPR_EXPECT(spy::clang_ >= 16'0_clang);
  TTS_CONSTEXPR_EXPECT(16'0_clang <= spy::clang_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::clang_ < 16'0_clang);
  TTS_CONSTEXPR_EXPECT_NOT(spy::clang_ > 16'0_clang);
};

TTS_CASE("a compiler prints its name and its version")
{
  using namespace spy::literal;

  TTS_EQUAL(spy_test::text(16'0_clangcl), "Clang with MSVC-like command-line v16.0.0");
};

TTS_CASE("a compiler value selects a branch of if constexpr")
{
  using namespace spy::literal;

#if defined(__NVCC__)
  [[maybe_unused]] auto constexpr wrong_constexpr_behavior = 1'42'1337_nvcc;
#elif defined(__NVCOMPILER)
  [[maybe_unused]] auto constexpr wrong_constexpr_behavior = 1'42'1337_nvhpc;
#elif defined(_MSC_VER) && !defined(__clang__)
  [[maybe_unused]] auto constexpr wrong_constexpr_behavior = 1'42'1337_msvc;
#elif defined(_MSC_VER) && defined(__clang__)
  [[maybe_unused]] auto constexpr wrong_constexpr_behavior = 1'42'1337_clangcl;
#elif defined(__INTEL_LLVM_COMPILER)
  [[maybe_unused]] auto constexpr wrong_constexpr_behavior = 1'42'1337_dpcpp;
#elif defined(__INTEL_COMPILER) || defined(__ICL) || defined(__ICC) || defined(__ECC)
  [[maybe_unused]] auto constexpr wrong_constexpr_behavior = 1'42'1337_intel;
#elif defined(__EMSCRIPTEN__)
  [[maybe_unused]] auto constexpr wrong_constexpr_behavior = 1'42'1337_em;
#elif defined(__clang__)
  [[maybe_unused]] auto constexpr wrong_constexpr_behavior = 1'42'1337_clang;
#elif defined(__GNUC__)
  [[maybe_unused]] auto constexpr wrong_constexpr_behavior = 1'42'1337_gcc;
#else
  [[maybe_unused]] auto constexpr wrong_constexpr_behavior = false;
#endif

  if constexpr(spy::compiler)
  {
    TTS_CONSTEXPR_EXPECT_NOT(bool(wrong_constexpr_behavior));
  }
  else
  {
    TTS_CONSTEXPR_EXPECT(bool(wrong_constexpr_behavior));
  }
};

#if defined(__EMSCRIPTEN__) &&                                                                     \
    (!defined(SPY_COMPILER_IS_EMSCRIPTEN) || defined(SPY_COMPILER_IS_CLANG))
#error "Emscripten defines SPY_COMPILER_IS_EMSCRIPTEN alone"
#endif
