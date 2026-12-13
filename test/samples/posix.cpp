#include <iostream>
#include <spy/spy.hpp>

int main()
{
  if constexpr(spy::supports::posix_)
  {
    std::cout << "This code is compiled for a POSIX system.\n";
  }
}
