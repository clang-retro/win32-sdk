/*
 * Functions of mpr.dll for <winnetwk.h> that the NT 3.51 and 4.0 SDKs declare.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh includes this
 * file at the end of <winnetwk.h>. docs/completeness.md tells which functions
 * the Win32 SDKs declare and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_WINNETWK_EXT_H
#define _RETRO_WINNETWK_EXT_H

#ifdef __cplusplus
extern "C" {
#endif

/* Sets a property of a network connection. */
DWORD APIENTRY WNetSetConnectionA(LPCSTR lpName, DWORD dwProperties, LPVOID pvValues);
DWORD APIENTRY WNetSetConnectionW(LPCWSTR lpName, DWORD dwProperties, LPVOID pvValues);
#ifndef WNetSetConnection
#define WNetSetConnection __MINGW_NAME_AW(WNetSetConnection)
#endif

#ifdef __cplusplus
}
#endif

#endif
