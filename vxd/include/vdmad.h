/* vdmad.h: The virtual DMA device: DMA_* modes and flags and the
   structures of a DMA region and buffer.

   SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
   Copyright (C) clang-retro contributors.

   Each name here is documented in Microsoft's DDK documentation
   (the Windows 3.1 Virtual Device Adaptation Guide and the 95, 98
   and ME DDK help), in Ralf Brown's Interrupt List or in mingw-w64,
   or is a type that a documented declaration needs. Values and
   layouts that the documentation does not give are interface facts
   from the 95, 98 and ME DDKs. No text of a DDK header is used. Each
   declaration is under the first VXD_WINVER that has it. */
#ifndef VXD_VDMAD_H
#define VXD_VDMAD_H

#include <vxd.h>
#include <vxdtypes.h>

#pragma pack(push, 1)
#define DMA_masked 0x01
#define DMA_requested 0x02
#define DMA_Not_Contiguous 0x01
#define DMA_Not_Aligned 0x02
#define DMA_Lock_Failed 0x03
#define DMA_Buffer_Too_Small 0x05
#define DMA_Buffer_In_Use 0x06
#define DMA_Invalid_Buffer 0x0A
#define DMA_Copy_Out_Range 0x0B
struct DMA_Descriptor_Struc {
  ULONG DDS_size;
  ULONG DDS_linear;
  WORD DDS_seg;
  WORD DDS_bufferID;
  ULONG DDS_physical;
};
struct Extended_DDS_Struc {
  ULONG EDDS_size;
  ULONG EDDS_linear;
  WORD EDDS_seg;
  WORD EDDS_reserved;
  WORD DDS_avail;
  WORD DDS_used;
};

#pragma pack(pop)

#endif
