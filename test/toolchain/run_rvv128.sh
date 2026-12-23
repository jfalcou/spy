#!/bin/sh
##======================================================================================================================
##  SPDX-FileCopyrightText: SPY Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
## Runs a test built with the rvv128 preset.
exec qemu-riscv64 --cpu rva23u64,zfh=false,zfhmin=false,zvfh=false,zvfhmin=false,vlen=128 "$@"
