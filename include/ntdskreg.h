/*
 * <ntdskreg.h>: the layout of the disk configuration that Windows NT 4.0
 * and earlier keep in the registry (the "Information" value of the key
 * SYSTEM\DISK). It tells the drive letters and the fault tolerant sets
 * of the partitions.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _NTDSKREG_
#define _NTDSKREG_

#include <pshpack4.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The type of the fault tolerant set of a partition. */
typedef enum _FT_TYPE {
  Mirror,
  Stripe,
  StripeWithParity,
  VolumeSet,
  NotAnFtMember,
  WholeDisk
} FT_TYPE, *PFT_TYPE;

/* The state of a member of a fault tolerant set. */
typedef enum _FT_PARTITION_STATE {
  Healthy,
  Orphaned,
  Regenerating,
  Initializing,
  SyncRedundantCopy
} FT_PARTITION_STATE, *PFT_PARTITION_STATE;

/* One partition. */
typedef struct _DISK_PARTITION {
  FT_TYPE FtType;
  FT_PARTITION_STATE FtState;
  LARGE_INTEGER StartingOffset;
  LARGE_INTEGER Length;
  LARGE_INTEGER FtLength;
  ULONG ReservedTwoLongs[2];
  UCHAR DriveLetter;
  BOOLEAN AssignDriveLetter;
  USHORT LogicalNumber;
  USHORT FtGroup;
  USHORT FtMember;
  BOOLEAN Modified;
  UCHAR ReservedChars[3];
} DISK_PARTITION, *PDISK_PARTITION;

/* One disk and its partitions. */
typedef struct _DISK_DESCRIPTION {
  USHORT NumberOfPartitions;
  USHORT ReservedShort;
  ULONG Signature;
  DISK_PARTITION Partitions[1];
} DISK_DESCRIPTION, *PDISK_DESCRIPTION;

/* All disks. Each DISK_DESCRIPTION has its own length, so find the next
 * one from the NumberOfPartitions of the one before it. */
typedef struct _DISK_REGISTRY {
  USHORT NumberOfDisks;
  USHORT ReservedShort;
  DISK_DESCRIPTION Disks[1];
} DISK_REGISTRY, *PDISK_REGISTRY;

#ifdef __cplusplus
}
#endif

#include <poppack.h>

#endif /* _NTDSKREG_ */
