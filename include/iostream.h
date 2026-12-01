/*
 * <iostream.h>: the old name of <iostream>, with its names in the global namespace.
 *
 * The NT 3.51 SDK has the iostream classes of the Microsoft C library
 * from before the C++ standard. This file gives the same names from the
 * standard C++ library, so that old C++ programs compile. The classes are
 * the standard ones, not the old ones: their behavior can be different.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh copies this
 * file into the sysroot. docs/completeness.md tells which headers the
 * Win32 SDKs have and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_IOSTREAM_H
#define _RETRO_IOSTREAM_H

#ifndef __cplusplus
#error <iostream.h> is a C++ header
#endif

#include <iostream>
#include <streamb.h>

using std::istream;
using std::ostream;
using std::iostream;
using std::cin;
using std::cout;
using std::cerr;
using std::clog;
using std::endl;
using std::ends;
using std::flush;
using std::ws;
using std::dec;
using std::hex;
using std::oct;

#endif
