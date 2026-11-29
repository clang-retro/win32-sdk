/* vpicd.h: The virtualized interrupt controller: the VPICD_* flags
   and the structures for virtualizing an IRQ.

   SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
   Copyright (C) clang-retro contributors.

   Each name here is documented in Microsoft's DDK documentation
   (the Windows 3.1 Virtual Device Adaptation Guide and the 95, 98
   and ME DDK help), in Ralf Brown's Interrupt List or in mingw-w64,
   or is a type that a documented declaration needs. Values and
   layouts that the documentation does not give are interface facts
   from the 95, 98 and ME DDKs. No text of a DDK header is used. Each
   declaration is under the first VXD_WINVER that has it. */
#ifndef VXD_VPICD_H
#define VXD_VPICD_H

#include <vxd.h>
#include <vxdtypes.h>

#pragma pack(push, 1)
#define VPICD_STAT_IRET_PENDING 0x01
#define VPICD_STAT_IN_SERVICE 0x02
#define VPICD_STAT_PHYS_MASK 0x04
#define VPICD_STAT_PHYS_IN_SERV 0x08
#define VPICD_STAT_VIRT_MASK 0x10
#define VPICD_STAT_VIRT_REQ 0x20
#define VPICD_STAT_PHYS_REQ 0x40
#define VPICD_STAT_VIRT_DEV_REQ 0x80
#define VPICD_STAT_GLOBAL 0x0100
#define VPICD_STAT_OWNED_BY_VM 0x0200
#define VPICD_OPT_VIRT_INT_REJECT 0x10
#define VPICD_OPT_SHARE_PMODE_ONLY 0x20
#define VPICD_FDO_NO_CONTENTION 0x00010000
#define VPICD_FDO_FAVOR_FOCUS 0x00020000
typedef struct VPICD_IRQ_Descriptor VID;

#pragma pack(pop)

#endif
