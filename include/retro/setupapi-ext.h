/*
 * Functions of setupapi.dll for <setupapi.h> that the NT 4.0 SDK declares.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh includes this
 * file at the end of <setupapi.h>. docs/completeness.md tells which functions
 * the Win32 SDKs declare and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_SETUPAPI_EXT_H
#define _RETRO_SETUPAPI_EXT_H

#ifdef __cplusplus
extern "C" {
#endif

/* Moves a duplicate device in a device information set onto the device
   that DestinationDeviceInfoData gives. */
WINBOOL WINAPI SetupDiMoveDuplicateDevice(HDEVINFO DeviceInfoSet, PSP_DEVINFO_DATA DestinationDeviceInfoData);

#ifdef __cplusplus
}
#endif

#endif
