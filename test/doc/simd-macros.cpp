//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#include <array>
#include <cstddef>
#include <iostream>
#include <spy/spy.hpp>

#if defined(SPY_SIMD_SUPPORTS_SSE)
#include <xmmintrin.h>
#endif

using values = std::array<float, 4>;

values add(values const& a, values const& b)
{
  values sum {};
#if defined(SPY_SIMD_SUPPORTS_SSE)
  _mm_storeu_ps(sum.data(), _mm_add_ps(_mm_loadu_ps(a.data()), _mm_loadu_ps(b.data())));
#else
  for(std::size_t i = 0; i < sum.size(); ++i) sum[ i ] = a[ i ] + b[ i ];
#endif
  return sum;
}

int main()
{
  for(float value: add({1, 2, 3, 4}, {10, 20, 30, 40})) std::cout << value << ' ';
  std::cout << '\n';
}
//! [snippet]
