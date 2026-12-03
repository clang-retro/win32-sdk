/*
 * <wiatwcmp.h>: the TWAIN capability pass-through of WIA. A TWAIN
 * application sends a TWAIN capability through the WIA TWAIN data
 * source to the WIA driver, with an escape call.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _WIATWCMP_H_
#define _WIATWCMP_H_

/* The item type flag of a driver that supports the pass-through. */
#define WiaItemTypeTwainCapabilityPassThrough 0x00020000

/* The escape codes (IStiUSD::Escape). */
#define ESC_TWAIN_CAPABILITY             2001
#define ESC_TWAIN_PRIVATE_SUPPORTED_CAPS 2002

/* A TWAIN capability operation. */
typedef struct _TWAIN_CAPABILITY {
  LONG lSize;     /* the size of the structure and the data */
  LONG lMSG;      /* the TWAIN message, for example MSG_GET */
  LONG lCapID;    /* the TWAIN capability ID */
  LONG lConType;  /* the TWAIN container type */
  LONG lRC;       /* the TWAIN return code */
  LONG lCC;       /* the TWAIN condition code */
  LONG lDataSize; /* the size of Data */
  BYTE Data[1];   /* the container data */
} TWAIN_CAPABILITY, *PTWAIN_CAPABILITY;

#endif /* _WIATWCMP_H_ */
