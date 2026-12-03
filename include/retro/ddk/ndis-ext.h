/*
 * Functions of ndis.sys for <ndis.h> that the XP DDK declares and mingw-w64 does not.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh includes this
 * file at the end of <ddk/ndis.h>. docs/completeness.md tells which functions
 * the Win32 SDKs and DDKs declare and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_NDIS_EXT_H
#define _RETRO_NDIS_EXT_H

#ifdef __cplusplus
extern "C" {
#endif
struct _ATM_ADDRESS;
struct _VAR_STRING;

/* Makes a pool of blocks of one size. */
NDISAPI NDIS_HANDLE NTAPI NdisCreateBlockPool(USHORT BlockSize, USHORT FreeBlockLinkOffset, ULONG Tag, NDIS_BLOCK_INITIALIZER InitFunction);
/* Frees a pool of blocks. */
NDISAPI VOID NTAPI NdisDestroyBlockPool(NDIS_HANDLE BlockPoolHandle);
/* Gets a block from a pool of blocks. */
NDISAPI PVOID NTAPI NdisAllocateFromBlockPool(NDIS_HANDLE BlockPoolHandle);
/* Gives a block back to its pool. */
NDISAPI VOID NTAPI NdisFreeToBlockPool(PUCHAR Block);
/* Gives the context of the VC of a TAPI call identifier. */
NDISAPI NDIS_STATUS NTAPI NdisClGetProtocolVcContextFromTapiCallId(NDIS_STRING TapiCallId, PNDIS_HANDLE ProtocolVcContext);
/* Gives a WMI instance name to a VC. */
NDISAPI NDIS_STATUS NTAPI NdisCoAssignInstanceName(NDIS_HANDLE NdisVcHandle, PNDIS_STRING BaseInstanceName, PNDIS_STRING VcInstanceName);
/* Gives the TAPI call identifier of a VC. */
NDISAPI NDIS_STATUS NTAPI NdisCoGetTapiCallId(NDIS_HANDLE NdisVcHandle, struct _VAR_STRING *TapiCallId);
/* Completes a DMA transfer of a slave DMA device. */
NDISAPI VOID NTAPI NdisCompleteDmaTransfer(PNDIS_STATUS Status, PNDIS_HANDLE NdisDmaHandle, PNDIS_BUFFER Buffer, ULONG Offset, ULONG Length, BOOLEAN WriteToDevice);
/* Changes a string to an ATM address. */
NDISAPI VOID NTAPI NdisConvertStringToAtmAddress(PNDIS_STATUS Status, PNDIS_STRING String, struct _ATM_ADDRESS *AtmAddress);
/* Sends a Plug and Play event of an intermediate driver to the protocols above it. */
NDISAPI NDIS_STATUS NTAPI NdisIMNotifyPnPEvent(NDIS_HANDLE MiniportHandle, PNET_PNP_EVENT NetPnPEvent);
/* Maps a buffer for a DMA transfer of a bus-master miniport. */
NDISAPI VOID NTAPI NdisMStartBufferPhysicalMapping(NDIS_HANDLE MiniportAdapterHandle, PNDIS_BUFFER Buffer, ULONG PhysicalMapRegister, BOOLEAN WriteToDevice, PNDIS_PHYSICAL_ADDRESS_UNIT PhysicalAddressArray, PUINT ArraySize);
/* Frees the mapping of a buffer after a DMA transfer of a bus-master miniport. */
NDISAPI VOID NTAPI NdisMCompleteBufferPhysicalMapping(NDIS_HANDLE MiniportAdapterHandle, PNDIS_BUFFER Buffer, ULONG PhysicalMapRegister);
/* Claims a system DMA channel for a slave DMA miniport. */
NDISAPI NDIS_STATUS NTAPI NdisMRegisterDmaChannel(PNDIS_HANDLE MiniportDmaHandle, NDIS_HANDLE MiniportAdapterHandle, UINT DmaChannel, BOOLEAN Dma32BitAddresses, PNDIS_DMA_DESCRIPTION DmaDescription, ULONG MaximumLength);
/* Frees a system DMA channel. */
NDISAPI VOID NTAPI NdisMDeregisterDmaChannel(NDIS_HANDLE MiniportDmaHandle);
/* Gives the number of bytes that are left in the current DMA transfer. */
NDISAPI ULONG NTAPI NdisMReadDmaCounter(NDIS_HANDLE MiniportDmaHandle);
/* Gives the alignment of the buffers of a DMA transfer. */
NDISAPI ULONG NTAPI NdisMGetDmaAlignment(NDIS_HANDLE MiniportAdapterHandle);
/* Gets the resources of a PCI device of a miniport. */
NDISAPI NDIS_STATUS NTAPI NdisMPciAssignResources(NDIS_HANDLE MiniportAdapterHandle, ULONG SlotNumber, PNDIS_RESOURCE_LIST *AssignedResources);

#ifdef __cplusplus
}
#endif

#endif
