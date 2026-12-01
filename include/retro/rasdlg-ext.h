/*
 * Functions of rasdlg.dll for <rasdlg.h>: the Dial-Up Networking Monitor
 * dialog of the NT 4.0 SDK. Windows 2000 removed this dialog, so mingw-w64
 * does not declare it.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh includes this
 * file at the end of <rasdlg.h>. docs/completeness.md tells which functions
 * the Win32 SDKs declare and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_RASDLG_EXT_H
#define _RETRO_RASDLG_EXT_H

#ifdef __cplusplus
extern "C" {
#endif

/* The pages of the monitor dialog (RASMONITORDLG.dwStartPage). */
#define RASMDPAGE_Status 0
#define RASMDPAGE_Summary 1
#define RASMDPAGE_Preferences 2

/* The flags of RASMONITORDLG.dwFlags. */
#define RASMDFLAG_PositionDlg 0x00000001
#define RASMDFLAG_UpdateDefaults 0x80000000

/* The input and output of RasMonitorDlg. */
typedef struct tagRASMONITORDLG {
  DWORD dwSize;        /* sizeof(RASMONITORDLG) */
  HWND hwndOwner;      /* the owner window, or NULL */
  DWORD dwFlags;       /* RASMDFLAG_* */
  DWORD dwStartPage;   /* RASMDPAGE_* */
  LONG xDlg;           /* the position, with RASMDFLAG_PositionDlg */
  LONG yDlg;
  DWORD dwError;       /* out: the error code */
  DWORD reserved;
  DWORD reserved2;
} RASMONITORDLG, *LPRASMONITORDLG;

/* Shows the Dial-Up Networking Monitor for a device (NULL: all devices). */
WINBOOL APIENTRY RasMonitorDlgA(LPSTR lpszDeviceName, LPRASMONITORDLG lpInfo);
WINBOOL APIENTRY RasMonitorDlgW(LPWSTR lpszDeviceName, LPRASMONITORDLG lpInfo);
#ifdef UNICODE
#define RasMonitorDlg RasMonitorDlgW
#else
#define RasMonitorDlg RasMonitorDlgA
#endif

#ifdef __cplusplus
}
#endif

#endif
