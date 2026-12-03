/*
 * <immdev.h>: the interface between imm32.dll and an input method editor
 * (IME). An IME is a DLL that exports the Ime* functions below. It uses
 * the input context (INPUTCONTEXT) and its components (HIMCC) through the
 * ImmLockIMC and ImmLockIMCC functions of imm32.dll. Link an IME with
 * imm32.
 *
 * The header includes <imm.h>, which declares the functions of imm32.dll
 * for applications.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _IMMDEV_
#define _IMMDEV_

#include <windows.h>
#include <imm.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The composition string of an input context. Each Offset is a byte
 * offset from the start of the structure. */
typedef struct tagCOMPOSITIONSTRING {
  DWORD dwSize;
  DWORD dwCompReadAttrLen;
  DWORD dwCompReadAttrOffset;
  DWORD dwCompReadClauseLen;
  DWORD dwCompReadClauseOffset;
  DWORD dwCompReadStrLen;
  DWORD dwCompReadStrOffset;
  DWORD dwCompAttrLen;
  DWORD dwCompAttrOffset;
  DWORD dwCompClauseLen;
  DWORD dwCompClauseOffset;
  DWORD dwCompStrLen;
  DWORD dwCompStrOffset;
  DWORD dwCursorPos;
  DWORD dwDeltaStart;
  DWORD dwResultReadClauseLen;
  DWORD dwResultReadClauseOffset;
  DWORD dwResultReadStrLen;
  DWORD dwResultReadStrOffset;
  DWORD dwResultClauseLen;
  DWORD dwResultClauseOffset;
  DWORD dwResultStrLen;
  DWORD dwResultStrOffset;
  DWORD dwPrivateSize;
  DWORD dwPrivateOffset;
} COMPOSITIONSTRING, *PCOMPOSITIONSTRING, NEAR *NPCOMPOSITIONSTRING,
  FAR *LPCOMPOSITIONSTRING;

/* The guideline (an error or a hint) of an input context. */
typedef struct tagGUIDELINE {
  DWORD dwSize;
  DWORD dwLevel;
  DWORD dwIndex;
  DWORD dwStrLen;
  DWORD dwStrOffset;
  DWORD dwPrivateSize;
  DWORD dwPrivateOffset;
} GUIDELINE, *PGUIDELINE, NEAR *NPGUIDELINE, FAR *LPGUIDELINE;

/* The candidate lists of an input context: up to 32 CANDIDATELISTs. */
typedef struct tagCANDIDATEINFO {
  DWORD dwSize;
  DWORD dwCount;
  DWORD dwOffset[32];
  DWORD dwPrivateSize;
  DWORD dwPrivateOffset;
} CANDIDATEINFO, *PCANDIDATEINFO, NEAR *NPCANDIDATEINFO,
  FAR *LPCANDIDATEINFO;

/* <dimm.h> (Active IMM) also defines INPUTCONTEXT and IMEINFO, with the
 * same layout, unless _DDKIMM_H_ is defined. If dimm.h came first, this
 * header uses its types. */
#ifdef __dimm_h__
typedef INPUTCONTEXT *PINPUTCONTEXT, NEAR *NPINPUTCONTEXT,
  FAR *LPINPUTCONTEXT;
typedef IMEINFO *PIMEINFO, NEAR *NPIMEINFO, FAR *LPIMEINFO;
#else
#define _DDKIMM_H_

/* The input context. ImmLockIMC returns a pointer to it. */
typedef struct tagINPUTCONTEXT {
  HWND hWnd;
  BOOL fOpen;
  POINT ptStatusWndPos;
  POINT ptSoftKbdPos;
  DWORD fdwConversion;
  DWORD fdwSentence;
  union {
    LOGFONTA A;
    LOGFONTW W;
  } lfFont;
  COMPOSITIONFORM cfCompForm;
  CANDIDATEFORM cfCandForm[4];
  HIMCC hCompStr;
  HIMCC hCandInfo;
  HIMCC hGuideLine;
  HIMCC hPrivate;
  DWORD dwNumMsgBuf;
  HIMCC hMsgBuf;
  DWORD fdwInit;
  DWORD dwReserve[3];
} INPUTCONTEXT, *PINPUTCONTEXT, NEAR *NPINPUTCONTEXT, FAR *LPINPUTCONTEXT;

/* The properties of an IME, which ImeInquire returns. */
typedef struct tagIMEINFO {
  DWORD dwPrivateDataSize;
  DWORD fdwProperty;
  DWORD fdwConversionCaps;
  DWORD fdwSentenceCaps;
  DWORD fdwUICaps;
  DWORD fdwSCSCaps;
  DWORD fdwSelectCaps;
} IMEINFO, *PIMEINFO, NEAR *NPIMEINFO, FAR *LPIMEINFO;
#endif /* __dimm_h__ */

/* The data of a soft keyboard (IMC_SETSOFTKBDDATA). */
typedef struct tagSOFTKBDDATA {
  UINT uCount;
  WORD wCode[1][256];
} SOFTKBDDATA, *PSOFTKBDDATA, NEAR *NPSOFTKBDDATA, FAR *LPSOFTKBDDATA;

/* A message that ImeToAsciiEx gives to the application. */
typedef struct tagTRANSMSG {
  UINT message;
  WPARAM wParam;
  LPARAM lParam;
} TRANSMSG, *PTRANSMSG, NEAR *NPTRANSMSG, FAR *LPTRANSMSG;

typedef struct tagTRANSMSGLIST {
  UINT uMsgCount;
  TRANSMSG TransMsg[1];
} TRANSMSGLIST, *PTRANSMSGLIST, NEAR *NPTRANSMSGLIST, FAR *LPTRANSMSGLIST;

/* Input context messages, flags and IME properties. */
#ifndef IMMGWL_IMC
#define IMMGWL_IMC 0
#endif
#ifndef IMMGWL_PRIVATE
#define IMMGWL_PRIVATE (sizeof(LONG))
#endif
#ifndef IMMGWLP_IMC
#define IMMGWLP_IMC 0
#endif
#ifndef IMMGWLP_PRIVATE
#define IMMGWLP_PRIVATE (sizeof(LONG_PTR))
#endif
#ifndef IMC_GETSOFTKBDFONT
#define IMC_GETSOFTKBDFONT 0x0011
#endif
#ifndef IMC_SETSOFTKBDFONT
#define IMC_SETSOFTKBDFONT 0x0012
#endif
#ifndef IMC_GETSOFTKBDPOS
#define IMC_GETSOFTKBDPOS 0x0013
#endif
#ifndef IMC_SETSOFTKBDPOS
#define IMC_SETSOFTKBDPOS 0x0014
#endif
#ifndef IMC_GETSOFTKBDSUBTYPE
#define IMC_GETSOFTKBDSUBTYPE 0x0015
#endif
#ifndef IMC_SETSOFTKBDSUBTYPE
#define IMC_SETSOFTKBDSUBTYPE 0x0016
#endif
#ifndef IMC_SETSOFTKBDDATA
#define IMC_SETSOFTKBDDATA 0x0018
#endif
#ifndef NI_CONTEXTUPDATED
#define NI_CONTEXTUPDATED 0x0003
#endif
#ifndef IMN_SOFTKBDDESTROYED
#define IMN_SOFTKBDDESTROYED 0x0011
#endif
#ifndef IME_SYSINFO_WINLOGON
#define IME_SYSINFO_WINLOGON 0x0001
#endif
#ifndef IME_SYSINFO_WOW16
#define IME_SYSINFO_WOW16 0x0002
#endif
#ifndef INIT_STATUSWNDPOS
#define INIT_STATUSWNDPOS 0x00000001
#endif
#ifndef INIT_CONVERSION
#define INIT_CONVERSION 0x00000002
#endif
#ifndef INIT_SENTENCE
#define INIT_SENTENCE 0x00000004
#endif
#ifndef INIT_LOGFONT
#define INIT_LOGFONT 0x00000008
#endif
#ifndef INIT_COMPFORM
#define INIT_COMPFORM 0x00000010
#endif
#ifndef INIT_SOFTKBDPOS
#define INIT_SOFTKBDPOS 0x00000020
#endif
#ifndef IME_PROP_END_UNLOAD
#define IME_PROP_END_UNLOAD 0x00000001
#endif
#ifndef IME_PROP_KBD_CHAR_FIRST
#define IME_PROP_KBD_CHAR_FIRST 0x00000002
#endif
#ifndef IME_PROP_IGNORE_UPKEYS
#define IME_PROP_IGNORE_UPKEYS 0x00000004
#endif
#ifndef IME_PROP_NEED_ALTKEY
#define IME_PROP_NEED_ALTKEY 0x00000008
#endif
#ifndef IME_PROP_NO_KEYS_ON_CLOSE
#define IME_PROP_NO_KEYS_ON_CLOSE 0x00000010
#endif
#ifndef SOFTKEYBOARD_TYPE_T1
#define SOFTKEYBOARD_TYPE_T1 0x0001
#endif
#ifndef SOFTKEYBOARD_TYPE_C1
#define SOFTKEYBOARD_TYPE_C1 0x0002
#endif

/* The input context and its components. */
LPINPUTCONTEXT WINAPI ImmLockIMC(HIMC hIMC);
BOOL WINAPI ImmUnlockIMC(HIMC hIMC);
DWORD WINAPI ImmGetIMCLockCount(HIMC hIMC);
HIMCC WINAPI ImmCreateIMCC(DWORD dwSize);
HIMCC WINAPI ImmDestroyIMCC(HIMCC hIMCC);
LPVOID WINAPI ImmLockIMCC(HIMCC hIMCC);
BOOL WINAPI ImmUnlockIMCC(HIMCC hIMCC);
DWORD WINAPI ImmGetIMCCLockCount(HIMCC hIMCC);
HIMCC WINAPI ImmReSizeIMCC(HIMCC hIMCC, DWORD dwSize);
DWORD WINAPI ImmGetIMCCSize(HIMCC hIMCC);

/* Send the messages of the message buffer (hMsgBuf) to the window. */
BOOL WINAPI ImmGenerateMessage(HIMC hIMC);
/* Send a WM_IME_REQUEST message to the window of the input context. */
LRESULT WINAPI ImmRequestMessageA(HIMC hIMC, WPARAM wParam, LPARAM lParam);
LRESULT WINAPI ImmRequestMessageW(HIMC hIMC, WPARAM wParam, LPARAM lParam);
#define ImmRequestMessage __MINGW_NAME_AW(ImmRequestMessage)

/* Soft keyboards. */
HWND WINAPI ImmCreateSoftKeyboard(UINT uType, HWND hOwner, int x, int y);
BOOL WINAPI ImmDestroySoftKeyboard(HWND hSoftKbdWnd);
BOOL WINAPI ImmShowSoftKeyboard(HWND hSoftKbdWnd, int nCmdShow);

/* IME hot keys. */
BOOL WINAPI ImmGetHotKey(DWORD dwHotKeyID, LPUINT lpuModifiers,
                         LPUINT lpuVKey, LPHKL lphKL);
BOOL WINAPI ImmSetHotKey(DWORD dwHotKeyID, UINT uModifiers, UINT uVKey,
                         HKL hKL);

/* The functions that an IME DLL exports. imm32.dll calls them. */
BOOL WINAPI ImeInquire(LPIMEINFO lpIMEInfo, LPTSTR lpszUIClass,
                       DWORD dwSystemInfoFlags);
DWORD WINAPI ImeConversionList(HIMC hIMC, LPCTSTR lpSrc,
                               LPCANDIDATELIST lpDst, DWORD dwBufLen,
                               UINT uFlag);
BOOL WINAPI ImeConfigure(HKL hKL, HWND hWnd, DWORD dwMode, LPVOID lpData);
BOOL WINAPI ImeDestroy(UINT uReserved);
LRESULT WINAPI ImeEscape(HIMC hIMC, UINT uEscape, LPVOID lpData);
BOOL WINAPI ImeProcessKey(HIMC hIMC, UINT uVirKey, LPARAM lParam,
                          CONST LPBYTE lpbKeyState);
BOOL WINAPI ImeSelect(HIMC hIMC, BOOL fSelect);
BOOL WINAPI ImeSetActiveContext(HIMC hIMC, BOOL fFlag);
UINT WINAPI ImeToAsciiEx(UINT uVirKey, UINT uScanCode,
                         CONST LPBYTE lpbKeyState,
                         LPTRANSMSGLIST lpTransMsgList, UINT fuState,
                         HIMC hIMC);
BOOL WINAPI NotifyIME(HIMC hIMC, DWORD dwAction, DWORD dwIndex,
                      DWORD dwValue);
BOOL WINAPI ImeRegisterWord(LPCTSTR lpszReading, DWORD dwStyle,
                            LPCTSTR lpszString);
BOOL WINAPI ImeUnregisterWord(LPCTSTR lpszReading, DWORD dwStyle,
                              LPCTSTR lpszString);
UINT WINAPI ImeGetRegisterWordStyle(UINT nItem, LPSTYLEBUF lpStyleBuf);
UINT WINAPI ImeEnumRegisterWord(REGISTERWORDENUMPROC lpfnEnumProc,
                                LPCTSTR lpszReading, DWORD dwStyle,
                                LPCTSTR lpszString, LPVOID lpData);
BOOL WINAPI ImeSetCompositionString(HIMC hIMC, DWORD dwIndex,
                                    LPVOID lpComp, DWORD dwCompLen,
                                    LPVOID lpRead, DWORD dwReadLen);
DWORD WINAPI ImeGetImeMenuItems(HIMC hIMC, DWORD dwFlags, DWORD dwType,
                                LPIMEMENUITEMINFO lpImeParentMenu,
                                LPIMEMENUITEMINFO lpImeMenu,
                                DWORD dwSize);

#ifdef __cplusplus
}
#endif

#endif /* _IMMDEV_ */
