#include <iostream>
#include <spy/spy.hpp>

int main()
{
  std::cout << "Address sanitizer: "
            << (spy::supports::address_sanitizers_status ? "true" : "false") << "\n";

  std::cout << "Thread sanitizer: " << (spy::supports::thread_sanitizers_status ? "true" : "false")
            << "\n";

  std::cout << "Any sanitizer: " << (spy::supports::sanitizers_status ? "true" : "false") << "\n";
}
