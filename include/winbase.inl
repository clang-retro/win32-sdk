/*
 * <winbase.inl>: the isolation-aware wrappers of kernel32.dll. Define
 * ISOLATION_AWARE_ENABLED to 1 before you include <windows.h>. Then the
 * calls below activate the activation context of the manifest of this
 * module (resource ID ISOLATIONAWARE_MANIFEST_RESOURCE_ID, 2) around the
 * call. A DLL or a control panel applet uses this to get the
 * side-by-side assemblies (for example comctl32.dll version 6) of its
 * own manifest, not of the manifest of the process.
 *
 * Call IsolationAwareCleanup in DllMain at DLL_PROCESS_DETACH. On
 * Windows versions without activation contexts (before XP), the wrappers
 * call the functions directly.
 *
 * <winbase.h> includes this file (retro/winbase-ext.h). <winuser.inl>
 * has the wrappers of user32.dll.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_WINBASE_INL
#define _RETRO_WINBASE_INL

#if !defined(RC_INVOKED) && defined(ISOLATION_AWARE_ENABLED)
#if ISOLATION_AWARE_ENABLED

#include <winerror.h>

#ifndef ISOLATION_AWARE_INLINE
#ifdef __cplusplus
#define ISOLATION_AWARE_INLINE inline
#else
#define ISOLATION_AWARE_INLINE static __inline
#endif
#endif

/* The state is shared by all the files of the module (one copy, the
 * linker keeps one of the "selectany" definitions). */
#define _RETRO_IA_SHARED __declspec(selectany)

#ifdef __cplusplus
extern "C" {
#endif

/* The activation context of the module. INVALID_HANDLE_VALUE means no
 * context (no manifest, or no activation context support). */
_RETRO_IA_SHARED HANDLE IsolationAwareActCtx_ = INVALID_HANDLE_VALUE;
/* TRUE after IsolationAwareInit ran. */
_RETRO_IA_SHARED BOOL IsolationAwareInitDone_ = FALSE;
/* TRUE after IsolationAwareCleanup ran. Then the wrappers do not
 * activate the context. */
_RETRO_IA_SHARED BOOL IsolationAwareCleanupDone_ = FALSE;

/* Gives the address of a kernel32.dll function, or NULL when this
 * version of Windows does not have it. */
ISOLATION_AWARE_INLINE FARPROC WINAPI IsolationAwareKernel32Proc_(LPCSTR pszName)
{
  HMODULE hKernel32 = GetModuleHandleW(L"kernel32.dll");
  return hKernel32 ? GetProcAddress(hKernel32, pszName) : NULL;
}

/* Calls CreateActCtxW of kernel32.dll. Fails with ERROR_PROC_NOT_FOUND
 * when the function is not there. */
ISOLATION_AWARE_INLINE HANDLE WINAPI IsolationAwareCreateActCtxW(PCACTCTXW pActCtx)
{
  typedef HANDLE (WINAPI *PFN)(PCACTCTXW);
  PFN pfn = (PFN)IsolationAwareKernel32Proc_("CreateActCtxW");
  if (pfn == NULL) {
    SetLastError(ERROR_PROC_NOT_FOUND);
    return INVALID_HANDLE_VALUE;
  }
  return pfn(pActCtx);
}

/* Calls ReleaseActCtx of kernel32.dll, when the function is there. */
ISOLATION_AWARE_INLINE VOID WINAPI IsolationAwareReleaseActCtx(HANDLE hActCtx)
{
  typedef VOID (WINAPI *PFN)(HANDLE);
  PFN pfn = (PFN)IsolationAwareKernel32Proc_("ReleaseActCtx");
  if (pfn != NULL)
    pfn(hActCtx);
}

/* Calls ActivateActCtx of kernel32.dll. Fails with ERROR_PROC_NOT_FOUND
 * when the function is not there. */
ISOLATION_AWARE_INLINE BOOL WINAPI IsolationAwareActivateActCtx(HANDLE hActCtx, ULONG_PTR *lpCookie)
{
  typedef BOOL (WINAPI *PFN)(HANDLE, ULONG_PTR *);
  PFN pfn = (PFN)IsolationAwareKernel32Proc_("ActivateActCtx");
  if (pfn == NULL) {
    SetLastError(ERROR_PROC_NOT_FOUND);
    return FALSE;
  }
  return pfn(hActCtx, lpCookie);
}

/* Calls DeactivateActCtx of kernel32.dll. Fails with
 * ERROR_PROC_NOT_FOUND when the function is not there. */
ISOLATION_AWARE_INLINE BOOL WINAPI IsolationAwareDeactivateActCtx(DWORD dwFlags, ULONG_PTR ulCookie)
{
  typedef BOOL (WINAPI *PFN)(DWORD, ULONG_PTR);
  PFN pfn = (PFN)IsolationAwareKernel32Proc_("DeactivateActCtx");
  if (pfn == NULL) {
    SetLastError(ERROR_PROC_NOT_FOUND);
    return FALSE;
  }
  return pfn(dwFlags, ulCookie);
}

/* Calls FindActCtxSectionStringW of kernel32.dll. Fails with
 * ERROR_PROC_NOT_FOUND when the function is not there. */
ISOLATION_AWARE_INLINE BOOL WINAPI IsolationAwareFindActCtxSectionStringW(DWORD dwFlags, const GUID *lpExtensionGuid, ULONG ulSectionId, LPCWSTR lpStringToFind, PACTCTX_SECTION_KEYED_DATA ReturnedData)
{
  typedef BOOL (WINAPI *PFN)(DWORD, const GUID *, ULONG, LPCWSTR,
                             PACTCTX_SECTION_KEYED_DATA);
  PFN pfn = (PFN)IsolationAwareKernel32Proc_("FindActCtxSectionStringW");
  if (pfn == NULL) {
    SetLastError(ERROR_PROC_NOT_FOUND);
    return FALSE;
  }
  return pfn(dwFlags, lpExtensionGuid, ulSectionId, lpStringToFind,
             ReturnedData);
}

/* Calls QueryActCtxW of kernel32.dll. Fails with ERROR_PROC_NOT_FOUND
 * when the function is not there. */
ISOLATION_AWARE_INLINE BOOL WINAPI IsolationAwareQueryActCtxW(DWORD dwFlags, HANDLE hActCtx, PVOID pvSubInstance, ULONG ulInfoClass, PVOID pvBuffer, SIZE_T cbBuffer, SIZE_T *pcbWrittenOrRequired)
{
  typedef BOOL (WINAPI *PFN)(DWORD, HANDLE, PVOID, ULONG, PVOID, SIZE_T,
                             SIZE_T *);
  PFN pfn = (PFN)IsolationAwareKernel32Proc_("QueryActCtxW");
  if (pfn == NULL) {
    SetLastError(ERROR_PROC_NOT_FOUND);
    return FALSE;
  }
  return pfn(dwFlags, hActCtx, pvSubInstance, ulInfoClass, pvBuffer,
             cbBuffer, pcbWrittenOrRequired);
}

/* Creates the activation context of this module from its manifest
 * resource. Returns TRUE also when there is no manifest or no
 * activation context support: then the wrappers do not activate a
 * context. */
ISOLATION_AWARE_INLINE BOOL WINAPI IsolationAwareInit(void)
{
  ACTCTXW actctx;
  MEMORY_BASIC_INFORMATION mbi;
  HANDLE hActCtx;
  DWORD dwError;

  if (IsolationAwareInitDone_)
    return TRUE;
  /* Find the module that contains this code. */
  if (VirtualQuery((LPCVOID)&IsolationAwareInit, &mbi, sizeof(mbi)) == 0)
    return FALSE;
  ZeroMemory(&actctx, sizeof(actctx));
  actctx.cbSize = sizeof(actctx);
  actctx.dwFlags = ACTCTX_FLAG_HMODULE_VALID |
                   ACTCTX_FLAG_RESOURCE_NAME_VALID;
  actctx.hModule = (HMODULE)mbi.AllocationBase;
  actctx.lpResourceName = (LPCWSTR)(ULONG_PTR)2;
  hActCtx = IsolationAwareCreateActCtxW(&actctx);
  if (hActCtx == INVALID_HANDLE_VALUE) {
    dwError = GetLastError();
    /* No manifest, or no activation contexts: use no context. */
    if (dwError != ERROR_RESOURCE_DATA_NOT_FOUND &&
        dwError != ERROR_RESOURCE_TYPE_NOT_FOUND &&
        dwError != ERROR_RESOURCE_LANG_NOT_FOUND &&
        dwError != ERROR_RESOURCE_NAME_NOT_FOUND &&
        dwError != ERROR_PROC_NOT_FOUND)
      return FALSE;
  }
  IsolationAwareActCtx_ = hActCtx;
  IsolationAwareInitDone_ = TRUE;
  return TRUE;
}

/* Releases the activation context. Call it in DllMain at
 * DLL_PROCESS_DETACH. */
ISOLATION_AWARE_INLINE void WINAPI IsolationAwareCleanup(void)
{
  HANDLE hActCtx = IsolationAwareActCtx_;
  IsolationAwareCleanupDone_ = TRUE;
  IsolationAwareActCtx_ = INVALID_HANDLE_VALUE;
  if (hActCtx != INVALID_HANDLE_VALUE)
    IsolationAwareReleaseActCtx(hActCtx);
}

/* Activates the context of the module before a wrapped call. Sets
 * *pulCookie to 0 when there is no context to activate. Returns FALSE
 * when the call must not occur (the error is in GetLastError). */
ISOLATION_AWARE_INLINE BOOL WINAPI IsolationAwareEnter_(ULONG_PTR *pulCookie)
{
  *pulCookie = 0;
  if (IsolationAwareCleanupDone_)
    return TRUE;
  if (!IsolationAwareInit())
    return FALSE;
  if (IsolationAwareActCtx_ == INVALID_HANDLE_VALUE)
    return TRUE;
  return IsolationAwareActivateActCtx(IsolationAwareActCtx_, pulCookie);
}

/* Deactivates the context after a wrapped call. Keeps the error code of
 * the call. */
ISOLATION_AWARE_INLINE void WINAPI IsolationAwareLeave_(ULONG_PTR ulCookie)
{
  DWORD dwError;
  if (ulCookie == 0)
    return;
  dwError = GetLastError();
  IsolationAwareDeactivateActCtx(0, ulCookie);
  SetLastError(dwError);
}

/* LoadLibraryA in the activation context of the module. */
ISOLATION_AWARE_INLINE HMODULE WINAPI IsolationAwareLoadLibraryA(LPCSTR lpLibFileName)
{
  ULONG_PTR ulCookie;
  HMODULE hResult = NULL;
  if (IsolationAwareEnter_(&ulCookie)) {
    hResult = LoadLibraryA(lpLibFileName);
    IsolationAwareLeave_(ulCookie);
  }
  return hResult;
}

/* LoadLibraryW in the activation context of the module. */
ISOLATION_AWARE_INLINE HMODULE WINAPI IsolationAwareLoadLibraryW(LPCWSTR lpLibFileName)
{
  ULONG_PTR ulCookie;
  HMODULE hResult = NULL;
  if (IsolationAwareEnter_(&ulCookie)) {
    hResult = LoadLibraryW(lpLibFileName);
    IsolationAwareLeave_(ulCookie);
  }
  return hResult;
}

/* LoadLibraryExA in the activation context of the module. */
ISOLATION_AWARE_INLINE HMODULE WINAPI IsolationAwareLoadLibraryExA(LPCSTR lpLibFileName, HANDLE hFile, DWORD dwFlags)
{
  ULONG_PTR ulCookie;
  HMODULE hResult = NULL;
  if (IsolationAwareEnter_(&ulCookie)) {
    hResult = LoadLibraryExA(lpLibFileName, hFile, dwFlags);
    IsolationAwareLeave_(ulCookie);
  }
  return hResult;
}

/* LoadLibraryExW in the activation context of the module. */
ISOLATION_AWARE_INLINE HMODULE WINAPI IsolationAwareLoadLibraryExW(LPCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags)
{
  ULONG_PTR ulCookie;
  HMODULE hResult = NULL;
  if (IsolationAwareEnter_(&ulCookie)) {
    hResult = LoadLibraryExW(lpLibFileName, hFile, dwFlags);
    IsolationAwareLeave_(ulCookie);
  }
  return hResult;
}

#ifdef UNICODE
#define IsolationAwareLoadLibrary   IsolationAwareLoadLibraryW
#define IsolationAwareLoadLibraryEx IsolationAwareLoadLibraryExW
#else
#define IsolationAwareLoadLibrary   IsolationAwareLoadLibraryA
#define IsolationAwareLoadLibraryEx IsolationAwareLoadLibraryExA
#endif

#ifdef __cplusplus
}
#endif

/* Send the calls of this module to the wrappers. */
#undef ActivateActCtx
#define ActivateActCtx IsolationAwareActivateActCtx
#undef CreateActCtxW
#define CreateActCtxW IsolationAwareCreateActCtxW
#undef DeactivateActCtx
#define DeactivateActCtx IsolationAwareDeactivateActCtx
#undef FindActCtxSectionStringW
#define FindActCtxSectionStringW IsolationAwareFindActCtxSectionStringW
#undef LoadLibraryA
#define LoadLibraryA IsolationAwareLoadLibraryA
#undef LoadLibraryExA
#define LoadLibraryExA IsolationAwareLoadLibraryExA
#undef LoadLibraryExW
#define LoadLibraryExW IsolationAwareLoadLibraryExW
#undef LoadLibraryW
#define LoadLibraryW IsolationAwareLoadLibraryW
#undef QueryActCtxW
#define QueryActCtxW IsolationAwareQueryActCtxW
#undef ReleaseActCtx
#define ReleaseActCtx IsolationAwareReleaseActCtx

#endif /* ISOLATION_AWARE_ENABLED */
#endif /* !RC_INVOKED && ISOLATION_AWARE_ENABLED */

#endif /* _RETRO_WINBASE_INL */
