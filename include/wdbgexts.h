/*
 * <wdbgexts.h>: the interface between a debugger and a debugger extension
 * DLL (WinDbg, NTSD, CDB and KD), as the NT 4.0 SDK has it. The debugger
 * gives the extension a WINDBG_EXTENSION_APIS table of functions. An
 * extension command is a function that DECLARE_API declares.
 *
 * Define NOEXTAPI to leave out the dprintf, ReadMemory and other short
 * names, and the helper functions that use the global ExtensionApis.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh copies this
 * file into the sysroot. docs/completeness.md tells which headers the
 * Win32 SDKs have and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _WDBGEXTS_
#define _WDBGEXTS_

#include <windows.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef WDBGAPI
#define WDBGAPI __stdcall
#endif

/* The functions that the debugger supplies. */
typedef VOID (WDBGAPI *PWINDBG_OUTPUT_ROUTINE)(PCSTR lpFormat, ...);
typedef ULONG (WDBGAPI *PWINDBG_GET_EXPRESSION)(PCSTR lpExpression);
typedef VOID (WDBGAPI *PWINDBG_GET_SYMBOL)(PVOID offset, PUCHAR pchBuffer,
    PULONG pDisplacement);
typedef ULONG (WDBGAPI *PWINDBG_DISASM)(PULONG lpOffset, PCSTR lpBuffer,
    ULONG fShowEffectiveAddress);
typedef ULONG (WDBGAPI *PWINDBG_CHECK_CONTROL_C)(VOID);
typedef ULONG (WDBGAPI *PWINDBG_READ_PROCESS_MEMORY_ROUTINE)(ULONG offset,
    PVOID lpBuffer, ULONG cb, PULONG lpcbBytesRead);
typedef ULONG (WDBGAPI *PWINDBG_WRITE_PROCESS_MEMORY_ROUTINE)(ULONG offset,
    LPCVOID lpBuffer, ULONG cb, PULONG lpcbBytesWritten);
typedef ULONG (WDBGAPI *PWINDBG_GET_THREAD_CONTEXT_ROUTINE)(ULONG Processor,
    PCONTEXT lpContext, ULONG cbSizeOfContext);
typedef ULONG (WDBGAPI *PWINDBG_SET_THREAD_CONTEXT_ROUTINE)(ULONG Processor,
    PCONTEXT lpContext, ULONG cbSizeOfContext);
typedef ULONG (WDBGAPI *PWINDBG_IOCTL_ROUTINE)(USHORT IoctlType,
    PVOID lpvData, ULONG cbSize);
typedef ULONG (WDBGAPI *PWINDBG_OLDKD_READ_PHYSICAL_MEMORY)(
    LARGE_INTEGER address, PVOID buffer, ULONG count, PULONG bytesread);
typedef ULONG (WDBGAPI *PWINDBG_OLDKD_WRITE_PHYSICAL_MEMORY)(
    LARGE_INTEGER address, PVOID buffer, ULONG length, PULONG byteswritten);

/* One frame of a stack trace. */
typedef struct _tagEXTSTACKTRACE {
  ULONG FramePointer;
  ULONG ProgramCounter;
  ULONG ReturnAddress;
  ULONG Args[4];
} EXTSTACKTRACE, *PEXTSTACKTRACE;

typedef ULONG (*PWINDBG_STACKTRACE_ROUTINE)(ULONG FramePointer,
    ULONG StackPointer, ULONG ProgramCounter, PEXTSTACKTRACE StackFrames,
    ULONG Frames);

/* The table of debugger functions (extension API version 3 and later). */
typedef struct _WINDBG_EXTENSION_APIS {
  ULONG nSize;
  PWINDBG_OUTPUT_ROUTINE lpOutputRoutine;
  PWINDBG_GET_EXPRESSION lpGetExpressionRoutine;
  PWINDBG_GET_SYMBOL lpGetSymbolRoutine;
  PWINDBG_DISASM lpDisasmRoutine;
  PWINDBG_CHECK_CONTROL_C lpCheckControlCRoutine;
  PWINDBG_READ_PROCESS_MEMORY_ROUTINE lpReadProcessMemoryRoutine;
  PWINDBG_WRITE_PROCESS_MEMORY_ROUTINE lpWriteProcessMemoryRoutine;
  PWINDBG_GET_THREAD_CONTEXT_ROUTINE lpGetThreadContextRoutine;
  PWINDBG_SET_THREAD_CONTEXT_ROUTINE lpSetThreadContextRoutine;
  PWINDBG_IOCTL_ROUTINE lpIoctlRoutine;
  PWINDBG_STACKTRACE_ROUTINE lpStackTraceRoutine;
} WINDBG_EXTENSION_APIS, *PWINDBG_EXTENSION_APIS;

/* The table of debugger functions of the old user-mode interface. */
typedef struct _WINDBG_OLD_EXTENSION_APIS {
  ULONG nSize;
  PWINDBG_OUTPUT_ROUTINE lpOutputRoutine;
  PWINDBG_GET_EXPRESSION lpGetExpressionRoutine;
  PWINDBG_GET_SYMBOL lpGetSymbolRoutine;
  PWINDBG_DISASM lpDisasmRoutine;
  PWINDBG_CHECK_CONTROL_C lpCheckControlCRoutine;
} WINDBG_OLD_EXTENSION_APIS, *PWINDBG_OLD_EXTENSION_APIS;

/* The table of debugger functions of the old kernel debugger interface. */
typedef struct _WINDBG_OLDKD_EXTENSION_APIS {
  ULONG nSize;
  PWINDBG_OUTPUT_ROUTINE lpOutputRoutine;
  PWINDBG_GET_EXPRESSION lpGetExpressionRoutine;
  PWINDBG_GET_SYMBOL lpGetSymbolRoutine;
  PWINDBG_DISASM lpDisasmRoutine;
  PWINDBG_CHECK_CONTROL_C lpCheckControlCRoutine;
  PWINDBG_READ_PROCESS_MEMORY_ROUTINE lpReadVirtualMemRoutine;
  PWINDBG_WRITE_PROCESS_MEMORY_ROUTINE lpWriteVirtualMemRoutine;
  PWINDBG_OLDKD_READ_PHYSICAL_MEMORY lpReadPhysicalMemRoutine;
  PWINDBG_OLDKD_WRITE_PHYSICAL_MEMORY lpWritePhysicalMemRoutine;
} WINDBG_OLDKD_EXTENSION_APIS, *PWINDBG_OLDKD_EXTENSION_APIS;

/* The functions that the extension DLL supplies. */
typedef VOID (WDBGAPI *PWINDBG_OLD_EXTENSION_ROUTINE)(HANDLE hCurrentProcess,
    HANDLE hCurrentThread, ULONG dwCurrentPc,
    PWINDBG_EXTENSION_APIS lpExtensionApis, PCSTR lpArgumentString);
typedef VOID (WDBGAPI *PWINDBG_EXTENSION_ROUTINE)(HANDLE hCurrentProcess,
    HANDLE hCurrentThread, ULONG dwCurrentPc, ULONG dwProcessor,
    PCSTR lpArgumentString);
typedef VOID (WDBGAPI *PWINDBG_OLDKD_EXTENSION_ROUTINE)(ULONG dwCurrentPc,
    PWINDBG_OLDKD_EXTENSION_APIS lpExtensionApis, PCSTR lpArgumentString);
typedef VOID (WDBGAPI *PWINDBG_EXTENSION_DLL_INIT)(
    PWINDBG_EXTENSION_APIS lpExtensionApis, USHORT MajorVersion,
    USHORT MinorVersion);
typedef ULONG (WDBGAPI *PWINDBG_CHECK_VERSION)(VOID);

#define EXT_API_VERSION_NUMBER 4

/* The version of the extension interface that an extension DLL uses. */
typedef struct EXT_API_VERSION {
  USHORT MajorVersion;
  USHORT MinorVersion;
  USHORT Revision;
  USHORT Reserved;
} EXT_API_VERSION, *LPEXT_API_VERSION;

typedef LPEXT_API_VERSION (WDBGAPI *PWINDBG_EXTENSION_API_VERSION)(VOID);

/* The IoctlType values of lpIoctlRoutine. */
#define IG_KD_CONTEXT          1
#define IG_READ_CONTROL_SPACE  2
#define IG_WRITE_CONTROL_SPACE 3
#define IG_READ_IO_SPACE       4
#define IG_WRITE_IO_SPACE      5
#define IG_READ_PHYSICAL       6
#define IG_WRITE_PHYSICAL      7
#define IG_READ_IO_SPACE_EX    8
#define IG_WRITE_IO_SPACE_EX   9
#define IG_KSTACK_HELP         10
#define IG_SET_THREAD          11
#define IG_READ_MSR            12
#define IG_WRITE_MSR           13

/* IG_KD_CONTEXT: the processor of the kernel debugger. */
typedef struct _tagPROCESSORINFO {
  USHORT Processor;
  USHORT NumberProcessors;
} PROCESSORINFO, *PPROCESSORINFO;

/* IG_READ_CONTROL_SPACE and IG_WRITE_CONTROL_SPACE. */
typedef struct _tagREADCONTROLSPACE {
  USHORT Processor;
  ULONG Address;
  ULONG BufLen;
  UCHAR Buf[1];
} READCONTROLSPACE, *PREADCONTROLSPACE;

/* IG_READ_IO_SPACE and IG_WRITE_IO_SPACE. */
typedef struct _tagIOSPACE {
  ULONG Address;
  ULONG Length;                /* 1, 2 or 4 */
  ULONG Data;
} IOSPACE, *PIOSPACE;

/* IG_READ_IO_SPACE_EX and IG_WRITE_IO_SPACE_EX. */
typedef struct _tagIOSPACE_EX {
  ULONG Address;
  ULONG Length;                /* 1, 2 or 4 */
  ULONG Data;
  ULONG InterfaceType;
  ULONG BusNumber;
  ULONG AddressSpace;
} IOSPACE_EX, *PIOSPACE_EX;

/* IG_READ_PHYSICAL and IG_WRITE_PHYSICAL. */
typedef struct _tagPHYSICAL {
  LARGE_INTEGER Address;
  ULONG BufLen;
  UCHAR Buf[1];
} PHYSICAL, *PPHYSICAL;

/* IG_READ_MSR and IG_WRITE_MSR. */
typedef struct _tagREAD_WRITE_MSR {
  ULONG Msr;
  LONGLONG Value;
} READ_WRITE_MSR, *PREAD_WRITE_MSR;

#ifdef __cplusplus
#define CPPMOD extern "C"
#else
#define CPPMOD
#endif

/* Declares (or starts the definition of) an extension command. */
#define DECLARE_API(s) \
  CPPMOD VOID s(HANDLE hCurrentProcess, HANDLE hCurrentThread, \
                ULONG dwCurrentPc, ULONG dwProcessor, PCSTR args)

#ifndef NOEXTAPI

#define dprintf       (ExtensionApis.lpOutputRoutine)
#define GetExpression (ExtensionApis.lpGetExpressionRoutine)
#define GetSymbol     (ExtensionApis.lpGetSymbolRoutine)
#define Disassm       (ExtensionApis.lpDisasmRoutine)
#define CheckControlC (ExtensionApis.lpCheckControlCRoutine)
#define ReadMemory    (ExtensionApis.lpReadProcessMemoryRoutine)
#define WriteMemory   (ExtensionApis.lpWriteProcessMemoryRoutine)
#define GetContext    (ExtensionApis.lpGetThreadContextRoutine)
#define SetContext    (ExtensionApis.lpSetThreadContextRoutine)
#define Ioctl         (ExtensionApis.lpIoctlRoutine)
#define StackTrace    (ExtensionApis.lpStackTraceRoutine)

#define GetKdContext(ppi) Ioctl(IG_KD_CONTEXT, (PVOID)(ppi), sizeof(*(ppi)))

/* The table that the extension DLL keeps from its initialization
   function. The extension DLL must define it. */
extern WINDBG_EXTENSION_APIS ExtensionApis;

/* Reads the control space of a processor (kernel debugger). */
static __inline VOID ReadControlSpace(USHORT processor, ULONG address,
                                      PVOID buf, ULONG size)
{
  PREADCONTROLSPACE p = (PREADCONTROLSPACE)LocalAlloc(LPTR, sizeof(*p) + size);
  if (!p)
    return;
  p->Processor = processor;
  p->Address = address;
  p->BufLen = size;
  Ioctl(IG_READ_CONTROL_SPACE, (PVOID)p, sizeof(*p) + size);
  CopyMemory(buf, p->Buf, size);
  LocalFree(p);
}

/* Reads an I/O port. On input *size is the width (1, 2 or 4). */
static __inline VOID ReadIoSpace(ULONG address, PULONG data, PULONG size)
{
  IOSPACE io;
  io.Address = address;
  io.Length = *size;
  io.Data = 0;
  Ioctl(IG_READ_IO_SPACE, (PVOID)&io, sizeof(io));
  *data = io.Data;
  *size = io.Length;
}

/* Writes an I/O port. On input *size is the width (1, 2 or 4). */
static __inline VOID WriteIoSpace(ULONG address, ULONG data, PULONG size)
{
  IOSPACE io;
  io.Address = address;
  io.Length = *size;
  io.Data = data;
  Ioctl(IG_WRITE_IO_SPACE, (PVOID)&io, sizeof(io));
  *size = io.Length;
}

/* Reads an I/O port on a given bus. */
static __inline VOID ReadIoSpaceEx(ULONG address, PULONG data, PULONG size,
    ULONG interfacetype, ULONG busnumber, ULONG addressspace)
{
  IOSPACE_EX io;
  io.Address = address;
  io.Length = *size;
  io.Data = 0;
  io.InterfaceType = interfacetype;
  io.BusNumber = busnumber;
  io.AddressSpace = addressspace;
  Ioctl(IG_READ_IO_SPACE_EX, (PVOID)&io, sizeof(io));
  *data = io.Data;
  *size = io.Length;
}

/* Writes an I/O port on a given bus. */
static __inline VOID WriteIoSpaceEx(ULONG address, ULONG data, PULONG size,
    ULONG interfacetype, ULONG busnumber, ULONG addressspace)
{
  IOSPACE_EX io;
  io.Address = address;
  io.Length = *size;
  io.Data = data;
  io.InterfaceType = interfacetype;
  io.BusNumber = busnumber;
  io.AddressSpace = addressspace;
  Ioctl(IG_WRITE_IO_SPACE_EX, (PVOID)&io, sizeof(io));
  *size = io.Length;
}

/* Reads physical memory. *sizer gets the number of bytes read. */
static __inline VOID ReadPhysical(LARGE_INTEGER address, PVOID buf,
                                  ULONG size, PULONG sizer)
{
  PPHYSICAL p = (PPHYSICAL)LocalAlloc(LPTR, sizeof(*p) + size);
  *sizer = 0;
  if (!p)
    return;
  p->Address = address;
  p->BufLen = size;
  Ioctl(IG_READ_PHYSICAL, (PVOID)p, sizeof(*p) + size);
  *sizer = p->BufLen;
  CopyMemory(buf, p->Buf, *sizer);
  LocalFree(p);
}

/* Writes physical memory. *sizew gets the number of bytes written. */
static __inline VOID WritePhysical(LARGE_INTEGER address, PVOID buf,
                                   ULONG size, PULONG sizew)
{
  PPHYSICAL p = (PPHYSICAL)LocalAlloc(LPTR, sizeof(*p) + size);
  *sizew = 0;
  if (!p)
    return;
  p->Address = address;
  p->BufLen = size;
  CopyMemory(p->Buf, buf, size);
  Ioctl(IG_WRITE_PHYSICAL, (PVOID)p, sizeof(*p) + size);
  *sizew = p->BufLen;
  LocalFree(p);
}

/* Selects the thread for the next operations (kernel debugger). */
static __inline VOID SetThreadForOperation(PULONG Thread)
{
  Ioctl(IG_SET_THREAD, (PVOID)Thread, sizeof(ULONG));
}

/* Reads a model-specific register. */
static __inline VOID ReadMsr(ULONG MsrReg, ULONGLONG *MsrValue)
{
  READ_WRITE_MSR msr;
  msr.Msr = MsrReg;
  msr.Value = 0;
  Ioctl(IG_READ_MSR, (PVOID)&msr, sizeof(msr));
  *MsrValue = (ULONGLONG)msr.Value;
}

/* Writes a model-specific register. */
static __inline VOID WriteMsr(ULONG MsrReg, ULONGLONG MsrValue)
{
  READ_WRITE_MSR msr;
  msr.Msr = MsrReg;
  msr.Value = (LONGLONG)MsrValue;
  Ioctl(IG_WRITE_MSR, (PVOID)&msr, sizeof(msr));
}

#endif /* NOEXTAPI */

#ifdef __cplusplus
}
#endif

#endif
