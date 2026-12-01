/*
 * <streamb.h>: the old name of <streambuf>, with its names in the global namespace.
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
#ifndef _RETRO_STREAMB_H
#define _RETRO_STREAMB_H

#ifndef __cplusplus
#error <streamb.h> is a C++ header
#endif

#include <cstdio>
#include <ios>
#include <streambuf>

using std::ios;
using std::streambuf;
using std::streamoff;
using std::streampos;

#endif
