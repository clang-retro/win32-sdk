/*
 * <stiusd.h>: the interfaces of a still image user-mode driver (USD):
 * IStiUSD, which the driver implements, and IStiDeviceControl, which the
 * still image service gives to the driver to reach the device. WIA
 * minidrivers implement IStiUSD too.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _STIUSD_
#define _STIUSD_

#include <objbase.h>
#include <sti.h>

#ifdef __cplusplus
extern "C" {
#endif

DEFINE_GUID(IID_IStiUSD, 0x0C9BB460, 0x51AC, 0x11D0,
            0x90, 0xEA, 0x00, 0xAA, 0x00, 0x60, 0xF8, 0x6C);
DEFINE_GUID(IID_IStiDeviceControl, 0x128A9860, 0x52DC, 0x11D0,
            0x9E, 0xDF, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00);

/* The capabilities of a USD (IStiUSD::GetCapabilities). */
typedef struct _STI_USD_CAPS {
  DWORD dwVersion;
  DWORD dwGenericCaps;
} STI_USD_CAPS, *PSTI_USD_CAPS;

/* dwGenericCaps: the device signals events itself (SetNotificationHandle),
 * and the service opens the device for the driver. */
#define STI_USD_GENCAP_NATIVE_PUSHSUPPORT STI_GENCAP_NOTIFICATIONS
#define STI_USD_GENCAP_OPEN_DEVICE_FOR_ME 0x00000002

/* dwMode of IStiDeviceControl::Initialize: the service opened the device
 * only to monitor events. */
#define STI_DEVICE_CREATE_FOR_MONITOR 0x01000000

typedef DWORD USD_CONTROL_CODE;

typedef interface IStiDeviceControl IStiDeviceControl;
typedef IStiDeviceControl *PSTIDEVICECONTROL;
typedef interface IStiUSD IStiUSD;
typedef IStiUSD *PSTIUSD;

/* The service's access to the device, for the driver. */
#undef INTERFACE
#define INTERFACE IStiDeviceControl
DECLARE_INTERFACE_(IStiDeviceControl, IUnknown)
{
  STDMETHOD(QueryInterface)(THIS_ REFIID riid, LPVOID *ppvObj) PURE;
  STDMETHOD_(ULONG, AddRef)(THIS) PURE;
  STDMETHOD_(ULONG, Release)(THIS) PURE;
  STDMETHOD(Initialize)(THIS_ DWORD dwDeviceType, DWORD dwMode,
      LPCWSTR pwszPortName, DWORD dwFlags) PURE;
  STDMETHOD(RawReadData)(THIS_ LPVOID lpBuffer, LPDWORD lpdwNumberOfBytes,
      LPOVERLAPPED lpOverlapped) PURE;
  STDMETHOD(RawWriteData)(THIS_ LPVOID lpBuffer, DWORD nNumberOfBytes,
      LPOVERLAPPED lpOverlapped) PURE;
  STDMETHOD(RawReadCommand)(THIS_ LPVOID lpBuffer,
      LPDWORD lpdwNumberOfBytes, LPOVERLAPPED lpOverlapped) PURE;
  STDMETHOD(RawWriteCommand)(THIS_ LPVOID lpBuffer, DWORD nNumberOfBytes,
      LPOVERLAPPED lpOverlapped) PURE;
  STDMETHOD(RawDeviceControl)(THIS_ USD_CONTROL_CODE EscapeFunction,
      LPVOID lpInData, DWORD cbInDataSize, LPVOID pOutData,
      DWORD dwOutDataSize, LPDWORD pdwActualData) PURE;
  STDMETHOD(GetLastError)(THIS_ LPDWORD lpdwLastError) PURE;
  STDMETHOD(GetMyDevicePortName)(THIS_ LPWSTR lpszDevicePath,
      DWORD cwDevicePathSize) PURE;
  STDMETHOD(GetMyDeviceHandle)(THIS_ LPHANDLE lph) PURE;
  STDMETHOD(GetMyDeviceOpenMode)(THIS_ LPDWORD pdwOpenMode) PURE;
  STDMETHOD(WriteToErrorLog)(THIS_ DWORD dwMessageType, LPCWSTR pszMessage,
      DWORD dwErrorCode) PURE;
};
#undef INTERFACE

/* The user-mode driver. The still image service calls these methods. */
#define INTERFACE IStiUSD
DECLARE_INTERFACE_(IStiUSD, IUnknown)
{
  STDMETHOD(QueryInterface)(THIS_ REFIID riid, LPVOID *ppvObj) PURE;
  STDMETHOD_(ULONG, AddRef)(THIS) PURE;
  STDMETHOD_(ULONG, Release)(THIS) PURE;
  STDMETHOD(Initialize)(THIS_ PSTIDEVICECONTROL pHelDcb,
      DWORD dwStiVersion, HKEY hParametersKey) PURE;
  STDMETHOD(GetCapabilities)(THIS_ PSTI_USD_CAPS pDevCaps) PURE;
  STDMETHOD(GetStatus)(THIS_ PSTI_DEVICE_STATUS pDevStatus) PURE;
  STDMETHOD(DeviceReset)(THIS) PURE;
  STDMETHOD(Diagnostic)(THIS_ LPSTI_DIAG pBuffer) PURE;
  STDMETHOD(Escape)(THIS_ STI_RAW_CONTROL_CODE EscapeFunction,
      LPVOID lpInData, DWORD cbInDataSize, LPVOID pOutData,
      DWORD dwOutDataSize, LPDWORD pdwActualData) PURE;
  STDMETHOD(GetLastError)(THIS_ LPDWORD pdwLastDeviceError) PURE;
  STDMETHOD(LockDevice)(THIS) PURE;
  STDMETHOD(UnLockDevice)(THIS) PURE;
  STDMETHOD(RawReadData)(THIS_ LPVOID lpBuffer, LPDWORD lpdwNumberOfBytes,
      LPOVERLAPPED lpOverlapped) PURE;
  STDMETHOD(RawWriteData)(THIS_ LPVOID lpBuffer, DWORD nNumberOfBytes,
      LPOVERLAPPED lpOverlapped) PURE;
  STDMETHOD(RawReadCommand)(THIS_ LPVOID lpBuffer,
      LPDWORD lpdwNumberOfBytes, LPOVERLAPPED lpOverlapped) PURE;
  STDMETHOD(RawWriteCommand)(THIS_ LPVOID lpBuffer, DWORD nNumberOfBytes,
      LPOVERLAPPED lpOverlapped) PURE;
  STDMETHOD(SetNotificationHandle)(THIS_ HANDLE hEvent) PURE;
  STDMETHOD(GetNotificationData)(THIS_ LPSTINOTIFY lpNotify) PURE;
  STDMETHOD(GetLastErrorInfo)(THIS_ STI_ERROR_INFO *pLastErrorInfo) PURE;
};
#undef INTERFACE

#ifdef __cplusplus
}
#endif

#endif /* _STIUSD_ */
