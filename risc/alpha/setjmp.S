/*
 * __mingw_setjmp and __mingw_longjmp for Windows NT on the Alpha AXP. The
 * setjmp and longjmp macros of setjmp.h call these functions. jmp_buf has
 * 24 doubles (8 bytes each): the functions keep s0-s5, fp, ra, gp and sp
 * in the first 10 quadwords, and f2-f9 in the next 8.
 *
 * Part of clang-retro win32-sdk.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
  .text

  .globl __mingw_setjmp
  .p2align 4
__mingw_setjmp:
  stq $9, 0($16)
  stq $10, 8($16)
  stq $11, 16($16)
  stq $12, 24($16)
  stq $13, 32($16)
  stq $14, 40($16)
  stq $15, 48($16)
  stq $26, 56($16)
  stq $29, 64($16)
  stq $30, 72($16)
  stt $f2, 80($16)
  stt $f3, 88($16)
  stt $f4, 96($16)
  stt $f5, 104($16)
  stt $f6, 112($16)
  stt $f7, 120($16)
  stt $f8, 128($16)
  stt $f9, 136($16)
  bis $31, $31, $0
  ret $31, ($26), 1

  .globl __mingw_longjmp
  .p2align 4
__mingw_longjmp:
  ldq $9, 0($16)
  ldq $10, 8($16)
  ldq $11, 16($16)
  ldq $12, 24($16)
  ldq $13, 32($16)
  ldq $14, 40($16)
  ldq $15, 48($16)
  ldq $26, 56($16)
  ldq $29, 64($16)
  ldq $30, 72($16)
  ldt $f2, 80($16)
  ldt $f3, 88($16)
  ldt $f4, 96($16)
  ldt $f5, 104($16)
  ldt $f6, 112($16)
  ldt $f7, 120($16)
  ldt $f8, 128($16)
  ldt $f9, 136($16)
  /* longjmp(buf, 0) returns 1 from setjmp: v0 = a1, or 1 if a1 is 0. */
  bis $31, 1, $0
  cmovne $17, $17, $0
  ret $31, ($26), 1
