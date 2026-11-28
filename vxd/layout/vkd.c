/* The layouts of <vkd.h> as MASM lays out the 98 DDK's vkd.inc (checked
   locally against the DDK; no DDK file is used). */
#define VXD_WINVER 0x040A
#include <vkd.h>
#include <stddef.h>
#ifdef __cplusplus
#define A(e) static_assert(e, #e);
#else
#define A(e) _Static_assert(e, #e);
#endif
