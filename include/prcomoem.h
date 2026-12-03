/*
 * <prcomoem.h>: the COM interfaces of the plug-ins of the Microsoft
 * printer drivers (Unidrv and PScript5). Include <printoem.h> first.
 * Define KERNEL_MODE to get the interfaces of rendering plug-ins. Do not
 * define it to get the interfaces of user interface plug-ins.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _PRCOMOEM_H_
#define _PRCOMOEM_H_

#include <objbase.h>
#include <printoem.h>

/* The class IDs of the plug-ins. */
DEFINE_GUID(CLSID_OEMRENDER, 0x6d6abf26, 0x9f38, 0x11d1, 0x88, 0x2a, 0x00, 0xc0, 0x4f, 0xb9, 0x61, 0xec);
DEFINE_GUID(CLSID_OEMUI, 0xabce80d7, 0x9f46, 0x11d1, 0x88, 0x2a, 0x00, 0xc0, 0x4f, 0xb9, 0x61, 0xec);

/* The interface IDs. */
DEFINE_GUID(IID_IPrintOemCommon, 0x7f42285e, 0x91d5, 0x11d1, 0x88, 0x20, 0x00, 0xc0, 0x4f, 0xb9, 0x61, 0xec);
DEFINE_GUID(IID_IPrintOemEngine, 0x63d17590, 0x91d8, 0x11d1, 0x88, 0x20, 0x00, 0xc0, 0x4f, 0xb9, 0x61, 0xec);
DEFINE_GUID(IID_IPrintOemUI, 0xc6a7a9d0, 0x774c, 0x11d1, 0x94, 0x7f, 0x00, 0xa0, 0xc9, 0x06, 0x40, 0xb8);
DEFINE_GUID(IID_IPrintOemUI2, 0x292515f9, 0xb54b, 0x489b, 0x92, 0x75, 0xba, 0xb5, 0x68, 0x21, 0x39, 0x5e);
DEFINE_GUID(IID_IPrintOemDriverUI, 0x92b05d50, 0x78bc, 0x11d1, 0x94, 0x80, 0x00, 0xa0, 0xc9, 0x06, 0x40, 0xb8);
DEFINE_GUID(IID_IPrintCoreUI2, 0x085ccfca, 0x3adf, 0x4c9e, 0xb4, 0x91, 0xd8, 0x51, 0xa6, 0xed, 0xc9, 0x97);
DEFINE_GUID(IID_IPrintOemPS, 0x688342b5, 0x8e1a, 0x11d1, 0x88, 0x1f, 0x00, 0xc0, 0x4f, 0xb9, 0x61, 0xec);
DEFINE_GUID(IID_IPrintOemPS2, 0xbecf7f34, 0x51b3, 0x46c9, 0x8a, 0x1c, 0x18, 0x67, 0x9b, 0xd2, 0x1f, 0x36);
DEFINE_GUID(IID_IPrintOemDriverPS, 0xd90060c7, 0x8e1a, 0x11d1, 0x88, 0x1f, 0x00, 0xc0, 0x4f, 0xb9, 0x61, 0xec);
DEFINE_GUID(IID_IPrintCorePS2, 0xcdbb0b0b, 0xa917, 0x40d7, 0x9f, 0xbf, 0x48, 0x3b, 0x3b, 0xe7, 0xef, 0x22);
DEFINE_GUID(IID_IPrintOemUni, 0xd67ebbf0, 0x78bf, 0x11d1, 0x94, 0x80, 0x00, 0xa0, 0xc9, 0x06, 0x40, 0xb8);
DEFINE_GUID(IID_IPrintOemUni2, 0xb91220ac, 0x15cc, 0x4e7a, 0xa2, 0x1e, 0x95, 0x91, 0xf3, 0x4d, 0x6f, 0x6c);
DEFINE_GUID(IID_IPrintOemDriverUni, 0xd67ebbf1, 0x78bf, 0x11d1, 0x94, 0x80, 0x00, 0xa0, 0xc9, 0x06, 0x40, 0xb8);

#ifdef __cplusplus
extern "C" {
#endif

/*
 * The method groups. Each interface lists the methods of its base
 * interfaces first, in the same sequence. The sequence sets the layout
 * of the vtable.
 */

/* The methods of IUnknown. */
#define _PRCOMOEM_IUNKNOWN \
  STDMETHOD(QueryInterface)(THIS_ REFIID riid, LPVOID *ppvObj) PURE; \
  STDMETHOD_(ULONG, AddRef)(THIS) PURE; \
  STDMETHOD_(ULONG, Release)(THIS) PURE;

/* The methods of IPrintOemCommon. */
#define _PRCOMOEM_COMMON \
  STDMETHOD(GetInfo)(THIS_ DWORD dwMode, PVOID pBuffer, DWORD cbSize, \
                     PDWORD pcbNeeded) PURE; \
  STDMETHOD(DevMode)(THIS_ DWORD dwMode, POEMDMPARAM pOemDMParam) PURE;

#ifndef KERNEL_MODE

/* The methods that IPrintOemUI adds. */
#define _PRCOMOEM_UI \
  STDMETHOD(PublishDriverInterface)(THIS_ IUnknown *pIUnknown) PURE; \
  STDMETHOD(CommonUIProp)(THIS_ DWORD dwMode, \
                          POEMCUIPPARAM pOemCUIPParam) PURE; \
  STDMETHOD(DocumentPropertySheets)(THIS_ PPROPSHEETUI_INFO pPSUIInfo, \
                                    LPARAM lParam) PURE; \
  STDMETHOD(DevicePropertySheets)(THIS_ PPROPSHEETUI_INFO pPSUIInfo, \
                                  LPARAM lParam) PURE; \
  STDMETHOD(DevQueryPrintEx)(THIS_ POEMUIOBJ poemuiobj, \
                             PDEVQUERYPRINT_INFO pDQPInfo, \
                             PDEVMODEW pPublicDM, PVOID pOEMDM) PURE; \
  STDMETHOD(DeviceCapabilities)(THIS_ POEMUIOBJ poemuiobj, HANDLE hPrinter, \
                                PWSTR pDeviceName, WORD wCapability, \
                                PVOID pOutput, PDEVMODEW pPublicDM, \
                                PVOID pOEMDM, DWORD dwOld, \
                                DWORD *dwResult) PURE; \
  STDMETHOD(UpgradePrinter)(THIS_ DWORD dwLevel, \
                            PBYTE pDriverUpgradeInfo) PURE; \
  STDMETHOD(PrinterEvent)(THIS_ PWSTR pPrinterName, INT iDriverEvent, \
                          DWORD dwFlags, LPARAM lParam) PURE; \
  STDMETHOD(DriverEvent)(THIS_ DWORD dwDriverEvent, DWORD dwLevel, \
                         LPBYTE pDriverInfo, LPARAM lParam) PURE; \
  STDMETHOD(QueryColorProfile)(THIS_ HANDLE hPrinter, POEMUIOBJ poemuiobj, \
                               PDEVMODEW pPublicDM, PVOID pOEMDM, \
                               ULONG ulQueryMode, VOID *pvProfileData, \
                               ULONG *pcbProfileData, \
                               FLONG *pflProfileData) PURE; \
  STDMETHOD(FontInstallerDlgProc)(THIS_ HWND hWnd, UINT usMsg, \
                                  WPARAM wParam, LPARAM lParam) PURE; \
  STDMETHOD(UpdateExternalFonts)(THIS_ HANDLE hPrinter, HANDLE hHeap, \
                                 PWSTR pwstrCartridges) PURE;

/* The methods that IPrintOemUI2 adds. */
#define _PRCOMOEM_UI2 \
  STDMETHOD(QueryJobAttributes)(THIS_ HANDLE hPrinter, PDEVMODEW pDevmode, \
                                DWORD dwLevel, \
                                LPBYTE lpAttributeInfo) PURE; \
  STDMETHOD(HideStandardUI)(THIS_ DWORD dwMode) PURE; \
  STDMETHOD(DocumentEvent)(THIS_ HANDLE hPrinter, HDC hdc, INT iEsc, \
                           ULONG cbIn, PVOID pvIn, ULONG cbOut, \
                           PVOID pvOut, PINT piResult) PURE;

/* The methods of IPrintOemDriverUI (the helper of the core driver). */
#define _PRCOMOEM_DRIVERUI \
  STDMETHOD(DrvGetDriverSetting)(THIS_ PVOID pci, PCSTR Feature, \
                                 PVOID pOutput, DWORD cbSize, \
                                 PDWORD pcbNeeded, \
                                 PDWORD pdwOptionsReturned) PURE; \
  STDMETHOD(DrvUpgradeRegistrySetting)(THIS_ HANDLE hPrinter, \
                                       PCSTR pFeature, \
                                       PCSTR pOption) PURE; \
  STDMETHOD(DrvUpdateUISetting)(THIS_ PVOID pci, PVOID pOptItem, \
                                DWORD dwPreviousSelection, \
                                DWORD dwMode) PURE;

/* The methods that IPrintCoreUI2 adds. */
#define _PRCOMOEM_COREUI2 \
  STDMETHOD(GetOptions)(THIS_ POEMUIOBJ poemuiobj, DWORD dwFlags, \
                        PCSTR pmszFeaturesRequested, DWORD cbIn, \
                        PSTR pmszFeatureOptionBuf, DWORD cbSize, \
                        PDWORD pcbNeeded) PURE; \
  STDMETHOD(SetOptions)(THIS_ POEMUIOBJ poemuiobj, DWORD dwFlags, \
                        PCSTR pmszFeatureOptionBuf, DWORD cbIn, \
                        PDWORD pdwResult) PURE; \
  STDMETHOD(EnumConstrainedOptions)(THIS_ POEMUIOBJ poemuiobj, \
                                    DWORD dwFlags, \
                                    PCSTR pszFeatureKeyword, \
                                    PSTR pmszConstrainedOptionList, \
                                    DWORD cbSize, PDWORD pcbNeeded) PURE; \
  STDMETHOD(WhyConstrained)(THIS_ POEMUIOBJ poemuiobj, DWORD dwFlags, \
                            PCSTR pszFeatureKeyword, \
                            PCSTR pszOptionKeyword, PSTR pmszReasonList, \
                            DWORD cbSize, PDWORD pcbNeeded) PURE; \
  STDMETHOD(GetGlobalAttribute)(THIS_ POEMUIOBJ poemuiobj, DWORD dwFlags, \
                                PCSTR pszAttribute, PDWORD pdwDataType, \
                                PBYTE pbData, DWORD cbSize, \
                                PDWORD pcbNeeded) PURE; \
  STDMETHOD(GetFeatureAttribute)(THIS_ POEMUIOBJ poemuiobj, DWORD dwFlags, \
                                 PCSTR pszFeatureKeyword, \
                                 PCSTR pszAttribute, PDWORD pdwDataType, \
                                 PBYTE pbData, DWORD cbSize, \
                                 PDWORD pcbNeeded) PURE; \
  STDMETHOD(GetOptionAttribute)(THIS_ POEMUIOBJ poemuiobj, DWORD dwFlags, \
                                PCSTR pszFeatureKeyword, \
                                PCSTR pszOptionKeyword, \
                                PCSTR pszAttribute, PDWORD pdwDataType, \
                                PBYTE pbData, DWORD cbSize, \
                                PDWORD pcbNeeded) PURE; \
  STDMETHOD(EnumFeatures)(THIS_ POEMUIOBJ poemuiobj, DWORD dwFlags, \
                          PSTR pmszFeatureList, DWORD cbSize, \
                          PDWORD pcbNeeded) PURE; \
  STDMETHOD(EnumOptions)(THIS_ POEMUIOBJ poemuiobj, DWORD dwFlags, \
                         PCSTR pszFeatureKeyword, PSTR pmszOptionList, \
                         DWORD cbSize, PDWORD pcbNeeded) PURE; \
  STDMETHOD(QuerySimulationSupport)(THIS_ HANDLE hPrinter, DWORD dwLevel, \
                                    PBYTE pCaps, DWORD cbSize, \
                                    PDWORD pcbNeeded) PURE;

#undef INTERFACE
#define INTERFACE IPrintOemCommon
DECLARE_INTERFACE_(IPrintOemCommon, IUnknown)
{
  _PRCOMOEM_IUNKNOWN
  _PRCOMOEM_COMMON
};

#undef INTERFACE
#define INTERFACE IPrintOemUI
DECLARE_INTERFACE_(IPrintOemUI, IPrintOemCommon)
{
  _PRCOMOEM_IUNKNOWN
  _PRCOMOEM_COMMON
  _PRCOMOEM_UI
};

#undef INTERFACE
#define INTERFACE IPrintOemUI2
DECLARE_INTERFACE_(IPrintOemUI2, IPrintOemUI)
{
  _PRCOMOEM_IUNKNOWN
  _PRCOMOEM_COMMON
  _PRCOMOEM_UI
  _PRCOMOEM_UI2
};

#undef INTERFACE
#define INTERFACE IPrintOemDriverUI
DECLARE_INTERFACE_(IPrintOemDriverUI, IUnknown)
{
  _PRCOMOEM_IUNKNOWN
  _PRCOMOEM_DRIVERUI
};

#undef INTERFACE
#define INTERFACE IPrintCoreUI2
DECLARE_INTERFACE_(IPrintCoreUI2, IPrintOemDriverUI)
{
  _PRCOMOEM_IUNKNOWN
  _PRCOMOEM_DRIVERUI
  _PRCOMOEM_COREUI2
};

#else /* KERNEL_MODE */

/* The methods that IPrintOemEngine adds. */
#define _PRCOMOEM_ENGINE \
  STDMETHOD(EnableDriver)(THIS_ DWORD DriverVersion, DWORD cbSize, \
                          PDRVENABLEDATA pded) PURE; \
  STDMETHOD(DisableDriver)(THIS) PURE; \
  STDMETHOD(EnablePDEV)(THIS_ PDEVOBJ pdevobj, PWSTR pPrinterName, \
                        ULONG cPatterns, HSURF *phsurfPatterns, \
                        ULONG cjGdiInfo, GDIINFO *pGdiInfo, \
                        ULONG cjDevInfo, DEVINFO *pDevInfo, \
                        DRVENABLEDATA *pded, PDEVOEM *pDevOem) PURE; \
  STDMETHOD(DisablePDEV)(THIS_ PDEVOBJ pdevobj) PURE; \
  STDMETHOD(ResetPDEV)(THIS_ PDEVOBJ pdevobjOld, PDEVOBJ pdevobjNew) PURE;

/* The methods that IPrintOemPS adds. */
#define _PRCOMOEM_PS \
  STDMETHOD(PublishDriverInterface)(THIS_ IUnknown *pIUnknown) PURE; \
  STDMETHOD(Command)(THIS_ PDEVOBJ pdevobj, DWORD dwIndex, PVOID pData, \
                     DWORD cbSize, DWORD *pdwResult) PURE;

/* The methods that IPrintOemPS2 adds. */
#define _PRCOMOEM_PS2 \
  STDMETHOD(WritePrinter)(THIS_ PDEVOBJ pdevobj, PVOID pBuf, \
                          DWORD cbBuffer, PDWORD pcbWritten) PURE; \
  STDMETHOD(GetPDEVAdjustment)(THIS_ PDEVOBJ pdevobj, DWORD dwAdjustType, \
                               PVOID pBuf, DWORD cbBuffer, \
                               BOOL *pbAdjustmentDone) PURE;

/* The DrvWriteSpoolBuf method of the core driver helpers. */
#define _PRCOMOEM_WRITESPOOLBUF \
  STDMETHOD(DrvWriteSpoolBuf)(THIS_ PDEVOBJ pdevobj, PVOID pBuffer, \
                              DWORD cbSize, DWORD *pdwResult) PURE;

/* The methods of IPrintOemDriverPS (the helper of PScript5). */
#define _PRCOMOEM_DRIVERPS \
  STDMETHOD(DrvGetDriverSetting)(THIS_ PVOID pdriverobj, PCSTR Feature, \
                                 PVOID pOutput, DWORD cbSize, \
                                 PDWORD pcbNeeded, \
                                 PDWORD pdwOptionsReturned) PURE; \
  _PRCOMOEM_WRITESPOOLBUF

/* The methods of IPrintCorePS2 (the second helper of PScript5). */
#define _PRCOMOEM_COREPS2 \
  _PRCOMOEM_WRITESPOOLBUF \
  STDMETHOD(GetOptions)(THIS_ PDEVOBJ pdevobj, DWORD dwFlags, \
                        PCSTR pmszFeaturesRequested, DWORD cbIn, \
                        PSTR pmszFeatureOptionBuf, DWORD cbSize, \
                        PDWORD pcbNeeded) PURE; \
  STDMETHOD(GetGlobalAttribute)(THIS_ PDEVOBJ pdevobj, DWORD dwFlags, \
                                PCSTR pszAttribute, PDWORD pdwDataType, \
                                PBYTE pbData, DWORD cbSize, \
                                PDWORD pcbNeeded) PURE; \
  STDMETHOD(GetFeatureAttribute)(THIS_ PDEVOBJ pdevobj, DWORD dwFlags, \
                                 PCSTR pszFeatureKeyword, \
                                 PCSTR pszAttribute, PDWORD pdwDataType, \
                                 PBYTE pbData, DWORD cbSize, \
                                 PDWORD pcbNeeded) PURE; \
  STDMETHOD(GetOptionAttribute)(THIS_ PDEVOBJ pdevobj, DWORD dwFlags, \
                                PCSTR pszFeatureKeyword, \
                                PCSTR pszOptionKeyword, \
                                PCSTR pszAttribute, PDWORD pdwDataType, \
                                PBYTE pbData, DWORD cbSize, \
                                PDWORD pcbNeeded) PURE; \
  STDMETHOD(EnumFeatures)(THIS_ PDEVOBJ pdevobj, DWORD dwFlags, \
                          PSTR pmszFeatureList, DWORD cbSize, \
                          PDWORD pcbNeeded) PURE; \
  STDMETHOD(EnumOptions)(THIS_ PDEVOBJ pdevobj, DWORD dwFlags, \
                         PCSTR pszFeatureKeyword, PSTR pmszOptionList, \
                         DWORD cbSize, PDWORD pcbNeeded) PURE;

/* The methods that IPrintOemUni adds. */
#define _PRCOMOEM_UNI \
  STDMETHOD(PublishDriverInterface)(THIS_ IUnknown *pIUnknown) PURE; \
  STDMETHOD(GetImplementedMethod)(THIS_ PSTR pMethodName) PURE; \
  STDMETHOD(DriverDMS)(THIS_ PVOID pDevObj, PVOID pBuffer, DWORD cbSize, \
                       PDWORD pcbNeeded) PURE; \
  STDMETHOD(CommandCallback)(THIS_ PDEVOBJ pdevobj, DWORD dwCallbackID, \
                             DWORD dwCount, PDWORD pdwParams, \
                             INT *piResult) PURE; \
  STDMETHOD(ImageProcessing)(THIS_ PDEVOBJ pdevobj, PBYTE pSrcBitmap, \
                             PBITMAPINFOHEADER pBitmapInfoHeader, \
                             PBYTE pColorTable, DWORD dwCallbackID, \
                             PIPPARAMS pIPParams, PBYTE *ppbResult) PURE; \
  STDMETHOD(FilterGraphics)(THIS_ PDEVOBJ pdevobj, PBYTE pBuf, \
                            DWORD dwLen) PURE; \
  STDMETHOD(Compression)(THIS_ PDEVOBJ pdevobj, PBYTE pInBuf, \
                         PBYTE pOutBuf, DWORD dwInLen, DWORD dwOutLen, \
                         INT *piResult) PURE; \
  STDMETHOD(HalftonePattern)(THIS_ PDEVOBJ pdevobj, PBYTE pHTPattern, \
                             DWORD dwHTPatternX, DWORD dwHTPatternY, \
                             DWORD dwHTNumPatterns, DWORD dwCallbackID, \
                             PBYTE pResource, DWORD dwResourceSize) PURE; \
  STDMETHOD(MemoryUsage)(THIS_ PDEVOBJ pdevobj, \
                         POEMMEMORYUSAGE pMemoryUsage) PURE; \
  STDMETHOD(TTYGetInfo)(THIS_ PDEVOBJ pdevobj, DWORD dwInfoIndex, \
                        PVOID pOutputBuf, DWORD dwSize, \
                        DWORD *pcbcNeeded) PURE; \
  STDMETHOD(DownloadFontHeader)(THIS_ PDEVOBJ pdevobj, PUNIFONTOBJ pUFObj, \
                                DWORD *pdwResult) PURE; \
  STDMETHOD(DownloadCharGlyph)(THIS_ PDEVOBJ pdevobj, PUNIFONTOBJ pUFObj, \
                               HGLYPH hGlyph, PDWORD pdwWidth, \
                               DWORD *pdwResult) PURE; \
  STDMETHOD(TTDownloadMethod)(THIS_ PDEVOBJ pdevobj, PUNIFONTOBJ pUFObj, \
                              DWORD *pdwResult) PURE; \
  STDMETHOD(OutputCharStr)(THIS_ PDEVOBJ pdevobj, PUNIFONTOBJ pUFObj, \
                           DWORD dwType, DWORD dwCount, \
                           PVOID pGlyph) PURE; \
  STDMETHOD(SendFontCmd)(THIS_ PDEVOBJ pdevobj, PUNIFONTOBJ pUFObj, \
                         PFINVOCATION pFInv) PURE; \
  STDMETHOD(TextOutAsBitmap)(THIS_ SURFOBJ *pso, STROBJ *pstro, \
                             FONTOBJ *pfo, CLIPOBJ *pco, RECTL *prclExtra, \
                             RECTL *prclOpaque, BRUSHOBJ *pboFore, \
                             BRUSHOBJ *pboOpaque, POINTL *pptlOrg, \
                             MIX mix) PURE;

/* The methods that IPrintOemUni2 adds. */
#define _PRCOMOEM_UNI2 \
  STDMETHOD(WritePrinter)(THIS_ PDEVOBJ pdevobj, PVOID pBuf, \
                          DWORD cbBuffer, PDWORD pcbWritten) PURE;

/* The methods of IPrintOemDriverUni (the helper of Unidrv). */
#define _PRCOMOEM_DRIVERUNI \
  STDMETHOD(DrvGetDriverSetting)(THIS_ PVOID pdriverobj, PCSTR Feature, \
                                 PVOID pOutput, DWORD cbSize, \
                                 PDWORD pcbNeeded, \
                                 PDWORD pdwOptionsReturned) PURE; \
  _PRCOMOEM_WRITESPOOLBUF \
  STDMETHOD(DrvXMoveTo)(THIS_ PDEVOBJ pdevobj, INT x, DWORD dwFlags, \
                        INT *piResult) PURE; \
  STDMETHOD(DrvYMoveTo)(THIS_ PDEVOBJ pdevobj, INT y, DWORD dwFlags, \
                        INT *piResult) PURE; \
  STDMETHOD(DrvGetStandardVariable)(THIS_ PDEVOBJ pdevobj, DWORD dwIndex, \
                                    PVOID pBuffer, DWORD cbSize, \
                                    PDWORD pcbNeeded) PURE; \
  STDMETHOD(DrvGetGPDData)(THIS_ PDEVOBJ pdevobj, DWORD dwType, \
                           PVOID pInputData, PVOID pBuffer, DWORD cbSize, \
                           PDWORD pcbNeeded) PURE; \
  STDMETHOD(DrvUniTextOut)(THIS_ SURFOBJ *pso, STROBJ *pstro, FONTOBJ *pfo, \
                           CLIPOBJ *pco, RECTL *prclExtra, \
                           RECTL *prclOpaque, BRUSHOBJ *pboFore, \
                           BRUSHOBJ *pboOpaque, POINTL *pptlBrushOrg, \
                           MIX mix) PURE; \
  STDMETHOD(DrvWriteAbortBuf)(THIS_ PDEVOBJ pdevobj, PVOID pBuffer, \
                              DWORD cbSize, DWORD dwWait) PURE;

#undef INTERFACE
#define INTERFACE IPrintOemCommon
DECLARE_INTERFACE_(IPrintOemCommon, IUnknown)
{
  _PRCOMOEM_IUNKNOWN
  _PRCOMOEM_COMMON
};

#undef INTERFACE
#define INTERFACE IPrintOemEngine
DECLARE_INTERFACE_(IPrintOemEngine, IPrintOemCommon)
{
  _PRCOMOEM_IUNKNOWN
  _PRCOMOEM_COMMON
  _PRCOMOEM_ENGINE
};

#undef INTERFACE
#define INTERFACE IPrintOemPS
DECLARE_INTERFACE_(IPrintOemPS, IPrintOemEngine)
{
  _PRCOMOEM_IUNKNOWN
  _PRCOMOEM_COMMON
  _PRCOMOEM_ENGINE
  _PRCOMOEM_PS
};

#undef INTERFACE
#define INTERFACE IPrintOemPS2
DECLARE_INTERFACE_(IPrintOemPS2, IPrintOemPS)
{
  _PRCOMOEM_IUNKNOWN
  _PRCOMOEM_COMMON
  _PRCOMOEM_ENGINE
  _PRCOMOEM_PS
  _PRCOMOEM_PS2
};

#undef INTERFACE
#define INTERFACE IPrintOemDriverPS
DECLARE_INTERFACE_(IPrintOemDriverPS, IUnknown)
{
  _PRCOMOEM_IUNKNOWN
  _PRCOMOEM_DRIVERPS
};

#undef INTERFACE
#define INTERFACE IPrintCorePS2
DECLARE_INTERFACE_(IPrintCorePS2, IUnknown)
{
  _PRCOMOEM_IUNKNOWN
  _PRCOMOEM_COREPS2
};

#undef INTERFACE
#define INTERFACE IPrintOemUni
DECLARE_INTERFACE_(IPrintOemUni, IPrintOemEngine)
{
  _PRCOMOEM_IUNKNOWN
  _PRCOMOEM_COMMON
  _PRCOMOEM_ENGINE
  _PRCOMOEM_UNI
};

#undef INTERFACE
#define INTERFACE IPrintOemUni2
DECLARE_INTERFACE_(IPrintOemUni2, IPrintOemUni)
{
  _PRCOMOEM_IUNKNOWN
  _PRCOMOEM_COMMON
  _PRCOMOEM_ENGINE
  _PRCOMOEM_UNI
  _PRCOMOEM_UNI2
};

#undef INTERFACE
#define INTERFACE IPrintOemDriverUni
DECLARE_INTERFACE_(IPrintOemDriverUni, IUnknown)
{
  _PRCOMOEM_IUNKNOWN
  _PRCOMOEM_DRIVERUNI
};

#endif /* KERNEL_MODE */

#undef INTERFACE

#ifdef __cplusplus
}
#endif

#endif /* _PRCOMOEM_H_ */
