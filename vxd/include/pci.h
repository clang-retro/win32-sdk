/* pci.h: The PCI bus: the configuration space layout
   and the PCI enumerator's constants.

   SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
   Copyright (C) clang-retro contributors.

   Each name here is documented in Microsoft's DDK documentation
   (the Windows 3.1 Virtual Device Adaptation Guide and the 95, 98
   and ME DDK help), in Ralf Brown's Interrupt List or in mingw-w64,
   or is a type that a documented declaration needs. Values and
   layouts that the documentation does not give are interface facts
   from the 95, 98 and ME DDKs. No text of a DDK header is used. Each
   declaration is under the first VXD_WINVER that has it. */
#ifndef VXD_PCI_H
#define VXD_PCI_H

#include <vxd.h>
#include <vxdtypes.h>
#include <configmg.h>

#pragma pack(push, 1)
#define PCI_ENUM_FUNC_GET_DEVICE_INFO 0
#define PCI_ENUM_FUNC_SET_DEVICE_INFO 1
#if VXD_WINVER >= 0x040A
struct _REGS {
  ULONG rEAX;
  ULONG rEBX;
  ULONG rECX;
  ULONG rEDX;
  ULONG rESI;
  ULONG rEDI;
};
typedef struct _REGS REGS;
#endif

#pragma pack(pop)

#endif
