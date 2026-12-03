/*
 * Additions for <winuser.h>: the isolation-aware wrappers of user32.dll
 * (<winuser.inl>), when ISOLATION_AWARE_ENABLED is 1.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh includes this
 * file at the end of <winuser.h>. docs/completeness.md tells which headers
 * the Windows SDKs and DDKs have and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_WINUSER_EXT_H
#define _RETRO_WINUSER_EXT_H

#include <winuser.inl>

#endif /* _RETRO_WINUSER_EXT_H */
