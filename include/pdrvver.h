/*
 * <pdrvver.h>: the version resource values of a printer driver resource
 * DLL. Include it in the .rc file before <common.ver>. Define the
 * VER_*_STR values of your DLL before you include this file. If you do
 * not, the file gives sample values.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _PDRVVER_H_
#define _PDRVVER_H_

#include <ntverp.h>

/* A printer driver DLL with version information (version 3 driver). */
#define VER_FILETYPE    VFT_DRV
#define VER_FILESUBTYPE VFT2_DRV_VERSIONED_PRINTER

/* The driver version: the major number is the printer driver version. */
#define VER_FILEVERSION 0, 3, 0, 0

#ifndef VER_FILEDESCRIPTION_STR
#define VER_FILEDESCRIPTION_STR "Sample Printer Driver Resource DLL"
#endif
#ifndef VER_INTERNALNAME_STR
#define VER_INTERNALNAME_STR "SAMPLERES.DLL"
#endif
#ifndef VER_ORIGINALFILENAME_STR
#define VER_ORIGINALFILENAME_STR "SAMPLERES.DLL"
#endif

#endif /* _PDRVVER_H_ */
