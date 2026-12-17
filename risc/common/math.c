/*
 * The math functions that all the RISC processors of Windows NT need. The
 * i386 list of mingw-w64's msvcrt.def.in has sqrt and pow only as data
 * (__imp_sqrt and __imp_pow), because mingw-w64 has its own sqrt and pow
 * for x86. These processors use the functions of msvcrt.dll, through
 * their import addresses.
 *
 * Part of clang-retro win32-sdk.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#include <math.h>

/* The address of sqrt in msvcrt.dll (its import address table entry). */
extern double (*__imp_sqrt)(double);

/* Returns the square root of x (sqrt of msvcrt.dll). */
double sqrt(double x) { return __imp_sqrt(x); }

/* The address of pow in msvcrt.dll (its import address table entry). */
extern double (*__imp_pow)(double, double);

/* Returns x raised to the power y (pow of msvcrt.dll). */
double pow(double x, double y) { return __imp_pow(x, y); }
