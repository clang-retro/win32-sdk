/*
 * <msacmdrv.h>: the interface between msacm32.dll and an audio
 * compression manager (ACM) driver. An ACM driver is an installable
 * driver (DriverProc) that converts or filters wave data. The ACM sends
 * it the ACMDM_* messages with the structures below.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _INC_ACMDRV
#define _INC_ACMDRV

#include <windows.h>
#include <mmsystem.h>
#include <mmreg.h>
#include <msacm.h>

#ifdef __cplusplus
extern "C" {
#endif

#include <pshpack1.h>

/* The version of the ACM, of a driver: major, minor and build numbers. */
#ifndef MAKE_ACM_VERSION
#define MAKE_ACM_VERSION(mjr, mnr, bld) \
  (((LONG)(mjr) << 24) | ((LONG)(mnr) << 16) | ((LONG)(bld)))
#endif

/* The ACMDM_* messages. ACMDM_BASE, ACMDM_USER and ACMDM_DRIVER_ABOUT are
 * in <msacm.h>. */
#define ACMDM_DRIVER_NOTIFY             (ACMDM_BASE + 1)
#define ACMDM_DRIVER_DETAILS            (ACMDM_BASE + 10)
#define ACMDM_HARDWARE_WAVE_CAPS_INPUT  (ACMDM_BASE + 20)
#define ACMDM_HARDWARE_WAVE_CAPS_OUTPUT (ACMDM_BASE + 21)
#define ACMDM_FORMATTAG_DETAILS         (ACMDM_BASE + 25)
#define ACMDM_FORMAT_DETAILS            (ACMDM_BASE + 26)
#define ACMDM_FORMAT_SUGGEST            (ACMDM_BASE + 27)
#define ACMDM_FILTERTAG_DETAILS         (ACMDM_BASE + 50)
#define ACMDM_FILTER_DETAILS            (ACMDM_BASE + 51)
#define ACMDM_STREAM_OPEN               (ACMDM_BASE + 76)
#define ACMDM_STREAM_CLOSE              (ACMDM_BASE + 77)
#define ACMDM_STREAM_SIZE               (ACMDM_BASE + 78)
#define ACMDM_STREAM_CONVERT            (ACMDM_BASE + 79)
#define ACMDM_STREAM_RESET              (ACMDM_BASE + 80)
#define ACMDM_STREAM_PREPARE            (ACMDM_BASE + 81)
#define ACMDM_STREAM_UNPREPARE          (ACMDM_BASE + 82)
#define ACMDM_STREAM_UPDATE             (ACMDM_BASE + 83)

/* The open description of a driver instance (lParam2 of DRV_OPEN). */
typedef struct {
  DWORD cbStruct;
  FOURCC fccType;
  FOURCC fccComp;
  DWORD dwVersion;
  DWORD dwFlags;
  DWORD dwError;
  LPCSTR pszSectionName;
  LPCSTR pszAliasName;
  DWORD dnDevNode;
} ACMDRVOPENDESCA, *PACMDRVOPENDESCA, FAR *LPACMDRVOPENDESCA;

typedef struct {
  DWORD cbStruct;
  FOURCC fccType;
  FOURCC fccComp;
  DWORD dwVersion;
  DWORD dwFlags;
  DWORD dwError;
  LPCWSTR pszSectionName;
  LPCWSTR pszAliasName;
  DWORD dnDevNode;
} ACMDRVOPENDESCW, *PACMDRVOPENDESCW, FAR *LPACMDRVOPENDESCW;

#ifdef UNICODE
typedef ACMDRVOPENDESCW ACMDRVOPENDESC;
typedef PACMDRVOPENDESCW PACMDRVOPENDESC;
typedef LPACMDRVOPENDESCW LPACMDRVOPENDESC;
#else
typedef ACMDRVOPENDESCA ACMDRVOPENDESC;
typedef PACMDRVOPENDESCA PACMDRVOPENDESC;
typedef LPACMDRVOPENDESCA LPACMDRVOPENDESC;
#endif

/* A conversion stream (ACMDM_STREAM_*). */
typedef struct {
  DWORD cbStruct;
  LPWAVEFORMATEX pwfxSrc;
  LPWAVEFORMATEX pwfxDst;
  LPWAVEFILTER pwfltr;
  DWORD_PTR dwCallback;
  DWORD_PTR dwInstance;
  DWORD fdwOpen;
  DWORD fdwDriver;
  DWORD_PTR dwDriver;
  HACMSTREAM has;
} ACMDRVSTREAMINSTANCE, *PACMDRVSTREAMINSTANCE, FAR *LPACMDRVSTREAMINSTANCE;

/* A buffer of a conversion stream: the driver's view of an
 * ACMSTREAMHEADER. */
typedef struct tACMDRVSTREAMHEADER FAR *LPACMDRVSTREAMHEADER;
typedef struct tACMDRVSTREAMHEADER {
  DWORD cbStruct;
  DWORD fdwStatus;
  DWORD_PTR dwUser;
  LPBYTE pbSrc;
  DWORD cbSrcLength;
  DWORD cbSrcLengthUsed;
  DWORD_PTR dwSrcUser;
  LPBYTE pbDst;
  DWORD cbDstLength;
  DWORD cbDstLengthUsed;
  DWORD_PTR dwDstUser;
  DWORD fdwConvert;
  LPACMDRVSTREAMHEADER padshNext;
  DWORD fdwDriver;
  DWORD_PTR dwDriver;
  DWORD fdwPrepared;
  DWORD_PTR dwPrepared;
  LPBYTE pbPreparedSrc;
  DWORD cbPreparedSrcLength;
  LPBYTE pbPreparedDst;
  DWORD cbPreparedDstLength;
} ACMDRVSTREAMHEADER, *PACMDRVSTREAMHEADER;

/* The input and the output of ACMDM_STREAM_SIZE. */
typedef struct {
  DWORD cbStruct;
  DWORD fdwSize;
  DWORD cbSrcLength;
  DWORD cbDstLength;
} ACMDRVSTREAMSIZE, *PACMDRVSTREAMSIZE, FAR *LPACMDRVSTREAMSIZE;

/* The input and the output of ACMDM_FORMAT_SUGGEST. */
typedef struct {
  DWORD cbStruct;
  DWORD fdwSuggest;
  LPWAVEFORMATEX pwfxSrc;
  DWORD cbwfxSrc;
  LPWAVEFORMATEX pwfxDst;
  DWORD cbwfxDst;
} ACMDRVFORMATSUGGEST, *PACMDRVFORMATSUGGEST, FAR *LPACMDRVFORMATSUGGEST;

#include <poppack.h>

#ifdef __cplusplus
}
#endif

#endif /* _INC_ACMDRV */
