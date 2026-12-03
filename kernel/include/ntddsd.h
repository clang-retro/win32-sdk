/*
 * <ntddsd.h>: the interface of SDBUS.SYS, the bus driver of Secure
 * Digital (SD) cards, for the drivers of SD card functions.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-ddk-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _NTDDSD_H_
#define _NTDDSD_H_

#include <sddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The version of SDBUS_INTERFACE_STANDARD. */
#define SDBUS_INTERFACE_VERSION 0x101

/* The interface that a function driver gets with IRP_MN_QUERY_INTERFACE. */
DEFINE_GUID(GUID_SDBUS_INTERFACE_STANDARD, 0x6bb24d81, 0xe924, 0x4825, 0xaf, 0x49, 0x3a, 0xcd, 0x33, 0xc1, 0xd8, 0x20);

/* The interrupt type that the bus driver gives to the callback. */
#define SDBUS_INTTYPE_DEVICE 0

/* The I/O control code that sends a request packet to the bus driver. */
#define IOCTL_SDBUS_BASE FILE_DEVICE_CONTROLLER
#define IOCTL_SD_SUBMIT_REQUEST \
  CTL_CODE(IOCTL_SDBUS_BASE, 3100, METHOD_NEITHER, FILE_ANY_ACCESS)

/* The bus driver calls this routine when the function interrupts. */
typedef VOID (*PSDBUS_CALLBACK_ROUTINE)(PVOID CallbackRoutineContext,
                                        ULONG InterruptType);

/* The parameters that a function driver gives to InitializeInterface. */
typedef struct _SDBUS_INTERFACE_PARAMETERS {
  USHORT Size;
  USHORT Reserved;
  PDEVICE_OBJECT TargetObject;
  BOOLEAN DeviceGeneratesInterrupts;
  BOOLEAN CallbackAtDpcLevel;
  PSDBUS_CALLBACK_ROUTINE CallbackRoutine;
  PVOID CallbackRoutineContext;
} SDBUS_INTERFACE_PARAMETERS, *PSDBUS_INTERFACE_PARAMETERS;

/* Sets up the interface for the function driver. */
typedef NTSTATUS (*PSDBUS_INITIALIZE_INTERFACE_ROUTINE)(
    PVOID Context, PSDBUS_INTERFACE_PARAMETERS InterfaceParameters);

/* Tells the bus driver that the function driver handled an interrupt. */
typedef NTSTATUS (*PSDBUS_ACKNOWLEDGE_INT_ROUTINE)(PVOID Context);

/* The direct-call interface of SDBUS.SYS. */
typedef struct _SDBUS_INTERFACE_STANDARD {
  USHORT Size;
  USHORT Version;
  PVOID Context;
  PINTERFACE_REFERENCE InterfaceReference;
  PINTERFACE_DEREFERENCE InterfaceDereference;
  PSDBUS_INITIALIZE_INTERFACE_ROUTINE InitializeInterface;
  PSDBUS_ACKNOWLEDGE_INT_ROUTINE AcknowledgeInterrupt;
} SDBUS_INTERFACE_STANDARD, *PSDBUS_INTERFACE_STANDARD;

/* The properties that SDRF_GET_PROPERTY and SDRF_SET_PROPERTY use. */
typedef enum {
  SDP_MEDIA_CHANGECOUNT,
  SDP_MEDIA_STATE,
  SDP_WRITE_PROTECTED,
  SDP_FUNCTION_NUMBER
} SDBUS_PROPERTY;

/* The values of the SDP_MEDIA_STATE property. */
typedef enum {
  SDPMS_NO_MEDIA = 0,
  SDPMS_MEDIA_INSERTED
} SDPROP_MEDIA_STATE;

/* The operation of a request packet. */
typedef enum {
  SDRF_GET_PROPERTY,
  SDRF_SET_PROPERTY,
  SDRF_DEVICE_COMMAND
} SD_REQUEST_FUNCTION;

/* A request to the bus driver. */
typedef struct _SDBUS_REQUEST_PACKET {
  SD_REQUEST_FUNCTION RequestFunction;
  PVOID UserContext[3];
  ULONG_PTR Information;
  union {
    UCHAR AsUCHAR[16];
    ULONG AsULONG[4];
    SDRESP_TYPE3 Type3;
  } ResponseData;
  UCHAR ResponseLength;
  union {
    struct {
      SDBUS_PROPERTY Property;
      PVOID Buffer;
      ULONG Length;
    } GetSetProperty;
    struct {
      SDCMD_DESCRIPTOR CmdDesc;
      ULONG Argument;
      PMDL Mdl;
      ULONG Length;
    } DeviceCommand;
  } Parameters;
} SDBUS_REQUEST_PACKET, *PSDBUS_REQUEST_PACKET;

#ifdef __cplusplus
}
#endif

#endif /* _NTDDSD_H_ */
