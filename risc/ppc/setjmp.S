/*
 * __mingw_setjmp and __mingw_longjmp for Windows NT on PowerPC. The
 * setjmp and longjmp macros of setjmp.h call these functions. jmp_buf has
 * 32 doubles. The functions keep r1 (word 0), the TOC r2 (word 1), LR
 * (word 2), CR (word 3) and r14-r31 (words 4 to 21), then f14-f31 from
 * byte 96. Each function has a function descriptor (the function name) and
 * the code (the name with ".." before it), as the compiler makes them.
 * The multiple-word instructions (stmw and lmw) are not used, because
 * they cause an alignment exception in little-endian mode.
 *
 * Part of clang-retro win32-sdk.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
  .text

  .globl __mingw_setjmp
  .globl ..__mingw_setjmp
  .p2align 2
__mingw_setjmp:
  .long ..__mingw_setjmp
  .long .TOC.
..__mingw_setjmp:
  stw 1, 0(3)
  stw 2, 4(3)
  mflr 0
  stw 0, 8(3)
  mfcr 0
  stw 0, 12(3)
  .irp r, 14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31
  stw \r, (16 + 4 * (\r - 14))(3)
  .endr
  .irp r, 14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31
  stfd \r, (96 + 8 * (\r - 14))(3)
  .endr
  li 3, 0
  blr

  .globl __mingw_longjmp
  .globl ..__mingw_longjmp
  .p2align 2
__mingw_longjmp:
  .long ..__mingw_longjmp
  .long .TOC.
..__mingw_longjmp:
  lwz 1, 0(3)
  lwz 2, 4(3)
  lwz 0, 8(3)
  mtlr 0
  lwz 0, 12(3)
  /* Restore the fields CR2 to CR4, which the callee keeps. */
  mtcrf 0x38, 0
  .irp r, 14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31
  lwz \r, (16 + 4 * (\r - 14))(3)
  .endr
  .irp r, 14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31
  lfd \r, (96 + 8 * (\r - 14))(3)
  .endr
  /* longjmp(buf, 0) returns 1 from setjmp. */
  mr. 3, 4
  bnelr
  li 3, 1
  blr
