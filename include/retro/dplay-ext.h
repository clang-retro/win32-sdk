/*
 * Functions of dplay.dll for <dplay.h>: the DirectPlayEnumerate function of
 * DirectX 1 and 2. Later versions of DirectX have DirectPlayEnumerateA and
 * DirectPlayEnumerateW, so mingw-w64 does not declare it. dplay.dll of all
 * versions exports it.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh includes this
 * file at the end of <dplay.h>. docs/completeness.md tells which functions
 * the Win32 SDKs declare and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_DPLAY_EXT_H
#define _RETRO_DPLAY_EXT_H

#ifdef __cplusplus
extern "C" {
#endif

/* The callback type of DirectPlayEnumerate. It gets the ANSI name of each
 * DirectPlay service provider. */
#ifndef LPDPENUMDPCALLBACK
typedef LPDPENUMDPCALLBACKA LPDPENUMDPCALLBACK;
#endif

/* Calls lpEnumCallback one time for each DirectPlay service provider. */
extern HRESULT WINAPI DirectPlayEnumerate(LPDPENUMDPCALLBACK lpEnumCallback,
                                          LPVOID lpContext);

#ifdef __cplusplus
}
#endif

#endif
