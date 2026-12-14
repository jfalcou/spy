//==================================================================================================
/*
  SPY - C++ Informations Broker
  Copyright : SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#pragma once
#if !defined(SPY_SIMD_DETECTED) && defined(__AVX512F__)
#define SPY_SIMD_IS_X86_AVX512
#define SPY_SIMD_DETECTED ::spy::_::simd_version::avx512_

#if defined(__AVX512BW__)
#define SPY_SIMD_IS_X86_AVX512_BW
#endif

#if defined(__AVX512CD__)
#define SPY_SIMD_IS_X86_AVX512_CD
#endif

#if defined(__AVX512DQ__)
#define SPY_SIMD_IS_X86_AVX512_DQ
#endif

#if defined(__AVX512ER__)
#define SPY_SIMD_IS_X86_AVX512_ER
#endif

#if defined(__AVX512IFMA__)
#define SPY_SIMD_IS_X86_AVX512_IFMA
#endif

#if defined(__AVX512PF__)
#define SPY_SIMD_IS_X86_AVX512_PF
#endif

#if defined(__AVX512VL__)
#define SPY_SIMD_IS_X86_AVX512_VL
#endif

#if defined(__AVX512VPOPCNTDQ__)
#define SPY_SIMD_IS_X86_AVX512_POPCNTDQ
#endif

#if defined(__AVX5124FMAPS__)
#define SPY_SIMD_IS_X86_AVX512_4FMAPS
#endif

#if defined(__AVX5124VNNIW__)
#define SPY_SIMD_IS_X86_AVX512_VNNIW
#endif

#if defined(__AVX512VBMI__)
#define SPY_SIMD_IS_X86_AVX512_VBMI
#endif

#if defined(__AVX512BF16__)
#define SPY_SIMD_IS_X86_AVX512_BF16
#endif

#if defined(__AVX512BITALG__)
#define SPY_SIMD_IS_X86_AVX512_BITALG
#endif

#if defined(__AVX512VBMI2__)
#define SPY_SIMD_IS_X86_AVX512_VBMI2
#endif

#if defined(__AVX512VNNI__)
#define SPY_SIMD_IS_X86_AVX512_VNNI
#endif

#if defined(__AVX512VP2INTERSECT__)
#define SPY_SIMD_IS_X86_AVX512_VP2INTERSECT
#endif

#endif

#if !defined(SPY_SIMD_DETECTED) && defined(__AVX2__)
#define SPY_SIMD_IS_X86_AVX2
#define SPY_SIMD_DETECTED ::spy::_::simd_version::avx2_
#endif

#if !defined(SPY_SIMD_DETECTED) && defined(__AVX__)
#define SPY_SIMD_IS_X86_AVX
#define SPY_SIMD_DETECTED ::spy::_::simd_version::avx_
#endif

#if !defined(SPY_SIMD_DETECTED) && defined(__SSE4_2__)
#define SPY_SIMD_IS_X86_SSE4_2
#define SPY_SIMD_DETECTED ::spy::_::simd_version::sse42_
#endif

#if !defined(SPY_SIMD_DETECTED) && defined(__SSE4_1__)
#define SPY_SIMD_IS_X86_SSE4_1
#define SPY_SIMD_DETECTED ::spy::_::simd_version::sse41_
#endif

#if !defined(SPY_SIMD_DETECTED) && defined(__SSSE3__)
#define SPY_SIMD_IS_X86_SSSE3
#define SPY_SIMD_DETECTED ::spy::_::simd_version::ssse3_
#endif

#if !defined(SPY_SIMD_DETECTED) && defined(__SSE3__)
#define SPY_SIMD_IS_X86_SSE3
#define SPY_SIMD_DETECTED ::spy::_::simd_version::sse3_
#endif

#if !defined(SPY_SIMD_DETECTED) &&                                                                 \
    (defined(__SSE2__) || defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2))
#define SPY_SIMD_IS_X86_SSE2
#define SPY_SIMD_DETECTED ::spy::_::simd_version::sse2_
#endif

#if !defined(SPY_SIMD_DETECTED) && (defined(__SSE__) || defined(_M_IX86_FP))
#define SPY_SIMD_IS_X86_SSE
#define SPY_SIMD_DETECTED ::spy::_::simd_version::sse1_
#endif

#if defined(SPY_SIMD_DETECTED) && !defined(SPY_SIMD_VENDOR)
#define SPY_SIMD_IS_X86
#define SPY_SIMD_VENDOR ::spy::_::simd_isa::x86_
#endif

#if defined(SPY_SIMD_IS_X86_AVX512)
#define SPY_SIMD_SUPPORTS_AVX512
#endif

#if defined(SPY_SIMD_SUPPORTS_AVX512) || defined(SPY_SIMD_IS_X86_AVX2)
#define SPY_SIMD_SUPPORTS_AVX2
#endif

#if defined(SPY_SIMD_SUPPORTS_AVX2) || defined(SPY_SIMD_IS_X86_AVX)
#define SPY_SIMD_SUPPORTS_AVX
#endif

#if defined(SPY_SIMD_SUPPORTS_AVX) || defined(SPY_SIMD_IS_X86_SSE4_2)
#define SPY_SIMD_SUPPORTS_SSE4_2
#endif

#if defined(SPY_SIMD_SUPPORTS_SSE4_2) || defined(SPY_SIMD_IS_X86_SSE4_1)
#define SPY_SIMD_SUPPORTS_SSE4_1
#endif

#if defined(SPY_SIMD_SUPPORTS_SSE4_1) || defined(SPY_SIMD_IS_X86_SSSE3)
#define SPY_SIMD_SUPPORTS_SSSE3
#endif

#if defined(SPY_SIMD_SUPPORTS_SSSE3) || defined(SPY_SIMD_IS_X86_SSE3)
#define SPY_SIMD_SUPPORTS_SSE3
#endif

#if defined(SPY_SIMD_SUPPORTS_SSE3) || defined(SPY_SIMD_IS_X86_SSE2)
#define SPY_SIMD_SUPPORTS_SSE2
#endif

#if defined(SPY_SIMD_SUPPORTS_SSE2) || defined(SPY_SIMD_IS_X86_SSE)
#define SPY_SIMD_SUPPORTS_SSE
#endif

namespace spy::supports
{
  //================================================================================================
  // Supplemental ISA
  //================================================================================================
#if defined(__FMA__)
#define SPY_SIMD_SUPPORTS_FMA
  constexpr inline bool fma_ = true;
#elif defined(SPY_DOXYGEN_INVOKED)
  //================================================================================================
  //! @defgroup spy_supports_fma spy::supports::fma_
  //! @ingroup spy_isa_supplemental
  //! @brief FMA3 indicator
  //================================================================================================
  //! @ingroup spy_supports_fma
  //!
  //! Evaluates to `true` when the FMA3 fused multiply-add instructions are enabled.
  //!
  //! `SPY_SIMD_SUPPORTS_FMA` is defined when the indicator is `true`.
  //!
  //! @groupheader{Example}
  //! @godbolt{samples/simd-additional.cpp}
  //================================================================================================
  constexpr inline bool fma_ = _::implementation_defined {};
#else
  constexpr inline bool fma_ = false;
#endif

#if defined(__FMA4__)
#define SPY_SIMD_SUPPORTS_FMA4
  constexpr inline bool fma4_ = true;
#elif defined(SPY_DOXYGEN_INVOKED)
  //================================================================================================
  //! @defgroup spy_supports_fma4 spy::supports::fma4_
  //! @ingroup spy_isa_supplemental
  //! @brief FMA4 indicator
  //================================================================================================
  //! @ingroup spy_supports_fma4
  //!
  //! Evaluates to `true` when the FMA4 fused multiply-add instructions of AMD are enabled.
  //!
  //! `SPY_SIMD_SUPPORTS_FMA4` is defined when the indicator is `true`.
  //!
  //! @groupheader{Example}
  //! @godbolt{samples/simd-additional.cpp}
  //================================================================================================
  constexpr inline bool fma4_ = _::implementation_defined {};
#else
  constexpr inline bool fma4_ = false;
#endif

#if defined(__XOP__)
#define SPY_SIMD_SUPPORTS_XOP
  constexpr inline bool xop_ = true;
#elif defined(SPY_DOXYGEN_INVOKED)
  //================================================================================================
  //! @defgroup spy_supports_xop spy::supports::xop_
  //! @ingroup spy_isa_supplemental
  //! @brief XOP indicator
  //================================================================================================
  //! @ingroup spy_supports_xop
  //!
  //! Evaluates to `true` when the XOP instructions of AMD are enabled.
  //!
  //! `SPY_SIMD_SUPPORTS_XOP` is defined when the indicator is `true`.
  //!
  //! @groupheader{Example}
  //! @godbolt{samples/simd-additional.cpp}
  //================================================================================================
  constexpr inline bool xop_ = _::implementation_defined {};
#else
  constexpr inline bool xop_ = false;
#endif

#if defined(__F16C__)
#define SPY_SIMD_SUPPORTS_F16C
  constexpr inline bool f16c_ = true;
#elif defined(SPY_DOXYGEN_INVOKED)
  //================================================================================================
  //! @defgroup spy_supports_f16c spy::supports::f16c_
  //! @ingroup spy_isa_supplemental
  //! @brief F16C indicator
  //================================================================================================
  //! @ingroup spy_supports_f16c
  //!
  //! Evaluates to `true` when the F16C instructions converting between half and single
  //! precision are enabled.
  //!
  //! `SPY_SIMD_SUPPORTS_F16C` is defined when the indicator is `true`.
  //!
  //! @groupheader{Example}
  //! @godbolt{samples/simd-additional.cpp}
  //================================================================================================
  constexpr inline bool f16c_ = _::implementation_defined {};
#else
  constexpr inline bool f16c_ = false;
#endif

#if defined(__AVXVNNI__)
#define SPY_SIMD_SUPPORTS_AVXVNNI
  constexpr inline bool avxvnni_ = true;
#elif defined(SPY_DOXYGEN_INVOKED)
  //================================================================================================
  //! @defgroup spy_supports_avxvnni spy::supports::avxvnni_
  //! @ingroup spy_isa_supplemental
  //! @brief AVX-VNNI indicator
  //================================================================================================
  //! @ingroup spy_supports_avxvnni
  //!
  //! Evaluates to `true` when the Vector Neural Network Instructions of AVX (AVX-VNNI) are enabled.
  //! The AVX-512 version of these instructions has its own indicator,
  //! `spy::supports::avx512::vnni_`.
  //!
  //! `SPY_SIMD_SUPPORTS_AVXVNNI` is defined when the indicator is `true`.
  //!
  //! @groupheader{Example}
  //! @godbolt{samples/simd-additional.cpp}
  //================================================================================================
  constexpr inline bool avxvnni_ = _::implementation_defined {};
#else
  constexpr inline bool avxvnni_ = false;
#endif

#if defined(__GFNI__)
#define SPY_SIMD_SUPPORTS_GFNI
  constexpr inline bool gfni_ = true;
#elif defined(SPY_DOXYGEN_INVOKED)
  //================================================================================================
  //! @defgroup spy_supports_gfni spy::supports::gfni_
  //! @ingroup spy_isa_supplemental
  //! @brief GFNI indicator
  //================================================================================================
  //! @ingroup spy_supports_gfni
  //!
  //! Evaluates to `true` when the Galois Field New Instructions (GFNI) are enabled.
  //!
  //! `SPY_SIMD_SUPPORTS_GFNI` is defined when the indicator is `true`.
  //!
  //! @groupheader{Example}
  //! @godbolt{samples/simd-additional.cpp}
  //================================================================================================
  constexpr inline bool gfni_ = _::implementation_defined {};
#else
  constexpr inline bool gfni_ = false;
#endif

#if defined(__VAES__)
#define SPY_SIMD_SUPPORTS_VAES
  constexpr inline bool vaes_ = true;
#elif defined(SPY_DOXYGEN_INVOKED)
  //================================================================================================
  //! @defgroup spy_supports_vaes spy::supports::vaes_
  //! @ingroup spy_isa_supplemental
  //! @brief VAES indicator
  //================================================================================================
  //! @ingroup spy_supports_vaes
  //!
  //! Evaluates to `true` when the vector AES instructions (VAES) are enabled.
  //!
  //! `SPY_SIMD_SUPPORTS_VAES` is defined when the indicator is `true`.
  //!
  //! @groupheader{Example}
  //! @godbolt{samples/simd-additional.cpp}
  //================================================================================================
  constexpr inline bool vaes_ = _::implementation_defined {};
#else
  constexpr inline bool vaes_ = false;
#endif

#if defined(__VPCLMULQDQ__)
#define SPY_SIMD_SUPPORTS_VPCLMULQDQ
  constexpr inline bool vpclmulqdq_ = true;
#elif defined(SPY_DOXYGEN_INVOKED)
  //================================================================================================
  //! @defgroup spy_supports_vpclmulqdq spy::supports::vpclmulqdq_
  //! @ingroup spy_isa_supplemental
  //! @brief VPCLMULQDQ indicator
  //================================================================================================
  //! @ingroup spy_supports_vpclmulqdq
  //!
  //! Evaluates to `true` when the vector carry-less multiplication instructions (VPCLMULQDQ) are
  //! enabled.
  //!
  //! `SPY_SIMD_SUPPORTS_VPCLMULQDQ` is defined when the indicator is `true`.
  //!
  //! @groupheader{Example}
  //! @godbolt{samples/simd-additional.cpp}
  //================================================================================================
  constexpr inline bool vpclmulqdq_ = _::implementation_defined {};
#else
  constexpr inline bool vpclmulqdq_ = false;
#endif

  namespace avx512
  {
#if defined(__AVX512BW__)
#define SPY_SIMD_IS_X86_AVX512_BW
    constexpr inline bool bw_ = true;
#elif defined(SPY_DOXYGEN_INVOKED)
    //==============================================================================================
    //! @defgroup spy_supports_avx512_bw spy::supports::avx512::bw_
    //! @ingroup spy_isa_supplemental
    //! @brief AVX-512 Byte and Word indicator
    //==============================================================================================
    //! @ingroup spy_supports_avx512_bw
    //!
    //! Evaluates to `true` when the AVX-512 Byte and Word subset is enabled.
    //!
    //! `SPY_SIMD_IS_X86_AVX512_BW` is defined when the indicator is `true`.
    //!
    //! @groupheader{Example}
    //! @godbolt{samples/simd-additional.cpp}
    //==============================================================================================
    constexpr inline bool bw_ = _::implementation_defined {};
#else
    constexpr inline bool bw_ = false;
#endif

#if defined(__AVX512CD__)
#define SPY_SIMD_IS_X86_AVX512_CD
    constexpr inline bool cd_ = true;
#elif defined(SPY_DOXYGEN_INVOKED)
    //==============================================================================================
    //! @defgroup spy_supports_avx512_cd spy::supports::avx512::cd_
    //! @ingroup spy_isa_supplemental
    //! @brief AVX-512 Conflict Detection indicator
    //==============================================================================================
    //! @ingroup spy_supports_avx512_cd
    //!
    //! Evaluates to `true` when the AVX-512 Conflict Detection subset is enabled.
    //!
    //! `SPY_SIMD_IS_X86_AVX512_CD` is defined when the indicator is `true`.
    //!
    //! @groupheader{Example}
    //! @godbolt{samples/simd-additional.cpp}
    //==============================================================================================
    constexpr inline bool cd_ = _::implementation_defined {};
#else
    constexpr inline bool cd_ = false;
#endif

#if defined(__AVX512DQ__)
#define SPY_SIMD_IS_X86_AVX512_DQ
    constexpr inline bool dq_ = true;
#elif defined(SPY_DOXYGEN_INVOKED)
    //==============================================================================================
    //! @defgroup spy_supports_avx512_dq spy::supports::avx512::dq_
    //! @ingroup spy_isa_supplemental
    //! @brief AVX-512 Doubleword and Quadword indicator
    //==============================================================================================
    //! @ingroup spy_supports_avx512_dq
    //!
    //! Evaluates to `true` when the AVX-512 Doubleword and Quadword subset is enabled.
    //!
    //! `SPY_SIMD_IS_X86_AVX512_DQ` is defined when the indicator is `true`.
    //!
    //! @groupheader{Example}
    //! @godbolt{samples/simd-additional.cpp}
    //==============================================================================================
    constexpr inline bool dq_ = _::implementation_defined {};
#else
    constexpr inline bool dq_ = false;
#endif

#if defined(__AVX512ER__)
#define SPY_SIMD_IS_X86_AVX512_ER
    constexpr inline bool er_ = true;
#elif defined(SPY_DOXYGEN_INVOKED)
    //==============================================================================================
    //! @defgroup spy_supports_avx512_er spy::supports::avx512::er_
    //! @ingroup spy_isa_supplemental
    //! @brief AVX-512 Exponential and Reciprocal indicator
    //==============================================================================================
    //! @ingroup spy_supports_avx512_er
    //!
    //! Evaluates to `true` when the AVX-512 Exponential and Reciprocal subset is enabled.
    //!
    //! `SPY_SIMD_IS_X86_AVX512_ER` is defined when the indicator is `true`.
    //!
    //! @groupheader{Example}
    //! @godbolt{samples/simd-additional.cpp}
    //==============================================================================================
    constexpr inline bool er_ = _::implementation_defined {};
#else
    constexpr inline bool er_ = false;
#endif

#if defined(__AVX512IFMA__)
#define SPY_SIMD_IS_X86_AVX512_IFMA
    constexpr inline bool ifma_ = true;
#elif defined(SPY_DOXYGEN_INVOKED)
    //==============================================================================================
    //! @defgroup spy_supports_avx512_ifma spy::supports::avx512::ifma_
    //! @ingroup spy_isa_supplemental
    //! @brief AVX-512 Integer Fused Multiply-Add indicator
    //==============================================================================================
    //! @ingroup spy_supports_avx512_ifma
    //!
    //! Evaluates to `true` when the AVX-512 Integer Fused Multiply-Add subset is enabled.
    //!
    //! `SPY_SIMD_IS_X86_AVX512_IFMA` is defined when the indicator is `true`.
    //!
    //! @groupheader{Example}
    //! @godbolt{samples/simd-additional.cpp}
    //==============================================================================================
    constexpr inline bool ifma_ = _::implementation_defined {};
#else
    constexpr inline bool ifma_ = false;
#endif

#if defined(__AVX512PF__)
#define SPY_SIMD_IS_X86_AVX512_PF
    constexpr inline bool pf_ = true;
#elif defined(SPY_DOXYGEN_INVOKED)
    //==============================================================================================
    //! @defgroup spy_supports_avx512_pf spy::supports::avx512::pf_
    //! @ingroup spy_isa_supplemental
    //! @brief AVX-512 Prefetch indicator
    //==============================================================================================
    //! @ingroup spy_supports_avx512_pf
    //!
    //! Evaluates to `true` when the AVX-512 Prefetch subset is enabled.
    //!
    //! `SPY_SIMD_IS_X86_AVX512_PF` is defined when the indicator is `true`.
    //!
    //! @groupheader{Example}
    //! @godbolt{samples/simd-additional.cpp}
    //==============================================================================================
    constexpr inline bool pf_ = _::implementation_defined {};
#else
    constexpr inline bool pf_ = false;
#endif

#if defined(__AVX512VL__)
#define SPY_SIMD_IS_X86_AVX512_VL
    constexpr inline bool vl_ = true;
#elif defined(SPY_DOXYGEN_INVOKED)
    //==============================================================================================
    //! @defgroup spy_supports_avx512_vl spy::supports::avx512::vl_
    //! @ingroup spy_isa_supplemental
    //! @brief AVX-512 Vector Length indicator
    //==============================================================================================
    //! @ingroup spy_supports_avx512_vl
    //!
    //! Evaluates to `true` when the AVX-512 Vector Length subset is enabled.
    //!
    //! `SPY_SIMD_IS_X86_AVX512_VL` is defined when the indicator is `true`.
    //!
    //! @groupheader{Example}
    //! @godbolt{samples/simd-additional.cpp}
    //==============================================================================================
    constexpr inline bool vl_ = _::implementation_defined {};
#else
    constexpr inline bool vl_ = false;
#endif

#if defined(__AVX512VPOPCNTDQ__)
#define SPY_SIMD_IS_X86_AVX512_POPCNTDQ
    constexpr inline bool popcntdq_ = true;
#elif defined(SPY_DOXYGEN_INVOKED)
    //==============================================================================================
    //! @defgroup spy_supports_avx512_popcntdq spy::supports::avx512::popcntdq_
    //! @ingroup spy_isa_supplemental
    //! @brief AVX-512 population count indicator
    //==============================================================================================
    //! @ingroup spy_supports_avx512_popcntdq
    //!
    //! Evaluates to `true` when the AVX-512 population count subset for doubleword and quadword
    //! elements is enabled.
    //!
    //! `SPY_SIMD_IS_X86_AVX512_POPCNTDQ` is defined when the indicator is `true`.
    //!
    //! @groupheader{Example}
    //! @godbolt{samples/simd-additional.cpp}
    //==============================================================================================
    constexpr inline bool popcntdq_ = _::implementation_defined {};
#else
    constexpr inline bool popcntdq_ = false;
#endif

#if defined(__AVX5124FMAPS__)
#define SPY_SIMD_IS_X86_AVX512_4FMAPS
    constexpr inline bool _4fmaps_ = true;
#elif defined(SPY_DOXYGEN_INVOKED)
    //==============================================================================================
    //! @defgroup spy_supports_avx512_4fmaps spy::supports::avx512::\_4fmaps\_
    //! @ingroup spy_isa_supplemental
    //! @brief AVX-512 4FMAPS indicator
    //==============================================================================================
    //! @ingroup spy_supports_avx512_4fmaps
    //!
    //! Evaluates to `true` when the AVX-512 4FMAPS subset is enabled.
    //!
    //! `SPY_SIMD_IS_X86_AVX512_4FMAPS` is defined when the indicator is `true`.
    //!
    //! @groupheader{Example}
    //! @godbolt{samples/simd-additional.cpp}
    //==============================================================================================
    constexpr inline bool _4fmaps_ = _::implementation_defined {};
#else
    constexpr inline bool _4fmaps_ = false;
#endif

#if defined(__AVX5124VNNIW__)
#define SPY_SIMD_IS_X86_AVX512_VNNIW
    constexpr inline bool vnniw_ = true;
#elif defined(SPY_DOXYGEN_INVOKED)
    //==============================================================================================
    //! @defgroup spy_supports_avx512_vnniw spy::supports::avx512::vnniw_
    //! @ingroup spy_isa_supplemental
    //! @brief AVX-512 4VNNIW indicator
    //==============================================================================================
    //! @ingroup spy_supports_avx512_vnniw
    //!
    //! Evaluates to `true` when the AVX-512 4VNNIW subset is enabled.
    //!
    //! `SPY_SIMD_IS_X86_AVX512_VNNIW` is defined when the indicator is `true`.
    //!
    //! @groupheader{Example}
    //! @godbolt{samples/simd-additional.cpp}
    //==============================================================================================
    constexpr inline bool vnniw_ = _::implementation_defined {};
#else
    constexpr inline bool vnniw_ = false;
#endif

#if defined(__AVX512VBMI__)
#define SPY_SIMD_IS_X86_AVX512_VBMI
    constexpr inline bool vbmi_ = true;
#elif defined(SPY_DOXYGEN_INVOKED)
    //==============================================================================================
    //! @defgroup spy_supports_avx512_vbmi spy::supports::avx512::vbmi_
    //! @ingroup spy_isa_supplemental
    //! @brief AVX-512 Vector Byte Manipulation indicator
    //==============================================================================================
    //! @ingroup spy_supports_avx512_vbmi
    //!
    //! Evaluates to `true` when the AVX-512 Vector Byte Manipulation subset is enabled.
    //!
    //! `SPY_SIMD_IS_X86_AVX512_VBMI` is defined when the indicator is `true`.
    //!
    //! @groupheader{Example}
    //! @godbolt{samples/simd-additional.cpp}
    //==============================================================================================
    constexpr inline bool vbmi_ = _::implementation_defined {};
#else
    constexpr inline bool vbmi_ = false;
#endif

#if defined(__AVX512BF16__)
#define SPY_SIMD_IS_X86_AVX512_BF16
    constexpr inline bool bf16_ = true;
#elif defined(SPY_DOXYGEN_INVOKED)
    //==============================================================================================
    //! @defgroup spy_supports_avx512_bf16 spy::supports::avx512::bf16_
    //! @ingroup spy_isa_supplemental
    //! @brief AVX-512 bfloat16 indicator
    //==============================================================================================
    //! @ingroup spy_supports_avx512_bf16
    //!
    //! Evaluates to `true` when the AVX-512 bfloat16 subset is enabled.
    //!
    //! `SPY_SIMD_IS_X86_AVX512_BF16` is defined when the indicator is `true`.
    //!
    //! @groupheader{Example}
    //! @godbolt{samples/simd-additional.cpp}
    //==============================================================================================
    constexpr inline bool bf16_ = _::implementation_defined {};
#else
    constexpr inline bool bf16_ = false;
#endif

#if defined(__AVX512BITALG__)
#define SPY_SIMD_IS_X86_AVX512_BITALG
    constexpr inline bool bitalg_ = true;
#elif defined(SPY_DOXYGEN_INVOKED)
    //==============================================================================================
    //! @defgroup spy_supports_avx512_bitalg spy::supports::avx512::bitalg_
    //! @ingroup spy_isa_supplemental
    //! @brief AVX-512 Bit Algorithms indicator
    //==============================================================================================
    //! @ingroup spy_supports_avx512_bitalg
    //!
    //! Evaluates to `true` when the AVX-512 Bit Algorithms subset is enabled.
    //!
    //! `SPY_SIMD_IS_X86_AVX512_BITALG` is defined when the indicator is `true`.
    //!
    //! @groupheader{Example}
    //! @godbolt{samples/simd-additional.cpp}
    //==============================================================================================
    constexpr inline bool bitalg_ = _::implementation_defined {};
#else
    constexpr inline bool bitalg_ = false;
#endif

#if defined(__AVX512VBMI2__)
#define SPY_SIMD_IS_X86_AVX512_VBMI2
    constexpr inline bool vbmi2_ = true;
#elif defined(SPY_DOXYGEN_INVOKED)
    //==============================================================================================
    //! @defgroup spy_supports_avx512_vbmi2 spy::supports::avx512::vbmi2_
    //! @ingroup spy_isa_supplemental
    //! @brief AVX-512 Vector Byte Manipulation 2 indicator
    //==============================================================================================
    //! @ingroup spy_supports_avx512_vbmi2
    //!
    //! Evaluates to `true` when the AVX-512 Vector Byte Manipulation 2 subset is enabled.
    //!
    //! `SPY_SIMD_IS_X86_AVX512_VBMI2` is defined when the indicator is `true`.
    //!
    //! @groupheader{Example}
    //! @godbolt{samples/simd-additional.cpp}
    //==============================================================================================
    constexpr inline bool vbmi2_ = _::implementation_defined {};
#else
    constexpr inline bool vbmi2_ = false;
#endif

#if defined(__AVX512VNNI__)
#define SPY_SIMD_IS_X86_AVX512_VNNI
    constexpr inline bool vnni_ = true;
#elif defined(SPY_DOXYGEN_INVOKED)
    //==============================================================================================
    //! @defgroup spy_supports_avx512_vnni spy::supports::avx512::vnni_
    //! @ingroup spy_isa_supplemental
    //! @brief AVX-512 Vector Neural Network indicator
    //==============================================================================================
    //! @ingroup spy_supports_avx512_vnni
    //!
    //! Evaluates to `true` when the AVX-512 Vector Neural Network subset is enabled.
    //!
    //! `SPY_SIMD_IS_X86_AVX512_VNNI` is defined when the indicator is `true`.
    //!
    //! @groupheader{Example}
    //! @godbolt{samples/simd-additional.cpp}
    //==============================================================================================
    constexpr inline bool vnni_ = _::implementation_defined {};
#else
    constexpr inline bool vnni_ = false;
#endif

#if defined(__AVX512VP2INTERSECT__)
#define SPY_SIMD_IS_X86_AVX512_VP2INTERSECT
    constexpr inline bool vp2intersect_ = true;
#elif defined(SPY_DOXYGEN_INVOKED)
    //==============================================================================================
    //! @defgroup spy_supports_avx512_vp2intersect spy::supports::avx512::vp2intersect_
    //! @ingroup spy_isa_supplemental
    //! @brief AVX-512 vector pair intersection indicator
    //==============================================================================================
    //! @ingroup spy_supports_avx512_vp2intersect
    //!
    //! Evaluates to `true` when the AVX-512 vector pair intersection subset is enabled.
    //!
    //! `SPY_SIMD_IS_X86_AVX512_VP2INTERSECT` is defined when the indicator is `true`.
    //!
    //! @groupheader{Example}
    //! @godbolt{samples/simd-additional.cpp}
    //==============================================================================================
    constexpr inline bool vp2intersect_ = _::implementation_defined {};
#else
    constexpr inline bool vp2intersect_ = false;
#endif
  }

}
