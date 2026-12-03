/*
 * <winppi.h>: the functions of gdi32.dll that a print processor uses to
 * play the EMF spool file of a print job (GdiGetSpoolFileHandle,
 * GdiPlayPageEMF ...). Link a print processor with gdi32.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _WINPPI_
#define _WINPPI_

#include <windows.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The page types that GdiGetPageHandle returns. */
#define EMF_PP_NORMAL 0x01
#define EMF_PP_FORM   0x02
/* The optimization of GdiEndPageEMF. */
#define EMF_PP_COLOR_OPTIMIZATION 0x01

HANDLE WINAPI GdiGetSpoolFileHandle(LPWSTR pwszPrinterName,
                                    LPDEVMODEW pDevmode,
                                    LPWSTR pwszDocName);
BOOL WINAPI GdiDeleteSpoolFileHandle(HANDLE SpoolFileHandle);
DWORD WINAPI GdiGetPageCount(HANDLE SpoolFileHandle);
HDC WINAPI GdiGetDC(HANDLE SpoolFileHandle);
HANDLE WINAPI GdiGetPageHandle(HANDLE SpoolFileHandle, DWORD Page,
                               LPDWORD pdwPageType);
BOOL WINAPI GdiStartDocEMF(HANDLE SpoolFileHandle, DOCINFOW *pDocInfo);
BOOL WINAPI GdiStartPageEMF(HANDLE SpoolFileHandle);
BOOL WINAPI GdiPlayPageEMF(HANDLE SpoolFileHandle, HANDLE hemf,
                           RECT *prectDocument, RECT *prectBorder,
                           RECT *prectClip);
BOOL WINAPI GdiEndPageEMF(HANDLE SpoolFileHandle, DWORD dwOptimization);
BOOL WINAPI GdiEndDocEMF(HANDLE SpoolFileHandle);
BOOL WINAPI GdiGetDevmodeForPage(HANDLE SpoolFileHandle,
                                 DWORD dwPageNumber, PDEVMODEW *pCurrDM,
                                 PDEVMODEW *pLastDM);
BOOL WINAPI GdiResetDCEMF(HANDLE SpoolFileHandle, PDEVMODEW pCurrDM);

#ifdef __cplusplus
}
#endif

#endif /* _WINPPI_ */
