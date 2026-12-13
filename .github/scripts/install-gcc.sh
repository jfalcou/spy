#!/usr/bin/env bash
##======================================================================================================================
##  SPY - C++ Informations Broker
##  Copyright : SPY Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
## Sourced by the rows of arm.yml: the compilers images are amd64 only, and the runner has no g++ 16.
sudo apt-get update
sudo apt-get install -y --no-install-recommends g++-16
