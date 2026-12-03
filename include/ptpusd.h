/*
 * <ptpusd.h>: the escape interface of the Microsoft WIA driver of
 * Picture Transfer Protocol (PTP) cameras. An application sends vendor
 * PTP commands to the camera with IWiaItemExtras::Escape.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _PTPUSD_H_
#define _PTPUSD_H_

/* The escape codes. Add an ESCAPE_PTP_ADD_ or ESCAPE_PTP_REM_ flag, and
 * an ESCAPE_PTP_ADDREM_PARM value, to ESCAPE_PTP_VENDOR_COMMAND to make
 * the driver add or remove the object that a parameter names. */
#define ESCAPE_PTP_CLEAR_STALLS   0x0200
#define ESCAPE_PTP_VENDOR_COMMAND 0x0100
#define ESCAPE_PTP_ADD_OBJ_CMD    0x0010
#define ESCAPE_PTP_REM_OBJ_CMD    0x0020
#define ESCAPE_PTP_ADD_OBJ_RESP   0x0040
#define ESCAPE_PTP_REM_OBJ_RESP   0x0080
#define ESCAPE_PTP_ADDREM_PARM1   0x0000
#define ESCAPE_PTP_ADDREM_PARM2   0x0001
#define ESCAPE_PTP_ADDREM_PARM3   0x0002
#define ESCAPE_PTP_ADDREM_PARM4   0x0003
#define ESCAPE_PTP_ADDREM_PARM5   0x0004

/* The number of parameters of a PTP operation. */
#define PTP_MAX_PARAMS 5

/* A vendor command (the input of the escape). */
typedef struct _PTP_VENDOR_DATA_IN {
  WORD OpCode;
  DWORD SessionId;
  DWORD TransactionId;
  DWORD Params[PTP_MAX_PARAMS];
  DWORD NumParams;
  DWORD NextPhase;        /* a PTP_NEXTPHASE_ value */
  BYTE VendorWriteData[1];
} PTP_VENDOR_DATA_IN, *PPTP_VENDOR_DATA_IN;

/* The response of a vendor command (the output of the escape). */
typedef struct _PTP_VENDOR_DATA_OUT {
  WORD ResponseCode;
  DWORD SessionId;
  DWORD TransactionId;
  DWORD Params[PTP_MAX_PARAMS];
  BYTE VendorReadData[1];
} PTP_VENDOR_DATA_OUT, *PPTP_VENDOR_DATA_OUT;

/* The size of the structures without the data. */
#define SIZEOF_REQUIRED_VENDOR_DATA_IN \
  (sizeof(PTP_VENDOR_DATA_IN) - 1)
#define SIZEOF_REQUIRED_VENDOR_DATA_OUT \
  (sizeof(PTP_VENDOR_DATA_OUT) - 1)

/* The data phase of a vendor command. */
#define PTP_NEXTPHASE_READ_DATA  3
#define PTP_NEXTPHASE_WRITE_DATA 4
#define PTP_NEXTPHASE_NO_DATA    5

#endif /* _PTPUSD_H_ */
