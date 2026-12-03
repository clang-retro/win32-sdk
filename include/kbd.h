/*
 * <kbd.h>: the tables of a keyboard layout DLL (kbdXX.dll). The layout
 * DLL exports KbdLayerDescriptor, which returns a pointer to its
 * KBDTABLES. win32k.sys reads the tables to change scan codes to virtual
 * keys and virtual keys to characters. The T* and X* macros give the
 * virtual key of each scan code of keyboard type KBD_TYPE.
 *
 * Only KBD_TYPE 4 (the 101/102-key keyboard, the default) has T* and X*
 * macros. Layouts for the Japanese and Korean keyboard types (7 and 8)
 * must define their own scan code table.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _KBD_
#define _KBD_

#include <windows.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Pointers in the tables are 64-bit in the layout DLLs of WOW64. */
#ifdef BUILD_WOW6432
#define KBD_LONG_POINTER __ptr64
#else
#define KBD_LONG_POINTER
#endif

#ifndef KBD_TYPE
#define KBD_TYPE 4
#endif

/* The keyboard types (dwType of KBDTABLES). */
#define KEYBOARD_TYPE_GENERIC_101 4
#define KEYBOARD_TYPE_JAPAN 7
#define KEYBOARD_TYPE_KOREA 8
#define KEYBOARD_TYPE_UNKNOWN 0x51

/* The scan code flags of ausVK, pVSCtoVK_E0 and pVSCtoVK_E1. */
#define KBDEXT (USHORT)0x0100
#define KBDMULTIVK (USHORT)0x0200
#define KBDSPECIAL (USHORT)0x0400
#define KBDNUMPAD (USHORT)0x0800
#define KBDUNICODE (USHORT)0x1000
#define KBDINJECTEDVK (USHORT)0x2000
#define KBDMAPPEDVK (USHORT)0x4000
#define KBDBREAK (USHORT)0x8000

/* The virtual key of no key, and other virtual keys of layout DLLs. */
#define VK__none_ 0xFF
#define VK_ABNT_C1 0xC1
#define VK_ABNT_C2 0xC2
#define VK_DBE_ALPHANUMERIC 0xf0
#define VK_DBE_KATAKANA 0xf1
#define VK_DBE_HIRAGANA 0xf2
#define VK_DBE_SBCSCHAR 0xf3
#define VK_DBE_DBCSCHAR 0xf4
#define VK_DBE_ROMAN 0xf5
#define VK_DBE_NOROMAN 0xf6
#define VK_DBE_ENTERWORDREGISTERMODE 0xf7
#define VK_DBE_ENTERIMECONFIGMODE 0xf8
#define VK_DBE_FLUSHSTRING 0xf9
#define VK_DBE_CODEINPUT 0xfa
#define VK_DBE_NOCODEINPUT 0xfb
#define VK_DBE_DETERMINESTRING 0xfc
#define VK_DBE_ENTERDLGCONVERSIONMODE 0xfd

/* The shift states: bits of MODIFIERS.ModNumber's index. */
#define KBDBASE 0
#define KBDSHIFT 1
#define KBDCTRL 2
#define KBDALT 4
#define KBDKANA 8
#define KBDROYA 0x10
#define KBDLOYA 0x20
#define KBDGRPSELTAP 0x80

/* A virtual key and its modifier bit. */
typedef struct {
  BYTE Vk;
  BYTE ModBits;
} VK_TO_BIT, *KBD_LONG_POINTER PVK_TO_BIT;

/* The modifier keys and the column of VK_TO_WCHARS for each shift
 * state. */
typedef struct {
  PVK_TO_BIT pVkToBit;
  WORD wMaxModBits;
  BYTE ModNumber[];
} MODIFIERS, *KBD_LONG_POINTER PMODIFIERS;

#define SHFT_INVALID 0x0F

/* The characters of a virtual key in each shift state. */
#define TYPEDEF_VK_TO_WCHARS(n) \
  typedef struct _VK_TO_WCHARS##n { \
    BYTE VirtualKey; \
    BYTE Attributes; \
    WCHAR wch[n]; \
  } VK_TO_WCHARS##n, *KBD_LONG_POINTER PVK_TO_WCHARS##n;

TYPEDEF_VK_TO_WCHARS(1)
TYPEDEF_VK_TO_WCHARS(2)
TYPEDEF_VK_TO_WCHARS(3)
TYPEDEF_VK_TO_WCHARS(4)
TYPEDEF_VK_TO_WCHARS(5)
TYPEDEF_VK_TO_WCHARS(6)
TYPEDEF_VK_TO_WCHARS(7)
TYPEDEF_VK_TO_WCHARS(8)
TYPEDEF_VK_TO_WCHARS(9)
TYPEDEF_VK_TO_WCHARS(10)

/* The attributes of VK_TO_WCHARS and the special characters of wch. */
#define CAPLOK 0x01
#define SGCAPS 0x02
#define CAPLOKALTGR 0x04
#define KANALOK 0x08
#define GRPSELTAP 0x80
#define WCH_NONE 0xF000
#define WCH_DEAD 0xF001
#define WCH_LGTR 0xF002

/* One table of VK_TO_WCHARS, all with nModifications characters. */
typedef struct _VK_TO_WCHAR_TABLE {
  PVK_TO_WCHARS1 pVkToWchars;
  BYTE nModifications;
  BYTE cbSize;
} VK_TO_WCHAR_TABLE, *KBD_LONG_POINTER PVK_TO_WCHAR_TABLE;

/* A dead key: the low word of dwBoth is the character, the high word the
 * accent. */
typedef struct {
  DWORD dwBoth;
  WCHAR wchComposed;
  USHORT uFlags;
} DEADKEY, *KBD_LONG_POINTER PDEADKEY;

#define DEADTRANS(ch, accent, comp, flags) \
  { MAKELONG(ch, accent), comp, flags }
#define DKF_DEAD 0x0001

/* The characters of a ligature: a virtual key, its shift state and up
 * to n characters. */
#define TYPEDEF_LIGATURE(n) \
  typedef struct _LIGATURE##n { \
    BYTE VirtualKey; \
    WORD ModificationNumber; \
    WCHAR wch[n]; \
  } LIGATURE##n, *KBD_LONG_POINTER PLIGATURE##n;

TYPEDEF_LIGATURE(1)
TYPEDEF_LIGATURE(2)
TYPEDEF_LIGATURE(3)
TYPEDEF_LIGATURE(4)
TYPEDEF_LIGATURE(5)

/* The name of a key. */
typedef struct {
  BYTE vsc;
  WCHAR *KBD_LONG_POINTER pwsz;
} VSC_LPWSTR, *KBD_LONG_POINTER PVSC_LPWSTR;

typedef WCHAR *KBD_LONG_POINTER DEADKEY_LPWSTR;

/* A scan code (after E0 or E1) and its virtual key. */
typedef struct _VSC_VK {
  BYTE Vsc;
  USHORT Vk;
} VSC_VK, *KBD_LONG_POINTER PVSC_VK;

/* A virtual key and its scan code. */
typedef struct _VK_VSC {
  BYTE Vk;
  BYTE Vsc;
} VK_VSC, *KBD_LONG_POINTER PVK_VSC;

/* The tables of a layout. */
typedef struct tagKbdLayer {
  PMODIFIERS pCharModifiers;
  PVK_TO_WCHAR_TABLE pVkToWcharTable;
  PDEADKEY pDeadKey;
  PVSC_LPWSTR pKeyNames;
  PVSC_LPWSTR pKeyNamesExt;
  WCHAR *KBD_LONG_POINTER *KBD_LONG_POINTER pKeyNamesDead;
  USHORT *KBD_LONG_POINTER pusVSCtoVK;
  BYTE bMaxVSCtoVK;
  PVSC_VK pVSCtoVK_E0;
  PVSC_VK pVSCtoVK_E1;
  DWORD fLocaleFlags;
  BYTE nLgMax;
  BYTE cbLgEntry;
  PLIGATURE1 pLigature;
  DWORD dwType;
  DWORD dwSubType;
} KBDTABLES, *KBD_LONG_POINTER PKBDTABLES;

/* fLocaleFlags: the version in the high word, the flags in the low
 * word. */
#define KBD_VERSION 1
#define GET_KBD_VERSION(p) (HIWORD((p)->fLocaleFlags))
#define KLLF_ALTGR 0x0001
#define KLLF_SHIFTLOCK 0x0002
#define KLLF_LRM_RLM 0x0004
#define KLLF_LAYOUT_ATTRS (KLLF_SHIFTLOCK | KLLF_ALTGR | KLLF_LRM_RLM)
#define KLLF_GLOBAL_ATTRS (KLLF_SHIFTLOCK)

/* The NLS tables of the Far East layouts (KbdNlsLayerDescriptor). */
typedef struct _VK_FPARAM {
  BYTE NLSFEProcIndex;
  ULONG NLSFEProcParam;
} VK_FPARAM, *KBD_LONG_POINTER PVK_FPARAM;

typedef struct _VK_F {
  BYTE Vk;
  BYTE NLSFEProcType;
  BYTE NLSFEProcCurrent;
  BYTE NLSFEProcSwitch;
  VK_FPARAM NLSFEProc[8];
  VK_FPARAM NLSFEProcAlt[8];
} VK_F, *KBD_LONG_POINTER PVK_F;

typedef struct _KBDNLSTABLES {
  USHORT OEMIdentifier;
  USHORT LayoutInformation;
  UINT NumOfVkToF;
  PVK_F pVkToF;
  INT NumOfMouseVKey;
  USHORT *KBD_LONG_POINTER pusMouseVKey;
} KBDNLSTABLES, *KBD_LONG_POINTER PKBDNLSTABLES;

/* The layouts of a layout DLL with more than one (KbdLayerMultiDescriptor). */
#define KBDTABLE_MULTI_MAX 8

typedef struct tagKBDTABLE_DESC {
  WCHAR wszDllName[32];
  DWORD dwType;
  DWORD dwSubType;
} KBDTABLE_DESC, *KBD_LONG_POINTER PKBDTABLE_DESC;

typedef struct tagKBDTABLE_MULTI {
  UINT nTables;
  KBDTABLE_DESC aKbdTables[KBDTABLE_MULTI_MAX];
} KBDTABLE_MULTI, *KBD_LONG_POINTER PKBDTABLE_MULTI;

/* The keyboard type of a layout DLL (KbdLayerRealDllFile). */
typedef struct tagKBD_TYPE_INFO {
  DWORD dwVersion;
  DWORD dwType;
  DWORD dwSubType;
} KBD_TYPE_INFO, *KBD_LONG_POINTER PKBD_TYPE_INFO;

/* The scan codes of special keys. */
#define SCANCODE_LSHIFT 0x2A
#define SCANCODE_RSHIFT 0x36
#define SCANCODE_CTRL 0x1D
#define SCANCODE_ALT 0x38
#define SCANCODE_NUMPAD_FIRST 0x47
#define SCANCODE_NUMPAD_LAST 0x52
#define SCANCODE_LWIN 0x5B
#define SCANCODE_RWIN 0x5C
#define SCANCODE_THAI_LAYOUT_TOGGLE 0x29
#define EXTENDED_BIT 0x01000000
#define DONTCARE_BIT 0x02000000
#define FAKE_KEYSTROKE 0x02000000
#define ALTNUMPAD_BIT 0x04000000
#define SCANCODE_SIMULATED (FAKE_KEYSTROKE >> 16)

/* The accents of dead keys (combining characters). */
#define GRAVE 0x0300
#define ACUTE 0x0301
#define CIRCUMFLEX 0x0302
#define TILDE 0x0303
#define MACRON 0x0304
#define OVERSCORE 0x0305
#define BREVE 0x0306
#define DOT_ABOVE 0x0307
#define UMLAUT 0x0308
#define DIARESIS UMLAUT
#define HOOK_ABOVE 0x0309
#define RING 0x030A
#define DOUBLE_ACUTE 0x030B
#define HACEK 0x030C
#define CEDILLA 0x0327
#define OGONEK 0x0328
#define TONOS 0x0384
#define DIARESIS_TONOS 0x0385

#if KBD_TYPE == 4
/* The virtual key of each scan code (T*), of each scan code after E0
 * (X*) and after E1 (Y*), for the 101/102-key keyboard. */
#define _EQ(vk) (VK_##vk)
#define T00 _EQ(_none_)
#define T01 _EQ(ESCAPE)
#define T02 '1'
#define T03 '2'
#define T04 '3'
#define T05 '4'
#define T06 '5'
#define T07 '6'
#define T08 '7'
#define T09 '8'
#define T0A '9'
#define T0B '0'
#define T0C _EQ(OEM_MINUS)
#define T0D _EQ(OEM_PLUS)
#define T0E _EQ(BACK)
#define T0F _EQ(TAB)
#define T10 'Q'
#define T11 'W'
#define T12 'E'
#define T13 'R'
#define T14 'T'
#define T15 'Y'
#define T16 'U'
#define T17 'I'
#define T18 'O'
#define T19 'P'
#define T1A _EQ(OEM_4)
#define T1B _EQ(OEM_6)
#define T1C _EQ(RETURN)
#define T1D _EQ(LCONTROL)
#define T1E 'A'
#define T1F 'S'
#define T20 'D'
#define T21 'F'
#define T22 'G'
#define T23 'H'
#define T24 'J'
#define T25 'K'
#define T26 'L'
#define T27 _EQ(OEM_1)
#define T28 _EQ(OEM_7)
#define T29 _EQ(OEM_3)
#define T2A _EQ(LSHIFT)
#define T2B _EQ(OEM_5)
#define T2C 'Z'
#define T2D 'X'
#define T2E 'C'
#define T2F 'V'
#define T30 'B'
#define T31 'N'
#define T32 'M'
#define T33 _EQ(OEM_COMMA)
#define T34 _EQ(OEM_PERIOD)
#define T35 _EQ(OEM_2)
#define T36 _EQ(RSHIFT)
#define T37 _EQ(MULTIPLY)
#define T38 _EQ(LMENU)
#define T39 ' '
#define T3A _EQ(CAPITAL)
#define T3B _EQ(F1)
#define T3C _EQ(F2)
#define T3D _EQ(F3)
#define T3E _EQ(F4)
#define T3F _EQ(F5)
#define T40 _EQ(F6)
#define T41 _EQ(F7)
#define T42 _EQ(F8)
#define T43 _EQ(F9)
#define T44 _EQ(F10)
#define T45 _EQ(NUMLOCK)
#define T46 _EQ(SCROLL)
#define T47 _EQ(HOME)
#define T48 _EQ(UP)
#define T49 _EQ(PRIOR)
#define T4A _EQ(SUBTRACT)
#define T4B _EQ(LEFT)
#define T4C _EQ(CLEAR)
#define T4D _EQ(RIGHT)
#define T4E _EQ(ADD)
#define T4F _EQ(END)
#define T50 _EQ(DOWN)
#define T51 _EQ(NEXT)
#define T52 _EQ(INSERT)
#define T53 _EQ(DELETE)
#define T54 _EQ(SNAPSHOT)
#define T55 _EQ(_none_)
#define T56 _EQ(OEM_102)
#define T57 _EQ(F11)
#define T58 _EQ(F12)
#define T59 _EQ(CLEAR)
#define T5A _EQ(OEM_WSCTRL)
#define T5B _EQ(OEM_FINISH)
#define T5C _EQ(OEM_JUMP)
#define T5D _EQ(EREOF)
#define T5E _EQ(OEM_BACKTAB)
#define T5F _EQ(OEM_AUTO)
#define T60 _EQ(_none_)
#define T61 _EQ(_none_)
#define T62 _EQ(ZOOM)
#define T63 _EQ(HELP)
#define T64 _EQ(F13)
#define T65 _EQ(F14)
#define T66 _EQ(F15)
#define T67 _EQ(F16)
#define T68 _EQ(F17)
#define T69 _EQ(F18)
#define T6A _EQ(F19)
#define T6B _EQ(F20)
#define T6C _EQ(F21)
#define T6D _EQ(F22)
#define T6E _EQ(F23)
#define T6F _EQ(OEM_PA3)
#define T70 _EQ(_none_)
#define T71 _EQ(OEM_RESET)
#define T72 _EQ(_none_)
#define T73 _EQ(ABNT_C1)
#define T74 _EQ(_none_)
#define T75 _EQ(_none_)
#define T76 _EQ(F24)
#define T77 _EQ(_none_)
#define T78 _EQ(_none_)
#define T79 _EQ(_none_)
#define T7A _EQ(_none_)
#define T7B _EQ(OEM_PA1)
#define T7C _EQ(TAB)
#define T7D _EQ(_none_)
#define T7E _EQ(ABNT_C2)
#define T7F _EQ(OEM_PA2)
#define X10 _EQ(MEDIA_PREV_TRACK)
#define X19 _EQ(MEDIA_NEXT_TRACK)
#define X1C _EQ(RETURN)
#define X1D _EQ(RCONTROL)
#define X20 _EQ(VOLUME_MUTE)
#define X21 _EQ(LAUNCH_APP2)
#define X22 _EQ(MEDIA_PLAY_PAUSE)
#define X24 _EQ(MEDIA_STOP)
#define X2E _EQ(VOLUME_DOWN)
#define X30 _EQ(VOLUME_UP)
#define X32 _EQ(BROWSER_HOME)
#define X35 _EQ(DIVIDE)
#define X37 _EQ(SNAPSHOT)
#define X38 _EQ(RMENU)
#define X46 _EQ(CANCEL)
#define X47 _EQ(HOME)
#define X48 _EQ(UP)
#define X49 _EQ(PRIOR)
#define X4B _EQ(LEFT)
#define X4D _EQ(RIGHT)
#define X4F _EQ(END)
#define X50 _EQ(DOWN)
#define X51 _EQ(NEXT)
#define X52 _EQ(INSERT)
#define X53 _EQ(DELETE)
#define X5B _EQ(LWIN)
#define X5C _EQ(RWIN)
#define X5D _EQ(APPS)
#define X5E _EQ(POWER)
#define X5F _EQ(SLEEP)
#define X65 _EQ(BROWSER_SEARCH)
#define X66 _EQ(BROWSER_FAVORITES)
#define X67 _EQ(BROWSER_REFRESH)
#define X68 _EQ(BROWSER_STOP)
#define X69 _EQ(BROWSER_FORWARD)
#define X6A _EQ(BROWSER_BACK)
#define X6B _EQ(LAUNCH_APP1)
#define X6C _EQ(LAUNCH_MAIL)
#define X6D _EQ(LAUNCH_MEDIA_SELECT)
#define Y1D _EQ(PAUSE)
#endif

#ifdef __cplusplus
}
#endif

#endif /* _KBD_ */
