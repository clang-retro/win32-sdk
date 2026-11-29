/* vcache.h: VCACHE, the block cache file systems use: its buffer
   handles, flags and structures.

   SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
   Copyright (C) clang-retro contributors.

   Each name here is documented in Microsoft's DDK documentation
   (the Windows 3.1 Virtual Device Adaptation Guide and the 95, 98
   and ME DDK help), in Ralf Brown's Interrupt List or in mingw-w64,
   or is a type that a documented declaration needs. Values and
   layouts that the documentation does not give are interface facts
   from the 95, 98 and ME DDKs. No text of a DDK header is used. Each
   declaration is under the first VXD_WINVER that has it. */
#ifndef VXD_VCACHE_H
#define VXD_VCACHE_H

#include <vxd.h>
#include <vxdtypes.h>

#pragma pack(push, 1)
#define VCFB_Create 0x01
#define VCFB_Hold 0x02
#define VCFB_MakeMRU 0x04
#define VCFB_LowPri 0x08
#define VCFB_MustCreate 0x10
#define VCFB_RemoveFromLRU 0x20
typedef unsigned long HLOOKUP;

#pragma pack(pop)

#endif
