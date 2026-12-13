//==================================================================================================
/*
  SPY - C++ Informations Broker
  Copyright : SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#pragma once
#include <spy/compiler.hpp>

// Clang detection
#if defined(__has_feature)
#if __has_feature(address_sanitizer)
#define SPY_ADDRESS_SANITIZERS_ENABLED
#endif
#if __has_feature(thread_sanitizer)
#define SPY_THREAD_SANITIZERS_ENABLED
#endif
#endif

// g++/MSVC detection
#if !defined(SPY_ADDRESS_SANITIZERS_ENABLED)
#if defined(__SANITIZE_ADDRESS__)
#define SPY_ADDRESS_SANITIZERS_ENABLED
#endif
#endif

#if !defined(SPY_THREAD_SANITIZERS_ENABLED)
#if defined(__SANITIZE_THREAD__)
#define SPY_THREAD_SANITIZERS_ENABLED
#endif
#endif

namespace spy::supports
{
#if defined(SPY_ADDRESS_SANITIZERS_ENABLED)
  constexpr inline bool address_sanitizers_status = true;
#elif defined(SPY_DOXYGEN_INVOKED)
  //==================================================================================================
  //! @defgroup spy_supports_address_sanitizers_status spy::supports::address_sanitizers_status
  //! @ingroup spy_sanitizers
  //! @brief Address sanitizer indicator
  //================================================================================================
  //! @ingroup spy_supports_address_sanitizers_status
  //!
  //! Evaluates to `true` when the current translation unit is compiled with `-fsanitize=address`.
  //!
  //! `SPY_ADDRESS_SANITIZERS_ENABLED` is defined when the indicator is `true`.
  //!
  //! @groupheader{Example}
  //! @godbolt{samples/sanitizers.cpp}
  //==================================================================================================
  constexpr inline bool address_sanitizers_status = _::implementation_defined {};
#else
  constexpr inline bool address_sanitizers_status = false;
#endif

#if defined(SPY_THREAD_SANITIZERS_ENABLED)
  constexpr inline bool thread_sanitizers_status = true;
#elif defined(SPY_DOXYGEN_INVOKED)
  //==================================================================================================
  //! @defgroup spy_supports_thread_sanitizers_status spy::supports::thread_sanitizers_status
  //! @ingroup spy_sanitizers
  //! @brief Thread sanitizer indicator
  //================================================================================================
  //! @ingroup spy_supports_thread_sanitizers_status
  //!
  //! Evaluates to `true` when the current translation unit is compiled with `-fsanitize=thread`.
  //!
  //! `SPY_THREAD_SANITIZERS_ENABLED` is defined when the indicator is `true`.
  //!
  //! @groupheader{Example}
  //! @godbolt{samples/sanitizers.cpp}
  //==================================================================================================
  constexpr inline bool thread_sanitizers_status = _::implementation_defined {};
#else
  constexpr inline bool thread_sanitizers_status = false;
#endif

  //==================================================================================================
  //! @defgroup spy_supports_sanitizers_status spy::supports::sanitizers_status
  //! @ingroup spy_sanitizers
  //! @brief Sanitizer indicator
  //================================================================================================
  //! @ingroup spy_supports_sanitizers_status
  //!
  //! Evaluates to `true` when the address or the thread sanitizer is enabled.
  //!
  //! @groupheader{Example}
  //! @godbolt{samples/sanitizers.cpp}
  //==================================================================================================
  constexpr inline bool sanitizers_status = address_sanitizers_status || thread_sanitizers_status;
}

#if defined(SPY_COMPILER_IS_MSVC)
#define SPY_DISABLE_ADDRESS_SANITIZERS __declspec(no_sanitize_address)
#define SPY_DISABLE_THREAD_SANITIZERS
#define SPY_DISABLE_SANITIZERS __declspec(no_sanitize_address)
#elif defined(SPY_DOXYGEN_INVOKED)
//==================================================================================================
//! @defgroup spy_disable_address_sanitizers SPY_DISABLE_ADDRESS_SANITIZERS
//! @ingroup spy_sanitizers
//! @brief Excludes the function that follows from the instrumentation of the address sanitizer
//==================================================================================================
//! @ingroup spy_disable_address_sanitizers
//!
//! @groupheader{Example}
//! @godbolt{samples/disable-sanitizers.cpp}
//==================================================================================================
#define SPY_DISABLE_ADDRESS_SANITIZERS _::implementation_defined

//==================================================================================================
//! @defgroup spy_disable_thread_sanitizers SPY_DISABLE_THREAD_SANITIZERS
//! @ingroup spy_sanitizers
//! @brief Excludes the function that follows from the instrumentation of the thread sanitizer
//==================================================================================================
//! @ingroup spy_disable_thread_sanitizers
//!
//! @groupheader{Example}
//! @godbolt{samples/disable-sanitizers.cpp}
//==================================================================================================
#define SPY_DISABLE_THREAD_SANITIZERS  _::implementation_defined

//==================================================================================================
//! @defgroup spy_disable_sanitizers SPY_DISABLE_SANITIZERS
//! @ingroup spy_sanitizers
//! @brief Excludes the function that follows from the instrumentation of the address and thread
//! sanitizers
//==================================================================================================
//! @ingroup spy_disable_sanitizers
//!
//! @groupheader{Example}
//! @godbolt{samples/disable-sanitizers.cpp}
//==================================================================================================
#define SPY_DISABLE_SANITIZERS         _::implementation_defined
#else
#if defined(__has_attribute)
#if __has_attribute(no_sanitize_address)
#define SPY_DISABLE_ADDRESS_SANITIZERS __attribute__((no_sanitize_address))
#endif
#if __has_attribute(no_sanitize_thread)
#define SPY_DISABLE_THREAD_SANITIZERS __attribute__((no_sanitize_thread))
#endif
// Do not spell this as the two attributes above: clang keeps only the first on a declaration alone
#if __has_attribute(no_sanitize)
#define SPY_DISABLE_SANITIZERS __attribute__((no_sanitize("address", "thread")))
#endif
#endif
#if !defined(SPY_DISABLE_ADDRESS_SANITIZERS)
#define SPY_DISABLE_ADDRESS_SANITIZERS
#endif
#if !defined(SPY_DISABLE_THREAD_SANITIZERS)
#define SPY_DISABLE_THREAD_SANITIZERS
#endif
#if !defined(SPY_DISABLE_SANITIZERS)
#define SPY_DISABLE_SANITIZERS SPY_DISABLE_ADDRESS_SANITIZERS SPY_DISABLE_THREAD_SANITIZERS
#endif
#endif
