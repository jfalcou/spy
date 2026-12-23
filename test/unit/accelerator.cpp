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

TTS_CASE("spy::supports reports the accelerator of the build")
{
#if defined(SYCL_LANGUAGE_VERSION) && defined(__INTEL_LLVM_COMPILER)
  TTS_CONSTEXPR_EXPECT(spy::supports::sycl);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::supports::sycl);
#endif

#if defined(__CUDACC__)
  TTS_CONSTEXPR_EXPECT(spy::supports::cuda);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::supports::cuda);
#endif
};

TTS_CASE("spy::accelerator names the build's CUDA, HIP, or SYCL model")
{
#if defined(__CUDACC__)
  TTS_CONSTEXPR_EXPECT(spy::accelerator == spy::cuda_);
  TTS_CONSTEXPR_EXPECT(spy::cuda_);
  TTS_CONSTEXPR_EXPECT(spy::accelerator == spy::supports::cuda);
#elif defined(__HIP__)
  TTS_CONSTEXPR_EXPECT(spy::accelerator == spy::hip_);
  TTS_CONSTEXPR_EXPECT(spy::hip_);
  TTS_CONSTEXPR_EXPECT(spy::accelerator == spy::supports::hip);
#elif defined(SYCL_LANGUAGE_VERSION) && defined(__INTEL_LLVM_COMPILER)
  TTS_CONSTEXPR_EXPECT(spy::accelerator == spy::sycl_);
  TTS_CONSTEXPR_EXPECT(spy::sycl_);
  TTS_CONSTEXPR_EXPECT(spy::accelerator == spy::supports::sycl);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::accelerator);
  TTS_CONSTEXPR_EXPECT_NOT(spy::accelerator == spy::cuda_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::cuda_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::accelerator <= spy::cuda_);
#endif

  using namespace spy::literal;

  TTS_CONSTEXPR_EXPECT(spy::cuda_ == 12'4_cuda);
  TTS_CONSTEXPR_EXPECT(spy::cuda_ <= 12'4_cuda);
  TTS_CONSTEXPR_EXPECT(spy::cuda_ >= 12'4_cuda);
  TTS_CONSTEXPR_EXPECT_NOT(spy::cuda_ == spy::hip_);
  TTS_CONSTEXPR_EXPECT_NOT(spy::cuda_ <= spy::hip_);
  TTS_CONSTEXPR_EXPECT_NOT((spy::supports::cuda_t<-1, -1, -1> {} == spy::cuda_));

  using namespace spy::literal;

  TTS_CONSTEXPR_EXPECT((spy::supports::cuda_t<12, 4, 0> {} >= 12'0_cuda));
  TTS_CONSTEXPR_EXPECT((spy::supports::cuda_t<12, 4, 0> {} < 13'0_cuda));
  TTS_CONSTEXPR_EXPECT((spy::supports::cuda_t<12, 4, 0> {} == 12'4_cuda));
  TTS_CONSTEXPR_EXPECT((spy::supports::hip_t<6, 2, 0> {} >= 6'0_hip));
  TTS_CONSTEXPR_EXPECT((spy::supports::sycl_t<2020, 12, 0> {} >= 2020'1_sycl));
  TTS_CONSTEXPR_EXPECT_NOT((spy::supports::cuda_t<-1, -1, -1> {} < 12'0_cuda));
  TTS_CONSTEXPR_EXPECT_NOT((spy::supports::cuda_t<-1, -1, -1> {} >= 12'0_cuda));
  TTS_CONSTEXPR_EXPECT_NOT((spy::supports::hip_t<-1, -1, -1> {} < 6'0_hip));
  TTS_CONSTEXPR_EXPECT_NOT((spy::supports::sycl_t<-1, -1, -1> {} < 2020_sycl));

  TTS_EQUAL(spy_test::text(spy::supports::cuda_t<-1, -1, -1> {}), "Undefined CUDA version");
  TTS_EQUAL(spy_test::text(spy::supports::hip_t<-1, -1, -1> {}), "Undefined HIP version");
  TTS_EQUAL(spy_test::text(spy::supports::sycl_t<-1, -1, -1> {}), "Undefined SYCL version");

#if defined(__HIP__)
  TTS_CONSTEXPR_EXPECT(spy::supports::hip);
#else
  TTS_CONSTEXPR_EXPECT_NOT(spy::supports::hip);
#endif
};

#if ((defined(__CUDACC__) && defined(__CUDA_ARCH__)) || defined(__HIP_DEVICE_COMPILE__)) !=        \
    defined(SPY_ACCELERATOR_DEVICE_PASS)
#error "SPY_ACCELERATOR_DEVICE_PASS does not follow the device pass"
#endif

#if defined(SPY_ACCELERATOR_IS_CUDA) != defined(SPY_ACCELERATOR_SUPPORTS_CUDA) ||                  \
    defined(SPY_ACCELERATOR_IS_HIP) != defined(SPY_ACCELERATOR_SUPPORTS_HIP) ||                    \
    defined(SPY_ACCELERATOR_IS_SYCL) != defined(SPY_ACCELERATOR_SUPPORTS_SYCL)
#error "SPY_ACCELERATOR_IS_* does not follow the model in use"
#endif
