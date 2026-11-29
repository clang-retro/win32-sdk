/* drp.h: The driver registration packet (DRP)
   a layered block device driver gives IOS.

   SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
   Copyright (C) clang-retro contributors.

   Each name here is documented in Microsoft's DDK documentation
   (the Windows 3.1 Virtual Device Adaptation Guide and the 95, 98
   and ME DDK help), in Ralf Brown's Interrupt List or in mingw-w64,
   or is a type that a documented declaration needs. Values and
   layouts that the documentation does not give are interface facts
   from the 95, 98 and ME DDKs. No text of a DDK header is used. Each
   declaration is under the first VXD_WINVER that has it. */
#ifndef VXD_DRP_H
#define VXD_DRP_H

#include <vxd.h>
#include <vxdtypes.h>

#pragma pack(push, 1)
#define EyeCatcher 'XXXXXXXX'
#define DRP_FC_SCAN_DOWN 0x04
#define DRP_FC_IO_FOR_INQ_AEP 0x40
#define DRP_FC_HALF_SEC 0x2000
#define DRP_FC_1_SEC 0x2000
#define DRP_FC_2_SECS 0x4000
#define DRP_FC_4_SECS 0x8000
#define DRP_FC_DYNALOAD 0x00010000
#define DRP_FC_NEED_PRELOAD 0x00020000
#define DRP_FC_NEED_PRE_POST_LOAD 0x00040000
#define DRP_IF_ISA 0x01
#define DRP_IF_EISA 0x02
#define DRP_IF_MCA 0x04
#define DRP_IF_STD 0xFF
#define DRP_BT_ESDI 0x00
#define DRP_BT_SCSI 0x01
#define DRP_BT_FLOPPY 0x02
#define DRP_BT_SMART 0x03
#define DRP_BT_ABIOS 0x04
#define DRP_ESDI_PD_BIT 0x16
#define DRP_IFS 0x01
#define DRP_FSD 0x04
#define DRP_FSD_EXT_1 0x08
#define DRP_FSD_EXT_2 0x10
#define DRP_VOLTRK 0x20
#define DRP_CLASS_DRV 0x40
#define DRP_TSD 0x80
#define DRP_VSD_1 0x0100
#define DRP_VSD_2 0x0200
#define DRP_VSD_3 0x0400
#define DRP_SCSI_LAYER 0x0800
#define DRP_VSD_4 0x1000
#define DRP_VSD_5 0x2000
#define DRP_VSD_6 0x4000
#define DRP_VSD_7 0x8000
#define DRP_VSD_8 0x00010000
#define DRP_VSD_9 0x00020000
#define DRP_RESRVD18 0x00040000
#define DRP_MISC_PD 0x00080000
#define DRP_NT_MPD 0x00100000
#define DRP_NT_PD 0x00200000
#define DRP_ESDI_PD 0x00400000
#define DRP_ESDIEMUL_PD 0x00800000
#define DRP_ABIOS_PD 0x02000000
#define DRP_ABIOS_PREMPT_PD 0x04000000
#define DRP_NEC_FLOPPY 0x08000000
#define DRP_SOC_SER_DRV 0x20000000
#define DRP_SOC_DRV 0x40000000
#define DRP_IOS_REG (-2147483648)
#define DRP_REMAIN_RESIDENT 1
#define DRP_MINIMIZE 2
#define DRP_ABORT 3
#define DRP_INVALID_LAYER 4
struct DRP {
  CHAR DRP_eyecatch_str[8];
  ULONG DRP_LGN;
  PVOID DRP_aer;
  PVOID DRP_ilb;
  CHAR DRP_ascii_name[16];
  BYTE DRP_revision;
  ULONG DRP_feature_code;
  USHORT DRP_if_requirements;
  UCHAR DRP_bus_type;
  USHORT DRP_reg_result;
  ULONG DRP_reference_data;
  UCHAR DRP_reserved1[2];
  ULONG DRP_reserved2[1];
};
typedef struct DRP DRP;
typedef struct DRP *PDRP;

#pragma pack(pop)

#endif
