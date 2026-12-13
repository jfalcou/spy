#include <iostream>
#include <spy/spy.hpp>

int half(int n)
{
#if defined(SPY_COMPILER_IS_CLANG)
  __builtin_assume(n >= 0);
#endif
  return n / 2;
}

int main() { std::cout << half(42) << '\n'; }
