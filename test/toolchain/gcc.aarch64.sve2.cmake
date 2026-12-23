##======================================================================================================================
##  SPDX-FileCopyrightText: SPY Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR aarch64)

set(CMAKE_C_COMPILER aarch64-linux-gnu-gcc-16)
set(CMAKE_CXX_COMPILER aarch64-linux-gnu-g++-16)

if(CMAKE_HOST_SYSTEM_PROCESSOR STREQUAL "aarch64")
  set(CMAKE_CXX_FLAGS "-march=armv8-a+sve2 -msve-vector-bits=128")
else()
  set(CMAKE_CXX_FLAGS "-march=armv8-a+sve2 -msve-vector-bits=512")
  set(CMAKE_CROSSCOMPILING_CMD qemu-aarch64)
endif()
