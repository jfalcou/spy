//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#ifndef SPY_SPY_HPP_INCLUDED
#define SPY_SPY_HPP_INCLUDED

//======================================================================================================================
//! @namespace spy
//! @brief Main **SPY** namespace
//======================================================================================================================

//======================================================================================================================
//! @namespace spy::supports
//! @brief Indicators of the optional features enabled in a build
//======================================================================================================================

//======================================================================================================================
//! @namespace spy::supports::arm
//! @brief Indicators of the ARM extensions enabled by the compiler flags
//======================================================================================================================

//======================================================================================================================
//! @namespace spy::supports::avx512
//! @brief Indicators of the AVX-512 subsets enabled by the compiler flags
//======================================================================================================================

//======================================================================================================================
//! @namespace spy::supports::fp16
//! @brief Indicators of the half-precision support of the target
//======================================================================================================================

//======================================================================================================================
//! @namespace spy::literal
//! @brief User-defined literals for C++ standards and for the versions of compilers, standard
//! libraries, and accelerator programming models
//======================================================================================================================

#if defined(_MSC_VER)
#if _MSVC_LANG < 202002L
#error "SPY C++ version error"
#include "SPY requires C++20 or higher. Use /std:c++20 or higher to enable C++20 features."
#endif
#else
#if __cplusplus < 202002L
#error "SPY C++ version error"
#include "SPY requires C++20 or higher. Use -std=c++20 or higher to enable C++20 features."
#endif
#endif

#include <spy/detail.hpp>

#include <spy/accelerator.hpp>
#include <spy/arch.hpp>
#include <spy/compiler.hpp>
#include <spy/data_model.hpp>
#include <spy/libc.hpp>
#include <spy/os.hpp>
#include <spy/sanitizers.hpp>
#include <spy/simd.hpp>
#include <spy/standard.hpp>
#include <spy/stdlib.hpp>
#include <spy/types.hpp>
#include <spy/version.hpp>

#endif
