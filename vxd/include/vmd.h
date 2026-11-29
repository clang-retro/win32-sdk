/* vmd.h: The virtual mouse device (VMOUSE): the mouse types
   (VMD_Type_*), the VMDAPI_* functions, the Mouse_Instance a mini mouse
   driver fills in and its MIF_* flags, and the cursor drawing VxD
   interface (the cursor procedure's functions, DISPLAYMODEINFO, the text
   and graphics cursors and Int10Notify). The services are VMD_* in
   <vxdsvc.h>.

   SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
   Copyright (C) clang-retro contributors.

   Each name here is documented in Microsoft's DDK documentation
   (the Windows 3.1 Virtual Device Adaptation Guide and the 95, 98
   and ME DDK help), in Ralf Brown's Interrupt List or in mingw-w64,
   or is a type that a documented declaration needs. Values and
   layouts that the documentation does not give are interface facts
   from the 95, 98 and ME DDKs. No text of a DDK header is used. Each
   declaration is under the first VXD_WINVER that has it. */
#ifndef VXD_VMD_H
#define VXD_VMD_H

#include <vxd.h>
#include <vxdtypes.h>

#pragma pack(push, 1)
#define VMDAPI_GET_VERSION 0
#define VMDAPI_UPDATE_MOUSE_STATE 1
#define VMDAPI_QUERY_WINDOWED_MOUSE_SUPPORT 2
#define VMDAPI_SET_MOUSE_EVENT_CALLBACK 3
#define VMDAPI_SET_MOUSE_FOCUS 4
#define VMDAPI_GET_MOUSE_INFO 5
#define VMDAPI_SET_MOUSE_TYPE 0x100
#define VMDAPI_DETECT_MOUSE 0x101
#define VMDAPI_MOUSEDRV_CONSISTENT 0x103
#define VMD_Type_Undefined 0
#define VMD_Type_Bus 1
#define VMD_Type_Serial 2
#define VMD_Type_InPort 3
#define VMD_Type_PS2 4
#define VMD_Type_HP 5
#define VMD_Type_Serial_w_port 0x82
struct Mouse_Instance {
  WORD MI_Flags;
  WORD MI_IO_Base;
  BYTE MI_IRQNumber;
  BYTE MI_PortNum;
  WORD MI_MouseType;
  DWORD MI_Reference;
  DWORD MI_hDevNode;
  DWORD MI_hIRQ;
  DWORD MI_HWINT;
  DWORD MI_Reset;
  DWORD MI_Disable;
  DWORD MI_Initialize;
  DWORD MI_LoadHandle;
};
typedef struct Mouse_Instance Mouse_Instance;
#define MIF_Alloc 1
#define MIF_Active 2
#define MIF_Detected 4
#define MIF_BadDevNode 8
#define MIF_NewConfig 0x10
#define MIF_BadIO 0x20
#define MIF_BadIRQ 0x40
#define MIF_NoIRQ 0x80
#define MIF_BUSMOUSE 0x100
#define MIF_INPMOUSE 0x200
#define MIF_AUXMOUSE 0x400
#define MIF_OTHERMOUSE 0x800
struct Point_Struc {
  WORD PS_Y;
  WORD PS_X;
};
typedef struct Point_Struc Point_Struc;
struct DISPLAYMODEINFO {
  WORD wSize;
  WORD wFlags;
  BYTE DMI_Virtual_Cursor_Maximum[4];
  BYTE XChar;
  BYTE YChar;
  BYTE DMI_Cell_Dimensions[4];
  BYTE cBitsPerPixel;
  WORD wPageSize;
  BYTE MaxBlocks;
  BYTE XCursorMax;
  BYTE YCursorMax;
  BYTE bMaxTrail;
  BYTE cDrawPages;
};
typedef struct DISPLAYMODEINFO DISPLAYMODEINFO;
#define MI_GRAPHICSCURSOR 1
#define MI_COLORCURSOR 2
#define MI_NOCURSOR 4
struct CursorProcInfo {
  DWORD CursorProcAddress;
  DWORD NextCursorProcInfo;
  WORD Video_Mode_Low;
  WORD Video_Mode_High;
  BYTE Priority;
  WORD Flags;
};
typedef struct CursorProcInfo CursorProcInfo;
#define DC_SupportsOverride 1
struct TEXTCURSOR {
  WORD cbSize;
  DWORD dwOffset32Blocks;
  BYTE bFlags;
  BYTE cBlocks;
  WORD XORMask;
  WORD ANDMask;
};
typedef struct TEXTCURSOR TEXTCURSOR;
#define BF_HARDWARE 1
struct GRAPHICSCURSOR {
  WORD cbSize;
  DWORD dwOffset32Masks;
  WORD wWidth;
  WORD wHeight;
  WORD wHotX;
  WORD wHotY;
  WORD wType;
};
typedef struct GRAPHICSCURSOR GRAPHICSCURSOR;
#define SETTEXTCURSOR 0
#define SETGRAPHICSCURSOR 1
#define MOVECURSOR 2
#define REMOVECURSOR 3
#define SETDISPLAYMODE 4
#define SETDISPLAYPAGE 5
#define SAVERESTORESTATE 6
#define GETDISPLAYMODEINFO 7
#define QUERYDISPLAYMODE 8
#define SETCONDITIONALREGION 9
#define QUERYMEMORYUNDERCURSOR 0xa
#define SETCURSORTRAIL 0xb
#define RESETCURSORDRIVER 0xc

#pragma pack(pop)

#endif
