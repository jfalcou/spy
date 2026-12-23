##======================================================================================================================
##  SPDX-FileCopyrightText: SPY Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
set(CMAKE_C_COMPILER amdclang)
set(CMAKE_CXX_COMPILER amdclang++)
string(JOIN " " CMAKE_CXX_COMPILE_OBJECT
       "<CMAKE_CXX_COMPILER> <DEFINES> <INCLUDES> <FLAGS> -x hip --offload-arch=gfx90a"
       "-nogpuinc -nogpulib '-D__device__=__attribute__((device))' -o <OBJECT> -c <SOURCE>")
