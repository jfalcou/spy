# Contributing to SPY

<!-- [contributing] -->

The project takes these contributions:

- bug reports.
- documentation fixes.
- a compiler or an instruction set not yet detected.
- new kinds of detection.

A contribution is licensed under the [Boost Software License
1.0](https://github.com/jfalcou/spy/blob/main/LICENSE.md), like the rest of the project.

Everyone taking part follows the [Code of
Conduct](https://github.com/jfalcou/spy/blob/main/CODE_OF_CONDUCT.md).

## Issues

Bug reports and feature requests are filed with the [issue
templates](https://github.com/jfalcou/spy/issues/new/choose). A report of a wrong detection gives
the compiler, its version, and the command line, or a Compiler Explorer link that reproduces it.

Questions, and designs to discuss before their patch is written, go to
[Discord](https://discord.gg/8A4Q4HkhcW).

## Pull requests

A pull request comes from a branch on a fork, and targets `main`. It contains:

- the change, in the style of the files it edits.
- a test that fails without the change, in the test file of the entity it changes, or in a new file
  beside that one.
- the documentation of every entity it changes, with the `spy-doxygen` target building without a
  warning.
- an entry under Upcoming version in
  [doc/changelog.md](https://github.com/jfalcou/spy/blob/main/doc/changelog.md), if the change
  affects a project using the library.

The CI builds a pull request on compilers and platforms its author may not have, and the description
names the ones the author tested.

A change to CMake, the CI workflows, or the presets has no unit test. Its description says what
changes for someone building the project, and whether an existing build directory keeps working.

A contributor who takes an [open issue](https://github.com/jfalcou/spy/issues) says so on the issue.

## Generative AI

A patch can be written with a language model. Its author has read every line of it, can explain it,
and has checked that it solves the problem of the issue rather than matching its wording. Reviewers
close a pull request its author cannot explain.

An account that opens pull requests in bulk is blocked from the repository.

## Courses and hackathons

A pull request opened for the quota of a course, a hackathon, or a seasonal event is welcome when it
solves an issue. A batch of whitespace fixes, typo fixes, or reformatted headers is closed.

The [good first issue](https://github.com/jfalcou/spy/labels/good%20first%20issue) label lists open
issues sized for a newcomer. Asked on [Discord](https://discord.gg/8A4Q4HkhcW), the maintainers
suggest an issue that fits the time available.

## Building and testing

```bash
cmake --preset gcc
cmake --build build/gcc --target unit.compiler.exe
ctest --preset gcc -R unit.compiler.exe
```

`ctest -R` runs the tests whose name matches its regular expression.

Each test file is a target of its own, and CMake globs the test directories, so a new `.cpp` needs
no CMake edit. `test/doc/` contains the documentation examples, built and run as tests. The presets
also cover the cross-compiled targets, from `wasm` to `gcc-aarch64-sve2` and `mingw64`.

`cmake --list-presets` lists the configure presets, one per compiler and configuration.

A contributor builds the whole suite and the documentation before a push:

```bash
cmake --build --preset gcc
ctest --preset gcc --output-on-failure
cmake --preset gcc -DSPY_BUILD_DOCUMENTATION=ON
cmake --build build/gcc --target spy-doxygen
```

In a clone of the repository with `pre-commit` installed, the `spy-setup-hooks` target sets up the
hooks that format the code at each commit:

```bash
cmake --build build/gcc --target spy-setup-hooks
```

The CI `Meta Checks` job runs the same hooks.

## Commits and pull requests

- Everything committed is in English, Doxygen comments included.
- A commit title is one short imperative line. A change that is not obvious has a body of a few
  sentences that explains it, and an obvious change has none.
- A branch name is `issue-<n>/<short-description>` for a tracked issue, or a short explicit name.
- The commit title and the pull request title of a change that closes a tracked issue read `Fix
  #<n> - short description`.
- A pull request description is prose that explains why the change is made. It has no section
  headers and no checklist of the steps run.

<!-- [contributing] -->
