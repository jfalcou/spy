##======================================================================================================================
##  SPDX-FileCopyrightText: SPY Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
cmake_minimum_required(VERSION 3.24)
project(spy LANGUAGES CXX)

if(DEFINED CMAKE_CUDA_COMPILER)
  enable_language(CUDA)
endif()

##======================================================================================================================
include(${PROJECT_SOURCE_DIR}/cmake/dependencies.cmake)

##======================================================================================================================
## Project setup via copacabana
##======================================================================================================================
set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} ${PROJECT_SOURCE_DIR}/cmake ${COPACABANA_SOURCE_DIR}/copacabana/cmake)
include(${COPACABANA_SOURCE_DIR}/copacabana/cmake/copacabana.cmake)
copa_project_version(
  MAJOR 4
  MINOR 0
  PATCH 0
  REPOSITORY https://github.com/jfalcou/spy)

##======================================================================================================================
## Options, each recorded for the summary below
##======================================================================================================================
copa_add_option(SPY_BUILD_TEST "Build tests for SPY" ${PROJECT_IS_TOP_LEVEL} LABEL "Unit tests")
copa_add_option(SPY_BUILD_DOCUMENTATION "Build Doxygen for SPY" OFF LABEL "Doxygen")
copa_add_option(SPY_ENABLE_SANITIZERS "Build tests with AddressSanitizer + UndefinedBehaviorSanitizer" OFF
                LABEL "Sanitizers")
copa_add_option(SPY_ENABLE_COVERAGE "Build tests with code coverage instrumentation" OFF LABEL "Coverage")
copa_add_option(SPY_COMPILE_COST "Measure what every test unit costs to compile" OFF LABEL "Compile cost")
copa_add_option(SPY_EXTERNAL_DEPENDENCIES "Take dependencies from the environment instead of fetching them" OFF
                LABEL "External dependencies")

if(SPY_BUILD_TEST)
  spy_get_package(TTS)
  include(${PROJECT_SOURCE_DIR}/cmake/compiler.cmake)
endif()

copa_show_options()

if(NOT SPY_QUIET)
  set(QUIET_OPTION "")
else()
  set(QUIET_OPTION "QUIET")
endif()

##======================================================================================================================
## Pre-commit hooks setup targets
##======================================================================================================================
copa_setup_precommit_hooks(${QUIET_OPTION})

##======================================================================================================================
## Install Process setup
##======================================================================================================================
copa_setup_install(
  LIBRARY spy
  FEATURES cxx_std_20
  DOC ${PROJECT_SOURCE_DIR}/LICENSE.md
  INCLUDE ${PROJECT_SOURCE_DIR}/include/spy)

##======================================================================================================================
## Setup doxygen
##======================================================================================================================
if(SPY_BUILD_DOCUMENTATION)
  copa_setup_doxygen(
    ${QUIET_OPTION}
    TARGET spy-doxygen
    DESTINATION "${PROJECT_BINARY_DIR}/doc"
    GODBOLT_LIBRARIES spy
    COLOR_HUE 165
    COLOR_SATURATION 95
    COLOR_LIGHTNESS 30)
endif()

##======================================================================================================================
## Standalone generation
##======================================================================================================================
copa_setup_standalone(
  QUIET
  FILE spy.hpp
  SOURCE include
  ROOT spy
  TARGET spy-standalone
  OUTPUT "${PROJECT_BINARY_DIR}")

##======================================================================================================================
## Tests setup
##======================================================================================================================
if(SPY_BUILD_TEST)
  if(SPY_ENABLE_SANITIZERS)
    copa_setup_sanitizers(spy_tests ENABLE_ASAN ENABLE_UBSAN)
  endif()

  include(CTest)
  enable_testing()
  add_subdirectory(test)

  if(SPY_ENABLE_COVERAGE)
    copa_setup_coverage(spy_tests)
  endif()

  if(SPY_COMPILE_COST)
    copa_setup_compile_cost(spy_tests)
  endif()
endif()
