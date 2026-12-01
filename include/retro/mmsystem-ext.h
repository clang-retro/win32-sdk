/*
 * Functions of winmm.dll for <mmsystem.h> that the NT 3.51 and 4.0 SDKs declare.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh includes this
 * file at the end of <mmsystem.h>. docs/completeness.md tells which functions
 * the Win32 SDKs declare and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_MMSYSTEM_EXT_H
#define _RETRO_MMSYSTEM_EXT_H

#ifdef __cplusplus
extern "C" {
#endif

/* Returns the version of the multimedia system (Windows 3.x programs). */
WINMMAPI UINT WINAPI mmsystemGetVersion(void);

#ifdef __cplusplus
}
#endif

#endif
