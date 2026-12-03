/*
 * <oemupgex.h>: the interface of the upgrade DLL of a network component.
 * Windows Setup calls the DLL when it upgrades an earlier version of
 * Windows NT, so that the DLL can keep the settings of the component.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef __OEMUPGEX_H__
#define __OEMUPGEX_H__

#include <windows.h>
#include <setupapi.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The type of a Windows NT product. */
typedef enum {
  UNKNOWN,
  NT_WORKSTATION,
  NT_SERVER
} PRODUCTTYPE;

/* The type and build number of a product. */
typedef struct {
  PRODUCTTYPE ProductType;
  DWORD dwBuildNumber;
} ProductInfo;

/* The product that Setup upgrades from, and the product it upgrades to. */
typedef struct {
  ProductInfo From;
  ProductInfo To;
} NetUpgradeInfo;

/* The vendor of the component. Setup shows this data to the user. */
typedef struct {
  WCHAR szCompanyName[256];
  WCHAR szSupportNumber[256];
  WCHAR szSupportUrl[256];
  WCHAR szInstructionsToUser[1024];
} VENDORINFO, *PVENDORINFO;

/* The flags that the DLL gives back in *pdwFlags. */
#define NUA_LOAD_POST_UPGRADE        0x0001
#define NUA_REQUEST_ABORT_UPGRADE    0x0002
#define NUA_ABORT_UPGRADE            0x0004
#define NUA_SKIP_INSTALL_IN_GUI_MODE 0x80000L

/* Data that the DLL gives to Setup. */
typedef struct {
  PCWSTR mszServicesNotToBeDeleted; /* a multi-string list */
} NetUpgradeData;

/* The names of the functions that the upgrade DLL exports. */
#define c_szPreUpgradeInitialize       "PreUpgradeInitialize"
#define c_szDoPreUpgradeProcessing     "DoPreUpgradeProcessing"
#define c_szPostUpgradeInitialize      "PostUpgradeInitialize"
#define c_szDoPostUpgradeProcessing    "DoPostUpgradeProcessing"

/* The names of the functions that Setup gives to the DLL. */
#define c_szNetUpgradeAddSection       "NetUpgradeAddSection"
#define c_szNetUpgradeAddLineToSection "NetUpgradeAddLineToSection"

/* The keys in the answer file that name the INF files to run. */
#define c_szInfToRunBeforeInstall TEXT("InfToRunBeforeInstall")
#define c_szInfToRunAfterInstall  TEXT("InfToRunAfterInstall")

/* A DLL can export this function to give the services that Setup must
 * not delete, as a multi-string list. */
typedef LONG (CALLBACK *GetListOfServicesNotToBeDeletedPrototype)(
    LPTSTR *pmszServices);

/* Setup calls this function first, before the upgrade (in winnt32). */
typedef LONG (CALLBACK *PreUpgradeInitializePrototype)(
    LPCTSTR szWorkingDir, NetUpgradeInfo *pNetUpgradeInfo,
    VENDORINFO *pviVendorInfo, DWORD *pdwFlags,
    NetUpgradeData *pNetUpgradeData);

/* Setup calls this function for each instance of the component, before
 * the upgrade. The function saves the settings of the instance. */
typedef LONG (CALLBACK *DoPreUpgradeProcessingPrototype)(
    HWND hParentWindow, HKEY hkeyParams, LPCTSTR szPreNT5InfId,
    LPCTSTR szPreNT5Instance, LPCTSTR szNT5InfId, LPCTSTR szSectionName,
    VENDORINFO *pviVendorInfo, DWORD *pdwFlags, LPVOID pvReserved);

/* Setup calls this function first, after the upgrade (in GUI mode
 * Setup). */
typedef LONG (CALLBACK *PostUpgradeInitializePrototype)(
    LPCTSTR szWorkingDir, NetUpgradeInfo *pNetUpgradeInfo,
    VENDORINFO *pviVendorInfo, LPVOID pvReserved);

/* Setup calls this function for each instance of the component, after
 * the upgrade. The function restores the settings of the instance. */
typedef LONG (CALLBACK *DoPostUpgradeProcessingPrototype)(
    HWND hParentWindow, HKEY hkeyParams, LPCTSTR szPreNT5Instance,
    LPCTSTR szNT5InfId, HINF hinfAnswerFile, LPCTSTR szSectionName,
    VENDORINFO *pviVendorInfo, LPVOID pvReserved);

/* Setup gives these functions to the DLL. They add a section, and a line
 * in a section, to the answer file. */
typedef LONG (CALLBACK *NetUpgradeAddSectionPrototype)(
    LPCTSTR szSectionName);
typedef LONG (CALLBACK *NetUpgradeAddLineToSectionPrototype)(
    LPCTSTR szSectionName, LPCTSTR szLine);

#ifdef __cplusplus
}
#endif

#endif /* __OEMUPGEX_H__ */
