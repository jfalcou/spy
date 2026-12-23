//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#if !defined(SPY_SIMD_DETECTED) && defined(__VSX__)
#define SPY_SIMD_IS_PPC_VSX
#if defined(__POWER10_VECTOR__) ||                                                                 \
    (defined(_ARCH_PWR10) && defined(__POWER9_VECTOR__) && !defined(__clang__))
#define SPY_SIMD_IS_PPC_VSX_3_01
#define SPY_SIMD_DETECTED ::spy::_::simd_version::vsx_3_01_
#elif defined(__POWER9_VECTOR__)
#define SPY_SIMD_IS_PPC_VSX_3_00
#define SPY_SIMD_DETECTED ::spy::_::simd_version::vsx_3_00_
#elif defined(__POWER8_VECTOR__)
#define SPY_SIMD_IS_PPC_VSX_2_07
#define SPY_SIMD_DETECTED ::spy::_::simd_version::vsx_2_07_
#else
#define SPY_SIMD_IS_PPC_VSX_2_06
#define SPY_SIMD_DETECTED ::spy::_::simd_version::vsx_2_06_
#endif
#endif

#if !defined(SPY_SIMD_DETECTED) && (defined(__ALTIVEC__) || defined(__VEC__))
#define SPY_SIMD_IS_PPC_VMX
#if defined(__POWER10_VECTOR__)
#define SPY_SIMD_IS_PPC_VMX_3_01
#define SPY_SIMD_DETECTED ::spy::_::simd_version::vmx_3_01_
#elif defined(__POWER9_VECTOR__)
#define SPY_SIMD_IS_PPC_VMX_3_00
#define SPY_SIMD_DETECTED ::spy::_::simd_version::vmx_3_00_
#elif defined(__POWER8_VECTOR__)
#define SPY_SIMD_IS_PPC_VMX_2_07
#define SPY_SIMD_DETECTED ::spy::_::simd_version::vmx_2_07_
#elif defined(_ARCH_PWR7)
#define SPY_SIMD_IS_PPC_VMX_2_06
#define SPY_SIMD_DETECTED ::spy::_::simd_version::vmx_2_06_
#elif defined(_ARCH_PWR6)
#define SPY_SIMD_IS_PPC_VMX_2_05
#define SPY_SIMD_DETECTED ::spy::_::simd_version::vmx_2_05_
#elif defined(_ARCH_PWR5)
#define SPY_SIMD_IS_PPC_VMX_2_03
#define SPY_SIMD_DETECTED ::spy::_::simd_version::vmx_2_03_
#else
#define SPY_SIMD_DETECTED ::spy::_::simd_version::vmx_
#endif
#endif

#if defined(SPY_SIMD_DETECTED) && !defined(SPY_SIMD_VENDOR)
#define SPY_SIMD_IS_PPC
#define SPY_SIMD_VENDOR ::spy::_::simd_isa::ppc_
#endif

#if defined(SPY_SIMD_IS_PPC_VSX_3_01)
#define SPY_SIMD_SUPPORTS_VSX_3_01
#endif

#if defined(SPY_SIMD_SUPPORTS_VSX_3_01) || defined(SPY_SIMD_IS_PPC_VSX_3_00)
#define SPY_SIMD_SUPPORTS_VSX_3_00
#endif

#if defined(SPY_SIMD_SUPPORTS_VSX_3_00) || defined(SPY_SIMD_IS_PPC_VSX_2_07)
#define SPY_SIMD_SUPPORTS_VSX_2_07
#endif

#if defined(SPY_SIMD_SUPPORTS_VSX_2_07) || defined(SPY_SIMD_IS_PPC_VSX_2_06)
#define SPY_SIMD_SUPPORTS_VSX_2_06
#endif

#if defined(SPY_SIMD_SUPPORTS_VSX_2_06)
#define SPY_SIMD_SUPPORTS_VSX
#endif

#if defined(SPY_SIMD_SUPPORTS_VSX_3_01) || defined(SPY_SIMD_IS_PPC_VMX_3_01)
#define SPY_SIMD_SUPPORTS_VMX_3_01
#endif

#if defined(SPY_SIMD_SUPPORTS_VMX_3_01) || defined(SPY_SIMD_SUPPORTS_VSX_3_00) ||                  \
    defined(SPY_SIMD_IS_PPC_VMX_3_00)
#define SPY_SIMD_SUPPORTS_VMX_3_00
#endif

#if defined(SPY_SIMD_SUPPORTS_VMX_3_00) || defined(SPY_SIMD_SUPPORTS_VSX_2_07) ||                  \
    defined(SPY_SIMD_IS_PPC_VMX_2_07)
#define SPY_SIMD_SUPPORTS_VMX_2_07
#endif

#if defined(SPY_SIMD_SUPPORTS_VMX_2_07) || defined(SPY_SIMD_SUPPORTS_VSX_2_06) ||                  \
    defined(SPY_SIMD_IS_PPC_VMX_2_06)
#define SPY_SIMD_SUPPORTS_VMX_2_06
#endif

#if defined(SPY_SIMD_SUPPORTS_VMX_2_06) || defined(SPY_SIMD_IS_PPC_VMX_2_05)
#define SPY_SIMD_SUPPORTS_VMX_2_05
#endif

#if defined(SPY_SIMD_SUPPORTS_VMX_2_05) || defined(SPY_SIMD_IS_PPC_VMX_2_03)
#define SPY_SIMD_SUPPORTS_VMX_2_03
#endif

#if defined(SPY_SIMD_SUPPORTS_VMX_2_03) || defined(SPY_SIMD_IS_PPC)
#define SPY_SIMD_SUPPORTS_VMX
#endif
