/*
 * The MIPS part of winnt.h for Windows NT 3.1 to 4.0 on the MIPS R4000
 * and R4400: the thread context, the context flags and the processor
 * intrinsics. scripts/fix-nt-risc-headers.sh includes this file in
 * mingw-w64's winnt.h.
 *
 * Part of clang-retro win32-sdk.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_WINNT_MIPS_H
#define _RETRO_WINNT_MIPS_H

#define CONTEXT_R4000 0x00010000
#define CONTEXT_CONTROL (CONTEXT_R4000 | 0x00000001)
#define CONTEXT_FLOATING_POINT (CONTEXT_R4000 | 0x00000002)
#define CONTEXT_INTEGER (CONTEXT_R4000 | 0x00000004)
#define CONTEXT_EXTENDED_FLOAT (CONTEXT_FLOATING_POINT | 0x00000008)
#define CONTEXT_EXTENDED_INTEGER (CONTEXT_INTEGER | 0x00000010)
#define CONTEXT_FULL                                                         \
  (CONTEXT_CONTROL | CONTEXT_FLOATING_POINT | CONTEXT_INTEGER |              \
   CONTEXT_EXTENDED_INTEGER)

/* The size of the 32-bit form of the context (to ContextFlags). */
#define CONTEXT32_LENGTH 0x130

#define INITIAL_PSR 0
#define INITIAL_FSR 0

/*
 * The thread context. The 32-bit form has the 32-bit registers. The
 * extended form (CONTEXT_EXTENDED_INTEGER and CONTEXT_EXTENDED_FLOAT) has
 * the 64-bit registers of the R4000 in the same memory.
 */
typedef struct DECLSPEC_ALIGN(8) _CONTEXT {
  union {
    DWORD Argument[4];
    DWORDLONG Alignment;
  };
  union {
    struct {
      DWORD FltF0, FltF1, FltF2, FltF3, FltF4, FltF5, FltF6, FltF7;
      DWORD FltF8, FltF9, FltF10, FltF11, FltF12, FltF13, FltF14, FltF15;
      DWORD FltF16, FltF17, FltF18, FltF19, FltF20, FltF21, FltF22, FltF23;
      DWORD FltF24, FltF25, FltF26, FltF27, FltF28, FltF29, FltF30, FltF31;
      DWORD IntZero, IntAt, IntV0, IntV1, IntA0, IntA1, IntA2, IntA3;
      DWORD IntT0, IntT1, IntT2, IntT3, IntT4, IntT5, IntT6, IntT7;
      DWORD IntS0, IntS1, IntS2, IntS3, IntS4, IntS5, IntS6, IntS7;
      DWORD IntT8, IntT9, IntK0, IntK1, IntGp, IntSp, IntS8, IntRa;
      DWORD IntLo, IntHi;
      DWORD Fsr, Fir, Psr;
      DWORD ContextFlags;
    };
    struct {
      DWORDLONG XFltF0, XFltF1, XFltF2, XFltF3, XFltF4, XFltF5, XFltF6;
      DWORDLONG XFltF7, XFltF8, XFltF9, XFltF10, XFltF11, XFltF12, XFltF13;
      DWORDLONG XFltF14, XFltF15, XFltF16, XFltF17, XFltF18, XFltF19;
      DWORDLONG XFltF20, XFltF21, XFltF22, XFltF23, XFltF24, XFltF25;
      DWORDLONG XFltF26, XFltF27, XFltF28, XFltF29, XFltF30, XFltF31;
      DWORD Fill1, Fill2;
      DWORD XFsr, XFir, XPsr;
      DWORD XContextFlags;
      DWORDLONG XIntZero, XIntAt, XIntV0, XIntV1, XIntA0, XIntA1, XIntA2;
      DWORDLONG XIntA3, XIntT0, XIntT1, XIntT2, XIntT3, XIntT4, XIntT5;
      DWORDLONG XIntT6, XIntT7, XIntS0, XIntS1, XIntS2, XIntS3, XIntS4;
      DWORDLONG XIntS5, XIntS6, XIntS7, XIntT8, XIntT9, XIntK0, XIntK1;
      DWORDLONG XIntGp, XIntSp, XIntS8, XIntRa, XIntLo, XIntHi;
    };
  };
} CONTEXT, *PCONTEXT;

/* The function table entry of .pdata (5 words, as on the Alpha). */
typedef struct _IMAGE_ALPHA_RUNTIME_FUNCTION_ENTRY RUNTIME_FUNCTION,
    *PRUNTIME_FUNCTION;

/* The interlocked functions are the compiler intrinsics (LL and SC). */
#define BitTest _bittest
#define BitTestAndComplement _bittestandcomplement
#define BitTestAndSet _bittestandset
#define BitTestAndReset _bittestandreset
#define BitScanForward _BitScanForward
#define BitScanReverse _BitScanReverse
#define InterlockedIncrement16 _InterlockedIncrement16
#define InterlockedDecrement16 _InterlockedDecrement16
#define InterlockedCompareExchange16 _InterlockedCompareExchange16
#define InterlockedAnd _InterlockedAnd
#define InterlockedOr _InterlockedOr
#define InterlockedXor _InterlockedXor
#define InterlockedIncrement _InterlockedIncrement
#define InterlockedIncrementAcquire InterlockedIncrement
#define InterlockedIncrementRelease InterlockedIncrement
#define InterlockedDecrement _InterlockedDecrement
#define InterlockedDecrementAcquire InterlockedDecrement
#define InterlockedDecrementRelease InterlockedDecrement
#define InterlockedAdd _InterlockedAdd
#define InterlockedExchange _InterlockedExchange
#define InterlockedExchangeAdd _InterlockedExchangeAdd
#define InterlockedCompareExchange _InterlockedCompareExchange
#define InterlockedCompareExchangeAcquire InterlockedCompareExchange
#define InterlockedCompareExchangeRelease InterlockedCompareExchange
#define InterlockedExchangePointer _InterlockedExchangePointer
#define InterlockedCompareExchangePointer _InterlockedCompareExchangePointer
#define InterlockedCompareExchangePointerAcquire                            \
  _InterlockedCompareExchangePointer
#define InterlockedCompareExchangePointerRelease                            \
  _InterlockedCompareExchangePointer

#define YieldProcessor() __asm__ __volatile__("" ::: "memory")
#define MemoryBarrier() __asm__ __volatile__("sync" ::: "memory")
#define PreFetchCacheLine(l, a)
#define ReadForWriteAccess(p) (*(p))
#define DbgRaiseAssertionFailure() __asm__ __volatile__("break 0")

/* The processor control region of NT on MIPS has the TEB address here. */
#define MIPS_PCR_TEB_ADDRESS 0x7ffff4a8

#endif /* _RETRO_WINNT_MIPS_H */
