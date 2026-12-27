# Completeness

The README shows one completeness percentage. This page tells how we
calculate it, gives the result for each area and tells what we add to
mingw-w64 to get it.

## The result

Completeness is **100%**. The reference is the Win32 SDK for Windows NT 4.0
and Windows 95 (August 1996). The sysroot is `win9x-msvcrt`, made by
`build-sysroot.sh` from this repository.

| Reference kit | Headers | Import libraries | Functions | Declarations | Completeness |
| --- | ---: | ---: | ---: | ---: | ---: |
| Win32 SDK, NT 4.0 and 95 (August 1996) | 100.0% | 100.0% | 100.0% | 100.0% | **100%** |
| Win32 SDK, NT 3.51 (June 1995) | 100.0% | 100.0% | 100.0% | 100.0% | 100% |
| Server 2003 SP1 DDK, XP (`lib/wxp/i386`, `inc/wxp`, `inc/ddk/wxp`) | 98.6% | 86.3% | 79.9% | 99.9% | 91% |

The README uses the NT 4.0 and 95 kit. It is the last complete Win32 SDK
that is in the scope of this repository, and it has the API of Windows
95, 98, ME and NT 4.0.

The XP row is for information only. It compares the `win2k-xp` sysroot
with the libraries and headers of the XP build environment of the DDK.
The `lib/wxp/i386` folder has three parts:

* The user-mode API: the libraries of the DLLs that programs use, and of
  `ntvdm.exe`. Virtual device drivers (VDDs) link with `ntvdm.exe`.
* The kernel-mode API: the libraries of `ntoskrnl.exe`, `hal.dll` and
  the `.sys` modules. Drivers link with them.
* The tools: the libraries of DLLs that are parts of Windows itself (the
  LSA, the directory service, Network Monitor) or of the
  debugger and tools of the DDK. Programs and drivers do not link with
  them. We do not supply them.

`completeness.py compare --split` gives the parts:

| Part | Import libraries | Functions | Percent |
| --- | ---: | ---: | ---: |
| User mode | 196 of 197 | 16653 of 16655 | 99.9% |
| Kernel mode | 35 of 35 | 3138 of 3138 | 100.0% |
| Tools | 3 of 39 | 206 of 5227 | 3.9% |

The tools part makes the functions area of the XP row low. Five headers
of the DDK are not in the sysroot (refer to [The gaps](#the-gaps)).

## The areas

The script measures four areas. Each area gives a percentage. The
completeness is the mean of the four percentages, rounded down to a whole
number.

| Area | Reference item | The sysroot has the item when |
| --- | --- | --- |
| Headers | A header file of the kit (`.h`, `.hpp`, `.hxx`, `.inl`, `.idl`) | A header with the same name is in `include/` (the case of the letters is ignored) |
| Import libraries | A DLL that an import library of the kit imports from | An import library in `lib/` imports one or more functions from that DLL |
| Functions | A pair of DLL name and function name in an import library of the kit | An import library in `lib/` imports the same function from the same DLL |
| Declarations | A function of the functions area that a header of the kit declares | A header in `include/` declares the same name |

The script reads all the folders under the `LIB` and `INCLUDE` folders of
the kit. It does not read these items:

* The folders `ALPHA`, `MIPS` and `PPC`, and the headers `alphaops.h`
  and `ntia64.h`. They are for other processors.
* The entry points that Windows and COM call in a DLL
  (`DllGetClassObject`, `DllCanUnloadNow`, `DllRegisterServer`,
  `DllUnregisterServer`, `DllInstall`, `DllEntryPoint`, `DllInitialize`,
  `DLLInit` and `WEP`). Programs do not import them.

The script compares the C names of the functions. It removes the `__imp_`
prefix, the leading underscore and the `@N` suffix of `__stdcall` and
`__fastcall` names. It does not compare the argument sizes.

The declarations area is an approximate measure. A header declares a name
when the name is followed by `(`, when a `#define` defines the name, or
when a function typedef declares it (`MAPIINITIALIZE MAPIInitialize;`),
or when a data declaration declares it
(`extern NTKERNELAPI PVOID MmHighestUserAddress;`).
The area counts only the functions that the headers of the kit declare.
Many exports of the kits have no declaration, because Microsoft did not
document them.

## The functions of each DLL

This table is for the NT 4.0 and 95 kit.

| DLL | Have | Reference | Percent |
| --- | ---: | ---: | ---: |
| advapi32.dll | 397 | 397 | 100.0% |
| avicap32.dll | 6 | 6 | 100.0% |
| avifil32.dll | 74 | 74 | 100.0% |
| cap.dll | 4 | 4 | 100.0% |
| comctl32.dll | 137 | 137 | 100.0% |
| comdlg32.dll | 24 | 24 | 100.0% |
| d3drm.dll | 21 | 21 | 100.0% |
| ddraw.dll | 17 | 17 | 100.0% |
| dflayout.dll | 1 | 1 | 100.0% |
| dlcapi.dll | 3 | 3 | 100.0% |
| dplay.dll | 2 | 2 | 100.0% |
| dsound.dll | 3 | 3 | 100.0% |
| gdi32.dll | 342 | 342 | 100.0% |
| glu32.dll | 52 | 52 | 100.0% |
| imagehlp.dll | 61 | 61 | 100.0% |
| imm32.dll | 73 | 73 | 100.0% |
| kernel32.dll | 753 | 753 | 100.0% |
| loadperf.dll | 4 | 4 | 100.0% |
| lsapi32.dll | 10 | 10 | 100.0% |
| lz32.dll | 12 | 12 | 100.0% |
| mapi32.dll | 133 | 133 | 100.0% |
| mfcuia32.dll | 10 | 10 | 100.0% |
| mgmtapi.dll | 9 | 9 | 100.0% |
| mpr.dll | 76 | 76 | 100.0% |
| msacm32.dll | 44 | 44 | 100.0% |
| msvfw32.dll | 47 | 47 | 100.0% |
| mswsock.dll | 26 | 26 | 100.0% |
| nddeapi.dll | 28 | 28 | 100.0% |
| netapi32.dll | 273 | 273 | 100.0% |
| ole32.dll | 255 | 255 | 100.0% |
| oleaut32.dll | 285 | 285 | 100.0% |
| oledlg.dll | 23 | 23 | 100.0% |
| olepro32.dll | 7 | 7 | 100.0% |
| opengl32.dll | 367 | 367 | 100.0% |
| pdh.dll | 46 | 46 | 100.0% |
| penwin32.dll | 103 | 103 | 100.0% |
| pkpd32.dll | 34 | 34 | 100.0% |
| rasapi32.dll | 73 | 73 | 100.0% |
| rasdlg.dll | 10 | 10 | 100.0% |
| rassapi.dll | 14 | 14 | 100.0% |
| rpcns4.dll | 58 | 58 | 100.0% |
| rpcrt4.dll | 419 | 419 | 100.0% |
| setupapi.dll | 257 | 257 | 100.0% |
| shell32.dll | 350 | 350 | 100.0% |
| snmpapi.dll | 38 | 38 | 100.0% |
| sporder.dll | 1 | 1 | 100.0% |
| svrapi.dll | 20 | 20 | 100.0% |
| user32.dll | 570 | 570 | 100.0% |
| vdmdbg.dll | 19 | 19 | 100.0% |
| version.dll | 14 | 14 | 100.0% |
| win32spl.dll | 3 | 3 | 100.0% |
| winmm.dll | 197 | 197 | 100.0% |
| winspool.drv | 139 | 139 | 100.0% |
| winstrm.dll | 7 | 7 | 100.0% |
| wintrust.dll | 3 | 3 | 100.0% |
| wow32.dll | 17 | 17 | 100.0% |
| ws2_32.dll | 104 | 104 | 100.0% |
| wsock32.dll | 74 | 74 | 100.0% |
| wst.dll | 1 | 1 | 100.0% |

## The gaps

The NT 4.0 and 95 kit and the NT 3.51 kit have no gaps (measured on
2026-12-02).

The import libraries `libddraw.a` and `libdplay.a` let a program link to
the `ddraw.dll` and `dplay.dll` of Windows. The
[softgfx](https://github.com/clang-retro/softgfx) repository supplies a
DirectDraw and DirectPlay implementation for systems that do not have
DirectX.

The XP kit has these gaps in user mode and kernel mode (measured on
2026-12-03):

* `dpnlobby.dll`: one import. mingw-w64's `libdpnlobby.a` has a bad DLL
  name, thus `add-imports.sh` cannot add to it.
* `ntdll.dll`: `_chkstk`. The import would have the symbol `__chkstk` of
  compiler-rt's builtins. Thus we do not add it.

These five headers of the XP kit are not in the sysroot:

| Header | Reason |
| --- | --- |
| `wbemtime.h` | The C++ classes `WBEMTime` and `WBEMTimeSpan` of `framedyn.dll`. The DLL exports them with the C++ names of the Microsoft compiler. Code that our compilers make cannot link with these names. |
| `wiautil.h` | The functions of `wiautil.lib`, a static library of the DDK. We cannot supply this library. |
| `mcdrv.h` | The OpenGL mini client driver (MCD) interface of display drivers of Windows NT 4.0 and 2000. The published documentation does not give all the structures. |
| `dx95type.h` | The names of the Windows 95 DirectDraw HAL types for drivers that Windows NT and Windows 95 share. The published documentation does not give these names. |
| `hbapiwmi.h` | The WMI classes of Fibre Channel host bus adapters. The WMI compiler makes this file from the MOF file of the DDK. The published documentation does not give all the data IDs. |

## What we add to mingw-w64

mingw-w64 does not have all the exports and declarations of the 1995 and
1996 kits. `build-sysroot.sh` adds them to each 32-bit sysroot. All of
these files are our own work. They have names, ordinals and declarations
only, and no file from a Microsoft kit.

| Files | Contents | Script that adds them |
| --- | --- | --- |
| `defs/lib32/*.def` | The user-mode imports that mingw-w64's import libraries do not have, in the `.def` syntax of `llvm-dlltool` | `scripts/add-imports.sh` |
| `defs/ddk32/*.def` | The kernel-mode imports (`ntoskrnl.exe`, `hal.dll`, the `.sys` modules) that mingw-w64 does not have, for drivers | `scripts/add-imports.sh` with `DEFS=defs/ddk32` |
| `include/retro/<name>-ext.h` | The declarations that mingw-w64's `<name>.h` does not have | `scripts/fix-api-headers.sh` |
| `include/*.h` | The headers that mingw-w64 does not have | `scripts/fix-api-headers.sh` |
| `include/retro/ddk/<name>-ext.h` | The declarations that mingw-w64's `ddk/<name>.h` does not have | `scripts/fix-api-headers.sh` |
| `kernel/include/*.h` | The DDK headers that mingw-w64 does not have | `scripts/fix-ddk-headers.sh` |

`scripts/add-imports.sh` makes an import library with `llvm-dlltool` for
each `.def` file. When `lib<name>.a` is in the sysroot, the script adds
only the imports that it does not have. When `lib<name>.a` is not in the
sysroot, the script makes it. These import libraries are new:
`liblsapi32.a`, `libpsxdll.a`, `librassapi.a`, `libsporder.a`,
`libdflayout.a` and `libdplay.a`. The XP kit adds 76 more, for example
`libframedyn.a`, `libmsasn1.a`, `libwinsta.a`, `libsamlib.a`,
`libuserenv.a` and `libntvdm.a`.

`build-sysroot.sh` adds `defs/ddk32` only to the `win2k-xp` and
`win-vista` sysroots. The drivers of `win2000-ddk.cfg`, `winxp-ddk.cfg`
and the 32-bit Vista, 7 and 10 config files use these sysroots. The
`win9x-msvcrt` sysroot keeps its own `libportcls.a`, `libstream.a` and
the other libraries of Windows 98 and ME ([Drivers](drivers.md)). These
libraries have the exports of 98 and ME only. The new kernel-mode
libraries are, for example, `libportcls.a`, `libstorport.a`,
`libstream.a`, `libstreams.a`, `libtcpip.a`, `libsmclib.a`,
`libbdasup.a` and `libtape.a`.

`scripts/fix-api-headers.sh` copies `include/retro/` into the sysroot and
adds `#include <retro/<name>-ext.h>` at the end of `<name>.h`, and
`#include <retro/ddk/<name>-ext.h>` at the end of `ddk/<name>.h`. It
copies each header of `include/` only if the sysroot does not have a
header with that name.

These headers of the XP DDK are new in `include/`:

| Header | Contents | Link with |
| --- | --- | --- |
| `nt_vdd.h`, `vddsvc.h` | The services of `ntvdm.exe` for virtual device drivers: I/O, memory and user hooks, DMA, the registers of the 16-bit processor | `-lntvdm` |
| `ntregapi.h` | The native registry functions of `ntdll.dll` (`NtCreateKey`, `NtQueryValueKey` ...) and their information classes | `-lntdll` |
| `immdev.h` | The input context of `imm32.dll` for input method editors, and the functions that an IME exports | `-limm32` |
| `winppi.h` | The EMF spool file functions of `gdi32.dll` for print processors | `-lgdi32` |
| `nspapip.h` | `NPLoadNameSpaces`, the entry point of an old name space provider | `-lwsock32` |
| `wiamindr.h`, `wiamdef.h` | The WIA minidriver interfaces and the WIA service functions (`wias*`) | `-lwiaservc` |
| `stiusd.h` | `IStiUSD` and `IStiDeviceControl`, for still image user-mode drivers | |
| `msacmdrv.h` | The `ACMDM_*` messages and structures of audio compression manager drivers | |
| `kbd.h` | The tables of a keyboard layout DLL (`KBDTABLES`, the scan code to virtual key tables, the `T00`...`T7F` and `X*` names) | |
| `printoem.h`, `prcomoem.h`, `minidrv.h`, `pdrvver.h` | The plug-ins of the Unidrv and PScript5 printer drivers: structures, the COM interfaces (`IPrintOemUI`, `IPrintOemUni`, `IPrintOemPS` ...), the version resource of a driver | |
| `oemupgex.h` | The upgrade DLL of a network component | |
| `sffdisk.h` | The I/O control codes of `sffdisk.sys` (SD and MMC cards) | |
| `ntddft2.h`, `fttypes.h`, `ntdskreg.h` | The fault tolerant disks of `ftdisk.sys` and the disk registry of Windows NT 4.0 | |
| `gameport.h` | The game port bus driver (`gameenum.sys`) | |
| `ddkernel.h`, `ddkmapi.h` | The DirectDraw kernel-mode handles and `DxApi`, for video capture drivers | `-ldxapi` |
| `msviddrv.h`, `vfwext.h` | Video for Windows capture drivers, and the property page DLL of WDM capture devices | |
| `wiamicro.h`, `wiacammc.h`, `ptpusd.h`, `wiatwcmp.h`, `wiaintfc.h` | WIA scanner and camera microdrivers, the PTP camera escapes, the TWAIN pass-through and the device interface of still image devices | |
| `ntmsv1_0.h` | The protocol messages of the MSV1_0 (NTLM) authentication package | `-lsecur32` |
| `isvbop.h` | The BOP instructions of 16-bit programs that call a VDD | |
| `warning.h` | The short names of the SEH keywords (`try`, `except` ...). Compile with `-fms-extensions` to use them | |
| `provexce.h` | The C++ exception classes of the WMI provider framework | |
| `winbase.inl`, `winuser.inl` | The isolation-aware wrappers (`ISOLATION_AWARE_ENABLED`). `<winbase.h>` and `<winuser.h>` include them | |

`kernel/include` has `ksi.h` (the default clock helpers of `ks.sys`,
`-lks`), `ipfirewall.h` (the firewall hook of `tcpip.sys`, `-ltcpip`),
`sddef.h`, `ntddsd.h` and `sffprtcl.h` (SD cards and `sdbus.sys`),
`mf.h` (the multifunction driver `mf.sys`), `i2cgpio.h` (the I2C and
GPIO interfaces of video miniports) and `dmusprop.h` (the DirectMusic
synthesizer properties). The `@N` suffix of each function of these headers is the same
as the suffix in the import library of the kit.

The `@N` suffix of each import is the suffix that our declaration gives.
When a function has no declaration, the suffix is the one of the kit.
Some exports of the kits are imported by ordinal. The `.def` files keep
the ordinal and the `NONAME` flag for them.

Notes:

* The functions of `<lmchdev.h>` (`NetCharDev*` and `NetHandle*`) are not
  exported by Windows NT 4.0 and later. The header declares them, but no
  import library has them.
* The old iostream headers of the NT 3.51 kit (`<iostream.h>`,
  `<iomanip.h>`, `<streamb.h>`, `<strstrea.h>` and `<stdiostr.h>`) use
  the standard C++ library. They put the standard names in the global
  namespace. The classes are the standard classes, thus their behavior
  can be different from the classes of 1995.
* `libpsxdll.a` is for programs of the POSIX subsystem of Windows NT.
  Do not link it with a Win32 program.
* `libdplay.a` and `<dplay.h>` have `DirectPlayEnumerate`, the function
  of DirectX 1 and 2. It gets the ANSI names of the service providers.
  Later versions of DirectX also have `DirectPlayEnumerateA` and
  `DirectPlayEnumerateW`.
* `<ddraw.h>` declares `AcquireDDThreadLock` and `ReleaseDDThreadLock`.
  `<dmemmgr.h>` declares the `VidMem*` functions. `libddraw.a` imports
  them and the `DDHAL32_VidMem*` functions of display drivers.

## How to measure again

Microsoft's kits cannot be redistributed. Thus you must supply your own
copy of the kit. The script keeps no file from the kit. It writes only
names and counts.

1. Expand the kit. For the 1996 kit, use the tree that `expand -r` makes
   (refer to [Microsoft's SDKs and DDKs](ms-sdks.md)).
2. Read the names from the kit:

   ```sh
   K="4.0 W95 SDK (expanded)/sdk/MSTOOLS"
   python3 tools/completeness.py scan --name "Win32 SDK, NT 4.0 and 95" \
       --lib "$K/LIB" --include "$K/INCLUDE" -o nt40.json
   ```

3. Build a sysroot, or unpack one from the toolchain package, for example
   `clang-retro-sysroot-win9x-msvcrt.tar.xz`.
4. Compare the sysroot with the names:

   ```sh
   python3 tools/completeness.py compare nt40.json win9x-msvcrt
   ```

The script prints the completeness, the table of areas and the table of
DLLs. Add `--missing` to also list each missing function and header. Add
`--json` to get the result as JSON.

For the NT 3.51 kit, use `"3.51 SDK/sdk/MSTOOLS"`. For the XP row, use
`--lib WINDDK/lib/wxp/i386 --include WINDDK/inc/wxp --include
WINDDK/inc/ddk/wxp` from the Server 2003 SP1 DDK, and compare with the
`win2k-xp` sysroot. Add `--split` to get the user-mode, kernel-mode and
tools parts.

When you change the sysroots, measure again. Then update this page and
the percentage in the README.

## How to add missing imports

`tools/kit-defs.py` writes the imports of a kit that a sysroot does not
have, with their decorated names, ordinals and `DATA` flags:

```sh
python3 tools/kit-defs.py --lib "$K/LIB" win9x-msvcrt -o missing.json
```

Add `--want FILE` to write only the imports of a JSON file of
`{DLL: [C names]}`, for example the `missing` list of `completeness.py
compare --json`.

Write the imports into `defs/lib32/<name>.def`. Write the imports of the
kernel and its `.sys` modules into `defs/ddk32/<name>.def`. Give each function the
`@N` suffix that its declaration in our headers gives. Then build the
sysroot again and measure again.

## How to check a new header

Write each header from the published documentation of the API. Then do
these checks:

1. Compile a reference to each function. Compare the `@N` suffix of each
   `__stdcall` import with the import library of the kit.
2. Compare the members of each structure and enumeration with the kit.
   `tools/kit-fields.py` reads the names of the members and the values of
   the enumerators from your copy of the kit. It keeps no other text:

   ```sh
   W=WINDDK/inc
   python3 tools/kit-fields.py scan "$W/wxp;$W/ddk/wxp" nt_vdd.h,ksi.h \
       -o fields.json
   python3 tools/kit-fields.py compare fields.json include/nt_vdd.h \
       kernel/include/ksi.h
   ```

   The script prints each structure, enumeration or constant that is
   different, and each structure or enumeration that is missing. Add
   `--defines` to also list the constants that our header does not
   define. A different order of the members is an ABI error.

The headers of this repository pass these checks, with these exceptions:

* `ksi.h`: `KSIDEFAULTCLOCK` and `KSCLOCKINSTANCE` have no members. They
  are internal to `ks.sys`, and a driver uses only pointers to them.
* `ntregapi.h`: the information classes also have a `Max...` value at
  the end, as in `<wdm.h>`.
* `immdev.h`: the structures of `<imm.h>` come from mingw-w64's
  `<imm.h>`. `IMEPENDATA` is not defined.
* Some constants that the published documentation does not give are not
  defined, for example the `DEST_*` values of `ipfirewall.h` and the
  `WIALOG_*` values of `wiamdef.h`.
