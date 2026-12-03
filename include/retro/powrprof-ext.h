/*
 * Functions of powrprof.dll for <powrprof.h> that the XP SDK declares and mingw-w64 does not.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh includes this
 * file at the end of <powrprof.h>. docs/completeness.md tells which functions
 * the Win32 SDKs and DDKs declare and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_POWRPROF_EXT_H
#define _RETRO_POWRPROF_EXT_H

#ifdef __cplusplus
extern "C" {
#endif
/* Sets the active power scheme again (an entry point for rundll32). */
void WINAPI LoadCurrentPwrScheme(HWND hwnd, HINSTANCE hAppInstance, LPSTR lpszCmdLine, int nCmdShow);
/* Merges the power settings of Windows 98 into a power scheme (an entry point for rundll32). */
void WINAPI MergeLegacyPwrScheme(HWND hwnd, HINSTANCE hAppInstance, LPSTR lpszCmdLine, int nCmdShow);

#ifdef __cplusplus
}
#endif

#endif
