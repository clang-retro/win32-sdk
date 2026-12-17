/*
 * The PowerPC part of winnt.h for Windows NT 3.51 and 4.0 on the PowerPC
 * 601 and later: the thread context, the context flags, the stack frame
 * header and the processor intrinsics. scripts/fix-nt-risc-headers.sh
 * includes this file in mingw-w64's winnt.h.
 *
 * Part of clang-retro win32-sdk.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_WINNT_PPC_H
#define _RETRO_WINNT_PPC_H

#define CONTEXT_CONTROL 0x00000001
#define CONTEXT_FLOATING_POINT 0x00000002
#define CONTEXT_INTEGER 0x00000004
#define CONTEXT_DEBUG_REGISTERS 0x00000008
#define CONTEXT_FULL                                                         \
  (CONTEXT_CONTROL | CONTEXT_FLOATING_POINT | CONTEXT_INTEGER)

/*
 * The thread context: the floating-point registers, the general
 * registers, the control registers and the debug registers.
 */
typedef struct DECLSPEC_ALIGN(8) _CONTEXT {
  /* CONTEXT_FLOATING_POINT */
  double Fpr0, Fpr1, Fpr2, Fpr3, Fpr4, Fpr5, Fpr6, Fpr7;
  double Fpr8, Fpr9, Fpr10, Fpr11, Fpr12, Fpr13, Fpr14, Fpr15;
  double Fpr16, Fpr17, Fpr18, Fpr19, Fpr20, Fpr21, Fpr22, Fpr23;
  double Fpr24, Fpr25, Fpr26, Fpr27, Fpr28, Fpr29, Fpr30, Fpr31;
  double Fpscr;
  /* CONTEXT_INTEGER */
  DWORD Gpr0, Gpr1, Gpr2, Gpr3, Gpr4, Gpr5, Gpr6, Gpr7;
  DWORD Gpr8, Gpr9, Gpr10, Gpr11, Gpr12, Gpr13, Gpr14, Gpr15;
  DWORD Gpr16, Gpr17, Gpr18, Gpr19, Gpr20, Gpr21, Gpr22, Gpr23;
  DWORD Gpr24, Gpr25, Gpr26, Gpr27, Gpr28, Gpr29, Gpr30, Gpr31;
  DWORD Cr, Xer;
  /* CONTEXT_CONTROL */
  DWORD Msr, Iar, Lr, Ctr;
  DWORD ContextFlags;
  DWORD Fill[3];
  /* CONTEXT_DEBUG_REGISTERS */
  DWORD Dr0, Dr1, Dr2, Dr3, Dr4, Dr5, Dr6, Dr7;
} CONTEXT, *PCONTEXT;

/*
 * The header of each stack frame: the back chain, two words for the
 * import glue (the TOC of the caller is at GlueSaved1), three words that
 * are not used, and the home area of the first 8 parameters.
 */
typedef struct _STACK_FRAME_HEADER {
  DWORD BackChain;
  DWORD GlueSaved1;
  DWORD GlueSaved2;
  DWORD Reserved1;
  DWORD Spare1;
  DWORD Spare2;
  DWORD Parameter0, Parameter1, Parameter2, Parameter3;
  DWORD Parameter4, Parameter5, Parameter6, Parameter7;
} STACK_FRAME_HEADER, *PSTACK_FRAME_HEADER;

#include <retro/winnt-risc.h>

#define DbgRaiseAssertionFailure() __asm__ __volatile__("twi 31,0,0x16")

/* Register r13 has the TEB address. NtCurrentTeb calls this function. */
struct _TEB;
static __inline__ struct _TEB *__retro_ppc_teb(void) {
  struct _TEB *teb;
  __asm__("mr %0,13" : "=r"(teb));
  return teb;
}

#endif /* _RETRO_WINNT_PPC_H */
