/*
 * Functions of msports.dll for <msports.h> that the XP DDK declares and mingw-w64 does not.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh includes this
 * file at the end of <ddk/msports.h>. docs/completeness.md tells which functions
 * the Win32 SDKs and DDKs declare and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_MSPORTS_EXT_H
#define _RETRO_MSPORTS_EXT_H

#ifdef __cplusplus
extern "C" {
#endif
struct _SP_DEVINFO_DATA;
/* Shows the Advanced Settings dialog box of a serial port. */
LONG WINAPI SerialDisplayAdvancedSettings(HWND ParentHwnd, PVOID DeviceInfoSet, struct _SP_DEVINFO_DATA *DeviceInfoData);

#ifdef __cplusplus
}
#endif

#endif
