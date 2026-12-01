/*
 * Functions of rpcrt4.dll for <rpcdcep.h>: the private RPC functions of NT 3.51 and 4.0 that the SDKs declare.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh includes this
 * file at the end of <rpcdcep.h>. docs/completeness.md tells which functions
 * the Win32 SDKs declare and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_RPCDCEP_EXT_H
#define _RETRO_RPCDCEP_EXT_H

#ifdef __cplusplus
extern "C" {
#endif

/* Sets the context of the association of the current call. */
RPC_STATUS RPC_ENTRY I_RpcSetAssociationContext(void *AssociationContext);
#ifdef _WINDEF_
/* Gets the window that receives the messages of the RPC calls of this
   thread (the window message transport of Windows 95). */
RPC_STATUS RPC_ENTRY I_RpcGetThreadWindowHandle(HWND *WindowHandle);
/* Sends a message and receives the reply, without blocking the message
   loop of the window hWnd. */
RPC_STATUS RPC_ENTRY I_RpcAsyncSendReceive(PRPC_MESSAGE pRpcMessage, void *Context, HWND hWnd);
#endif
/* Sets the endpoint of the window message transport. */
RPC_STATUS RPC_ENTRY I_RpcSetWMsgEndpoint(wchar_t *Endpoint);

#ifdef __cplusplus
}
#endif

#endif
