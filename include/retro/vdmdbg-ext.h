/*
 * Functions of vdmdbg.dll for <vdmdbg.h>: the thread context functions of
 * the NT 3.51 and NT 4.0 SDKs. Later SDKs replaced them with VDMGetContext
 * and VDMSetContext, so mingw-w64 does not declare them.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh includes this
 * file at the end of <vdmdbg.h>. docs/completeness.md tells which functions
 * the Win32 SDKs declare and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_VDMDBG_EXT_H
#define _RETRO_VDMDBG_EXT_H

#ifdef __cplusplus
extern "C" {
#endif

/* Gets the VDM context of the thread that caused a debug event. */
WINBOOL WINAPI VDMGetThreadContext(LPDEBUG_EVENT lpDebugEvent,
                                   LPVDMCONTEXT lpVDMContext);
/* Sets the VDM context of the thread that caused a debug event. */
WINBOOL WINAPI VDMSetThreadContext(LPDEBUG_EVENT lpDebugEvent,
                                   LPVDMCONTEXT lpVDMContext);

#ifdef __cplusplus
}
#endif

#endif
