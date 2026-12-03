/* A Storport miniport (a storage adapter's driver, .sys) for Windows
   Server 2003 and later, whose STORPORT.SYS loads it: it registers its
   handlers with StorPortInitialize, and its find-adapter handler reads
   the adapter's registers with the XP DDK's buffer functions and finds
   no adapter. run-tests.sh builds it with winxp-ddk.cfg and -lstorport,
   and checks that it imports STORPORT.SYS. <storport.h> is included
   alone, as the DDK's samples do. */
#include <storport.h>

/* Return TRUE: the adapter needs no initialization. */
static BOOLEAN NTAPI HwInitialize(PVOID ext) {
  (void)ext;
  return TRUE;
}

/* Fail each request: no adapter is present. */
static BOOLEAN NTAPI HwStartIo(PVOID ext, PSCSI_REQUEST_BLOCK srb) {
  srb->SrbStatus = SRB_STATUS_NO_DEVICE;
  StorPortNotification(RequestComplete, ext, srb);
  return TRUE;
}

/* Read the adapter's first two registers; report that no adapter is
   present. */
static ULONG NTAPI HwFindAdapter(PVOID ext, PVOID context, PVOID bus,
                                 PCHAR args,
                                 PPORT_CONFIGURATION_INFORMATION info,
                                 PBOOLEAN again) {
  ULONG regs[2];
  PULONG base;
  (void)context, (void)bus, (void)args;
  *again = FALSE;
  if (info->NumberOfAccessRanges == 0)
    return SP_RETURN_NOT_FOUND;
  base = (PULONG)StorPortGetDeviceBase(
      ext, info->AdapterInterfaceType, info->SystemIoBusNumber,
      (*info->AccessRanges)[0].RangeStart, 8, FALSE);
  if (base == NULL)
    return SP_RETURN_NOT_FOUND;
  StorPortReadRegisterBufferUlong(base, regs, 2);
  return regs[0] == regs[1] ? SP_RETURN_NOT_FOUND : SP_RETURN_BAD_CONFIG;
}

/* Return TRUE: the bus reset is complete. */
static BOOLEAN NTAPI HwResetBus(PVOID ext, ULONG path) {
  (void)ext, (void)path;
  return TRUE;
}

/* Register the miniport with STORPORT.SYS. */
ULONG NTAPI DriverEntry(PVOID driver, PVOID path) {
  HW_INITIALIZATION_DATA init = {0};
  init.HwInitializationDataSize = sizeof init;
  init.AdapterInterfaceType = PCIBus;
  init.HwInitialize = HwInitialize;
  init.HwStartIo = HwStartIo;
  init.HwFindAdapter = HwFindAdapter;
  init.HwResetBus = HwResetBus;
  init.NumberOfAccessRanges = 1;
  init.MapBuffers = TRUE;
  return StorPortInitialize(driver, path, &init, NULL);
}
