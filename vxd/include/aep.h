/* aep.h: The asynchronous
   event packets (AEP) IOS sends each driver's async event routine, and
   the AEP_* functions.

   SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
   Copyright (C) clang-retro contributors.

   Each name here is documented in Microsoft's DDK documentation
   (the Windows 3.1 Virtual Device Adaptation Guide and the 95, 98
   and ME DDK help), in Ralf Brown's Interrupt List or in mingw-w64,
   or is a type that a documented declaration needs. Values and
   layouts that the documentation does not give are interface facts
   from the 95, 98 and ME DDKs. No text of a DDK header is used. Each
   declaration is under the first VXD_WINVER that has it. */
#ifndef VXD_AEP_H
#define VXD_AEP_H

#include <vxd.h>
#include <vxdtypes.h>

#pragma pack(push, 1)
#define AEP_INITIALIZE 0
#define AEP_SYSTEM_CRIT_SHUTDOWN 1
#define AEP_BOOT_COMPLETE 2
#define AEP_CONFIG_DCB 3
#define AEP_UNCONFIG_DCB 4
#define AEP_IOP_TIMEOUT 5
#define AEP_DEVICE_INQUIRY 6
#define AEP_HALF_SEC 7
#define AEP_1_SEC 8
#define AEP_2_SECS 9
#define AEP_4_SECS 10
#define AEP_DBG_DOT_CMD 11
#define AEP_ASSOCIATE_DCB 12
#define AEP_REAL_MODE_HANDOFF 13
#define AEP_SYSTEM_SHUTDOWN 14
#define AEP_UNINITIALIZE 15
#define AEP_DCB_LOCK 16
#define AEP_MOUNT_NOTIFY 17
#define AEP_CREATE_VRP 18
#define AEP_DESTROY_VRP 19
#define AEP_REFRESH_DRIVE 20
#define AEP_PEND_UNCONFIG_DCB 21
#define AEP_SUCCESS 0
#define AEP_FAILURE (-1)
#define AEP_BI_FL_SCSI_SCAN_DOWN 0x01
#define AEP_BI_FL_SEND_CONFIG_AGAIN 0x02
#define AEP_NO_INQ_DATA 1
#define AEP_NO_MORE_DEVICES 2
#define AEP_D_C_NUM_1_PRES 0x01
#define AEP_D_C_NUM_2_PRES 0x02
#define AEP_D_C_NUM_3_PRES 0x04
#define MAX_DOT_CMD_KEYWORD_SIZE 16
struct AEPHDR {
  USHORT AEP_func;
  USHORT AEP_result;
  ULONG AEP_ddb;
  UCHAR AEP_lgn;
  UCHAR AEP_align[3];
};
typedef struct AEPHDR AEP;
typedef struct AEPHDR *PAEP;
struct AEP_bi_init {
  struct AEPHDR AEP_bi_i_hdr;
  ULONG AEP_bi_reference_data;
  UCHAR AEP_bi_flags;
  CHAR AEP_bi_i_max_target;
  CHAR AEP_bi_i_max_lun;
  ULONG AEP_bi_i_dcb;
  PVOID AEP_bi_i_hdevnode;
  PVOID AEP_bi_i_regkey;
  UCHAR AEP_bi_i_align[1];
};
typedef struct AEP_bi_init AEP_bi_init;
typedef struct AEP_bi_init *PAEP_bi_init;
struct AEP_inquiry_device {
  struct AEPHDR AEP_i_d_hdr;
  ULONG AEP_i_d_dcb;
};
typedef struct AEP_inquiry_device AEP_inquiry_device;
typedef struct AEP_inquiry_device *PAEP_inquiry_device;
struct AEP_bi_uninit {
  struct AEPHDR AEP_bi_u_hdr;
};
typedef struct AEP_bi_uninit AEP_bi_uninit;
typedef struct AEP_bi_uninit *PAEP_bi_uninit;
struct AEP_boot_done {
  struct AEPHDR AEP_b_d_hdr;
};
typedef struct AEP_boot_done AEP_boot_done;
typedef struct AEP_boot_done *PAEP_boot_done;
struct AEP_dcb_config {
  struct AEPHDR AEP_d_c_hdr;
  ULONG AEP_d_c_dcb;
};
typedef struct AEP_dcb_config AEP_dcb_config;
typedef struct AEP_dcb_config *PAEP_dcb_config;
struct AEP_dcb_unconfig {
  struct AEPHDR AEP_d_u_hdr;
  ULONG AEP_d_u_dcb;
};
typedef struct AEP_dcb_unconfig AEP_dcb_unconfig;
typedef struct AEP_dcb_unconfig *PAEP_dcb_unconfig;
struct AEP_dcb_unconfig_pend {
  struct AEPHDR AEP_d_u_p_hdr;
  ULONG AEP_d_u_p_dcb;
};
typedef struct AEP_dcb_unconfig_pend AEP_dcb_unconfig_pend;
typedef struct AEP_dcb_unconfig_pend *PAEP_dcb_unconfig_pend;
struct AEP_iop_timeout_occurred {
  struct AEPHDR AEP_i_t_o_hdr;
  ULONG AEP_i_t_o_iop;
};
typedef struct AEP_iop_timeout_occurred AEP_iop_timeout_occurred;
typedef struct AEP_iop_timeout_occurred *PAEP_iop_timeout_occurred;
#if VXD_WINVER >= 0x045A
struct AEP_dot_command {
  struct AEPHDR AEP_i_t_o_hdr;
  UCHAR AEP_d_c_flags;
  PVOID AEP_d_c_pkeyword;
  UCHAR AEP_d_c_key_len;
  ULONG AEP_d_c_num_1;
  ULONG AEP_d_c_num_2;
  ULONG AEP_d_c_num_3;
  USHORT AEP_d_c_reserved;
};
#else
struct AEP_dot_command {
  struct AEPHDR AEP_i_t_o_hdr;
  UCHAR AEP_d_c_flags;
  PVOID AEP_d_c_pkeyword;
  UCHAR AEP_d_c_key_len;
  ULONG AEP_d_c_num_1;
  ULONG AEP_d_c_num_2;
  ULONG AEP_d_c_num_3;
};
#endif
typedef struct AEP_dot_command AEP_dot_command;
typedef struct AEP_dot_command *PAEP_dot_command;
struct AEP_sys_shutdown {
  struct AEPHDR AEP_s_s_hdr;
};
typedef struct AEP_sys_shutdown AEP_sys_shutdown;
typedef struct AEP_sys_shutdown *PAEP_sys_shutdown;
struct AEP_sys_crit_shutdown {
  struct AEPHDR AEP_s_c_s_hdr;
};
typedef struct AEP_sys_crit_shutdown AEP_sys_crit_shutdown;
typedef struct AEP_sys_crit_shutdown *PAEP_sys_crit_shutdown;
struct AEP_assoc_dcb {
  struct AEPHDR AEP_a_d_hdr;
  PVOID AEP_a_d_pdcb;
  ULONG AEP_a_d_drives;
};
typedef struct AEP_assoc_dcb AEP_assoc_dcb;
typedef struct AEP_assoc_dcb *PAEP_assoc_dcb;
struct AEP_rm_handoff {
  struct AEPHDR AEP_r_m_h_hdr;
};
typedef struct AEP_rm_handoff AEP_rm_handoff;
typedef struct AEP_rm_handoff *PAEP_rm_handoff;
struct AEP_lock_dcb {
  struct AEPHDR AEP_d_l_hdr;
  PVOID AEP_d_l_pdcb;
  ULONG AEP_d_l_drives;
  UCHAR AEP_d_l_designtr;
  UCHAR AEP_d_l_align[3];
};
typedef struct AEP_lock_dcb AEP_lock_dcb;
typedef struct AEP_lock_dcb *PAEP_lock_dcb;
struct AEP_mnt_notify {
  struct AEPHDR AEP_m_n_hdr;
  PVOID AEP_m_n_pvrp;
  ULONG AEP_m_n_drivemap;
  ULONG AEP_m_n_drive;
  ULONG AEP_m_n_effective_drive;
  ULONG AEP_m_n_actual_drive;
};
typedef struct AEP_mnt_notify AEP_mnt_notify;
typedef struct AEP_mnt_notify *PAEP_mnt_notify;
struct AEP_vrp_create_destroy {
  struct AEPHDR AEP_v_cd_hdr;
  PVOID AEP_v_cd_pvrp;
  ULONG AEP_v_cd_drive;
};
typedef struct AEP_vrp_create_destroy AEP_vrp_create_destroy;
typedef struct AEP_vrp_create_destroy *PAEP_vrp_create_destroy;
struct AEP_drive_refresh {
  struct AEPHDR AEP_d_r_hdr;
  ULONG AEP_d_r_drive;
};
typedef struct AEP_drive_refresh AEP_drive_refresh;
typedef struct AEP_drive_refresh *PAEP_drive_refresh;

#pragma pack(pop)

#endif
