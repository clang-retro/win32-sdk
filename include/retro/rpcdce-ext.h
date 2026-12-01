/*
 * Functions of rpcrt4.dll for <rpcdce.h>: the management parameters of NT 3.51 and 4.0.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh includes this
 * file at the end of <rpcdce.h>. docs/completeness.md tells which functions
 * the Win32 SDKs declare and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_RPCDCE_EXT_H
#define _RETRO_RPCDCE_EXT_H

#ifdef __cplusplus
extern "C" {
#endif

/* Read or set a parameter of the RPC run-time library, for all bindings
   or for one binding. */
RPC_STATUS RPC_ENTRY RpcMgmtInqParameter(unsigned Parameter, unsigned long *Value);
RPC_STATUS RPC_ENTRY RpcMgmtSetParameter(unsigned Parameter, unsigned long Value);
RPC_STATUS RPC_ENTRY RpcMgmtBindingInqParameter(RPC_BINDING_HANDLE Handle, unsigned Parameter, unsigned long *Value);
RPC_STATUS RPC_ENTRY RpcMgmtBindingSetParameter(RPC_BINDING_HANDLE Handle, unsigned Parameter, unsigned long Value);

#ifdef __cplusplus
}
#endif

#endif
