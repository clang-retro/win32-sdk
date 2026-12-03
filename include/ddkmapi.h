/*
 * <ddkmapi.h>: DxApi, the kernel-mode DirectDraw interface of DXAPI.SYS.
 * A kernel-mode video capture driver uses it to get the surfaces and the
 * video ports of DirectDraw, to flip them and to get their interrupts.
 * Get the handles from user mode with <ddkernel.h>.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef __DDKMAPI_INCLUDED__
#define __DDKMAPI_INCLUDED__

#ifdef __cplusplus
extern "C" {
#endif

/* User mode code does not have the kernel types. Kernel mode code does
 * not have the Win32 types. */
#if !defined(_NTDDK_) && !defined(_WDMDDK_) && !defined(_NTOSP_)
typedef PVOID PMDL_DXAPI_;
typedef PVOID PKEVENT_DXAPI_;
#else
#ifdef __cplusplus
}
#endif
#include <windef.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef PMDL PMDL_DXAPI_;
typedef PKEVENT PKEVENT_DXAPI_;
#endif

/* Calls a function of DxApi. dwFunctionNum is a DD_DXAPI_ value. Returns
 * the number of bytes written to lpvOutBuffer. The ddRVal of the output
 * structure gives the result of the function. */
DWORD PASCAL DxApi(DWORD dwFunctionNum, LPVOID lpvInBuffer,
                   DWORD cbInBuffer, LPVOID lpvOutBuffer,
                   DWORD cbOutBuffer);

/* A pointer to DxApi. */
typedef DWORD (PASCAL *LPDXAPI)(DWORD dwFunctionNum, LPVOID lpvInBuffer,
                                DWORD cbInBuffer, LPVOID lpvOutBuffer,
                                DWORD cbOutBuffer);

/* The version of DxApi. */
#define DXAPI_MAJORVERSION 1
#define DXAPI_MINORVERSION 0

/* The function numbers of DxApi. */
#define DD_FIRST_DXAPI                          0x500
#define DD_DXAPI_GETVERSIONNUMBER               (DD_FIRST_DXAPI)
#define DD_DXAPI_CLOSEHANDLE                    (DD_FIRST_DXAPI+1)
#define DD_DXAPI_OPENDIRECTDRAW                 (DD_FIRST_DXAPI+2)
#define DD_DXAPI_OPENSURFACE                    (DD_FIRST_DXAPI+3)
#define DD_DXAPI_OPENVIDEOPORT                  (DD_FIRST_DXAPI+4)
#define DD_DXAPI_GETKERNELCAPS                  (DD_FIRST_DXAPI+5)
#define DD_DXAPI_GET_VP_FIELD_NUMBER            (DD_FIRST_DXAPI+6)
#define DD_DXAPI_SET_VP_FIELD_NUMBER            (DD_FIRST_DXAPI+7)
#define DD_DXAPI_SET_VP_SKIP_FIELD              (DD_FIRST_DXAPI+8)
#define DD_DXAPI_GET_SURFACE_STATE              (DD_FIRST_DXAPI+9)
#define DD_DXAPI_SET_SURFACE_STATE              (DD_FIRST_DXAPI+10)
#define DD_DXAPI_LOCK                           (DD_FIRST_DXAPI+11)
#define DD_DXAPI_FLIP_OVERLAY                   (DD_FIRST_DXAPI+12)
#define DD_DXAPI_FLIP_VP                        (DD_FIRST_DXAPI+13)
#define DD_DXAPI_GET_CURRENT_VP_AUTOFLIP_SURFACE (DD_FIRST_DXAPI+14)
#define DD_DXAPI_GET_LAST_VP_AUTOFLIP_SURFACE   (DD_FIRST_DXAPI+15)
#define DD_DXAPI_REGISTER_CALLBACK              (DD_FIRST_DXAPI+16)
#define DD_DXAPI_UNREGISTER_CALLBACK            (DD_FIRST_DXAPI+17)
#define DD_DXAPI_GET_POLARITY                   (DD_FIRST_DXAPI+18)
#define DD_DXAPI_OPENVPCAPTUREDEVICE            (DD_FIRST_DXAPI+19)
#define DD_DXAPI_ADDVPCAPTUREBUFFER             (DD_FIRST_DXAPI+20)
#define DD_DXAPI_FLUSHVPCAPTUREBUFFERS          (DD_FIRST_DXAPI+21)

/* DxApi calls this routine for an event or when an object closes. */
typedef ULONG (FAR PASCAL *LPDD_NOTIFYCALLBACK)(DWORD dwFlags,
                                                PVOID pContext,
                                                DWORD dwParam1,
                                                DWORD dwParam2);

/* The output of DD_DXAPI_GETVERSIONNUMBER. */
typedef struct _DDGETVERSIONNUMBER {
  DWORD ddRVal;
  DWORD dwMajorVersion;
  DWORD dwMinorVersion;
} DDGETVERSIONNUMBER, FAR *LPDDGETVERSIONNUMBER;

/* The input of DD_DXAPI_CLOSEHANDLE. */
typedef struct _DDCLOSEHANDLE {
  HANDLE hHandle;
} DDCLOSEHANDLE, FAR *LPDDCLOSEHANDLE;

/* DD_DXAPI_OPENDIRECTDRAW. */
typedef struct _DDOPENDIRECTDRAWIN {
  ULONG_PTR dwDirectDrawHandle;
  LPDD_NOTIFYCALLBACK pfnDirectDrawClose;
  PVOID pContext;
} DDOPENDIRECTDRAWIN, FAR *LPDDOPENDIRECTDRAWIN;

typedef struct _DDOPENDIRECTDRAWOUT {
  DWORD ddRVal;
  HANDLE hDirectDraw;
} DDOPENDIRECTDRAWOUT, FAR *LPDDOPENDIRECTDRAWOUT;

/* DD_DXAPI_OPENSURFACE. */
typedef struct _DDOPENSURFACEIN {
  HANDLE hDirectDraw;
  ULONG_PTR dwSurfaceHandle;
  LPDD_NOTIFYCALLBACK pfnSurfaceClose;
  PVOID pContext;
} DDOPENSURFACEIN, FAR *LPDDOPENSURFACEIN;

typedef struct _DDOPENSURFACEOUT {
  DWORD ddRVal;
  HANDLE hSurface;
} DDOPENSURFACEOUT, FAR *LPDDOPENSURFACEOUT;

/* DD_DXAPI_OPENVIDEOPORT. */
typedef struct _DDOPENVIDEOPORTIN {
  HANDLE hDirectDraw;
  ULONG dwVideoPortHandle;
  LPDD_NOTIFYCALLBACK pfnVideoPortClose;
  PVOID pContext;
} DDOPENVIDEOPORTIN, FAR *LPDDOPENVIDEOPORTIN;

typedef struct _DDOPENVIDEOPORTOUT {
  DWORD ddRVal;
  HANDLE hVideoPort;
} DDOPENVIDEOPORTOUT, FAR *LPDDOPENVIDEOPORTOUT;

/* The output of DD_DXAPI_GETKERNELCAPS (the flags of <ddkernel.h>). */
typedef struct _DDGETKERNELCAPSOUT {
  DWORD ddRVal;
  DWORD dwCaps;
  DWORD dwIRQCaps;
} DDGETKERNELCAPSOUT, FAR *LPDDGETKERNELCAPSOUT;

/* DD_DXAPI_GET_VP_FIELD_NUMBER. */
typedef struct _DDGETFIELDNUMIN {
  HANDLE hDirectDraw;
  HANDLE hVideoPort;
} DDGETFIELDNUMIN, FAR *LPDDGETFIELDNUMIN;

typedef struct _DDGETFIELDNUMOUT {
  DWORD ddRVal;
  DWORD dwFieldNum;
} DDGETFIELDNUMOUT, FAR *LPDDGETFIELDNUMOUT;

/* The input of DD_DXAPI_SET_VP_FIELD_NUMBER. */
typedef struct _DDSETFIELDNUM {
  HANDLE hDirectDraw;
  HANDLE hVideoPort;
  DWORD dwFieldNum;
} DDSETFIELDNUM, FAR *LPDDSETFIELDNUM;

/* The input of DD_DXAPI_SET_VP_SKIP_FIELD. */
typedef struct _DDSETSKIPFIELD {
  HANDLE hDirectDraw;
  HANDLE hVideoPort;
  DWORD dwStartField;
} DDSETSKIPFIELD, FAR *LPDDSETSKIPFIELD;

/* DD_DXAPI_GET_SURFACE_STATE. */
typedef struct _DDGETSURFACESTATEIN {
  HANDLE hDirectDraw;
  HANDLE hSurface;
} DDGETSURFACESTATEIN, FAR *LPDDGETSURFACESTATEIN;

typedef struct _DDGETSURFACESTATEOUT {
  DWORD ddRVal;
  DWORD dwStateCaps;
  DWORD dwStateStatus;
} DDGETSURFACESTATEOUT, FAR *LPDDGETSURFACESTATEOUT;

/* The input of DD_DXAPI_SET_SURFACE_STATE. */
typedef struct _DDSETSURFACESTATE {
  HANDLE hDirectDraw;
  HANDLE hSurface;
  DWORD dwState;
  DWORD dwStartField;
} DDSETSURFACESTATE, FAR *LPDDSETSURFACESTATE;

/* DD_DXAPI_LOCK. */
typedef struct _DDLOCKIN {
  HANDLE hDirectDraw;
  HANDLE hSurface;
} DDLOCKIN, FAR *LPDDLOCKIN;

typedef struct _DDLOCKOUT {
  DWORD ddRVal;
  DWORD dwSurfHeight;
  DWORD dwSurfWidth;
  LONG lSurfPitch;
  PVOID lpSurface;
  DWORD SurfaceCaps;
  DWORD dwFormatFlags;
  DWORD dwFormatFourCC;
  DWORD dwFormatBitCount;
  union {
    DWORD dwRBitMask;
    DWORD dwYBitMask;
  };
  union {
    DWORD dwGBitMask;
    DWORD dwUBitMask;
  };
  union {
    DWORD dwBBitMask;
    DWORD dwVBitMask;
  };
} DDLOCKOUT, FAR *LPDDLOCKOUT;

/* The input of DD_DXAPI_FLIP_OVERLAY. */
typedef struct _DDFLIPOVERLAY {
  HANDLE hDirectDraw;
  HANDLE hCurrentSurface;
  HANDLE hTargetSurface;
  DWORD dwFlags;
} DDFLIPOVERLAY, FAR *LPDDFLIPOVERLAY;

/* The input of DD_DXAPI_FLIP_VP. */
typedef struct _DDFLIPVIDEOPORT {
  HANDLE hDirectDraw;
  HANDLE hVideoPort;
  HANDLE hCurrentSurface;
  HANDLE hTargetSurface;
  DWORD dwFlags;
} DDFLIPVIDEOPORT, FAR *LPDDFLIPVIDEOPORT;

/* DD_DXAPI_GET_CURRENT_VP_AUTOFLIP_SURFACE and
 * DD_DXAPI_GET_LAST_VP_AUTOFLIP_SURFACE. */
typedef struct _DDGETAUTOFLIPIN {
  HANDLE hDirectDraw;
  HANDLE hVideoPort;
} DDGETAUTOFLIPIN, FAR *LPDDGETAUTOFLIPIN;

typedef struct _DDGETAUTOFLIPOUT {
  DWORD ddRVal;
  HANDLE hVideoSurface;
  HANDLE hVBISurface;
  BOOL bPolarity;
} DDGETAUTOFLIPOUT, FAR *LPDDGETAUTOFLIPOUT;

/* The input of DD_DXAPI_REGISTER_CALLBACK and
 * DD_DXAPI_UNREGISTER_CALLBACK. */
typedef struct _DDREGISTERCALLBACK {
  HANDLE hDirectDraw;
  ULONG dwEvents;
  LPDD_NOTIFYCALLBACK pfnCallback;
  ULONG_PTR dwParam1;
  ULONG_PTR dwParam2;
  PVOID pContext;
} DDREGISTERCALLBACK, FAR *LPDDREGISTERCALLBACK;

/* DD_DXAPI_GET_POLARITY. */
typedef struct _DDGETPOLARITYIN {
  HANDLE hDirectDraw;
  HANDLE hVideoPort;
} DDGETPOLARITYIN, FAR *LPDDGETPOLARITYIN;

typedef struct _DDGETPOLARITYOUT {
  DWORD ddRVal;
  BOOL bPolarity;
} DDGETPOLARITYOUT, FAR *LPDDGETPOLARITYOUT;

/* DD_DXAPI_OPENVPCAPTUREDEVICE. */
typedef struct _DDOPENVPCAPTUREDEVICEIN {
  HANDLE hDirectDraw;
  HANDLE hVideoPort;
  DWORD dwStartLine;
  DWORD dwEndLine;
  DWORD dwCaptureEveryNFields;
  LPDD_NOTIFYCALLBACK pfnCaptureClose;
  PVOID pContext;
  DWORD dwFlags;
} DDOPENVPCAPTUREDEVICEIN, FAR *LPDDOPENVPCAPTUREDEVICEIN;

typedef struct _DDOPENVPCAPTUREDEVICEOUT {
  DWORD ddRVal;
  HANDLE hCapture;
} DDOPENVPCAPTUREDEVICEOUT, FAR *LPDDOPENVPCAPTUREDEVICEOUT;

/* The DxApi status of a capture buffer when it is full. */
typedef struct _DDCAPBUFFINFO {
  DWORD dwFieldNumber;
  DWORD bPolarity;
  LARGE_INTEGER liTimeStamp;
  DWORD ddRVal;
} DDCAPBUFFINFO, FAR *LPDDCAPBUFFINFO;

/* The input of DD_DXAPI_ADDVPCAPTUREBUFFER. */
typedef struct _DDADDVPCAPTUREBUFF {
  HANDLE hCapture;
  DWORD dwFlags;
  PMDL_DXAPI_ pMDL;
  PKEVENT_DXAPI_ pKEvent;
  LPDDCAPBUFFINFO lpBuffInfo;
} DDADDVPCAPTUREBUFF, FAR *LPDDADDVPCAPTUREBUFF;

/* The events of DDREGISTERCALLBACK (dwEvents). */
#define DDEVENT_DISPLAY_VSYNC 0x0001
#define DDEVENT_VP_VSYNC      0x0002
#define DDEVENT_VP_LINE       0x0004
#define DDEVENT_PRERESCHANGE  0x0008
#define DDEVENT_POSTRESCHANGE 0x0010
#define DDEVENT_PREDOSBOX     0x0020
#define DDEVENT_POSTDOSBOX    0x0040

/* The dwFlags that LPDD_NOTIFYCALLBACK gets. */
#define DDNOTIFY_DISPLAY_VSYNC   0x0001
#define DDNOTIFY_VP_VSYNC        0x0002
#define DDNOTIFY_VP_LINE         0x0004
#define DDNOTIFY_PRERESCHANGE    0x0008
#define DDNOTIFY_POSTRESCHANGE   0x0010
#define DDNOTIFY_PREDOSBOX       0x0020
#define DDNOTIFY_POSTDOSBOX      0x0040
#define DDNOTIFY_CLOSEDIRECTDRAW 0x0080
#define DDNOTIFY_CLOSESURFACE    0x0100
#define DDNOTIFY_CLOSEVIDEOPORT  0x0200
#define DDNOTIFY_CLOSECAPTURE    0x0400

/* The states of a surface (dwState and dwStateCaps). */
#define DDSTATE_BOB               0x0001
#define DDSTATE_WEAVE             0x0002
#define DDSTATE_EXPLICITLY_SET    0x0004
#define DDSTATE_SOFTWARE_AUTOFLIP 0x0008
#define DDSTATE_SKIPEVENFIELDS    0x0010

/* The dwFlags of DDOPENVPCAPTUREDEVICEIN. */
#define DDOPENCAPTURE_VIDEO 0x0001
#define DDOPENCAPTURE_VBI   0x0002

/* The dwFlags of DDADDVPCAPTUREBUFF. */
#define DDADDBUFF_SYSTEMMEMORY   0x0001
#define DDADDBUFF_NONLOCALVIDMEM 0x0002
#define DDADDBUFF_INVERT         0x0004

#ifdef __cplusplus
}
#endif

#endif /* __DDKMAPI_INCLUDED__ */
