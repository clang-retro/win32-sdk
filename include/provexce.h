/*
 * <provexce.h>: the exception classes of the WMI provider framework
 * (framedyn). The framework throws CHeap_Exception when it cannot get
 * memory. CSetStructuredExceptionHandler changes Win32 structured
 * exceptions into C++ exceptions of type CStructured_Exception while
 * the object exists. This file is for C++ only.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _PROVIDER_EXCEPT_H
#define _PROVIDER_EXCEPT_H

#ifdef __cplusplus

#include <windows.h>
#include <eh.h>

/* A memory allocation or free failed. */
class CHeap_Exception {
public:
  enum HEAP_ERROR {
    E_ALLOCATION_ERROR = 0,
    E_FREE_ERROR
  };

  /* Makes an exception of the error. */
  CHeap_Exception(HEAP_ERROR e) : m_Error(e) {}
  /* Destroys the exception. */
  ~CHeap_Exception() {}
  /* Gives the error. */
  HEAP_ERROR GetError() { return m_Error; }

private:
  HEAP_ERROR m_Error;
};

/* A Win32 structured exception as a C++ exception. */
class CStructured_Exception {
public:
  /* Makes an empty exception. */
  CStructured_Exception() : m_nSE(0), m_pExp(NULL) {}
  /* Makes an exception of an exception code and its information. */
  CStructured_Exception(UINT n, PEXCEPTION_POINTERS pExp)
      : m_nSE(n), m_pExp(pExp) {}
  /* Destroys the exception. */
  ~CStructured_Exception() {}
  /* Gives the exception code (for example EXCEPTION_ACCESS_VIOLATION). */
  UINT GetSENumber() { return m_nSE; }
  /* Gives the exception record and the context. */
  PEXCEPTION_POINTERS GetExtendedInfo() { return m_pExp; }

private:
  UINT m_nSE;
  PEXCEPTION_POINTERS m_pExp;
};

/* While an object of this class exists, the structured exceptions of the
 * thread become CStructured_Exception exceptions. */
class CSetStructuredExceptionHandler {
public:
  /* Sets the translator and keeps the old one. */
  CSetStructuredExceptionHandler() : m_prev(NULL) {
    m_prev = _set_se_translator(trans_func);
  }
  /* Puts back the old translator. */
  ~CSetStructuredExceptionHandler() { _set_se_translator(m_prev); }

  /* The translator: throws a CStructured_Exception. */
  static void __cdecl trans_func(UINT u, EXCEPTION_POINTERS *pExp) {
    throw CStructured_Exception(u, pExp);
  }

private:
  _se_translator_function m_prev;
};

#endif /* __cplusplus */

#endif /* _PROVIDER_EXCEPT_H */
