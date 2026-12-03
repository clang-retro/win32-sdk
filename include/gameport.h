/*
 * <gameport.h>: the interface of GAMEENUM.SYS, the bus driver of game
 * ports. A game port driver and a joystick minidriver use it to expose
 * devices and to read the port.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef __GAMEPORT_H
#define __GAMEPORT_H

#ifdef __cplusplus
extern "C" {
#endif

/* The bus type of the devices that GAMEENUM.SYS exposes. */
DEFINE_GUID(GUID_GAMEENUM_BUS_ENUMERATOR, 0xcae56030, 0x684a, 0x11d0, 0xd6, 0xf6, 0x00, 0xa0, 0xc9, 0x0f, 0x57, 0xda);

#define FILE_DEVICE_GAMEENUM FILE_DEVICE_BUS_EXTENDER

/* The I/O control codes that applications and port drivers send. */
#define GAMEENUM_IOCTL(_index_) \
  CTL_CODE(FILE_DEVICE_GAMEENUM, _index_, METHOD_BUFFERED, FILE_ANY_ACCESS)
/* The internal I/O control codes that drivers send. */
#define GAMEENUM_INTERNAL_IOCTL(_index_) \
  CTL_CODE(FILE_DEVICE_GAMEENUM, _index_, METHOD_NEITHER, FILE_ANY_ACCESS)

#define IOCTL_GAMEENUM_EXPOSE_HARDWARE   GAMEENUM_IOCTL(0x0)
#define IOCTL_GAMEENUM_REMOVE_HARDWARE   GAMEENUM_IOCTL(0x1)
#define IOCTL_GAMEENUM_PORT_DESC         GAMEENUM_IOCTL(0x2)
#define IOCTL_GAMEENUM_PORT_PARAMETERS   GAMEENUM_INTERNAL_IOCTL(0x100)
#define IOCTL_GAMEENUM_EXPOSE_SIBLING    GAMEENUM_INTERNAL_IOCTL(0x101)
#define IOCTL_GAMEENUM_REMOVE_SELF       GAMEENUM_INTERNAL_IOCTL(0x102)
#define IOCTL_GAMEENUM_ACQUIRE_ACCESSORS GAMEENUM_INTERNAL_IOCTL(0x103)

/* Data that the OEM gives for a device. */
#define SIZE_GAMEENUM_OEM_DATA 8
typedef ULONG GAMEENUM_OEM_DATA[SIZE_GAMEENUM_OEM_DATA];

/* The Flags of GAMEENUM_EXPOSE_HARDWARE. */
#define GAMEENUM_FLAG_NOCOMPATID   0x0001
#define GAMEENUM_FLAG_COMPATIDCTRL 0x0002
#define GAMEENUM_FLAG_RESERVED     0xFFFC

/* User mode code does not have PHYSICAL_ADDRESS. */
#ifndef PHYSICAL_ADDRESS
#define PHYSICAL_ADDRESS LARGE_INTEGER
#endif

/* The input of IOCTL_GAMEENUM_EXPOSE_HARDWARE: a device to add to the
 * game port. */
typedef struct _GAMEENUM_EXPOSE_HARDWARE {
  ULONG Size;
  PVOID PortHandle;
  PVOID *HardwareHandle;
  USHORT NumberJoysticks;
  USHORT NumberAxis;
  USHORT UnitID;
  USHORT NumberButtons;
  USHORT Flags;
  USHORT Reserved[5];
  GAMEENUM_OEM_DATA OemData;
  WCHAR HardwareIDs[1]; /* a multi-string list */
} GAMEENUM_EXPOSE_HARDWARE, *PGAMEENUM_EXPOSE_HARDWARE;

/* The input of IOCTL_GAMEENUM_REMOVE_HARDWARE. */
typedef struct _GAMEENUM_REMOVE_HARDWARE {
  ULONG Size;
  PVOID HardwareHandle;
} GAMEENUM_REMOVE_HARDWARE, *PGAMEENUM_REMOVE_HARDWARE;

/* The output of IOCTL_GAMEENUM_PORT_DESC. */
typedef struct _GAMEENUM_PORT_DESC {
  ULONG Size;
  PVOID PortHandle;
  PHYSICAL_ADDRESS PortAddress;
  ULONG Reserved[5];
} GAMEENUM_PORT_DESC, *PGAMEENUM_PORT_DESC;

/* Reads the game port. */
typedef UCHAR (*PGAMEENUM_READPORT)(PVOID GameContext);
/* Writes the game port (this starts the one-shot timers). */
typedef VOID (*PGAMEENUM_WRITEPORT)(PVOID GameContext, UCHAR Value);
/* Reads the axes and the buttons of a digital (not analog) port. */
typedef NTSTATUS (*PGAMEENUM_READPORT_DIGITAL)(PVOID Context,
                                               UCHAR ButtonAxisMask,
                                               BOOLEAN Approximate,
                                               ULONG AxisState[4],
                                               UCHAR ButtonState[4]);
/* Gets exclusive access to the port. */
typedef NTSTATUS (*PGAMEENUM_ACQUIRE_PORT)(PVOID PortContext);
/* Releases the access to the port. */
typedef VOID (*PGAMEENUM_RELEASE_PORT)(PVOID PortContext);

/* The part of the port that a device uses. */
typedef enum {
  GameenumFirstHalf,
  GameenumSecondHalf,
  GameenumWhole
} GAMEENUM_PORTION;

/* The output of IOCTL_GAMEENUM_PORT_PARAMETERS. */
typedef struct _GAMEENUM_PORT_PARAMETERS {
  ULONG Size;
  PGAMEENUM_READPORT ReadAccessor;
  PGAMEENUM_WRITEPORT WriteAccessor;
  PVOID GameContext;
  GAMEENUM_PORTION Portion;
  USHORT NumberAxis;
  USHORT UnitID;
  GAMEENUM_OEM_DATA OemData;
  USHORT NumberButtons;
  USHORT Reserved2;
  PGAMEENUM_READPORT_DIGITAL ReadAccessorDigital;
  PGAMEENUM_ACQUIRE_PORT AcquirePort;
  PGAMEENUM_RELEASE_PORT ReleasePort;
  PVOID PortContext;
  ULONG Reserved[3];
} GAMEENUM_PORT_PARAMETERS, *PGAMEENUM_PORT_PARAMETERS;

/* The input of IOCTL_GAMEENUM_EXPOSE_SIBLING. */
typedef struct _GAMEENUM_EXPOSE_SIBLING {
  ULONG Size;
  PVOID *HardwareHandle;
  GAMEENUM_OEM_DATA OemData;
  USHORT UnitID;
  USHORT Reserved[3];
  PWCHAR HardwareIDs OPTIONAL;
} GAMEENUM_EXPOSE_SIBLING, *PGAMEENUM_EXPOSE_SIBLING;

/* The input and output of IOCTL_GAMEENUM_ACQUIRE_ACCESSORS. */
typedef struct _GAMEENUM_ACQUIRE_ACCESSORS {
  ULONG Size;
  PVOID GameContext;
  PGAMEENUM_READPORT ReadAccessor;
  PGAMEENUM_WRITEPORT WriteAccessor;
  PGAMEENUM_READPORT_DIGITAL ReadAccessorDigital;
  PGAMEENUM_ACQUIRE_PORT AcquirePort;
  PGAMEENUM_RELEASE_PORT ReleasePort;
  PVOID PortContext;
  ULONG Reserved[3];
} GAMEENUM_ACQUIRE_ACCESSORS, *PGAMEENUM_ACQUIRE_ACCESSORS;

/* The ButtonAxisMask bits of PGAMEENUM_READPORT_DIGITAL. */
#define GAMEENUM_BUTTON_1 0x01
#define GAMEENUM_BUTTON_2 0x02
#define GAMEENUM_BUTTON_3 0x04
#define GAMEENUM_BUTTON_4 0x08
#define GAMEENUM_AXIS_X   0x10
#define GAMEENUM_AXIS_Y   0x20
#define GAMEENUM_AXIS_R   0x40
#define GAMEENUM_AXIS_Z   0x80

#ifdef __cplusplus
}
#endif

#endif /* __GAMEPORT_H */
