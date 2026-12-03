/*
 * <sffprtcl.h>: the protocol interface between SFFDISK.SYS and the bus
 * driver of a small form factor storage card (for example SDBUS.SYS).
 * The bus driver gives this interface to the disk driver with
 * IRP_MN_QUERY_INTERFACE.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-ddk-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _SFFPRTCL_H_
#define _SFFPRTCL_H_

#ifdef __cplusplus
extern "C" {
#endif

/* The version of SFF_PROTOCOL_INTERFACE_STANDARD. */
#define SFF_PROTOCOL_INTERFACE_VERSION 0x0102

/* The interface that SFFDISK.SYS gets with IRP_MN_QUERY_INTERFACE. */
DEFINE_GUID(GUID_SFF_PROTOCOL_INTERFACE_STANDARD, 0xc7ec8da0, 0xdbe3, 0x43fd, 0xa9, 0xeb, 0x7e, 0x4c, 0x70, 0x7c, 0x35, 0xac);

/* The properties of the card. */
typedef enum {
  SFFP_PROP_MEDIA_CAPACITY,
  SFFP_PROP_PARTITION_SIZE,
  SFFP_PROP_WRITE_PROTECTED,
  SFFP_PROP_MEDIA_STATE,
  SFFP_PROP_MEDIA_CHANGECOUNT,
  SFFP_PROP_MEDIA_ID,
  SFFP_PROP_PROTOCOL_GUID,
  SFFP_PROP_VERIFY_STATE,
  SFFP_PROP_PARTITION_START_OFFSET
} SFFPROT_PROPERTY;

/* The values of SFFP_PROP_MEDIA_STATE. */
typedef enum {
  SFFMS_NO_MEDIA = 0,
  SFFMS_MEDIA_PRESENT
} SFFPROT_MEDIA_STATE;

/* The values of SFFP_PROP_VERIFY_STATE. */
typedef enum {
  SFFVS_VERIFY_REQUIRED = 0,
  SFFVS_VERIFY_ACKNOWLEDGED
} SFFPROT_VERIFY_STATE;

/* The type of a DeviceControl call. */
typedef enum {
  SFFDC_DEVICE_COMMAND,
  SFFDC_DEVICE_PASSWORD
} SFFPROT_DCTYPE;

/* Gets a property of the card. */
typedef NTSTATUS (*PSFFPROT_GET_PROPERTY)(PVOID Context,
                                          SFFPROT_PROPERTY Property,
                                          ULONG BufferLength,
                                          PVOID PropertyBuffer,
                                          PULONG ResultLength);

/* Sets a property of the card. */
typedef NTSTATUS (*PSFFPROT_SET_PROPERTY)(PVOID Context,
                                          SFFPROT_PROPERTY Property,
                                          ULONG BufferLength,
                                          PVOID PropertyBuffer);

/* Sends a device command or a password command to the card. Buffer
 * holds the SFFDISK_DEVICE_COMMAND_DATA or the
 * SFFDISK_DEVICE_PASSWORD_DATA of the request. */
typedef NTSTATUS (*PSFFPROT_DEVICE_CONTROL)(PVOID Context,
                                            SFFPROT_DCTYPE Type,
                                            PVOID Buffer, ULONG Length,
                                            PULONG LengthReturned);

/* Reads from the card into the buffer of an MDL. */
typedef NTSTATUS (*PSFFPROT_READ)(PVOID Context, PMDL Mdl,
                                  ULONGLONG Offset, ULONG Length,
                                  PULONG LengthReturned);

/* Writes to the card from the buffer of an MDL. */
typedef NTSTATUS (*PSFFPROT_WRITE)(PVOID Context, PMDL Mdl,
                                   ULONGLONG Offset, ULONG Length,
                                   PULONG LengthReturned);

/* The interface of the bus driver. */
typedef struct _SFF_PROTOCOL_INTERFACE_STANDARD {
  USHORT Size;
  USHORT Version;
  PINTERFACE_REFERENCE InterfaceReference;
  PINTERFACE_DEREFERENCE InterfaceDereference;
  PVOID Context;
  PSFFPROT_GET_PROPERTY GetProperty;
  PSFFPROT_SET_PROPERTY SetProperty;
  PSFFPROT_READ Read;
  PSFFPROT_WRITE Write;
  PSFFPROT_DEVICE_CONTROL DeviceControl;
} SFF_PROTOCOL_INTERFACE_STANDARD, *PSFF_PROTOCOL_INTERFACE_STANDARD;

#ifdef __cplusplus
}
#endif

#endif /* _SFFPRTCL_H_ */
