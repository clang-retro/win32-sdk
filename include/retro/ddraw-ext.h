/*
 * Functions of ddraw.dll for <ddraw.h>: the DirectDraw thread lock. A
 * display driver uses it to serialize its calls with DirectDraw. The Win32
 * SDK for NT 4.0 and Windows 95 imports these functions, but mingw-w64 does
 * not declare them.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh includes this
 * file at the end of <ddraw.h>. docs/completeness.md tells which functions
 * the Win32 SDKs import and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_DDRAW_EXT_H
#define _RETRO_DDRAW_EXT_H

#ifdef __cplusplus
extern "C" {
#endif

/* Gets the DirectDraw lock. The calling thread waits until it gets it. */
VOID WINAPI AcquireDDThreadLock(VOID);
/* Releases the DirectDraw lock that AcquireDDThreadLock got. */
VOID WINAPI ReleaseDDThreadLock(VOID);

#ifdef __cplusplus
}
#endif

#endif
