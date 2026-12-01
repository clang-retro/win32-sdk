/*
 * <iomanip.h>: the old name of <iomanip>, with its names in the global namespace.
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
#ifndef _RETRO_IOMANIP_H
#define _RETRO_IOMANIP_H

#ifndef __cplusplus
#error <iomanip.h> is a C++ header
#endif

#include <iomanip>
#include <iostream.h>

using std::resetiosflags;
using std::setiosflags;
using std::setbase;
using std::setfill;
using std::setprecision;
using std::setw;

#endif
