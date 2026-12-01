/*
 * <plan32.h>: a helper macro of the Windows 95 part of the NT 3.51 SDK.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh copies this
 * file into the sysroot. docs/completeness.md tells which headers the
 * Win32 SDKs have and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_PLAN32_H
#define _RETRO_PLAN32_H

/* Copies a value into an array element (an assignment on Win32). */
#define COPYTOARRAY(pDest, pSource) pDest = pSource

#endif
