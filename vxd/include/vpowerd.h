/* vpowerd.h: The power management device (APM): power states,
   events and the structures of its services.

   SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
   Copyright (C) clang-retro contributors.

   Each name here is documented in Microsoft's DDK documentation
   (the Windows 3.1 Virtual Device Adaptation Guide and the 95, 98
   and ME DDK help), in Ralf Brown's Interrupt List or in mingw-w64,
   or is a type that a documented declaration needs. Values and
   layouts that the documentation does not give are interface facts
   from the 95, 98 and ME DDKs. No text of a DDK header is used. Each
   declaration is under the first VXD_WINVER that has it. */
#ifndef VXD_VPOWERD_H
#define VXD_VPOWERD_H

#include <vxd.h>
#include <vxdtypes.h>

#pragma pack(push, 1)
#define PR_SUCCESS 0x00
#define PSTATE_APM_ENABLED 0x00
#define PSTATE_STANDBY 0x01
#define PSTATE_SUSPEND 0x02
#define PSTATE_OFF 0x03
#define PMLEVEL_ADVANCED 0
#define PMLEVEL_STANDARD 1
#define PMLEVEL_OFF 2
#define REQTYPE_USER_INITIATED 0x00
#define REQTYPE_TIMER_INITIATED 0x01
#define REQTYPE_FORCED_REQUEST 0x02
#define REQTYPE_BIOS_CRITICAL_SUSPEND 0x03
#if VXD_WINVER >= 0x040A
#define CAPABILITY_ENABLED 0x01
#define CAPABILITY_DISABLED 0x00
#endif
#define AC_LINE_OFFLINE 0x00
#define AC_LINE_ONLINE 0x01
#define AC_LINE_BACKUP_POWER 0x02
#define AC_LINE_UNKNOWN 0xFF
#define BATTERY_FLAG_HIGH 0x01
#define BATTERY_FLAG_LOW 0x02
#define BATTERY_FLAG_CRITICAL 0x04
#define BATTERY_FLAG_CHARGING 0x08
#define BATTERY_FLAG_NO_BATTERY 0x80
#define BATTERY_FLAG_UNKNOWN 0xFF
#define BATTERY_PERCENTAGE_UNKNOWN 0xFF
#define BATTERY_LIFE_UNKNOWN 0xFFFF
#define BATTERY_LIFE_W32_UNKNOWN 0xFFFFFFFF
#if VXD_WINVER >= 0x040A
#define GLOBAL_STANDBY_SUPPORTED 0x01
#define GLOBAL_SUSPEND_SUPPORTED 0x02
#define WAKE_ON_TIMER_STANDBY 0x04
#define WAKE_ON_TIMER_SUSPEND 0x08
#define RING_RESUME_INTERNAL_STANDBY 0x10
#define RING_RESUME_INTERNAL_SUSPEND 0x20
#define RING_RESUME_PCMCIA_STANDBY 0x40
#define RING_RESUME_PCMCIA_SUSPEND 0x80
#endif
#define PF_SUSPEND_PHASE1 0x00
#define PF_SUSPEND_PHASE2 0x01
#define PF_RESUME_PHASE2 0x04
#define PF_RESUME_PHASE1 0x05
#define PF_BATTERY_LOW 0x06
#define PF_POWER_STATUS_CHANGE 0x07
#define PF_UPDATE_TIME 0x08
#define PFG_UI_ALLOWED 0x01
#define PFG_CANNOT_FAIL 0x02
#define PFG_REQUEST_VETOED 0x04
#define PFG_REVERSE 0x08
#define PFG_STANDBY 0x10
#define PFG_CRITICAL 0x20
typedef DWORD POWERRET;
typedef DWORD POWER_DEVICE_ID;
typedef DWORD POWER_STATE;
typedef POWER_STATE *LPPOWER_STATE;
struct _POWER_STATUS {
  BYTE PS_AC_Line_Status;
  BYTE PS_Battery_Status;
  BYTE PS_Battery_Flag;
  BYTE PS_Battery_Life_Percentage;
  WORD PS_Battery_Life_Time;
};
typedef struct _POWER_STATUS POWER_STATUS;
typedef POWER_STATUS *LPPOWER_STATUS;
#if VXD_WINVER >= 0x040A
struct _POWERTIME {
  WORD Year;
  WORD Month;
  WORD DayOfWeek;
  WORD Day;
  WORD Hour;
  WORD Minute;
  WORD Second;
  WORD Milliseconds;
};
typedef struct _POWERTIME POWERTIME;
typedef POWERTIME *LPPOWERTIME;
struct APM_CAPABILITIES_S {
  WORD Capabilities;
  BYTE BatteryCount;
  BYTE Reserved;
};
typedef struct APM_CAPABILITIES_S APM_CAPABILITIES;
typedef struct APM_CAPABILITIES_S *PAPM_CAPABILITIES;
#endif
struct _WIN32_SYSTEM_POWER_STATUS {
  BYTE W32PS_AC_Line_Status;
  BYTE W32PS_Battery_Flag;
  BYTE W32PS_Battery_Life_Percent;
  BYTE W32PS_Reserved1;
  DWORD W32PS_Battery_Life_Time;
  DWORD W32PS_Battery_Full_Life_Time;
};
typedef struct _WIN32_SYSTEM_POWER_STATUS WIN32_SYSTEM_POWER_STATUS;
struct _OEM_APM_BYTE_REGS {
  WORD OEMAPM_Reserved1[6];
  BYTE OEMAPM_BL;
  BYTE OEMAPM_BH;
  WORD OEMAPM_Reserved2;
  BYTE OEMAPM_DL;
  BYTE OEMAPM_DH;
  WORD OEMAPM_Reserved3;
  BYTE OEMAPM_CL;
  BYTE OEMAPM_CH;
  WORD OEMAPM_Reserved4;
  BYTE OEMAPM_AL;
  BYTE OEMAPM_AH;
  WORD OEMAPM_Reserved5;
  BYTE OEMAPM_Flags;
  BYTE OEMAPM_Reserved6[3];
};
struct _OEM_APM_WORD_REGS {
  WORD OEMAPM_DI;
  WORD OEMAPM_Reserved7;
  WORD OEMAPM_SI;
  WORD OEMAPM_Reserved8;
  WORD OEMAPM_BP;
  WORD OEMAPM_Reserved9;
  WORD OEMAPM_BX;
  WORD OEMAPM_Reserved10;
  WORD OEMAPM_DX;
  WORD OEMAPM_Reserved11;
  WORD OEMAPM_CX;
  WORD OEMAPM_Reserved12;
  WORD OEMAPM_AX;
  WORD OEMAPM_Reserved13[3];
};
struct _OEM_APM_DWORD_REGS {
  DWORD OEMAPM_EDI;
  DWORD OEMAPM_ESI;
  DWORD OEMAPM_EBP;
  DWORD OEMAPM_EBX;
  DWORD OEMAPM_EDX;
  DWORD OEMAPM_ECX;
  DWORD OEMAPM_EAX;
  DWORD OEMAPM_Reserved14;
};
union _OEM_APM_REGS {
  struct _OEM_APM_BYTE_REGS ByteRegs;
  struct _OEM_APM_WORD_REGS WordRegs;
  struct _OEM_APM_DWORD_REGS DwordRegs;
};
typedef union _OEM_APM_REGS OEM_APM_REGS;
typedef OEM_APM_REGS *LPOEM_APM_REGS;
typedef DWORD POWERFUNC;
typedef POWERRET (*POWER_HANDLER)(POWERFUNC, DWORD);

#pragma pack(pop)

#endif
