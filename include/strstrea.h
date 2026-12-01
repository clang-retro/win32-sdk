/*
 * <strstrea.h>: the old name of <strstream>, with its names in the global namespace.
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
#ifndef _RETRO_STRSTREA_H
#define _RETRO_STRSTREA_H

#ifndef __cplusplus
#error <strstrea.h> is a C++ header
#endif

#include <iostream.h>
/* <strstream> is deprecated. An old program that includes <strstrea.h>
   does not need the warning. */
#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-W#warnings"
#pragma clang diagnostic ignored "-Wdeprecated"
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wcpp"
#endif
#include <strstream>
#if defined(__clang__)
#pragma clang diagnostic pop
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

using std::strstreambuf;
using std::istrstream;
using std::ostrstream;
using std::strstream;

#endif
