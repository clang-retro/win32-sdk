/*
 * <msviddrv.h>: the messages and structures of Video for Windows (VfW)
 * capture drivers. AVICAP sends these messages to the DriverProc of the
 * installable driver.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _INC_MSVIDDRV
#define _INC_MSVIDDRV 50

#include <windows.h>
#include <mmsystem.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The first message of a video capture driver. */
#define DVM_START DRV_USER

#define DVM_GETERRORTEXT   (DVM_START + 0)
#define DVM_GETVIDEOAPIVER (DVM_START + 1)

/* The version that DVM_GETVIDEOAPIVER gives. */
#define VIDEOAPIVERSION 4

#define DVM_DIALOG           (DVM_START + 100)
#define DVM_CONFIGURESTORAGE (DVM_START + 101)
#define DVM_GET_CHANNEL_CAPS (DVM_START + 102)
#define DVM_UPDATE           (DVM_START + 103)

#define DVM_FRAME (DVM_START + 200)

/* The streaming messages. */
#define DVM_STREAM_MSG_START         (DVM_START + 300)
#define DVM_STREAM_MSG_END           (DVM_START + 399)
#define DVM_STREAM_ADDBUFFER         (DVM_START + 300)
#define DVM_STREAM_FINI              (DVM_START + 301)
#define DVM_STREAM_GETERROR          (DVM_START + 302)
#define DVM_STREAM_GETPOSITION       (DVM_START + 303)
#define DVM_STREAM_INIT              (DVM_START + 304)
#define DVM_STREAM_PREPAREHEADER     (DVM_START + 305)
#define DVM_STREAM_RESET             (DVM_START + 306)
#define DVM_STREAM_START             (DVM_START + 307)
#define DVM_STREAM_STOP              (DVM_START + 308)
#define DVM_STREAM_UNPREPAREHEADER   (DVM_START + 309)
#define DVM_STREAM_ALLOCHDRANDBUFFER (DVM_START + 310)
#define DVM_STREAM_FREEHDRANDBUFFER  (DVM_START + 311)
#define DVM_STREAM_ALLOCBUFFER       (DVM_START + 312)
#define DVM_STREAM_FREEBUFFER        (DVM_START + 313)

/* The fccType of VIDEO_OPEN_PARMS for a capture driver. */
#define OPEN_TYPE_VCAP mmioFOURCC('v', 'c', 'a', 'p')

/* The lParam2 of DRV_OPEN. */
typedef struct tag_video_open_parms {
  DWORD dwSize;
  FOURCC fccType;
  FOURCC fccComp;
  DWORD dwVersion;
  DWORD dwFlags;      /* the channel: VIDEO_IN, VIDEO_OUT ... */
  DWORD dwError;
  LPVOID pV1Reserved;
  LPVOID pV2Reserved;
  DWORD dnDevNode;    /* the devnode of a Plug and Play device */
} VIDEO_OPEN_PARMS, FAR *LPVIDEO_OPEN_PARMS;

/* The lParam1 of DVM_GETERRORTEXT. */
typedef struct tag_video_geterrortext_parms {
  DWORD dwError;
#ifdef _WIN32
  LPWSTR lpText;
#else
  LPSTR lpText;
#endif
  DWORD dwLength;
} VIDEO_GETERRORTEXT_PARMS, FAR *LPVIDEO_GETERRORTEXT_PARMS;

/* The lParam1 of DVM_STREAM_INIT. */
typedef struct tag_video_stream_init_parms {
  DWORD dwMicroSecPerFrame;
  DWORD_PTR dwCallback;
  DWORD_PTR dwCallbackInst;
  DWORD dwFlags;
  DWORD_PTR hVideo;
} VIDEO_STREAM_INIT_PARMS, FAR *LPVIDEO_STREAM_INIT_PARMS;

/* The lParam2 of the configuration messages (DVM_FORMAT ...). */
typedef struct tag_video_configure_parms {
  LPDWORD lpdwReturn;
  LPVOID lpData1;
  DWORD dwSize1;
  LPVOID lpData2;
  DWORD dwSize2;
} VIDEOCONFIGPARMS, FAR *LPVIDEOCONFIGPARMS;

#ifdef __cplusplus
}
#endif

#endif /* _INC_MSVIDDRV */
