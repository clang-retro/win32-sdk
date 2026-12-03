/*
 * Functions for <winbase.h>: the WinTrust functions of the NT 4.0 SDK, and
 * the kernel32.dll and advapi32.dll functions of the XP SDK that mingw-w64
 * does not declare.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh includes this
 * file at the end of <winbase.h>. docs/completeness.md tells which functions
 * the Win32 SDKs declare and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_WINBASE_EXT_H
#define _RETRO_WINBASE_EXT_H

#ifdef __cplusplus
extern "C" {
#endif

struct _WIN_CERTIFICATE;
struct _GUID;
/* Adds a certificate to the certificate store of the system. */
WINBOOL WINAPI WinSubmitCertificate(struct _WIN_CERTIFICATE *lpCertificate);
/* Loads the trust provider of an action. */
WINBOOL WINAPI WinLoadTrustProvider(struct _GUID *ActionID);

#if _WIN32_WINNT >= 0x0501
/* Gives the type of a name of the local computer (EnumerateLocalComputerNames). */
#ifndef _RETRO_COMPUTER_NAME_TYPE
#define _RETRO_COMPUTER_NAME_TYPE
typedef enum _COMPUTER_NAME_TYPE {
  PrimaryComputerName,
  AlternateComputerNames,
  AllComputerNames,
  ComputerNameTypeMax
} COMPUTER_NAME_TYPE;
#endif

/* Adds an alternate NetBIOS or DNS name for the local computer. */
DWORD WINAPI AddLocalAlternateComputerNameA(LPCSTR lpDnsFQHostname, ULONG ulFlags);
/* Adds an alternate NetBIOS or DNS name for the local computer. */
DWORD WINAPI AddLocalAlternateComputerNameW(LPCWSTR lpDnsFQHostname, ULONG ulFlags);
/* Removes an alternate name of the local computer. */
DWORD WINAPI RemoveLocalAlternateComputerNameA(LPCSTR lpAltDnsFQHostname, ULONG ulFlags);
/* Removes an alternate name of the local computer. */
DWORD WINAPI RemoveLocalAlternateComputerNameW(LPCWSTR lpAltDnsFQHostname, ULONG ulFlags);
/* Makes an alternate name the primary name of the local computer. */
DWORD WINAPI SetLocalPrimaryComputerNameA(LPCSTR lpAltDnsFQHostname, ULONG ulFlags);
/* Makes an alternate name the primary name of the local computer. */
DWORD WINAPI SetLocalPrimaryComputerNameW(LPCWSTR lpAltDnsFQHostname, ULONG ulFlags);
/* Gets the names of the local computer, as a list of strings. */
DWORD WINAPI EnumerateLocalComputerNamesA(COMPUTER_NAME_TYPE NameType, ULONG ulFlags, LPSTR lpDnsFQHostname, LPDWORD nSize);
/* Gets the names of the local computer, as a list of strings. */
DWORD WINAPI EnumerateLocalComputerNamesW(COMPUTER_NAME_TYPE NameType, ULONG ulFlags, LPWSTR lpDnsFQHostname, LPDWORD nSize);
#ifdef UNICODE
#define AddLocalAlternateComputerName AddLocalAlternateComputerNameW
#define RemoveLocalAlternateComputerName RemoveLocalAlternateComputerNameW
#define SetLocalPrimaryComputerName SetLocalPrimaryComputerNameW
#define EnumerateLocalComputerNames EnumerateLocalComputerNamesW
#else
#define AddLocalAlternateComputerName AddLocalAlternateComputerNameA
#define RemoveLocalAlternateComputerName RemoveLocalAlternateComputerNameA
#define SetLocalPrimaryComputerName SetLocalPrimaryComputerNameA
#define EnumerateLocalComputerNames EnumerateLocalComputerNamesA
#endif

/* Gets the processor mask of a NUMA node. */
WINBOOL WINAPI GetNumaProcessorMap(UCHAR Node, PULONGLONG ProcessorMask, PULONG ProcessorCount);
/* Gets the free memory of a NUMA node. */
WINBOOL WINAPI GetNumaAvailableMemory(UCHAR Node, PULONGLONG AvailableBytes, PULONG Reserved);
/* Gives the NUMA node of each page of an address range. */
WINBOOL WINAPI NumaVirtualQueryNode(ULONG NumberOfRanges, PULONG_PTR RangeList, PULONG_PTR VirtualPageAndNode, SIZE_T MaximumOutputLength);
/* Waits for an object, with a callback and the flags of a thread pool wait. */
HANDLE WINAPI RegisterWaitForSingleObjectEx(HANDLE hObject, WAITORTIMERCALLBACK Callback, PVOID Context, ULONG dwMilliseconds, ULONG dwFlags);
/* Changes a self-relative security descriptor to an absolute one, in place. */
WINBOOL WINAPI MakeAbsoluteSD2(PSECURITY_DESCRIPTOR pSelfRelativeSecurityDescriptor, LPDWORD lpdwBufferSize);
#endif

#ifdef __cplusplus
}
#endif

/* The isolation-aware wrappers, when ISOLATION_AWARE_ENABLED is 1. */
#include <winbase.inl>

#endif
