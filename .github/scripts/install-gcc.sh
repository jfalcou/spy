#!/usr/bin/env bash
##======================================================================================================================
##  SPY - C++ Information Broker
##  Copyright : SPY Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
## Sourced before each command of the rows of arm.yml: the compilers images are amd64 only, and the runner has no
## g++ 16. The rows run at once in one job, so the install takes a lock and happens once.
command -v g++-16 > /dev/null ||
  flock /tmp/spy-install-gcc.lock bash -c 'command -v g++-16 > /dev/null ||
    { sudo apt-get update && sudo apt-get install -y --no-install-recommends g++-16; }'
