//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
// build error: at most 3 numbers
#include <spy/spy.hpp>

using namespace spy::literal;

int main() { return spy::compiler >= 14'2'0'1_gcc; }
