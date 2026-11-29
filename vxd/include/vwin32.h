/* vwin32.h: VWIN32, the Win32 side of the VMM: the structures for
   events, APCs, threads and the Win32 services (DIOCParams is in
   <vxd.h>).

   SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
   Copyright (C) clang-retro contributors.

   Each name here is documented in Microsoft's DDK documentation
   (the Windows 3.1 Virtual Device Adaptation Guide and the 95, 98
   and ME DDK help), in Ralf Brown's Interrupt List or in mingw-w64,
   or is a type that a documented declaration needs. Values and
   layouts that the documentation does not give are interface facts
   from the 95, 98 and ME DDKs. No text of a DDK header is used. Each
   declaration is under the first VXD_WINVER that has it. */
#ifndef VXD_VWIN32_H
#define VXD_VWIN32_H

#include <vxd.h>
#include <vxdtypes.h>

#pragma pack(push, 1)
struct vseb_s {
  DWORD vseb_resp;
  WORD vseb_b3;
  WORD vseb_b2;
  WORD vseb_b1;
  DWORD vseb_pszCaption;
  DWORD vseb_pszText;
};
typedef struct vseb_s VSEB;
typedef struct DIOCParams DIOCPARAMETERS;
struct _OVERLAPPED {
  DWORD O_Internal;
  DWORD O_InternalHigh;
  DWORD O_Offset;
  DWORD O_OffsetHigh;
  HANDLE O_hEvent;
};
typedef struct _OVERLAPPED OVERLAPPED;

#pragma pack(pop)

#endif
