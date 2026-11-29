/* pccard.h: PC Card (PCMCIA) Socket Services and Card
   Services: their function codes, return codes and structures.

   SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
   Copyright (C) clang-retro contributors.

   Each name here is documented in Microsoft's DDK documentation
   (the Windows 3.1 Virtual Device Adaptation Guide and the 95, 98
   and ME DDK help), in Ralf Brown's Interrupt List or in mingw-w64,
   or is a type that a documented declaration needs. Values and
   layouts that the documentation does not give are interface facts
   from the 95, 98 and ME DDKs. No text of a DDK header is used. Each
   declaration is under the first VXD_WINVER that has it. */
#ifndef VXD_PCCARD_H
#define VXD_PCCARD_H

#include <vxd.h>
#include <vxdtypes.h>

#pragma pack(push, 1)
#define PCCARD_DEVICE_ID 0x097C
#define WDWA_ATTRIB_MEM 0x02
#define IRQI_LEVEL 0x20
#define WDWA_16BIT 0x08
typedef WORD LOG_SOCKET;
struct RequestConfiguration_s {
  LOG_SOCKET Socket;
  WORD Attributes;
  BYTE Vcc;
  BYTE Vpp1;
  BYTE Vpp2;
  BYTE IntType;
  DWORD ConfigBase;
  BYTE Status;
  BYTE Pin;
  BYTE Copy;
  BYTE ConfigIndex;
  BYTE Present;
};
typedef struct RequestConfiguration_s REQUEST_CONFIG_PKT;

#pragma pack(pop)

#endif
