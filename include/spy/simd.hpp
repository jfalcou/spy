//==================================================================================================
/*
  SPY - C++ Information Broker
  Copyright : SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#pragma once

#include <spy/simd/arm.hpp>
#include <spy/simd/ppc.hpp>
#include <spy/simd/riscv.hpp>
#include <spy/simd/wasm.hpp>
#include <spy/simd/x86.hpp>

#if !defined(SPY_SIMD_DETECTED)
#define SPY_SIMD_IS_UNKNOWN
#endif

namespace spy::_
{
  enum class simd_isa
  {
    undefined_ = -1,
    x86_       = 1000, // NOSONAR - scoped enumerator, always named through simd_isa::
    ppc_       = 2000, // NOSONAR - scoped enumerator, always named through simd_isa::
    arm_       = 3000, // NOSONAR - scoped enumerator, always named through simd_isa::
    arm_sve_   = 3500,
    wasm_      = 4000, // NOSONAR - scoped enumerator, always named through simd_isa::
    riscv_     = 5000  // NOSONAR - scoped enumerator, always named through simd_isa::
  };

  enum class simd_version
  {
    undefined_  = -1,
    sse1_       = 1110,
    sse2_       = 1120,
    sse3_       = 1130,
    ssse3_      = 1131,
    sse41_      = 1141,
    sse42_      = 1142,
    avx_        = 1201,
    avx2_       = 1202,
    avx512_     = 1300,
    vmx_        = 2000,
    vmx_2_03_   = 2203,
    vmx_2_05_   = 2205,
    vmx_2_06_   = 2206,
    vmx_2_07_   = 2207,
    vmx_3_00_   = 2300,
    vmx_3_01_   = 2301,
    vsx_        = 3000,
    vsx_2_06_   = 3206,
    vsx_2_07_   = 3207,
    vsx_3_00_   = 3300,
    vsx_3_01_   = 3301,
    neon_       = 4001,
    asimd_      = 4002,
    sve_        = 5000,
    fixed_sve_  = 5100,
    sve2_       = 5500,
    fixed_sve2_ = 5600,
    simd128_    = 6000,
    rvv_        = 7000,
    fixed_rvv_  = 7500
  };

  template<simd_version Version> constexpr int simd_width()
  {
    using enum simd_version;
    if constexpr(Version == simd128_ || (Version >= sse1_ && Version <= sse42_) ||
                 Version == neon_ || Version == asimd_ || (Version >= vmx_ && Version <= vsx_3_01_))
      return 128;
    else if constexpr(Version == avx_ || Version == avx2_) return 256;
    else if constexpr(Version == avx512_) return 512;
    else if constexpr(Version == rvv_) return -1;
    else if constexpr(Version == fixed_rvv_)
    {
#if defined(__riscv_v_fixed_vlen)
      return __riscv_v_fixed_vlen;
#else
      return -1;
#endif
    }
    else if constexpr(Version == sve_ || Version == sve2_)
    {
      return -1;
    }
    else if constexpr(Version == fixed_sve_ || Version == fixed_sve2_)
    {
#if defined(__ARM_FEATURE_SVE_BITS)
      return __ARM_FEATURE_SVE_BITS;
#else
      return -1;
#endif
    }
    else return -1;
  }

  template<simd_version Version> constexpr bool is_vsx()
  {
    return Version >= simd_version::vsx_ && Version <= simd_version::vsx_3_01_;
  }

  template<simd_version Version> constexpr int power_isa_level()
  {
    if constexpr(Version == simd_version::vsx_) return 206;
    else return static_cast<int>(Version) % 1000; // NOSONAR - std::to_underlying needs C++23
  }

  template<simd_version Version, _::stream OS> void print_power_isa_level(OS& os)
  {
    if constexpr(Version != simd_version::vmx_ && Version != simd_version::vsx_)
    {
      constexpr int level = power_isa_level<Version>();
      os << " with ISA v" << level / 100 << (level < 300 ? ".0" : ".") << level % 100;
    }
  }

  template<simd_isa InsSetArch, _::stream OS> void print_family(OS& os)
  {
    if constexpr(InsSetArch == simd_isa::x86_) os << "X86 SIMD";
    else if constexpr(InsSetArch == simd_isa::ppc_) os << "PPC SIMD";
    else if constexpr(InsSetArch == simd_isa::arm_) os << "ARM SIMD";
    else if constexpr(InsSetArch == simd_isa::arm_sve_) os << "ARM SVE";
    else if constexpr(InsSetArch == simd_isa::wasm_) os << "WASM SIMD";
    else if constexpr(InsSetArch == simd_isa::riscv_) os << "RISC-V SIMD";
    else os << "Undefined SIMD instruction set";
  }

  template<_::stream OS> void print_supplemental_sets(OS& os)
  {
    if constexpr(spy::supports::fma_) os << " (with FMA3 support)";
    if constexpr(spy::supports::fma4_) os << " (with FMA4 support)";
    if constexpr(spy::supports::xop_) os << " (with XOP support)";
  }

  template<simd_isa     InsSetArch = simd_isa::undefined_,
           simd_version Version    = simd_version::undefined_>
  struct simd_info
  {
    static constexpr auto isa     = InsSetArch;
    static constexpr auto version = Version;
    static constexpr int  width   = simd_width<Version>();

    static constexpr bool has_fixed_cardinal() { return width != -1; }

    template<simd_isa I2, simd_version V2>
    friend constexpr bool operator==(simd_info, simd_info<I2, V2>) noexcept
    {
      if constexpr(Version != simd_version::undefined_ && V2 != simd_version::undefined_)
        return (InsSetArch == I2) && (Version == V2);
      else return InsSetArch == I2;
    }

    template<simd_isa I2, simd_version V2>
    friend constexpr std::partial_ordering operator<=>(simd_info, simd_info<I2, V2>) noexcept
    {
      if constexpr(InsSetArch == I2)
      {
        if constexpr(Version == simd_version::undefined_ || V2 == simd_version::undefined_)
          return std::partial_ordering::equivalent;
        else if constexpr(is_vsx<Version>() && !is_vsx<V2>())
          return power_isa_level<V2>() <= power_isa_level<Version>()
                     ? std::partial_ordering::greater
                     : std::partial_ordering::unordered;
        else if constexpr(!is_vsx<Version>() && is_vsx<V2>())
          return power_isa_level<Version>() <= power_isa_level<V2>()
                     ? std::partial_ordering::less
                     : std::partial_ordering::unordered;
        else return Version <=> V2;
      }
      else if constexpr(InsSetArch == simd_isa::arm_sve_ && I2 == simd_isa::arm_)
        return std::partial_ordering::greater;
      else if constexpr(InsSetArch == simd_isa::arm_ && I2 == simd_isa::arm_sve_)
        return std::partial_ordering::less;
      else return std::partial_ordering::unordered;
    }

    template<_::stream OS> friend auto& operator<<(OS& os, simd_info const&)
    {
      using enum simd_version;
      if constexpr(Version == simd128_) os << "WASM SIMD128";
      else if constexpr(Version == sse1_) os << "X86 SSE";
      else if constexpr(Version == sse2_) os << "X86 SSE2";
      else if constexpr(Version == sse3_) os << "X86 SSE3";
      else if constexpr(Version == ssse3_) os << "X86 SSSE3";
      else if constexpr(Version == sse41_) os << "X86 SSE4.1";
      else if constexpr(Version == sse42_) os << "X86 SSE4.2";
      else if constexpr(Version == avx_) os << "X86 AVX";
      else if constexpr(Version == avx2_) os << "X86 AVX2";
      else if constexpr(Version == avx512_) os << "X86 AVX512";
      else if constexpr(Version >= vmx_ && Version <= vmx_3_01_)
      {
        os << "PPC VMX";
        _::print_power_isa_level<Version>(os);
      }
      else if constexpr(is_vsx<Version>())
      {
        os << "PPC VSX";
        _::print_power_isa_level<Version>(os);
      }
      else if constexpr(Version == neon_) os << "ARM NEON";
      else if constexpr(Version == asimd_) os << "ARM ASIMD";
      else if constexpr(Version == sve_) os << "ARM SVE (scalable)";
      else if constexpr(Version == fixed_sve_) os << "ARM SVE (" << simd_info::width << " bits)";
      else if constexpr(Version == sve2_) os << "ARM SVE2 (scalable)";
      else if constexpr(Version == fixed_sve2_) os << "ARM SVE2 (" << simd_info::width << " bits)";
      else if constexpr(Version == rvv_) os << "RISC-V RVV (scalable)";
      else if constexpr(Version == fixed_rvv_) os << "RISC-V RVV (" << simd_info::width << " bits)";
      else _::print_family<InsSetArch>(os);

      if constexpr(Version >= sse1_ && Version <= avx512_) _::print_supplemental_sets(os);
      return os;
    }
  };
}

namespace spy
{
  // clang-format off
//================================================================================================
//! @defgroup spy_simd_instruction_set spy::simd_instruction_set
//! @ingroup spy_isa
//! @brief Detected SIMD instruction set
//==================================================================================================
//! @ingroup spy_simd_instruction_set
//!
//! @groupheader{SIMD Instruction Sets}
//!
//! `spy::simd_instruction_set` is the highest SIMD instruction set enabled by the compiler flags,
//! such as `-mavx2`. It can be compared to the sets in the table with `==`, `!=`, `<`, `<=`, `>`,
//! and `>=`.
//!
//! | Extension           | Instruction set        | Macro                            |
//! | ------------------- | ---------------------- | -------------------------------- |
//! | **x86 SSE**         | `spy::sse1_`           | `SPY_SIMD_IS_X86_SSE`            |
//! | **x86 SSE**         | `spy::sse2_`           | `SPY_SIMD_IS_X86_SSE2`           |
//! | **x86 SSE**         | `spy::sse3_`           | `SPY_SIMD_IS_X86_SSE3`           |
//! | **x86 SSE**         | `spy::ssse3_`          | `SPY_SIMD_IS_X86_SSSE3`          |
//! | **x86 SSE**         | `spy::sse41_`          | `SPY_SIMD_IS_X86_SSE4_1`         |
//! | **x86 SSE**         | `spy::sse42_`          | `SPY_SIMD_IS_X86_SSE4_2`         |
//! | **x86 AVX**         | `spy::avx_`            | `SPY_SIMD_IS_X86_AVX`            |
//! | **x86 AVX**         | `spy::avx2_`           | `SPY_SIMD_IS_X86_AVX2`           |
//! | **x86 AVX-512F**    | `spy::avx512_`         | `SPY_SIMD_IS_X86_AVX512`         |
//! | **PowerPC VMX**     | `spy::vmx_`            | `SPY_SIMD_IS_PPC_VMX`            |
//! | **PowerPC VMX**     | `spy::vmx_2_03_`       | `SPY_SIMD_IS_PPC_VMX_2_03`       |
//! | **PowerPC VMX**     | `spy::vmx_2_05_`       | `SPY_SIMD_IS_PPC_VMX_2_05`       |
//! | **PowerPC VMX**     | `spy::vmx_2_06_`       | `SPY_SIMD_IS_PPC_VMX_2_06`       |
//! | **PowerPC VMX**     | `spy::vmx_2_07_`       | `SPY_SIMD_IS_PPC_VMX_2_07`       |
//! | **PowerPC VMX**     | `spy::vmx_3_00_`       | `SPY_SIMD_IS_PPC_VMX_3_00`       |
//! | **PowerPC VMX**     | `spy::vmx_3_01_`       | `SPY_SIMD_IS_PPC_VMX_3_01`       |
//! | **PowerPC VSX**     | `spy::vsx_`            | `SPY_SIMD_IS_PPC_VSX`            |
//! | **PowerPC VSX**     | `spy::vsx_2_06_`       | `SPY_SIMD_IS_PPC_VSX_2_06`       |
//! | **PowerPC VSX**     | `spy::vsx_2_07_`       | `SPY_SIMD_IS_PPC_VSX_2_07`       |
//! | **PowerPC VSX**     | `spy::vsx_3_00_`       | `SPY_SIMD_IS_PPC_VSX_3_00`       |
//! | **PowerPC VSX**     | `spy::vsx_3_01_`       | `SPY_SIMD_IS_PPC_VSX_3_01`       |
//! | **ARM 32-bit NEON** | `spy::neon_`           | `SPY_SIMD_IS_ARM_NEON`           |
//! | **AArch64 ASIMD**   | `spy::asimd_`          | `SPY_SIMD_IS_ARM_ASIMD`          |
//! | **ARM SVE**         | `spy::sve_`            | `SPY_SIMD_IS_ARM_FLEXIBLE_SVE`   |
//! | **ARM SVE**         | `spy::fixed_sve_`      | `SPY_SIMD_IS_ARM_FIXED_SVE`      |
//! | **ARM SVE**         | `spy::sve2_`           | `SPY_SIMD_IS_ARM_FLEXIBLE_SVE2`  |
//! | **ARM SVE**         | `spy::fixed_sve2_`     | `SPY_SIMD_IS_ARM_FIXED_SVE2`     |
//! | **WASM**            | `spy::simd128_`        | `SPY_SIMD_IS_WASM`               |
//! | **RISC-V**          | `spy::rvv_`            | `SPY_SIMD_IS_RISCV_FLEXIBLE_RVV` |
//! | **RISC-V**          | `spy::fixed_rvv_`      | `SPY_SIMD_IS_RISCV_FIXED_RVV`    |
//! | **None**            | `spy::undefined_simd_` | `SPY_SIMD_IS_UNKNOWN`            |
//!
//! A macro in this table is defined only if its set is the detected one, with two exceptions:
//! `SPY_SIMD_IS_PPC_VMX` is defined for every VMX set, and `SPY_SIMD_IS_PPC_VSX` for every VSX set.
//!
//! The printed form of an x86 set includes the supplemental sets FMA3, FMA4, and XOP when they are
//! enabled: `X86 AVX2 (with FMA3 support)`.
//!
//! @subgroupheader{Comparison}
//!
//! The suffix of a PowerPC set is its Power ISA level. The VMX intrinsics of ISA 2.07 and later
//! require VSX. Without VSX, the highest detected set is `spy::vmx_2_06_`. The higher VMX sets and
//! `spy::vsx_` are only used in comparisons.
//!
//! Within a family, the sets compare as follows:
//!
//! - A set compares greater than the sets it includes: `spy::avx_ > spy::sse41_` returns `true`.
//! - `spy::asimd_` compares greater than `spy::neon_`.
//! - The SVE sets are ordered by their instructions, then by the presence of a fixed vector length:
//!   `spy::sve_ < spy::fixed_sve_ < spy::sve2_ < spy::fixed_sve2_`.
//! - The RVV sets are ordered by the presence of a fixed vector length:
//!   `spy::rvv_ < spy::fixed_rvv_`.
//! - A VSX set compares greater than the VMX sets of the same or a lower Power ISA level, and
//!   unordered with those of a higher level. `spy::vsx_` compares with the VMX sets as a set of
//!   ISA 2.06, and less than the other VSX sets.
//!
//! Sets of different families (x86, PowerPC, ARM, SVE, WASM, RISC-V) compare unordered, except that
//! the SVE sets compare greater than `spy::neon_` and `spy::asimd_`.
//!
//! If the compiler flags enable no SIMD instruction set, `spy::simd_instruction_set` is
//! `spy::undefined_simd_`, which compares unordered with every other set and family.
//!
//! Between unordered sets, `!=` returns `true` and the other comparison operators return `false`.
//!
//! @subgroupheader{Macros of the Supported Sets}
//!
//! `SPY_SIMD_SUPPORTS_<SET>` is defined if `spy::simd_instruction_set >= spy::<set>_` returns
//! `true`. An AVX-512 build defines `SPY_SIMD_SUPPORTS_AVX2`, an SVE build defines
//! `SPY_SIMD_SUPPORTS_ASIMD`. The fixed SVE sets, the fixed RVV set, and the WASM set have no
//! corresponding macro.
//!
//! Functions calling intrinsics require the same guard as the corresponding header:
//!
//! @godbolt{samples/simd-macros.cpp}
//!
//! | Macro                        | Set              |
//! | ---------------------------- | ---------------- |
//! | `SPY_SIMD_SUPPORTS_SSE`      | `spy::sse1_`     |
//! | `SPY_SIMD_SUPPORTS_SSE2`     | `spy::sse2_`     |
//! | `SPY_SIMD_SUPPORTS_SSE3`     | `spy::sse3_`     |
//! | `SPY_SIMD_SUPPORTS_SSSE3`    | `spy::ssse3_`    |
//! | `SPY_SIMD_SUPPORTS_SSE4_1`   | `spy::sse41_`    |
//! | `SPY_SIMD_SUPPORTS_SSE4_2`   | `spy::sse42_`    |
//! | `SPY_SIMD_SUPPORTS_AVX`      | `spy::avx_`      |
//! | `SPY_SIMD_SUPPORTS_AVX2`     | `spy::avx2_`     |
//! | `SPY_SIMD_SUPPORTS_AVX512`   | `spy::avx512_`   |
//! | `SPY_SIMD_SUPPORTS_VMX`      | `spy::vmx_`      |
//! | `SPY_SIMD_SUPPORTS_VMX_2_03` | `spy::vmx_2_03_` |
//! | `SPY_SIMD_SUPPORTS_VMX_2_05` | `spy::vmx_2_05_` |
//! | `SPY_SIMD_SUPPORTS_VMX_2_06` | `spy::vmx_2_06_` |
//! | `SPY_SIMD_SUPPORTS_VMX_2_07` | `spy::vmx_2_07_` |
//! | `SPY_SIMD_SUPPORTS_VMX_3_00` | `spy::vmx_3_00_` |
//! | `SPY_SIMD_SUPPORTS_VMX_3_01` | `spy::vmx_3_01_` |
//! | `SPY_SIMD_SUPPORTS_VSX`      | `spy::vsx_`      |
//! | `SPY_SIMD_SUPPORTS_VSX_2_06` | `spy::vsx_2_06_` |
//! | `SPY_SIMD_SUPPORTS_VSX_2_07` | `spy::vsx_2_07_` |
//! | `SPY_SIMD_SUPPORTS_VSX_3_00` | `spy::vsx_3_00_` |
//! | `SPY_SIMD_SUPPORTS_VSX_3_01` | `spy::vsx_3_01_` |
//! | `SPY_SIMD_SUPPORTS_NEON`     | `spy::neon_`     |
//! | `SPY_SIMD_SUPPORTS_ASIMD`    | `spy::asimd_`    |
//! | `SPY_SIMD_SUPPORTS_SVE`      | `spy::sve_`      |
//! | `SPY_SIMD_SUPPORTS_SVE2`     | `spy::sve2_`     |
//! | `SPY_SIMD_SUPPORTS_RVV`      | `spy::rvv_`      |
//!
//! @subgroupheader{Register Width}
//!
//! `spy::simd_instruction_set.width` is the size in bits of a register of the detected set.
//!
//! Its value is -1 for a build without a SIMD set, or for an SVE, SVE2, or RVV build without a
//! fixed vector length. `spy::simd_instruction_set.has_fixed_cardinal()` returns `true` if `width`
//! is not -1.
//!
//! Compiler options specify the fixed vector length:
//! - SVE and SVE2: `-msve-vector-bits=512`, which defines `__ARM_FEATURE_SVE_BITS`.
//! - RVV: `-mrvv-vector-bits=zvl`, which defines `__riscv_v_fixed_vlen`.
//!
//! `width` is independent of the element types supported by the instruction set: VMX registers
//! contain 128 bits, without any double-precision vector type.
//!
//! @subgroupheader{Example - SIMD Instruction Sets}
//! @godbolt{samples/simd.cpp}
//!
//! @groupheader{SIMD Architectures}
//!
//! `spy::simd_instruction_set` can also be compared to a family of instruction sets.
//!
//! A family compares equivalent to each of its sets. For `spy::avx2_` and `spy::x86_simd_`, `==`,
//! `<=`, and `>=` return `true`, `!=`, `<`, and `>` return `false`.
//!
//! | Architecture | Family             | Macro                   |
//! | ------------ | ------------------ | ----------------------- |
//! | **x86**      | `spy::x86_simd_`   | `SPY_SIMD_IS_X86`       |
//! | **PowerPC**  | `spy::ppc_simd_`   | `SPY_SIMD_IS_PPC`       |
//! | **ARM**      | `spy::arm_simd_`   | `SPY_SIMD_IS_ARM`       |
//! | **WASM**     | `spy::wasm_simd_`  | `SPY_SIMD_IS_WASM`      |
//! | **RISC-V**   | `spy::riscv_simd_` | `SPY_SIMD_IS_RISCV_RVV` |
//! | **ARM SVE**  | `spy::sve_simd_`   | `SPY_SIMD_IS_ARM_SVE`   |
//! | **ARM SVE2** | `spy::sve_simd_`   | `SPY_SIMD_IS_ARM_SVE2`  |
//!
//! The macro of a family is defined for every set of the family. SVE and SVE2 share
//! `spy::sve_simd_` and have one macro each:
//! - `SPY_SIMD_IS_ARM_SVE` is defined for `spy::sve_` and `spy::fixed_sve_`.
//! - `SPY_SIMD_IS_ARM_SVE2` is defined for `spy::sve2_` and `spy::fixed_sve2_`.
//! - `SPY_SIMD_SUPPORTS_SVE` is defined for these four sets, and `SPY_SIMD_IS_ARM` for none of
//!   them.
//!
//! @subgroupheader{Example - SIMD Architectures}
//! @godbolt{samples/simd-arch.cpp}
//!
//! @groupheader{Supplemental Instruction Sets}
//!
//! A [supplemental set](@ref spy_isa_supplemental) adds instructions to a SIMD instruction set, and
//! has an indicator. The macro of the set is defined when its indicator is `true`.
//!
//! `spy::avx512_` only requires AVX-512F. The other AVX-512 subsets are supplemental sets.
//!
//! @subgroupheader{Example - Supplemental Instruction Sets}
//! @godbolt{samples/simd-additional.cpp}
//!
//================================================================================================
// clang-format off
#if defined(SPY_SIMD_DETECTED)
  constexpr inline auto simd_instruction_set = _::simd_info<SPY_SIMD_VENDOR, SPY_SIMD_DETECTED> {};
  #else
  constexpr inline auto simd_instruction_set = _::simd_info<> {};
#endif

  //================================================================================================
  //! @defgroup spy_simd_values SIMD Instruction Set Values
  //! @ingroup spy_isa
  //! @brief Named values of `spy::simd_instruction_set` and their macros
  //!
  //! These values have no conversion to `bool`. They are compared to `spy::simd_instruction_set`.
  //================================================================================================

  //! @defgroup spy_undefined_simd spy::undefined_simd_
  //! @ingroup spy_simd_values
  //! @brief No SIMD instruction set

  //! @ingroup spy_undefined_simd
  //!
  //! `spy::undefined_simd_` is equal to `spy::simd_instruction_set` when the compiler flags enable
  //! no SIMD instruction set.
  constexpr inline auto undefined_simd_ = _::simd_info<> {};

  //================================================================================================
  //! @defgroup spy_simd_wasm WebAssembly Sets
  //! @ingroup spy_simd_values
  //! @brief WebAssembly values of `spy::simd_instruction_set`
  //================================================================================================

  template<_::simd_version V = _::simd_version::undefined_>
  using wasm_simd_info             = _::simd_info<_::simd_isa::wasm_, V>;

  //! @defgroup spy_wasm_simd spy::wasm_simd_
  //! @ingroup spy_simd_wasm
  //! @brief Family of the WebAssembly SIMD instruction sets

  //! @ingroup spy_wasm_simd
  //!
  //! `spy::wasm_simd_` is equivalent to every WebAssembly set.
  constexpr inline auto wasm_simd_ = wasm_simd_info<> {};

  //! @defgroup spy_simd128 spy::simd128_
  //! @ingroup spy_simd_wasm
  //! @brief SIMD128 instruction set

  //! @ingroup spy_simd128
  //!
  //! `spy::simd128_` is equal to `spy::simd_instruction_set` when SIMD128 is the highest SIMD
  //! instruction set enabled by the compiler flags.
  constexpr inline auto simd128_ = wasm_simd_info<_::simd_version::simd128_> {};

  //================================================================================================
  //! @defgroup spy_simd_x86 x86 Sets
  //! @ingroup spy_simd_values
  //! @brief x86 values of `spy::simd_instruction_set`.
  //================================================================================================

  template<_::simd_version V = _::simd_version::undefined_>
  using x86_simd_info             = _::simd_info<_::simd_isa::x86_, V>;

  //! @defgroup spy_x86_simd spy::x86_simd_
  //! @ingroup spy_simd_x86
  //! @brief Family of the x86 SIMD instruction sets

  //! @ingroup spy_x86_simd
  //!
  //! `spy::x86_simd_` is equivalent to every x86 set.
  constexpr inline auto x86_simd_ = x86_simd_info<> {};

  //! @defgroup spy_sse1 spy::sse1_
  //! @ingroup spy_simd_x86
  //! @brief SSE instruction set

  //! @ingroup spy_sse1
  //!
  //! `spy::sse1_` is equal to `spy::simd_instruction_set` when SSE is the highest SIMD instruction
  //! set enabled by the compiler flags.
  constexpr inline auto sse1_ = x86_simd_info<_::simd_version::sse1_> {};

  //! @defgroup spy_sse2 spy::sse2_
  //! @ingroup spy_simd_x86
  //! @brief SSE2 instruction set

  //! @ingroup spy_sse2
  //!
  //! `spy::sse2_` is equal to `spy::simd_instruction_set` when SSE2 is the highest SIMD instruction
  //! set enabled by the compiler flags.
  constexpr inline auto sse2_ = x86_simd_info<_::simd_version::sse2_> {};

  //! @defgroup spy_sse3 spy::sse3_
  //! @ingroup spy_simd_x86
  //! @brief SSE3 instruction set

  //! @ingroup spy_sse3
  //!
  //! `spy::sse3_` is equal to `spy::simd_instruction_set` when SSE3 is the highest SIMD instruction
  //! set enabled by the compiler flags.
  constexpr inline auto sse3_ = x86_simd_info<_::simd_version::sse3_> {};

  //! @defgroup spy_ssse3 spy::ssse3_
  //! @ingroup spy_simd_x86
  //! @brief SSSE3 instruction set

  //! @ingroup spy_ssse3
  //!
  //! `spy::ssse3_` is equal to `spy::simd_instruction_set` when SSSE3 is the highest SIMD
  //! instruction set enabled by the compiler flags.
  constexpr inline auto ssse3_ = x86_simd_info<_::simd_version::ssse3_> {};

  //! @defgroup spy_sse41 spy::sse41_
  //! @ingroup spy_simd_x86
  //! @brief SSE4.1 instruction set

  //! @ingroup spy_sse41
  //!
  //! `spy::sse41_` is equal to `spy::simd_instruction_set` when SSE4.1 is the highest SIMD
  //! instruction set enabled by the compiler flags.
  constexpr inline auto sse41_ = x86_simd_info<_::simd_version::sse41_> {};

  //! @defgroup spy_sse42 spy::sse42_
  //! @ingroup spy_simd_x86
  //! @brief SSE4.2 instruction set

  //! @ingroup spy_sse42
  //!
  //! `spy::sse42_` is equal to `spy::simd_instruction_set` when SSE4.2 is the highest SIMD
  //! instruction set enabled by the compiler flags.
  constexpr inline auto sse42_ = x86_simd_info<_::simd_version::sse42_> {};

  //! @defgroup spy_avx spy::avx_
  //! @ingroup spy_simd_x86
  //! @brief AVX instruction set

  //! @ingroup spy_avx
  //!
  //! `spy::avx_` is equal to `spy::simd_instruction_set` when AVX is the highest SIMD instruction
  //! set enabled by the compiler flags.
  constexpr inline auto avx_ = x86_simd_info<_::simd_version::avx_> {};

  //! @defgroup spy_avx2 spy::avx2_
  //! @ingroup spy_simd_x86
  //! @brief AVX2 instruction set

  //! @ingroup spy_avx2
  //!
  //! `spy::avx2_` is equal to `spy::simd_instruction_set` when AVX2 is the highest SIMD instruction
  //! set enabled by the compiler flags.
  constexpr inline auto avx2_ = x86_simd_info<_::simd_version::avx2_> {};

  //! @defgroup spy_avx512 spy::avx512_
  //! @ingroup spy_simd_x86
  //! @brief AVX-512F instruction set

  //! @ingroup spy_avx512
  //!
  //! `spy::avx512_` is equal to `spy::simd_instruction_set` when AVX-512F is the highest SIMD
  //! instruction set enabled by the compiler flags.
  constexpr inline auto avx512_ = x86_simd_info<_::simd_version::avx512_> {};

  //================================================================================================
  //! @defgroup spy_simd_ppc PowerPC Sets
  //! @ingroup spy_simd_values
  //! @brief PowerPC values of `spy::simd_instruction_set`
  //================================================================================================

  template<_::simd_version V = _::simd_version::undefined_>
  using ppc_simd_info             = _::simd_info<_::simd_isa::ppc_, V>;

  //! @defgroup spy_ppc_simd spy::ppc_simd_
  //! @ingroup spy_simd_ppc
  //! @brief Family of the PowerPC SIMD instruction sets

  //! @ingroup spy_ppc_simd
  //!
  //! `spy::ppc_simd_` is equivalent to every PowerPC set.
  constexpr inline auto ppc_simd_ = ppc_simd_info<> {};

  //! @defgroup spy_vmx spy::vmx_
  //! @ingroup spy_simd_ppc
  //! @brief VMX instruction set below Power ISA 2.03

  //! @ingroup spy_vmx
  //!
  //! `spy::vmx_` is equal to `spy::simd_instruction_set` when VMX below Power ISA 2.03 is the
  //! highest SIMD instruction set enabled by the compiler flags.
  constexpr inline auto vmx_ = ppc_simd_info<_::simd_version::vmx_> {};

  //! @defgroup spy_vmx_2_03 spy::vmx_2_03_
  //! @ingroup spy_simd_ppc
  //! @brief VMX instruction set of Power ISA 2.03

  //! @ingroup spy_vmx_2_03
  //!
  //! `spy::vmx_2_03_` is equal to `spy::simd_instruction_set` when VMX of Power ISA 2.03 is the
  //! highest SIMD instruction set enabled by the compiler flags.
  constexpr inline auto vmx_2_03_ = ppc_simd_info<_::simd_version::vmx_2_03_> {};

  //! @defgroup spy_vmx_2_05 spy::vmx_2_05_
  //! @ingroup spy_simd_ppc
  //! @brief VMX instruction set of Power ISA 2.05

  //! @ingroup spy_vmx_2_05
  //!
  //! `spy::vmx_2_05_` is equal to `spy::simd_instruction_set` when VMX of Power ISA 2.05 is the
  //! highest SIMD instruction set enabled by the compiler flags.
  constexpr inline auto vmx_2_05_ = ppc_simd_info<_::simd_version::vmx_2_05_> {};

  //! @defgroup spy_vmx_2_06 spy::vmx_2_06_
  //! @ingroup spy_simd_ppc
  //! @brief VMX instruction set of Power ISA 2.06

  //! @ingroup spy_vmx_2_06
  //!
  //! `spy::vmx_2_06_` is equal to `spy::simd_instruction_set` when VMX of Power ISA 2.06 is the
  //! highest SIMD instruction set enabled by the compiler flags.
  constexpr inline auto vmx_2_06_ = ppc_simd_info<_::simd_version::vmx_2_06_> {};

  //! @defgroup spy_vmx_2_07 spy::vmx_2_07_
  //! @ingroup spy_simd_ppc
  //! @brief VMX instruction set of Power ISA 2.07

  //! @ingroup spy_vmx_2_07
  //!
  //! `spy::vmx_2_07_` is the VMX set of Power ISA 2.07, which is only used in comparisons, since a
  //! build with the instructions of this level has a VSX set.
  constexpr inline auto vmx_2_07_ = ppc_simd_info<_::simd_version::vmx_2_07_> {};

  //! @defgroup spy_vmx_3_00 spy::vmx_3_00_
  //! @ingroup spy_simd_ppc
  //! @brief VMX instruction set of Power ISA 3.0

  //! @ingroup spy_vmx_3_00
  //!
  //! `spy::vmx_3_00_` is the VMX set of Power ISA 3.0, which is only used in comparisons, since a
  //! build with the instructions of this level has a VSX set.
  constexpr inline auto vmx_3_00_ = ppc_simd_info<_::simd_version::vmx_3_00_> {};

  //! @defgroup spy_vmx_3_01 spy::vmx_3_01_
  //! @ingroup spy_simd_ppc
  //! @brief VMX instruction set of Power ISA 3.1

  //! @ingroup spy_vmx_3_01
  //!
  //! `spy::vmx_3_01_` is the VMX set of Power ISA 3.1, which is only used in comparisons, since a
  //! build with the instructions of this level has a VSX set.
  constexpr inline auto vmx_3_01_ = ppc_simd_info<_::simd_version::vmx_3_01_> {};

  //! @defgroup spy_vsx spy::vsx_
  //! @ingroup spy_simd_ppc
  //! @brief VSX instruction set

  //! @ingroup spy_vsx
  //!
  //! `spy::vsx_` is the VSX set without a Power ISA level, which is only used in comparisons.
  constexpr inline auto vsx_ = ppc_simd_info<_::simd_version::vsx_> {};

  //! @defgroup spy_vsx_2_06 spy::vsx_2_06_
  //! @ingroup spy_simd_ppc
  //! @brief VSX instruction set of Power ISA 2.06

  //! @ingroup spy_vsx_2_06
  //!
  //! `spy::vsx_2_06_` is equal to `spy::simd_instruction_set` when VSX of Power ISA 2.06 is the
  //! highest SIMD instruction set enabled by the compiler flags.
  constexpr inline auto vsx_2_06_ = ppc_simd_info<_::simd_version::vsx_2_06_> {};

  //! @defgroup spy_vsx_2_07 spy::vsx_2_07_
  //! @ingroup spy_simd_ppc
  //! @brief VSX instruction set of Power ISA 2.07

  //! @ingroup spy_vsx_2_07
  //!
  //! `spy::vsx_2_07_` is equal to `spy::simd_instruction_set` when VSX of Power ISA 2.07 is the
  //! highest SIMD instruction set enabled by the compiler flags.
  constexpr inline auto vsx_2_07_ = ppc_simd_info<_::simd_version::vsx_2_07_> {};

  //! @defgroup spy_vsx_3_00 spy::vsx_3_00_
  //! @ingroup spy_simd_ppc
  //! @brief VSX instruction set of Power ISA 3.0

  //! @ingroup spy_vsx_3_00
  //!
  //! `spy::vsx_3_00_` is equal to `spy::simd_instruction_set` when VSX of Power ISA 3.0 is the
  //! highest SIMD instruction set enabled by the compiler flags.
  constexpr inline auto vsx_3_00_ = ppc_simd_info<_::simd_version::vsx_3_00_> {};

  //! @defgroup spy_vsx_3_01 spy::vsx_3_01_
  //! @ingroup spy_simd_ppc
  //! @brief VSX instruction set of Power ISA 3.1

  //! @ingroup spy_vsx_3_01
  //!
  //! `spy::vsx_3_01_` is equal to `spy::simd_instruction_set` when VSX of Power ISA 3.1 is the
  //! highest SIMD instruction set enabled by the compiler flags.
  constexpr inline auto vsx_3_01_ = ppc_simd_info<_::simd_version::vsx_3_01_> {};

  template<_::simd_version V = _::simd_version::undefined_>
  using arm_simd_info = _::simd_info<_::simd_isa::arm_, V>;

  //================================================================================================
  //! @defgroup spy_simd_arm ARM Sets
  //! @ingroup spy_simd_values
  //! @brief ARM values of `spy::simd_instruction_set`
  //================================================================================================

  template<_::simd_version V = _::simd_version::undefined_>
  using sve_simd_info               = _::simd_info<_::simd_isa::arm_sve_, V>;

  //! @defgroup spy_arm_simd spy::arm_simd_
  //! @ingroup spy_simd_arm
  //! @brief Family of the NEON and ASIMD instruction sets

  //! @ingroup spy_arm_simd
  //!
  //! `spy::arm_simd_` is equivalent to `spy::neon_` and `spy::asimd_`. The family of the SVE sets
  //! is `spy::sve_simd_`.
  constexpr inline auto arm_simd_ = arm_simd_info<> {};

  //! @defgroup spy_neon spy::neon_
  //! @ingroup spy_simd_arm
  //! @brief NEON instruction set of 32-bit ARM

  //! @ingroup spy_neon
  //!
  //! `spy::neon_` is equal to `spy::simd_instruction_set` when 32-bit NEON is the highest SIMD
  //! instruction set enabled by the compiler flags.
  constexpr inline auto neon_ = arm_simd_info<_::simd_version::neon_> {};

  //! @defgroup spy_asimd spy::asimd_
  //! @ingroup spy_simd_arm
  //! @brief ASIMD instruction set of AArch64, also named NEON

  //! @ingroup spy_asimd
  //!
  //! `spy::asimd_` is equal to `spy::simd_instruction_set` when ASIMD is the highest SIMD
  //! instruction set enabled by the compiler flags.
  constexpr inline auto asimd_ = arm_simd_info<_::simd_version::asimd_> {};

  //! @defgroup spy_sve_simd spy::sve_simd_
  //! @ingroup spy_simd_arm
  //! @brief Family of the SVE and SVE2 instruction sets

  //! @ingroup spy_sve_simd
  //!
  //! `spy::sve_simd_` is equivalent to every SVE or SVE2 set. `SPY_SIMD_SUPPORTS_SVE` is defined
  //! for all of them.
  constexpr inline auto sve_simd_ = sve_simd_info<> {};

  //! @defgroup spy_sve spy::sve_
  //! @ingroup spy_simd_arm
  //! @brief SVE instruction set without a fixed vector length

  //! @ingroup spy_sve
  //!
  //! `spy::sve_` is equal to `spy::simd_instruction_set` when SVE without a fixed vector length is
  //! the highest SIMD instruction set enabled by the compiler flags.
  constexpr inline auto sve_ = sve_simd_info<_::simd_version::sve_> {};

  //! @defgroup spy_fixed_sve spy::fixed_sve_
  //! @ingroup spy_simd_arm
  //! @brief SVE instruction set with a fixed vector length

  //! @ingroup spy_fixed_sve
  //!
  //! `spy::fixed_sve_` is equal to `spy::simd_instruction_set` when SVE with a fixed vector length
  //! is the highest SIMD instruction set enabled by the compiler flags.
  constexpr inline auto fixed_sve_ = sve_simd_info<_::simd_version::fixed_sve_> {};

  //! @defgroup spy_sve2 spy::sve2_
  //! @ingroup spy_simd_arm
  //! @brief SVE2 instruction set without a fixed vector length

  //! @ingroup spy_sve2
  //!
  //! `spy::sve2_` is equal to `spy::simd_instruction_set` when SVE2 without a fixed vector length
  //! is the highest SIMD instruction set enabled by the compiler flags.
  constexpr inline auto sve2_ = sve_simd_info<_::simd_version::sve2_> {};

  //! @defgroup spy_fixed_sve2 spy::fixed_sve2_
  //! @ingroup spy_simd_arm
  //! @brief SVE2 instruction set with a fixed vector length

  //! @ingroup spy_fixed_sve2
  //!
  //! `spy::fixed_sve2_` is equal to `spy::simd_instruction_set` when SVE2 with a fixed vector
  //! length is the highest SIMD instruction set enabled by the compiler flags.
  constexpr inline auto fixed_sve2_ = sve_simd_info<_::simd_version::fixed_sve2_> {};

  //================================================================================================
  //! @defgroup spy_simd_riscv RISC-V Sets
  //! @ingroup spy_simd_values
  //! @brief RISC-V values of `spy::simd_instruction_set`
  //================================================================================================

  template<_::simd_version V = _::simd_version::undefined_>
  using riscv_simd_info             = _::simd_info<_::simd_isa::riscv_, V>;

  //! @defgroup spy_riscv_simd spy::riscv_simd_
  //! @ingroup spy_simd_riscv
  //! @brief Family of the RISC-V SIMD instruction sets

  //! @ingroup spy_riscv_simd
  //!
  //! `spy::riscv_simd_` is equivalent to every RISC-V set.
  constexpr inline auto riscv_simd_ = riscv_simd_info<> {};

  //! @defgroup spy_rvv spy::rvv_
  //! @ingroup spy_simd_riscv
  //! @brief RVV instruction set without a fixed vector length

  //! @ingroup spy_rvv
  //!
  //! `spy::rvv_` is equal to `spy::simd_instruction_set` when RVV without a fixed vector length is
  //! the highest SIMD instruction set enabled by the compiler flags.
  constexpr inline auto rvv_ = riscv_simd_info<_::simd_version::rvv_> {};

  //! @defgroup spy_fixed_rvv spy::fixed_rvv_
  //! @ingroup spy_simd_riscv
  //! @brief RVV instruction set with a fixed vector length

  //! @ingroup spy_fixed_rvv
  //!
  //! `spy::fixed_rvv_` is equal to `spy::simd_instruction_set` when RVV with a fixed vector length
  //! is the highest SIMD instruction set enabled by the compiler flags.
  constexpr inline auto fixed_rvv_ = riscv_simd_info<_::simd_version::fixed_rvv_> {};
}
