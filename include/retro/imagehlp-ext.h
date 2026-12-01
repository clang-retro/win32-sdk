/*
 * Functions of imagehlp.dll for <imagehlp.h> that the NT 4.0 SDK declares.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh includes this
 * file at the end of <imagehlp.h>. docs/completeness.md tells which functions
 * the Win32 SDKs declare and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_IMAGEHLP_EXT_H
#define _RETRO_IMAGEHLP_EXT_H

#ifdef __cplusplus
extern "C" {
#endif

/* Removes the private CodeView symbols from debug data. The function
   allocates the new debug data and gives its address and size. */
WINBOOL IMAGEAPI RemovePrivateCvSymbolic(PCHAR DebugData, PCHAR *NewDebugData, ULONG *NewDebugSize);
/* Removes the relocations from an image file. */
VOID IMAGEAPI RemoveRelocations(PCHAR ImageName);

#ifdef __cplusplus
}
#endif

#endif
