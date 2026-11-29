/* shell.h: The SHELL device: message box flags and the
   structures of its services and its broadcast and Windows event
   hooks.

   SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
   Copyright (C) clang-retro contributors.

   Each name here is documented in Microsoft's DDK documentation
   (the Windows 3.1 Virtual Device Adaptation Guide and the 95, 98
   and ME DDK help), in Ralf Brown's Interrupt List or in mingw-w64,
   or is a type that a documented declaration needs. Values and
   layouts that the documentation does not give are interface facts
   from the 95, 98 and ME DDKs. No text of a DDK header is used. Each
   declaration is under the first VXD_WINVER that has it. */
#ifndef VXD_SHELL_H
#define VXD_SHELL_H

#include <vxd.h>
#include <vxdtypes.h>

#pragma pack(push, 1)
#define MB_ABORTRETRYIGNORE 0x02
#define MB_YESNOCANCEL 0x03
#define MB_RETRYCANCEL 0x05
#define MB_ICONHAND 0x10
#define MB_DEFBUTTON1 0x00
#define MB_DEFBUTTON2 0x0100
#define MB_DEFBUTTON3 0x0200
#define MB_APPLMODAL 0x00
#define MB_NOFOCUS 0x8000
#define IDABORT 3
#define IDRETRY 4
#define IDIGNORE 5
#define SPM_UM_DoNotWaitForCrit 0x00020000
#define SPM_UM_AlwaysSchedule 0x00080000
#define SGVMI_Windowed 0x04
#define SGVMI_ALTTABdis 0x20
#define SGVMI_ALTESCdis 0x40
#define SGVMI_ALTSPACEdis 0x80
#define SGVMI_ALTENTERdis 0x0100
#define SGVMI_ALTPRTSCdis 0x0200
#define SGVMI_PRTSCdis 0x0400
#define SGVMI_CTRLESCdis 0x0800
#define SGVMI_HasHotKey 0x4000
#define SGVMI_Polling 0x1000
#define SGVMI_FastPaste 0x00020000
#define SGVMI_NoHMA 0x2000
#define SGVMI_XMS_Lock 0x00010000
#define SGVMI_EMS_Lock 0x8000
#define SGVMI_V86_Lock 0x00040000
#define SGVMI_ClsExit 0x40000000
#define LMEM_FIXED 0x00
#define LMEM_ZEROINIT 0x40
#define LPTR 0x40
#define LMEM_STRING 0x00010000
#define CAAFL_RING0 0x01
#define CAAFL_TIMEOUT 0x02
struct _SHEXPACKET {
  DWORD dwTotalSize;
  DWORD dwSize;
  DWORD ibOp;
  DWORD ibFile;
  DWORD ibParams;
  DWORD ibDir;
  DWORD dwReserved;
  DWORD nCmdShow;
};
typedef struct _SHEXPACKET SHEXPACKET;
#if VXD_WINVER >= 0x045A
typedef struct _SHEXPACKET *PSHEXPACKET;
#endif

#pragma pack(pop)

#endif
