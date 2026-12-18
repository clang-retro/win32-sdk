/*
 * The SuperH part of winnt.h for Windows CE on the SH-3 and the SH-4:
 * the thread context, the context flags and the processor intrinsics.
 * scripts/fix-nt-risc-headers.sh includes this file in mingw-w64's
 * winnt.h. The SH-4 has the floating-point registers in the context.
 *
 * Part of clang-retro win32-sdk.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_WINNT_SH_H
#define _RETRO_WINNT_SH_H

#define CONTEXT_SH3 0x00000040
#define CONTEXT_SH4 0x000000c0
#define CONTEXT_CONTROL (CONTEXT_SH3 | 0x00000001)
#define CONTEXT_INTEGER (CONTEXT_SH3 | 0x00000002)
#if defined(__SH4__) || defined(__SH4_SINGLE__)
#define CONTEXT_FLOATING_POINT (CONTEXT_SH4 | 0x00000004)
#define CONTEXT_FULL                                                         \
  (CONTEXT_CONTROL | CONTEXT_INTEGER | CONTEXT_FLOATING_POINT)
#else
#define CONTEXT_DEBUG_REGISTERS (CONTEXT_SH3 | 0x00000008)
#define CONTEXT_FULL (CONTEXT_CONTROL | CONTEXT_INTEGER)
#endif

/*
 * The thread context. Fir is the program counter and Psr is the status
 * register (SR). The SH-3 has the user break controller registers. The
 * SH-4 has the FPU registers of both banks.
 */
typedef struct _CONTEXT {
  ULONG ContextFlags;
  ULONG PR;
  ULONG MACH;
  ULONG MACL;
  ULONG GBR;
  ULONG R0, R1, R2, R3, R4, R5, R6, R7;
  ULONG R8, R9, R10, R11, R12, R13, R14, R15;
  ULONG Fir;
  ULONG Psr;
#if defined(__SH4__) || defined(__SH4_SINGLE__)
  ULONG Fpscr;
  ULONG Fpul;
  ULONG FRegs[16];
  ULONG xFRegs[16];
#else
  ULONG OldStuff[2];
  ULONG BarA;
  UCHAR BasrA;
  UCHAR BamrA;
  USHORT BbrA;
  ULONG BarB;
  UCHAR BasrB;
  UCHAR BamrB;
  USHORT BbrB;
  ULONG BdrB;
  ULONG BdmrB;
  USHORT Brcr;
  USHORT Align;
#endif
} CONTEXT, *PCONTEXT;

#include <retro/winnt-risc.h>

/* SuperH has no memory barrier instruction for one processor. */
#undef MemoryBarrier
#define MemoryBarrier() __asm__ __volatile__("" ::: "memory")

#define DbgRaiseAssertionFailure() __asm__ __volatile__("trapa #1")

/* Windows CE has no TEB that programs can read. */
#define __retro_sh_teb() ((struct _TEB *)0)

#endif /* _RETRO_WINNT_SH_H */
