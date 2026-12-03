/*
 * <nt_vdd.h>: the services that NTVDM.EXE gives to a virtual device driver
 * (VDD). A VDD is a Win32 DLL that NTVDM.EXE loads. It emulates a device
 * for MS-DOS and Win16 programs: I/O ports, memory, IRQ lines and DMA.
 * Link a VDD with ntvdm (libntvdm.a).
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _NT_VDD_
#define _NT_VDD_

#include <windows.h>

#ifdef __cplusplus
extern "C" {
#endif

/* I/O port handlers. NTVDM.EXE calls them when a 16-bit program reads or
 * writes a port that the VDD hooked. */
typedef VOID (WINAPI *PFNVDD_INB)(WORD iport, BYTE *data);
typedef VOID (WINAPI *PFNVDD_INW)(WORD iport, WORD *data);
typedef VOID (WINAPI *PFNVDD_INSB)(WORD iport, BYTE *data, WORD count);
typedef VOID (WINAPI *PFNVDD_INSW)(WORD iport, WORD *data, WORD count);
typedef VOID (WINAPI *PFNVDD_OUTB)(WORD iport, BYTE data);
typedef VOID (WINAPI *PFNVDD_OUTW)(WORD iport, WORD data);
typedef VOID (WINAPI *PFNVDD_OUTSB)(WORD iport, BYTE *data, WORD count);
typedef VOID (WINAPI *PFNVDD_OUTSW)(WORD iport, WORD *data, WORD count);

/* The port handlers of a VDD. A NULL byte handler is not permitted; a
 * NULL word or string handler makes NTVDM.EXE use the byte handler. */
typedef struct _VDD_IO_HANDLERS {
  PFNVDD_INB inb_handler;
  PFNVDD_INW inw_handler;
  PFNVDD_INSB insb_handler;
  PFNVDD_INSW insw_handler;
  PFNVDD_OUTB outb_handler;
  PFNVDD_OUTW outw_handler;
  PFNVDD_OUTSB outsb_handler;
  PFNVDD_OUTSW outsw_handler;
} VDD_IO_HANDLERS, *PVDD_IO_HANDLERS;

/* A range of I/O ports, First to Last (both included). */
typedef struct _VDD_IO_PORTRANGE {
  WORD First;
  WORD Last;
} VDD_IO_PORTRANGE, *PVDD_IO_PORTRANGE;

BOOL WINAPI VDDInstallIOHook(HANDLE hVdd, WORD cPortRange,
                             PVDD_IO_PORTRANGE pPortRange,
                             PVDD_IO_HANDLERS IOhandler);
VOID WINAPI VDDDeInstallIOHook(HANDLE hVdd, WORD cPortRange,
                               PVDD_IO_PORTRANGE pPortRange);

/* IRQ lines. VDDReserveIrqLine returns the line, or 0xFFFF on failure. */
WORD WINAPI VDDReserveIrqLine(HANDLE hVdd, WORD IrqLine);
BOOL WINAPI VDDReleaseIrqLine(HANDLE hVdd, WORD IrqLine);

/* The state of a channel of the virtual DMA controller. */
typedef struct _VDD_DMA_INFO {
  WORD addr;
  WORD count;
  WORD page;
  BYTE status;
  BYTE mode;
  BYTE mask;
} VDD_DMA_INFO, *PVDD_DMA_INFO;

/* The fields that VDDSetDMA sets. */
#define VDD_DMA_ADDR   0x01
#define VDD_DMA_COUNT  0x02
#define VDD_DMA_PAGE   0x04
#define VDD_DMA_STATUS 0x08
#define VDD_DMA_ALL    (VDD_DMA_ADDR | VDD_DMA_COUNT | VDD_DMA_PAGE | \
                        VDD_DMA_STATUS)

DWORD WINAPI VDDRequestDMA(HANDLE hVdd, WORD iChannel, PVOID Buffer,
                           DWORD length);
BOOL WINAPI VDDQueryDMA(HANDLE hVdd, WORD iChannel, PVDD_DMA_INFO pDmaInfo);
BOOL WINAPI VDDSetDMA(HANDLE hVdd, WORD iChannel, WORD fDMA,
                      PVDD_DMA_INFO pDmaInfo);

/* Memory-mapped I/O. NTVDM.EXE calls the handler when a 16-bit program
 * touches a hooked page. RWMode is 0 for a read and 1 for a write. */
typedef VOID (WINAPI *PVDD_MEMORY_HANDLER)(PVOID FaultAddress, ULONG RWMode);

BOOL WINAPI VDDInstallMemoryHook(HANDLE hVdd, PVOID pStart, DWORD count,
                                 PVDD_MEMORY_HANDLER MemoryHandler);
BOOL WINAPI VDDDeInstallMemoryHook(HANDLE hVdd, PVOID pStart, DWORD count);
BOOL WINAPI VDDAllocMem(HANDLE hVdd, PVOID Address, ULONG Size);
BOOL WINAPI VDDFreeMem(HANDLE hVdd, PVOID Address, ULONG Size);
BOOL WINAPI VDDIncludeMem(HANDLE hVdd, PVOID Address, ULONG Size);
BOOL WINAPI VDDExcludeMem(HANDLE hVdd, PVOID Address, ULONG Size);

/* User hooks: NTVDM.EXE calls them when a DOS program starts or stops,
 * and when the VDM blocks or resumes. */
typedef VOID (WINAPI *PFNVDD_UCREATE)(USHORT DosPDB);
typedef VOID (WINAPI *PFNVDD_UTERMINATE)(USHORT DosPDB);
typedef VOID (WINAPI *PFNVDD_UBLOCK)(VOID);
typedef VOID (WINAPI *PFNVDD_URESUME)(VOID);

/* The user hooks of a VDD, in the order of VDDInstallUserHook. */
typedef struct _VDD_USER_HANDLERS {
  HANDLE hvdd;
  PFNVDD_UCREATE ucr_handler;
  PFNVDD_UTERMINATE uterm_handler;
  PFNVDD_UBLOCK ublock_handler;
  PFNVDD_URESUME uresume_handler;
  struct _VDD_USER_HANDLERS *next;
} VDD_USER_HANDLERS, *PVDD_USER_HANDLERS;

BOOL WINAPI VDDInstallUserHook(HANDLE hVdd, PFNVDD_UCREATE Ucr_Handler,
                               PFNVDD_UTERMINATE Uterm_Handler,
                               PFNVDD_UBLOCK Ublock_handler,
                               PFNVDD_URESUME Uresume_handler);
BOOL WINAPI VDDDeInstallUserHook(HANDLE hVdd);

/* Stop the VDM; run 16-bit code until it executes VDDUnSimulate16. */
VOID WINAPI VDDTerminateVDM(VOID);
VOID WINAPI VDDSimulate16(VOID);

/* DOS file handles. */
SHORT WINAPI VDDAllocateDosHandle(ULONG pPDB, PVOID *ppSFT, PVOID *ppJFT);
VOID WINAPI VDDAssociateNtHandle(PVOID pSFT, HANDLE h32File, WORD wAccess);
BOOL WINAPI VDDReleaseDosHandle(ULONG pPDB, SHORT hFile);
HANDLE WINAPI VDDRetrieveNtHandle(ULONG pPDB, SHORT hFile, PVOID *ppSFT,
                                  PVOID *ppJFT);

/* The processor mode of an address that VdmMapFlat converts. */
typedef enum _VDM_MODE {
  VDM_V86,
  VDM_PM
} VDM_MODE;

/* Return a flat pointer to selector:offset (VDM_PM) or segment:offset
 * (VDM_V86). */
PVOID WINAPI VdmMapFlat(USHORT selector, ULONG offset, VDM_MODE mode);
/* On x86, the flat pointer is the memory itself: no work is necessary. */
#define VdmUnmapFlat(sel, off, buffer, mode) TRUE
#define VdmFlushCache(sel, off, count, mode) TRUE

/* The information that VdmParametersInfo gets or sets: the tick count,
 * and the counts of timer 0 of the virtual 8253. */
typedef enum _VDM_INFO_TYPE {
  VDM_GET_TICK_COUNT,
  VDM_GET_TIMER0_INITIAL_COUNT,
  VDM_GET_LAST_UPDATED_TIMER0_COUNT,
  VDM_LATCH_TIMER0_COUNT,
  VDM_SET_NEXT_TIMER0_COUNT
} VDM_INFO_TYPE;

/* The errors that VdmGetParametersInfoError returns. */
typedef enum _VDM_ERROR_TYPE {
  VDM_NO_ERROR,
  VDM_ERROR_INVALID_BUFFER_SIZE,
  VDM_ERROR_INVALID_FUNCTION
} VDM_ERROR_TYPE;

BOOL WINAPI VdmParametersInfo(VDM_INFO_TYPE infotype, PVOID pBuffer,
                              ULONG cbBufferSize);
VDM_ERROR_TYPE WINAPI VdmGetParametersInfoError(VOID);
VOID WINAPI VdmTraceEvent(USHORT Type, USHORT wData, ULONG lData);

/* The machine status word (CR0's low word) of the 16-bit processor, and
 * its protection enable bit. */
USHORT WINAPI getMSW(VOID);
#define MSW_PE 0x0001

#ifdef __cplusplus
}
#endif

#endif /* _NT_VDD_ */
