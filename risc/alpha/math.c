/*
 * The math functions that mingw-w64 has only in assembly for x86 and ARM,
 * for Windows NT on the Alpha AXP. The 21064 has no square root
 * instruction (it came with the FIX extension of the 21264), so sqrtf and
 * sqrtl call sqrt, as on the PowerPC 601. This file uses the PowerPC
 * functions.
 *
 * Part of clang-retro win32-sdk.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#include "../ppc/math.c"
