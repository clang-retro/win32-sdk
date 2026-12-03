/*
 * <wiamindr.h>: the interfaces between the Windows Image Acquisition (WIA)
 * service and a WIA minidriver: IWiaMiniDrv (the minidriver),
 * IWiaMiniDrvCallBack (the data transfer callback of the service) and
 * IWiaDrvItem (an item of the minidriver's item tree), and the structures
 * that they use. It includes <wiamdef.h>, the WIA service functions
 * (wias*). Link a minidriver with wiaservc.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _WIAMINDR_
#define _WIAMINDR_

#include <objbase.h>
#include <wia.h>
#if !defined(__wia_xp_h__) && !defined(__wia_lh_h__)
/* wia.h includes nothing when _WIN32_WINNT is below 0x0501. WIA
 * minidrivers are for Windows XP and later. */
#include <wia_xp.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef interface IWiaMiniDrv IWiaMiniDrv;
typedef interface IWiaMiniDrvCallBack IWiaMiniDrvCallBack;
typedef interface IWiaDrvItem IWiaDrvItem;

/* The state of a data transfer, which the service and the minidriver
 * share (drvAcquireItemData). */
typedef struct _MINIDRV_TRANSFER_CONTEXT {
  LONG lSize;
  LONG lWidthInPixels;
  LONG lLines;
  LONG lDepth;
  LONG lXRes;
  LONG lYRes;
  LONG lCompression;
  GUID guidFormatID;
  LONG tymed;
  LONG_PTR hFile;
  LONG cbOffset;
  LONG lBufferSize;
  LONG lActiveBuffer;
  LONG lNumBuffers;
  BYTE *pBaseBuffer;
  BYTE *pTransferBuffer;
  BOOL bTransferDataCB;
  BOOL bClassDrvAllocBuf;
  LONG_PTR lClientAddress;
  IWiaMiniDrvCallBack *pIWiaMiniDrvCallBack;
  LONG lImageSize;
  LONG lHeaderSize;
  LONG lItemSize;
  LONG cbWidthInBytes;
  LONG lPage;
  LONG lCurIfdOffset;
  LONG lPrevIfdOffset;
} MINIDRV_TRANSFER_CONTEXT, *PMINIDRV_TRANSFER_CONTEXT;

/* A command or an event of the device (drvGetCapabilities). */
typedef struct _WIA_DEV_CAP_DRV {
  GUID *guid;
  ULONG ulFlags;
  LPOLESTR wszName;
  LPOLESTR wszDescription;
  LPOLESTR wszIcon;
} WIA_DEV_CAP_DRV, *PWIA_DEV_CAP_DRV;

/* The properties that an application changed (wiasCreatePropContext). */
typedef struct _WIA_PROPERTY_CONTEXT {
  ULONG cProps;
  PROPID *pProps;
  BOOL *pChanged;
} WIA_PROPERTY_CONTEXT, *PWIA_PROPERTY_CONTEXT;

/* The access flags and the valid values of a property
 * (wiasSetItemPropAttribs). */
typedef struct _WIA_PROPERTY_INFO {
  ULONG lAccessFlags;
  VARTYPE vt;
  union {
    struct {
      LONG Min;
      LONG Nom;
      LONG Max;
      LONG Inc;
    } Range;
    struct {
      DOUBLE Min;
      DOUBLE Nom;
      DOUBLE Max;
      DOUBLE Inc;
    } RangeFloat;
    struct {
      LONG cNumList;
      LONG Nom;
      BYTE *pList;
    } List;
    struct {
      LONG cNumList;
      DOUBLE Nom;
      BYTE *pList;
    } ListFloat;
    struct {
      LONG cNumList;
      GUID Nom;
      GUID *pList;
    } ListGuid;
    struct {
      LONG cNumList;
      BSTR Nom;
      BSTR *pList;
    } ListBStr;
    struct {
      LONG Nom;
      LONG ValidBits;
    } Flag;
    struct {
      LONG Dummy;
    } None;
  } ValidVal;
} WIA_PROPERTY_INFO, *PWIA_PROPERTY_INFO;

/* The old and the current value of a property
 * (wiasGetChangedValueLong ...). */
typedef struct _WIAS_CHANGED_VALUE_INFO {
  BOOL bChanged;
  LONG vt;
  union {
    LONG lVal;
    FLOAT fltVal;
    BSTR bstrVal;
    GUID guidVal;
  } Old;
  union {
    LONG lVal;
    FLOAT fltVal;
    BSTR bstrVal;
    GUID guidVal;
  } Current;
} WIAS_CHANGED_VALUE_INFO, *PWIAS_CHANGED_VALUE_INFO;

/* The input and the output of wiasDownSampleBuffer. */
typedef struct _WIAS_DOWN_SAMPLE_INFO {
  ULONG ulOriginalWidth;
  ULONG ulOriginalHeight;
  ULONG ulBitsPerPixel;
  ULONG ulXRes;
  ULONG ulYRes;
  ULONG ulDownSampledWidth;
  ULONG ulDownSampledHeight;
  ULONG ulActualSize;
  ULONG ulDestBufSize;
  ULONG ulSrcBufSize;
  BYTE *pSrcBuffer;
  BYTE *pDestBuffer;
} WIAS_DOWN_SAMPLE_INFO, *PWIAS_DOWN_SAMPLE_INFO;

/* A token of an endorser string and its value (wiasParseEndorserString). */
typedef struct _WIAS_ENDORSER_VALUE {
  LPWSTR wszTokenName;
  LPWSTR wszValue;
} WIAS_ENDORSER_VALUE, *PWIAS_ENDORSER_VALUE;

typedef struct _WIAS_ENDORSER_INFO {
  ULONG ulPageCount;
  ULONG ulNumEndorserValues;
  WIAS_ENDORSER_VALUE *pEndorserValues;
} WIAS_ENDORSER_INFO, *PWIAS_ENDORSER_INFO;

/* The minidriver. The WIA service calls these methods. */
DEFINE_GUID(IID_IWiaMiniDrv, 0xd8cdee14, 0x3c6c, 0x11d2,
            0x9a, 0x35, 0x00, 0xc0, 0x4f, 0xa3, 0x61, 0x45);
#undef INTERFACE
#define INTERFACE IWiaMiniDrv
DECLARE_INTERFACE_(IWiaMiniDrv, IUnknown)
{
  STDMETHOD(QueryInterface)(THIS_ REFIID riid, void **ppvObj) PURE;
  STDMETHOD_(ULONG, AddRef)(THIS) PURE;
  STDMETHOD_(ULONG, Release)(THIS) PURE;
  STDMETHOD(drvInitializeWia)(THIS_ BYTE *pWiasContext, LONG lFlags,
      BSTR bstrDeviceID, BSTR bstrRootFullItemName, IUnknown *pStiDevice,
      IUnknown *pIUnknownOuter, IWiaDrvItem **ppIDrvItemRoot,
      IUnknown **ppIUnknownInner, LONG *plDevErrVal) PURE;
  STDMETHOD(drvAcquireItemData)(THIS_ BYTE *pWiasContext, LONG lFlags,
      PMINIDRV_TRANSFER_CONTEXT pmdtc, LONG *plDevErrVal) PURE;
  STDMETHOD(drvInitItemProperties)(THIS_ BYTE *pWiasContext, LONG lFlags,
      LONG *plDevErrVal) PURE;
  STDMETHOD(drvValidateItemProperties)(THIS_ BYTE *pWiasContext,
      LONG lFlags, ULONG nPropSpec, const PROPSPEC *pPropSpec,
      LONG *plDevErrVal) PURE;
  STDMETHOD(drvWriteItemProperties)(THIS_ BYTE *pWiasContext, LONG lFlags,
      PMINIDRV_TRANSFER_CONTEXT pmdtc, LONG *plDevErrVal) PURE;
  STDMETHOD(drvReadItemProperties)(THIS_ BYTE *pWiasContext, LONG lFlags,
      ULONG nPropSpec, const PROPSPEC *pPropSpec, LONG *plDevErrVal) PURE;
  STDMETHOD(drvLockWiaDevice)(THIS_ BYTE *pWiasContext, LONG lFlags,
      LONG *plDevErrVal) PURE;
  STDMETHOD(drvUnLockWiaDevice)(THIS_ BYTE *pWiasContext, LONG lFlags,
      LONG *plDevErrVal) PURE;
  STDMETHOD(drvAnalyzeItem)(THIS_ BYTE *pWiasContext, LONG lFlags,
      LONG *plDevErrVal) PURE;
  STDMETHOD(drvGetDeviceErrorStr)(THIS_ LONG lFlags, LONG lDevErrVal,
      LPOLESTR *ppszDevErrStr, LONG *plDevErr) PURE;
  STDMETHOD(drvDeviceCommand)(THIS_ BYTE *pWiasContext, LONG lFlags,
      const GUID *plCommand, IWiaDrvItem **ppWiaDrvItem,
      LONG *plDevErrVal) PURE;
  STDMETHOD(drvGetCapabilities)(THIS_ BYTE *pWiasContext, LONG ulFlags,
      LONG *pcelt, WIA_DEV_CAP_DRV **ppCapabilities,
      LONG *plDevErrVal) PURE;
  STDMETHOD(drvDeleteItem)(THIS_ BYTE *pWiasContext, LONG lFlags,
      LONG *plDevErrVal) PURE;
  STDMETHOD(drvFreeDrvItemContext)(THIS_ LONG lFlags, BYTE *pSpecContext,
      LONG *plDevErrVal) PURE;
  STDMETHOD(drvGetWiaFormatInfo)(THIS_ BYTE *pWiasContext, LONG lFlags,
      LONG *pcelt, WIA_FORMAT_INFO **ppwfi, LONG *plDevErrVal) PURE;
  STDMETHOD(drvNotifyPnpEvent)(THIS_ const GUID *pEventGUID,
      BSTR bstrDeviceID, ULONG ulReserved) PURE;
  STDMETHOD(drvUnInitializeWia)(THIS_ BYTE *pWiasContext) PURE;
};
#undef INTERFACE

/* The callback of the service for a callback data transfer. */
DEFINE_GUID(IID_IWiaMiniDrvCallBack, 0x33a57d5a, 0x3de8, 0x11d2,
            0x9a, 0x36, 0x00, 0xc0, 0x4f, 0xa3, 0x61, 0x45);
#define INTERFACE IWiaMiniDrvCallBack
DECLARE_INTERFACE_(IWiaMiniDrvCallBack, IUnknown)
{
  STDMETHOD(QueryInterface)(THIS_ REFIID riid, void **ppvObj) PURE;
  STDMETHOD_(ULONG, AddRef)(THIS) PURE;
  STDMETHOD_(ULONG, Release)(THIS) PURE;
  STDMETHOD(MiniDrvCallback)(THIS_ LONG lReason, LONG lStatus,
      LONG lPercentComplete, LONG lOffset, LONG lLength,
      PMINIDRV_TRANSFER_CONTEXT pTranCtx, LONG lReserved) PURE;
};
#undef INTERFACE

/* An item of the minidriver's item tree. wiasCreateDrvItem makes one. */
DEFINE_GUID(IID_IWiaDrvItem, 0x1f02b5c5, 0xb00c, 0x11d2,
            0xa0, 0x94, 0x00, 0xc0, 0x4f, 0x72, 0xdc, 0x3c);
#define INTERFACE IWiaDrvItem
DECLARE_INTERFACE_(IWiaDrvItem, IUnknown)
{
  STDMETHOD(QueryInterface)(THIS_ REFIID riid, void **ppvObj) PURE;
  STDMETHOD_(ULONG, AddRef)(THIS) PURE;
  STDMETHOD_(ULONG, Release)(THIS) PURE;
  STDMETHOD(GetItemFlags)(THIS_ LONG *plFlags) PURE;
  STDMETHOD(GetDeviceSpecContext)(THIS_ BYTE **ppSpecContext) PURE;
  STDMETHOD(GetFullItemName)(THIS_ BSTR *pbstrFullItemName) PURE;
  STDMETHOD(GetItemName)(THIS_ BSTR *pbstrItemName) PURE;
  STDMETHOD(AddItemToFolder)(THIS_ IWiaDrvItem *pIParent) PURE;
  STDMETHOD(UnlinkItemTree)(THIS_ LONG lReason) PURE;
  STDMETHOD(RemoveItemFromFolder)(THIS_ LONG lReason) PURE;
  STDMETHOD(FindItemByName)(THIS_ LONG lFlags, BSTR bstrFullItemName,
      IWiaDrvItem **ppItem) PURE;
  STDMETHOD(FindChildItemByName)(THIS_ BSTR bstrItemName,
      IWiaDrvItem **ppIChildItem) PURE;
  STDMETHOD(GetParentItem)(THIS_ IWiaDrvItem **ppIParentItem) PURE;
  STDMETHOD(GetFirstChildItem)(THIS_ IWiaDrvItem **ppIFirstChildItem) PURE;
  STDMETHOD(GetNextSiblingItem)(THIS_ IWiaDrvItem **ppINextSiblingItem)
      PURE;
  STDMETHOD(DumpItemData)(THIS_ BSTR *bstrDrvItemData) PURE;
};
#undef INTERFACE

#ifdef __cplusplus
}
#endif

#include <wiamdef.h>

#endif /* _WIAMINDR_ */
