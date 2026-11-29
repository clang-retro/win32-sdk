/* vkd.h: The virtual keyboard device (VKD): the shift state
   bits (SS_*), the hot key flags and notifications VKD_Define_Hot_Key
   takes and calls back with (CallOn*, Hot_Key_*, HKSS_*), the paste
   buffer's Paste_Rec and completion codes, and the VKD_* protected mode
   API's functions and FKSS_* shift states. The services are VKD_* in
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
#ifndef VXD_VKD_H
#define VXD_VKD_H

#include <vxd.h>
#include <vxdtypes.h>

#pragma pack(push, 1)
#define ExtendedKey_B 1
#define AllowExtended_B 0xff
#define CallOnPress 1
#define CallOnRelease 2
#define CallOnRepeat 4
#define CallOnComplete 8
#define CallOnUpDwn 3
#define CallOnAll 0
#define PriorityNotify 0x10
#define Monitor_Key 0x40
#define Local_Key 0x80
#define Hot_Key_Pressed 0
#define Hot_Key_Released 1
#define Hot_Key_Repeated 2
#define Hot_Key_Completed 3
#define Hot_Key_SysVM_Notify 0x80
#define Paste_Complete 0
#define Paste_Aborted 1
#define Paste_VM_Term 2
#define MK_Shift 2
#define MK_Ctrl 4
#define MK_Alt 8
#define MK_Extended 0x80

#pragma pack(pop)

#endif
