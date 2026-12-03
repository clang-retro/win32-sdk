/*
 * <printoem.h>: the structures and constants of the plug-ins of the
 * Microsoft printer drivers: Unidrv and PScript5 rendering plug-ins and
 * user interface plug-ins. <prcomoem.h> has the COM interfaces of the
 * plug-ins. Rendering plug-ins also use <winddi.h>.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _PRINTOEM_
#define _PRINTOEM_

#include <windows.h>
#include <winddi.h>
#include <compstui.h>
#include <winddiui.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The version of the plug-in interface (OEMGI_GETINTERFACEVERSION). */
#define PRINTER_OEMINTF_VERSION 0x00010000

/* The dwMode of OEMGetInfo. */
#define OEMGI_GETSIGNATURE        1
#define OEMGI_GETINTERFACEVERSION 2
#define OEMGI_GETVERSION          3
#define OEMGI_GETPUBLISHERINFO    4

/* The font sizes of a PostScript plug-in's publisher (OEMGI_GETPUBLISHERINFO). */
typedef struct _PUBLISHERINFO {
  DWORD dwMode;
  WORD wMinoutlinePPEM;
  WORD wMaxbitmapPPEM;
} PUBLISHERINFO, *PPUBLISHERINFO;

#define OEM_MODE_PUBLISHER 0x00000001

/* The dwMode of OEMDevMode. */
#define OEMDM_SIZE    1
#define OEMDM_DEFAULT 2
#define OEMDM_CONVERT 3
#define OEMDM_MERGE   4

/* The parameters of OEMDevMode. */
typedef struct _OEMDMPARAM {
  DWORD cbSize;
  PVOID pdriverobj;
  HANDLE hPrinter;
  HANDLE hModule;
  PDEVMODEW pPublicDMIn;
  PDEVMODEW pPublicDMOut;
  PVOID pOEMDMIn;
  PVOID pOEMDMOut;
  DWORD cbBufSize;
} OEMDMPARAM, *POEMDMPARAM;

/* The start of a plug-in's private DEVMODE part. */
typedef struct _OEM_DMEXTRAHEADER {
  DWORD dwSize;
  DWORD dwSignature;
  DWORD dwVersion;
} OEM_DMEXTRAHEADER, *POEM_DMEXTRAHEADER;

/* The user data of an OPTITEM of the driver's UI. */
typedef struct _USERDATA {
  DWORD dwSize;
  ULONG_PTR dwItemID;
  PSTR pKeyWordName;
  DWORD dwReserved[8];
} USERDATA, *PUSERDATA;

/* The dwIndex of DrvGetDriverSetting (driver settings). */
#define OEMGDS_MIN_DOCSTICKY      1
#define OEMGDS_PSDM_FLAGS         1
#define OEMGDS_PSDM_DIALECT       2
#define OEMGDS_PSDM_TTDLFMT       3
#define OEMGDS_PSDM_NUP           4
#define OEMGDS_PSDM_PSLEVEL       5
#define OEMGDS_PSDM_CUSTOMSIZE    6
#define OEMGDS_UNIDM_GPDVER       0x4000
#define OEMGDS_UNIDM_FLAGS        0x4001
#define OEMGDS_MIN_PRINTERSTICKY  0x8000
#define OEMGDS_PRINTFLAGS         0x8000
#define OEMGDS_FREEMEM            0x8001
#define OEMGDS_JOBTIMEOUT         0x8002
#define OEMGDS_WAITTIMEOUT        0x8003
#define OEMGDS_PROTOCOL           0x8004
#define OEMGDS_MINOUTLINE         0x8005
#define OEMGDS_MAXBITMAP          0x8006
#define OEMGDS_MAX                0x10000

/* The dwFlags of OEMCommandCallback for a GPD OEM custom command. */
#define GPD_OEMCUSTOMDATA 1

/* The Unidrv standard variables (BGetStandardVariable). */
typedef enum {
  SVI_NUMDATABYTES,
  SVI_WIDTHINBYTES,
  SVI_HEIGHTINPIXELS,
  SVI_COPIES,
  SVI_PRINTDIRECTION,
  SVI_DESTX,
  SVI_DESTY,
  SVI_DESTXREL,
  SVI_DESTYREL,
  SVI_LINEFEEDSPACING,
  SVI_RECTXSIZE,
  SVI_RECTYSIZE,
  SVI_GRAYPERCENT,
  SVI_NEXTFONTID,
  SVI_NEXTGLYPH,
  SVI_PHYSPAPERLENGTH,
  SVI_PHYSPAPERWIDTH,
  SVI_FONTHEIGHT,
  SVI_FONTWIDTH,
  SVI_FONTMAXWIDTH,
  SVI_FONTBOLD,
  SVI_FONTITALIC,
  SVI_FONTUNDERLINE,
  SVI_FONTSTRIKETHRU,
  SVI_CURRENTFONTID,
  SVI_TEXTYRES,
  SVI_TEXTXRES,
  SVI_GRAPHICSYRES,
  SVI_GRAPHICSXRES,
  SVI_ROP3,
  SVI_REDVALUE,
  SVI_GREENVALUE,
  SVI_BLUEVALUE,
  SVI_PALETTEINDEXTOPROGRAM,
  SVI_CURRENTPALETTEINDEX,
  SVI_PATTERNBRUSH_TYPE,
  SVI_PATTERNBRUSH_ID,
  SVI_PATTERNBRUSH_SIZE,
  SVI_CURSORORIGINX,
  SVI_CURSORORIGINY,
  SVI_PAGENUMBER,
  SVI_MAX
} STDVARIABLEINDEX;

typedef PVOID PDEVOEM;
typedef struct _DEVOBJ *PDEVOBJ;

/* The Unidrv functions that a rendering plug-in calls (pDrvProcs). The
 * DDK builds with __stdcall as the default, so they are APIENTRY. */
typedef struct _DRVPROCS {
  DWORD (APIENTRY *DrvWriteSpoolBuf)(PDEVOBJ pdevobj, PVOID pBuffer,
                                     DWORD cbSize);
  INT (APIENTRY *DrvXMoveTo)(PDEVOBJ pdevobj, INT x, DWORD dwFlags);
  INT (APIENTRY *DrvYMoveTo)(PDEVOBJ pdevobj, INT y, DWORD dwFlags);
  BOOL (APIENTRY *DrvGetDriverSetting)(PVOID pdriverobj, PCSTR Feature,
                                       PVOID pOutput, DWORD cbSize,
                                       PDWORD pcbNeeded,
                                       PDWORD pdwOptionsReturned);
  BOOL (APIENTRY *BGetStandardVariable)(PDEVOBJ pdevobj, DWORD dwIndex,
                                        PVOID pBuffer, DWORD cbSize,
                                        PDWORD pcbNeeded);
  BOOL (APIENTRY *DrvUnidriverTextOut)(SURFOBJ *pso, STROBJ *pstro,
                                       FONTOBJ *pfo, CLIPOBJ *pco,
                                       RECTL *prclExtra, RECTL *prclOpaque,
                                       BRUSHOBJ *pboFore,
                                       BRUSHOBJ *pboOpaque,
                                       POINTL *pptlBrushOrg, MIX mix);
  DWORD (APIENTRY *DrvWriteAbortBuf)(PDEVOBJ pdevobj, PVOID pBuffer,
                                     DWORD cbSize, DWORD dwWait);
} DRVPROCS, *PDRVPROCS;

/* The driver's object of a device: the first argument of the rendering
 * plug-in's functions. */
typedef struct _DEVOBJ {
  DWORD dwSize;
  PDEVOEM pdevOEM;
  HANDLE hEngine;
  HANDLE hPrinter;
  HANDLE hOEM;
  PDEVMODEW pPublicDM;
  PVOID pOEMDM;
  PDRVPROCS pDrvProcs;
} DEVOBJ;

/* The dwFlags of DrvXMoveTo and DrvYMoveTo. */
#define MV_UPDATE       0x0001
#define MV_RELATIVE     0x0002
#define MV_GRAPHICS     0x0004
#define MV_PHYSICAL     0x0008
#define MV_SENDXMOVECMD 0x0010
#define MV_SENDYMOVECMD 0x0020

/* The parameters of OEMImageProcessing. */
typedef struct _IPPARAMS {
  DWORD dwSize;
  POINT ptOffset;
  PSTR pHalftoneOption;
  BOOL bBanding;
  BOOL bBlankBand;
} IPPARAMS, *PIPPARAMS;

/* The memory that a plug-in needs (OEMMemoryUsage). */
typedef struct _OEMMEMORYUSAGE {
  DWORD dwFixedMemoryUsage;
  DWORD dwPercentMemoryUsage;
  DWORD dwMaxBandSize;
} OEMMEMORYUSAGE, *POEMMEMORYUSAGE;

typedef struct _UNIFONTOBJ *PUNIFONTOBJ;
/* Get information about a font (UFO_GETINFO_*). */
typedef BOOL (APIENTRY *PFNGETINFO)(PUNIFONTOBJ pUFObj, DWORD dwInfoID,
                                    PVOID pData, DWORD dwDataSize,
                                    PDWORD pcbNeeded);

/* A font of Unidrv, for a font plug-in. */
typedef struct _UNIFONTOBJ {
  ULONG ulFontID;
  DWORD dwFlags;
  IFIMETRICS *pIFIMetrics;
  PFNGETINFO pfnGetInfo;
} UNIFONTOBJ;

#define UFOFLAG_TTFONT              0x00000001
#define UFOFLAG_TTDOWNLOAD_BITMAP   0x00000002
#define UFOFLAG_TTDOWNLOAD_TTOUTLINE 0x00000004
#define UFOFLAG_TTOUTLINE_BOLD_SIM  0x00000008
#define UFOFLAG_TTOUTLINE_ITALIC_SIM 0x00000010
#define UFOFLAG_TTOUTLINE_VERTICAL  0x00000020
#define UFOFLAG_TTSUBSTITUTED       0x00000040

/* The dwInfoID of pfnGetInfo. */
#define UFO_GETINFO_FONTOBJ     1
#define UFO_GETINFO_GLYPHSTRING 2
#define UFO_GETINFO_GLYPHBITMAP 3
#define UFO_GETINFO_GLYPHWIDTH  4
#define UFO_GETINFO_MEMORY      5
#define UFO_GETINFO_STDVARIABLE 6

typedef struct _GETINFO_FONTOBJ {
  DWORD dwSize;
  FONTOBJ *pFontObj;
} GETINFO_FONTOBJ, *PGETINFO_FONTOBJ;

typedef struct _GETINFO_GLYPHSTRING {
  DWORD dwSize;
  DWORD dwCount;
  DWORD dwTypeIn;
  PVOID pGlyphIn;
  DWORD dwTypeOut;
  PVOID pGlyphOut;
  DWORD dwGlyphOutSize;
} GETINFO_GLYPHSTRING, *PGETINFO_GLYPHSTRING;

/* dwTypeIn and dwTypeOut. */
#define TYPE_UNICODE     1
#define TYPE_TRANSDATA   2
#define TYPE_GLYPHHANDLE 3
#define TYPE_GLYPHID     4

typedef struct _GETINFO_GLYPHBITMAP {
  DWORD dwSize;
  HGLYPH hGlyph;
  GLYPHDATA *pGlyphData;
} GETINFO_GLYPHBITMAP, *PGETINFO_GLYPHBITMAP;

typedef struct _GETINFO_GLYPHWIDTH {
  DWORD dwSize;
  DWORD dwType;
  DWORD dwCount;
  PVOID pGlyph;
  PLONG plWidth;
} GETINFO_GLYPHWIDTH, *PGETINFO_GLYPHWIDTH;

typedef struct _GETINFO_MEMORY {
  DWORD dwSize;
  DWORD dwRemainingMemory;
} GETINFO_MEMORY, *PGETINFO_MEMROY;

typedef struct _GETINFO_STDVAR {
  DWORD dwSize;
  DWORD dwNumOfVariable;
  struct {
    DWORD dwStdVarID;
    LONG lStdVariable;
  } StdVar[1];
} GETINFO_STDVAR, *PGETINFO_STDVAR;

/* The dwStdVarID of GETINFO_STDVAR. */
#define FNT_INFO_PRINTDIRINCCDEGREES 0
#define FNT_INFO_GRAYPERCENTAGE      1
#define FNT_INFO_NEXTFONTID          2
#define FNT_INFO_NEXTGLYPH           3
#define FNT_INFO_FONTHEIGHT          4
#define FNT_INFO_FONTWIDTH           5
#define FNT_INFO_FONTBOLD            6
#define FNT_INFO_FONTITALIC          7
#define FNT_INFO_FONTUNDERLINE       8
#define FNT_INFO_FONTSTRIKETHRU      9
#define FNT_INFO_CURRENTFONTID       10
#define FNT_INFO_TEXTYRES            11
#define FNT_INFO_TEXTXRES            12
#define FNT_INFO_FONTMAXWIDTH        13
#define FNT_INFO_MAX                 14

/* The return values of OEMTTDownloadMethod. */
#define TTDOWNLOAD_DONTCARE  0
#define TTDOWNLOAD_GRAPHICS  1
#define TTDOWNLOAD_BITMAP    2
#define TTDOWNLOAD_TTOUTLINE 3

/* A printer command of a GPD file. */
typedef struct {
  DWORD dwCount;
  PBYTE pubCommand;
} FINVOCATION, *PFINVOCATION;

/* The dwInfoIndex of OEMTTYGetInfo. */
#define OEMTTY_INFO_MARGINS  1
#define OEMTTY_INFO_CODEPAGE 2
#define OEMTTY_INFO_NUM_UFMS 3
#define OEMTTY_INFO_UFM_IDS  4

/* The types of PDEV settings that a plug-in can set in Unidrv. */
#define PDEV_ADJUST_PAPER_MARGIN_TYPE 1
#define PDEV_HOSTFONT_ENABLED_TYPE    2
#define PDEV_USE_TRUE_COLOR_TYPE      3

typedef struct _PDEV_ADJUST_PAPER_MARGIN {
  RECTL rcImageableArea;
} PDEV_ADJUST_PAPER_MARGIN;

typedef struct _PDEV_HOSTFONT_ENABLED {
  BOOL bHostfontEnabled;
} PDEV_HOSTFONT_ENABLED;

typedef struct _PDEV_USE_TRUE_COLOR {
  BOOL bUseTrueColor;
} PDEV_USE_TRUE_COLOR;

/* The print features that a PostScript plug-in simulates. */
typedef struct _SIMULATE_CAPS_1 {
  DWORD dwLevel;
  DWORD dwPageOrderFlags;
  DWORD dwNumberOfCopies;
  DWORD dwCollate;
  DWORD dwNupOptions;
} SIMULATE_CAPS_1, *PSIMULATE_CAPS_1;

/* The driver functions that a UI plug-in calls. */
typedef BOOL (APIENTRY *PFN_DrvGetDriverSetting)(PVOID pdriverobj,
    PCSTR Feature, PVOID pOutput, DWORD cbSize, PDWORD pcbNeeded,
    PDWORD pdwOptionsReturned);
typedef BOOL (APIENTRY *PFN_DrvUpdateUISetting)(PVOID pdriverobj,
    PVOID pOptItem, DWORD dwPreviousSelection, DWORD dwMode);

typedef struct _OEMUIPROCS {
  PFN_DrvGetDriverSetting DrvGetDriverSetting;
  PFN_DrvUpdateUISetting DrvUpdateUISetting;
} OEMUIPROCS, *POEMUIPROCS;

typedef struct _OEMUIOBJ {
  DWORD cbSize;
  POEMUIPROCS pOemUIProcs;
} OEMUIOBJ, *POEMUIOBJ;

struct _OEMCUIPPARAM;
/* The callback of a UI plug-in's own OPTITEMs. */
typedef LONG (APIENTRY *OEMCUIPCALLBACK)(PCPSUICBPARAM pCallbackParam,
                                         struct _OEMCUIPPARAM *pOEMUIParam);

/* The parameters of OEMCommonUIProp. */
typedef struct _OEMCUIPPARAM {
  DWORD cbSize;
  POEMUIOBJ poemuiobj;
  HANDLE hPrinter;
  PWSTR pPrinterName;
  HANDLE hModule;
  HANDLE hOEMHeap;
  PDEVMODEW pPublicDM;
  PVOID pOEMDM;
  DWORD dwFlags;
  POPTITEM pDrvOptItems;
  DWORD cDrvOptItems;
  POPTITEM pOEMOptItems;
  DWORD cOEMOptItems;
  PVOID pOEMUserData;
  OEMCUIPCALLBACK OEMCUIPCallback;
} OEMCUIPPARAM, *POEMCUIPPARAM;

/* The dwMode of OEMCommonUIProp. */
#define OEMCUIP_DOCPROP 1
#define OEMCUIP_PRNPROP 2

/* The parameters of OEMDocumentPropertySheets and
 * OEMDevicePropertySheets. */
typedef struct _OEMUIPSPARAM {
  DWORD cbSize;
  POEMUIOBJ poemuiobj;
  HANDLE hPrinter;
  PWSTR pPrinterName;
  HANDLE hModule;
  HANDLE hOEMHeap;
  PDEVMODEW pPublicDM;
  PVOID pOEMDM;
  PVOID pOEMUserData;
  DWORD dwFlags;
  PVOID pOemEntry;
} OEMUIPSPARAM, *POEMUIPSPARAM;

/* The flags and results of IPrintCoreUI2::SetOptions. */
#define SETOPTIONS_FLAG_RESOLVE_CONFLICT     0x00000001
#define SETOPTIONS_FLAG_KEEP_CONFLICT        0x00000002
#define SETOPTIONS_RESULT_NO_CONFLICT        0
#define SETOPTIONS_RESULT_CONFLICT_RESOLVED  1
#define SETOPTIONS_RESULT_CONFLICT_REMAINED  2

/* The data types of the attributes of IPrintCoreUI2::GetFeatureAttribute
 * and the others. */
typedef enum _EATTRIBUTE_DATATYPE {
  kADT_UNKNOWN,
  kADT_BOOL,
  kADT_INT,
  kADT_LONG,
  kADT_DWORD,
  kADT_ASCII,
  kADT_UNICODE,
  kADT_BINARY,
  kADT_SIZE,
  kADT_RECT,
  kADT_CUSTOMSIZEPARAMS
} EATTRIBUTE_DATATYPE;

/* One parameter of a PostScript custom page size. */
typedef struct _CUSTOMSIZEPARAM {
  LONG dwOrder;
  LONG lMinVal;
  LONG lMaxVal;
} CUSTOMSIZEPARAM, *PCUSTOMSIZEPARAM;

#define CUSTOMPARAM_WIDTH       0
#define CUSTOMPARAM_HEIGHT      1
#define CUSTOMPARAM_WIDTHOFFSET 2
#define CUSTOMPARAM_HEIGHTOFFSET 3
#define CUSTOMPARAM_ORIENTATION 4
#define CUSTOMPARAM_MAX         5

/* The functions that a DLL (not COM) plug-in exports. */

/* Gives the signature or the interface version of the plug-in. */
BOOL APIENTRY OEMGetInfo(DWORD dwMode, PVOID pBuffer, DWORD cbSize,
                         PDWORD pcbNeeded);
/* Makes, converts or checks the private DEVMODE part of the plug-in. */
BOOL APIENTRY OEMDevMode(DWORD dwMode, POEMDMPARAM pOemDMParam);

#ifdef __cplusplus
}
#endif

#endif /* _PRINTOEM_ */
