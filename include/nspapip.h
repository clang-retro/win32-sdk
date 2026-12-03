/*
 * <nspapip.h>: the interface between wsock32.dll and an old (Windows NT
 * 3.5 style) name space provider DLL. The provider exports
 * NPLoadNameSpaces, which gives wsock32.dll a table of its functions.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _NSPAPIP_
#define _NSPAPIP_

#include <windows.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The indexes of alpfnFunctions. */
#define NSPAPI_GET_ADDRESS_BY_NAME 0x00000000
#define NSPAPI_GET_SERVICE         0x00000001
#define NSPAPI_SET_SERVICE         0x00000002

typedef DWORD (*LPFN_NSPAPI)(VOID);

/* One name space of a provider and its functions. */
typedef struct _NS_ROUTINE {
  DWORD dwFunctionCount;
  LPFN_NSPAPI *alpfnFunctions;
  DWORD dwNameSpace;
  DWORD dwPriority;
} NS_ROUTINE, *PNS_ROUTINE, *LPNS_ROUTINE;

/* Fill nsrBuffer with the name spaces of the provider. Return their
 * number, or -1 on failure. */
INT APIENTRY NPLoadNameSpaces(LPDWORD lpdwVersion, LPNS_ROUTINE nsrBuffer,
                              LPDWORD lpdwBufferLength);
typedef INT (APIENTRY *LPFN_NPLOADNAMESPACES)(LPDWORD lpdwVersion,
                                              LPNS_ROUTINE nsrBuffer,
                                              LPDWORD lpdwBufferLength);

#ifdef __cplusplus
}
#endif

#endif /* _NSPAPIP_ */
