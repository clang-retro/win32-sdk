/* ivt.h: IOS's vector table. (In the DDKs'
   block/inc.)

   SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
   Copyright (C) clang-retro contributors.

   Each name here is documented in Microsoft's DDK documentation
   (the Windows 3.1 Virtual Device Adaptation Guide and the 95, 98
   and ME DDK help), in Ralf Brown's Interrupt List or in mingw-w64,
   or is a type that a documented declaration needs. Values and
   layouts that the documentation does not give are interface facts
   from the 95, 98 and ME DDKs. No text of a DDK header is used. Each
   declaration is under the first VXD_WINVER that has it. */
#ifndef VXD_IVT_H
#define VXD_IVT_H

#include <vxd.h>
#include <vxdtypes.h>

#pragma pack(push, 1)
struct IVT {
  ULONG IVT_ios_mem_virtual;
  PVOID IVT_ios_mem_phys;
  ULONG IVT_first_dvt;
};
typedef struct IVT _IVT;

#pragma pack(pop)

#endif
