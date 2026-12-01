/*
 * Functions of oleaut32.dll for <ocidl.h>: the marshaling helpers of OLE Automation in NT 4.0.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh includes this
 * file at the end of <ocidl.h>. docs/completeness.md tells which functions
 * the Win32 SDKs declare and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_OCIDL_EXT_H
#define _RETRO_OCIDL_EXT_H

#ifdef __cplusplus
extern "C" {
#endif

/* The wire forms of the [represent_as] types. Only pointers to them are
   used, so their members are not given. */
typedef struct tagUserHWND UserHWND;
typedef struct tagUserMSG UserMSG;
typedef struct tagUserBSTR UserBSTR;
typedef struct tagUserVARIANT UserVARIANT;
typedef struct tagUserEXCEPINFO UserEXCEPINFO;

/* For each type: from_local makes the wire form of a value, to_local
   makes the value from the wire form, free_inst releases the wire form
   and free_local releases the value. */
void __RPC_USER UserHWND_from_local(HWND *, UserHWND **);
void __RPC_USER UserHWND_to_local(UserHWND *, HWND *);
void __RPC_USER UserHWND_free_inst(UserHWND *);
void __RPC_USER UserHWND_free_local(HWND *);
void __RPC_USER UserMSG_from_local(MSG *, UserMSG **);
void __RPC_USER UserMSG_to_local(UserMSG *, MSG *);
void __RPC_USER UserMSG_free_inst(UserMSG *);
void __RPC_USER UserMSG_free_local(MSG *);
void __RPC_USER UserBSTR_from_local(BSTR *, UserBSTR **);
void __RPC_USER UserBSTR_to_local(UserBSTR *, BSTR *);
void __RPC_USER UserBSTR_free_inst(UserBSTR *);
void __RPC_USER UserBSTR_free_local(BSTR *);
void __RPC_USER UserVARIANT_from_local(VARIANT *, UserVARIANT **);
void __RPC_USER UserVARIANT_to_local(UserVARIANT *, VARIANT *);
void __RPC_USER UserVARIANT_free_inst(UserVARIANT *);
void __RPC_USER UserVARIANT_free_local(VARIANT *);
void __RPC_USER UserEXCEPINFO_from_local(EXCEPINFO *, UserEXCEPINFO **);
void __RPC_USER UserEXCEPINFO_to_local(UserEXCEPINFO *, EXCEPINFO *);
void __RPC_USER UserEXCEPINFO_free_inst(UserEXCEPINFO *);
void __RPC_USER UserEXCEPINFO_free_local(EXCEPINFO *);

#ifdef __cplusplus
}
#endif

#endif
