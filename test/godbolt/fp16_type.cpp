//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <spy/spy.hpp>

int main()
{
  namespace fp16 = spy::supports::fp16;

  static_assert(fp16::type);
  static_assert(!fp16::scalar_ops);
  static_assert(!fp16::vector_conversion);
  static_assert(!fp16::vector_ops);

  constexpr auto half = static_cast<_Float16>(1.5f);
  static_assert(static_cast<float>(half) == 1.5f);
}
