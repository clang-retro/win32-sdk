# Where the VxD files come from

This page tells where the VxD headers, the service list and the
prototype list get their names, numbers and layouts. These files are:

- `vxd/include/*.h`, the subsystem headers (`configmg.h`, `ifs.h`,
  `ios.h`, `ndis.h` and the others).
- `tools/vxd-services.txt`, the list of VxD services. `<vxdsvc.h>` and
  the stubs in `libvxd.a` are made from it.
- `tools/vxd-prototypes.txt`, the parameter types of the services that
  use the C calling convention.
- `vxd/layout/*.c`, the layout checks of the subsystem headers.

No file of a Microsoft DDK is in this repository. No text of a DDK header
is in these files.

## The rule

A name is in these files only if one of these sources has it:

1. Microsoft's DDK documentation:
   - the *Virtual Device Adaptation Guide* of the Windows 3.1 DDK;
   - the documents and the help file of the Windows 95 DDK;
   - the help files of the Windows 98 and Windows ME DDKs.
2. Ralf Brown's Interrupt List, release 61. Its VxD service tables give
   service numbers, and often the names of the services.
3. The public domain headers of mingw-w64. For example, these give the
   Configuration Manager return codes (`CR_*`) and the NDIS status codes.

A header also keeps a type that a documented declaration needs, for
example the type of a member of a documented structure. Of the names in
the old headers, 2,303 are documented and 80 are kept because a
documented declaration needs them. The other 1,662 names are removed.

The documentation gives names, meanings, prototypes and structures. It
almost never gives numbers. Thus the numbers come from these sources, in
this order:

1. The documentation, when it gives the number.
2. Ralf Brown's Interrupt List or mingw-w64, when they give the number.
3. The 95, 98 and ME DDKs, as interface facts. A VxD must use these
   numbers to work with Windows, so they are facts about the interface.

The layouts of the structures are also interface facts. The layout
checks in `vxd/layout/` make sure that each structure has the size and
the member offsets that the DDK compiler gives it.

## The service list

`tools/vxd-services.txt` has 1,126 lines (1,118 different services).

- Each service name is in the DDK documentation or in the Interrupt
  List. 275 services of the old list are removed because neither source
  names them. Most of them are internal or obsolete services.
- For 851 services, the number comes from the Interrupt List. For these
  services, the description in the Interrupt List agrees with the
  documented name. For example, the Interrupt List gives "set global
  timeout" for VMM service 003Ch, and the documentation names the
  service `Set_Global_Time_Out`.
- For the other 275 services, the number is an interface fact from the
  DDKs. The Interrupt List stops at Windows 95 Service Pack 1, so it does
  not have most of the services that Windows 98 and ME added. It also
  has some errors. For example, its VCOMM table does not have
  `_VCOMM_Add_Port`.
- The calling convention and the first Windows version of each service
  are interface facts from the DDKs.

## The prototype list

`tools/vxd-prototypes.txt` has the types of 169 C services. Each comes
from the DDK help:

- from the C prototype of the service, when the help gives one;
- else from the parameters of its assembler syntax, for example
  `VxDcall _VCOMM_Add_Port, <ReferenceData, <OFFSET32 PortOpen>, ...>`.
  An `OFFSET32` parameter is a pointer.

Each type is reduced to `DWORD` or `void *`. The other C services have no
prototype in the help. `<vxdsvc.h>` declares them with no parameter list.

## Empty headers

The documentation gives none of the names in `vtd.h` or `mmdevldr.h`.
These two headers are empty. They stay so that the `#include` lines of
existing code compile. The services of these devices are still in
`<vxdsvc.h>` when the documentation names them.

## How the files were checked

These checks were done on a computer that has the DDKs. They use the DDK
files only to read them. Their output is not in this repository.

- The pairs of Interrupt List numbers and documented names were compared
  with the service tables of the DDKs. Only the pairs that agree are in
  the list.
- The prototypes that come from the assembler syntax were compared with
  the number of parameters in the DDK headers. A prototype whose count
  does not agree is not in the list.
- `vxd/run-tests.sh` builds the example VxDs and the layout checks with
  the new files. All 165 tests pass.
