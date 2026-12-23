//======================================================================================================================
/*
  SPDX-FileCopyrightText: SPY Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#include <iostream>
#include <spy/spy.hpp>

int main()
{
  if constexpr(spy::libc == spy::gnu_) std::cout << "This code is compiled with the GNU libc.\n";
  else if constexpr(spy::libc == spy::zos_)
    std::cout << "This code is compiled with the z/OS libc.\n";
  else if constexpr(spy::libc == spy::vms_)
    std::cout << "This code is compiled with the VMS libc.\n";

  if constexpr(spy::gnu_) std::cout << "This code is compiled with the GNU libc.\n";
  else if constexpr(spy::zos_) std::cout << "This code is compiled with the z/OS libc.\n";
  else if constexpr(spy::vms_) std::cout << "This code is compiled with the VMS libc.\n";
}
//! [snippet]
