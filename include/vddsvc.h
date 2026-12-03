/*
 * <vddsvc.h>: the services of NTVDM.EXE that a virtual device driver (VDD)
 * uses to read and change the registers of the 16-bit processor, to get
 * pointers into the memory of the VDM, and to send hardware interrupts.
 * Link a VDD with ntvdm (libntvdm.a).
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _VDDSVC_
#define _VDDSVC_

#include <nt_vdd.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The 32-bit registers. */
ULONG WINAPI getEAX(VOID);
ULONG WINAPI getEBX(VOID);
ULONG WINAPI getECX(VOID);
ULONG WINAPI getEDX(VOID);
ULONG WINAPI getESP(VOID);
ULONG WINAPI getEBP(VOID);
ULONG WINAPI getESI(VOID);
ULONG WINAPI getEDI(VOID);
ULONG WINAPI getEIP(VOID);
ULONG WINAPI getEFLAGS(VOID);
VOID WINAPI setEAX(ULONG v);
VOID WINAPI setEBX(ULONG v);
VOID WINAPI setECX(ULONG v);
VOID WINAPI setEDX(ULONG v);
VOID WINAPI setESP(ULONG v);
VOID WINAPI setEBP(ULONG v);
VOID WINAPI setESI(ULONG v);
VOID WINAPI setEDI(ULONG v);
VOID WINAPI setEIP(ULONG v);
VOID WINAPI setEFLAGS(ULONG v);

/* The 16-bit registers and the segment registers. */
USHORT WINAPI getAX(VOID);
USHORT WINAPI getBX(VOID);
USHORT WINAPI getCX(VOID);
USHORT WINAPI getDX(VOID);
USHORT WINAPI getSP(VOID);
USHORT WINAPI getBP(VOID);
USHORT WINAPI getSI(VOID);
USHORT WINAPI getDI(VOID);
USHORT WINAPI getIP(VOID);
USHORT WINAPI getCS(VOID);
USHORT WINAPI getSS(VOID);
USHORT WINAPI getDS(VOID);
USHORT WINAPI getES(VOID);
USHORT WINAPI getFS(VOID);
USHORT WINAPI getGS(VOID);
VOID WINAPI setAX(USHORT v);
VOID WINAPI setBX(USHORT v);
VOID WINAPI setCX(USHORT v);
VOID WINAPI setDX(USHORT v);
VOID WINAPI setSP(USHORT v);
VOID WINAPI setBP(USHORT v);
VOID WINAPI setSI(USHORT v);
VOID WINAPI setDI(USHORT v);
VOID WINAPI setIP(USHORT v);
VOID WINAPI setCS(USHORT v);
VOID WINAPI setSS(USHORT v);
VOID WINAPI setDS(USHORT v);
VOID WINAPI setES(USHORT v);
VOID WINAPI setFS(USHORT v);
VOID WINAPI setGS(USHORT v);

/* The 8-bit registers. */
UCHAR WINAPI getAH(VOID);
UCHAR WINAPI getAL(VOID);
UCHAR WINAPI getBH(VOID);
UCHAR WINAPI getBL(VOID);
UCHAR WINAPI getCH(VOID);
UCHAR WINAPI getCL(VOID);
UCHAR WINAPI getDH(VOID);
UCHAR WINAPI getDL(VOID);
VOID WINAPI setAH(UCHAR v);
VOID WINAPI setAL(UCHAR v);
VOID WINAPI setBH(UCHAR v);
VOID WINAPI setBL(UCHAR v);
VOID WINAPI setCH(UCHAR v);
VOID WINAPI setCL(UCHAR v);
VOID WINAPI setDH(UCHAR v);
VOID WINAPI setDL(UCHAR v);

/* The flags: 0 or 1. */
ULONG WINAPI getAF(VOID);
ULONG WINAPI getCF(VOID);
ULONG WINAPI getDF(VOID);
ULONG WINAPI getIF(VOID);
ULONG WINAPI getOF(VOID);
ULONG WINAPI getPF(VOID);
ULONG WINAPI getSF(VOID);
ULONG WINAPI getZF(VOID);
VOID WINAPI setAF(ULONG v);
VOID WINAPI setCF(ULONG v);
VOID WINAPI setDF(ULONG v);
VOID WINAPI setIF(ULONG v);
VOID WINAPI setOF(ULONG v);
VOID WINAPI setPF(ULONG v);
VOID WINAPI setSF(ULONG v);
VOID WINAPI setZF(ULONG v);

/* The machine status word. getMSW is in <nt_vdd.h>. */
VOID WINAPI setMSW(USHORT v);
/* Return a flat pointer to Size bytes at Address: a segment:offset pair
 * (ProtectedMode FALSE) or a selector:offset pair (ProtectedMode TRUE),
 * with the segment or selector in the high word. */
PBYTE WINAPI MGetVdmPointer(ULONG Address, ULONG Size, BOOL ProtectedMode);
#define GetVDMPointer(Address, Size, Mode) MGetVdmPointer(Address, Size, Mode)
/* On x86, the pointer is the memory itself: no work is necessary. */
#define FreeVDMPointer(Address, Size, Buffer, Mode) TRUE
#define FlushVDMPointer(Address, Size, Buffer, Mode) TRUE

/* Send count hardware interrupts on IRQ line of the master (ms 0) or
 * slave (ms 1) interrupt controller. */
#define ICA_MASTER 0
#define ICA_SLAVE  1
VOID WINAPI call_ica_hw_interrupt(INT ms, BYTE line, INT count);
#define VDDSimulateInterrupt(ms, line, count) \
  call_ica_hw_interrupt((ms), (line), (count))

#ifdef __cplusplus
}
#endif

#endif /* _VDDSVC_ */
