/*
 * <wsvv.h>: the Windows Sockets address family for simultaneous voice and
 * data (VoiceView) modems, as the Windows 95 part of the NT 4.0 SDK has it.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh copies this
 * file into the sysroot. docs/completeness.md tells which headers the
 * Win32 SDKs have and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _WSVV_H_
#define _WSVV_H_

#include <winsock.h>

/* The address of a VoiceView socket. */
struct sockaddr_vv {
  u_short sa_family;           /* the address family */
  u_short wFlags;
  DWORD dwDeviceId;            /* the modem device */
  u_char uuidProtocol[16];     /* the protocol */
};
typedef struct sockaddr_vv SOCKADDR_VV;
typedef struct sockaddr_vv *PSOCKADDR_VV;
typedef struct sockaddr_vv *LPSOCKADDR_VV;

#define MSG_VV_REQUESTREPLY MSG_DONTROUTE

/* The socket options. */
#define VVSO_MODE         0x7001
#define VVSO_BYTESPENDING 0x7002

/* The values of VVSO_MODE. */
#define VVM_VOICE 0x0001
#define VVM_DATA  0x0002
#define VVM_SEND  0x0004
#define VVM_RECV  0x0008

#endif
