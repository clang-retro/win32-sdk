/*
 * <wcstr.h>: the old name of the wide character string header of the
 * NT 3.1 and NT 3.5 C library. Use <wchar.h> in new code.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh copies this
 * file into the sysroot. docs/completeness.md tells which headers the
 * Win32 SDKs have and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _INC_WCSTR
#define _INC_WCSTR

#include <wchar.h>
#include <stdlib.h>

/* The old names of wcsstr and _wcsicmp. */
#define wcswcs wcsstr
#define _wcscmpi _wcsicmp
#ifndef __STRICT_ANSI__
#define wcscmpi _wcsicmp
#endif

#endif
