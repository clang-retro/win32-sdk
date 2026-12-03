/*
 * <winuser.inl>: the isolation-aware wrappers of user32.dll. Define
 * ISOLATION_AWARE_ENABLED to 1 before you include <windows.h>. Then the
 * calls below activate the activation context of the manifest of this
 * module around the call, so that windows, dialog boxes and window
 * classes use the side-by-side assemblies (for example comctl32.dll
 * version 6) of the manifest of this module. <winbase.inl> has the
 * common part and IsolationAwareCleanup.
 *
 * <winuser.h> includes this file (retro/winuser-ext.h).
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_WINUSER_INL
#define _RETRO_WINUSER_INL

#if !defined(RC_INVOKED) && defined(ISOLATION_AWARE_ENABLED)
#if ISOLATION_AWARE_ENABLED

#include <winbase.inl>

#ifdef __cplusplus
extern "C" {
#endif

/* CreateDialogIndirectParamA in the activation context of the module. */
ISOLATION_AWARE_INLINE HWND WINAPI IsolationAwareCreateDialogIndirectParamA(HINSTANCE hInstance, LPCDLGTEMPLATEA lpTemplate, HWND hWndParent, DLGPROC lpDialogFunc, LPARAM dwInitParam)
{
  ULONG_PTR ulCookie;
  HWND result = NULL;
  if (IsolationAwareEnter_(&ulCookie)) {
    result = CreateDialogIndirectParamA(hInstance, lpTemplate, hWndParent, lpDialogFunc, dwInitParam);
    IsolationAwareLeave_(ulCookie);
  }
  return result;
}

/* CreateDialogIndirectParamW in the activation context of the module. */
ISOLATION_AWARE_INLINE HWND WINAPI IsolationAwareCreateDialogIndirectParamW(HINSTANCE hInstance, LPCDLGTEMPLATEW lpTemplate, HWND hWndParent, DLGPROC lpDialogFunc, LPARAM dwInitParam)
{
  ULONG_PTR ulCookie;
  HWND result = NULL;
  if (IsolationAwareEnter_(&ulCookie)) {
    result = CreateDialogIndirectParamW(hInstance, lpTemplate, hWndParent, lpDialogFunc, dwInitParam);
    IsolationAwareLeave_(ulCookie);
  }
  return result;
}

/* CreateDialogParamA in the activation context of the module. */
ISOLATION_AWARE_INLINE HWND WINAPI IsolationAwareCreateDialogParamA(HINSTANCE hInstance, LPCSTR lpTemplateName, HWND hWndParent, DLGPROC lpDialogFunc, LPARAM dwInitParam)
{
  ULONG_PTR ulCookie;
  HWND result = NULL;
  if (IsolationAwareEnter_(&ulCookie)) {
    result = CreateDialogParamA(hInstance, lpTemplateName, hWndParent, lpDialogFunc, dwInitParam);
    IsolationAwareLeave_(ulCookie);
  }
  return result;
}

/* CreateDialogParamW in the activation context of the module. */
ISOLATION_AWARE_INLINE HWND WINAPI IsolationAwareCreateDialogParamW(HINSTANCE hInstance, LPCWSTR lpTemplateName, HWND hWndParent, DLGPROC lpDialogFunc, LPARAM dwInitParam)
{
  ULONG_PTR ulCookie;
  HWND result = NULL;
  if (IsolationAwareEnter_(&ulCookie)) {
    result = CreateDialogParamW(hInstance, lpTemplateName, hWndParent, lpDialogFunc, dwInitParam);
    IsolationAwareLeave_(ulCookie);
  }
  return result;
}

/* CreateWindowExA in the activation context of the module. */
ISOLATION_AWARE_INLINE HWND WINAPI IsolationAwareCreateWindowExA(DWORD dwExStyle, LPCSTR lpClassName, LPCSTR lpWindowName, DWORD dwStyle, int X, int Y, int nWidth, int nHeight, HWND hWndParent, HMENU hMenu, HINSTANCE hInstance, LPVOID lpParam)
{
  ULONG_PTR ulCookie;
  HWND result = NULL;
  if (IsolationAwareEnter_(&ulCookie)) {
    result = CreateWindowExA(dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam);
    IsolationAwareLeave_(ulCookie);
  }
  return result;
}

/* CreateWindowExW in the activation context of the module. */
ISOLATION_AWARE_INLINE HWND WINAPI IsolationAwareCreateWindowExW(DWORD dwExStyle, LPCWSTR lpClassName, LPCWSTR lpWindowName, DWORD dwStyle, int X, int Y, int nWidth, int nHeight, HWND hWndParent, HMENU hMenu, HINSTANCE hInstance, LPVOID lpParam)
{
  ULONG_PTR ulCookie;
  HWND result = NULL;
  if (IsolationAwareEnter_(&ulCookie)) {
    result = CreateWindowExW(dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam);
    IsolationAwareLeave_(ulCookie);
  }
  return result;
}

/* DialogBoxIndirectParamA in the activation context of the module. */
ISOLATION_AWARE_INLINE INT_PTR WINAPI IsolationAwareDialogBoxIndirectParamA(HINSTANCE hInstance, LPCDLGTEMPLATEA hDialogTemplate, HWND hWndParent, DLGPROC lpDialogFunc, LPARAM dwInitParam)
{
  ULONG_PTR ulCookie;
  INT_PTR result = -1;
  if (IsolationAwareEnter_(&ulCookie)) {
    result = DialogBoxIndirectParamA(hInstance, hDialogTemplate, hWndParent, lpDialogFunc, dwInitParam);
    IsolationAwareLeave_(ulCookie);
  }
  return result;
}

/* DialogBoxIndirectParamW in the activation context of the module. */
ISOLATION_AWARE_INLINE INT_PTR WINAPI IsolationAwareDialogBoxIndirectParamW(HINSTANCE hInstance, LPCDLGTEMPLATEW hDialogTemplate, HWND hWndParent, DLGPROC lpDialogFunc, LPARAM dwInitParam)
{
  ULONG_PTR ulCookie;
  INT_PTR result = -1;
  if (IsolationAwareEnter_(&ulCookie)) {
    result = DialogBoxIndirectParamW(hInstance, hDialogTemplate, hWndParent, lpDialogFunc, dwInitParam);
    IsolationAwareLeave_(ulCookie);
  }
  return result;
}

/* DialogBoxParamA in the activation context of the module. */
ISOLATION_AWARE_INLINE INT_PTR WINAPI IsolationAwareDialogBoxParamA(HINSTANCE hInstance, LPCSTR lpTemplateName, HWND hWndParent, DLGPROC lpDialogFunc, LPARAM dwInitParam)
{
  ULONG_PTR ulCookie;
  INT_PTR result = -1;
  if (IsolationAwareEnter_(&ulCookie)) {
    result = DialogBoxParamA(hInstance, lpTemplateName, hWndParent, lpDialogFunc, dwInitParam);
    IsolationAwareLeave_(ulCookie);
  }
  return result;
}

/* DialogBoxParamW in the activation context of the module. */
ISOLATION_AWARE_INLINE INT_PTR WINAPI IsolationAwareDialogBoxParamW(HINSTANCE hInstance, LPCWSTR lpTemplateName, HWND hWndParent, DLGPROC lpDialogFunc, LPARAM dwInitParam)
{
  ULONG_PTR ulCookie;
  INT_PTR result = -1;
  if (IsolationAwareEnter_(&ulCookie)) {
    result = DialogBoxParamW(hInstance, lpTemplateName, hWndParent, lpDialogFunc, dwInitParam);
    IsolationAwareLeave_(ulCookie);
  }
  return result;
}

/* GetClassInfoA in the activation context of the module. */
ISOLATION_AWARE_INLINE BOOL WINAPI IsolationAwareGetClassInfoA(HINSTANCE hInstance, LPCSTR lpClassName, LPWNDCLASSA lpWndClass)
{
  ULONG_PTR ulCookie;
  BOOL result = FALSE;
  if (IsolationAwareEnter_(&ulCookie)) {
    result = GetClassInfoA(hInstance, lpClassName, lpWndClass);
    IsolationAwareLeave_(ulCookie);
  }
  return result;
}

/* GetClassInfoW in the activation context of the module. */
ISOLATION_AWARE_INLINE BOOL WINAPI IsolationAwareGetClassInfoW(HINSTANCE hInstance, LPCWSTR lpClassName, LPWNDCLASSW lpWndClass)
{
  ULONG_PTR ulCookie;
  BOOL result = FALSE;
  if (IsolationAwareEnter_(&ulCookie)) {
    result = GetClassInfoW(hInstance, lpClassName, lpWndClass);
    IsolationAwareLeave_(ulCookie);
  }
  return result;
}

/* GetClassInfoExA in the activation context of the module. */
ISOLATION_AWARE_INLINE BOOL WINAPI IsolationAwareGetClassInfoExA(HINSTANCE hInstance, LPCSTR lpszClass, LPWNDCLASSEXA lpwcx)
{
  ULONG_PTR ulCookie;
  BOOL result = FALSE;
  if (IsolationAwareEnter_(&ulCookie)) {
    result = GetClassInfoExA(hInstance, lpszClass, lpwcx);
    IsolationAwareLeave_(ulCookie);
  }
  return result;
}

/* GetClassInfoExW in the activation context of the module. */
ISOLATION_AWARE_INLINE BOOL WINAPI IsolationAwareGetClassInfoExW(HINSTANCE hInstance, LPCWSTR lpszClass, LPWNDCLASSEXW lpwcx)
{
  ULONG_PTR ulCookie;
  BOOL result = FALSE;
  if (IsolationAwareEnter_(&ulCookie)) {
    result = GetClassInfoExW(hInstance, lpszClass, lpwcx);
    IsolationAwareLeave_(ulCookie);
  }
  return result;
}

/* MessageBoxA in the activation context of the module. */
ISOLATION_AWARE_INLINE int WINAPI IsolationAwareMessageBoxA(HWND hWnd, LPCSTR lpText, LPCSTR lpCaption, UINT uType)
{
  ULONG_PTR ulCookie;
  int result = 0;
  if (IsolationAwareEnter_(&ulCookie)) {
    result = MessageBoxA(hWnd, lpText, lpCaption, uType);
    IsolationAwareLeave_(ulCookie);
  }
  return result;
}

/* MessageBoxW in the activation context of the module. */
ISOLATION_AWARE_INLINE int WINAPI IsolationAwareMessageBoxW(HWND hWnd, LPCWSTR lpText, LPCWSTR lpCaption, UINT uType)
{
  ULONG_PTR ulCookie;
  int result = 0;
  if (IsolationAwareEnter_(&ulCookie)) {
    result = MessageBoxW(hWnd, lpText, lpCaption, uType);
    IsolationAwareLeave_(ulCookie);
  }
  return result;
}

/* MessageBoxExA in the activation context of the module. */
ISOLATION_AWARE_INLINE int WINAPI IsolationAwareMessageBoxExA(HWND hWnd, LPCSTR lpText, LPCSTR lpCaption, UINT uType, WORD wLanguageId)
{
  ULONG_PTR ulCookie;
  int result = 0;
  if (IsolationAwareEnter_(&ulCookie)) {
    result = MessageBoxExA(hWnd, lpText, lpCaption, uType, wLanguageId);
    IsolationAwareLeave_(ulCookie);
  }
  return result;
}

/* MessageBoxExW in the activation context of the module. */
ISOLATION_AWARE_INLINE int WINAPI IsolationAwareMessageBoxExW(HWND hWnd, LPCWSTR lpText, LPCWSTR lpCaption, UINT uType, WORD wLanguageId)
{
  ULONG_PTR ulCookie;
  int result = 0;
  if (IsolationAwareEnter_(&ulCookie)) {
    result = MessageBoxExW(hWnd, lpText, lpCaption, uType, wLanguageId);
    IsolationAwareLeave_(ulCookie);
  }
  return result;
}

/* MessageBoxIndirectA in the activation context of the module. */
ISOLATION_AWARE_INLINE int WINAPI IsolationAwareMessageBoxIndirectA(const MSGBOXPARAMSA *lpMsgBoxParams)
{
  ULONG_PTR ulCookie;
  int result = 0;
  if (IsolationAwareEnter_(&ulCookie)) {
    result = MessageBoxIndirectA(lpMsgBoxParams);
    IsolationAwareLeave_(ulCookie);
  }
  return result;
}

/* MessageBoxIndirectW in the activation context of the module. */
ISOLATION_AWARE_INLINE int WINAPI IsolationAwareMessageBoxIndirectW(const MSGBOXPARAMSW *lpMsgBoxParams)
{
  ULONG_PTR ulCookie;
  int result = 0;
  if (IsolationAwareEnter_(&ulCookie)) {
    result = MessageBoxIndirectW(lpMsgBoxParams);
    IsolationAwareLeave_(ulCookie);
  }
  return result;
}

/* RegisterClassA in the activation context of the module. */
ISOLATION_AWARE_INLINE ATOM WINAPI IsolationAwareRegisterClassA(const WNDCLASSA *lpWndClass)
{
  ULONG_PTR ulCookie;
  ATOM result = 0;
  if (IsolationAwareEnter_(&ulCookie)) {
    result = RegisterClassA(lpWndClass);
    IsolationAwareLeave_(ulCookie);
  }
  return result;
}

/* RegisterClassW in the activation context of the module. */
ISOLATION_AWARE_INLINE ATOM WINAPI IsolationAwareRegisterClassW(const WNDCLASSW *lpWndClass)
{
  ULONG_PTR ulCookie;
  ATOM result = 0;
  if (IsolationAwareEnter_(&ulCookie)) {
    result = RegisterClassW(lpWndClass);
    IsolationAwareLeave_(ulCookie);
  }
  return result;
}

/* RegisterClassExA in the activation context of the module. */
ISOLATION_AWARE_INLINE ATOM WINAPI IsolationAwareRegisterClassExA(const WNDCLASSEXA *lpwcx)
{
  ULONG_PTR ulCookie;
  ATOM result = 0;
  if (IsolationAwareEnter_(&ulCookie)) {
    result = RegisterClassExA(lpwcx);
    IsolationAwareLeave_(ulCookie);
  }
  return result;
}

/* RegisterClassExW in the activation context of the module. */
ISOLATION_AWARE_INLINE ATOM WINAPI IsolationAwareRegisterClassExW(const WNDCLASSEXW *lpwcx)
{
  ULONG_PTR ulCookie;
  ATOM result = 0;
  if (IsolationAwareEnter_(&ulCookie)) {
    result = RegisterClassExW(lpwcx);
    IsolationAwareLeave_(ulCookie);
  }
  return result;
}

/* UnregisterClassA in the activation context of the module. */
ISOLATION_AWARE_INLINE BOOL WINAPI IsolationAwareUnregisterClassA(LPCSTR lpClassName, HINSTANCE hInstance)
{
  ULONG_PTR ulCookie;
  BOOL result = FALSE;
  if (IsolationAwareEnter_(&ulCookie)) {
    result = UnregisterClassA(lpClassName, hInstance);
    IsolationAwareLeave_(ulCookie);
  }
  return result;
}

/* UnregisterClassW in the activation context of the module. */
ISOLATION_AWARE_INLINE BOOL WINAPI IsolationAwareUnregisterClassW(LPCWSTR lpClassName, HINSTANCE hInstance)
{
  ULONG_PTR ulCookie;
  BOOL result = FALSE;
  if (IsolationAwareEnter_(&ulCookie)) {
    result = UnregisterClassW(lpClassName, hInstance);
    IsolationAwareLeave_(ulCookie);
  }
  return result;
}
#ifdef UNICODE
#define IsolationAwareCreateDialogIndirectParam IsolationAwareCreateDialogIndirectParamW
#define IsolationAwareCreateDialogParam IsolationAwareCreateDialogParamW
#define IsolationAwareCreateWindowEx IsolationAwareCreateWindowExW
#define IsolationAwareDialogBoxIndirectParam IsolationAwareDialogBoxIndirectParamW
#define IsolationAwareDialogBoxParam IsolationAwareDialogBoxParamW
#define IsolationAwareGetClassInfo IsolationAwareGetClassInfoW
#define IsolationAwareGetClassInfoEx IsolationAwareGetClassInfoExW
#define IsolationAwareMessageBox IsolationAwareMessageBoxW
#define IsolationAwareMessageBoxEx IsolationAwareMessageBoxExW
#define IsolationAwareMessageBoxIndirect IsolationAwareMessageBoxIndirectW
#define IsolationAwareRegisterClass IsolationAwareRegisterClassW
#define IsolationAwareRegisterClassEx IsolationAwareRegisterClassExW
#define IsolationAwareUnregisterClass IsolationAwareUnregisterClassW
#else
#define IsolationAwareCreateDialogIndirectParam IsolationAwareCreateDialogIndirectParamA
#define IsolationAwareCreateDialogParam IsolationAwareCreateDialogParamA
#define IsolationAwareCreateWindowEx IsolationAwareCreateWindowExA
#define IsolationAwareDialogBoxIndirectParam IsolationAwareDialogBoxIndirectParamA
#define IsolationAwareDialogBoxParam IsolationAwareDialogBoxParamA
#define IsolationAwareGetClassInfo IsolationAwareGetClassInfoA
#define IsolationAwareGetClassInfoEx IsolationAwareGetClassInfoExA
#define IsolationAwareMessageBox IsolationAwareMessageBoxA
#define IsolationAwareMessageBoxEx IsolationAwareMessageBoxExA
#define IsolationAwareMessageBoxIndirect IsolationAwareMessageBoxIndirectA
#define IsolationAwareRegisterClass IsolationAwareRegisterClassA
#define IsolationAwareRegisterClassEx IsolationAwareRegisterClassExA
#define IsolationAwareUnregisterClass IsolationAwareUnregisterClassA
#endif

#ifdef __cplusplus
}
#endif

/* Send the calls of this module to the wrappers. */
#undef CreateDialogIndirectParamA
#define CreateDialogIndirectParamA IsolationAwareCreateDialogIndirectParamA
#undef CreateDialogIndirectParamW
#define CreateDialogIndirectParamW IsolationAwareCreateDialogIndirectParamW
#undef CreateDialogParamA
#define CreateDialogParamA IsolationAwareCreateDialogParamA
#undef CreateDialogParamW
#define CreateDialogParamW IsolationAwareCreateDialogParamW
#undef CreateWindowExA
#define CreateWindowExA IsolationAwareCreateWindowExA
#undef CreateWindowExW
#define CreateWindowExW IsolationAwareCreateWindowExW
#undef DialogBoxIndirectParamA
#define DialogBoxIndirectParamA IsolationAwareDialogBoxIndirectParamA
#undef DialogBoxIndirectParamW
#define DialogBoxIndirectParamW IsolationAwareDialogBoxIndirectParamW
#undef DialogBoxParamA
#define DialogBoxParamA IsolationAwareDialogBoxParamA
#undef DialogBoxParamW
#define DialogBoxParamW IsolationAwareDialogBoxParamW
#undef GetClassInfoA
#define GetClassInfoA IsolationAwareGetClassInfoA
#undef GetClassInfoW
#define GetClassInfoW IsolationAwareGetClassInfoW
#undef GetClassInfoExA
#define GetClassInfoExA IsolationAwareGetClassInfoExA
#undef GetClassInfoExW
#define GetClassInfoExW IsolationAwareGetClassInfoExW
#undef MessageBoxA
#define MessageBoxA IsolationAwareMessageBoxA
#undef MessageBoxW
#define MessageBoxW IsolationAwareMessageBoxW
#undef MessageBoxExA
#define MessageBoxExA IsolationAwareMessageBoxExA
#undef MessageBoxExW
#define MessageBoxExW IsolationAwareMessageBoxExW
#undef MessageBoxIndirectA
#define MessageBoxIndirectA IsolationAwareMessageBoxIndirectA
#undef MessageBoxIndirectW
#define MessageBoxIndirectW IsolationAwareMessageBoxIndirectW
#undef RegisterClassA
#define RegisterClassA IsolationAwareRegisterClassA
#undef RegisterClassW
#define RegisterClassW IsolationAwareRegisterClassW
#undef RegisterClassExA
#define RegisterClassExA IsolationAwareRegisterClassExA
#undef RegisterClassExW
#define RegisterClassExW IsolationAwareRegisterClassExW
#undef UnregisterClassA
#define UnregisterClassA IsolationAwareUnregisterClassA
#undef UnregisterClassW
#define UnregisterClassW IsolationAwareUnregisterClassW

#endif /* ISOLATION_AWARE_ENABLED */
#endif /* !RC_INVOKED && ISOLATION_AWARE_ENABLED */

#endif /* _RETRO_WINUSER_INL */
