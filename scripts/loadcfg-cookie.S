/*
 * The load config of mingw-w64 (crt/loadcfg.S) with a security cookie.
 *
 * Windows 8.1 and later do not load a program or DLL with subsystem
 * version 6.3 or higher when its load config has no SecurityCookie, or
 * when the cookie does not hold the default value. The error is 0xC000007B
 * (STATUS_INVALID_IMAGE_FORMAT). mingw-w64 sets SecurityCookie to 0. The
 * loader puts a random value in the cookie before the program starts.
 * Refs: https://sourceforge.net/p/mingw-w64/bugs/968/ and
 * https://learn.microsoft.com/en-us/cpp/build/reference/gs-buffer-security-check
 *
 * Assemble with -I MINGW_SRC/mingw-w64-crt/crt.
 */
#define HAS_GS_SECURITY_COOKIE
#include "loadcfg.S"

	.data
	.globl	SYM(__security_cookie)
	.balign	ALIGN
SYM(__security_cookie):
#if defined(__x86_64__) || defined(__aarch64__)
	PTR	0x00002B992DDFA232 /* DEFAULT_SECURITY_COOKIE, 64-bit */
#else
	PTR	0xBB40E64E /* DEFAULT_SECURITY_COOKIE, 32-bit */
#endif
