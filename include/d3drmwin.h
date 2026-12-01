/*
 * <d3drmwin.h>: the IDirect3DRMWinDevice interface of Direct3D Retained
 * Mode, as the NT 4.0 SDK has it. A program uses it to tell a device about
 * the WM_PAINT and WM_ACTIVATE messages of its window.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh copies this
 * file into the sysroot. docs/completeness.md tells which headers the
 * Win32 SDKs have and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef __D3DRMWIN_H__
#define __D3DRMWIN_H__

#include <d3drm.h>
#include <ddraw.h>
#include <d3d.h>

DEFINE_GUID(IID_IDirect3DRMWinDevice, 0xc5016cc0, 0xd273, 0x11ce,
            0xac, 0x48, 0x00, 0x00, 0xc0, 0x38, 0x25, 0xa1);

typedef struct IDirect3DRMWinDevice IDirect3DRMWinDevice;
typedef IDirect3DRMWinDevice *LPDIRECT3DRMWINDEVICE;
typedef IDirect3DRMWinDevice **LPLPDIRECT3DRMWINDEVICE;

/* <winuser.h> can define GetClassName as a macro. */
#undef GetClassName
#undef INTERFACE
#define INTERFACE IDirect3DRMWinDevice
DECLARE_INTERFACE_(IDirect3DRMWinDevice, IDirect3DRMObject)
{
  /* IUnknown */
  STDMETHOD(QueryInterface)(THIS_ REFIID riid, void **ppvObject) PURE;
  STDMETHOD_(ULONG, AddRef)(THIS) PURE;
  STDMETHOD_(ULONG, Release)(THIS) PURE;
  /* IDirect3DRMObject */
  STDMETHOD(Clone)(THIS_ IUnknown *pUnkOuter, REFIID riid, void **ppvObject) PURE;
  STDMETHOD(AddDestroyCallback)(THIS_ D3DRMOBJECTCALLBACK cb, void *arg) PURE;
  STDMETHOD(DeleteDestroyCallback)(THIS_ D3DRMOBJECTCALLBACK cb, void *arg) PURE;
  STDMETHOD(SetAppData)(THIS_ DWORD data) PURE;
  STDMETHOD_(DWORD, GetAppData)(THIS) PURE;
  STDMETHOD(SetName)(THIS_ const char *name) PURE;
  STDMETHOD(GetName)(THIS_ DWORD *size, char *name) PURE;
  STDMETHOD(GetClassName)(THIS_ DWORD *size, char *name) PURE;
  /* IDirect3DRMWinDevice */
  /* Repaints the device for a WM_PAINT message. */
  STDMETHOD(HandlePaint)(THIS_ HDC hdc) PURE;
  /* Updates the device for a WM_ACTIVATE message. */
  STDMETHOD(HandleActivate)(THIS_ WORD wparam) PURE;
};
#undef INTERFACE

#endif
