/*
 * Functions of tape.sys for <minitape.h> that the XP DDK declares and mingw-w64 does not.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh includes this
 * file at the end of <ddk/minitape.h>. docs/completeness.md tells which functions
 * the Win32 SDKs and DDKs declare and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_MINITAPE_EXT_H
#define _RETRO_MINITAPE_EXT_H

#ifdef __cplusplus
extern "C" {
#endif
struct _SCSI_REQUEST_BLOCK;
struct _TAPE_INIT_DATA_EX;

/* Registers a tape miniclass driver with the tape class driver. */
ULONG NTAPI TapeClassInitialize(PVOID Argument1, PVOID Argument2, struct _TAPE_INIT_DATA_EX *TapeInitData);
/* Gets a data buffer for an SRB. */
BOOLEAN NTAPI TapeClassAllocateSrbBuffer(struct _SCSI_REQUEST_BLOCK *Srb, ULONG SrbBufferSize);
/* Sets a buffer to zero. */
VOID NTAPI TapeClassZeroMemory(PVOID Buffer, ULONG BufferSize);
/* Compares two buffers. Gives the number of bytes that are the same. */
ULONG NTAPI TapeClassCompareMemory(PVOID Source1, PVOID Source2, ULONG Length);
/* Divides one LARGE_INTEGER by another. */
LARGE_INTEGER NTAPI TapeClassLiDiv(LARGE_INTEGER Dividend, LARGE_INTEGER Divisor);
/* Changes a physical block address of a QIC tape to a logical block address. */
ULONG NTAPI TapeClassPhysicalBlockToLogicalBlock(UCHAR DensityCode, ULONG PhysicalBlockAddress, ULONG BlockLength, BOOLEAN FromBOP);
/* Changes a logical block address of a QIC tape to a physical block address. */
TAPE_PHYS_POSITION NTAPI TapeClassLogicalBlockToPhysicalBlock(UCHAR DensityCode, ULONG LogicalBlockAddress, ULONG BlockLength, BOOLEAN FromBOP);
/* Writes a debug message of the tape class driver. */
VOID __cdecl TapeDebugPrint(ULONG DebugPrintLevel, PCCHAR DebugMessage, ...);

#ifdef __cplusplus
}
#endif

#endif
