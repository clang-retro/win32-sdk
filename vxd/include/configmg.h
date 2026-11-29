/* configmg.h: The Configuration Manager (CONFIGMG), Plug and
   Play for VxDs: CONFIGRET and the CR_* results, the CM_* flags and
   function codes (CONFIG_START ...), the resource descriptors (MEM_DES,
   IO_DES, DMA_DES, IRQ_DES and the ResType_*) and CMCONFIG, the
   configuration a device was given, and the types of the handlers a
   driver registers (CMCONFIGHANDLER, CMENUMHANDLER, CMARBHANDLER). The
   services are _CONFIGMG_* in <vxdsvc.h>.

   SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
   Copyright (C) clang-retro contributors.

   Each name here is documented in Microsoft's DDK documentation
   (the Windows 3.1 Virtual Device Adaptation Guide and the 95, 98
   and ME DDK help), in Ralf Brown's Interrupt List or in mingw-w64,
   or is a type that a documented declaration needs. Values and
   layouts that the documentation does not give are interface facts
   from the 95, 98 and ME DDKs. No text of a DDK header is used. Each
   declaration is under the first VXD_WINVER that has it. */
#ifndef VXD_CONFIGMG_H
#define VXD_CONFIGMG_H

#include <vxd.h>
#include <vxdtypes.h>
#include <vmmreg.h>

#pragma pack(push, 1)
#if VXD_WINVER >= 0x045A
#define CONFIGMG_VERSION 0x045A
#elif VXD_WINVER >= 0x040A
#define CONFIGMG_VERSION 0x040A
#else
#define CONFIGMG_VERSION 0x0400
#endif
#define ResType_All 0x00
#define ResType_None 0x00
#define ResType_Mem 0x01
#define ResType_IO 0x02
#define ResType_DMA 0x03
#define ResType_IRQ 0x04
#define ResType_Max 0x04
#define ResType_Ignored_Bit 0x8000
#define MType_Range 0x14
#define fMD_MemoryType 1
#define fMD_ROM 0
#define fMD_RAM 1
#define fMD_32_24 2
#define fMD_24 0
#define fMD_32 2
#if VXD_WINVER >= 0x040A
#define fMD_Pref 4
#define fMD_CombinedWrite 8
#define fMD_Cacheable 0x10
#endif
#define IOType_Range 0x0C
#define IOA_Local 0xFF
#define mDD_Width 0x03
#define fDD_BYTE 0
#define fDD_WORD 1
#define fDD_DWORD 2
#if VXD_WINVER >= 0x040A
#define fIRQD_Share_Bit 0
#endif
#define fIRQD_Share 1
#if VXD_WINVER >= 0x040A
#define fIRQD_Level_Bit 1
#define fIRQD_Level 2
#endif
#define LCPRI_FORCECONFIG 0x00
#define LCPRI_BOOTCONFIG 0x01
#define LCPRI_DESIRED 0x2000
#define LCPRI_NORMAL 0x3000
#define LCPRI_LASTBESTCONFIG 0x3FFF
#define LCPRI_SUBOPTIMAL 0x5000
#define LCPRI_LASTSOFTCONFIG 0x7FFF
#define LCPRI_RESTART 0x8000
#define LCPRI_REBOOT 0x9000
#define LCPRI_POWEROFF 0xA000
#define LCPRI_HARDRECONFIG 0xC000
#define LCPRI_HARDWIRED 0xE000
#define LCPRI_IMPOSSIBLE 0xF000
#define LCPRI_DISABLED 0xFFFF
#define MAX_LCPRI 0xFFFF
#define MAX_MEM_REGISTERS 9
#define MAX_IO_PORTS 20
#define MAX_IRQS 7
#define MAX_DMA_CHANNELS 7
#define MAX_DEVICE_ID_LEN 200
#if VXD_WINVER >= 0x045A
#define NUM_CM_SERVICES 0x7D
#elif VXD_WINVER >= 0x040A
#define NUM_CM_SERVICES 0x7C
#else
#define NUM_CM_SERVICES 0x5B
#endif
#define CR_SUCCESS 0x00
#define CR_DEFAULT 0x01
#define CR_OUT_OF_MEMORY 0x02
#define CR_INVALID_POINTER 0x03
#define CR_INVALID_FLAG 0x04
#define CR_INVALID_DEVNODE 0x05
#define CR_INVALID_RES_DES 0x06
#define CR_INVALID_LOG_CONF 0x07
#define CR_INVALID_ARBITRATOR 0x08
#define CR_INVALID_NODELIST 0x09
#define CR_DEVNODE_HAS_REQS 0x0A
#define CR_INVALID_RESOURCEID 0x0B
#define CR_DLVXD_NOT_FOUND 0x0C
#define CR_NO_SUCH_DEVNODE 0x0D
#define CR_NO_MORE_LOG_CONF 0x0E
#define CR_NO_MORE_RES_DES 0x0F
#define CR_ALREADY_SUCH_DEVNODE 0x10
#define CR_INVALID_RANGE_LIST 0x11
#define CR_INVALID_RANGE 0x12
#define CR_FAILURE 0x13
#define CR_NO_SUCH_LOGICAL_DEV 0x14
#define CR_CREATE_BLOCKED 0x15
#define CR_NOT_SYSTEM_VM 0x16
#define CR_REMOVE_VETOED 0x17
#define CR_APM_VETOED 0x18
#define CR_INVALID_LOAD_TYPE 0x19
#define CR_BUFFER_SMALL 0x1A
#define CR_NO_ARBITRATOR 0x1B
#define CR_NO_REGISTRY_HANDLE 0x1C
#define CR_REGISTRY_ERROR 0x1D
#define CR_INVALID_DEVICE_ID 0x1E
#define CR_INVALID_DATA 0x1F
#define CR_INVALID_API 0x20
#define CR_DEVLOADER_NOT_READY 0x21
#define CR_NEED_RESTART 0x22
#define CR_NO_MORE_HW_PROFILES 0x23
#define CR_DEVICE_NOT_THERE 0x24
#define CR_NO_SUCH_VALUE 0x25
#define CR_WRONG_TYPE 0x26
#define CR_INVALID_PRIORITY 0x27
#define CR_NOT_DISABLEABLE 0x28
#define CR_FREE_RESOURCES 0x29
#define CR_QUERY_VETOED 0x2A
#define CR_CANT_SHARE_IRQ 0x2B
#if VXD_WINVER >= 0x040A
#define CR_NO_DEPENDENT 0x2C
#define CR_SAME_RESOURCES 0x2D
#endif
#if VXD_WINVER >= 0x045A
#define NUM_CR_RESULTS 0x34
#elif VXD_WINVER >= 0x040A
#define NUM_CR_RESULTS 0x2F
#else
#define NUM_CR_RESULTS 0x2C
#endif
#define CM_PROB_NOT_CONFIGURED 0x01
#define CM_PROB_DEVLOADER_FAILED 0x02
#define CM_PROB_OUT_OF_MEMORY 0x03
#define CM_PROB_ENTRY_IS_WRONG_TYPE 0x04
#define CM_PROB_LACKED_ARBITRATOR 0x05
#define CM_PROB_BOOT_CONFIG_CONFLICT 0x06
#define CM_PROB_FAILED_FILTER 0x07
#define CM_PROB_DEVLOADER_NOT_FOUND 0x08
#define CM_PROB_INVALID_DATA 0x09
#define CM_PROB_FAILED_START 0x0A
#define CM_PROB_LIAR 0x0B
#define CM_PROB_NORMAL_CONFLICT 0x0C
#define CM_PROB_NOT_VERIFIED 0x0D
#define CM_PROB_NEED_RESTART 0x0E
#define CM_PROB_REENUMERATION 0x0F
#define CM_PROB_PARTIAL_LOG_CONF 0x10
#define CM_PROB_UNKNOWN_RESOURCE 0x11
#define CM_PROB_REINSTALL 0x12
#define CM_PROB_REGISTRY 0x13
#define CM_PROB_VXDLDR 0x14
#define CM_PROB_WILL_BE_REMOVED 0x15
#define CM_PROB_DISABLED 0x16
#define CM_PROB_DEVLOADER_NOT_READY 0x17
#define CM_PROB_DEVICE_NOT_THERE 0x18
#define CM_PROB_MOVED 0x19
#define CM_PROB_TOO_EARLY 0x1A
#define CM_PROB_NO_VALID_LOG_CONF 0x1B
#define CM_PROB_FAILED_INSTALL 0x1C
#define CM_PROB_HARDWARE_DISABLED 0x1D
#define CM_PROB_CANT_SHARE_IRQ 0x1E
#if VXD_WINVER >= 0x045A
#define NUM_CM_PROB 0x23
#elif VXD_WINVER >= 0x040A
#define NUM_CM_PROB 0x22
#else
#define NUM_CM_PROB 0x1F
#endif
#define CM_INITIALIZE_VMM 0x00
#define CM_INITIALIZE_VXDLDR 0x01
#define CM_YIELD_NO_RESUME_EXEC 0x00
#define CM_YIELD_RESUME_EXEC 0x01
#define CM_CREATE_DEVNODE_NORMAL 0x00
#define CM_CREATE_DEVNODE_NO_WAIT_INSTALL 0x01
#if VXD_WINVER >= 0x040A
#define CM_CREATE_DEVNODE_BITS 0x03
#else
#define CM_CREATE_DEVNODE_BITS 0x01
#endif
#define CM_REGISTER_DEVICE_DRIVER_STATIC 0x00
#define CM_REGISTER_DEVICE_DRIVER_DISABLEABLE 0x01
#define CM_REGISTER_DEVICE_DRIVER_REMOVABLE 0x02
#if VXD_WINVER >= 0x040A
#define CM_REGISTER_DEVICE_DRIVER_BITS 0x1F
#else
#define CM_REGISTER_DEVICE_DRIVER_BITS 0x03
#endif
#define CM_REGISTER_ENUMERATOR_HARDWARE 0x01
#define CM_QUERY_REMOVE_UI_OK 0x00
#define CM_QUERY_REMOVE_UI_NOT_OK 0x01
#define CM_QUERY_REMOVE_BITS 0x01
#define CM_REMOVE_UI_OK 0x00
#define CM_REMOVE_UI_NOT_OK 0x01
#define CM_REMOVE_BITS 0x01
#define CM_SETUP_DEVNODE_READY 0x00
#define CM_SETUP_DOWNLOAD 0x01
#define CM_SETUP_WRITE_LOG_CONFS 0x02
#define CM_SETUP_PROP_CHANGE 0x03
#if VXD_WINVER >= 0x045A
#define CM_SETUP_BITS 0x0F
#else
#define CM_SETUP_BITS 0x03
#endif
#define CM_ADD_RANGE_ADDIFCONFLICT 0x00
#define CM_ADD_RANGE_DONOTADDIFCONFLICT 0x01
#define CM_ADD_RANGE_BITS 0x01
#define CM_ISAPNP_ADD_RES_DES 0x00
#define CM_ISAPNP_SETUP 0x01
#define CM_ISAPNP_ADD_BOOT_RES_DES 0x02
#define CM_REGISTRY_HARDWARE 0x00
#define CM_REGISTRY_SOFTWARE 0x01
#define CM_REGISTRY_USER 0x0100
#define CM_REGISTRY_CONFIG 0x0200
#define CM_REGISTRY_BITS 0x0301
#define CM_DISABLE_POLITE 0x00
#define CM_DISABLE_ABSOLUTE 0x01
#define CM_DISABLE_HARDWARE 0x02
#define CM_DISABLE_BITS 0x03
#define CM_HW_PROF_UNDOCK 0x00
#define CM_HW_PROF_DOCK 0x01
#define CM_HW_PROF_DOCK_KNOWN 0x02
#define CM_DETECT_NEW_PROFILE 0x01
#define CM_DETECT_CRASHED 0x02
#define CM_DETECT_HWPROF_FIRST_BOOT 0x04
#define CM_DETECT_RUN 0x80000000
#define CM_ADD_ID_HARDWARE 0x00
#define CM_ADD_ID_COMPATIBLE 0x01
#define CM_ADD_ID_BITS 0x01
#define CM_REENUMERATE_NORMAL 0x00
#define CM_REENUMERATE_SYNCHRONOUS 0x01
#define CM_REENUMERATE_BITS 0x01
#define CM_GLOBAL_STATE_CAN_DO_UI 0x01
#define CM_GLOBAL_STATE_ON_BIG_STACK 0x02
#define CM_GLOBAL_STATE_SERVICES_AVAILABLE 0x04
#define CM_GLOBAL_STATE_DETECTION_PENDING 0x10
#if VXD_WINVER >= 0x040A
#define CM_POWERSTATE_D0 0x01
#define CM_POWERSTATE_D1 0x02
#define CM_POWERSTATE_D2 0x04
#define CM_POWERSTATE_D3 0x08
#define CM_CAPABILITIES_NORMAL 0x00
#define CM_CAPABILITIES_FOR_WAKEUP 0x01
#endif
#if VXD_WINVER >= 0x040A
#define CM_GET_DEVICE_INTERFACE_LIST_PRESENT 0x00
#define CM_GET_DEVICE_INTERFACE_LIST_ALL_DEVICES 0x01
#define CM_GET_DEVICE_INTERFACE_LIST_BITS 0x01
#endif
#if VXD_WINVER >= 0x045A
#define CM_SET_DEVNODE_PROBLEM_NORMAL 0x00
#define CM_SET_DEVNODE_PROBLEM_BITS 0x01
#endif
#define CONFIG_FILTER 0x00
#define CONFIG_START 0x01
#define CONFIG_STOP 0x02
#define CONFIG_TEST 0x03
#define CONFIG_REMOVE 0x04
#define CONFIG_ENUMERATE 0x05
#define CONFIG_SETUP 0x06
#define CONFIG_CALLBACK 0x07
#define CONFIG_APM 0x08
#define CONFIG_TEST_FAILED 0x09
#define CONFIG_TEST_SUCCEEDED 0x0A
#define CONFIG_VERIFY_DEVICE 0x0B
#define CONFIG_PREREMOVE 0x0C
#define CONFIG_SHUTDOWN 0x0D
#define CONFIG_PREREMOVE2 0x0E
#define CONFIG_READY 0x0F
#if VXD_WINVER >= 0x040A
#define CONFIG_WAKEUP 0x17
#endif
#if VXD_WINVER >= 0x045A
#define NUM_CONFIG_COMMANDS 0x1B
#elif VXD_WINVER >= 0x040A
#define NUM_CONFIG_COMMANDS 0x19
#else
#define NUM_CONFIG_COMMANDS 0x13
#endif
#define CONFIG_START_DYNAMIC_START 0x00
#define CONFIG_START_FIRST_START 0x01
#define CONFIG_STOP_DYNAMIC_STOP 0x00
#define CONFIG_STOP_HAS_PROBLEM 0x01
#define CONFIG_REMOVE_DYNAMIC 0x00
#define CONFIG_REMOVE_SHUTDOWN 0x01
#define CONFIG_TEST_CAN_STOP 0x00
#define CONFIG_TEST_CAN_REMOVE 0x01
#define CONFIG_APM_TEST_STANDBY 0x00
#define CONFIG_APM_TEST_SUSPEND 0x01
#define CONFIG_APM_TEST_STANDBY_FAILED 0x02
#define CONFIG_APM_TEST_SUSPEND_FAILED 0x03
#define CONFIG_APM_TEST_STANDBY_SUCCEEDED 0x04
#define CONFIG_APM_TEST_SUSPEND_SUCCEEDED 0x05
#define CONFIG_APM_RESUME_STANDBY 0x06
#define CONFIG_APM_RESUME_SUSPEND 0x07
#if VXD_WINVER >= 0x040A
#define CONFIG_APM_RESUME_CRITICAL 0x08000000
#else
#define CONFIG_APM_RESUME_CRITICAL 0x08
#endif
#define ARB_TEST_ALLOC 0x00
#define ARB_RETEST_ALLOC 0x01
#define ARB_SET_ALLOC 0x02
#define ARB_RELEASE_ALLOC 0x03
#define ARB_QUERY_FREE 0x04
#define ARB_REMOVE 0x05
#define ARB_FORCE_ALLOC 0x06
#if VXD_WINVER >= 0x040A
#define NUM_ARB_COMMANDS 0x0C
#else
#define NUM_ARB_COMMANDS 0x07
#endif
#define DN_ROOT_ENUMERATED 0x01
#define DN_DRIVER_LOADED 0x02
#define DN_ENUM_LOADED 0x04
#define DN_STARTED 0x08
#define DN_MANUAL 0x10
#define DN_NEED_TO_ENUM 0x20
#define DN_NOT_FIRST_TIME 0x40
#define DN_HARDWARE_ENUM 0x80
#define DN_LIAR 0x0100
#define DN_HAS_MARK 0x0200
#define DN_HAS_PROBLEM 0x0400
#define DN_FILTERED 0x0800
#define DN_MOVED 0x1000
#define DN_DISABLEABLE 0x2000
#define DN_REMOVABLE 0x4000
#define DN_PRIVATE_PROBLEM 0x8000
#define DN_MF_PARENT 0x00010000
#define DN_MF_CHILD 0x00020000
#define DN_WILL_BE_REMOVED 0x00040000
#if VXD_WINVER >= 0x040A
#define DN_NOT_FIRST_TIMEE 0x00080000
#define DN_STOP_FREE_RES 0x00100000
#define DN_REBAL_CANDIDATE 0x00200000
#define DN_BAD_PARTIAL 0x00400000
#define DN_NT_ENUMERATOR 0x00800000
#define DN_NT_DRIVER 0x01000000
#define DN_NEEDS_LOCKING 0x02000000
#define DN_ARM_WAKEUP 0x04000000
#define DN_APM_ENUMERATOR 0x08000000
#define DN_APM_DRIVER 0x10000000
#define DN_SILENT_INSTALL 0x20000000
#define DN_NO_SHOW_IN_DM 0x40000000
#define DN_BOOT_LOG_PROB 0x80000000
#define DN_CHANGEABLE_FLAGS 0x79BB62E0
#endif
#define DLVXD_LOAD_ENUMERATOR 0x00
#define DLVXD_LOAD_DEVLOADER 0x01
#define DLVXD_LOAD_DRIVER 0x02
#define ARB_GLOBAL 0x01
#define ARB_LOCAL 0x00
#define BASIC_LOG_CONF 0x00
#define FILTERED_LOG_CONF 0x01
#define ALLOC_LOG_CONF 0x02
#define BOOT_LOG_CONF 0x03
#define FORCED_LOG_CONF 0x04
#if VXD_WINVER >= 0x040A
#define NUM_LOG_CONF 0x07
#else
#define NUM_LOG_CONF 0x05
#endif
#define LOG_CONF_BITS 0x07
#define PRIORITY_EQUAL_FIRST 0x08
#define PRIORITY_EQUAL_LAST 0x00
#define PRIORITY_BIT 0x08
#define MAX_PROFILE_LEN 80
#define CM_HWPI_NOT_DOCKABLE 0x00
#define CM_HWPI_UNDOCKED 0x01
#define CM_HWPI_DOCKED 0x02
struct Mem_Range_s {
  ULONG MR_Align;
  ULONG MR_nBytes;
  ULONG MR_Min;
  ULONG MR_Max;
  WORD MR_Flags;
  WORD MR_Reserved;
};
typedef struct Mem_Range_s MEM_RANGE;
struct Mem_Des_s {
  WORD MD_Count;
  WORD MD_Type;
  ULONG MD_Alloc_Base;
  ULONG MD_Alloc_End;
  WORD MD_Flags;
  WORD MD_Reserved;
};
typedef struct Mem_Des_s MEM_DES;
struct IO_Range_s {
  WORD IOR_Align;
  WORD IOR_nPorts;
  WORD IOR_Min;
  WORD IOR_Max;
  WORD IOR_RangeFlags;
  BYTE IOR_Alias;
  BYTE IOR_Decode;
};
typedef struct IO_Range_s IO_RANGE;
struct IO_Des_s {
  WORD IOD_Count;
  WORD IOD_Type;
  WORD IOD_Alloc_Base;
  WORD IOD_Alloc_End;
  WORD IOD_DesFlags;
  BYTE IOD_Alloc_Alias;
  BYTE IOD_Alloc_Decode;
};
typedef struct IO_Des_s IO_DES;
struct DMA_Des_s {
  BYTE DD_Flags;
  BYTE DD_Alloc_Chan;
  BYTE DD_Req_Mask;
  BYTE DD_Reserved;
};
typedef struct DMA_Des_s DMA_DES;
struct IRQ_Des_s {
  WORD IRQD_Flags;
  WORD IRQD_Alloc_Num;
  WORD IRQD_Req_Mask;
  WORD IRQD_Reserved;
};
typedef struct IRQ_Des_s IRQ_DES;
typedef MEM_DES *PMEM_DES;
typedef MEM_RANGE *PMEM_RANGE;
typedef IO_DES *PIO_DES;
typedef IO_RANGE *PIO_RANGE;
typedef DMA_DES *PDMA_DES;
typedef IRQ_DES *PIRQ_DES;
struct MEM_Resource_s {
  MEM_DES MEM_Header;
  MEM_RANGE MEM_Data[];
};
typedef struct MEM_Resource_s MEM_RESOURCE;
typedef MEM_RESOURCE *PMEM_RESOURCE;
struct IO_Resource_s {
  IO_DES IO_Header;
  IO_RANGE IO_Data[];
};
typedef struct IO_Resource_s IO_RESOURCE;
typedef IO_RESOURCE *PIO_RESOURCE;
struct DMA_Resource_s {
  DMA_DES DMA_Header;
};
typedef struct DMA_Resource_s DMA_RESOURCE;
struct IRQ_Resource_s {
  IRQ_DES IRQ_Header;
};
typedef struct IRQ_Resource_s IRQ_RESOURCE;
struct Config_Buff_s {
  WORD wNumMemWindows;
  DWORD dMemBase[9];
  DWORD dMemLength[9];
  WORD wMemAttrib[9];
  WORD wNumIOPorts;
  WORD wIOPortBase[20];
  WORD wIOPortLength[20];
  WORD wNumIRQs;
  BYTE bIRQRegisters[7];
  BYTE bIRQAttrib[7];
  WORD wNumDMAs;
  BYTE bDMALst[7];
  WORD wDMAAttrib[7];
  BYTE bReserved1[3];
};
typedef struct Config_Buff_s CMCONFIG;
typedef DWORD RETURN_TYPE;
typedef RETURN_TYPE CONFIGRET;
typedef PPVMMDDB *PPPVMMDDB;
typedef void *PFARVOID;
typedef ULONG *PFARULONG;
typedef char *PFARCHAR;
typedef char *DEVNODEID;
typedef DWORD LOG_CONF;
typedef LOG_CONF *PLOG_CONF;
typedef DWORD RES_DES;
typedef RES_DES *PRES_DES;
typedef DWORD DEVNODE;
typedef DEVNODE *PDEVNODE;
typedef DWORD REGISTERID;
typedef REGISTERID *PREGISTERID;
typedef ULONG RESOURCEID;
typedef RESOURCEID *PRESOURCEID;
typedef ULONG PRIORITY;
#if VXD_WINVER >= 0x040A
typedef PRIORITY *PPRIORITY;
#endif
typedef DWORD RANGE_LIST;
typedef RANGE_LIST *PRANGE_LIST;
typedef DWORD RANGE_ELEMENT;
typedef RANGE_ELEMENT *PRANGE_ELEMENT;
typedef DWORD LOAD_TYPE;
typedef CMCONFIG *PCMCONFIG;
typedef DWORD CMBUSTYPE;
typedef CMBUSTYPE *PCMBUSTYPE;
typedef ULONG CONFIGFUNC;
typedef ULONG SUBCONFIGFUNC;
typedef CONFIGRET (*CMCONFIGHANDLER)(CONFIGFUNC, SUBCONFIGFUNC, DEVNODE, ULONG, ULONG);
typedef CONFIGRET (*CMENUMHANDLER)(CONFIGFUNC, SUBCONFIGFUNC, DEVNODE, DEVNODE, ULONG);
typedef ULONG ENUMFUNC;
typedef CONFIGRET (*CMENUMFUNCTION)(ENUMFUNC, ULONG, DEVNODE, PFARVOID, ULONG);
#if VXD_WINVER >= 0x040A
struct nodelist_s;
#endif
#if VXD_WINVER >= 0x040A
typedef struct nodelist_s NODELIST;
#else
typedef DWORD NODELIST;
#endif
typedef DWORD NODELIST_HEADER;
#if VXD_WINVER >= 0x040A
struct nodelist_s {
  struct nodelist_s *nl_Next;
  struct nodelist_s *nl_Previous;
  DEVNODE nl_ItsDevNode;
  LOG_CONF nl_Test_Req;
  ULONG nl_ulSortDWord;
};
#else
struct nodelist_s {
  struct nodelist_s *nl_Next;
  struct nodelist_s *nl_Previous;
  struct devnode_s *nl_ItsDevNode;
  struct Log_Conf *nl_Test_Req;
  ULONG nl_ulSortDWord;
};
#endif
struct nodelistheader_s {
  struct nodelist_s *nlh_Head;
  struct nodelist_s *nlh_Tail;
};
#if VXD_WINVER >= 0x040A
typedef struct nodelistheader_s NODELISTHEADER;
typedef NODELISTHEADER *PNODELISTHEADER;
#endif
#if VXD_WINVER >= 0x040A
struct arbitfree_s {
  PFARVOID af_PointerToInfo;
  ULONG af_SizeOfInfo;
};
#else
struct arbitfree_s {
  PVOID *af_PointerToInfo;
  ULONG af_SizeOfInfo;
};
#endif
#if VXD_WINVER >= 0x040A
typedef struct arbitfree_s ARBITFREE;
#endif
typedef ULONG ARBFUNC;
#if VXD_WINVER >= 0x040A
typedef CONFIGRET (*CMARBHANDLER)(ARBFUNC, ULONG, DEVNODE, PNODELISTHEADER);
#else
typedef CONFIGRET (*CMARBHANDLER)(ARBFUNC, ULONG, DEVNODE, NODELIST_HEADER);
#endif
struct vmmtime_s {
  DWORD vmmtime_lo;
  DWORD vmmtime_hi;
};
#if VXD_WINVER >= 0x040A
typedef ULONG VMMTIME;
#else
typedef struct vmmtime_s VMMTIME;
#endif
typedef VMMTIME *PVMMTIME;
struct cmtime_s {
  DWORD dwAPICount;
  VMMTIME vtAPITime;
};
typedef struct cmtime_s CMTIME;
typedef CMTIME *PCMTIME;
#if VXD_WINVER >= 0x040A
struct cm_performance_info_s {
  CMTIME ctBoot;
  CMTIME ctAPI[124];
  CMTIME ctWalk;
  CMTIME ctGarbageCollection;
  CMTIME ctRing3;
  CMTIME ctProcessTree;
  CMTIME ctAssignResources;
  CMTIME ctSort;
  CMTIME ctAppyTime;
  CMTIME ctSyncAppyTime;
  CMTIME ctAsyncAppyTime;
  CMTIME ctAsyncWorker;
  CMTIME ctWaitForAppy;
  CMTIME ctWaitForWorker;
  CMTIME ctWaitForWorkers;
  CMTIME ctReceiveMessage;
  CMTIME ctRegistryOpen;
  CMTIME ctRegistryCreate;
  CMTIME ctRegistryClose;
  CMTIME ctRegistryRead;
  CMTIME ctRegistryWrite;
  CMTIME ctRegistryEnumKey;
  CMTIME ctRegistryEnumValue;
  CMTIME ctRegistryFlush;
  CMTIME ctRegistryDelete;
  CMTIME ctRegistryOther;
  CMTIME ctVxDLdr;
  CMTIME ctNewDevNode;
  CMTIME ctSendMessage;
  CMTIME ctShell;
  CMTIME ctHeap;
  CMTIME ctAssertRange;
  CMTIME ctASD;
  CMTIME ctConfigMessage[25];
  CMTIME ctArbTime[5][12];
  DWORD dwStackSize;
  DWORD dwMaxProcessTreePasses;
  DWORD dwStackAlloc;
};
#else
struct cm_performance_info_s {
  CMTIME ctBoot;
  CMTIME ctAPI[91];
  CMTIME ctRing3;
  CMTIME ctProcessTree;
  CMTIME ctAssignResources;
  CMTIME ctSort;
  CMTIME ctRegistry;
  CMTIME ctVxDLdr;
  CMTIME ctNewDevNode;
  CMTIME ctSendMessage;
  CMTIME ctShell;
  CMTIME ctReceiveMessage;
  CMTIME ctAppyTime;
  CMTIME ctConfigMessage[19];
  CMTIME ctArbTime[5][7];
  DWORD dwStackSize;
  DWORD dwMaxProcessTreePasses;
  DWORD dwStackAlloc;
};
#endif
typedef struct cm_performance_info_s CMPERFINFO;
typedef CMPERFINFO *PCMPERFINFO;
struct CM_API_s {
  DWORD pCMAPIStack;
  DWORD dwCMAPIService;
  DWORD dwCMAPIRet;
};
typedef struct CM_API_s CMAPI;
struct HWProfileInfo_s {
  ULONG HWPI_ulHWProfile;
  char HWPI_szFriendlyName[80];
  DWORD HWPI_dwFlags;
};
typedef struct HWProfileInfo_s HWPROFILEINFO;
typedef struct HWProfileInfo_s *PHWPROFILEINFO;
typedef struct HWProfileInfo_s *PFARHWPROFILEINFO;

#pragma pack(pop)

#endif
