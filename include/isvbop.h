/*
 * <isvbop.h>: the BOP instructions that a 16-bit MS-DOS or Windows
 * program uses to call a virtual device driver (VDD) of NTVDM. The VDD
 * side is in <vddsvc.h>.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _ISVBOP_H_
#define _ISVBOP_H_

/* The BOP numbers. A BOP is the bytes C4 C4 and then the number. */
#define BOP_3RDPARTY   0x58
#define BOP_UNSIMULATE 0xFE

/*
 * The macros below put the BOP bytes into the code. Before
 * RegisterModule, set DS:SI to the DLL name, ES:DI to the init routine
 * name and DS:BX to the dispatch routine name. RegisterModule gives
 * back the handle in AX (carry set on error). Before DispatchCall and
 * UnRegisterModule, set AX to the handle.
 */
#if defined(__GNUC__) || defined(__clang__)
#define RegisterModule()   __asm__ __volatile__(".byte 0xC4, 0xC4, 0x58, 0x00")
#define UnRegisterModule() __asm__ __volatile__(".byte 0xC4, 0xC4, 0x58, 0x01")
#define DispatchCall()     __asm__ __volatile__(".byte 0xC4, 0xC4, 0x58, 0x02")
#define VDDUnSimulate16()  __asm__ __volatile__(".byte 0xC4, 0xC4, 0xFE")
#else
#define RegisterModule() \
  _asm _emit 0xC4 _asm _emit 0xC4 _asm _emit BOP_3RDPARTY _asm _emit 0x0
#define UnRegisterModule() \
  _asm _emit 0xC4 _asm _emit 0xC4 _asm _emit BOP_3RDPARTY _asm _emit 0x1
#define DispatchCall() \
  _asm _emit 0xC4 _asm _emit 0xC4 _asm _emit BOP_3RDPARTY _asm _emit 0x2
#define VDDUnSimulate16() \
  _asm _emit 0xC4 _asm _emit 0xC4 _asm _emit BOP_UNSIMULATE
#endif

#endif /* _ISVBOP_H_ */
