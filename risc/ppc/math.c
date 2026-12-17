/*
 * The math functions that mingw-w64 has only in assembly for x86 and ARM,
 * for Windows NT on PowerPC. The PowerPC 601 and 603 have no square root
 * instruction, so these functions call sqrt (risc/common/math.c). long
 * double is double. no_builtin("sqrt") stops the compiler from changing
 * the call to sqrt into a call to sqrtf, which would call the function
 * itself.
 *
 * Part of clang-retro win32-sdk.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#include <math.h>

/* Returns the square root of x (sqrt of msvcrt.dll). */
__attribute__((no_builtin("sqrt"))) float sqrtf(float x) {
  return (float)sqrt((double)x);
}

/* Returns the square root of x (sqrt of msvcrt.dll). */
__attribute__((no_builtin("sqrt"))) long double sqrtl(long double x) {
  return sqrt((double)x);
}
