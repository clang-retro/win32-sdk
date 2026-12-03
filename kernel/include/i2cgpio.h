/*
 * <i2cgpio.h>: the I2C and GPIO interfaces that a video miniport driver
 * gives to the stream class drivers of video capture and TV tuner
 * devices on the same board. The client gets the interface with
 * IRP_MN_QUERY_INTERFACE.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-ddk-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef __I2CGPIO_H__
#define __I2CGPIO_H__

#ifdef __cplusplus
extern "C" {
#endif

/* The interface IDs. Include <wdm.h> (or <ntddk.h>) before this file. */
DEFINE_GUID(GUID_I2C_INTERFACE, 0x02295e86, 0xbb3f, 0x11d0, 0x80, 0xce, 0x00, 0x20, 0xaf, 0xf7, 0x49, 0x1e);
DEFINE_GUID(GUID_GPIO_INTERFACE, 0x02295e87, 0xbb3f, 0x11d0, 0x80, 0xce, 0x00, 0x20, 0xaf, 0xf7, 0x49, 0x1e);
DEFINE_GUID(GUID_COPYPROTECTION_INTERFACE, 0x02295e88, 0xbb3f, 0x11d0, 0x80, 0xce, 0x00, 0x20, 0xaf, 0xf7, 0x49, 0x1e);

/* Kernel mode code does not have the Win32 types. */
#ifndef BYTE
#define BYTE UCHAR
#endif
#ifndef DWORD
#define DWORD ULONG
#endif
#ifndef STDMETHODCALLTYPE
#define STDMETHODCALLTYPE __stdcall
#endif

/* The commands of I2CControl. */
#define I2C_COMMAND_NULL   0x0000
#define I2C_COMMAND_READ   0x0001
#define I2C_COMMAND_WRITE  0x0002
#define I2C_COMMAND_STATUS 0x0004
#define I2C_COMMAND_RESET  0x0008

/* The flags of I2CControl. */
#define I2C_FLAGS_START        0x0001 /* send START and the address */
#define I2C_FLAGS_STOP         0x0002 /* send STOP */
#define I2C_FLAGS_DATACHAINING 0x0004 /* send STOP, START and address */
#define I2C_FLAGS_ACK          0x0010 /* acknowledge the byte */

/* The status values of I2CControl. */
#define I2C_STATUS_NOERROR 0x0000
#define I2C_STATUS_BUSY    0x0001
#define I2C_STATUS_ERROR   0x0002

/* One I2C operation. */
typedef struct _I2CControl {
  ULONG Command;
  DWORD dwCookie;
  BYTE Data;
  BYTE Reserved[3];
  ULONG Flags;
  ULONG Status;
  ULONG ClockRate;
} I2CControl, *PI2CControl;

/* Opens (or closes) the I2C bus for exclusive access. */
typedef NTSTATUS (STDMETHODCALLTYPE *I2COPEN)(PDEVICE_OBJECT, ULONG,
                                              PI2CControl);
/* Does one I2C operation. */
typedef NTSTATUS (STDMETHODCALLTYPE *I2CACCESS)(PDEVICE_OBJECT,
                                                PI2CControl);

/* The I2C interface. */
typedef struct {
  INTERFACE _vddInterface;
  I2COPEN i2cOpen;
  I2CACCESS i2cAccess;
} I2CINTERFACE;

/* The commands of GPIOControl. GPIO_COMMAND_OPEN is the older name of
 * the query command. */
#define GPIO_COMMAND_QUERY        0x0001
#define GPIO_COMMAND_OPEN         0x0001
#define GPIO_COMMAND_OPEN_PINS    0x0002
#define GPIO_COMMAND_CLOSE_PINS   0x0004
#define GPIO_COMMAND_READ_BUFFER  0x0008
#define GPIO_COMMAND_WRITE_BUFFER 0x0010

/* The flags of GPIOControl: the size of each access. */
#define GPIO_FLAGS_BYTE  0x0001
#define GPIO_FLAGS_WORD  0x0002
#define GPIO_FLAGS_DWORD 0x0004

/* The status values of GPIOControl. */
#define GPIO_STATUS_NOERROR   0x0000
#define GPIO_STATUS_BUSY      0x0001
#define GPIO_STATUS_ERROR     0x0002
#define GPIO_STATUS_NO_ASYNCH 0x0004 /* no asynchronous transfers */

/* One GPIO operation. */
typedef struct _GPIOControl {
  ULONG Command;
  ULONG Flags;
  DWORD dwCookie;
  ULONG Status;
  ULONG nBytes;
  ULONG nBufferSize;
  ULONG nPins;
  UCHAR *Pins;
  UCHAR *Buffer;
  void (*AsynchCompleteCallback)(UCHAR *Buffer);
  GUID PrivateInterfaceType;
  void (*PrivateInterface)(void);
} GPIOControl, *PGPIOControl;

/* Opens (or closes) the GPIO pins. */
typedef NTSTATUS (STDMETHODCALLTYPE *GPIOOPEN)(PDEVICE_OBJECT, ULONG,
                                               PGPIOControl);
/* Does one GPIO operation. */
typedef NTSTATUS (STDMETHODCALLTYPE *GPIOACCESS)(PDEVICE_OBJECT,
                                                 PGPIOControl);

/* The GPIO interface. */
typedef struct {
  INTERFACE _vddInterface;
  GPIOOPEN gpioOpen;
  GPIOACCESS gpioAccess;
} GPIOINTERFACE;

#ifdef __cplusplus
}
#endif

#endif /* __I2CGPIO_H__ */
