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

  static_assert(!fp16::type);
  static_assert(!fp16::scalar_ops);
  static_assert(!fp16::vector_conversion);
  static_assert(!fp16::vector_ops);
}
