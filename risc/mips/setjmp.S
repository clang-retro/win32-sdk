/*
 * __mingw_setjmp and __mingw_longjmp for Windows NT on MIPS (o32). The
 * setjmp and longjmp macros of setjmp.h call these functions. jmp_buf has
 * 16 doubles: the functions keep $s0-$s7, $s8, $sp, $ra and $gp in the
 * first 12 words, and $f20-$f30 in the next 6 doubles.
 *
 * Part of clang-retro win32-sdk.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
  .text
  .set noreorder
  .set noat

  .globl __mingw_setjmp
  .p2align 2
__mingw_setjmp:
  sw $s0, 0($a0)
  sw $s1, 4($a0)
  sw $s2, 8($a0)
  sw $s3, 12($a0)
  sw $s4, 16($a0)
  sw $s5, 20($a0)
  sw $s6, 24($a0)
  sw $s7, 28($a0)
  sw $s8, 32($a0)
  sw $sp, 36($a0)
  sw $ra, 40($a0)
  sw $gp, 44($a0)
  sdc1 $f20, 48($a0)
  sdc1 $f22, 56($a0)
  sdc1 $f24, 64($a0)
  sdc1 $f26, 72($a0)
  sdc1 $f28, 80($a0)
  sdc1 $f30, 88($a0)
  jr $ra
  move $v0, $zero

  .globl __mingw_longjmp
  .p2align 2
__mingw_longjmp:
  lw $s0, 0($a0)
  lw $s1, 4($a0)
  lw $s2, 8($a0)
  lw $s3, 12($a0)
  lw $s4, 16($a0)
  lw $s5, 20($a0)
  lw $s6, 24($a0)
  lw $s7, 28($a0)
  lw $s8, 32($a0)
  lw $sp, 36($a0)
  lw $ra, 40($a0)
  lw $gp, 44($a0)
  ldc1 $f20, 48($a0)
  ldc1 $f22, 56($a0)
  ldc1 $f24, 64($a0)
  ldc1 $f26, 72($a0)
  ldc1 $f28, 80($a0)
  ldc1 $f30, 88($a0)
  /* longjmp(buf, 0) returns 1 from setjmp. */
  bnez $a1, 1f
  move $v0, $a1
  li $v0, 1
1:
  jr $ra
  nop
