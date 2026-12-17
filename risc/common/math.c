/*
 * The math functions that all the RISC processors of Windows NT need. The
 * i386 list of mingw-w64's msvcrt.def.in has sqrt only as data
 * (__imp_sqrt), because mingw-w64 has its own sqrt for x86. These
 * processors use sqrt of msvcrt.dll, through its import address.
 *
 * Part of clang-retro win32-sdk.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#include <math.h>

/* The address of sqrt in msvcrt.dll (its import address table entry). */
extern double (*__imp_sqrt)(double);

/* Returns the square root of x (sqrt of msvcrt.dll). */
double sqrt(double x) { return __imp_sqrt(x); }
