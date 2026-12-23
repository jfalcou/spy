Testing SPY {#testing}
===========

# Running the tests {#testing-run}

The tests build and run from the root of a [repository clone](@ref setup-git-clone). The configure step fetches
**COPACABANA** and **TTS**, unless `SPY_EXTERNAL_DEPENDENCIES` is on:

```bash
cmake -S . -B build -G Ninja
cmake --build build --target spy-test
ctest --test-dir build
```

The tests are outside the default target, so `cmake --build build` alone builds none of them.
`ctest` runs every test of the build tree, and `ctest -R` the tests whose name matches a regular expression, as in
`ctest --test-dir build -R unit.compiler.exe`.

`-DCMAKE_CXX_COMPILER=<compiler>` on the configure line selects the test compiler.

`cmake --list-presets` lists the configure presets of `CMakePresets.json`. Each has a build preset and a test preset of the
same name, and the build preset builds `spy-test`. They cover:

- the native compilers.
- the cross-compiled targets, such as `wasm` and `gcc-aarch64-sve2`.
- the accelerators.
- `mingw64`.

`cmake --preset gcc-sanitize` configures the build tree `build/gcc-sanitize`,
and each preset has its tree under `build/`.

# CMake options {#testing-options}

The build takes these CMake options:

| Option | Default | Effect |
|---|---|---|
| `SPY_BUILD_TEST` | `ON` in the top-level project, `OFF` in a subproject | builds the tests |
| `SPY_BUILD_DOCUMENTATION` | `OFF` | adds the target `spy-doxygen` |
| `SPY_ENABLE_SANITIZERS` | `OFF` | builds the tests with ASan and UBSan |
| `SPY_ENABLE_COVERAGE` | `OFF` | adds the target `spy-coverage-report` |
| `SPY_COMPILE_COST` | `OFF` | measures the peak memory and the CPU time that each test takes to compile |
| `SPY_EXTERNAL_DEPENDENCIES` | `OFF` | uses the installed dependencies, and **COPACABANA** from `COPACABANA_SOURCE_DIR`, without fetching them |

Options are passed on the configure line, as in `cmake -S . -B build-sanitize -G Ninja -DSPY_ENABLE_SANITIZERS=ON`.

# Test layout {#testing-layout}

The `test` directory has four kinds of tests:

- `test/unit`: each source file is a [TTS](https://jfalcou.github.io/tts/) program, compiled to the test
  `unit.<file>.exe`. Its cases test the values **SPY** reports, with one `#if` branch per platform.
- `test/doc`: each source file is a documentation example, compiled to the test `doc.<file>.exe`.
- `test/failure`: each source file is a program that must not compile. Its test `failure.<file>.exe` passes when the
  build fails with each diagnostic of its `// build error:` lines, and a `// build error-gcc:` or
  `// build error-clang:` line applies to that compiler alone.
- `test/integration`: the projects that the integration workflow builds. Each gets **SPY** in one of three ways:
  by CPM, by FetchContent, or as an installed package.

A source file added to `test/unit`, `test/doc`, or `test/failure` becomes a test at the next build, which collects
the `.cpp` files of these directories again. A unit test source file begins with the license banner, as
`test/unit/version.cpp` does:

@include unit/version.cpp

Two tests are not collected from these directories:

- `unit.standalone.exe` compiles `test/integration/main.cpp` against the build tree's single header, without
  `include/` on its include path. Without a Python interpreter, the build writes no single header, and the test is
  absent.
- `unit.accelerator.device.cu` compiles `test/unit/accelerator.cu` as CUDA, when CMake finds a CUDA compiler. It
  launches a kernel that records whether `SPY_ACCELERATOR_DEVICE_PASS` is defined in device code.

`test/toolchain` has the toolchain files for the cross-compiled targets and their emulation scripts.

`test/godbolt` has the tests for the compilers that no CI runner has. `.github/scripts/godbolt.py` builds them on
[Compiler Explorer](https://godbolt.org/), one compiler per row of `.github/matrices/godbolt.yml`.
