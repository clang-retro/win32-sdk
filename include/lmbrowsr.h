/*
 * <lmbrowsr.h>: the internal functions of the Computer Browser service in
 * netapi32.dll, as the NT 3.51 and NT 4.0 SDKs have them. The Server and
 * Netlogon services use these functions.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh copies this
 * file into the sysroot. docs/completeness.md tells which headers the
 * Win32 SDKs have and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _LMBROWSR_
#define _LMBROWSR_

#include <windows.h>
#include <lmcons.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The statistics of the browser. */
typedef struct _BROWSER_STATISTICS {
  LARGE_INTEGER StatisticsStartTime;
  LARGE_INTEGER NumberOfServerAnnouncements;
  LARGE_INTEGER NumberOfDomainAnnouncements;
  ULONG NumberOfElectionPackets;
  ULONG NumberOfMailslotWrites;
  ULONG NumberOfGetBrowserServerListRequests;
  ULONG NumberOfServerEnumerations;
  ULONG NumberOfDomainEnumerations;
  ULONG NumberOfOtherEnumerations;
  ULONG NumberOfMissedServerAnnouncements;
  ULONG NumberOfMissedMailslotDatagrams;
  ULONG NumberOfMissedGetBrowserServerListRequests;
  ULONG NumberOfFailedServerAnnounceAllocations;
  ULONG NumberOfFailedMailslotAllocations;
  ULONG NumberOfFailedMailslotReceives;
  ULONG NumberOfFailedMailslotWrites;
  ULONG NumberOfFailedMailslotOpens;
  ULONG NumberOfDuplicateMasterAnnouncements;
  LARGE_INTEGER NumberOfIllegalDatagrams;
} BROWSER_STATISTICS, *PBROWSER_STATISTICS, *LPBROWSER_STATISTICS;

/* The statistics of the browser, level 100. */
typedef struct _BROWSER_STATISTICS_100 {
  LARGE_INTEGER StartTime;
  LARGE_INTEGER NumberOfServerAnnouncements;
  LARGE_INTEGER NumberOfDomainAnnouncements;
  ULONG NumberOfElectionPackets;
  ULONG NumberOfMailslotWrites;
  ULONG NumberOfGetBrowserServerListRequests;
  LARGE_INTEGER NumberOfIllegalDatagrams;
} BROWSER_STATISTICS_100, *PBROWSER_STATISTICS_100;

/* The statistics of the browser, level 101. */
typedef struct _BROWSER_STATISTICS_101 {
  LARGE_INTEGER StartTime;
  LARGE_INTEGER NumberOfServerAnnouncements;
  LARGE_INTEGER NumberOfDomainAnnouncements;
  ULONG NumberOfElectionPackets;
  ULONG NumberOfMailslotWrites;
  ULONG NumberOfGetBrowserServerListRequests;
  LARGE_INTEGER NumberOfIllegalDatagrams;
  ULONG NumberOfMissedServerAnnouncements;
  ULONG NumberOfMissedMailslotDatagrams;
  ULONG NumberOfMissedGetBrowserServerListRequests;
  ULONG NumberOfFailedServerAnnounceAllocations;
  ULONG NumberOfFailedMailslotAllocations;
  ULONG NumberOfFailedMailslotReceives;
  ULONG NumberOfFailedMailslotWrites;
  ULONG NumberOfFailedMailslotOpens;
  ULONG NumberOfDuplicateMasterAnnouncements;
} BROWSER_STATISTICS_101, *PBROWSER_STATISTICS_101;

/* A domain that the browser emulates. */
typedef struct _BROWSER_EMULATED_DOMAIN {
  LPWSTR DomainName;
  LPWSTR EmulatedServerName;
  DWORD Role;                  /* BROWSER_ROLE_* */
} BROWSER_EMULATED_DOMAIN, *PBROWSER_EMULATED_DOMAIN;

#define BROWSER_ROLE_PDC 0x1
#define BROWSER_ROLE_BDC 0x2

/* Lists the servers that the browser knows. */
NET_API_STATUS NET_API_FUNCTION I_BrowserServerEnum(LPCWSTR servername,
    LPCWSTR transport, LPCWSTR clientname, DWORD level, LPBYTE *bufptr,
    DWORD prefmaxlen, LPDWORD entriesread, LPDWORD totalentries,
    DWORD servertype, LPCWSTR domain, LPDWORD resume_handle);
/* Lists the servers that the browser knows, from a name on. */
NET_API_STATUS NET_API_FUNCTION I_BrowserServerEnumEx(LPCWSTR servername,
    LPCWSTR transport, LPCWSTR clientname, DWORD level, LPBYTE *bufptr,
    DWORD prefmaxlen, LPDWORD entriesread, LPDWORD totalentries,
    DWORD servertype, LPCWSTR domain, LPCWSTR FirstNameToReturn);
/* Gets the other domains that the browser announces. */
NET_API_STATUS NET_API_FUNCTION I_BrowserQueryOtherDomains(LPCWSTR servername,
    LPBYTE *bufptr, LPDWORD entriesread, LPDWORD totalentries);
/* Tells the browser that the Netlogon role changed. */
NET_API_STATUS NET_API_FUNCTION I_BrowserResetNetlogonState(LPCWSTR servername);
/* Sets the role of the browser for an emulated domain. */
NET_API_STATUS NET_API_FUNCTION I_BrowserSetNetlogonState(LPWSTR ServerName,
    LPWSTR DomainName, LPWSTR EmulatedServerName, DWORD Role);
/* Gets the domains that the browser emulates. */
NET_API_STATUS NET_API_FUNCTION I_BrowserQueryEmulatedDomains(LPWSTR ServerName,
    PBROWSER_EMULATED_DOMAIN *EmulatedDomains, LPDWORD EntriesRead);
/* Gets the statistics of the browser. */
NET_API_STATUS NET_API_FUNCTION I_BrowserQueryStatistics(LPCWSTR servername,
    LPBROWSER_STATISTICS *statistics);
/* Sets the statistics of the browser to zero. */
NET_API_STATUS NET_API_FUNCTION I_BrowserResetStatistics(LPCWSTR servername);
/* Lists the servers for the XACTSRV down-level server. */
WORD I_BrowserServerEnumForXactsrv(LPCWSTR TransportName, LPCWSTR ClientName,
    ULONG NtLevel, USHORT ClientLevel, PVOID Buffer, WORD BufferLength,
    DWORD PreferedMaximumLength, LPDWORD EntriesRead, LPDWORD TotalEntries,
    DWORD ServerType, LPCWSTR Domain, LPCWSTR FirstNameToReturn,
    PWORD Converter);
/* Sends a trace text to the debugger of the browser (checked builds). */
NET_API_STATUS NET_API_FUNCTION I_BrowserDebugTrace(PWCHAR Server,
    PCHAR Buffer);

#ifdef __cplusplus
}
#endif

#endif
