/*
 * The math functions that mingw-w64 has only in assembly for x86 and ARM,
 * for Windows NT on MIPS. The MIPS II floating-point unit has the square
 * root instructions. long double is double.
 *
 * Part of clang-retro win32-sdk.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#include <math.h>

/* Returns the square root of x (the sqrt.s instruction). */
float sqrtf(float x) { return __builtin_sqrtf(x); }

/* Returns the square root of x (the sqrt.d instruction). */
long double sqrtl(long double x) { return __builtin_sqrt((double)x); }
