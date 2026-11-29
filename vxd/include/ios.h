/* ios.h: The I/O supervisor (IOS): the layers of
   its calldown chain, the DCB a port driver makes for each device and
   the flags of both.

   SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
   Copyright (C) clang-retro contributors.

   Each name here is documented in Microsoft's DDK documentation
   (the Windows 3.1 Virtual Device Adaptation Guide and the 95, 98
   and ME DDK help), in Ralf Brown's Interrupt List or in mingw-w64,
   or is a type that a documented declaration needs. Values and
   layouts that the documentation does not give are interface facts
   from the 95, 98 and ME DDKs. No text of a DDK header is used. Each
   declaration is under the first VXD_WINVER that has it. */
#ifndef VXD_IOS_H
#define VXD_IOS_H

#include <vxd.h>
#include <vxdtypes.h>

#pragma pack(push, 1)
#define IOSEA_LOCK_THREAD 0x0100

#pragma pack(pop)

#endif
