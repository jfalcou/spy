//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <spy/spy.hpp>

int main()
{
  static_assert(spy::compiler == spy::msvc_);
  static_assert(spy::architecture == spy::arm_);
  static_assert(spy::simd_instruction_set == spy::asimd_);
}

#if !defined(SPY_SIMD_SUPPORTS_ASIMD) || !defined(SPY_SIMD_SUPPORTS_NEON)
#error "The macros of ASIMD are missing"
#endif
