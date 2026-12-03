/*
 * <warning.h>: the DDK build environment includes this file in each
 * compilation. It turns off compiler warnings that the DDK headers cause,
 * and in C it gives the short names of the structured exception handling
 * keywords (try, except, finally, leave).
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_DDK_WARNING_H_
#define _RETRO_DDK_WARNING_H_

#ifdef _MSC_VER
#pragma warning(disable: 4001 4201 4214 4514)
#endif

#ifndef __cplusplus
#define try __try
#define except __except
#define finally __finally
#define leave __leave
#endif

/* "typename" in C++ (a dependent type name in a template). */
#ifdef __cplusplus
#define __TYPENAME typename
#else
#define __TYPENAME
#endif

#endif /* _RETRO_DDK_WARNING_H_ */
