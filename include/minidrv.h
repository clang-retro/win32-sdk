/*
 * <minidrv.h>: the common header of the samples of Unidrv minidrivers and
 * printer plug-ins. It includes the system headers that a plug-in uses,
 * <printoem.h> and <prntfont.h>. It also gives the resource types of
 * Unidrv and simple debug macros.
 *
 * Define KERNEL_MODE for a rendering plug-in. Define USERMODE_DRIVER for
 * a rendering plug-in that runs in user mode. Do not define them for a
 * user interface plug-in.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _MINIDRV_H_
#define _MINIDRV_H_

#include <stddef.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>
#include <objbase.h>
#include <windows.h>
#include <winddi.h>
#include <winspool.h>
#include <tchar.h>
#include <excpt.h>
#ifndef KERNEL_MODE
#include <compstui.h>
#include <winddiui.h>
#endif

#include <printoem.h>
#include <prntfont.h>

/* The resource types in a Unidrv minidriver DLL. */
#define RC_TABLES      257
#define RC_FONT        258
#define RC_TRANSTAB    259
#define RC_UFM         260
#define RC_GTT         261
#define RC_FD_GLYPHSET 262
#define RC_HTPATTERN   264

/* The debug message levels of the sample macros. */
#define DBG_VERBOSE 1
#define DBG_TERSE   2
#define DBG_WARNING 3
#define DBG_ERROR   4
#define DBG_RIP     5

/* A rendering plug-in stops in the debugger through GDI. */
#if defined(KERNEL_MODE) && !defined(USERMODE_DRIVER)
#undef DbgBreakPoint
#define DbgBreakPoint EngDebugBreak
#endif

#endif /* _MINIDRV_H_ */
