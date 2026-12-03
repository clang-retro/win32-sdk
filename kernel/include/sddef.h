/*
 * <sddef.h>: the command descriptors of Secure Digital (SD) cards, for
 * the drivers of SD card functions on SDBUS.SYS. <ntddsd.h> includes this
 * file.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API and the SD specifications. scripts/fix-ddk-headers.sh copies
 * this file into the sysroot. docs/completeness.md tells which headers the
 * Windows DDKs have and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _SDDEF_
#define _SDDEF_

#ifdef __cplusplus
extern "C" {
#endif

/* The index of an SD command (CMD0 to CMD63). */
typedef UCHAR SD_COMMAND_CODE;

/* The class of a command: a standard command, or an application
 * command (ACMD) that comes after CMD55. */
typedef enum {
  SDCC_STANDARD = 0,
  SDCC_APP_CMD
} SD_COMMAND_CLASS;

/* The direction of the data of a command. */
typedef enum {
  SDTD_UNSPECIFIED = 0,
  SDTD_READ,
  SDTD_WRITE
} SD_TRANSFER_DIRECTION;

/* The data transfer of a command. */
typedef enum {
  SDTT_UNSPECIFIED = 0,
  SDTT_CMD_ONLY,
  SDTT_SINGLE_BLOCK,
  SDTT_MULTI_BLOCK,
  SDTT_MULTI_BLOCK_NO_CMD12
} SD_TRANSFER_TYPE;

/* The response type of a command (R1 to R6 in the SD specifications). */
typedef enum {
  SDRT_UNSPECIFIED = 0,
  SDRT_NONE,
  SDRT_1,
  SDRT_1B,
  SDRT_2,
  SDRT_3,
  SDRT_4,
  SDRT_5,
  SDRT_5B,
  SDRT_6
} SD_RESPONSE_TYPE;

/* The description of a command that a function driver sends. */
typedef struct _SDCMD_DESCRIPTOR {
  SD_COMMAND_CODE Cmd;
  SD_COMMAND_CLASS CmdClass;
  SD_TRANSFER_DIRECTION TransferDirection;
  SD_TRANSFER_TYPE TransferType;
  SD_RESPONSE_TYPE ResponseType;
} SDCMD_DESCRIPTOR, *PSDCMD_DESCRIPTOR;

/* The R3 response: the operating conditions register (OCR). */
typedef struct _SDRESP_TYPE3 {
  ULONG Reserved1 : 4;
  ULONG VoltageProfile : 20;
  ULONG Reserved2 : 7;
  ULONG PowerState : 1;
} SDRESP_TYPE3, *PSDRESP_TYPE3;

/* The SDIO commands that read and write the registers of a function. */
#define SDCMD_IO_RW_DIRECT   52
#define SDCMD_IO_RW_EXTENDED 53

/* The argument of CMD52 (IO_RW_DIRECT): read or write one byte. */
typedef struct _SD_RW_DIRECT_ARGUMENT {
  union {
    struct {
      ULONG Data : 8;
      ULONG Reserved1 : 1;
      ULONG Address : 17;
      ULONG Reserved2 : 1;
      ULONG ReadAfterWrite : 1;
      ULONG Function : 3;
      ULONG WriteToDevice : 1;
    } bits;
    ULONG AsULONG;
  } u;
} SD_RW_DIRECT_ARGUMENT, *PSD_RW_DIRECT_ARGUMENT;

/* The argument of CMD53 (IO_RW_EXTENDED): read or write bytes or
 * blocks. */
typedef struct _SD_RW_EXTENDED_ARGUMENT {
  union {
    struct {
      ULONG Count : 9;
      ULONG Address : 17;
      ULONG OpCode : 1;
      ULONG BlockMode : 1;
      ULONG Function : 3;
      ULONG WriteToDevice : 1;
    } bits;
    ULONG AsULONG;
  } u;
} SD_RW_EXTENDED_ARGUMENT, *PSD_RW_EXTENDED_ARGUMENT;

#ifdef __cplusplus
}
#endif

#endif /* _SDDEF_ */
