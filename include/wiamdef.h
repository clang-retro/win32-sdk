/*
 * <wiamdef.h>: the WIA service functions (wias*) of wiaservc.dll. A WIA
 * minidriver calls them to make items, to read and write the properties
 * of items, to validate property changes and to transfer data. Include
 * <wiamindr.h>, which includes this header. Link the minidriver with
 * wiaservc.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _WIAMDEF_
#define _WIAMDEF_

#include <wiamindr.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef interface IWiaLogEx IWiaLogEx;

/* Items and contexts. */
HRESULT WINAPI wiasCreateDrvItem(LONG lObjectFlags, BSTR bstrItemName,
    BSTR bstrFullItemName, IWiaMiniDrv *pIMiniDrv, LONG cbDevSpecContext,
    BYTE **ppDevSpecContext, IWiaDrvItem **ppIWiaDrvItem);
HRESULT WINAPI wiasCreateChildAppItem(BYTE *pParentWiasContext,
    LONG lFlags, BSTR bstrItemName, BSTR bstrFullItemName,
    BYTE **ppWiasChildContext);
HRESULT WINAPI wiasGetChildrenContexts(BYTE *pParentContext,
    ULONG *pulNumChildren, BYTE ***pppChildren);
HRESULT WINAPI wiasGetContextFromName(BYTE *pWiasContext, LONG lFlags,
    BSTR bstrName, BYTE **ppWiasContext);
HRESULT WINAPI wiasGetDrvItem(BYTE *pWiasContext, IWiaDrvItem **ppIWiaDrvItem);
HRESULT WINAPI wiasGetItemType(BYTE *pWiasContext, LONG *plType);
HRESULT WINAPI wiasGetRootItem(BYTE *pWiasContext, BYTE **ppWiasContext);
HRESULT WINAPI wiasQueueEvent(BSTR bstrDeviceId, const GUID *pEventGUID,
    BSTR bstrFullItemName);

/* Property names, attributes and valid values. */
HRESULT WINAPI wiasSetItemPropNames(BYTE *pWiasContext, LONG cItemProps,
    PROPID *ppId, LPOLESTR *ppszNames);
HRESULT WINAPI wiasSetItemPropAttribs(BYTE *pWiasContext, LONG cPropSpec,
    PROPSPEC *pPropSpec, PWIA_PROPERTY_INFO pwpi);
HRESULT WINAPI wiasGetPropertyAttributes(BYTE *pWiasContext,
    LONG cPropSpec, PROPSPEC *pPropSpec, ULONG *pulAccessFlags,
    PROPVARIANT *ppvValidValues);
HRESULT WINAPI wiasSetPropertyAttributes(BYTE *pWiasContext,
    LONG cPropSpec, PROPSPEC *pPropSpec, ULONG *pulAccessFlags,
    PROPVARIANT *ppvValidValues);
HRESULT WINAPI wiasSetValidFlag(BYTE *pWiasContext, PROPID propid,
    ULONG ulNom, ULONG ulValidBits);
HRESULT WINAPI wiasSetValidRangeLong(BYTE *pWiasContext, PROPID propid,
    LONG lMin, LONG lNom, LONG lMax, LONG lStep);
HRESULT WINAPI wiasSetValidRangeFloat(BYTE *pWiasContext, PROPID propid,
    FLOAT fMin, FLOAT fNom, FLOAT fMax, FLOAT fStep);
HRESULT WINAPI wiasSetValidListLong(BYTE *pWiasContext, PROPID propid,
    ULONG ulCount, LONG lDefault, LONG *plValues);
HRESULT WINAPI wiasSetValidListFloat(BYTE *pWiasContext, PROPID propid,
    ULONG ulCount, FLOAT fDefault, FLOAT *pfValues);
HRESULT WINAPI wiasSetValidListGuid(BYTE *pWiasContext, PROPID propid,
    ULONG ulCount, GUID guidDefault, GUID *pguidValues);
HRESULT WINAPI wiasSetValidListStr(BYTE *pWiasContext, PROPID propid,
    ULONG ulCount, BSTR bstrDefault, BSTR *bstrValues);

/* Read and write properties. ulFlags of wiasReadProp* is 0, or
 * WIA_MUST_BE_SET (wiadef.h) when the property must exist. */
HRESULT WINAPI wiasReadPropLong(BYTE *pWiasContext, PROPID propid,
    LONG *plVal, LONG *plValOld, ULONG ulFlags);
HRESULT WINAPI wiasReadPropFloat(BYTE *pWiasContext, PROPID propid,
    FLOAT *pfVal, FLOAT *pfValOld, ULONG ulFlags);
HRESULT WINAPI wiasReadPropGuid(BYTE *pWiasContext, PROPID propid,
    GUID *pguidVal, GUID *pguidValOld, ULONG ulFlags);
HRESULT WINAPI wiasReadPropStr(BYTE *pWiasContext, PROPID propid,
    BSTR *pbstr, BSTR *pbstrOld, ULONG ulFlags);
HRESULT WINAPI wiasReadPropBin(BYTE *pWiasContext, PROPID propid,
    BYTE **pbVal, BYTE **pbValOld, ULONG ulFlags);
HRESULT WINAPI wiasReadMultiple(BYTE *pWiasContext, ULONG ulCount,
    const PROPSPEC *ps, PROPVARIANT *pv, PROPVARIANT *pvOld);
HRESULT WINAPI wiasWritePropLong(BYTE *pWiasContext, PROPID propid,
    LONG lVal);
HRESULT WINAPI wiasWritePropFloat(BYTE *pWiasContext, PROPID propid,
    FLOAT fVal);
HRESULT WINAPI wiasWritePropGuid(BYTE *pWiasContext, PROPID propid,
    GUID guidVal);
HRESULT WINAPI wiasWritePropStr(BYTE *pWiasContext, PROPID propid,
    BSTR bstr);
HRESULT WINAPI wiasWritePropBin(BYTE *pWiasContext, PROPID propid,
    LONG cbVal, BYTE *pbVal);
HRESULT WINAPI wiasWriteMultiple(BYTE *pWiasContext, ULONG ulCount,
    const PROPSPEC *ps, const PROPVARIANT *pv);

/* Validate property changes (drvValidateItemProperties). */
HRESULT WINAPI wiasValidateItemProperties(BYTE *pWiasContext,
    ULONG nPropSpec, const PROPSPEC *pPropSpec);
HRESULT WINAPI wiasCreatePropContext(ULONG cPropSpec, PROPSPEC *pPropSpec,
    ULONG cProps, PROPID *pProps, WIA_PROPERTY_CONTEXT *pContext);
HRESULT WINAPI wiasFreePropContext(WIA_PROPERTY_CONTEXT *pContext);
HRESULT WINAPI wiasIsPropChanged(PROPID propid,
    WIA_PROPERTY_CONTEXT *pContext, BOOL *pbChanged);
HRESULT WINAPI wiasSetPropChanged(PROPID propid,
    WIA_PROPERTY_CONTEXT *pContext, BOOL bChanged);
HRESULT WINAPI wiasGetChangedValueLong(BYTE *pWiasContext,
    WIA_PROPERTY_CONTEXT *pContext, BOOL bNoValidation, PROPID propID,
    WIAS_CHANGED_VALUE_INFO *pInfo);
HRESULT WINAPI wiasGetChangedValueFloat(BYTE *pWiasContext,
    WIA_PROPERTY_CONTEXT *pContext, BOOL bNoValidation, PROPID propID,
    WIAS_CHANGED_VALUE_INFO *pInfo);
HRESULT WINAPI wiasGetChangedValueGuid(BYTE *pWiasContext,
    WIA_PROPERTY_CONTEXT *pContext, BOOL bNoValidation, PROPID propID,
    WIAS_CHANGED_VALUE_INFO *pInfo);
HRESULT WINAPI wiasGetChangedValueStr(BYTE *pWiasContext,
    WIA_PROPERTY_CONTEXT *pContext, BOOL bNoValidation, PROPID propID,
    WIAS_CHANGED_VALUE_INFO *pInfo);
HRESULT WINAPI wiasUpdateScanRect(BYTE *pWiasContext,
    WIA_PROPERTY_CONTEXT *pContext, LONG lWidth, LONG lHeight);
HRESULT WINAPI wiasUpdateValidFormat(BYTE *pWiasContext,
    WIA_PROPERTY_CONTEXT *pContext, IWiaMiniDrv *pIMiniDrv);

/* Data transfers. */
HRESULT WINAPI wiasGetImageInformation(BYTE *pWiasContext, LONG lFlags,
    PMINIDRV_TRANSFER_CONTEXT pmdtc);
HRESULT WINAPI wiasWritePageBufToFile(PMINIDRV_TRANSFER_CONTEXT pmdtc);
HRESULT WINAPI wiasWriteBufToFile(LONG lFlags,
    PMINIDRV_TRANSFER_CONTEXT pmdtc);
HRESULT WINAPI wiasSendEndOfPage(BYTE *pWiasContext, LONG lPageCount,
    PMINIDRV_TRANSFER_CONTEXT pmdtc);
HRESULT WINAPI wiasDownSampleBuffer(LONG lFlags,
    WIAS_DOWN_SAMPLE_INFO *pInfo);
HRESULT WINAPI wiasParseEndorserString(BYTE *pWiasContext, LONG lFlags,
    WIAS_ENDORSER_INFO *pInfo, BSTR *pOutputString);

/* Diagnostics. wiasFormatArgs returns a BSTR that the caller frees. */
HRESULT WINAPI wiasCreateLogInstance(BYTE *pModuleHandle,
    IWiaLogEx **ppIWiaLogEx);
VOID __cdecl wiasDebugTrace(HINSTANCE hInstance, LPCSTR pszFormat, ...);
VOID __cdecl wiasDebugError(HINSTANCE hInstance, LPCSTR pszFormat, ...);
BSTR __cdecl wiasFormatArgs(LPCSTR lpszFormat, ...);
VOID WINAPI wiasPrintDebugHResult(HINSTANCE hInstance, HRESULT hr);

/* The trace macros. Give the arguments of wiasDebugTrace and
 * wiasDebugError in parentheses: WIAS_TRACE((hInst, "x %d", x)). */
#define WIAS_TRACE(x) wiasDebugTrace x
#define WIAS_ERROR(x) wiasDebugError x
#define WIAS_HRESULT(hInstance, hr) wiasPrintDebugHResult(hInstance, hr)

#ifdef __cplusplus
}
#endif

#endif /* _WIAMDEF_ */
