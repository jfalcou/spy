//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

namespace spy::_
{
  enum class archs
  {
    undefined_ = -1,
    x86_       = 10,
    amd64_     = 11,
    ppc_       = 20,
    arm_       = 30,
    wasm_      = 40,
    riscv_     = 50
  };

  template<archs Arch> struct arch_info
  {
    static constexpr archs            vendor = Arch;

    constexpr explicit                operator bool() const noexcept;

    template<archs A2> constexpr bool operator==(arch_info<A2> const&) const noexcept
    {
      return A2 == vendor;
    }

    template<_::stream OS> friend auto& operator<<(OS& os, arch_info const&)
    {
      using enum archs;
      if(Arch == x86_) return os << "X86";
      if(Arch == amd64_) return os << "AMD64";
      if(Arch == ppc_) return os << "PowerPC";
      if(Arch == arm_) return os << "ARM";
      if(Arch == wasm_) return os << "WebAssembly";
      if(Arch == riscv_) return os << "RISC-V";

      return os << "Undefined Architecture";
    }
  };
}

namespace spy
{
#if defined(i386) || defined(__i386__) || defined(__i486__) || defined(__i586__) ||                \
    defined(__i686__) || defined(__i386) || defined(_M_IX86) || defined(_X86_) ||                  \
    defined(__THW_INTEL__) || defined(__I86__) || defined(__INTEL__)
  using arch_type = _::arch_info<_::archs::x86_>;
#define SPY_ARCH_IS_X86
#elif defined(__x86_64) || defined(__x86_64__) || defined(__amd64__) || defined(__amd64) ||        \
    defined(_M_X64)
#define SPY_ARCH_IS_AMD64
  using arch_type = _::arch_info<_::archs::amd64_>;
#elif defined(__powerpc) || defined(__powerpc__) || defined(__POWERPC__) || defined(__ppc__) ||    \
    defined(_M_PPC) || defined(_ARCH_PPC) || defined(__PPCGECKO__) || defined(__PPCBROADWAY__) ||  \
    defined(_XENON)
  using arch_type = _::arch_info<_::archs::ppc_>;
#define SPY_ARCH_IS_PPC
#elif defined(__arm__) || defined(__arm64) || defined(__thumb__) || defined(__TARGET_ARCH_ARM) ||  \
    defined(__TARGET_ARCH_THUMB) || defined(_M_ARM) || defined(_M_ARM64) ||                        \
    defined(__ARM_ARCH_ISA_A64)
  using arch_type = _::arch_info<_::archs::arm_>;
#define SPY_ARCH_IS_ARM
#elif defined(__wasm__)
  using arch_type = _::arch_info<_::archs::wasm_>;
#define SPY_ARCH_IS_WASM
#elif defined(__riscv)
  using arch_type = _::arch_info<_::archs::riscv_>;
#define SPY_ARCH_IS_RISCV
#else
#define SPY_ARCH_IS_UNKNOWN
  using arch_type = _::arch_info<_::archs::undefined_>;
#endif

  //================================================================================================
  //! @defgroup spy_architecture spy::architecture
  //! @ingroup spy_platform
  //! @brief Detected processor architecture
  //================================================================================================
  //! @ingroup spy_architecture
  //!
  //! `spy::architecture` can be compared to the values in the table with `==` and `!=`.
  //!
  //! A value in the table converts to `true` if it is the architecture of the target.
  //!
  //! @groupheader{Supported Values}
  //!
  //! Name            | Architecture                            | Macro
  //! --------------- | --------------------------------------- | ------------------
  //! `spy::amd64_`   | AMD64, also named x86-64 or Intel 64    | `SPY_ARCH_IS_AMD64`
  //! `spy::arm_`     | ARM, AArch32 and AArch64                | `SPY_ARCH_IS_ARM`
  //! `spy::ppc_`     | PowerPC                                 | `SPY_ARCH_IS_PPC`
  //! `spy::riscv_`   | RISC-V                                  | `SPY_ARCH_IS_RISCV`
  //! `spy::wasm_`    | WebAssembly                             | `SPY_ARCH_IS_WASM`
  //! `spy::x86_`     | IA-32, the 32-bit x86                   | `SPY_ARCH_IS_X86`
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/architecture.cpp,snippet}
  //================================================================================================
  constexpr inline arch_type architecture;
}

namespace spy::_
{
  template<archs Arch> constexpr arch_info<Arch>::operator bool() const noexcept
  {
    return spy::architecture == *this;
  }
}

namespace spy
{
  //================================================================================================
  //! @defgroup spy_architecture_values Architecture Values
  //! @ingroup spy_platform
  //! @brief Named values of `spy::architecture` and their macros
  //================================================================================================

  //! @defgroup spy_amd64 spy::amd64_
  //! @ingroup spy_architecture_values
  //! @brief 64-bit x86 architecture

  //! @ingroup spy_amd64
  //!
  //! `spy::amd64_` converts to `true`, and is equal to `spy::architecture`, when the processor
  //! architecture is AMD64, also named x86-64 or Intel 64.
  constexpr inline auto amd64_ = _::arch_info<_::archs::amd64_> {};

  //! @defgroup spy_arm spy::arm_
  //! @ingroup spy_architecture_values
  //! @brief ARM architectures

  //! @ingroup spy_arm
  //!
  //! `spy::arm_` converts to `true`, and is equal to `spy::architecture`, when the processor
  //! architecture is ARM, 32-bit or 64-bit.
  constexpr inline auto arm_   = _::arch_info<_::archs::arm_> {};

  //! @defgroup spy_ppc spy::ppc_
  //! @ingroup spy_architecture_values
  //! @brief PowerPC architectures

  //! @ingroup spy_ppc
  //!
  //! `spy::ppc_` converts to `true`, and is equal to `spy::architecture`, when the processor
  //! architecture is PowerPC, 32-bit or 64-bit.
  constexpr inline auto ppc_   = _::arch_info<_::archs::ppc_> {};

  //! @defgroup spy_riscv spy::riscv_
  //! @ingroup spy_architecture_values
  //! @brief RISC-V architectures

  //! @ingroup spy_riscv
  //!
  //! `spy::riscv_` converts to `true`, and is equal to `spy::architecture`, when the processor
  //! architecture is RISC-V, 32-bit or 64-bit.
  constexpr inline auto riscv_ = _::arch_info<_::archs::riscv_> {};

  //! @defgroup spy_wasm spy::wasm_
  //! @ingroup spy_architecture_values
  //! @brief WebAssembly architecture

  //! @ingroup spy_wasm
  //!
  //! `spy::wasm_` converts to `true`, and is equal to `spy::architecture`, when the processor
  //! architecture is WebAssembly.
  constexpr inline auto wasm_  = _::arch_info<_::archs::wasm_> {};

  //! @defgroup spy_x86 spy::x86_
  //! @ingroup spy_architecture_values
  //! @brief 32-bit x86 architecture

  //! @ingroup spy_x86
  //!
  //! `spy::x86_` converts to `true`, and is equal to `spy::architecture`, when the processor
  //! architecture is IA-32, the 32-bit x86.
  constexpr inline auto x86_   = _::arch_info<_::archs::x86_> {};
}
