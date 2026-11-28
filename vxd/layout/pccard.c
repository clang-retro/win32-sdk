/* The layouts of <pccard.h> as the 98 DDK's compiler lays them out (checked
   locally against the DDK; no DDK file is used). */
#define VXD_WINVER 0x040A
#include <pccard.h>
#include <stddef.h>
#ifdef __cplusplus
#define A(e) static_assert(e, #e);
#else
#define A(e) _Static_assert(e, #e);
#endif
A(sizeof(struct RequestConfiguration_s) == 17)
A(offsetof(struct RequestConfiguration_s, Socket) == 0)
A(offsetof(struct RequestConfiguration_s, Attributes) == 2)
A(offsetof(struct RequestConfiguration_s, Vcc) == 4)
A(offsetof(struct RequestConfiguration_s, Vpp1) == 5)
A(offsetof(struct RequestConfiguration_s, Vpp2) == 6)
A(offsetof(struct RequestConfiguration_s, IntType) == 7)
A(offsetof(struct RequestConfiguration_s, ConfigBase) == 8)
A(offsetof(struct RequestConfiguration_s, Status) == 12)
A(offsetof(struct RequestConfiguration_s, Pin) == 13)
A(offsetof(struct RequestConfiguration_s, Copy) == 14)
A(offsetof(struct RequestConfiguration_s, ConfigIndex) == 15)
A(offsetof(struct RequestConfiguration_s, Present) == 16)
