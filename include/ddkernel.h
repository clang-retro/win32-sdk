/*
 * <ddkernel.h>: the DirectDraw kernel-mode interfaces. An application or
 * a user-mode driver gets the kernel-mode handle of a DirectDraw object
 * or of a surface with them, and gives the handle to a kernel-mode
 * driver that uses DxApi (see <ddkmapi.h>).
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef __DDKM_INCLUDED__
#define __DDKM_INCLUDED__

#if defined(_WIN32) && !defined(_NO_COM)
#include <objbase.h>
#elif !defined(__IUnknown_FWD_DEFINED__)
/* Use void only when no COM header declared IUnknown before. */
#define IUnknown void
#undef CO_E_NOTINITIALIZED
#define CO_E_NOTINITIALIZED 0x800401F0L
#endif

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_WIN32) && !defined(_NO_COM)
DEFINE_GUID(IID_IDirectDrawKernel, 0x8d56c120, 0x6a08, 0x11d0, 0x9b, 0x06, 0x00, 0xa0, 0xc9, 0x03, 0xa3, 0xb8);
DEFINE_GUID(IID_IDirectDrawSurfaceKernel, 0x60755da0, 0x6a40, 0x11d0, 0x9b, 0x06, 0x00, 0xa0, 0xc9, 0x03, 0xa3, 0xb8);
#endif

/* The kernel-mode capabilities of the display driver. */
typedef struct _DDKERNELCAPS {
  DWORD dwSize;
  DWORD dwCaps;    /* DDKERNELCAPS_ flags */
  DWORD dwIRQCaps; /* DDIRQ_ flags */
} DDKERNELCAPS, *LPDDKERNELCAPS;

/* The dwCaps flags of DDKERNELCAPS. */
#define DDKERNELCAPS_SKIPFIELDS             0x00000001L
#define DDKERNELCAPS_AUTOFLIP               0x00000002L
#define DDKERNELCAPS_SETSTATE               0x00000004L
#define DDKERNELCAPS_LOCK                   0x00000008L
#define DDKERNELCAPS_FLIPVIDEOPORT          0x00000010L
#define DDKERNELCAPS_FLIPOVERLAY            0x00000020L
#define DDKERNELCAPS_CAPTURE_SYSMEM         0x00000040L
#define DDKERNELCAPS_CAPTURE_NONLOCALVIDMEM 0x00000080L
#define DDKERNELCAPS_FIELDPOLARITY          0x00000100L
#define DDKERNELCAPS_CAPTURE_INVERTED       0x00000200L

/* The dwIRQCaps flags of DDKERNELCAPS: the interrupts of the driver. */
#define DDIRQ_DISPLAY_VSYNC 0x00000001L
#define DDIRQ_RESERVED1     0x00000002L
#define DDIRQ_VPORT0_VSYNC  0x00000004L
#define DDIRQ_VPORT0_LINE   0x00000008L
#define DDIRQ_VPORT1_VSYNC  0x00000010L
#define DDIRQ_VPORT1_LINE   0x00000020L
#define DDIRQ_VPORT2_VSYNC  0x00000040L
#define DDIRQ_VPORT2_LINE   0x00000080L
#define DDIRQ_VPORT3_VSYNC  0x00000100L
#define DDIRQ_VPORT3_LINE   0x00000200L
#define DDIRQ_VPORT4_VSYNC  0x00000400L
#define DDIRQ_VPORT4_LINE   0x00000800L
#define DDIRQ_VPORT5_VSYNC  0x00001000L
#define DDIRQ_VPORT5_LINE   0x00002000L
#define DDIRQ_VPORT6_VSYNC  0x00004000L
#define DDIRQ_VPORT6_LINE   0x00008000L
#define DDIRQ_VPORT7_VSYNC  0x00010000L
#define DDIRQ_VPORT7_LINE   0x00020000L
#define DDIRQ_VPORT8_VSYNC  0x00040000L
#define DDIRQ_VPORT8_LINE   0x00080000L
#define DDIRQ_VPORT9_VSYNC  0x00010000L
#define DDIRQ_VPORT9_LINE   0x00020000L

#if defined(_WIN32) && !defined(_NO_COM)

typedef struct IDirectDrawKernel *LPDIRECTDRAWKERNEL;
typedef struct IDirectDrawSurfaceKernel *LPDIRECTDRAWSURFACEKERNEL;

/* The kernel-mode handle of a DirectDraw object. */
#undef INTERFACE
#define INTERFACE IDirectDrawKernel
DECLARE_INTERFACE_(IDirectDrawKernel, IUnknown)
{
  STDMETHOD(QueryInterface)(THIS_ REFIID riid, LPVOID *ppvObj) PURE;
  STDMETHOD_(ULONG, AddRef)(THIS) PURE;
  STDMETHOD_(ULONG, Release)(THIS) PURE;
  STDMETHOD(GetCaps)(THIS_ LPDDKERNELCAPS lpCaps) PURE;
  STDMETHOD(GetKernelHandle)(THIS_ PULONG_PTR lpHandle) PURE;
  STDMETHOD(ReleaseKernelHandle)(THIS) PURE;
};

/* The kernel-mode handle of a DirectDraw surface. */
#undef INTERFACE
#define INTERFACE IDirectDrawSurfaceKernel
DECLARE_INTERFACE_(IDirectDrawSurfaceKernel, IUnknown)
{
  STDMETHOD(QueryInterface)(THIS_ REFIID riid, LPVOID *ppvObj) PURE;
  STDMETHOD_(ULONG, AddRef)(THIS) PURE;
  STDMETHOD_(ULONG, Release)(THIS) PURE;
  STDMETHOD(GetKernelHandle)(THIS_ PULONG_PTR lpHandle) PURE;
  STDMETHOD(ReleaseKernelHandle)(THIS) PURE;
};
#undef INTERFACE

#if !defined(__cplusplus) || defined(CINTERFACE)
#define IDirectDrawKernel_GetCaps(p, a) (p)->lpVtbl->GetCaps(p, a)
#define IDirectDrawKernel_GetKernelHandle(p, a) \
  (p)->lpVtbl->GetKernelHandle(p, a)
#define IDirectDrawKernel_ReleaseKernelHandle(p) \
  (p)->lpVtbl->ReleaseKernelHandle(p)
#define IDirectDrawSurfaceKernel_GetKernelHandle(p, a) \
  (p)->lpVtbl->GetKernelHandle(p, a)
#define IDirectDrawSurfaceKernel_ReleaseKernelHandle(p) \
  (p)->lpVtbl->ReleaseKernelHandle(p)
#endif

#endif /* _WIN32 && !_NO_COM */

#ifdef __cplusplus
}
#endif

#endif /* __DDKM_INCLUDED__ */
