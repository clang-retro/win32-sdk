/*
 * <ipfirewall.h>: the firewall hook of the Windows 2000 and XP TCP/IP
 * driver (tcpip.sys). A driver sends IOCTL_IP_SET_FIREWALL_HOOK to
 * \Device\Ip with an IP_SET_FIREWALL_HOOK_INFO. tcpip.sys then calls the
 * hook for each packet that it sends or receives. Link the driver with
 * tcpip (libtcpip.a).
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-ddk-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _IPFIREWALL_
#define _IPFIREWALL_

#include <ntddk.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef DD_IP_DEVICE_NAME
#define DD_IP_DEVICE_NAME L"\\Device\\Ip"
#endif
#ifndef FSCTL_IP_BASE
#define FSCTL_IP_BASE FILE_DEVICE_NETWORK
#endif
#ifndef _IP_CTL_CODE
#define _IP_CTL_CODE(function, method, access) \
  CTL_CODE(FSCTL_IP_BASE, function, method, access)
#endif
#define IOCTL_IP_SET_FIREWALL_HOOK \
  _IP_CTL_CODE(12, METHOD_BUFFERED, FILE_WRITE_ACCESS)

/* The direction of a packet. */
typedef enum _DIRECTION_E {
  IP_TRANSMIT,
  IP_RECEIVE
} DIRECTION_E, *PDIRECTION_E;

/* The context of a packet that tcpip.sys gives to the hook. */
typedef struct _FIREWALL_CONTEXT_T {
  DIRECTION_E Direction;
  void *NTE;
  void *LinkCtxt;
  PVOID LContext1; /* an NDIS_HANDLE */
  unsigned int LContext2;
} FIREWALL_CONTEXT_T, *PFIREWALL_CONTEXT_T;

/* What tcpip.sys does with the packet. */
typedef enum _FORWARD_ACTION {
  FORWARD = 0,
  DROP = 1,
  ICMP_ON_DROP = 2
} FORWARD_ACTION;

/* A buffer of a received packet. The hook can replace the chain. */
typedef struct IPRcvBuf {
  struct IPRcvBuf *ipr_next;
  unsigned int ipr_owner;
  UCHAR *ipr_buffer;
  unsigned int ipr_size;
  PMDL ipr_pMdl;
  unsigned int *ipr_pClientCnt;
  UCHAR *ipr_RcvContext;
  unsigned int ipr_RcvOffset;
  ULONG ipr_flags;
} IPRcvBuf;

/* The values of ipr_owner. */
#define IPR_OWNER_IP       0
#define IPR_OWNER_ICMP     1
#define IPR_OWNER_UDP      2
#define IPR_OWNER_TCP      3
#define IPR_OWNER_FIREWALL 4

/* The hook. */
typedef FORWARD_ACTION (NTAPI *IPPacketFirewallPtr)(VOID **pData,
    unsigned int RecvInterfaceIndex, unsigned int *pSendInterfaceIndex,
    UCHAR *pDestinationType, VOID *pContext, unsigned int ContextLength,
    struct IPRcvBuf **pRcvBuf);

/* The input of IOCTL_IP_SET_FIREWALL_HOOK. Add is TRUE to add the hook
 * and FALSE to remove it. */
typedef struct _IP_SET_FIREWALL_HOOK_INFO {
  IPPacketFirewallPtr FirewallPtr;
  unsigned int Priority;
  BOOLEAN Add;
} IP_SET_FIREWALL_HOOK_INFO, *PIP_SET_FIREWALL_HOOK_INFO;

/* The information that LookupRouteInformation returns. */
typedef enum _IPROUTEINFOCLASS {
  IPRouteNoInformation,
  IPRouteOutgoingFirewallContext,
  IPRouteOutgoingFilterContext,
  MaxIPRouteInfoClass
} IPROUTEINFOCLASS;

/* The functions of tcpip.sys for the hook. */
NTSTATUS NTAPI LookupRouteInformation(VOID *RouteLookupData,
    VOID *RouteEntry, IPROUTEINFOCLASS RouteInfoClass,
    VOID *RouteInformation, unsigned int *RouteInfoLength);
BOOLEAN NTAPI IPAllocBuff(IPRcvBuf *pRcvBuf, unsigned int Size);
VOID NTAPI IPFreeBuff(IPRcvBuf *pRcvBuf);
VOID NTAPI FreeIprBuff(IPRcvBuf *pRcvBuf);

#ifdef __cplusplus
}
#endif

#endif /* _IPFIREWALL_ */
