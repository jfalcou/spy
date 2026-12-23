//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <sstream>
#include <string>

namespace spy_test
{
  //! The text that operator<< writes for a value.
  template<typename T> std::string text(T const& value)
  {
    std::ostringstream os;
    os << value;
    return os.str();
  }
}
