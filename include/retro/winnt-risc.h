/*
 * The part of winnt.h that is the same for all the RISC processors of
 * Windows NT 3.1 to 4.0 (MIPS, PowerPC and Alpha): the function table
 * entry, the interlocked functions and the memory barrier. The
 * include/retro/winnt-ARCH.h file of each processor includes this file.
 *
 * Part of clang-retro win32-sdk.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_WINNT_RISC_H
#define _RETRO_WINNT_RISC_H

/* The function table entry of .pdata (5 words, as on the Alpha). */
typedef struct _IMAGE_ALPHA_RUNTIME_FUNCTION_ENTRY RUNTIME_FUNCTION,
    *PRUNTIME_FUNCTION;

/* The interlocked functions are the compiler intrinsics (load-linked and store-conditional). */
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
#define InterlockedCompareExchange64 _InterlockedCompareExchange64
#define InterlockedCompareExchangePointer _InterlockedCompareExchangePointer
#define InterlockedCompareExchangePointerAcquire                            \
  _InterlockedCompareExchangePointer
#define InterlockedCompareExchangePointerRelease                            \
  _InterlockedCompareExchangePointer

#define YieldProcessor() __asm__ __volatile__("" ::: "memory")
#ifdef __alpha__
#define MemoryBarrier() __asm__ __volatile__("mb" ::: "memory")
#else
#define MemoryBarrier() __asm__ __volatile__("sync" ::: "memory")
#endif
#define PreFetchCacheLine(l, a)
#define ReadForWriteAccess(p) (*(p))
#endif /* _RETRO_WINNT_RISC_H */
