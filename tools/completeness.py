#!/usr/bin/env python3
"""Measure how complete a sysroot is against a reference Win32 kit.

The script compares the headers, the import libraries and the functions of
a clang-retro sysroot with those of a Microsoft Win32 SDK or DDK. The kit
can't be redistributed, so you supply your own copy. The script keeps no
file from the kit: it writes only names and counts. docs/completeness.md
tells how to use it and what each number means.

  python3 tools/completeness.py scan --lib KIT/LIB/I386 \\
      --include KIT/INCLUDE -o ref.json
  python3 tools/completeness.py compare ref.json SYSROOT [--markdown]
"""

import argparse
import json
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ms_oldlib  # noqa: E402

HEADER_EXTS = (".h", ".hpp", ".hxx", ".inl", ".idl")
# The entry points that Windows and COM call in each DLL. Programs do not
# import them, so they are not part of the API that a sysroot must supply.
ENTRY_POINTS = {"DllCanUnloadNow", "DllGetClassObject", "DllRegisterServer",
                "DllUnregisterServer", "DllInstall", "DllEntryPoint",
                "DllInitialize", "DLLInit", "WEP", "DllMain"}
# The folders and headers of a kit that are for the Alpha, MIPS and PowerPC
# processors. They do not apply to an x86 or x64 sysroot.
OTHER_CPU_DIRS = {"alpha", "mips", "ppc"}
OTHER_CPU_HEADERS = {"alphaops.h", "ntia64.h"}
# The DLLs of the XP DDK's libraries that are parts of Windows itself
# (the LSA, the directory service, the VDM, Network Monitor, the net card
# detection DLLs) or of the DDK's debugger and tools. No program or driver
# links with them, so --split counts them apart from the API. NTVDM.EXE
# is not one of them: virtual device drivers (VDDs) link with it.
TOOL_DLLS = {
    "actdbg.dll", "apidll.dll", "basesrv.dll", "bhsupp.dll", "d3dx8d.dll",
    "dnsperf.dll", "dnsrslvr.dll", "framedyd.dll", "gapi32.dll",
    "iashlpr.dll", "logonsrv.dll", "lsasrv.dll", "lvcod32.dll", "mtxex.dll",
    "nal.dll", "ndrd.dll", "netrap.dll", "netui2.dll", "nia35det.dll",
    "nibcdet.dll", "nmapi.dll", "nmsupp.dll", "npptools.dll", "ntdsa.dll",
    "ntdsatq.dll", "ntdsetup.dll", "ntlanman.dll", "ntlanui.dll",
    "ntsdexts.dll", "parser.dll", "query.dll", "r81wdet.dll",
    "rpcdbg.dll", "samsrv.dll", "scesrv.dll", "sisbkup.dll", "tlog.dll",
    "tsec.dll", "xactsrv.dll"}
IDENT_CALL = re.compile(rb"\b([A-Za-z_][A-Za-z0-9_]*)\s*\(")
# A function declared with a function typedef: "MAPIINITIALIZE MAPIInitialize;",
# or data: "extern NTKERNELAPI PVOID MmHighestUserAddress;".
IDENT_TYPEDEF_DECL = re.compile(
    rb"^[ \t]*(?:extern[ \t]+)?(?:[A-Z][A-Z0-9_]*[ \t]+)+\*?[ \t]*"
    rb"([A-Za-z_][A-Za-z0-9_]*)[ \t]*;",
    re.M)
IDENT_DEFINE = re.compile(rb"^[ \t]*#[ \t]*define[ \t]+([A-Za-z_][A-Za-z0-9_]*)",
                          re.M)


def undecorate(sym):
    """Return the C name of an i386 or x64 import symbol.

    Remove the __imp_ prefix, the leading underscore of the i386 C
    decoration and the @N suffix of __stdcall and __fastcall. C++ names
    (they start with "?") are returned unchanged."""
    if sym.startswith("__imp_"):
        sym = sym[6:]
    if sym.startswith("?"):
        return sym
    if sym.startswith(("_", "@")):
        sym = sym[1:]
    return re.sub(r"@\d+$", "", sym)


def short_import(m):
    """Return (symbol, DLL) of a short-format import member, or None."""
    if len(m) < 20:
        return None
    sig1, sig2 = struct.unpack_from("<HH", m, 0)
    if sig1 != 0 or sig2 != 0xFFFF:
        return None
    parts = m[20:].split(b"\0")
    if len(parts) < 2:
        return None
    return parts[0].decode("latin1"), parts[1].decode("latin1")


def library_imports(path):
    """Return {DLL name in lower case: set of C names} for one library.

    The function reads the short import format (1998 and later) and the
    long format of the earlier kits. A static library gives an empty
    dictionary."""
    d = open(path, "rb").read()
    out = {}
    if not d.startswith(b"!<arch>\n"):
        return out
    descs, pending = {}, []
    for _, name, m in ms_oldlib.members(d):
        if name in ("/", "//") or len(m) < 20:
            continue
        s = short_import(m)
        if s:
            out.setdefault(s[1].lower(), set()).add(undecorate(s[0]))
            continue
        try:
            p = ms_oldlib.parse_obj(m)
        except (struct.error, IndexError, UnicodeDecodeError):
            continue
        if p is None:
            continue
        _, secs, syms = p
        sn = [x for x, _ in secs]
        if ".idata$2" in sn and ".idata$6" in sn:
            dll = ms_oldlib.cstr(secs[sn.index(".idata$6")][1])
            for s, sec, cls, _ in syms:
                if sec > 0 and cls == 2 and "IMPORT_DESCRIPTOR" in s:
                    descs[s] = dll
            continue
        imps = [s for s, sec, cls, _ in syms
                if sec > 0 and cls == 2 and s.startswith("__imp_")]
        refs = [s for s, sec, cls, val in syms
                if sec == 0 and val == 0 and "IMPORT_DESCRIPTOR" in s]
        if imps:
            pending.append((imps, refs[0] if refs else None))
    stem = os.path.splitext(os.path.basename(path))[0].lower()
    for imps, ref in pending:
        dll = descs.get(ref) or ref and ref.split("IMPORT_DESCRIPTOR_")[-1]
        dll = (dll or stem).lower()
        if "." not in dll:
            dll += ".dll"
        for s in imps:
            out.setdefault(dll, set()).add(undecorate(s))
    return out


def scan_libs(libdir):
    """Return {DLL: set of C names} for every library in a directory."""
    out = {}
    for root, dirs, files in os.walk(libdir):
        dirs[:] = [x for x in dirs if x.lower() not in OTHER_CPU_DIRS]
        for f in sorted(files):
            if not f.lower().endswith((".lib", ".a")):
                continue
            for dll, names in library_imports(os.path.join(root, f)).items():
                out.setdefault(dll, set()).update(names)
    return out


def scan_headers(incdir):
    """Return (set of header names in lower case, set of identifiers that
    are followed by "(", that a #define defines, or that a function typedef
    declares) for every header in a directory tree."""
    names, idents = set(), set()
    for root, dirs, files in os.walk(incdir):
        dirs[:] = [x for x in dirs if x.lower() not in OTHER_CPU_DIRS]
        for f in files:
            if not f.lower().endswith(HEADER_EXTS):
                continue
            if f.lower() in OTHER_CPU_HEADERS:
                continue
            names.add(f.lower())
            try:
                text = open(os.path.join(root, f), "rb").read()
            except OSError:
                continue
            idents.update(x.decode("latin1") for x in IDENT_CALL.findall(text))
            for rx in (IDENT_DEFINE, IDENT_TYPEDEF_DECL):
                idents.update(x.decode("latin1") for x in rx.findall(text))
    return names, idents


def cmd_scan(args):
    """Write the reference names of a kit (headers and imports) as JSON."""
    imports = {}
    for libdir in args.lib:
        for dll, names in scan_libs(libdir).items():
            imports.setdefault(dll, set()).update(names)
    headers, idents = set(), set()
    for incdir in args.include:
        h, i = scan_headers(incdir)
        headers |= h
        idents |= i
    declared = {n for names in imports.values() for n in names if n in idents}
    ref = {
        "name": args.name,
        "headers": sorted(headers),
        "declared": sorted(declared),
        "imports": {k: sorted(v) for k, v in sorted(imports.items())},
    }
    with open(args.output, "w") as f:
        json.dump(ref, f, indent=0, sort_keys=True)
    print("%s: %d headers, %d DLLs, %d functions" % (
        args.output, len(headers), len(imports),
        sum(len(v) for v in imports.values())))


def dll_part(dll):
    """Return the part of the API that a DLL is in: "kernel mode" for the
    kernel and its drivers, "tools" for TOOL_DLLS, else "user mode"."""
    if dll.endswith(".sys") or dll in ("ntoskrnl.exe", "hal.dll"):
        return "kernel mode"
    if dll in TOOL_DLLS:
        return "tools"
    return "user mode"


def pct(have, total):
    """Return a percentage rounded down to one decimal place."""
    return 0.0 if not total else int(1000 * have / total) / 10


def measure(ref, sysroot):
    """Compare a reference with a sysroot. Return a dictionary of areas,
    each with have and total, and a per-DLL breakdown."""
    got_imports = scan_libs(os.path.join(sysroot, "lib"))
    got_headers, idents = scan_headers(os.path.join(sysroot, "include"))
    ref_headers = set(ref["headers"])
    per_dll, f_have, f_total, d_have, d_total, missing = {}, 0, 0, 0, 0, {}
    dll_have = 0
    declared = set(ref.get("declared", []))
    for dll, names in ref["imports"].items():
        names = set(names) - ENTRY_POINTS
        got = got_imports.get(dll, set())
        have = names & got
        per_dll[dll] = (len(have), len(names))
        f_have += len(have)
        f_total += len(names)
        dll_have += bool(got)
        c = {n for n in names if n in declared}
        d_have += len(c & idents)
        d_total += len(c)
        if names - got:
            missing[dll] = sorted(names - got)
    areas = {
        "headers": (len(ref_headers & got_headers), len(ref_headers)),
        "import libraries": (dll_have, len(ref["imports"])),
        "functions": (f_have, f_total),
        "declarations": (d_have, d_total),
    }
    overall = sum(pct(h, t) for h, t in areas.values()) / len(areas)
    parts = {}
    for dll, (h, t) in per_dll.items():
        p = parts.setdefault(dll_part(dll), [0, 0, 0, 0])
        p[0] += h
        p[1] += t
        p[2] += bool(got_imports.get(dll))
        p[3] += 1
    return {"overall": int(overall), "areas": areas, "parts": parts,
            "dlls": per_dll, "missing": missing,
            "missing_headers": sorted(ref_headers - got_headers)}


def cmd_compare(args):
    """Print the completeness of a sysroot against a reference."""
    ref = json.load(open(args.reference))
    r = measure(ref, args.sysroot)
    if args.json:
        json.dump(r, sys.stdout, indent=1, sort_keys=True)
        return
    print("Reference: %s" % ref.get("name", args.reference))
    print("Completeness: %d%%" % r["overall"])
    print()
    print("| Area | Have | Reference | Percent |")
    print("| --- | ---: | ---: | ---: |")
    for area, (h, t) in r["areas"].items():
        print("| %s | %d | %d | %.1f%% |" % (area, h, t, pct(h, t)))
    if args.split:
        print()
        print("| Part | Import libraries | Functions | Percent |")
        print("| --- | ---: | ---: | ---: |")
        for part in ("user mode", "kernel mode", "tools"):
            if part in r["parts"]:
                h, t, dh, dt = r["parts"][part]
                print("| %s | %d of %d | %d of %d | %.1f%% |" % (
                    part, dh, dt, h, t, pct(h, t)))
    print()
    print("| DLL | Have | Reference | Percent |")
    print("| --- | ---: | ---: | ---: |")
    for dll, (h, t) in sorted(r["dlls"].items()):
        print("| %s | %d | %d | %.1f%% |" % (dll, h, t, pct(h, t)))
    if args.missing:
        print()
        for dll, names in sorted(r["missing"].items()):
            print("%s: %s" % (dll, " ".join(names)))
        print("headers: %s" % " ".join(r["missing_headers"]))


def main():
    """Parse the command line and run the subcommand."""
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    s = sub.add_parser("scan", help="read a kit and write its names")
    s.add_argument("--lib", action="append", required=True,
                   help="a directory of the kit's .lib files")
    s.add_argument("--include", action="append", required=True,
                   help="a directory of the kit's headers")
    s.add_argument("--name", default="", help="the name of the kit")
    s.add_argument("-o", "--output", required=True)
    s.set_defaults(func=cmd_scan)
    c = sub.add_parser("compare", help="measure a sysroot")
    c.add_argument("reference", help="the JSON file that scan wrote")
    c.add_argument("sysroot")
    c.add_argument("--json", action="store_true")
    c.add_argument("--split", action="store_true",
                   help="also give the functions of user mode, kernel "
                   "mode and the tools apart")
    c.add_argument("--missing", action="store_true",
                   help="also list the missing functions and headers")
    c.set_defaults(func=cmd_compare)
    args = ap.parse_args()
    args.func(args)


if __name__ == "__main__":
    main()
