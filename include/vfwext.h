/*
 * <vfwext.h>: the extension interface of the Video for Windows (VfW)
 * dialogs of WDM capture devices. A vendor DLL adds property pages to the
 * VfW dialog of the device, or hides the standard pages. VFWWDM.DRV
 * calls the VFWWDMExtension function of the DLL.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _VFWEXT_H_
#define _VFWEXT_H_

#include <prsht.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The values that VFWWDMExtension returns: the standard pages to hide,
 * and VFW_OEM_ADD_PAGE when the DLL added a page. */
#define VFW_HIDE_SETTINGS_PAGE      0x00000001
#define VFW_HIDE_VIDEOSRC_PAGE      0x00000002
#define VFW_HIDE_CAMERACONTROL_PAGE 0x00000004
#define VFW_HIDE_ALL_PAGES \
  (VFW_HIDE_SETTINGS_PAGE | VFW_HIDE_VIDEOSRC_PAGE | \
   VFW_HIDE_CAMERACONTROL_PAGE)
#define VFW_OEM_ADD_PAGE 0x80000000

/* The dwFlags of LPFNEXTDEVIO: the handle to send the request to. */
#define VFW_USE_DEVICE_HANDLE 0x00000001
#define VFW_USE_STREAM_HANDLE 0x00000002
#define VFW_QUERY_DEV_CHANGED 0x00000100

/* Sends an I/O control request to the capture device (like
 * DeviceIoControl). */
typedef DWORD (CALLBACK FAR *LPFNEXTDEVIO)(LPARAM lParam, DWORD dwFlags,
                                           DWORD dwIoControlCode,
                                           LPVOID lpInBuffer,
                                           DWORD nInBufferSize,
                                           LPVOID lpOutBuffer,
                                           DWORD nOutBufferSize,
                                           LPDWORD lpBytesReturned,
                                           LPOVERLAPPED lpOverlapped);

/* The function that the vendor DLL exports as VFWWDMExtension. */
typedef DWORD (FAR PASCAL *VFWWDMExtensionProc)(
    LPVOID pfnDeviceIoControl, LPFNADDPROPSHEETPAGE pfnAddPropertyPage,
    LPARAM lParam);

/* The registry values of the device that the DLL can read. */
#define TARGET_DEVICE_FRIENDLY_NAME    "TargetDeviceFriendlyName"
#define TARGET_DEVICE_OPEN_EXCLUSIVELY "TargetDeviceOpenExclusively"

#ifdef __cplusplus
}
#endif

#endif /* _VFWEXT_H_ */
