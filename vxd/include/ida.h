/* ida.h: The IOS data
   area (IDA) of IOS's global data. (In the DDKs' block/inc.)

   SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
   Copyright (C) clang-retro contributors.

   Each name here is documented in Microsoft's DDK documentation
   (the Windows 3.1 Virtual Device Adaptation Guide and the 95, 98
   and ME DDK help), in Ralf Brown's Interrupt List or in mingw-w64,
   or is a type that a documented declaration needs. Values and
   layouts that the documentation does not give are interface facts
   from the 95, 98 and ME DDKs. No text of a DDK header is used. Each
   declaration is under the first VXD_WINVER that has it. */
#ifndef VXD_IDA_H
#define VXD_IDA_H

#include <vxd.h>
#include <vxdtypes.h>

#pragma pack(push, 1)
#define IDAF_BOOT_COMPLETE 0x01
#define IDAF_REAL_MODE_ONLY 0x02
#define IDAF_BIG_MEMORY 0x40
#define IDAF_PUNT_CDS 0x0800
#define IDAF_MSCDEX_PRESENT 0x1000
#define IDAF_DOS_PAGER 0x2000
#define IDAF_SHUTDOWN 0x4000
#define IS_ISA 0x01
#define IS_EISA 0x02
#define IS_MCA 0x04
#define IS_FAMILY3 0x08
struct IDA {
  ULONG IDA_first_ice;
  ULONG IDA_current_ice;
  ULONG IDA_ios_mem_phys;
  ULONG IDA_current_ice_len;
  ULONG IDA_ios_timer;
  ULONG IDA_ios_counter;
  ULONG IDA_start_eci;
  ULONG IDA_start_cct;
  CHAR IDA_esdi_p_in_use;
  CHAR IDA_esdi_s_in_use;
  CHAR IDA_Num_Floppies;
  CHAR PAD0;
  USHORT IDA_platform;
  USHORT PAD1;
  ULONG IDA_flags;
  PVOID IDA_platform_config_data;
  PVOID IDA_first_dcb;
  PVOID IDA_logical_dev_map;
  PVOID IDA_physical_dev_map;
  PVOID IDA_rmm_phys_dcb;
  PVOID IDA_first_vrp;
  ULONG IDA_drive_letter_map;
  ULONG IDA_cdrom_letter_map;
  ULONG IDA_rmd_ptr;
  ULONG IDA_aspi_cam_rmds;
  ULONG IDA_big_mem_buf_virt;
  ULONG IDA_big_mem_buf_phys;
  ULONG IDA_big_mem_buf_size;
  ULONG IDA_ios_mem_pool_size;
  ULONG IDA_dbl_vol_map;
  ULONG IDA_ontrack_data;
  USHORT IDA_rm_irq;
};
typedef struct IDA IDA;
typedef struct IDA *pIDA;

#pragma pack(pop)

#endif
