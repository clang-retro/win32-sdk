/* The layouts of <pci.h> as the 98 DDK's compiler lays them out (checked
   locally against the DDK; no DDK file is used). */
#define VXD_WINVER 0x040A
#include <pci.h>
#include <stddef.h>
#ifdef __cplusplus
#define A(e) static_assert(e, #e);
#else
#define A(e) _Static_assert(e, #e);
#endif
A(sizeof(struct _REGS) == 24)
A(offsetof(struct _REGS, rEAX) == 0)
A(offsetof(struct _REGS, rEBX) == 4)
A(offsetof(struct _REGS, rECX) == 8)
A(offsetof(struct _REGS, rEDX) == 12)
A(offsetof(struct _REGS, rESI) == 16)
A(offsetof(struct _REGS, rEDI) == 20)
