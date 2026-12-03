/*
 * Functions of tdi.sys for <tdikrnl.h> that the XP DDK declares and mingw-w64 does not.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh includes this
 * file at the end of <ddk/tdikrnl.h>. docs/completeness.md tells which functions
 * the Win32 SDKs and DDKs declare and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_TDIKRNL_EXT_H
#define _RETRO_TDIKRNL_EXT_H

#ifdef __cplusplus
extern "C" {
#endif
/* Removes the bind and unbind handlers that TdiRegisterNotificationHandler registered. */
NTSTATUS NTAPI TdiDeregisterNotificationHandler(HANDLE BindingHandle);
/* Copies a buffer to an MDL chain at DISPATCH_LEVEL, with the reserved mapping of the system. */
NTSTATUS NTAPI TdiCopyBufferToMdlWithReservedMappingAtDpcLevel(PVOID SourceBuffer, PMDL TargetMdl, ULONG TargetOffset, ULONG BytesToCopy);
/* Opens a NetBIOS address object. */
NTSTATUS NTAPI TdiOpenNetbiosAddress(PHANDLE FileHandle, PUCHAR Buffer, PVOID DeviceName, PVOID Name);

#ifdef __cplusplus
}
#endif

#endif
