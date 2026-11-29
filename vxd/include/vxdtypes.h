/* vxdtypes.h: the base types of the DDKs (basedef.h, vmm.h ...) that the
   VxD subsystem headers use.

   SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
   Copyright (C) clang-retro contributors.

   Each name here is documented in Microsoft's DDK documentation
   (the Windows 3.1 Virtual Device Adaptation Guide and the 95, 98
   and ME DDK help), in Ralf Brown's Interrupt List or in mingw-w64,
   or is a type that a documented declaration needs. Values and
   layouts that the documentation does not give are interface facts
   from the 95, 98 and ME DDKs. No text of a DDK header is used. Each
   declaration is under the first VXD_WINVER that has it. */
#ifndef VXD_VXDTYPES_H
#define VXD_VXDTYPES_H

#include <vxd.h>

#pragma pack(push, 1)
typedef void *PVOID;
typedef char CHAR;
typedef CHAR *PCHAR;
typedef unsigned long ULONG;
typedef unsigned char UCHAR;
typedef unsigned short USHORT;
struct VxD_Desc_Block {
  ULONG DDB_Next;
  USHORT DDB_SDK_Version;
  USHORT DDB_Req_Device_Number;
  UCHAR DDB_Dev_Major_Version;
  UCHAR DDB_Dev_Minor_Version;
  USHORT DDB_Flags;
  UCHAR DDB_Name[8];
  ULONG DDB_Init_Order;
  ULONG DDB_Control_Proc;
  ULONG DDB_V86_API_Proc;
  ULONG DDB_PM_API_Proc;
  ULONG DDB_V86_API_CSIP;
  ULONG DDB_PM_API_CSIP;
  ULONG DDB_Reference_Data;
  ULONG DDB_Service_Table_Ptr;
  ULONG DDB_Service_Table_Size;
  ULONG DDB_Win32_Service_Table;
  ULONG DDB_Prev;
  ULONG DDB_Size;
  ULONG DDB_Reserved1;
  ULONG DDB_Reserved2;
  ULONG DDB_Reserved3;
};
typedef struct VxD_Desc_Block *PVMMDDB;
typedef PVMMDDB *PPVMMDDB;
typedef PVOID HANDLE;
typedef long LONG;
typedef int BOOL;
#if VXD_WINVER >= 0x040A
typedef long long LONGLONG;
struct _LARGE_INTERGER2 {
  ULONG LowPart;
  LONG HighPart;
};
typedef unsigned long long ULONGLONG;
struct _LARGE_INTERGER4 {
  ULONG LowPart;
  ULONG HighPart;
};
#endif
typedef int INT;
typedef unsigned int UINT;
typedef UCHAR *PUCHAR;
typedef UINT *PUINT;

#pragma pack(pop)

#endif
