/*
 * Functions of portcls.sys for <portcls.h> that the XP DDK declares and mingw-w64 does not.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh includes this
 * file at the end of <ddk/portcls.h>. docs/completeness.md tells which functions
 * the Win32 SDKs and DDKs declare and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_PORTCLS_EXT_H
#define _RETRO_PORTCLS_EXT_H

#ifdef __cplusplus
extern "C" {
#endif
/* Completes an event request that a miniport driver kept pending. */
NTSTATUS NTAPI PcCompletePendingEventRequest(struct _PCEVENT_REQUEST *EventRequest, NTSTATUS NtStatus);

#ifdef __cplusplus
}
#endif

#endif
