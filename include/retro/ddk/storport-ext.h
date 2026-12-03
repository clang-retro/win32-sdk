/*
 * Functions of storport.sys for <storport.h> that the XP DDK declares and mingw-w64 does not.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh includes this
 * file at the end of <ddk/storport.h>. docs/completeness.md tells which functions
 * the Win32 SDKs and DDKs declare and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_STORPORT_EXT_H
#define _RETRO_STORPORT_EXT_H

#ifdef __cplusplus
extern "C" {
#endif
/* Changes a ULONG_PTR address to a physical address. */
STORPORTAPI STOR_PHYSICAL_ADDRESS NTAPI StorPortConvertUlongToPhysicalAddress(ULONG_PTR UlongAddress);
/* Reads bytes from an I/O port into a buffer. */
STORPORTAPI VOID NTAPI StorPortReadPortBufferUchar(PUCHAR Port, PUCHAR Buffer, ULONG Count);
/* Reads 16-bit values from an I/O port into a buffer. */
STORPORTAPI VOID NTAPI StorPortReadPortBufferUshort(PUSHORT Port, PUSHORT Buffer, ULONG Count);
/* Reads 32-bit values from an I/O port into a buffer. */
STORPORTAPI VOID NTAPI StorPortReadPortBufferUlong(PULONG Port, PULONG Buffer, ULONG Count);
/* Reads bytes from a memory-mapped register into a buffer. */
STORPORTAPI VOID NTAPI StorPortReadRegisterBufferUchar(PUCHAR Register, PUCHAR Buffer, ULONG Count);
/* Reads 16-bit values from a memory-mapped register into a buffer. */
STORPORTAPI VOID NTAPI StorPortReadRegisterBufferUshort(PUSHORT Register, PUSHORT Buffer, ULONG Count);
/* Reads 32-bit values from a memory-mapped register into a buffer. */
STORPORTAPI VOID NTAPI StorPortReadRegisterBufferUlong(PULONG Register, PULONG Buffer, ULONG Count);
/* Writes bytes from a buffer to an I/O port. */
STORPORTAPI VOID NTAPI StorPortWritePortBufferUchar(PUCHAR Port, PUCHAR Buffer, ULONG Count);
/* Writes 16-bit values from a buffer to an I/O port. */
STORPORTAPI VOID NTAPI StorPortWritePortBufferUshort(PUSHORT Port, PUSHORT Buffer, ULONG Count);
/* Writes 32-bit values from a buffer to an I/O port. */
STORPORTAPI VOID NTAPI StorPortWritePortBufferUlong(PULONG Port, PULONG Buffer, ULONG Count);
/* Writes bytes from a buffer to a memory-mapped register. */
STORPORTAPI VOID NTAPI StorPortWriteRegisterBufferUchar(PUCHAR Register, PUCHAR Buffer, ULONG Count);
/* Writes 16-bit values from a buffer to a memory-mapped register. */
STORPORTAPI VOID NTAPI StorPortWriteRegisterBufferUshort(PUSHORT Register, PUSHORT Buffer, ULONG Count);
/* Writes 32-bit values from a buffer to a memory-mapped register. */
STORPORTAPI VOID NTAPI StorPortWriteRegisterBufferUlong(PULONG Register, PULONG Buffer, ULONG Count);

#ifdef __cplusplus
}
#endif

#endif
