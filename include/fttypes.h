/*
 * <fttypes.h>: the types of the fault tolerant (FT) logical disks of
 * FTDISK.SYS: volume sets, stripe sets, mirror sets and stripe sets with
 * parity. <ntddft2.h> includes this file.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _FT_TYPES_DEFINITION_
#define _FT_TYPES_DEFINITION_ 1

#ifdef __cplusplus
extern "C" {
#endif

/* The type of a logical disk. */
typedef enum _FT_LOGICAL_DISK_TYPE {
  FtPartition,
  FtVolumeSet,
  FtStripeSet,
  FtMirrorSet,
  FtStripeSetWithParity,
  FtRedistribution
} FT_LOGICAL_DISK_TYPE, *PFT_LOGICAL_DISK_TYPE;

/* The state of a member of a mirror set or a stripe set with parity. */
typedef enum _FT_MEMBER_STATE {
  FtMemberHealthy,
  FtMemberRegenerating,
  FtMemberOrphaned
} FT_MEMBER_STATE, *PFT_MEMBER_STATE;

/* The configuration of a partition. */
typedef struct _FT_PARTITION_CONFIGURATION_INFORMATION {
  ULONG Signature;
  ULONG DiskNumber;
  LONGLONG ByteOffset;
} FT_PARTITION_CONFIGURATION_INFORMATION,
  *PFT_PARTITION_CONFIGURATION_INFORMATION;

/* The configuration of a stripe set. */
typedef struct _FT_STRIPE_SET_CONFIGURATION_INFORMATION {
  ULONG StripeSize;
} FT_STRIPE_SET_CONFIGURATION_INFORMATION,
  *PFT_STRIPE_SET_CONFIGURATION_INFORMATION;

/* The configuration of a mirror set. */
typedef struct _FT_MIRROR_SET_CONFIGURATION_INFORMATION {
  LONGLONG MemberSize;
} FT_MIRROR_SET_CONFIGURATION_INFORMATION,
  *PFT_MIRROR_SET_CONFIGURATION_INFORMATION;

/* The configuration of a stripe set with parity. */
typedef struct _FT_STRIPE_SET_WITH_PARITY_CONFIGURATION_INFORMATION {
  LONGLONG MemberSize;
  ULONG StripeSize;
} FT_STRIPE_SET_WITH_PARITY_CONFIGURATION_INFORMATION,
  *PFT_STRIPE_SET_WITH_PARITY_CONFIGURATION_INFORMATION;

/* The configuration of a redistribution. */
typedef struct _FT_REDISTRIBUTION_CONFIGURATION_INFORMATION {
  ULONG StripeSize;
  USHORT FirstMemberWidth;
  USHORT SecondMemberWidth;
} FT_REDISTRIBUTION_CONFIGURATION_INFORMATION,
  *PFT_REDISTRIBUTION_CONFIGURATION_INFORMATION;

/* The state of a mirror set or a stripe set with parity. */
typedef struct _FT_MIRROR_AND_SWP_STATE_INFORMATION {
  BOOLEAN IsDirty;
  BOOLEAN IsInitializing;
  USHORT UnhealthyMemberNumber;
  FT_MEMBER_STATE UnhealthyMemberState;
} FT_MIRROR_AND_SWP_STATE_INFORMATION,
  *PFT_MIRROR_AND_SWP_STATE_INFORMATION;

/* The state of a redistribution. */
typedef struct _FT_REDISTRIBUTION_STATE_INFORMATION {
  LONGLONG BytesRedistributed;
} FT_REDISTRIBUTION_STATE_INFORMATION, *PFT_REDISTRIBUTION_STATE_INFORMATION;

#ifdef __cplusplus
}
#endif

#endif /* _FT_TYPES_DEFINITION_ */
