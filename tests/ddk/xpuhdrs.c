/*
 * Includes the user-mode headers of the XP DDK that win32-sdk adds
 * (include/) and uses one type of each. run-tests.sh compiles this file
 * as C and as C++ with winxp.cfg, with the isolation-aware wrappers on.
 *
 * Part of clang-retro win32-sdk.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#define ISOLATION_AWARE_ENABLED 1
#include <windows.h>
#include <winioctl.h>
#include <vfw.h>
#include <kbd.h>
#include <printoem.h>
#include <prcomoem.h>
#include <oemupgex.h>
#include <sffdisk.h>
#include <ntddft2.h>
#include <ntdskreg.h>
#include <gameport.h>
#include <ddkernel.h>
#include <ddkmapi.h>
#include <msviddrv.h>
#include <vfwext.h>
#include <wiamicro.h>
#include <wiacammc.h>
#include <ptpusd.h>
#include <wiatwcmp.h>
#include <wiaintfc.h>
#include <ntmsv1_0.h>
#include <isvbop.h>
#include <provexce.h>

/* The size of one structure of each header. */
static const unsigned long sizes[] = {
  sizeof(KBDTABLES), sizeof(OEMDMPARAM), sizeof(VENDORINFO),
  sizeof(SFFDISK_DEVICE_COMMAND_DATA), sizeof(FT_CHECK_IO_OUTPUT),
  sizeof(DISK_REGISTRY), sizeof(GAMEENUM_PORT_DESC), sizeof(DDKERNELCAPS),
  sizeof(DDLOCKOUT), sizeof(VIDEO_OPEN_PARMS), sizeof(SCANINFO),
  sizeof(MCAM_ITEM_INFO), sizeof(PTP_VENDOR_DATA_IN),
  sizeof(TWAIN_CAPABILITY), sizeof(MSV1_0_GETUSERINFO_RESPONSE),
  sizeof(IPrintOemUI2),
};

/* Loads a DLL and shows a message box in the activation context of the
 * manifest of this module (the isolation-aware wrappers). */
int xpuhdrs_run(void)
{
  unsigned long n = 0, i;
  HMODULE h = LoadLibraryW(L"comctl32.dll");
  for (i = 0; i < sizeof(sizes) / sizeof(sizes[0]); i++)
    n += sizes[i];
  if (h != NULL)
    FreeLibrary(h);
  IsolationAwareCleanup();
  return MessageBoxW(NULL, L"xpuhdrs", L"xpuhdrs", MB_OK) + (int)n;
}
