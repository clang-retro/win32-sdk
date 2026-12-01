# Completeness

The README shows one completeness percentage. This page tells how we
calculate it and gives the result for each area.

## The result

Completeness is **91%**. The reference is the Win32 SDK for Windows NT 4.0
and Windows 95 (August 1996). The sysroot is `win9x-msvcrt` from the
nightly toolchain package of 1 December 2026.

| Reference kit | Headers | Import libraries | Functions | Declarations | Completeness |
| --- | ---: | ---: | ---: | ---: | ---: |
| Win32 SDK, NT 4.0 and 95 (August 1996) | 94.2% | 97.2% | 92.1% | 82.1% | **91%** |
| Win32 SDK, NT 3.51 (June 1995) | 91.5% | 100.0% | 96.6% | 85.6% | 93% |
| Server 2003 SP1 DDK, XP libraries (`lib/wxp/i386`, `inc/wxp`) | 89.8% | 51.6% | 63.9% | 68.9% | 68% |

The README uses the NT 4.0 and 95 kit. It is the last complete Win32 SDK
that is in the scope of this repository, and it has the API of Windows
95, 98, ME and NT 4.0.

The XP row is for information only. The `lib/wxp/i386` folder of the DDK
also has kernel-mode libraries and libraries for DDK tools. Thus the
percentage is low for the import libraries and functions.

## The areas

The script measures four areas. Each area gives a percentage. The
completeness is the mean of the four percentages, rounded down to a whole
number.

| Area | Reference item | The sysroot has the item when |
| --- | --- | --- |
| Headers | A header file of the kit (`.h`, `.hpp`, `.hxx`, `.inl`, `.idl`) | A header with the same name is in `include/` (the case of the letters is ignored) |
| Import libraries | A DLL that an import library of the kit imports from | An import library in `lib/` imports one or more functions from that DLL |
| Functions | A pair of DLL name and function name in an import library of the kit | An import library in `lib/` imports the same function from the same DLL |
| Declarations | A function name from the functions area (C names only) | A header in `include/` has the name followed by `(` |

The script compares the C names of the functions. It removes the `__imp_`
prefix, the leading underscore and the `@N` suffix of `__stdcall` and
`__fastcall` names. It does not compare the argument sizes.

The declarations area is an approximate measure. It finds the name of the
function in a prototype or in a function-like macro. It does not examine
the parameter types.

## The functions of each DLL

This table is for the NT 4.0 and 95 kit.

| DLL | Have | Reference | Percent |
| --- | ---: | ---: | ---: |
| advapi32.dll | 373 | 397 | 93.9% |
| avicap32.dll | 6 | 6 | 100.0% |
| avifil32.dll | 74 | 74 | 100.0% |
| comctl32.dll | 89 | 137 | 64.9% |
| comdlg32.dll | 23 | 24 | 95.8% |
| d3drm.dll | 21 | 21 | 100.0% |
| ddraw.dll | 7 | 19 | 36.8% |
| dplay.dll | 0 | 2 | 0.0% |
| dsound.dll | 3 | 3 | 100.0% |
| gdi32.dll | 333 | 334 | 99.7% |
| imagehlp.dll | 61 | 61 | 100.0% |
| imm32.dll | 73 | 73 | 100.0% |
| kernel32.dll | 675 | 741 | 91.0% |
| lz32.dll | 12 | 12 | 100.0% |
| mapi32.dll | 133 | 133 | 100.0% |
| mpr.dll | 68 | 76 | 89.4% |
| msacm32.dll | 44 | 44 | 100.0% |
| msvfw32.dll | 47 | 47 | 100.0% |
| mswsock.dll | 26 | 26 | 100.0% |
| ole32.dll | 250 | 255 | 98.0% |
| oleaut32.dll | 285 | 285 | 100.0% |
| oledlg.dll | 23 | 23 | 100.0% |
| olepro32.dll | 7 | 7 | 100.0% |
| rasapi32.dll | 73 | 73 | 100.0% |
| rpcns4.dll | 58 | 58 | 100.0% |
| rpcrt4.dll | 386 | 419 | 92.1% |
| setupapi.dll | 214 | 257 | 83.2% |
| shell32.dll | 206 | 350 | 58.8% |
| user32.dll | 559 | 559 | 100.0% |
| version.dll | 14 | 14 | 100.0% |
| winmm.dll | 194 | 197 | 98.4% |
| winspool.drv | 136 | 139 | 97.8% |
| winstrm.dll | 7 | 7 | 100.0% |
| wintrust.dll | 1 | 3 | 33.3% |
| ws2_32.dll | 104 | 105 | 99.0% |
| wsock32.dll | 72 | 75 | 96.0% |

## The main gaps

* `kernel32.dll`: the Windows 95 thunk functions (`QT_Thunk`, `FT_Thunk`,
  `FT_Exit*`, `MapSL`, `MapLS`, `SMapLS*`, `ThunkConnect32` and others)
  are not in the import library.
* `shell32.dll` and `comctl32.dll`: the kit exports many functions that
  Microsoft did not document (`FileMenu_*`, `Path*` without `A` or `W`,
  the `Str*` and MRU functions of `comctl32.dll`).
* `setupapi.dll`: the internal helper functions of the 1996 kit
  (`StringTable*`, `pSetup*` and others) are not in the import library.
* `ddraw.dll`, `dplay.dll` and `wintrust.dll`: the first DirectDraw and
  DirectPlay exports, and the 1996 WinTrust functions, are not available.
* `advapi32.dll`: the provider-independent access functions of NT 4.0
  (`GrantAccessRights*`, `SetAccessRights*` and others) are not available.
* Headers: 13 headers of the NT 4.0 and 95 kit are not available. Most of
  them are for the Alpha, MIPS and PowerPC processors, or for old NetDDE
  and LAN Manager APIs.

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
       --lib "$K/LIB/I386" --include "$K/INCLUDE" -o nt40.json
   ```

3. Unpack a sysroot from the toolchain package, for example
   `clang-retro-sysroot-win9x-msvcrt.tar.xz`.
4. Compare the sysroot with the names:

   ```sh
   python3 tools/completeness.py compare nt40.json win9x-msvcrt
   ```

The script prints the completeness, the table of areas and the table of
DLLs. Add `--missing` to also list each missing function and header. Add
`--json` to get the result as JSON.

For the NT 3.51 kit, use `"3.51 SDK/sdk/MSTOOLS"`. For the XP row, use
`--lib WINDDK/lib/wxp/i386 --include WINDDK/inc/wxp` from the Server 2003
SP1 DDK.

When you change the sysroots, measure again. Then update this page and
the percentage in the README.
