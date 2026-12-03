/*
 * Includes the kernel-mode headers of the XP DDK that win32-sdk adds
 * (kernel/include) and uses one type of each. run-tests.sh compiles this
 * file as C and as C++ with winxp-ddk.cfg.
 *
 * Part of clang-retro win32-sdk.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#include <wdm.h>
#include <ks.h>
#include <ntddsd.h>
#include <sffprtcl.h>
#include <mf.h>
#include <i2cgpio.h>
#include <dmusprop.h>
#include <ddkmapi.h>
#include <gameport.h>

/* The size of one structure of each header. */
static const unsigned long sizes[] = {
  sizeof(SDBUS_REQUEST_PACKET), sizeof(SFF_PROTOCOL_INTERFACE_STANDARD),
  sizeof(MF_ENUMERATION_INTERFACE), sizeof(I2CINTERFACE),
  sizeof(SYNTHCAPS), sizeof(DDADDVPCAPTUREBUFF),
  sizeof(GAMEENUM_PORT_PARAMETERS),
};

/* Gives the sum of the sizes, so that the table is used. */
unsigned long xpkhdrs_sizes(void)
{
  unsigned long n = 0, i;
  for (i = 0; i < sizeof(sizes) / sizeof(sizes[0]); i++)
    n += sizes[i];
  return n;
}
