/*
 * The function macros of mingw-w64-crt's def-include/func.def.in for
 * Windows NT on the RISC processors (MIPS and PowerPC): 32-bit
 * processors that are not x86 or ARM.
 *
 * The msvcrt.dll of Windows NT 4.0 is the old msvcrt.dll, the same as
 * the i386 one. Thus the i386 lists are on (F_I386, F_X86_ANY) and the
 * list of the new msvcrt.dll (F_NON_I386) is off. The entries that only
 * x86 has (for example _CIacos) stay in the import library, but no
 * object of these processors refers to them.
 *
 * Part of clang-retro win32-sdk.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#define FUNC_DEF_IN
#define F32(x) x
#define F64(x)
#define F_X86_ANY(x) x
#define F_X86_NATIVE(x)
#define F_I386(x) x
#define F_X64(x)
#define F_ARM_NATIVE(x)
#define F_ARM_ANY(x)
#define F_ARM32(x)
#define F_ARM64(x)
#define F_NON_I386(x)
#define F_NON_X64(x) x
#define F_NON_ARM64(x) x
#define F_LD64(x) x
#define F_LD80(x)
