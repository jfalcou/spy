\mainpage C++ Information Broker

**SPY** is a C++20 library that detects the operating system, the architecture, the compiler, the
standard libraries, and the SIMD instruction set of a build.

Each compiler defines its own macros for these properties.
[Boost.Predef](https://www.boost.org/doc/libs/release/doc/html/predef.html) provides a common set of
macros for them. **SPY** provides `constexpr` objects, which can be compared and printed.

# Example

```cpp
#include <iostream>
#include <spy/spy.hpp>

int main()
{
  std::cout << "Operating system: " << spy::operating_system << '\n';
  std::cout << "Architecture: " << spy::architecture << '\n';
  std::cout << "SIMD instruction set: " << spy::simd_instruction_set << '\n';
  std::cout << "Compiler: " << spy::compiler << '\n';
  std::cout << "C standard library: " << spy::libc << '\n';
  std::cout << "C++ standard library: " << spy::stdlib << '\n';
}
```

# Documentation

- [Setup](@ref setup)
- [Usage](@ref spy_usage)
- [Main API](@ref api)
- [Changelog](@ref changelog)

# Talk

**SPY** was presented in a lightning talk at CppCon 2019:
- [Slides](https://docs.google.com/presentation/d/1nSBhU4pr5EWznni0MYsyDkMCr3O3q2XS-KQdz2_BRRI/edit?usp=sharing)
- [Video](https://www.youtube.com/watch?v=t406o2EhG-A)

@htmlonly
<center>
<iframe width="560" height="315" src="https://www.youtube.com/embed/t406o2EhG-A&amp;controls=0" title="YouTube video player" frameborder="0" allow="accelerometer; autoplay; clipboard-write; encrypted-media; gyroscope; picture-in-picture; web-share" allowfullscreen>
</iframe>
</center>
@endhtmlonly

# License

**SPY** is licensed under the [Boost Software License](@ref licence).
