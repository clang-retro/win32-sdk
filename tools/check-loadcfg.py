#!/usr/bin/env python3
"""Check the security cookie in the load config of Windows programs.

    check-loadcfg.py FILE.exe|FILE.dll ...

Windows 8.1 and later do not load a program or DLL with subsystem version
6.3 or higher when its load config is smaller than 0x70 bytes, has no
SecurityCookie, or when the cookie does not hold the default value
(0xBB40E64E for 32-bit, 0x00002B992DDFA232 for 64-bit). The error is
0xC000007B (STATUS_INVALID_IMAGE_FORMAT). Refs:
https://sourceforge.net/p/mingw-w64/bugs/968/ and
https://learn.microsoft.com/en-us/windows/win32/api/winnt/ns-winnt-image_load_config_directory32

The check is an error for these files. For files with an older subsystem
version, a cookie that is present must hold the default value. Native
(kernel-mode) images are not checked. Exit status 1 shows an error.
"""
import struct
import sys

DEFAULT_COOKIE = {False: 0xBB40E64E, True: 0x00002B992DDFA232}
LOAD_CONFIG_DIR = 10
SUBSYSTEM_NATIVE = 1


class PE:
    """The headers of a PE file that the check reads.

    path: the file to read.
    """

    def __init__(self, path):
        self.data = open(path, "rb").read()
        d = self.data
        pe = struct.unpack_from("<I", d, 0x3C)[0]
        if d[pe:pe + 4] != b"PE\0\0":
            raise ValueError("not a PE file")
        nsec, = struct.unpack_from("<H", d, pe + 6)
        optsize, = struct.unpack_from("<H", d, pe + 20)
        opt = pe + 24
        self.is64 = struct.unpack_from("<H", d, opt)[0] == 0x20B
        # PE32 has BaseOfData before ImageBase; PE32+ has a 64-bit ImageBase.
        self.base = self.read_ptr(opt + 24) if self.is64 else \
            struct.unpack_from("<I", d, opt + 28)[0]
        self.subsystem_version = struct.unpack_from("<HH", d, opt + 48)
        self.subsystem, = struct.unpack_from("<H", d, opt + 68)
        ddir = opt + (112 if self.is64 else 96)
        self.loadcfg_rva, self.loadcfg_size = struct.unpack_from(
            "<II", d, ddir + LOAD_CONFIG_DIR * 8)
        self.sections = [struct.unpack_from("<8xIIII", d, opt + optsize + i * 40)
                         for i in range(nsec)]

    def read_ptr(self, offset):
        """Read a pointer-size value.

        offset: the file offset of the value.
        """
        return struct.unpack_from("<Q" if self.is64 else "<I",
                                  self.data, offset)[0]

    def offset(self, rva):
        """Return the file offset of an RVA, or None when no section has data there.

        rva: the relative virtual address.
        """
        for vsize, va, rawsize, rawptr in self.sections:
            if va <= rva < va + min(vsize or rawsize, rawsize):
                return rawptr + rva - va
        return None


def check(path):
    """Check one file and return a list of errors.

    path: the PE file to check.
    """
    pe = PE(path)
    if pe.subsystem == SUBSYSTEM_NATIVE:
        return []
    required = pe.subsystem_version >= (6, 3)
    version = "%d.%d" % pe.subsystem_version
    if not pe.loadcfg_rva:
        return ["no load config (subsystem %s)" % version] if required else []
    o = pe.offset(pe.loadcfg_rva)
    if o is None:
        return ["the load config is not in the file"]
    size = struct.unpack_from("<I", pe.data, o)[0]
    # SecurityCookie is after 15 fields of 4 bytes and 7 pointers (32-bit:
    # offset 0x3C, 64-bit: offset 0x58).
    cookie_va = pe.read_ptr(o + (0x58 if pe.is64 else 0x3C)) \
        if size >= 0x40 else 0
    errors = []
    if required and size < 0x70:
        errors.append("load config size 0x%X is smaller than 0x70" % size)
    if not cookie_va:
        if required:
            errors.append("no SecurityCookie (subsystem %s)" % version)
        return errors
    co = pe.offset(cookie_va - pe.base)
    value = None if co is None else pe.read_ptr(co)
    if value != DEFAULT_COOKIE[pe.is64]:
        errors.append("the cookie at 0x%X is %s, not 0x%X" % (
            cookie_va, "missing" if value is None else "0x%X" % value,
            DEFAULT_COOKIE[pe.is64]))
    return errors


def main():
    """Check each file named on the command line."""
    if len(sys.argv) < 2:
        sys.exit(__doc__.split("\n\n")[1])
    status = 0
    for path in sys.argv[1:]:
        try:
            errors = check(path)
        except (OSError, ValueError, struct.error) as e:
            errors = [str(e)]
        for e in errors:
            print("%s: error: %s" % (path, e))
        if errors:
            status = 1
        else:
            print("%s: OK" % path)
    sys.exit(status)


if __name__ == "__main__":
    main()
