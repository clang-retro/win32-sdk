/*
 * The Alpha part of winnt.h for Windows NT 3.1 to 4.0 on the Alpha AXP
 * (21064 and later): the thread context, the context flags and the
 * processor intrinsics. scripts/fix-nt-risc-headers.sh includes this file
 * in mingw-w64's winnt.h.
 *
 * Part of clang-retro win32-sdk.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_WINNT_ALPHA_H
#define _RETRO_WINNT_ALPHA_H

#define CONTEXT_ALPHA 0x00020000
#define CONTEXT_CONTROL (CONTEXT_ALPHA | 0x00000001)
#define CONTEXT_FLOATING_POINT (CONTEXT_ALPHA | 0x00000002)
#define CONTEXT_INTEGER (CONTEXT_ALPHA | 0x00000004)
#define CONTEXT_FULL                                                         \
  (CONTEXT_CONTROL | CONTEXT_FLOATING_POINT | CONTEXT_INTEGER)

#define INITIAL_PSR 0
#define INITIAL_FPCR 0

/*
 * The thread context. All the registers are 64 bits: the floating-point
 * registers, the integer registers in register-number order, then the
 * floating-point control register, the software control register, the
 * fault address and the processor status.
 */
typedef struct DECLSPEC_ALIGN(16) _CONTEXT {
  ULONGLONG FltF0, FltF1, FltF2, FltF3, FltF4, FltF5, FltF6, FltF7;
  ULONGLONG FltF8, FltF9, FltF10, FltF11, FltF12, FltF13, FltF14, FltF15;
  ULONGLONG FltF16, FltF17, FltF18, FltF19, FltF20, FltF21, FltF22, FltF23;
  ULONGLONG FltF24, FltF25, FltF26, FltF27, FltF28, FltF29, FltF30, FltF31;
  ULONGLONG IntV0, IntT0, IntT1, IntT2, IntT3, IntT4, IntT5, IntT6;
  ULONGLONG IntT7, IntS0, IntS1, IntS2, IntS3, IntS4, IntS5, IntFp;
  ULONGLONG IntA0, IntA1, IntA2, IntA3, IntA4, IntA5, IntT8, IntT9;
  ULONGLONG IntT10, IntT11, IntRa, IntT12, IntAt, IntGp, IntSp, IntZero;
  ULONGLONG Fpcr;
  ULONGLONG SoftFpcr;
  ULONGLONG Fir;
  DWORD Psr;
  DWORD ContextFlags;
  DWORD Fill[4];
} CONTEXT, *PCONTEXT;

#include <retro/winnt-risc.h>

#define DbgRaiseAssertionFailure() __asm__ __volatile__("call_pal 0x80")

/* The PAL call rdteb (0xab) puts the TEB address in v0. NtCurrentTeb
   calls this function. */
struct _TEB;
static __inline__ struct _TEB *__retro_alpha_teb(void) {
  register struct _TEB *teb __asm__("$0");
  __asm__ __volatile__("call_pal 0xab" : "=r"(teb));
  return teb;
}

#endif /* _RETRO_WINNT_ALPHA_H */
