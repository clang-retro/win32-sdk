/*
 * Functions of wintrust.dll for <winbase.h>: the WinTrust functions of the NT 4.0 SDK.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh includes this
 * file at the end of <winbase.h>. docs/completeness.md tells which functions
 * the Win32 SDKs declare and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_WINBASE_EXT_H
#define _RETRO_WINBASE_EXT_H

#ifdef __cplusplus
extern "C" {
#endif

struct _WIN_CERTIFICATE;
struct _GUID;
/* Adds a certificate to the certificate store of the system. */
WINBOOL WINAPI WinSubmitCertificate(struct _WIN_CERTIFICATE *lpCertificate);
/* Loads the trust provider of an action. */
WINBOOL WINAPI WinLoadTrustProvider(struct _GUID *ActionID);

#ifdef __cplusplus
}
#endif

#endif
