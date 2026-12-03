/*
 * <ksi.h>: the helper functions of the kernel streaming driver (ks.sys)
 * for the default clock of a filter: the property handlers of
 * KSPROPSETID_Clock and the mark event (KSEVENT_CLOCK_POSITION_MARK).
 * Link the driver with ks (libks.a).
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-ddk-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _KSI_
#define _KSI_

#include <ks.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The default clock and its instances. ks.sys owns their layout: a
 * driver only gives pointers to them back to ks.sys. */
typedef struct _KSIDEFAULTCLOCK KSIDEFAULTCLOCK, *PKSIDEFAULTCLOCK;
typedef struct _KSCLOCKINSTANCE KSCLOCKINSTANCE, *PKSCLOCKINSTANCE;

/* The properties of the KSPROPSETID_Service set. */
typedef enum {
  KSPROPERTY_SERVICE_BUILDCACHE,
  KSPROPERTY_SERVICE_MERIT
} KSPROPERTY_SERVICE;

/* Return STATUS_SUCCESS if the device header has object create items. */
KSDDKAPI NTSTATUS NTAPI KsiQueryObjectCreateItemsPresent(
    KSDEVICE_HEADER Header);

/* The handler of KSEVENT_CLOCK_POSITION_MARK for the default clock. */
KSDDKAPI NTSTATUS NTAPI KsiDefaultClockAddMarkEvent(PIRP Irp,
    PKSEVENT_TIME_INTERVAL EventTime, PKSEVENT_ENTRY EventEntry);

/* The handlers of the KSPROPSETID_Clock properties for the default
 * clock. */
KSDDKAPI NTSTATUS NTAPI KsiPropertyDefaultClockGetTime(PIRP Irp,
    PKSPROPERTY Property, PLONGLONG Time);
KSDDKAPI NTSTATUS NTAPI KsiPropertyDefaultClockGetPhysicalTime(PIRP Irp,
    PKSPROPERTY Property, PLONGLONG Time);
KSDDKAPI NTSTATUS NTAPI KsiPropertyDefaultClockGetCorrelatedTime(PIRP Irp,
    PKSPROPERTY Property, PKSCORRELATED_TIME Time);
KSDDKAPI NTSTATUS NTAPI KsiPropertyDefaultClockGetCorrelatedPhysicalTime(
    PIRP Irp, PKSPROPERTY Property, PKSCORRELATED_TIME Time);
KSDDKAPI NTSTATUS NTAPI KsiPropertyDefaultClockGetResolution(PIRP Irp,
    PKSPROPERTY Property, PKSRESOLUTION Resolution);
KSDDKAPI NTSTATUS NTAPI KsiPropertyDefaultClockGetState(PIRP Irp,
    PKSPROPERTY Property, PKSSTATE State);
KSDDKAPI NTSTATUS NTAPI KsiPropertyDefaultClockGetFunctionTable(PIRP Irp,
    PKSPROPERTY Property, PKSCLOCK_FUNCTIONTABLE FunctionTable);

#ifdef __cplusplus
}
#endif

#endif /* _KSI_ */
