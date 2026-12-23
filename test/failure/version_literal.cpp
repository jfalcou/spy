//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
// build error: digits separated by
#include <spy/spy.hpp>

using namespace spy::literal;

int main() { return spy::compiler >= 14.2_gcc; }
