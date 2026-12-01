/*
 * <lsapi.h>: the License Service API (LSAPI 1.1) of lsapi32.dll, as the
 * NT 4.0 SDK has it. A program asks a license system for license units
 * with LSRequest, renews them with LSUpdate and gives them back with
 * LSRelease.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh copies this
 * file into the sysroot. docs/completeness.md tells which headers the
 * Win32 SDKs have and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef LSAPI_H
#define LSAPI_H

#include <windows.h>

#ifdef __cplusplus
extern "C" {
#endif

#define LS_API_ENTRY WINAPI

/* The status codes. */
#define LS_SUCCESS                   ((LS_STATUS_CODE)0x00000000)
#define LS_BAD_HANDLE                ((LS_STATUS_CODE)0xC0001001)
#define LS_INSUFFICIENT_UNITS        ((LS_STATUS_CODE)0xC0001002)
#define LS_SYSTEM_UNAVAILABLE        ((LS_STATUS_CODE)0xC0001003)
#define LS_LICENSE_TERMINATED        ((LS_STATUS_CODE)0xC0001004)
#define LS_AUTHORIZATION_UNAVAILABLE ((LS_STATUS_CODE)0xC0001005)
#define LS_LICENSE_UNAVAILABLE       ((LS_STATUS_CODE)0xC0001006)
#define LS_RESOURCES_UNAVAILABLE     ((LS_STATUS_CODE)0xC0001007)
#define LS_NETWORK_UNAVAILABLE       ((LS_STATUS_CODE)0xC0001008)
#define LS_TEXT_UNAVAILABLE          ((LS_STATUS_CODE)0x80001009)
#define LS_UNKNOWN_STATUS            ((LS_STATUS_CODE)0xC000100A)
#define LS_BAD_INDEX                 ((LS_STATUS_CODE)0xC000100B)
#define LS_LICENSE_EXPIRED           ((LS_STATUS_CODE)0x8000100C)
#define LS_BUFFER_TOO_SMALL          ((LS_STATUS_CODE)0xC000100D)
#define LS_BAD_ARG                   ((LS_STATUS_CODE)0xC000100E)
#define LS_NO_USERNAME               ((LS_STATUS_CODE)0xC0002000)
#define LS_SYSTEM_ERROR              ((LS_STATUS_CODE)0xC0002001)
#define LS_SYSTEM_INIT_FAILED        ((LS_STATUS_CODE)0xC0002002)
#define LS_INTERNAL_ERROR            ((LS_STATUS_CODE)0xC0002002)

typedef unsigned long LS_STATUS_CODE;
typedef unsigned long LS_HANDLE;
typedef char LS_STR;
typedef unsigned long LS_ULONG;
typedef long LS_LONG;
typedef void LS_VOID;

/* A 128-bit message digest. */
typedef struct {
  LS_STR MessageDigest[16];
} LS_MSG_DIGEST;

/* The data of a challenge. */
typedef struct {
  LS_ULONG SecretIndex;
  LS_ULONG Random;
  LS_MSG_DIGEST MsgDigest;
} LS_CHALLDATA;

/* A challenge, which lets a program make sure that the license system
   is genuine. */
typedef struct {
  LS_ULONG Protocol;
  LS_ULONG Size;
  LS_CHALLDATA ChallengeData;
} LS_CHALLENGE;

#define LS_DEFAULT_UNITS ((LS_ULONG)0xFFFFFFFF)
#define LS_ANY ((LS_STR *)"")
#define LS_USE_LAST ((LS_ULONG)0x0800FFFF)

/* The Information values of LSQuery. */
#define LS_INFO_NONE       ((LS_ULONG)0)
#define LS_INFO_SYSTEM     ((LS_ULONG)1)
#define LS_INFO_DATA       ((LS_ULONG)2)
#define LS_UPDATE_PERIOD   ((LS_ULONG)3)
#define LS_LICENSE_CONTEXT ((LS_ULONG)4)

/* The challenge protocols. */
#define LS_BASIC_PROTOCOL       ((LS_ULONG)0x00000001)
#define LS_SQRT_PROTOCOL        ((LS_ULONG)0x00000002)
#define LS_OUT_OF_BAND_PROTOCOL ((LS_ULONG)0xFFFFFFFF)

#define LS_NULL ((LS_VOID *)NULL)
#define LS_MAX_PROVIDER_NAME 255
#define LS_NO_RECOMMENDATION ((LS_ULONG)0xFFFFFFFF)

/* Requests license units for a product. */
LS_STATUS_CODE LS_API_ENTRY LSRequest(LS_STR *LicenseSystem,
    LS_STR *PublisherName, LS_STR *ProductName, LS_STR *Version,
    LS_ULONG TotUnitsReserved, LS_STR *LogComment, LS_CHALLENGE *Challenge,
    LS_ULONG *TotUnitsGranted, LS_HANDLE *LicenseHandle);
/* Gives back the license units of a handle. */
LS_STATUS_CODE LS_API_ENTRY LSRelease(LS_HANDLE LicenseHandle,
    LS_ULONG TotUnitsConsumed, LS_STR *LogComment);
/* Renews the license units of a handle. */
LS_STATUS_CODE LS_API_ENTRY LSUpdate(LS_HANDLE LicenseHandle,
    LS_ULONG TotUnitsConsumed, LS_ULONG TotUnitsReserved,
    LS_STR *LogComment, LS_CHALLENGE *Challenge,
    LS_ULONG *TotUnitsGranted);
/* Gets the text of a status code. */
LS_STATUS_CODE LS_API_ENTRY LSGetMessage(LS_HANDLE LicenseHandle,
    LS_STATUS_CODE Value, LS_STR *Buffer, LS_ULONG BufferSize);
/* Gets information about a license. */
LS_STATUS_CODE LS_API_ENTRY LSQuery(LS_HANDLE LicenseHandle,
    LS_ULONG Information, LS_VOID *InfoBuffer, LS_ULONG BufferSize,
    LS_ULONG *ActualBufferSize);
/* Gets the name of the license system at an index. */
LS_STATUS_CODE LS_API_ENTRY LSEnumProviders(LS_ULONG Index, LS_STR *Buffer);
/* Releases the resources of a handle. */
LS_VOID LS_API_ENTRY LSFreeHandle(LS_HANDLE LicenseHandle);
/* Installs a license system provider. */
LS_STATUS_CODE LS_API_ENTRY LSInstall(LS_STR *ProviderPath);

/* The license types of LSLicenseUnitsSet. */
typedef DWORD LS_LICENSE_TYPE;
#define LS_LICENSE_TYPE_NODE   0
#define LS_LICENSE_TYPE_USER   1
#define LS_LICENSE_TYPE_SERVER 2

/* Sets the number of license units of a product. */
LS_STATUS_CODE LS_API_ENTRY LSLicenseUnitsSet(LS_STR *LicenseSystem,
    LS_STR *PublisherName, LS_STR *ProductName, LS_STR *Version,
    LS_LICENSE_TYPE LicenseType, LS_STR *UserName, LS_ULONG NumUnits,
    LS_ULONG NumSecrets, LS_ULONG *Secrets);
/* Gets the number of license units of a product. */
LS_STATUS_CODE LS_API_ENTRY LSLicenseUnitsGet(LS_STR *LicenseSystem,
    LS_STR *PublisherName, LS_STR *ProductName, LS_STR *Version,
    LS_STR *UserName, LS_ULONG *NumUnits);

#ifdef __cplusplus
}
#endif

#endif
