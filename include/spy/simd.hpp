//==================================================================================================
/*
  SPY - C++ Informations Broker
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
      else os << "Undefined SIMD instructions set";

      if constexpr(Version >= sse1_ && Version <= avx512_) _::print_supplemental_sets(os);
      return os;
    }
  };
}

namespace spy
{
  // clang-format off
//================================================================================================
//! @ingroup spy_isa
//! @brief SIMD extensions set  reporting value
//!
//! @groupheader{SIMD Instructions Sets}
//! `spy::simd_instruction_set` compares to a reference instruction set by `==`, `<`, `<=`, `>`, and
//! `>=`. The sets detected depend on the instruction set architecture of the target.
//!
//! | Extension           | Instructions set   | Macro                            |
//! | ------------------- | ------------------ | -------------------------------- |
//! | **X86 SSE**         | `spy::sse1_`       | `SPY_SIMD_IS_X86_SSE`            |
//! | **X86 SSE**         | `spy::sse2_`       | `SPY_SIMD_IS_X86_SSE2`           |
//! | **X86 SSE**         | `spy::sse3_`       | `SPY_SIMD_IS_X86_SSE3`           |
//! | **X86 SSE**         | `spy::ssse3_`      | `SPY_SIMD_IS_X86_SSSE3`          |
//! | **X86 SSE**         | `spy::sse41_`      | `SPY_SIMD_IS_X86_SSE4_1`         |
//! | **X86 SSE**         | `spy::sse42_`      | `SPY_SIMD_IS_X86_SSE4_2`         |
//! | **X86 AVX**         | `spy::avx_`        | `SPY_SIMD_IS_X86_AVX`            |
//! | **X86 AVX**         | `spy::avx2_`       | `SPY_SIMD_IS_X86_AVX2`           |
//! | **X86 AVX-512F**    | `spy::avx512_`     | `SPY_SIMD_IS_X86_AVX512`         |
//! | **Power PC VMX**    | `spy::vmx_`        | `SPY_SIMD_IS_PPC_VMX`            |
//! | **Power PC VMX**    | `spy::vmx_2_03_`   | `SPY_SIMD_IS_PPC_VMX_2_03`       |
//! | **Power PC VMX**    | `spy::vmx_2_05_`   | `SPY_SIMD_IS_PPC_VMX_2_05`       |
//! | **Power PC VMX**    | `spy::vmx_2_06_`   | `SPY_SIMD_IS_PPC_VMX_2_06`       |
//! | **Power PC VMX**    | `spy::vmx_2_07_`   | `SPY_SIMD_IS_PPC_VMX_2_07`       |
//! | **Power PC VMX**    | `spy::vmx_3_00_`   | `SPY_SIMD_IS_PPC_VMX_3_00`       |
//! | **Power PC VMX**    | `spy::vmx_3_01_`   | `SPY_SIMD_IS_PPC_VMX_3_01`       |
//! | **Power PC VSX**    | `spy::vsx_`        | `SPY_SIMD_IS_PPC_VSX`            |
//! | **Power PC VSX**    | `spy::vsx_2_06_`   | `SPY_SIMD_IS_PPC_VSX_2_06`       |
//! | **Power PC VSX**    | `spy::vsx_2_07_`   | `SPY_SIMD_IS_PPC_VSX_2_07`       |
//! | **Power PC VSX**    | `spy::vsx_3_00_`   | `SPY_SIMD_IS_PPC_VSX_3_00`       |
//! | **Power PC VSX**    | `spy::vsx_3_01_`   | `SPY_SIMD_IS_PPC_VSX_3_01`       |
//! | **ARM 32-bit NEON** | `spy::neon_`       | `SPY_SIMD_IS_ARM_NEON`           |
//! | **AArch64 ASIMD**   | `spy::asimd_`      | `SPY_SIMD_IS_ARM_ASIMD`          |
//! | **ARM SVE**         | `spy::sve_`        | `SPY_SIMD_IS_ARM_FLEXIBLE_SVE`   |
//! | **ARM SVE**         | `spy::fixed_sve_`  | `SPY_SIMD_IS_ARM_FIXED_SVE`      |
//! | **ARM SVE**         | `spy::sve2_`       | `SPY_SIMD_IS_ARM_FLEXIBLE_SVE2`  |
//! | **ARM SVE**         | `spy::fixed_sve2_` | `SPY_SIMD_IS_ARM_FIXED_SVE2`     |
//! | **WASM**            | `spy::simd128_`    | `SPY_SIMD_IS_WASM`               |
//! | **RISC-V**          | `spy::rvv_`        | `SPY_SIMD_IS_RISCV_FLEXIBLE_RVV` |
//! | **RISC-V**          | `spy::fixed_rvv_`  | `SPY_SIMD_IS_RISCV_FIXED_RVV`    |
//!
//! The macro of a set of this table is defined only if `spy::simd_instruction_set == spy::<set>_`
//! is true. However, `SPY_SIMD_IS_PPC_VMX` is defined for every VMX set and `SPY_SIMD_IS_PPC_VSX`
//! for every VSX set.
//!
//! A set compares above every set it supersedes: `spy::avx_` is greater than `spy::sse41_`, a
//! subset of its instructions.
//! The SVE sets are ordered by their instructions, then by the presence of a fixed vector length:
//! `spy::sve_ < spy::fixed_sve_ < spy::sve2_ < spy::fixed_sve2_`.
//!
//! The suffix of a Power PC set corresponds to the Power ISA level of the vector instructions
//! enabled by the compiler flags. If VSX is disabled, the highest set that can be detected is
//! `spy::vmx_2_06_`, since VMX intrinsics of ISA 2.07 or higher require VSX. The higher VMX sets
//! and `spy::vsx_` can be used in comparisons, but no build reports them.
//!
//! A VSX set compares above the VMX sets up to its Power ISA level, but is unordered relative to
//! the VMX sets of higher levels. `spy::vsx_` compares to the VMX sets as ISA 2.06 does, and below
//! the other VSX sets.
//!
//! Sets of two families (x86, Power PC, ARM, SVE, WASM, or RISC-V) are unordered, except an SVE
//! set, which compares above every NEON and ASIMD set. `spy::asimd_` also compares above
//! `spy::neon_`.
//!
//! A build defines `SPY_SIMD_SUPPORTS_<SET>` for its set and for every set below it, where
//! `spy::simd_instruction_set >= spy::<set>_` is true: an AVX-512 build defines
//! `SPY_SIMD_SUPPORTS_AVX2`, and an SVE build defines `SPY_SIMD_SUPPORTS_ASIMD`. Every AArch64
//! build with Advanced SIMD defines `SPY_SIMD_SUPPORTS_NEON`, since `spy::asimd_` compares above
//! `spy::neon_`. The fixed SVE and RVV sets and the WASM set have no such macro.
//!
//! @code
//! #if defined(SPY_SIMD_SUPPORTS_AVX2)
//! #include <immintrin.h>
//! #endif
//! @endcode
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
//! The constexpr static field `width` of `spy::simd_instruction_set` contains the register size of
//! the detected set in bits.
//!
//! `width` is -1 for a build without a SIMD set, or for an SVE, SVE2, or RVV build without a fixed
//! vector length. `spy::simd_instruction_set.has_fixed_cardinal()` is `true` if `width` is
//! not -1.
//!
//! @subgroupheader{Example - SIMD Instructions Sets}
//! @godbolt{samples/simd.cpp}
//!
//! @groupheader{SIMD Architectures}
//!
//! `spy::simd_instruction_set` also compares to the marker of a family of instruction sets.
//!
//! A family marker compares as equivalent to every set of its family: `spy::avx2_ == spy::x86_simd_`,
//! `spy::avx2_ <= spy::x86_simd_`, and `spy::avx2_ >= spy::x86_simd_` are true, and `<` and `>` are
//! false.
//!
//! | Architecture | Generic indicator  | Macro                   |
//! | ------------ | ------------------ | ----------------------- |
//! | **X86**      | `spy::x86_simd_`   | `SPY_SIMD_IS_X86`       |
//! | **Power PC** | `spy::ppc_simd_`   | `SPY_SIMD_IS_PPC`       |
//! | **ARM**      | `spy::arm_simd_`   | `SPY_SIMD_IS_ARM`       |
//! | **WASM**     | `spy::wasm_simd_`  | `SPY_SIMD_IS_WASM`      |
//! | **RISC-V**   | `spy::riscv_simd_` | `SPY_SIMD_IS_RISCV_RVV` |
//! | **ARM SVE**  | `spy::sve_simd_`   | `SPY_SIMD_IS_ARM_SVE`   |
//! | **ARM SVE2** | `spy::sve_simd_`   | `SPY_SIMD_IS_ARM_SVE2`  |
//!
//! The macro of a family is defined with every set of the family, except for the SVE family, which
//! has one marker and two macros:
//! - A build on `spy::sve_` or `spy::fixed_sve_` defines `SPY_SIMD_IS_ARM_SVE`.
//! - A build on `spy::sve2_` or `spy::fixed_sve2_` defines `SPY_SIMD_IS_ARM_SVE2`.
//! - Both builds define `SPY_SIMD_SUPPORTS_SVE`, and neither defines `SPY_SIMD_IS_ARM`.
//!
//! @subgroupheader{Example - SIMD Architectures}
//! @godbolt{samples/simd-arch.cpp}
//!
//! @groupheader{Supplemental Instructions sets}
//!
//! Some SIMD instructions sets add supplemental instructions to an existing set. The
//! `spy::supports` namespace contains one indicator per supplemental set, `spy::supports::fma_`,
//! `spy::supports::fma4_`, `spy::supports::xop_` and `spy::supports::f16c_` for the AVX family,
//! `spy::supports::arm::bf16_` for the NEON, ASIMD, and SVE sets, and the `spy::supports::avx512`
//! namespace for the AVX-512 subsets. Their entries are in the group @ref spy_isa_supplemental.
//!
//! `spy::avx512_` requires AVX-512F alone. The other AVX-512 subsets have their indicators in
//! `spy::supports::avx512`, except AVX512-FP16, whose indicators are in `spy::supports::fp16`.
//!
//! The macro of a supplemental set is defined when its indicator is `true`, beside the macro of the
//! detected set.
//!
//! @subgroupheader{Example - Supplemental Instructions Sets}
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
  // Available SIMD instructions set
  //================================================================================================
  constexpr inline auto undefined_simd_ = _::simd_info<> {};

  template<_::simd_version V = _::simd_version::undefined_>
  using wasm_simd_info             = _::simd_info<_::simd_isa::wasm_, V>;

  constexpr inline auto wasm_simd_ = wasm_simd_info<> {};
  constexpr inline auto simd128_   = wasm_simd_info<_::simd_version::simd128_> {};

  template<_::simd_version V = _::simd_version::undefined_>
  using x86_simd_info             = _::simd_info<_::simd_isa::x86_, V>;

  constexpr inline auto x86_simd_ = x86_simd_info<> {};
  constexpr inline auto sse1_     = x86_simd_info<_::simd_version::sse1_> {};
  constexpr inline auto sse2_     = x86_simd_info<_::simd_version::sse2_> {};
  constexpr inline auto sse3_     = x86_simd_info<_::simd_version::sse3_> {};
  constexpr inline auto ssse3_    = x86_simd_info<_::simd_version::ssse3_> {};
  constexpr inline auto sse41_    = x86_simd_info<_::simd_version::sse41_> {};
  constexpr inline auto sse42_    = x86_simd_info<_::simd_version::sse42_> {};
  constexpr inline auto avx_      = x86_simd_info<_::simd_version::avx_> {};
  constexpr inline auto avx2_     = x86_simd_info<_::simd_version::avx2_> {};
  constexpr inline auto avx512_   = x86_simd_info<_::simd_version::avx512_> {};

  template<_::simd_version V = _::simd_version::undefined_>
  using ppc_simd_info             = _::simd_info<_::simd_isa::ppc_, V>;

  constexpr inline auto ppc_simd_ = ppc_simd_info<> {};
  constexpr inline auto vmx_      = ppc_simd_info<_::simd_version::vmx_> {};
  constexpr inline auto vmx_2_03_ = ppc_simd_info<_::simd_version::vmx_2_03_> {};
  constexpr inline auto vmx_2_05_ = ppc_simd_info<_::simd_version::vmx_2_05_> {};
  constexpr inline auto vmx_2_06_ = ppc_simd_info<_::simd_version::vmx_2_06_> {};
  constexpr inline auto vmx_2_07_ = ppc_simd_info<_::simd_version::vmx_2_07_> {};
  constexpr inline auto vmx_3_00_ = ppc_simd_info<_::simd_version::vmx_3_00_> {};
  constexpr inline auto vmx_3_01_ = ppc_simd_info<_::simd_version::vmx_3_01_> {};

  constexpr inline auto vsx_      = ppc_simd_info<_::simd_version::vsx_> {};
  constexpr inline auto vsx_2_06_ = ppc_simd_info<_::simd_version::vsx_2_06_> {};
  constexpr inline auto vsx_2_07_ = ppc_simd_info<_::simd_version::vsx_2_07_> {};
  constexpr inline auto vsx_3_00_ = ppc_simd_info<_::simd_version::vsx_3_00_> {};
  constexpr inline auto vsx_3_01_ = ppc_simd_info<_::simd_version::vsx_3_01_> {};

  template<_::simd_version V = _::simd_version::undefined_>
  using arm_simd_info = _::simd_info<_::simd_isa::arm_, V>;

  template<_::simd_version V = _::simd_version::undefined_>
  using sve_simd_info               = _::simd_info<_::simd_isa::arm_sve_, V>;

  constexpr inline auto arm_simd_   = arm_simd_info<> {};
  constexpr inline auto neon_       = arm_simd_info<_::simd_version::neon_> {};
  constexpr inline auto asimd_      = arm_simd_info<_::simd_version::asimd_> {};
  constexpr inline auto sve_simd_   = sve_simd_info<> {};
  constexpr inline auto sve_        = sve_simd_info<_::simd_version::sve_> {};
  constexpr inline auto fixed_sve_  = sve_simd_info<_::simd_version::fixed_sve_> {};
  constexpr inline auto sve2_       = sve_simd_info<_::simd_version::sve2_> {};
  constexpr inline auto fixed_sve2_ = sve_simd_info<_::simd_version::fixed_sve2_> {};

  template<_::simd_version V = _::simd_version::undefined_>
  using riscv_simd_info             = _::simd_info<_::simd_isa::riscv_, V>;
  constexpr inline auto riscv_simd_ = riscv_simd_info<> {};
  constexpr inline auto rvv_        = riscv_simd_info<_::simd_version::rvv_> {};
  constexpr inline auto fixed_rvv_  = riscv_simd_info<_::simd_version::fixed_rvv_> {};
}
