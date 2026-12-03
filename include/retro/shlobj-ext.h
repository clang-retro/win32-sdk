/*
 * Functions of shell32.dll for <shlobj.h> that the XP SDK declares and mingw-w64 does not.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh includes this
 * file at the end of <shlobj.h>. docs/completeness.md tells which functions
 * the Win32 SDKs and DDKs declare and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_SHLOBJ_EXT_H
#define _RETRO_SHLOBJ_EXT_H

#ifdef __cplusplus
extern "C" {
#endif
struct IShellTaskScheduler;
struct IShellFolder;
/* The function that SHMapIDListToImageListIndexAsync calls when the icon is ready. */
typedef void (CALLBACK *PFNASYNCICONTASKBALLBACK)(LPCITEMIDLIST pidl, LPVOID pvData, LPVOID pvHint, INT iIconIndex, INT iOpenIconIndex);

/* Calls the entry point of a 16-bit Control Panel application. */
LRESULT WINAPI CallCPLEntry16(HINSTANCE hinst, FARPROC lpfnEntry, HWND hwndCPL, UINT msg, LPARAM lParam1, LPARAM lParam2);
/* Puts the data of the OLE clipboard on the system clipboard. */
HRESULT WINAPI SHFlushClipboard(void);
/* Gets or sets the custom settings of a folder (desktop.ini). pfcs points to an SHFOLDERCUSTOMSETTINGS. */
HRESULT WINAPI SHGetSetFolderCustomSettingsW(LPVOID pfcs, LPCWSTR pszPath, DWORD dwReadWrite);
/* Gives the module that holds the visual style resources of the shell. */
HINSTANCE WINAPI SHGetShellStyleHInstance(void);
/* Gets the system image list index of an item, in a background task if necessary. */
HRESULT WINAPI SHMapIDListToImageListIndexAsync(struct IShellTaskScheduler *pts, struct IShellFolder *psf, LPCITEMIDLIST pidl, UINT flags, PFNASYNCICONTASKBALLBACK pfn, LPVOID pvData, LPVOID pvHint, int *piIndex, int *piIndexSel);

#ifdef __cplusplus
}
#endif

#endif
