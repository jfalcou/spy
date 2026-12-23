//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#error DO NOT INCLUDE - DOCUMENTATION PURPOSE ONLY

//! @ingroup spy_android
//!
//! Defined when the operating system is Android.
#define SPY_OS_IS_ANDROID

//! @ingroup spy_bsd
//!
//! Defined when the operating system is FreeBSD, NetBSD, OpenBSD, or DragonFly BSD.
#define SPY_OS_IS_BSD

//! @ingroup spy_cygwin
//!
//! Defined when the operating system is Cygwin.
#define SPY_OS_IS_CYGWIN

//! @ingroup spy_ios
//!
//! Defined when the operating system is iOS.
#define SPY_OS_IS_IOS

//! @ingroup spy_linux
//!
//! Defined when the operating system is Linux.
#define SPY_OS_IS_LINUX

//! @ingroup spy_macos
//!
//! Defined when the operating system is macOS.
#define SPY_OS_IS_MACOS

//! @ingroup spy_unix
//!
//! Defined when the operating system is a UNIX without a value of its own.
#define SPY_OS_IS_UNIX

//! @ingroup spy_windows
//!
//! Defined when the operating system is Windows.
#define SPY_OS_IS_WINDOWS

//! @defgroup spy_os_is_unknown SPY_OS_IS_UNKNOWN
//! @ingroup spy_operating_system_values
//! @brief Macro defined for an unknown operating system

//! @ingroup spy_os_is_unknown
//!
//! Defined when **SPY** does not detect the operating system. `spy::operating_system` is then equal
//! to no named value.
#define SPY_OS_IS_UNKNOWN

//! @ingroup spy_amd64
//!
//! Defined when the processor architecture is AMD64, also named x86-64 or Intel 64.
#define SPY_ARCH_IS_AMD64

//! @ingroup spy_arm
//!
//! Defined when the processor architecture is ARM, 32-bit or 64-bit.
#define SPY_ARCH_IS_ARM

//! @ingroup spy_ppc
//!
//! Defined when the processor architecture is PowerPC, 32-bit or 64-bit.
#define SPY_ARCH_IS_PPC

//! @ingroup spy_riscv
//!
//! Defined when the processor architecture is RISC-V, 32-bit or 64-bit.
#define SPY_ARCH_IS_RISCV

//! @ingroup spy_wasm
//!
//! Defined when the processor architecture is WebAssembly.
#define SPY_ARCH_IS_WASM

//! @ingroup spy_x86
//!
//! Defined when the processor architecture is IA-32, the 32-bit x86.
#define SPY_ARCH_IS_X86

//! @defgroup spy_arch_is_unknown SPY_ARCH_IS_UNKNOWN
//! @ingroup spy_architecture_values
//! @brief Macro defined for an unknown processor architecture

//! @ingroup spy_arch_is_unknown
//!
//! Defined when **SPY** does not detect the processor architecture. `spy::architecture` is then
//! equal to no named value.
#define SPY_ARCH_IS_UNKNOWN

//! @ingroup spy_clang
//!
//! Defined when the compiler is clang.
#define SPY_COMPILER_IS_CLANG

//! @ingroup spy_clangcl
//!
//! Defined when the compiler is Clang-CL.
#define SPY_COMPILER_IS_CLANGCL

//! @ingroup spy_dpcpp
//!
//! Defined when the compiler is Intel DPC++/ICPX.
#define SPY_COMPILER_IS_INTEL_DPCPP

//! @ingroup spy_emscripten
//!
//! Defined when the compiler is Emscripten.
#define SPY_COMPILER_IS_EMSCRIPTEN

//! @ingroup spy_gcc
//!
//! Defined when the compiler is g++.
#define SPY_COMPILER_IS_GCC

//! @ingroup spy_intel
//!
//! Defined when the compiler is Intel ICC.
#define SPY_COMPILER_IS_INTEL

//! @ingroup spy_mingw32
//!
//! Defined when the compiler is MinGW for a 32-bit target.
#define SPY_COMPILER_IS_MINGW32

//! @ingroup spy_mingw64
//!
//! Defined when the compiler is MinGW for a 64-bit target.
#define SPY_COMPILER_IS_MINGW64

//! @ingroup spy_msvc
//!
//! Defined when the compiler is MSVC.
#define SPY_COMPILER_IS_MSVC

//! @ingroup spy_nvcc
//!
//! Defined when the compiler is NVCC.
#define SPY_COMPILER_IS_NVCC

//! @ingroup spy_nvhpc
//!
//! Defined when the compiler is nvc++.
#define SPY_COMPILER_IS_NVHPC

//! @defgroup spy_compiler_is_unknown SPY_COMPILER_IS_UNKNOWN
//! @ingroup spy_compiler_values
//! @brief Macro defined for an unknown compiler

//! @ingroup spy_compiler_is_unknown
//!
//! Defined when **SPY** does not detect the compiler. `spy::compiler` is then equal to no named
//! value.
#define SPY_COMPILER_IS_UNKNOWN

//! @ingroup spy_cloudabi
//!
//! Defined when the C standard library is the CloudABI libc.
#define SPY_LIBC_IS_CLOUDABI

//! @ingroup spy_uc
//!
//! Defined when the C standard library is uClibc.
#define SPY_LIBC_IS_UCLIBC

//! @ingroup spy_vms
//!
//! Defined when the C standard library is the VMS libc.
#define SPY_LIBC_IS_VMS

//! @ingroup spy_zos
//!
//! Defined when the C standard library is the z/OS libc.
#define SPY_LIBC_IS_ZOS

//! @ingroup spy_gnu
//!
//! Defined when the C standard library is the GNU libc.
#define SPY_LIBC_IS_GNU

//! @defgroup spy_libc_is_unknown SPY_LIBC_IS_UNKNOWN
//! @ingroup spy_libc_values
//! @brief Macro defined for an unknown C standard library

//! @ingroup spy_libc_is_unknown
//!
//! Defined when **SPY** does not detect the C standard library. `spy::libc` is then equal to no
//! named value.
#define SPY_LIBC_IS_UNKNOWN

//! @ingroup spy_libcpp
//!
//! Defined when the C++ standard library is libc++.
#define SPY_STDLIB_IS_LIBCPP

//! @ingroup spy_gnucpp
//!
//! Defined when the C++ standard library is libstdc++.
#define SPY_STDLIB_IS_GLIBCXX

//! @defgroup spy_stdlib_is_unknown SPY_STDLIB_IS_UNKNOWN
//! @ingroup spy_stdlib_values
//! @brief Macro defined for an unknown C++ standard library

//! @ingroup spy_stdlib_is_unknown
//!
//! Defined when **SPY** does not detect the C++ standard library. `spy::stdlib` is then equal to no
//! named value.
#define SPY_STDLIB_IS_UNKNOWN

//! @ingroup spy_cuda
//!
//! Defined when the current translation unit is compiled as CUDA.
#define SPY_ACCELERATOR_IS_CUDA

//! @ingroup spy_hip
//!
//! Defined when the current translation unit is compiled as HIP.
#define SPY_ACCELERATOR_IS_HIP

//! @ingroup spy_sycl
//!
//! Defined when the current translation unit is compiled as SYCL.
#define SPY_ACCELERATOR_IS_SYCL

//! @ingroup spy_undefined_simd
//!
//! Defined when `spy::simd_instruction_set == spy::undefined_simd_` is `true`.
#define SPY_SIMD_IS_UNKNOWN

//! @ingroup spy_simd128
//!
//! Defined when `spy::simd_instruction_set == spy::simd128_` is `true`.
#define SPY_SIMD_IS_WASM

//! @ingroup spy_x86_simd
//!
//! Defined when `spy::simd_instruction_set` is an x86 set.
#define SPY_SIMD_IS_X86

//! @ingroup spy_sse1
//!
//! Defined when `spy::simd_instruction_set == spy::sse1_` is `true`.
#define SPY_SIMD_IS_X86_SSE

//! @ingroup spy_sse1
//!
//! Defined when `spy::simd_instruction_set >= spy::sse1_` is `true`.
#define SPY_SIMD_SUPPORTS_SSE

//! @ingroup spy_sse2
//!
//! Defined when `spy::simd_instruction_set == spy::sse2_` is `true`.
#define SPY_SIMD_IS_X86_SSE2

//! @ingroup spy_sse2
//!
//! Defined when `spy::simd_instruction_set >= spy::sse2_` is `true`.
#define SPY_SIMD_SUPPORTS_SSE2

//! @ingroup spy_sse3
//!
//! Defined when `spy::simd_instruction_set == spy::sse3_` is `true`.
#define SPY_SIMD_IS_X86_SSE3

//! @ingroup spy_sse3
//!
//! Defined when `spy::simd_instruction_set >= spy::sse3_` is `true`.
#define SPY_SIMD_SUPPORTS_SSE3

//! @ingroup spy_ssse3
//!
//! Defined when `spy::simd_instruction_set == spy::ssse3_` is `true`.
#define SPY_SIMD_IS_X86_SSSE3

//! @ingroup spy_ssse3
//!
//! Defined when `spy::simd_instruction_set >= spy::ssse3_` is `true`.
#define SPY_SIMD_SUPPORTS_SSSE3

//! @ingroup spy_sse41
//!
//! Defined when `spy::simd_instruction_set == spy::sse41_` is `true`.
#define SPY_SIMD_IS_X86_SSE4_1

//! @ingroup spy_sse41
//!
//! Defined when `spy::simd_instruction_set >= spy::sse41_` is `true`.
#define SPY_SIMD_SUPPORTS_SSE4_1

//! @ingroup spy_sse42
//!
//! Defined when `spy::simd_instruction_set == spy::sse42_` is `true`.
#define SPY_SIMD_IS_X86_SSE4_2

//! @ingroup spy_sse42
//!
//! Defined when `spy::simd_instruction_set >= spy::sse42_` is `true`.
#define SPY_SIMD_SUPPORTS_SSE4_2

//! @ingroup spy_avx
//!
//! Defined when `spy::simd_instruction_set == spy::avx_` is `true`.
#define SPY_SIMD_IS_X86_AVX

//! @ingroup spy_avx
//!
//! Defined when `spy::simd_instruction_set >= spy::avx_` is `true`.
#define SPY_SIMD_SUPPORTS_AVX

//! @ingroup spy_avx2
//!
//! Defined when `spy::simd_instruction_set == spy::avx2_` is `true`.
#define SPY_SIMD_IS_X86_AVX2

//! @ingroup spy_avx2
//!
//! Defined when `spy::simd_instruction_set >= spy::avx2_` is `true`.
#define SPY_SIMD_SUPPORTS_AVX2

//! @ingroup spy_avx512
//!
//! Defined when `spy::simd_instruction_set == spy::avx512_` is `true`.
#define SPY_SIMD_IS_X86_AVX512

//! @ingroup spy_avx512
//!
//! Defined when `spy::simd_instruction_set >= spy::avx512_` is `true`.
#define SPY_SIMD_SUPPORTS_AVX512

//! @ingroup spy_ppc_simd
//!
//! Defined when `spy::simd_instruction_set` is a PowerPC set.
#define SPY_SIMD_IS_PPC

//! @ingroup spy_vmx
//!
//! Defined when `spy::simd_instruction_set` is a VMX set of any level.
#define SPY_SIMD_IS_PPC_VMX

//! @ingroup spy_vmx
//!
//! Defined when `spy::simd_instruction_set >= spy::vmx_` is `true`.
#define SPY_SIMD_SUPPORTS_VMX

//! @ingroup spy_vmx_2_03
//!
//! Defined when `spy::simd_instruction_set == spy::vmx_2_03_` is `true`.
#define SPY_SIMD_IS_PPC_VMX_2_03

//! @ingroup spy_vmx_2_03
//!
//! Defined when `spy::simd_instruction_set >= spy::vmx_2_03_` is `true`.
#define SPY_SIMD_SUPPORTS_VMX_2_03

//! @ingroup spy_vmx_2_05
//!
//! Defined when `spy::simd_instruction_set == spy::vmx_2_05_` is `true`.
#define SPY_SIMD_IS_PPC_VMX_2_05

//! @ingroup spy_vmx_2_05
//!
//! Defined when `spy::simd_instruction_set >= spy::vmx_2_05_` is `true`.
#define SPY_SIMD_SUPPORTS_VMX_2_05

//! @ingroup spy_vmx_2_06
//!
//! Defined when `spy::simd_instruction_set == spy::vmx_2_06_` is `true`.
#define SPY_SIMD_IS_PPC_VMX_2_06

//! @ingroup spy_vmx_2_06
//!
//! Defined when `spy::simd_instruction_set >= spy::vmx_2_06_` is `true`.
#define SPY_SIMD_SUPPORTS_VMX_2_06

//! @ingroup spy_vmx_2_07
//!
//! Defined when `spy::simd_instruction_set == spy::vmx_2_07_` is `true`.
#define SPY_SIMD_IS_PPC_VMX_2_07

//! @ingroup spy_vmx_2_07
//!
//! Defined when `spy::simd_instruction_set >= spy::vmx_2_07_` is `true`.
#define SPY_SIMD_SUPPORTS_VMX_2_07

//! @ingroup spy_vmx_3_00
//!
//! Defined when `spy::simd_instruction_set == spy::vmx_3_00_` is `true`.
#define SPY_SIMD_IS_PPC_VMX_3_00

//! @ingroup spy_vmx_3_00
//!
//! Defined when `spy::simd_instruction_set >= spy::vmx_3_00_` is `true`.
#define SPY_SIMD_SUPPORTS_VMX_3_00

//! @ingroup spy_vmx_3_01
//!
//! Defined when `spy::simd_instruction_set == spy::vmx_3_01_` is `true`.
#define SPY_SIMD_IS_PPC_VMX_3_01

//! @ingroup spy_vmx_3_01
//!
//! Defined when `spy::simd_instruction_set >= spy::vmx_3_01_` is `true`.
#define SPY_SIMD_SUPPORTS_VMX_3_01

//! @ingroup spy_vsx
//!
//! Defined when `spy::simd_instruction_set` is a VSX set of any level.
#define SPY_SIMD_IS_PPC_VSX

//! @ingroup spy_vsx
//!
//! Defined when `spy::simd_instruction_set >= spy::vsx_` is `true`.
#define SPY_SIMD_SUPPORTS_VSX

//! @ingroup spy_vsx_2_06
//!
//! Defined when `spy::simd_instruction_set == spy::vsx_2_06_` is `true`.
#define SPY_SIMD_IS_PPC_VSX_2_06

//! @ingroup spy_vsx_2_06
//!
//! Defined when `spy::simd_instruction_set >= spy::vsx_2_06_` is `true`.
#define SPY_SIMD_SUPPORTS_VSX_2_06

//! @ingroup spy_vsx_2_07
//!
//! Defined when `spy::simd_instruction_set == spy::vsx_2_07_` is `true`.
#define SPY_SIMD_IS_PPC_VSX_2_07

//! @ingroup spy_vsx_2_07
//!
//! Defined when `spy::simd_instruction_set >= spy::vsx_2_07_` is `true`.
#define SPY_SIMD_SUPPORTS_VSX_2_07

//! @ingroup spy_vsx_3_00
//!
//! Defined when `spy::simd_instruction_set == spy::vsx_3_00_` is `true`.
#define SPY_SIMD_IS_PPC_VSX_3_00

//! @ingroup spy_vsx_3_00
//!
//! Defined when `spy::simd_instruction_set >= spy::vsx_3_00_` is `true`.
#define SPY_SIMD_SUPPORTS_VSX_3_00

//! @ingroup spy_vsx_3_01
//!
//! Defined when `spy::simd_instruction_set == spy::vsx_3_01_` is `true`.
#define SPY_SIMD_IS_PPC_VSX_3_01

//! @ingroup spy_vsx_3_01
//!
//! Defined when `spy::simd_instruction_set >= spy::vsx_3_01_` is `true`.
#define SPY_SIMD_SUPPORTS_VSX_3_01

//! @ingroup spy_arm_simd
//!
//! Defined when `spy::simd_instruction_set` is `spy::neon_` or `spy::asimd_`.
#define SPY_SIMD_IS_ARM

//! @ingroup spy_neon
//!
//! Defined when `spy::simd_instruction_set == spy::neon_` is `true`.
#define SPY_SIMD_IS_ARM_NEON

//! @ingroup spy_neon
//!
//! Defined when `spy::simd_instruction_set >= spy::neon_` is `true`.
#define SPY_SIMD_SUPPORTS_NEON

//! @ingroup spy_asimd
//!
//! Defined when `spy::simd_instruction_set == spy::asimd_` is `true`.
#define SPY_SIMD_IS_ARM_ASIMD

//! @ingroup spy_asimd
//!
//! Defined when `spy::simd_instruction_set >= spy::asimd_` is `true`.
#define SPY_SIMD_SUPPORTS_ASIMD

//! @ingroup spy_sve_simd
//!
//! Defined when `spy::simd_instruction_set` is `spy::sve_` or `spy::fixed_sve_`.
#define SPY_SIMD_IS_ARM_SVE

//! @ingroup spy_sve_simd
//!
//! Defined when `spy::simd_instruction_set` is `spy::sve2_` or `spy::fixed_sve2_`.
#define SPY_SIMD_IS_ARM_SVE2

//! @ingroup spy_sve
//!
//! Defined when `spy::simd_instruction_set == spy::sve_` is `true`.
#define SPY_SIMD_IS_ARM_FLEXIBLE_SVE

//! @ingroup spy_sve
//!
//! Defined when `spy::simd_instruction_set >= spy::sve_` is `true`.
#define SPY_SIMD_SUPPORTS_SVE

//! @ingroup spy_fixed_sve
//!
//! Defined when `spy::simd_instruction_set == spy::fixed_sve_` is `true`.
#define SPY_SIMD_IS_ARM_FIXED_SVE

//! @ingroup spy_sve2
//!
//! Defined when `spy::simd_instruction_set == spy::sve2_` is `true`.
#define SPY_SIMD_IS_ARM_FLEXIBLE_SVE2

//! @ingroup spy_sve2
//!
//! Defined when `spy::simd_instruction_set >= spy::sve2_` is `true`.
#define SPY_SIMD_SUPPORTS_SVE2

//! @ingroup spy_fixed_sve2
//!
//! Defined when `spy::simd_instruction_set == spy::fixed_sve2_` is `true`.
#define SPY_SIMD_IS_ARM_FIXED_SVE2

//! @ingroup spy_riscv_simd
//!
//! Defined when `spy::simd_instruction_set` is a RISC-V set.
#define SPY_SIMD_IS_RISCV_RVV

//! @ingroup spy_rvv
//!
//! Defined when `spy::simd_instruction_set == spy::rvv_` is `true`.
#define SPY_SIMD_IS_RISCV_FLEXIBLE_RVV

//! @ingroup spy_rvv
//!
//! Defined when `spy::simd_instruction_set >= spy::rvv_` is `true`.
#define SPY_SIMD_SUPPORTS_RVV

//! @ingroup spy_fixed_rvv
//!
//! Defined when `spy::simd_instruction_set == spy::fixed_rvv_` is `true`.
#define SPY_SIMD_IS_RISCV_FIXED_RVV

//! @ingroup spy_supports_posix
//!
//! Defined when `spy::supports::posix_` is `true`.
#define SPY_SUPPORTS_POSIX

//! @ingroup spy_supports_sycl
//!
//! Defined when `spy::supports::sycl` is `true`.
#define SPY_ACCELERATOR_SUPPORTS_SYCL

//! @ingroup spy_supports_cuda
//!
//! Defined when `spy::supports::cuda` is `true`.
#define SPY_ACCELERATOR_SUPPORTS_CUDA

//! @ingroup spy_supports_hip
//!
//! Defined when `spy::supports::hip` is `true`.
#define SPY_ACCELERATOR_SUPPORTS_HIP

//! @ingroup spy_supports_fp16_type
//!
//! Defined when `spy::supports::fp16::type` is `true`.
#define SPY_SUPPORTS_FP16_TYPE

//! @ingroup spy_supports_fp16_scalar_ops
//!
//! Defined when `spy::supports::fp16::scalar_ops` is `true`.
#define SPY_SUPPORTS_FP16_SCALAR_OPS

//! @ingroup spy_supports_fp16_vector_conversion
//!
//! Defined when `spy::supports::fp16::vector_conversion` is `true`.
#define SPY_SUPPORTS_FP16_VECTOR_CONVERSION

//! @ingroup spy_supports_fp16_vector_ops
//!
//! Defined when `spy::supports::fp16::vector_ops` is `true`.
#define SPY_SUPPORTS_FP16_VECTOR_OPS

//! @ingroup spy_supports_address_sanitizers_status
//!
//! Defined when `spy::supports::address_sanitizers_status` is `true`.
#define SPY_ADDRESS_SANITIZERS_ENABLED

//! @ingroup spy_supports_thread_sanitizers_status
//!
//! Defined when `spy::supports::thread_sanitizers_status` is `true`.
#define SPY_THREAD_SANITIZERS_ENABLED

//! @ingroup spy_supports_arm_bf16
//!
//! Defined when `spy::supports::arm::bf16_` is `true`.
#define SPY_SIMD_SUPPORTS_ARM_BF16

//! @ingroup spy_supports_fma
//!
//! Defined when `spy::supports::fma_` is `true`.
#define SPY_SIMD_SUPPORTS_FMA

//! @ingroup spy_supports_fma4
//!
//! Defined when `spy::supports::fma4_` is `true`.
#define SPY_SIMD_SUPPORTS_FMA4

//! @ingroup spy_supports_xop
//!
//! Defined when `spy::supports::xop_` is `true`.
#define SPY_SIMD_SUPPORTS_XOP

//! @ingroup spy_supports_f16c
//!
//! Defined when `spy::supports::f16c_` is `true`.
#define SPY_SIMD_SUPPORTS_F16C

//! @ingroup spy_supports_avxvnni
//!
//! Defined when `spy::supports::avxvnni_` is `true`.
#define SPY_SIMD_SUPPORTS_AVXVNNI

//! @ingroup spy_supports_gfni
//!
//! Defined when `spy::supports::gfni_` is `true`.
#define SPY_SIMD_SUPPORTS_GFNI

//! @ingroup spy_supports_vaes
//!
//! Defined when `spy::supports::vaes_` is `true`.
#define SPY_SIMD_SUPPORTS_VAES

//! @ingroup spy_supports_vpclmulqdq
//!
//! Defined when `spy::supports::vpclmulqdq_` is `true`.
#define SPY_SIMD_SUPPORTS_VPCLMULQDQ

//! @ingroup spy_supports_avx512_bw
//!
//! Defined when `spy::supports::avx512::bw_` is `true`.
#define SPY_SIMD_IS_X86_AVX512_BW

//! @ingroup spy_supports_avx512_cd
//!
//! Defined when `spy::supports::avx512::cd_` is `true`.
#define SPY_SIMD_IS_X86_AVX512_CD

//! @ingroup spy_supports_avx512_dq
//!
//! Defined when `spy::supports::avx512::dq_` is `true`.
#define SPY_SIMD_IS_X86_AVX512_DQ

//! @ingroup spy_supports_avx512_er
//!
//! Defined when `spy::supports::avx512::er_` is `true`.
#define SPY_SIMD_IS_X86_AVX512_ER

//! @ingroup spy_supports_avx512_ifma
//!
//! Defined when `spy::supports::avx512::ifma_` is `true`.
#define SPY_SIMD_IS_X86_AVX512_IFMA

//! @ingroup spy_supports_avx512_pf
//!
//! Defined when `spy::supports::avx512::pf_` is `true`.
#define SPY_SIMD_IS_X86_AVX512_PF

//! @ingroup spy_supports_avx512_vl
//!
//! Defined when `spy::supports::avx512::vl_` is `true`.
#define SPY_SIMD_IS_X86_AVX512_VL

//! @ingroup spy_supports_avx512_popcntdq
//!
//! Defined when `spy::supports::avx512::popcntdq_` is `true`.
#define SPY_SIMD_IS_X86_AVX512_POPCNTDQ

//! @ingroup spy_supports_avx512_4fmaps
//!
//! Defined when `spy::supports::avx512::_4fmaps_` is `true`.
#define SPY_SIMD_IS_X86_AVX512_4FMAPS

//! @ingroup spy_supports_avx512_vnniw
//!
//! Defined when `spy::supports::avx512::vnniw_` is `true`.
#define SPY_SIMD_IS_X86_AVX512_VNNIW

//! @ingroup spy_supports_avx512_vbmi
//!
//! Defined when `spy::supports::avx512::vbmi_` is `true`.
#define SPY_SIMD_IS_X86_AVX512_VBMI

//! @ingroup spy_supports_avx512_bf16
//!
//! Defined when `spy::supports::avx512::bf16_` is `true`.
#define SPY_SIMD_IS_X86_AVX512_BF16

//! @ingroup spy_supports_avx512_bitalg
//!
//! Defined when `spy::supports::avx512::bitalg_` is `true`.
#define SPY_SIMD_IS_X86_AVX512_BITALG

//! @ingroup spy_supports_avx512_vbmi2
//!
//! Defined when `spy::supports::avx512::vbmi2_` is `true`.
#define SPY_SIMD_IS_X86_AVX512_VBMI2

//! @ingroup spy_supports_avx512_vnni
//!
//! Defined when `spy::supports::avx512::vnni_` is `true`.
#define SPY_SIMD_IS_X86_AVX512_VNNI

//! @ingroup spy_supports_avx512_vp2intersect
//!
//! Defined when `spy::supports::avx512::vp2intersect_` is `true`.
#define SPY_SIMD_IS_X86_AVX512_VP2INTERSECT

//! @ingroup spy_cpp_standard
//!
//! Defined as 20, 23, or 26, and as 0 for an unknown standard.
#define SPY_CXX_VERSION
