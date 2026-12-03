/*
 * <wiaintfc.h>: the device interface class of still image (WIA and STI)
 * devices.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _WIAINTFC_H_
#define _WIAINTFC_H_

#include <guiddef.h>

DEFINE_GUID(GUID_DEVINTERFACE_IMAGE, 0x6bdd1fc6, 0x810f, 0x11d0, 0xbe, 0xc7, 0x08, 0x00, 0x2b, 0xe2, 0x09, 0x2f);

#endif /* _WIAINTFC_H_ */
