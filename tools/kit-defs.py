#!/usr/bin/env python3
"""Write .def lines for the imports that a sysroot does not have.

The script reads the import libraries of your own copy of a Microsoft
Win32 kit and the import libraries of a sysroot. For each DLL, it writes
the imports of the kit that the sysroot does not have, in the .def syntax
of llvm-dlltool. The script writes only names, ordinals and flags. It
keeps no file from the kit.

  python3 tools/kit-defs.py --lib KIT/LIB/I386 SYSROOT -o kit-defs.json
  python3 tools/kit-defs.py --merge a.json b.json -o all.json
"""

import argparse
import json
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ms_oldlib  # noqa: E402
from completeness import scan_libs, undecorate  # noqa: E402


def strip_imp(sym):
    """Return a symbol without the __imp_ prefix and the i386 underscore.

    The @N suffix stays, because llvm-dlltool needs it to make the
    decorated symbol of a __stdcall function."""
    if sym.startswith("__imp_"):
        sym = sym[6:]
    if sym.startswith("_") and not sym.startswith("?"):
        sym = sym[1:]
    return sym


def short_detail(m):
    """Return (DLL, raw symbol, ordinal or None, DATA flag) of a
    short-format import member, or None."""
    sig1, sig2 = struct.unpack_from("<HH", m, 0)
    if sig1 != 0 or sig2 != 0xFFFF:
        return None
    hint, ty = struct.unpack_from("<HH", m, 16)
    parts = m[20:].split(b"\0")
    sym, dll = parts[0].decode("latin1"), parts[1].decode("latin1")
    ordinal = hint if (ty >> 2) & 7 == 0 else None
    return dll.lower(), sym, ordinal, (ty & 3) != 0


def library_details(path):
    """Return {DLL: {C name: [symbol, ordinal, DATA]}} for one library."""
    d = open(path, "rb").read()
    out = {}
    if not d.startswith(b"!<arch>\n"):
        return out
    descs, pending = {}, []
    for _, name, m in ms_oldlib.members(d):
        if name in ("/", "//") or len(m) < 20:
            continue
        s = short_detail(m)
        if s:
            # The key is the C name of the raw symbol. Undecorating the
            # stripped symbol would also remove the first underscore of a
            # C name such as _chkstk.
            out.setdefault(s[0], {})[undecorate(s[1])] = [strip_imp(s[1]),
                                                          s[2], s[3]]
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
            for x, sec, cls, _ in syms:
                if sec > 0 and cls == 2 and "IMPORT_DESCRIPTOR" in x:
                    descs[x] = dll
            continue
        imps = [x for x, sec, cls, _ in syms
                if sec > 0 and cls == 2 and x.startswith("__imp_")]
        if not imps:
            continue
        refs = [x for x, sec, cls, val in syms
                if sec == 0 and val == 0 and "IMPORT_DESCRIPTOR" in x]
        code = any(secs[sec - 1][0].startswith(".text")
                   for x, sec, cls, _ in syms if sec > 0 and cls == 2)
        ordinal = None
        if ".idata$4" in sn:
            i4 = secs[sn.index(".idata$4")][1]
            if len(i4) >= 4 and struct.unpack_from("<I", i4)[0] & 0x80000000:
                ordinal = struct.unpack_from("<I", i4)[0] & 0xFFFF
        pending.append((imps, refs[0] if refs else None, ordinal, not code))
    stem = os.path.splitext(os.path.basename(path))[0].lower()
    for imps, ref, ordinal, data in pending:
        dll = descs.get(ref) or ref and ref.split("IMPORT_DESCRIPTOR_")[-1]
        dll = (dll or stem).lower()
        if "." not in dll:
            dll += ".dll"
        for x in imps:
            out.setdefault(dll, {})[undecorate(x)] = [strip_imp(x), ordinal,
                                                      data]
    return out


def main():
    """Parse the command line, then write the missing imports as JSON."""
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--lib", action="append", default=[],
                    help="a directory of the kit's .lib files")
    ap.add_argument("--merge", nargs="+", help="JSON files to merge")
    ap.add_argument("--want", help="a JSON file of {DLL: [C names]}: write "
                    "only these imports (in place of a sysroot)")
    ap.add_argument("sysroot", nargs="?")
    ap.add_argument("-o", "--output", required=True)
    a = ap.parse_args()
    out = {}
    if a.merge:
        for f in a.merge:
            for dll, names in json.load(open(f)).items():
                out.setdefault(dll, {}).update(names)
    else:
        have = scan_libs(os.path.join(a.sysroot, "lib")) if a.sysroot else {}
        want = json.load(open(a.want)) if a.want else None
        for libdir in a.lib:
            for root, _, files in os.walk(libdir):
                for f in sorted(files):
                    if not f.lower().endswith(".lib"):
                        continue
                    det = library_details(os.path.join(root, f))
                    for dll, names in det.items():
                        for n, v in names.items():
                            if want is not None and n not in want.get(dll, []):
                                continue
                            if n not in have.get(dll, set()):
                                out.setdefault(dll, {})[n] = v
    json.dump(out, open(a.output, "w"), indent=1, sort_keys=True)
    print("%s: %d DLLs, %d imports" % (a.output, len(out),
                                       sum(len(v) for v in out.values())))


if __name__ == "__main__":
    main()
