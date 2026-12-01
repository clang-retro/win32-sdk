/*
 * <nddeapi.h>: the Network DDE share functions of nddeapi.dll, as the NT
 * 3.51 and NT 4.0 SDKs have them. A DDE share lets a DDE client on one
 * computer talk to a DDE server on another computer.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh copies this
 * file into the sysroot. docs/completeness.md tells which headers the
 * Win32 SDKs have and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _INC_NDDEAPI
#define _INC_NDDEAPI

#include <windows.h>
#include <pshpack1.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef CNLEN
#define CNLEN 15
#define UNCLEN (CNLEN + 2)
#endif

/* The separators of the application and topic list of a share. */
#define SEP_CHAR ','
#define BAR_CHAR "|"
#define SEP_WCHAR L','
#define BAR_WCHAR L"|"

/* The return values of the functions. */
#define NDDE_NO_ERROR                0
#define NDDE_ACCESS_DENIED           1
#define NDDE_BUF_TOO_SMALL           2
#define NDDE_ERROR_MORE_DATA         3
#define NDDE_INVALID_SERVER          4
#define NDDE_INVALID_SHARE           5
#define NDDE_INVALID_PARAMETER       6
#define NDDE_INVALID_LEVEL           7
#define NDDE_INVALID_PASSWORD        8
#define NDDE_INVALID_ITEMNAME        9
#define NDDE_INVALID_TOPIC           10
#define NDDE_INTERNAL_ERROR          11
#define NDDE_OUT_OF_MEMORY           12
#define NDDE_INVALID_APPNAME         13
#define NDDE_NOT_IMPLEMENTED         14
#define NDDE_SHARE_ALREADY_EXIST     15
#define NDDE_SHARE_NOT_EXIST         16
#define NDDE_INVALID_FILENAME        17
#define NDDE_NOT_RUNNING             18
#define NDDE_INVALID_WINDOW          19
#define NDDE_INVALID_SESSION         20
#define NDDE_INVALID_ITEM_LIST       21
#define NDDE_SHARE_DATA_CORRUPTED    22
#define NDDE_REGISTRY_ERROR          23
#define NDDE_CANT_ACCESS_SERVER      24
#define NDDE_INVALID_SPECIAL_COMMAND 25
#define NDDE_INVALID_SECURITY_DESC   26
#define NDDE_TRUST_SHARE_FAIL        27

/* The maximum lengths of the names. */
#define MAX_NDDESHARENAME 256
#define MAX_DOMAINNAME    15
#define MAX_USERNAME      15
#define MAX_APPNAME       255
#define MAX_TOPICNAME     255
#define MAX_ITEMNAME      255

#define NDDEF_NOPASSWORDPROMPT 0x0001
#define NDDEF_NOCACHELOOKUP    0x0002
#define NDDEF_STRIP_NDDE       0x0004

/* A DDE share (level 2 of NDdeShareAdd and NDdeShareGetInfo). */
struct NDdeShareInfo_tag {
  LONG lRevision;
  LPTSTR lpszShareName;
  LONG lShareType;             /* SHARE_TYPE_* */
  LPTSTR lpszAppTopicList;     /* "old|new|static", each "app|topic" */
  LONG fSharedFlag;
  LONG fService;
  LONG fStartAppFlag;
  LONG nCmdShow;
  LONG qModifyId[2];
  LONG cNumItems;
  LPTSTR lpszItemList;
};
typedef struct NDdeShareInfo_tag NDDESHAREINFO;
typedef struct NDdeShareInfo_tag *PNDDESHAREINFO;

#define SHARE_TYPE_OLD    0x01
#define SHARE_TYPE_NEW    0x02
#define SHARE_TYPE_STATIC 0x04

/* Adds a share. */
UINT WINAPI NDdeShareAddA(LPSTR lpszServer, UINT nLevel,
    PSECURITY_DESCRIPTOR pSD, LPBYTE lpBuffer, DWORD cBufSize);
UINT WINAPI NDdeShareAddW(LPWSTR lpszServer, UINT nLevel,
    PSECURITY_DESCRIPTOR pSD, LPBYTE lpBuffer, DWORD cBufSize);
/* Removes a share. */
UINT WINAPI NDdeShareDelA(LPSTR lpszServer, LPSTR lpszShareName,
    UINT wReserved);
UINT WINAPI NDdeShareDelW(LPWSTR lpszServer, LPWSTR lpszShareName,
    UINT wReserved);
/* Gets the security descriptor of a share. */
UINT WINAPI NDdeGetShareSecurityA(LPSTR lpszServer, LPSTR lpszShareName,
    SECURITY_INFORMATION si, PSECURITY_DESCRIPTOR pSD, DWORD cbSD,
    LPDWORD lpcbsdRequired);
UINT WINAPI NDdeGetShareSecurityW(LPWSTR lpszServer, LPWSTR lpszShareName,
    SECURITY_INFORMATION si, PSECURITY_DESCRIPTOR pSD, DWORD cbSD,
    LPDWORD lpcbsdRequired);
/* Sets the security descriptor of a share. */
UINT WINAPI NDdeSetShareSecurityA(LPSTR lpszServer, LPSTR lpszShareName,
    SECURITY_INFORMATION si, PSECURITY_DESCRIPTOR pSD);
UINT WINAPI NDdeSetShareSecurityW(LPWSTR lpszServer, LPWSTR lpszShareName,
    SECURITY_INFORMATION si, PSECURITY_DESCRIPTOR pSD);
/* Lists the shares, as a list of names that ends with two nulls. */
UINT WINAPI NDdeShareEnumA(LPSTR lpszServer, UINT nLevel, LPBYTE lpBuffer,
    DWORD cBufSize, LPDWORD lpnEntriesRead, LPDWORD lpcbTotalAvailable);
UINT WINAPI NDdeShareEnumW(LPWSTR lpszServer, UINT nLevel, LPBYTE lpBuffer,
    DWORD cBufSize, LPDWORD lpnEntriesRead, LPDWORD lpcbTotalAvailable);
/* Gets information about a share. */
UINT WINAPI NDdeShareGetInfoA(LPSTR lpszServer, LPSTR lpszShareName,
    UINT nLevel, LPBYTE lpBuffer, DWORD cBufSize, LPDWORD lpnTotalAvailable,
    LPWORD lpnItems);
UINT WINAPI NDdeShareGetInfoW(LPWSTR lpszServer, LPWSTR lpszShareName,
    UINT nLevel, LPBYTE lpBuffer, DWORD cBufSize, LPDWORD lpnTotalAvailable,
    LPWORD lpnItems);
/* Changes information about a share. */
UINT WINAPI NDdeShareSetInfoA(LPSTR lpszServer, LPSTR lpszShareName,
    UINT nLevel, LPBYTE lpBuffer, DWORD cBufSize, WORD sParmNum);
UINT WINAPI NDdeShareSetInfoW(LPWSTR lpszServer, LPWSTR lpszShareName,
    UINT nLevel, LPBYTE lpBuffer, DWORD cBufSize, WORD sParmNum);
/* Makes a share trusted for the current user. */
UINT WINAPI NDdeSetTrustedShareA(LPSTR lpszServer, LPSTR lpszShareName,
    DWORD dwTrustOptions);
UINT WINAPI NDdeSetTrustedShareW(LPWSTR lpszServer, LPWSTR lpszShareName,
    DWORD dwTrustOptions);

/* The dwTrustOptions flags. */
#define NDDE_TRUST_SHARE_START 0x80000000L
#define NDDE_TRUST_SHARE_INIT  0x40000000L
#define NDDE_TRUST_SHARE_DEL   0x20000000L
#define NDDE_TRUST_CMD_SHOW    0x10000000L
#define NDDE_CMD_SHOW_MASK     0x0000FFFFL

/* Gets the trust options of a trusted share. */
UINT WINAPI NDdeGetTrustedShareA(LPSTR lpszServer, LPSTR lpszShareName,
    LPDWORD lpdwTrustOptions, LPDWORD lpdwShareModId0,
    LPDWORD lpdwShareModId1);
UINT WINAPI NDdeGetTrustedShareW(LPWSTR lpszServer, LPWSTR lpszShareName,
    LPDWORD lpdwTrustOptions, LPDWORD lpdwShareModId0,
    LPDWORD lpdwShareModId1);
/* Lists the trusted shares of the current user. */
UINT WINAPI NDdeTrustedShareEnumA(LPSTR lpszServer, UINT nLevel,
    LPBYTE lpBuffer, DWORD cBufSize, LPDWORD lpnEntriesRead,
    LPDWORD lpcbTotalAvailable);
UINT WINAPI NDdeTrustedShareEnumW(LPWSTR lpszServer, UINT nLevel,
    LPBYTE lpBuffer, DWORD cBufSize, LPDWORD lpnEntriesRead,
    LPDWORD lpcbTotalAvailable);
/* Gets the text of an NDDE_* error code. */
UINT WINAPI NDdeGetErrorStringA(UINT uErrorCode, LPSTR lpszErrorString,
    DWORD cBufSize);
UINT WINAPI NDdeGetErrorStringW(UINT uErrorCode, LPWSTR lpszErrorString,
    DWORD cBufSize);
/* Returns TRUE if a share name is valid. */
WINBOOL WINAPI NDdeIsValidShareNameA(LPSTR shareName);
WINBOOL WINAPI NDdeIsValidShareNameW(LPWSTR shareName);
/* Returns TRUE if an application and topic list is valid. */
WINBOOL WINAPI NDdeIsValidAppTopicListA(LPSTR targetTopic);
WINBOOL WINAPI NDdeIsValidAppTopicListW(LPWSTR targetTopic);

#ifdef UNICODE
#define NDdeShareAdd            NDdeShareAddW
#define NDdeShareDel            NDdeShareDelW
#define NDdeSetShareSecurity    NDdeSetShareSecurityW
#define NDdeGetShareSecurity    NDdeGetShareSecurityW
#define NDdeShareEnum           NDdeShareEnumW
#define NDdeShareGetInfo        NDdeShareGetInfoW
#define NDdeShareSetInfo        NDdeShareSetInfoW
#define NDdeGetErrorString      NDdeGetErrorStringW
#define NDdeIsValidShareName    NDdeIsValidShareNameW
#define NDdeIsValidAppTopicList NDdeIsValidAppTopicListW
#define NDdeSetTrustedShare     NDdeSetTrustedShareW
#define NDdeGetTrustedShare     NDdeGetTrustedShareW
#define NDdeTrustedShareEnum    NDdeTrustedShareEnumW
#else
#define NDdeShareAdd            NDdeShareAddA
#define NDdeShareDel            NDdeShareDelA
#define NDdeSetShareSecurity    NDdeSetShareSecurityA
#define NDdeGetShareSecurity    NDdeGetShareSecurityA
#define NDdeShareEnum           NDdeShareEnumA
#define NDdeShareGetInfo        NDdeShareGetInfoA
#define NDdeShareSetInfo        NDdeShareSetInfoA
#define NDdeGetErrorString      NDdeGetErrorStringA
#define NDdeIsValidShareName    NDdeIsValidShareNameA
#define NDdeIsValidAppTopicList NDdeIsValidAppTopicListA
#define NDdeSetTrustedShare     NDdeSetTrustedShareA
#define NDdeGetTrustedShare     NDdeGetTrustedShareA
#define NDdeTrustedShareEnum    NDdeTrustedShareEnumA
#endif

#ifdef __cplusplus
}
#endif

#include <poppack.h>

#endif
