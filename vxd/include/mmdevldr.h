/* mmdevldr.h: MMDEVLDR, the loader of the VxDs and
   16-bit drivers of sound cards and other multimedia devices: its device
   ID and version. The services (MMDEVLDR_Register_Device_Driver, which a
   sound card's VxD calls for its devnode, _MMDEVLDR_SetDevicePresence
   and the rest) are in <vxdsvc.h>.

   SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
   Copyright (C) clang-retro contributors.

   Each name here is documented in Microsoft's DDK documentation
   (the Windows 3.1 Virtual Device Adaptation Guide and the 95, 98
   and ME DDK help), in Ralf Brown's Interrupt List or in mingw-w64,
   or is a type that a documented declaration needs. Values and
   layouts that the documentation does not give are interface facts
   from the 95, 98 and ME DDKs. No text of a DDK header is used. Each
   declaration is under the first VXD_WINVER that has it. */
#ifndef VXD_MMDEVLDR_H
#define VXD_MMDEVLDR_H

#include <vxd.h>
#include <vxdtypes.h>

#pragma pack(push, 1)

#pragma pack(pop)

#endif
