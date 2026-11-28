/* The layouts of <ios.h> as the 98 DDK's compiler lays them out (checked
   locally against the DDK; no DDK file is used). */
#define VXD_WINVER 0x040A
#include <ios.h>
#include <stddef.h>
#ifdef __cplusplus
#define A(e) static_assert(e, #e);
#else
#define A(e) _Static_assert(e, #e);
#endif
