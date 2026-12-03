/*
 * <mf.h>: the enumeration interface of MF.SYS, the system driver of
 * multifunction devices. A parent driver gives this interface so that
 * MF.SYS can find the child functions and their resources.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-ddk-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _MF_
#define _MF_

#ifdef __cplusplus
extern "C" {
#endif

/* The indexes of the resources of the parent that a child gets. */
typedef struct _MF_RESOURCE_MAP {
  ULONG Count;
  UCHAR Resources[ANYSIZE_ARRAY];
} MF_RESOURCE_MAP, *PMF_RESOURCE_MAP;

/* A part of a resource of the parent that a child gets. */
typedef struct _MF_VARYING_RESOURCE_ENTRY {
  UCHAR ResourceIndex;
  UCHAR Reserved[3];
  ULONG Offset;
  ULONG Size;
  ULONG MaxCount;
} MF_VARYING_RESOURCE_ENTRY, *PMF_VARYING_RESOURCE_ENTRY;

/* The parts of the resources of the parent that a child gets. */
typedef struct _MF_VARYING_RESOURCE_MAP {
  ULONG Count;
  MF_VARYING_RESOURCE_ENTRY Resources[ANYSIZE_ARRAY];
} MF_VARYING_RESOURCE_MAP, *PMF_VARYING_RESOURCE_MAP;

/* The MfFlags of MF_DEVICE_INFO. */
#define MF_FLAGS_EVEN_IF_NO_RESOURCE         0x00000001
#define MF_FLAGS_NO_CREATE_IF_NO_RESOURCE    0x00000002
#define MF_FLAGS_FILL_IN_UNKNOWN_RESOURCE    0x00000004
#define MF_FLAGS_CREATE_BUT_NO_SHOW_DISABLED 0x00000008

/* One child function. */
typedef struct _MF_DEVICE_INFO *PMF_DEVICE_INFO;
typedef struct _MF_DEVICE_INFO {
  UNICODE_STRING Name;
  UNICODE_STRING HardwareID;
  UNICODE_STRING CompatibleID;
  PMF_RESOURCE_MAP ResourceMap;
  PMF_VARYING_RESOURCE_MAP VaryingResourceMap;
  ULONG MfFlags;
} MF_DEVICE_INFO;

/* Gives the child at Index. Returns STATUS_NO_MORE_ENTRIES after the
 * last child. */
typedef NTSTATUS (*PMF_ENUMERATE_CHILD)(PVOID Context, ULONG Index,
                                        PMF_DEVICE_INFO ChildInfo);

/* The interface (GUID_MF_ENUMERATION_INTERFACE in <wdmguid.h>). */
typedef struct _MF_ENUMERATION_INTERFACE {
  USHORT Size;
  USHORT Version;
  PVOID Context;
  PINTERFACE_REFERENCE InterfaceReference;
  PINTERFACE_DEREFERENCE InterfaceDereference;
  PMF_ENUMERATE_CHILD EnumerateChild;
} MF_ENUMERATION_INTERFACE, *PMF_ENUMERATION_INTERFACE;

#ifdef __cplusplus
}
#endif

#endif /* _MF_ */
