##======================================================================================================================
##  SPDX-FileCopyrightText: SPY Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
copa_setup_test_targets()

copa_glob_unit(QUIET PATTERN "unit/*.cpp" INTERFACE spy_tests)
copa_glob_unit(QUIET PATTERN "doc/*.cpp" INTERFACE spy_tests)
copa_glob_failure_unit(QUIET PATTERN "failure/*.cpp" INTERFACE spy_tests)

##======================================================================================================================
## The standalone header compiled alone, without the sources on its include path
##======================================================================================================================
if(TARGET spy-standalone)
  add_library(spy_standalone_tests INTERFACE)
  target_compile_features(spy_standalone_tests INTERFACE cxx_std_20)
  target_compile_definitions(spy_standalone_tests INTERFACE SPY_STANDALONE)
  target_include_directories(spy_standalone_tests INTERFACE ${PROJECT_BINARY_DIR})

  copa_make_single_unit(
    INTERFACE spy_standalone_tests
    FILES integration/main.cpp
    ROOT ${PROJECT_SOURCE_DIR}/test
    NAME unit.standalone.exe
    DEPENDENCIES spy-standalone)
endif()

##======================================================================================================================
## accelerator.cpp and accelerator.cu are the same test compiled twice: as plain C++ spy must
## report no CUDA, as CUDA it must report some. Only the second needs a CUDA compiler to exist.
##======================================================================================================================
if(CMAKE_CUDA_COMPILER)
  copa_make_single_unit(
    INTERFACE spy_tests
    FILES unit/accelerator.cu
    ROOT ${PROJECT_SOURCE_DIR}/test
    NAME unit.accelerator.device.cu)
endif()
