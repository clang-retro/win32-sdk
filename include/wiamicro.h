/*
 * <wiamicro.h>: the interface of a WIA scanner microdriver. A scanner
 * microdriver is a DLL that exports MicroEntry, Scan and SetPixelWindow.
 * The Microsoft WIA flatbed driver (WIAFBDRV) calls them to talk to the
 * scanner.
 *
 * The DDK builds these functions with __stdcall as the default calling
 * convention, so this file declares them with __stdcall.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _WIAMICRO_H_
#define _WIAMICRO_H_

#include <windows.h>
/* <scsiscan.h> gives the SCSI pass-through of CMD_SENDSCSICOMMAND. */
#if defined(__has_include)
#if __has_include(<scsiscan.h>)
#include <scsiscan.h>
#endif
#endif

#include <pshpack8.h>

#ifdef __cplusplus
extern "C" {
#endif

#define WIAMICRO_API __declspec(dllexport)

/* The sizes of the arrays. */
#define MAX_IO_HANDLES 16
#define MAX_RESERVED   4
#define MAX_ANSI_CHAR  255

/* The bus of the scanner. */
#define BUS_TYPE_SCSI     200
#define BUS_TYPE_USB      201
#define BUS_TYPE_PARALLEL 202
#define BUS_TYPE_FIREWIRE 203

/* The lPhase of Scan. */
#define SCAN_FIRST    10
#define SCAN_NEXT     20
#define SCAN_FINISHED 30

/* The values of CMD_SETSCANMODE. */
#define SCANMODE_FINALSCAN   0
#define SCANMODE_PREVIEWSCAN 1

/* The commands of MicroEntry. */
#define CMD_INITIALIZE                100
#define CMD_UNINITIALIZE              101
#define CMD_SETXRESOLUTION            102
#define CMD_SETYRESOLUTION            103
#define CMD_SETCONTRAST               104
#define CMD_SETINTENSITY              105
#define CMD_SETDATATYPE               106
#define CMD_SETDITHER                 107
#define CMD_SETMIRROR                 108
#define CMD_SETNEGATIVE               109
#define CMD_SETTONEMAP                110
#define CMD_SETCOLORDITHER            111
#define CMD_SETMATRIX                 112
#define CMD_SETSPEED                  113
#define CMD_SETFILTER                 114
#define CMD_LOAD_ADF                  115
#define CMD_UNLOAD_ADF                116
#define CMD_GETADFAVAILABLE           117
#define CMD_GETADFOPEN                118
#define CMD_GETADFREADY               119
#define CMD_GETADFHASPAPER            120
#define CMD_GETADFSTATUS              121
#define CMD_GETADFUNLOADREADY         122
#define CMD_GETTPAAVAILABLE           123
#define CMD_GETTPAOPENED              124
#define CMD_TPAREADY                  125
#define CMD_SETLAMP                   126
#define CMD_SENDSCSICOMMAND           127
#define CMD_STI_DEVICERESET           128
#define CMD_STI_GETSTATUS             129
#define CMD_STI_DIAGNOSTIC            130
#define CMD_RESETSCANNER              131
#define CMD_GETCAPABILITIES           132
#define CMD_GET_INTERRUPT_EVENT       133
#define CMD_SETGSDNAME                134
#define CMD_SETSCANMODE               135
#define CMD_SETSTIDEVICEHKEY          136
#define CMD_GETSUPPORTEDFILEFORMATS   138
#define CMD_GETSUPPORTEDMEMORYFORMATS 139
#define CMD_SETFORMAT                 140

/* The SupportedDataTypes flags of SCANINFO. */
#define SUPPORT_COLOR     0x00000001
#define SUPPORT_BW        0x00000002
#define SUPPORT_GRAYSCALE 0x00000004

/* The status values of the ADF commands. */
#define MCRO_ERROR_GENERAL_ERROR     0
#define MCRO_STATUS_OK               1
#define MCRO_ERROR_PAPER_JAM         2
#define MCRO_ERROR_PAPER_PROBLEM     3
#define MCRO_ERROR_PAPER_EMPTY       4
#define MCRO_ERROR_OFFLINE           5
#define MCRO_ERROR_USER_INTERVENTION 6

/* The RawDataFormat of SCANINFO. */
#define WIA_PACKED_PIXEL 0
#define WIA_PLANAR       1

/* The RawPixelOrder of SCANINFO. */
#define WIA_ORDER_RGB 0
#define WIA_ORDER_BGR 1

/* The DataType of SCANINFO. */
#define WIA_DATA_THRESHOLD       0
#define WIA_DATA_DITHER          1
#define WIA_DATA_GRAYSCALE       2
#define WIA_DATA_COLOR           3
#define WIA_DATA_COLOR_THRESHOLD 4
#define WIA_DATA_COLOR_DITHER    5

/* A range of values. */
typedef struct _RANGEVALUE {
  LONG lMin;
  LONG lMax;
  LONG lStep;
} RANGEVALUE, *PRANGEVALUE;

/* The scan area, in pixels at the current resolution. */
typedef struct _SCANWINDOW {
  LONG xPos;
  LONG yPos;
  LONG xExtent;
  LONG yExtent;
} SCANWINDOW, *PSCANWINDOW;

/* The capabilities and the current settings of the scanner. */
typedef struct _SCANINFO {
  LONG ADF;
  LONG TPA;
  LONG Endorser;
  LONG OpticalXResolution;
  LONG OpticalYResolution;
  LONG BedWidth;   /* in 1/1000 inch */
  LONG BedHeight;  /* in 1/1000 inch */
  RANGEVALUE IntensityRange;
  RANGEVALUE ContrastRange;
  LONG SupportedCompressionType;
  LONG SupportedDataTypes;
  LONG WidthPixels;
  LONG WidthBytes;
  LONG Lines;
  LONG DataType;
  LONG PixelBits;
  LONG Intensity;
  LONG Contrast;
  LONG Xresolution;
  LONG Yresolution;
  SCANWINDOW Window;
  LONG DitherPattern;
  LONG Negative;
  LONG Mirror;
  LONG AutoBack;
  LONG ColorDitherPattern;
  LONG ToneMap;
  LONG Compression;
  LONG RawDataFormat;
  LONG RawPixelOrder;
  LONG bNeedDataAlignment;
  LONG DelayBetweenRead;
  LONG MaxBufferSize;
  HANDLE DeviceIOHandles[MAX_IO_HANDLES];
  LONG lReserved[MAX_RESERVED];
  VOID *pMicroDriverContext;
} SCANINFO, *PSCANINFO;

/* The value of a MicroEntry command. Each command uses some members. */
typedef struct VAL {
  LONG lVal;
  double dblVal;
  GUID *pGuid;
  PSCANINFO pScanInfo;
  HGLOBAL handle;
  WCHAR **ppButtonNames;
  HANDLE *pHandle;
  LONG lReserved;
  CHAR szVal[MAX_ANSI_CHAR];
} VAL, *PVAL;

/* Does a command (a CMD_ value). */
WIAMICRO_API HRESULT __stdcall MicroEntry(LONG lCommand, PVAL pValue);

/* Reads scan data. lPhase is SCAN_FIRST, SCAN_NEXT or SCAN_FINISHED. */
WIAMICRO_API HRESULT __stdcall Scan(PSCANINFO pScanInfo, LONG lPhase,
                                    PBYTE pBuffer, LONG lLength,
                                    LONG *plReceived);

/* Sets the scan area. */
WIAMICRO_API HRESULT __stdcall SetPixelWindow(PSCANINFO pScanInfo, LONG x,
                                              LONG y, LONG xExtent,
                                              LONG yExtent);

#ifdef __cplusplus
}
#endif

#include <poppack.h>

#endif /* _WIAMICRO_H_ */
