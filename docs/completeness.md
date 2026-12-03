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
| Server 2003 SP1 DDK, XP (`lib/wxp/i386`, `inc/wxp`, `inc/ddk/wxp`) | 86.1% | 85.9% | 79.2% | 95.9% | 86% |

The README uses the NT 4.0 and 95 kit. It is the last complete Win32 SDK
that is in the scope of this repository, and it has the API of Windows
95, 98, ME and NT 4.0.

The XP row is for information only. It compares the `win2k-xp` sysroot
with the libraries and headers of the XP build environment of the DDK.
The `lib/wxp/i386` folder has three parts:

* The user-mode API: the libraries of the DLLs that programs use.
* The kernel-mode API: the libraries of `ntoskrnl.exe`, `hal.dll` and
  the `.sys` modules. Drivers link with them.
* The tools: the libraries of DLLs that are parts of Windows itself (the
  LSA, the directory service, the VDM, Network Monitor) or of the
  debugger and tools of the DDK. Programs and drivers do not link with
  them. We do not supply them.

`completeness.py compare --split` gives the parts:

| Part | Import libraries | Functions | Percent |
| --- | ---: | ---: | ---: |
| User mode | 195 of 196 | 16491 of 16493 | 99.9% |
| Kernel mode | 35 of 35 | 3138 of 3138 | 100.0% |
| Tools | 3 of 40 | 206 of 5389 | 3.8% |

The tools part makes the functions area of the XP row low. The headers
area is low because 50 headers of the DDK are not in the sysroot.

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

* The folders `ALPHA`, `MIPS` and `PPC`, and the header `alphaops.h`.
  They are for other processors.
* The entry points that Windows and COM call in a DLL
  (`DllGetClassObject`, `DllCanUnloadNow`, `DllRegisterServer`,
  `DllUnregisterServer`, `DllInstall`, `DllEntryPoint`, `DllInitialize`,
  `DLLInit` and `WEP`). Programs do not import them.

The script compares the C names of the functions. It removes the `__imp_`
prefix, the leading underscore and the `@N` suffix of `__stdcall` and
`__fastcall` names. It does not compare the argument sizes.

The declarations area is an approximate measure. A header declares a name
when the name is followed by `(`, when a `#define` defines the name, or
when a function typedef declares it (`MAPIINITIALIZE MAPIInitialize;`).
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

`scripts/add-imports.sh` makes an import library with `llvm-dlltool` for
each `.def` file. When `lib<name>.a` is in the sysroot, the script adds
only the imports that it does not have. When `lib<name>.a` is not in the
sysroot, the script makes it. These import libraries are new:
`liblsapi32.a`, `libpsxdll.a`, `librassapi.a`, `libsporder.a`,
`libdflayout.a` and `libdplay.a`. The XP kit adds 75 more, for example
`libframedyn.a`, `libmsasn1.a`, `libwinsta.a`, `libsamlib.a` and
`libuserenv.a`.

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
adds `#include <retro/<name>-ext.h>` at the end of `<name>.h`. It copies
each header of `include/` only if the sysroot does not have a header with
that name.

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
