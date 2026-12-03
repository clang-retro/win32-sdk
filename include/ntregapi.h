/*
 * <ntregapi.h>: the native registry API of ntdll.dll (NtCreateKey,
 * NtQueryValueKey ...) and its information classes, as Windows XP has
 * them. Programs that call these functions link with ntdll.
 *
 * In kernel mode (after <wdm.h> or <ntddk.h>), the types that wdm.h
 * already defines are not defined again. In user mode, the header
 * includes <windows.h> and <winternl.h> and adds the types that
 * winternl.h does not have.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _NTREGAPI_
#define _NTREGAPI_

#ifndef _WDMDDK_
#include <windows.h>
#include <winternl.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#ifndef _WDMDDK_
/* The information that NtQueryKey and NtEnumerateKey return. */
typedef enum _KEY_INFORMATION_CLASS {
  KeyBasicInformation,
  KeyNodeInformation,
  KeyFullInformation,
  KeyNameInformation,
  KeyCachedInformation,
  KeyFlagsInformation,
  MaxKeyInfoClass
} KEY_INFORMATION_CLASS;

typedef struct _KEY_BASIC_INFORMATION {
  LARGE_INTEGER LastWriteTime;
  ULONG TitleIndex;
  ULONG NameLength;
  WCHAR Name[1];
} KEY_BASIC_INFORMATION, *PKEY_BASIC_INFORMATION;

typedef struct _KEY_NODE_INFORMATION {
  LARGE_INTEGER LastWriteTime;
  ULONG TitleIndex;
  ULONG ClassOffset;
  ULONG ClassLength;
  ULONG NameLength;
  WCHAR Name[1];
} KEY_NODE_INFORMATION, *PKEY_NODE_INFORMATION;

typedef struct _KEY_FULL_INFORMATION {
  LARGE_INTEGER LastWriteTime;
  ULONG TitleIndex;
  ULONG ClassOffset;
  ULONG ClassLength;
  ULONG SubKeys;
  ULONG MaxNameLen;
  ULONG MaxClassLen;
  ULONG Values;
  ULONG MaxValueNameLen;
  ULONG MaxValueDataLen;
  WCHAR Class[1];
} KEY_FULL_INFORMATION, *PKEY_FULL_INFORMATION;

/* The information that NtQueryValueKey and NtEnumerateValueKey return. */
typedef enum _KEY_VALUE_INFORMATION_CLASS {
  KeyValueBasicInformation,
  KeyValueFullInformation,
  KeyValuePartialInformation,
  KeyValueFullInformationAlign64,
  KeyValuePartialInformationAlign64,
  MaxKeyValueInfoClass
} KEY_VALUE_INFORMATION_CLASS;

typedef struct _KEY_VALUE_BASIC_INFORMATION {
  ULONG TitleIndex;
  ULONG Type;
  ULONG NameLength;
  WCHAR Name[1];
} KEY_VALUE_BASIC_INFORMATION, *PKEY_VALUE_BASIC_INFORMATION;

typedef struct _KEY_VALUE_FULL_INFORMATION {
  ULONG TitleIndex;
  ULONG Type;
  ULONG DataOffset;
  ULONG DataLength;
  ULONG NameLength;
  WCHAR Name[1];
} KEY_VALUE_FULL_INFORMATION, *PKEY_VALUE_FULL_INFORMATION;

typedef struct _KEY_VALUE_PARTIAL_INFORMATION {
  ULONG TitleIndex;
  ULONG Type;
  ULONG DataLength;
  UCHAR Data[1];
} KEY_VALUE_PARTIAL_INFORMATION, *PKEY_VALUE_PARTIAL_INFORMATION;

typedef struct _KEY_VALUE_PARTIAL_INFORMATION_ALIGN64 {
  ULONG Type;
  ULONG DataLength;
  UCHAR Data[1];
} KEY_VALUE_PARTIAL_INFORMATION_ALIGN64,
  *PKEY_VALUE_PARTIAL_INFORMATION_ALIGN64;

/* The information that NtSetInformationKey sets. */
typedef struct _KEY_WRITE_TIME_INFORMATION {
  LARGE_INTEGER LastWriteTime;
} KEY_WRITE_TIME_INFORMATION, *PKEY_WRITE_TIME_INFORMATION;

#ifndef _WINTERNL_
/* <winternl.h> also defines these two types. */
typedef struct _KEY_VALUE_ENTRY {
  PUNICODE_STRING ValueName;
  ULONG DataLength;
  ULONG DataOffset;
  ULONG Type;
} KEY_VALUE_ENTRY, *PKEY_VALUE_ENTRY;

typedef enum _KEY_SET_INFORMATION_CLASS {
  KeyWriteTimeInformation,
  KeyUserFlagsInformation,
  MaxKeySetInfoClass
} KEY_SET_INFORMATION_CLASS;
#endif
#endif /* !_WDMDDK_ */

/* The types that neither wdm.h nor winternl.h has. */
typedef struct _KEY_NAME_INFORMATION {
  ULONG NameLength;
  WCHAR Name[1];
} KEY_NAME_INFORMATION, *PKEY_NAME_INFORMATION;

typedef struct _KEY_CACHED_INFORMATION {
  LARGE_INTEGER LastWriteTime;
  ULONG TitleIndex;
  ULONG SubKeys;
  ULONG MaxNameLen;
  ULONG Values;
  ULONG MaxValueNameLen;
  ULONG MaxValueDataLen;
  ULONG NameLength;
  WCHAR Name[1];
} KEY_CACHED_INFORMATION, *PKEY_CACHED_INFORMATION;

typedef struct _KEY_FLAGS_INFORMATION {
  ULONG UserFlags;
} KEY_FLAGS_INFORMATION, *PKEY_FLAGS_INFORMATION;

typedef struct _KEY_USER_FLAGS_INFORMATION {
  ULONG UserFlags;
} KEY_USER_FLAGS_INFORMATION, *PKEY_USER_FLAGS_INFORMATION;

/* The change that a REG_NOTIFY_INFORMATION entry tells. */
typedef enum _REG_ACTION {
  KeyAdded,
  KeyRemoved,
  KeyModified
} REG_ACTION;

typedef struct _REG_NOTIFY_INFORMATION {
  ULONG NextEntryOffset;
  REG_ACTION Action;
  ULONG KeyLength;
  WCHAR Key[1];
} REG_NOTIFY_INFORMATION, *PREG_NOTIFY_INFORMATION;

/* The functions. Each one has a Zw form in kernel mode (wdm.h). */
NTSYSAPI NTSTATUS NTAPI NtCreateKey(PHANDLE KeyHandle,
    ACCESS_MASK DesiredAccess, POBJECT_ATTRIBUTES ObjectAttributes,
    ULONG TitleIndex, PUNICODE_STRING Class, ULONG CreateOptions,
    PULONG Disposition);
NTSYSAPI NTSTATUS NTAPI NtOpenKey(PHANDLE KeyHandle,
    ACCESS_MASK DesiredAccess, POBJECT_ATTRIBUTES ObjectAttributes);
NTSYSAPI NTSTATUS NTAPI NtDeleteKey(HANDLE KeyHandle);
NTSYSAPI NTSTATUS NTAPI NtDeleteValueKey(HANDLE KeyHandle,
    PUNICODE_STRING ValueName);
NTSYSAPI NTSTATUS NTAPI NtEnumerateKey(HANDLE KeyHandle, ULONG Index,
    KEY_INFORMATION_CLASS KeyInformationClass, PVOID KeyInformation,
    ULONG Length, PULONG ResultLength);
NTSYSAPI NTSTATUS NTAPI NtEnumerateValueKey(HANDLE KeyHandle, ULONG Index,
    KEY_VALUE_INFORMATION_CLASS KeyValueInformationClass,
    PVOID KeyValueInformation, ULONG Length, PULONG ResultLength);
NTSYSAPI NTSTATUS NTAPI NtFlushKey(HANDLE KeyHandle);
NTSYSAPI NTSTATUS NTAPI NtInitializeRegistry(USHORT BootCondition);
NTSYSAPI NTSTATUS NTAPI NtNotifyChangeKey(HANDLE KeyHandle, HANDLE Event,
    PIO_APC_ROUTINE ApcRoutine, PVOID ApcContext,
    PIO_STATUS_BLOCK IoStatusBlock, ULONG CompletionFilter,
    BOOLEAN WatchTree, PVOID Buffer, ULONG BufferSize,
    BOOLEAN Asynchronous);
NTSYSAPI NTSTATUS NTAPI NtNotifyChangeMultipleKeys(HANDLE MasterKeyHandle,
    ULONG Count, OBJECT_ATTRIBUTES SubordinateObjects[], HANDLE Event,
    PIO_APC_ROUTINE ApcRoutine, PVOID ApcContext,
    PIO_STATUS_BLOCK IoStatusBlock, ULONG CompletionFilter,
    BOOLEAN WatchTree, PVOID Buffer, ULONG BufferSize,
    BOOLEAN Asynchronous);
NTSYSAPI NTSTATUS NTAPI NtLoadKey(POBJECT_ATTRIBUTES TargetKey,
    POBJECT_ATTRIBUTES SourceFile);
NTSYSAPI NTSTATUS NTAPI NtLoadKey2(POBJECT_ATTRIBUTES TargetKey,
    POBJECT_ATTRIBUTES SourceFile, ULONG Flags);
NTSYSAPI NTSTATUS NTAPI NtUnloadKey(POBJECT_ATTRIBUTES TargetKey);
NTSYSAPI NTSTATUS NTAPI NtUnloadKeyEx(POBJECT_ATTRIBUTES TargetKey,
    HANDLE Event);
NTSYSAPI NTSTATUS NTAPI NtQueryKey(HANDLE KeyHandle,
    KEY_INFORMATION_CLASS KeyInformationClass, PVOID KeyInformation,
    ULONG Length, PULONG ResultLength);
NTSYSAPI NTSTATUS NTAPI NtQueryValueKey(HANDLE KeyHandle,
    PUNICODE_STRING ValueName,
    KEY_VALUE_INFORMATION_CLASS KeyValueInformationClass,
    PVOID KeyValueInformation, ULONG Length, PULONG ResultLength);
NTSYSAPI NTSTATUS NTAPI NtQueryMultipleValueKey(HANDLE KeyHandle,
    PKEY_VALUE_ENTRY ValueEntries, ULONG EntryCount, PVOID ValueBuffer,
    PULONG BufferLength, PULONG RequiredBufferLength);
NTSYSAPI NTSTATUS NTAPI NtQueryOpenSubKeys(POBJECT_ATTRIBUTES TargetKey,
    PULONG HandleCount);
NTSYSAPI NTSTATUS NTAPI NtSetValueKey(HANDLE KeyHandle,
    PUNICODE_STRING ValueName, ULONG TitleIndex, ULONG Type, PVOID Data,
    ULONG DataSize);
NTSYSAPI NTSTATUS NTAPI NtSetInformationKey(HANDLE KeyHandle,
    KEY_SET_INFORMATION_CLASS KeySetInformationClass,
    PVOID KeySetInformation, ULONG KeySetInformationLength);
NTSYSAPI NTSTATUS NTAPI NtRenameKey(HANDLE KeyHandle,
    PUNICODE_STRING NewName);
NTSYSAPI NTSTATUS NTAPI NtReplaceKey(POBJECT_ATTRIBUTES NewFile,
    HANDLE TargetHandle, POBJECT_ATTRIBUTES OldFile);
NTSYSAPI NTSTATUS NTAPI NtRestoreKey(HANDLE KeyHandle, HANDLE FileHandle,
    ULONG Flags);
NTSYSAPI NTSTATUS NTAPI NtSaveKey(HANDLE KeyHandle, HANDLE FileHandle);
NTSYSAPI NTSTATUS NTAPI NtSaveKeyEx(HANDLE KeyHandle, HANDLE FileHandle,
    ULONG Format);
NTSYSAPI NTSTATUS NTAPI NtSaveMergedKeys(HANDLE HighPrecedenceKeyHandle,
    HANDLE LowPrecedenceKeyHandle, HANDLE FileHandle);
NTSYSAPI NTSTATUS NTAPI NtCompactKeys(ULONG Count, HANDLE KeyArray[]);
NTSYSAPI NTSTATUS NTAPI NtCompressKey(HANDLE Key);
NTSYSAPI NTSTATUS NTAPI NtLockRegistryKey(HANDLE KeyHandle);
NTSYSAPI NTSTATUS NTAPI NtLockProductActivationKeys(ULONG *pPrivateVer,
    ULONG *pSafeMode);

#ifdef __cplusplus
}
#endif

#endif /* _NTREGAPI_ */
