/*
 * Functions of winspool.drv for <winddiui.h> that the XP DDK declares and mingw-w64 does not.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh includes this
 * file at the end of <winddiui.h>. docs/completeness.md tells which functions
 * the Win32 SDKs and DDKs declare and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_WINDDIUI_EXT_H
#define _RETRO_WINDDIUI_EXT_H

#ifdef __cplusplus
extern "C" {
#endif
/* The data that the spooler gives to DevQueryPrintEx. */
typedef struct _DEVQUERYPRINT_INFO {
  WORD cbSize;
  WORD Level;
  HANDLE hPrinter;
  DEVMODEW *pDevMode;
  LPWSTR pszErrorStr;
  DWORD cchErrorStr;
  DWORD cchNeeded;
} DEVQUERYPRINT_INFO, *PDEVQUERYPRINT_INFO;

/* Tells if a print job can print on a printer with its DEVMODE. */
WINBOOL WINAPI DevQueryPrintEx(PDEVQUERYPRINT_INFO pDQPInfo);

#ifdef __cplusplus
}
#endif

#endif
