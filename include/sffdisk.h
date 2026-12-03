/*
 * <sffdisk.h>: the I/O control codes of SFFDISK.SYS, the disk driver of
 * small form factor storage cards (SD and MMC cards). Applications and
 * drivers use them to send commands and passwords to a card.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _SFFDISK_H_
#define _SFFDISK_H_

#ifdef __cplusplus
extern "C" {
#endif

#define IOCTL_SFFDISK_QUERY_DEVICE_PROTOCOL \
  CTL_CODE(FILE_DEVICE_DISK, 0x7a0, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_SFFDISK_DEVICE_COMMAND \
  CTL_CODE(FILE_DEVICE_DISK, 0x7a1, METHOD_BUFFERED, FILE_WRITE_ACCESS)
#define IOCTL_SFFDISK_DEVICE_PASSWORD \
  CTL_CODE(FILE_DEVICE_DISK, 0x7a2, METHOD_BUFFERED, FILE_WRITE_ACCESS)

/* The output of IOCTL_SFFDISK_QUERY_DEVICE_PROTOCOL. */
typedef struct _SFFDISK_QUERY_DEVICE_PROTOCOL_DATA {
  USHORT Size;
  USHORT Reserved;
  GUID ProtocolGUID;
} SFFDISK_QUERY_DEVICE_PROTOCOL_DATA, *PSFFDISK_QUERY_DEVICE_PROTOCOL_DATA;

/* The protocols of the cards. */
DEFINE_GUID(GUID_SFF_PROTOCOL_SD, 0xad7536a8, 0xd055, 0x4c40, 0xaa, 0x4d, 0x96, 0x31, 0x2d, 0xdb, 0x6b, 0x38);
DEFINE_GUID(GUID_SFF_PROTOCOL_MMC, 0x77274d3f, 0x2365, 0x4491, 0xa0, 0x30, 0x8b, 0xb4, 0x4a, 0xe6, 0x00, 0x97);

/* The operations of IOCTL_SFFDISK_DEVICE_COMMAND. */
typedef enum {
  SFFDISK_DC_GET_VERSION = 0,
  SFFDISK_DC_LOCK_CHANNEL,
  SFFDISK_DC_UNLOCK_CHANNEL,
  SFFDISK_DC_DEVICE_COMMAND
} SFFDISK_DCMD;

/* The input and output of IOCTL_SFFDISK_DEVICE_COMMAND. Data holds the
 * protocol argument (for SD, an SDCMD_DESCRIPTOR and the argument), then
 * the data buffer of the command. */
typedef struct _SFFDISK_DEVICE_COMMAND_DATA {
  USHORT HeaderSize;
  USHORT Reserved;
  SFFDISK_DCMD Command;
  USHORT ProtocolArgumentSize;
  ULONG DeviceDataBufferSize;
  ULONG_PTR Information;
  UCHAR Data[1];
} SFFDISK_DEVICE_COMMAND_DATA, *PSFFDISK_DEVICE_COMMAND_DATA;

/* The operations of IOCTL_SFFDISK_DEVICE_PASSWORD. */
typedef enum {
  SFFDISK_DP_IS_SUPPORTED = 0,
  SFFDISK_DP_SET_PASSWORD,
  SFFDISK_DP_LOCK_DEVICE,
  SFFDISK_DP_UNLOCK_DEVICE,
  SFFDISK_DP_RESET_DEVICE_ALL_DATA
} SFFDISK_DPCMD;

/* The input and output of IOCTL_SFFDISK_DEVICE_PASSWORD. Data holds the
 * password, then the new password. */
typedef struct _SFFDISK_DEVICE_PASSWORD_DATA {
  USHORT Size;
  USHORT Reserved;
  SFFDISK_DPCMD Command;
  ULONG_PTR Information;
  UCHAR PasswordLength;
  UCHAR NewPasswordLength;
  UCHAR Data[1];
} SFFDISK_DEVICE_PASSWORD_DATA, *PSFFDISK_DEVICE_PASSWORD_DATA;

#ifdef __cplusplus
}
#endif

#endif /* _SFFDISK_H_ */
