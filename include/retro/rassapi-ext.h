/*
 * Functions of rassapi.dll for <rassapi.h>: the RAS administration
 * functions of the NT 3.51 and NT 4.0 SDKs that mingw-w64 does not declare.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh includes this
 * file at the end of <rassapi.h>. docs/completeness.md tells which functions
 * the Win32 SDKs declare and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_RASSAPI_EXT_H
#define _RETRO_RASSAPI_EXT_H

#ifdef __cplusplus
extern "C" {
#endif

/* Gets the text of a RAS administration error code. */
DWORD WINAPI RasAdminGetErrorString(UINT ResourceId, WCHAR *lpszString,
                                    DWORD InBufSize);
/* Reads the RAS fields of a user parameters string into a RAS_USER_0. */
DWORD WINAPI RasAdminGetUserParms(WCHAR *lpszParms, PRAS_USER_0 pRasUser0);
/* Writes the RAS fields of a RAS_USER_0 into a user parameters string. */
DWORD WINAPI RasAdminSetUserParms(WCHAR *lpszParms, DWORD cchNewParms,
                                  PRAS_USER_0 pRasUser0);

#ifdef __cplusplus
}
#endif

#endif
