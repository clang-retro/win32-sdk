/*
 * Functions of videoprt.sys for <video.h> that the XP DDK declares and mingw-w64 does not.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh includes this
 * file at the end of <ddk/video.h>. docs/completeness.md tells which functions
 * the Win32 SDKs and DDKs declare and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_VIDEO_EXT_H
#define _RETRO_VIDEO_EXT_H

#ifdef __cplusplus
extern "C" {
#endif
/* Unlocks a buffer that VideoPortLockBuffer locked. */
VPAPI VOID NTAPI VideoPortUnlockBuffer(PVOID HwDeviceExtension, PVOID Mdl);

#ifdef __cplusplus
}
#endif

#endif
