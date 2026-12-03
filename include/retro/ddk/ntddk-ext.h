/*
 * Functions of ntoskrnl.exe for <ntddk.h> that the XP DDK declares and mingw-w64 does not.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh includes this
 * file at the end of <ddk/ntddk.h>. docs/completeness.md tells which functions
 * the Win32 SDKs and DDKs declare and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_NTDDK_EXT_H
#define _RETRO_NTDDK_EXT_H

#ifdef __cplusplus
extern "C" {
#endif
/* The function that KeSetTimeUpdateNotifyRoutine registers. */
typedef VOID (NTAPI *PTIME_UPDATE_NOTIFY_ROUTINE)(HANDLE ThreadId, KPROCESSOR_MODE Mode);

/* Gives the processor mode of the caller of the current system service. */
NTKERNELAPI KPROCESSOR_MODE NTAPI KeGetPreviousMode(VOID);
/* Registers a function that the kernel calls when it updates the time of a thread. */
NTKERNELAPI VOID FASTCALL KeSetTimeUpdateNotifyRoutine(PTIME_UPDATE_NOTIFY_ROUTINE NotifyRoutine);
/* Commits the pages of a view that is mapped in session space. */
NTKERNELAPI NTSTATUS NTAPI MmCommitSessionMappedView(PVOID MappedAddress, SIZE_T ViewSize);
/* Marks a range of physical memory as bad. */
NTKERNELAPI NTSTATUS NTAPI MmMarkPhysicalMemoryAsBad(PPHYSICAL_ADDRESS StartAddress, PLARGE_INTEGER NumberOfBytes);
/* Marks a range of physical memory as good again. */
NTKERNELAPI NTSTATUS NTAPI MmMarkPhysicalMemoryAsGood(PPHYSICAL_ADDRESS StartAddress, PLARGE_INTEGER NumberOfBytes);
/* TRUE when the system uses physical addresses above 4 GB. */
extern NTKERNELAPI BOOLEAN Mm64BitPhysicalAddress;

/* A range of a range list. */
typedef struct _RTL_RANGE {
  ULONGLONG Start;
  ULONGLONG End;
  PVOID UserData;
  PVOID Owner;
  UCHAR Attributes;
  UCHAR Flags;
} RTL_RANGE, *PRTL_RANGE;

#define RTL_RANGE_SHARED 0x01
#define RTL_RANGE_CONFLICT 0x02

/* A list of ranges, for example of resources. */
typedef struct _RTL_RANGE_LIST {
  LIST_ENTRY ListHead;
  ULONG Flags;
  ULONG Count;
  ULONG Stamp;
} RTL_RANGE_LIST, *PRTL_RANGE_LIST;

/* The position of RtlGetFirstRange and RtlGetNextRange in a range list. */
typedef struct _RANGE_LIST_ITERATOR {
  PLIST_ENTRY RangeListHead;
  PLIST_ENTRY MergedHead;
  PVOID Current;
  ULONG Stamp;
} RTL_RANGE_LIST_ITERATOR, *PRTL_RANGE_LIST_ITERATOR;

/* Tells RtlFindRange and RtlIsRangeAvailable if a conflict is permitted. */
typedef BOOLEAN (NTAPI *PRTL_CONFLICT_RANGE_CALLBACK)(PVOID Context, PRTL_RANGE Range);

#define RTL_RANGE_LIST_ADD_IF_CONFLICT 0x00000001
#define RTL_RANGE_LIST_ADD_SHARED 0x00000002
#define RTL_RANGE_LIST_SHARED_OK 0x00000001
#define RTL_RANGE_LIST_NULL_CONFLICT_OK 0x00000002
#define RTL_RANGE_LIST_MERGE_IF_CONFLICT RTL_RANGE_LIST_ADD_IF_CONFLICT

/* Makes an empty range list. */
NTSYSAPI VOID NTAPI RtlInitializeRangeList(PRTL_RANGE_LIST RangeList);
/* Removes all the ranges of a range list. */
NTSYSAPI VOID NTAPI RtlFreeRangeList(PRTL_RANGE_LIST RangeList);
/* Copies a range list. */
NTSYSAPI NTSTATUS NTAPI RtlCopyRangeList(PRTL_RANGE_LIST CopyRangeList, PRTL_RANGE_LIST RangeList);
/* Adds a range to a range list. */
NTSYSAPI NTSTATUS NTAPI RtlAddRange(PRTL_RANGE_LIST RangeList, ULONGLONG Start, ULONGLONG End, UCHAR Attributes, ULONG Flags, PVOID UserData, PVOID Owner);
/* Removes a range from a range list. */
NTSYSAPI NTSTATUS NTAPI RtlDeleteRange(PRTL_RANGE_LIST RangeList, ULONGLONG Start, ULONGLONG End, PVOID Owner);
/* Removes all the ranges of an owner from a range list. */
NTSYSAPI NTSTATUS NTAPI RtlDeleteOwnersRanges(PRTL_RANGE_LIST RangeList, PVOID Owner);
/* Finds a free range of a length and an alignment. */
NTSYSAPI NTSTATUS NTAPI RtlFindRange(PRTL_RANGE_LIST RangeList, ULONGLONG Minimum, ULONGLONG Maximum, ULONG Length, ULONG Alignment, ULONG Flags, UCHAR AttributeAvailableMask, PVOID Context, PRTL_CONFLICT_RANGE_CALLBACK Callback, PULONGLONG Start);
/* Tells if a range is free in a range list. */
NTSYSAPI NTSTATUS NTAPI RtlIsRangeAvailable(PRTL_RANGE_LIST RangeList, ULONGLONG Start, ULONGLONG End, ULONG Flags, UCHAR AttributeAvailableMask, PVOID Context, PRTL_CONFLICT_RANGE_CALLBACK Callback, PBOOLEAN Available);
/* Gives the first range of a range list. */
NTSYSAPI NTSTATUS NTAPI RtlGetFirstRange(PRTL_RANGE_LIST RangeList, PRTL_RANGE_LIST_ITERATOR Iterator, PRTL_RANGE *Range);
/* Gives the next or the previous range of a range list. */
NTSYSAPI NTSTATUS NTAPI RtlGetNextRange(PRTL_RANGE_LIST_ITERATOR Iterator, PRTL_RANGE *Range, BOOLEAN MoveForwards);
/* Merges two range lists into a new range list. */
NTSYSAPI NTSTATUS NTAPI RtlMergeRangeLists(PRTL_RANGE_LIST MergedRangeList, PRTL_RANGE_LIST RangeList1, PRTL_RANGE_LIST RangeList2, ULONG Flags);
/* Makes a range list of the gaps of a range list. */
NTSYSAPI NTSTATUS NTAPI RtlInvertRangeList(PRTL_RANGE_LIST InvertedRangeList, PRTL_RANGE_LIST RangeList);

/* Goes through each range of a range list. */
#define FOR_ALL_RANGES(RangeList, Iterator, Current) \
  for (RtlGetFirstRange((RangeList), (Iterator), &(Current)); \
       (Current) != NULL; \
       RtlGetNextRange((Iterator), &(Current), TRUE))


#ifdef __cplusplus
}
#endif

#endif
