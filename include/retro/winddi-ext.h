/*
 * Functions of win32k.sys for <winddi.h> that the XP DDK declares and mingw-w64 does not.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh includes this
 * file at the end of <winddi.h>. docs/completeness.md tells which functions
 * the Win32 SDKs and DDKs declare and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_WINDDI_EXT_H
#define _RETRO_WINDDI_EXT_H

#ifdef __cplusplus
extern "C" {
#endif
/* Stops the system with a bug check code and four parameters. */
VOID APIENTRY EngBugCheckEx(ULONG BugCheckCode, ULONG_PTR P1, ULONG_PTR P2, ULONG_PTR P3, ULONG_PTR P4);
/* Sends a DirectDraw IOCTL to the DirectX graphics kernel. */
DWORD APIENTRY EngDxIoctl(ULONG ulIoctl, PVOID pBuffer, ULONG ulBufferSize);
/* Gets the EMF data of the current page, for a printer driver. */
BOOL APIENTRY EngQueryEMFInfo(HDEV hdev, EMFINFO *pEMFInfo);

#ifdef __cplusplus
}
#endif

#endif
