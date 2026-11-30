# License

Copyright (C) clang-retro contributors.

The clang-retro Win32 SDK is free software under the GNU Affero General Public
License, version 3 only (`AGPL-3.0-only`); the full text is in
[LICENSE](../LICENSE). If you distribute a program built with it, or let
people use a modified version over a network, you must offer the
program's complete source under the same license.

The driver headers written from Microsoft's documentation (`1394.h`,
`dxmini.h`, `hdaudio.h`, `hidport.h` and part of `d3dnthal.h`), the
Windows 9x SCSI miniport headers (`miniport.h`, `scsi.h`) and all of the
VxD files (`vxd.h`, the subsystem headers, `vxdsvc.h`, `libvxd.a` and the
service lists) are under the Apache License 2.0 with LLVM Exceptions
(`Apache-2.0 WITH LLVM-exception`), the licence of LLVM. The text is in
[LICENSE-Apache-2.0-WITH-LLVM-exception.txt](../LICENSE-Apache-2.0-WITH-LLVM-exception.txt).
[NOTICE.md](../NOTICE.md) tells which file has which licence.

The sysroots it builds also hold mingw-w64, LLVM, picolibc and
libunicows, each under its own license; [NOTICE.md](../NOTICE.md) lists
them.

Each contributor keeps the copyright in their own work and contributes
it under the same license; see [CONTRIBUTING.md](../CONTRIBUTING.md).
