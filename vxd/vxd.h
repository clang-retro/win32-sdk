/* vxd.h: virtual device drivers (VxDs) for Windows 3.1 (386 enhanced
   mode), 95, 98 and ME with clang, from clang-retro/win32-sdk.

   SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
   Copyright (C) clang-retro contributors.

   A VxD is a 32-bit flat ring-0 module in the LE format that the Virtual
   Machine Manager (VMM) loads. It exports one thing, its Device
   Descriptor Block (DDB), which names it and points at its control
   procedure, which the VMM calls with a system control message in EAX
   and its parameters in the other registers.

     #include <vxd.h>
     VXD_DEVICE(HELLO, UNDEFINED_DEVICE_ID, UNDEFINED_INIT_ORDER, 1, 0)
     int vxd_control(DWORD msg, struct vxd_regs *r) { ... return 0; }

   VXD_DEVICE defines HELLO_DDB and HELLO_Control, which saves the
   registers in a struct vxd_regs, calls vxd_control and loads them back:
   a control function changes r->eax and the others to return values. It
   returns 0 for success (the carry flag clear) and anything else for
   failure (carry set). Build with --config=win95-vxd.cfg -c and link with
   vxd-link.py (see the README, "VxDs").

   VMM and VxD services are called with "int 20h" followed by a dword
   that holds the device ID and the service number; the VMM patches each
   such call into a direct one the first time it runs. vxdsvc.h, which
   this includes, numbers the services of Windows 3.1 to ME; VxDCall
   calls the register ones, libvxd.a has the C ones (_HeapAllocate and
   the like), and VMMCALL_* below wrap a few. The numbers and names come
   from tools/vxd-services.txt (see docs/vxd-sources.md); no file of
   Microsoft's DDKs is used.

   With the configs import-ms-sdk.py makes from Microsoft's VxD DDKs
   (ms-w95-vxd.cfg and the like, which define VXD_MS_DDK), this includes
   the DDK's basedef.h and vmm.h and leaves to them what they define: it
   adds VXD_DEVICE, VXD_CALLBACK, VXD_CALL and the VXD_*_CODE and _DATA
   kinds. */
#ifndef CLANG_RETRO_VXD_H
#define CLANG_RETRO_VXD_H

#if defined(VXD_MS_DDK) && !defined(_VMM_)
#include <basedef.h>
#include <vmm.h>
#endif

#ifndef __i386__
#error "VxDs are 32-bit x86 code: use --config=win95-vxd.cfg"
#endif

#if !defined(_WINDEF_) && !defined(_VMM_)
typedef unsigned long DWORD;
typedef unsigned short WORD;
typedef unsigned char BYTE;
#endif

/* The VMM and the version numbers of the DDB and of Get_VMM_Version. */
#ifndef _VMM_
#define VMM_DEVICE_ID 0x0001
#define UNDEFINED_DEVICE_ID 0x0000
#define UNDEFINED_INIT_ORDER 0x80000000UL
#endif
#define VXD_DDK_VERSION_31 0x030A /* Windows 3.1 */
#define VXD_DDK_VERSION_40 0x0400 /* Windows 95, 98, ME */
#ifndef VXD_DDK_VERSION
#define VXD_DDK_VERSION VXD_DDK_VERSION_40
#endif

#ifndef _VMM_
/* System control messages (EAX in the control procedure). */
#define SYS_CRITICAL_INIT 0x0000
#define DEVICE_INIT 0x0001
#define INIT_COMPLETE 0x0002
#define SYS_VM_INIT 0x0003
#define SYS_VM_TERMINATE 0x0004
#define SYSTEM_EXIT 0x0005
#define SYS_CRITICAL_EXIT 0x0006
#define CREATE_VM 0x0007
#define VM_CRITICAL_INIT 0x0008
#define VM_INIT 0x0009
#define VM_TERMINATE 0x000A
#define VM_NOT_EXECUTEABLE 0x000B
#define DESTROY_VM 0x000C
#define VM_SUSPEND 0x000D
#define VM_RESUME 0x000E
#define SET_DEVICE_FOCUS 0x000F
#define BEGIN_MESSAGE_MODE 0x0010
#define END_MESSAGE_MODE 0x0011
#define REBOOT_PROCESSOR 0x0012
#define QUERY_DESTROY 0x0013
#define DEBUG_QUERY 0x0014
#define BEGIN_PM_APP 0x0015
#define END_PM_APP 0x0016
#define DEVICE_REBOOT_NOTIFY 0x0017
#define CRIT_REBOOT_NOTIFY 0x0018
#define CLOSE_VM_NOTIFY 0x0019
#define POWER_EVENT 0x001A
/* Windows 95 and later. */
#define SYS_DYNAMIC_DEVICE_INIT 0x001B
#define SYS_DYNAMIC_DEVICE_EXIT 0x001C
#define W32_DEVICEIOCONTROL 0x0023
#endif

/* The Device Descriptor Block. The fields after DDB_Service_Table_Size
   are Windows 95's; Windows 3.1 does not read them. */
struct vxd_ddb {
  DWORD DDB_Next;
  WORD DDB_SDK_Version;
  WORD DDB_Req_Device_Number;
  BYTE DDB_Dev_Major_Version;
  BYTE DDB_Dev_Minor_Version;
  WORD DDB_Flags;
  char DDB_Name[8];
  DWORD DDB_Init_Order;
  DWORD DDB_Control_Proc;
  DWORD DDB_V86_API_Proc;
  DWORD DDB_PM_API_Proc;
  DWORD DDB_V86_API_CSIP;
  DWORD DDB_PM_API_CSIP;
  DWORD DDB_Reference_Data;
  DWORD DDB_Service_Table_Ptr;
  DWORD DDB_Service_Table_Size;
  DWORD DDB_Win32_Service_Table;
  DWORD DDB_Prev;
  DWORD DDB_Size;
  DWORD DDB_Reserved1;
  DWORD DDB_Reserved2;
  DWORD DDB_Reserved3;
};

/* The registers the VMM passed to the control procedure. */
struct vxd_regs {
  DWORD eax, ebx, ecx, edx, esi, edi, ebp;
};

/* The registers of a virtual machine's program as the VMM saved them
   (EBP points at them in V86 and PM API procedures, and in most
   callbacks): changing them changes what the program gets back. In V86
   mode the segment registers are real-mode segments. */
struct vxd_client_regs {
  DWORD edi, esi, ebp, reserved0, ebx, edx, ecx, eax;
  DWORD error, eip;
  WORD cs, pad1;
  DWORD eflags, esp;
  WORD ss, pad2, es, pad3, ds, pad4, fs, pad5, gs, pad6;
};
#define VXD_CLIENT_CARRY 0x0001

#ifndef _VMM_
/* What W32_DEVICEIOCONTROL passes in ESI: a Win32 program's
   DeviceIoControl call. Its buffers are the program's, at their linear
   addresses, valid while the call lasts. dwIoControlCode is DIOC_OPEN
   when the program opens the VxD with CreateFile("\\\\.\\NAME.VXD") and
   DIOC_CLOSEHANDLE when it closes it; return 0 in EAX to allow them. */
struct DIOCParams {
  DWORD Internal1;
  DWORD VMHandle;
  DWORD Internal2;
  DWORD dwIoControlCode;
  DWORD lpvInBuffer;
  DWORD cbInBuffer;
  DWORD lpvOutBuffer;
  DWORD cbOutBuffer;
  DWORD lpcbBytesReturned;
  DWORD lpoOverlapped;
  DWORD hDevice;
  DWORD tagProcess;
};
#define DIOC_OPEN 0
#define DIOC_GETVERSION 0
#define DIOC_CLOSEHANDLE ((DWORD)-1)
#endif

#define VXD_STR_(x) #x
#define VXD_STR(x) VXD_STR_(x)

/* Define the DDB and the control procedure of a VxD named NAME (at most
   8 characters, the name Windows knows it by). The control procedure
   calls int vxd_control(DWORD msg, struct vxd_regs *r). */
#define VXD_DEVICE(NAME, ID, ORDER, MAJOR, MINOR)                            \
  VXD_DEVICE_EX(NAME, ID, ORDER, MAJOR, MINOR, 0, 0, 0)

/* VXD_DEVICE with the ways in that other code has besides the control
   procedure, each 0 if the VxD has none:
     V86, PM  the procedures (VXD_CALLBACKs) that DOS programs and
              protected-mode ones (Windows 3.x programs, DPMI clients)
              call at the address int 2Fh AX=1684h BX=ID gives them;
              EBX is the VM, EBP its client registers (struct
              vxd_client_regs), which the procedure changes to return
              values. They need a device ID of the VxD's own, not
              UNDEFINED_DEVICE_ID.
     SERVICES the VxD's services, which other VxDs call with int 20h and
              ID << 16 | number (VXD_SERVICES below).
   Win32 services are registered when the VxD starts instead
   (VXD_WIN32_SERVICES below). */
#define VXD_DEVICE_EX(NAME, ID, ORDER, MAJOR, MINOR, V86, PM, SERVICES)      \
  void NAME##_Control(void);                                                 \
  int vxd_control(DWORD msg, struct vxd_regs *r);                            \
  struct vxd_ddb NAME##_DDB = {                                              \
      0, VXD_DDK_VERSION, (ID), (MAJOR), (MINOR), 0,                         \
      {VXD_PAD8_(#NAME)}, (ORDER), (DWORD)NAME##_Control,                    \
      (DWORD)(V86), (DWORD)(PM), 0, 0, 0, (DWORD)(SERVICES),                 \
      VXD_COUNT_(SERVICES), 0,                                               \
      0x50726576UL /* "Prev" */, sizeof(struct vxd_ddb),                     \
      0x52737631UL, 0x52737632UL, 0x52737633UL /* "Rsv1" ... */};           \
  __asm__(".text\n.globl _" VXD_STR(NAME) "_Control\n"                     \
          "_" VXD_STR(NAME) "_Control:\n"                                    \
          "  pushl %ebp\n  pushl %edi\n  pushl %esi\n  pushl %edx\n"        \
          "  pushl %ecx\n  pushl %ebx\n  pushl %eax\n"                      \
          "  movl %esp, %ecx\n  cld\n"                                       \
          "  pushl %ecx\n  pushl %eax\n  call _vxd_control\n"               \
          "  addl $8, %esp\n  testl %eax, %eax\n"                           \
          "  popl %eax\n  popl %ebx\n  popl %ecx\n  popl %edx\n"            \
          "  popl %esi\n  popl %edi\n  popl %ebp\n"                         \
          "  jnz 1f\n  clc\n  ret\n1:\n  stc\n  ret\n")

/* The number of entries in a service table, 0 for none. */
#define VXD_COUNT_(T)                                                        \
  _Generic((T), int: 0, default: sizeof(T) / sizeof(DWORD))

/* A VxD's service table: VXD_SERVICES(MYVXD, MYVXD_Get_Version,
   MYVXD_Read, ...) defines MYVXD_Services, for VXD_DEVICE_EX. The
   services are numbered from 0 in that order, and by custom service 0
   returns the VxD's version in EAX with the carry flag clear. A service
   that takes and returns registers is a VXD_CALLBACK; one called like a
   C function (by custom its name starts with an underscore) is a C
   function, cdecl, that returns its value in EAX. The table is locked,
   and so must the services be that other VxDs may call at interrupt
   time. */
#define VXD_SERVICES(NAME, ...)                                              \
  const void *const NAME##_Services[] = {__VA_ARGS__}

/* A VxD's Win32 services (Windows 95 and later):
   VXD_WIN32_SERVICES(MYVXD, VXD_WIN32(Name, 2), ...) defines
   MYVXD_Win32_Services, each service and how many dword parameters it
   takes, and VXD_REGISTER_WIN32_SERVICES(MYVXD), called when the VxD
   starts (Device_Init, or Sys_Dynamic_Device_Init for a dynamic VxD),
   hands them to the VMM. They are numbered from 0, and a Win32 program
   calls service N with KERNEL32's VxDCall (its export 1, VxDCall0, and
   the ones after it: VxDCall2 is export 3) and ID << 16 | N; the VxD
   needs a device ID of its own.
   VWIN32 calls a service stdcall with two dwords before the program's
   parameters, as the DDK's Declare_Win32_Service has it: the caller's
   registers (EBP, a struct vxd_client_regs, whose eax is what VxDCall
   returns) and the VM (EBX), which Windows 98 was seen to pass.
   VXD_WIN32_SERVICE(Name, Fn, N) makes the procedure Name for the table
   from a C function
     DWORD Fn(struct vxd_client_regs *c, DWORD vm, DWORD a1, ... aN)
   whose return value VxDCall returns. */
#define VXD_WIN32_SERVICE(NAME, FN, N)                                       \
  void NAME(void);                                                           \
  __asm__(".text\n.globl _" VXD_STR(NAME) "\n"                               \
          "_" VXD_STR(NAME) ":\n"                                            \
          "  pushl %ebx\n  movl 8(%esp), %ebx\n"                             \
          "  .rept " VXD_STR(N) " + 2\n"                                     \
          "  pushl 8 + 4 * (" VXD_STR(N) " + 1)(%esp)\n"                     \
          "  .endr\n  cld\n  call _" VXD_STR(FN) "\n"                        \
          "  addl $4 * (" VXD_STR(N) " + 2), %esp\n"                         \
          "  movl %eax, 28(%ebx)\n  popl %ebx\n"                             \
          "  ret $4 * (" VXD_STR(N) " + 2)\n")
struct vxd_win32_service {
  const void *fn;
  DWORD nparams;
};
#define VXD_WIN32(FN, NPARAMS) {(const void *)(FN), (NPARAMS)}
#define VXD_WIN32_SERVICES(NAME, ...)                                        \
  const struct vxd_win32_service NAME##_Win32_Services[] = {                 \
      {(const void *)(sizeof((struct vxd_win32_service[]){__VA_ARGS__}) /     \
                      sizeof(struct vxd_win32_service)),                     \
       0},                                                                   \
      __VA_ARGS__}
#define VXD_REGISTER_WIN32_SERVICES(NAME)                                    \
  _Register_Win32_Services(&NAME##_DDB, NAME##_Win32_Services)
#ifndef _VMM_
DWORD _Register_Win32_Services(void *ddb, const void *table);
#endif

/* The name, padded with spaces to 8 characters. */
#define VXD_PAD8_(s)                                                         \
  (sizeof(s) > 1 ? s[0] : ' '), (sizeof(s) > 2 ? s[1] : ' '),                \
      (sizeof(s) > 3 ? s[2] : ' '), (sizeof(s) > 4 ? s[3] : ' '),            \
      (sizeof(s) > 5 ? s[4] : ' '), (sizeof(s) > 6 ? s[5] : ' '),            \
      (sizeof(s) > 7 ? s[6] : ' '), (sizeof(s) > 8 ? s[7] : ' ')

/* A service of a VxD: its device ID and number, as the dword after int
   20h. VXD_INT20 is the call, for inline assembly. */
#define VXD_SERVICE(DEV, NUM) (((DWORD)(DEV) << 16) | (NUM))
#define VXD_INT20(SERVICE) "int $0x20\n.long " VXD_STR(SERVICE) "\n"

/* The services of the VMM and of the VxDs of Windows: VXDSVC_<name> is
   the dword after int 20h, defined when VXD_WINVER (3.10 = 0x030A, 4.00
   = 0x0400 for 95, 4.03 for 95 OSR2, 4.10 = 0x040A for 98, 4.90 =
   0x045A for ME) is at least the version of Windows that has it. Each
   service that is called like a C function (its name starts with an
   underscore, as _HeapAllocate) has a stub in libvxd.a. Services new
   since the 95 DDK are given as 4.90 unless their table names 98 (no 98
   DDK was used). */
#ifndef VXD_WINVER
#define VXD_WINVER VXD_DDK_VERSION
#endif
#include <vxdsvc.h>

/* Call a register service: VxDCall(Get_Cur_VM_Handle, &r) loads EAX,
   EBX, ECX, EDX, ESI, EDI and EBP from the struct vxd_regs, calls the
   service and stores them back. It is 1 if the service set the carry
   flag (most of them do on failure), 0 if not. With a Microsoft DDK,
   whose vmm.h has its own VxDCall, it is VXD_CALL. */
#define VXD_CALL(NAME, R) vxd_call_((R), VXDSVC_##NAME)
#ifndef _VMM_
#define VxDCall VXD_CALL
#define VMMCall VXD_CALL
#endif
#define vxd_call_(R, SERVICE)                                                \
  __extension__({                                                            \
    struct vxd_regs *vxd_r_ = (R);                                           \
    int vxd_c_;                                                              \
    __asm__ __volatile__(                                                    \
        "pushl %%ebp\n\tpushl %%ebx\n\tpushl %%esi\n\tpushl %%edi\n\t"       \
        "pushl %%eax\n\t"                                                    \
        "movl 4(%%eax), %%ebx\n\tmovl 8(%%eax), %%ecx\n\t"                   \
        "movl 12(%%eax), %%edx\n\tmovl 16(%%eax), %%esi\n\t"                 \
        "movl 20(%%eax), %%edi\n\tmovl 24(%%eax), %%ebp\n\t"                 \
        "movl (%%eax), %%eax\n\t"                                            \
        "int $0x20\n\t.long %c[svc]\n\t"                                     \
        "xchgl %%eax, (%%esp)\n\t"                                           \
        "movl %%ebx, 4(%%eax)\n\tmovl %%ecx, 8(%%eax)\n\t"                   \
        "movl %%edx, 12(%%eax)\n\tmovl %%esi, 16(%%eax)\n\t"                 \
        "movl %%edi, 20(%%eax)\n\tmovl %%ebp, 24(%%eax)\n\t"                 \
        "popl (%%eax)\n\t"                                                   \
        "popl %%edi\n\tpopl %%esi\n\tpopl %%ebx\n\tpopl %%ebp"               \
        : "+a"(vxd_r_), "=@ccc"(vxd_c_)                                      \
        : [svc] "i"(SERVICE)                                                 \
        : "ecx", "edx", "memory");                                           \
    vxd_c_;                                                                  \
  })

/* Call another VxD's services: VXD_CALL_ID(&r, VXD_SERVICE(ID, N)) a
   register one, like VxDCall; VXD_C_SERVICE(Name, ID, N) defines Name, a
   stub that jumps to a service called like a C function, so that Name
   can be declared and called as one (DWORD Name(DWORD a, DWORD b)). */
#define VXD_CALL_ID(R, SERVICE) vxd_call_((R), (SERVICE))
#define VXD_C_SERVICE(NAME, ID, N)                                           \
  __asm__(".text\n.globl _" VXD_STR(NAME) "\n_" VXD_STR(NAME) ":\n"         \
          "  int $0x20\n  .long " VXD_STR(((ID) << 16) | (N) | 0x8000) "\n")

/* A service of Windows that takes its arguments on the stack like a C
   function, though its name has no underscore (IOS_Register,
   IOS_Requestor_Service and the like, which <vxdsvc.h> lists as register
   ones): VXD_STACK_SERVICE(Fn, IOS_Register) defines Fn, a stub that jumps
   to it, to declare and call as a cdecl function (DWORD Fn(DRP *drp)),
   which leaves EBX, ESI, EDI and EBP as they were. */
#define VXD_STACK_SERVICE(FN, NAME)                                          \
  __asm__(".text\n.globl _" VXD_STR(FN) "\n_" VXD_STR(FN) ":\n"             \
          "  int $0x20\n  .long " VXD_STR(VXDSVC_##NAME | 0x8000) "\n")

/* A procedure the VMM or a VxD calls with registers (a time-out, an
   event, an I/O trap, a hardware interrupt): VXD_CALLBACK(NAME, FN)
   defines NAME, which saves the registers in a struct vxd_regs, calls
   int FN(struct vxd_regs *r) and loads them back, with the carry flag
   set if FN returned nonzero. Pass NAME's address to the service, as
   (DWORD)NAME. NAME is locked code. */
#define VXD_CALLBACK(NAME, FN)                                               \
  void NAME(void);                                                           \
  int FN(struct vxd_regs *r);                                                \
  __asm__(".text\n.globl _" VXD_STR(NAME) "\n"                               \
          "_" VXD_STR(NAME) ":\n"                                            \
          "  pushl %ebp\n  pushl %edi\n  pushl %esi\n  pushl %edx\n"        \
          "  pushl %ecx\n  pushl %ebx\n  pushl %eax\n"                      \
          "  movl %esp, %ecx\n  cld\n"                                       \
          "  pushl %ecx\n  call _" VXD_STR(FN) "\n"                          \
          "  addl $4, %esp\n  testl %eax, %eax\n"                           \
          "  popl %eax\n  popl %ebx\n  popl %ecx\n  popl %edx\n"            \
          "  popl %esi\n  popl %edi\n  popl %ebp\n"                         \
          "  jnz 1f\n  clc\n  ret\n1:\n  stc\n  ret\n")

/* Hooking another VxD's service (or the VMM's): vxd_hook_service(
   VXDSVC_Name, Hook, &prev) makes the VMM call Hook instead of the
   service, from every caller, and stores in PREV the procedure it
   replaced; vxd_unhook_service(VXDSVC_Name, Hook) undoes it (Windows 95
   and later), as a dynamic VxD must before it unloads. Each returns 0 if
   it worked. A hook is made with one of these, which give it the prologue
   Windows 95's VMM looks for to chain hooks (jmp short over a jmp
   [PREV]):

   VXD_HOOK_C(Hook, Fn, PREV) for a service called like a C function
   (_HeapAllocate): Fn is a C function with the service's parameters that
   calls the previous one, ((DWORD (*)(DWORD, DWORD))PREV)(a, b).

   VXD_HOOK_REG(Hook, Fn, PREV) for a register service: Fn is
   int Fn(struct vxd_regs *r), which sees the caller's registers and
   returns VXD_HOOK_PASS to go on to the previous procedure with them (as
   Fn changed them), or VXD_HOOK_DONE or VXD_HOOK_FAIL to return to the
   caller with them, the carry flag clear or set.

   PREV is a DWORD variable, and the hook must be in locked code (it is,
   in .text). vxd/hook.c hooks one of each. */
#define VXD_HOOK_PASS 0
#define VXD_HOOK_DONE 1
#define VXD_HOOK_FAIL 2
#define VXD_HOOK_PROLOGUE_(NAME, PREV)                                        \
  ".text\n.p2align 2\n  jmp 1f\n  jmp *_" VXD_STR(PREV) "\n.globl _"       \
  VXD_STR(NAME) "\n_" VXD_STR(NAME) ":\n1:\n"
#define VXD_HOOK_C(NAME, FN, PREV)                                           \
  void NAME(void);                                                           \
  __asm__(VXD_HOOK_PROLOGUE_(NAME, PREV) "  jmp _" VXD_STR(FN) "\n")
#define VXD_HOOK_REG(NAME, FN, PREV)                                         \
  void NAME(void);                                                           \
  int FN(struct vxd_regs *r);                                                \
  __asm__(VXD_HOOK_PROLOGUE_(NAME, PREV)                                      \
          "  pushl %ebp\n  pushl %edi\n  pushl %esi\n  pushl %edx\n"        \
          "  pushl %ecx\n  pushl %ebx\n  pushl %eax\n"                      \
          "  movl %esp, %ecx\n  cld\n"                                       \
          "  pushl %ecx\n  call _" VXD_STR(FN) "\n"                          \
          "  addl $4, %esp\n  cmpl $1, %eax\n"                              \
          "  popl %eax\n  popl %ebx\n  popl %ecx\n  popl %edx\n"            \
          "  popl %esi\n  popl %edi\n  popl %ebp\n"                         \
          "  jb 2f\n  je 3f\n  stc\n  ret\n3:\n  clc\n  ret\n"             \
          "2:\n  jmp *_" VXD_STR(PREV) "\n")

/* Where code and data go. A VxD's code and data are locked (always in
   memory) unless marked: init code and data are thrown away once the
   VxD has initialized (after Init_Complete for a static VxD, after
   Sys_Dynamic_Device_Init for a dynamic one), and pageable ones can be
   paged out, so a hardware interrupt or anything that runs with
   interrupts off must not touch them. The DDB, the control procedure and
   the callbacks are locked. Strings and other constants are locked. The
   compiler keeps init and pageable functions out of line, but may fold
   a variable it sees is never written into the code that reads it.
     VXD_INIT_CODE int setup(void) { ... }
     VXD_PAGEABLE_DATA char buffer[4096]; */
#define VXD_LOCKED_CODE
#define VXD_LOCKED_DATA
#define VXD_INIT_CODE __attribute__((section("_ITEXT"), noinline))
#define VXD_INIT_DATA __attribute__((section("_IDATA")))
#define VXD_PAGEABLE_CODE __attribute__((section("_PTEXT"), noinline))
#define VXD_PAGEABLE_DATA __attribute__((section("_PDATA")))

/* Get_VMM_Version: AH.AL is the VMM's version (3.10 on Windows 3.1, 4.00
   on 95, 4.10 on 98, 4.90 on ME). */
static __inline__ WORD VMMCALL_Get_VMM_Version(void) {
  DWORD a, c;
  __asm__ __volatile__(VXD_INT20(0x00010000) : "=a"(a), "=c"(c)::"memory");
  return (WORD)a;
}

/* Get_Cur_VM_Handle and Get_Sys_VM_Handle: the current virtual machine,
   and the system one, where Windows programs run (EBX). */
static __inline__ DWORD VMMCALL_Get_Cur_VM_Handle(void) {
  DWORD vm;
  __asm__ __volatile__(VXD_INT20(0x00010001) : "=b"(vm)::"memory");
  return vm;
}
static __inline__ DWORD VMMCALL_Get_Sys_VM_Handle(void) {
  DWORD vm;
  __asm__ __volatile__(VXD_INT20(0x00010003) : "=b"(vm)::"memory");
  return vm;
}

/* Nested execution: run a real-mode interrupt (the BIOS, DOS, a TSR) in
   the current VM, in V86 mode, as if its program had called it.
   vxd_exec_int(N, &io) saves the VM's client registers
   (Save_Client_State), starts nested execution (Begin_Nest_V86_Exec),
   loads IO's registers, runs INT N (Exec_Int), stores what it returned in
   IO, ends it (End_Nest_Exec) and puts the client registers back
   (Restore_Client_State). The segment registers are real-mode segments,
   so a buffer must be in the first megabyte of the VM (V86 memory). Call
   it where the VMM allows nested execution: a control message such as
   W32_DEVICEIOCONTROL or Init_Complete, or a V86 or PM API procedure,
   not at interrupt time. vxd/bios.c does this. For a far call, use the
   services themselves (Simulate_Far_Call and Resume_Exec between
   Begin_Nest_V86_Exec and End_Nest_Exec) with EBP set to the client
   registers. */
struct vxd_int_regs {
  DWORD eax, ebx, ecx, edx, esi, edi, ebp;
  WORD ds, es;
  DWORD eflags; /* what the interrupt returned (VXD_CLIENT_CARRY) */
};
static __inline__ void vxd_exec_int(DWORD n, struct vxd_int_regs *io) {
  DWORD save[26]; /* a Client_Reg_Struc: 104 bytes */
  struct vxd_regs r = {0};
  struct vxd_client_regs *c =
      *(struct vxd_client_regs **)(VMMCALL_Get_Cur_VM_Handle() + 8);
  r.edi = (DWORD)save;
  VXD_CALL(Save_Client_State, &r);
  r.ebp = (DWORD)c;
  VXD_CALL(Begin_Nest_V86_Exec, &r);
  c->eax = io->eax, c->ebx = io->ebx, c->ecx = io->ecx, c->edx = io->edx;
  c->esi = io->esi, c->edi = io->edi, c->ebp = io->ebp;
  c->ds = io->ds, c->es = io->es;
  r.eax = n;
  r.ebp = (DWORD)c;
  VXD_CALL(Exec_Int, &r);
  io->eax = c->eax, io->ebx = c->ebx, io->ecx = c->ecx, io->edx = c->edx;
  io->esi = c->esi, io->edi = c->edi, io->ebp = c->ebp;
  io->ds = c->ds, io->es = c->es, io->eflags = c->eflags;
  r.ebp = (DWORD)c;
  VXD_CALL(End_Nest_Exec, &r);
  r.esi = (DWORD)save;
  VXD_CALL(Restore_Client_State, &r);
}

static __inline__ int vxd_hook_service(DWORD service, void (*hook)(void),
                                      DWORD *prev) {
  struct vxd_regs r = {0};
  r.eax = service;
  r.esi = (DWORD)hook;
  if (VXD_CALL(Hook_Device_Service, &r))
    return 1;
  *prev = r.esi;
  return 0;
}
#if VXD_WINVER >= 0x0400
static __inline__ int vxd_unhook_service(DWORD service, void (*hook)(void)) {
  struct vxd_regs r = {0};
  r.eax = service;
  r.esi = (DWORD)hook;
  return VXD_CALL(Unhook_Device_Service, &r);
}
#endif

/* Get_System_Time: milliseconds since Windows started. */
static __inline__ DWORD VMMCALL_Get_System_Time(void) {
  struct vxd_regs r = {0};
  VXD_CALL(Get_System_Time, &r);
  return r.eax;
}

/* Out_Debug_String: a line for the debugger (a debug build of the VMM,
   or WDEB386). */
static __inline__ void VMMCALL_Out_Debug_String(const char *s) {
  struct vxd_regs r = {0};
  r.esi = (DWORD)s;
  VXD_CALL(Out_Debug_String, &r);
}

/* Debug output that only debug builds have: with VXD_DEBUG defined
   (-DVXD_DEBUG), Debug_Printf(fmt, ...) prints to the debugger with the
   VMM's _Debug_Printf_Service (Windows 95 and later; Windows 3.1 prints
   only the format), Trace_Out("text") prints a line, and VXD_ASSERT(e)
   prints the expression, the file and the line if E is false, then
   breaks into the debugger (int 3) if one is installed. Without
   VXD_DEBUG they are nothing, and their arguments are not evaluated. A
   retail Windows prints them only to a debugger (WDEB386 or SoftICE). */
#if defined(VXD_DEBUG) && !defined(_VMM_)
#if VXD_WINVER >= 0x0400
#define Debug_Printf(...) _Debug_Printf_Service(__VA_ARGS__)
#else
#define Debug_Printf(FMT, ...) VMMCALL_Out_Debug_String(FMT)
#endif
#define Trace_Out(TEXT) VMMCALL_Out_Debug_String(TEXT "\r\n")
/* Test_Debug_Installed: whether a debugger is (ZF clear). */
static __inline__ int VMMCALL_Test_Debug_Installed(void) {
  unsigned char zf;
  __asm__ __volatile__(VXD_INT20(0x000100C1) "setz %0"
                       : "=q"(zf)::"eax", "memory", "cc");
  return !zf;
}
static __inline__ void vxd_assert_failed_(const char *e, const char *file,
                                          int line) {
  VMMCALL_Out_Debug_String("assertion failed: ");
  VMMCALL_Out_Debug_String(e);
  VMMCALL_Out_Debug_String(", ");
  VMMCALL_Out_Debug_String(file);
  Debug_Printf(" line %d", line);
  VMMCALL_Out_Debug_String("\r\n");
  if (VMMCALL_Test_Debug_Installed())
    __asm__ __volatile__("int3");
}
#define VXD_ASSERT(E)                                                        \
  ((E) ? (void)0 : vxd_assert_failed_(#E, __FILE__, __LINE__))
#elif !defined(_VMM_)
#define Debug_Printf(...) ((void)0)
#define Trace_Out(TEXT) ((void)0)
#define VXD_ASSERT(E) ((void)0)
#endif

/* Set_Global_Time_Out: call CALLBACK (a VXD_CALLBACK) once after MS
   milliseconds, with REF in EDX. The handle, for Cancel_Time_Out, or 0
   if it failed. */
static __inline__ DWORD VMMCALL_Set_Global_Time_Out(DWORD ms, DWORD ref,
                                                    void (*callback)(void)) {
  struct vxd_regs r = {0};
  r.eax = ms;
  r.edx = ref;
  r.esi = (DWORD)callback;
  VXD_CALL(Set_Global_Time_Out, &r);
  return r.esi;
}
static __inline__ void VMMCALL_Cancel_Time_Out(DWORD handle) {
  struct vxd_regs r = {0};
  r.esi = handle;
  VXD_CALL(Cancel_Time_Out, &r);
}

/* Schedule_Global_Event: call CALLBACK (a VXD_CALLBACK) with REF in EDX
   as soon as the VMM can, outside interrupt time; the handle, for
   Cancel_Global_Event. */
static __inline__ DWORD VMMCALL_Schedule_Global_Event(DWORD ref,
                                                      void (*callback)(void)) {
  struct vxd_regs r = {0};
  r.edx = ref;
  r.esi = (DWORD)callback;
  VXD_CALL(Schedule_Global_Event, &r);
  return r.esi;
}
static __inline__ void VMMCALL_Cancel_Global_Event(DWORD handle) {
  struct vxd_regs r = {0};
  r.esi = handle;
  VXD_CALL(Cancel_Global_Event, &r);
}

#ifndef _VMM_
/* SHELL_SYSMODAL_Message: a system-modal message box in VM VM (the
   system VM for Windows), with MB_* flags; the button pressed (IDOK, ...).
   Not from a hardware interrupt. */
#define MB_OK 0x00
#define MB_OKCANCEL 0x01
#define MB_YESNO 0x04
#define MB_ICONASTERISK 0x40
#define MB_ICONEXCLAMATION 0x30
#define MB_SYSTEMMODAL 0x1000
#define MB_NOWINDOW 0x40000000UL
#define MB_ASAP 0x80000000UL
#ifndef IDOK
#define IDOK 1
#define IDCANCEL 2
#define IDYES 6
#define IDNO 7
#endif
static __inline__ DWORD SHELL_SYSMODAL_Message(DWORD vm, DWORD flags,
                                               const char *text,
                                               const char *caption) {
  struct vxd_regs r = {0};
  r.ebx = vm;
  r.eax = flags;
  r.ecx = (DWORD)text;
  r.edi = (DWORD)caption;
  VXD_CALL(SHELL_SYSMODAL_Message, &r);
  return r.eax;
}

/* Memory. _HeapAllocate takes HEAP* flags (0 for locked memory);
   _PageAllocate takes a page type (PG_SYS for memory in every VM) and
   PAGE* flags, and returns the handle in its low dword and the linear
   address in its high one. */
#define HEAPZEROINIT 0x00000001UL
#define HEAPZEROREINIT 0x00000002UL
#define HEAPLOCKEDIFDP 0x00000100UL
#define HEAPSWAP 0x00000200UL
#define PG_VM 0
#define PG_SYS 1
#define PG_PRIVATE 3
#define PG_HOOKED 7
#define PAGEZEROINIT 0x00000001UL
#define PAGEUSEALIGN 0x00000002UL
#define PAGECONTIG 0x00000004UL
#define PAGEFIXED 0x00000008UL
#define PAGELOCKED 0x00000080UL
#define PAGELOCKEDIFDP 0x00000100UL
#define PAGEDISCARD 0x00010000UL
#define PAGEMAPGLOBAL 0x40000000UL
void *_HeapAllocate(DWORD nbytes, DWORD flags);
DWORD _HeapFree(void *block, DWORD flags);
void *_HeapReAllocate(void *block, DWORD nbytes, DWORD flags);
DWORD _HeapGetSize(void *block, DWORD flags);
unsigned long long _PageAllocate(DWORD npages, DWORD type, DWORD vm,
                                 DWORD alignmask, DWORD minphys,
                                 DWORD maxphys, DWORD *physaddr, DWORD flags);
DWORD _PageFree(DWORD handle, DWORD flags);
DWORD _LinPageLock(DWORD page, DWORD npages, DWORD flags);
DWORD _LinPageUnLock(DWORD page, DWORD npages, DWORD flags);
void *_MapPhysToLinear(DWORD phys, DWORD nbytes, DWORD flags);

/* Lock N bytes of a program's memory at LIN and map them where any
   context can reach them (_LinPageLock with PAGEMAPGLOBAL): their global
   address, or 0 if it failed. A VxD that finishes a DeviceIoControl
   later, from a time-out, an event or an interrupt, uses the global
   addresses, since the program's own are valid only in its context.
   vxd_unlock_global takes the global address back. */
static __inline__ void *vxd_lock_global(DWORD lin, DWORD n) {
  DWORD first = lin >> 12, g;
  if (!n)
    return 0;
  g = _LinPageLock(first, ((lin + n - 1) >> 12) - first + 1, PAGEMAPGLOBAL);
  return g ? (void *)(g + (lin & 0xFFF)) : 0;
}
static __inline__ void vxd_unlock_global(void *global, DWORD n) {
  DWORD lin = (DWORD)global, first = lin >> 12;
  if (global && n)
    _LinPageUnLock(first, ((lin + n - 1) >> 12) - first + 1, PAGEMAPGLOBAL);
}

#if VXD_WINVER >= 0x0400 && !defined(_VMM_)
/* A DeviceIoControl that finishes later (Windows 95 and later). When the
   program passes an OVERLAPPED (DIOCParams.lpoOverlapped, nonzero only
   if it opened the VxD with FILE_FLAG_OVERLAPPED), W32_DEVICEIOCONTROL
   can return VXD_DIOC_PENDING in EAX: DeviceIoControl then returns FALSE
   with GetLastError() ERROR_IO_PENDING, and the program waits with
   GetOverlappedResult or on the OVERLAPPED's event. The VxD locks the
   OVERLAPPED and the buffers it will use with vxd_lock_global, and when
   it is done calls VWIN32_DIOCCompletion with the OVERLAPPED's global
   address and the number of bytes for GetOverlappedResult, and unlocks
   them. vxd/async.c does this. */
#define VXD_DIOC_PENDING ((DWORD)-1)
struct vxd_overlapped {           /* the OVERLAPPED */
  DWORD Internal;                 /* VWIN32's: the event to signal */
  DWORD InternalHigh;             /* the number of bytes transferred */
  DWORD Offset, OffsetHigh;
  DWORD hEvent;
};
static __inline__ void VWIN32_DIOCCompletion(struct vxd_overlapped *o,
                                             DWORD nbytes) {
  struct vxd_regs r = {0};
  o->InternalHigh = nbytes;
  r.ebx = o->Internal;
  VXD_CALL(VWIN32_DIOCCompletionRoutine, &r);
}
#endif

/* The registry (Windows 95 and later); they return ERROR_SUCCESS (0) or
   an error. */
#if VXD_WINVER >= 0x0400
#define HKEY_CLASSES_ROOT 0x80000000UL
#define HKEY_CURRENT_USER 0x80000001UL
#define HKEY_LOCAL_MACHINE 0x80000002UL
#define HKEY_USERS 0x80000003UL
#define HKEY_CURRENT_CONFIG 0x80000005UL
#define HKEY_DYN_DATA 0x80000006UL
#ifndef REG_SZ
#define REG_SZ 1
#define REG_BINARY 3
#define REG_DWORD 4
#endif
DWORD _RegOpenKey(DWORD key, const char *subkey, DWORD *result);
DWORD _RegCreateKey(DWORD key, const char *subkey, DWORD *result);
DWORD _RegCloseKey(DWORD key);
DWORD _RegDeleteKey(DWORD key, const char *subkey);
DWORD _RegQueryValueEx(DWORD key, const char *name, DWORD *reserved,
                       DWORD *type, void *data, DWORD *size);
DWORD _RegSetValueEx(DWORD key, const char *name, DWORD reserved,
                     DWORD type, const void *data, DWORD size);
DWORD _RegDeleteValue(DWORD key, const char *name);
DWORD _RegFlushKey(DWORD key);

/* VWIN32: Win32 events (from OpenVxDHandle in the program) and APCs. */
DWORD _VWIN32_SetWin32Event(DWORD event);
DWORD _VWIN32_ResetWin32Event(DWORD event);
DWORD _VWIN32_CloseVxDHandle(DWORD handle);
void _VWIN32_QueueUserApc(void *apc, DWORD param, DWORD thread);
#endif

/* VPICD_Virtualize_IRQ takes one of these in EDI and returns the IRQ's
   handle in EAX (carry set if it failed); the procedures are
   VXD_CALLBACKs. */
struct VPICD_IRQ_Descriptor {
  WORD VID_IRQ_Number;
  WORD VID_Options;
  DWORD VID_Hw_Int_Proc;
  DWORD VID_Virt_Int_Proc;
  DWORD VID_EOI_Proc;
  DWORD VID_Mask_Change_Proc;
  DWORD VID_IRET_Proc;
  DWORD VID_IRET_Time_Out;
  DWORD VID_Hw_Int_Ref;
};
#define VPICD_OPT_READ_HW_IRR 0x01
#define VPICD_OPT_CAN_SHARE 0x02
#define VPICD_OPT_REF_DATA 0x04

/* Install_IO_Handler's callbacks get the kind of access in ECX. */
#define BYTE_INPUT 0x000
#define BYTE_OUTPUT 0x004
#define WORD_INPUT 0x008
#define WORD_OUTPUT 0x00C
#define DWORD_INPUT 0x010
#define DWORD_OUTPUT 0x014
#endif /* !_VMM_ */

#endif
