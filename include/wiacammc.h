/*
 * <wiacammc.h>: the interface of a WIA camera microdriver. A camera
 * microdriver is a DLL that exports the WiaMCam functions. The Microsoft
 * WIA camera driver calls them to talk to the camera.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _WIACAMMC_H_
#define _WIACAMMC_H_

#include <wiamindr.h>

/* The calling convention of the exported functions. */
#define WIACAMMICRO_API __declspec(dllexport) HRESULT __stdcall

#include <pshpack8.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The item types (iType of MCAM_ITEM_INFO). */
enum {
  WiaMCamTypeUndef,
  WiaMCamTypeFolder,
  WiaMCamTypeOther,
  WiaMCamTypeImage,
  WiaMCamTypeAudio,
  WiaMCamTypeVideo
};

/* The event types (iType of MCAM_EVENT_INFO). */
enum {
  WiaMCamEventItemAdded,
  WiaMCamEventItemDeleted,
  WiaMCamEventPropChanged
};

/* The version of the interface (iMcamVersion). */
#define MCAM_VERSION 100
/* The number of characters in a file name extension. */
#define MCAM_EXT_LEN 4

/* The camera. */
typedef struct _MCAM_DEVICE_INFO {
  INT iSize;
  INT iMcamVersion;
  BYTE *pPrivateStorage;
  BOOL bSyncNeeded;
  BOOL bSlowConnection;
  BOOL bExclusivePort;
  BOOL bEventsSupported;
  PWSTR pwszFirmwareVer;
  LONG lPicturesTaken;
  LONG lPicturesRemaining;
  LONG lTotalItems;
  SYSTEMTIME Time;
  LONG Reserved[8];
} MCAM_DEVICE_INFO, *PMCAM_DEVICE_INFO;

/* One item (a folder, a picture or another file) on the camera. */
typedef struct _MCAM_ITEM_INFO {
  INT iSize;
  BYTE *pPrivateStorage;
  IWiaDrvItem *pDrvItem;
  struct _MCAM_ITEM_INFO *pParent;
  struct _MCAM_ITEM_INFO *pNext;
  struct _MCAM_ITEM_INFO *pPrev;
  PWSTR pwszName;
  SYSTEMTIME Time;
  INT iType;
  const GUID *pguidFormat;
  const GUID *pguidThumbFormat;
  LONG lWidth;
  LONG lHeight;
  LONG lDepth;
  LONG lChannels;
  LONG lBitsPerChannel;
  LONG lSize;
  LONG lSequenceNum;
  LONG lThumbWidth;
  LONG lThumbHeight;
  BOOL bHasAttachments;
  BOOL bReadOnly;
  BOOL bCanSetReadOnly;
  WCHAR wszExt[MCAM_EXT_LEN];
  LONG Reserved[8];
} MCAM_ITEM_INFO, *PMCAM_ITEM_INFO;

/* A property of the camera. */
typedef struct _MCAM_PROP_INFO {
  INT iSize;
  struct _MCAM_PROP_INFO *pNext;
  WIA_PROPERTY_INFO *pWiaPropInfo;
  LONG Reserved[8];
} MCAM_PROP_INFO, *PMCAM_PROP_INFO;

/* An event from the camera. */
typedef struct _MCAM_EVENT_INFO {
  INT iSize;
  struct _MCAM_EVENT_INFO *pNext;
  INT iType;
  MCAM_ITEM_INFO *pItemInfo;
  MCAM_PROP_INFO *pPropInfo;
  LONG Reserved[8];
} MCAM_EVENT_INFO, *PMCAM_EVENT_INFO;

/* The functions that a camera microdriver exports. */

/* Initializes the microdriver and gives its device information. */
WIACAMMICRO_API WiaMCamInit(MCAM_DEVICE_INFO **ppDeviceInfo);
/* Frees the microdriver. */
WIACAMMICRO_API WiaMCamUnInit(MCAM_DEVICE_INFO *pDeviceInfo);
/* Opens the connection to the camera on a port. */
WIACAMMICRO_API WiaMCamOpen(MCAM_DEVICE_INFO *pDeviceInfo,
                            PWSTR pwszPortName);
/* Closes the connection to the camera. */
WIACAMMICRO_API WiaMCamClose(MCAM_DEVICE_INFO *pDeviceInfo);
/* Gets the camera information and the list of its items. */
WIACAMMICRO_API WiaMCamGetDeviceInfo(MCAM_DEVICE_INFO *pDeviceInfo,
                                     MCAM_ITEM_INFO **ppItemList);
/* Reads the events of the camera. */
WIACAMMICRO_API WiaMCamReadEvent(MCAM_DEVICE_INFO *pDeviceInfo,
                                 MCAM_EVENT_INFO **ppEventList);
/* Stops the events of the camera. */
WIACAMMICRO_API WiaMCamStopEvents(MCAM_DEVICE_INFO *pDeviceInfo);
/* Gets the information of an item. */
WIACAMMICRO_API WiaMCamGetItemInfo(MCAM_DEVICE_INFO *pDeviceInfo,
                                   MCAM_ITEM_INFO *pItemInfo);
/* Frees the information of an item. */
WIACAMMICRO_API WiaMCamFreeItemInfo(MCAM_DEVICE_INFO *pDeviceInfo,
                                    MCAM_ITEM_INFO *pItemInfo);
/* Gets the thumbnail of an item. */
WIACAMMICRO_API WiaMCamGetThumbnail(MCAM_DEVICE_INFO *pDeviceInfo,
                                    MCAM_ITEM_INFO *pItem, INT *pThumbSize,
                                    BYTE **ppThumb);
/* Frees a thumbnail. */
WIACAMMICRO_API WiaMCamFreeThumbnail(MCAM_DEVICE_INFO *pDeviceInfo,
                                     BYTE *pThumb);
/* Reads the data of an item, one part for each call. */
WIACAMMICRO_API WiaMCamGetItemData(MCAM_DEVICE_INFO *pDeviceInfo,
                                   MCAM_ITEM_INFO *pItem, UINT uiState,
                                   BYTE *pBuf, DWORD dwLength);
/* Deletes an item from the camera. */
WIACAMMICRO_API WiaMCamDeleteItem(MCAM_DEVICE_INFO *pDeviceInfo,
                                  MCAM_ITEM_INFO *pItem);
/* Sets or clears the read-only flag of an item. */
WIACAMMICRO_API WiaMCamSetItemProt(MCAM_DEVICE_INFO *pDeviceInfo,
                                   MCAM_ITEM_INFO *pItem, BOOL bReadOnly);
/* Takes a picture and gives the new item. */
WIACAMMICRO_API WiaMCamTakePicture(MCAM_DEVICE_INFO *pDeviceInfo,
                                   MCAM_ITEM_INFO **ppItemInfo);
/* Gets the status of the camera. */
WIACAMMICRO_API WiaMCamStatus(MCAM_DEVICE_INFO *pDeviceInfo);
/* Resets the camera. */
WIACAMMICRO_API WiaMCamReset(MCAM_DEVICE_INFO *pDeviceInfo);

#ifdef __cplusplus
}
#endif

#include <poppack.h>

#endif /* _WIACAMMC_H_ */
