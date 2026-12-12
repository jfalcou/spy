#include <spy/spy.hpp>

#include <iostream>

int main()
{
  std::cout << "This code compiled with " << spy::cpp_standard << ".\n";

  // Version checks
  using namespace spy::literal;
  if constexpr(spy::cpp_standard == 20_cpp) std::cout << "This code compiled with C++ 20.\n";
  if constexpr(spy::cpp_standard == 20) std::cout << "This code compiled with C++ 20.\n";
  if constexpr(spy::cpp_standard >= 23_cpp)
    std::cout << "This code compiled with C++ 23 or later.\n";
  if constexpr(spy::cpp_standard >= 23) std::cout << "This code compiled with C++ 23 or later.\n";
}
