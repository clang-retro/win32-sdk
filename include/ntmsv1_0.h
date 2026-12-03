/*
 * <ntmsv1_0.h>: the logon and protocol messages of MSV1_0, the NTLM
 * authentication package of the LSA. <ntsecapi.h> has the public part of
 * the interface. This file adds the protocol messages that other
 * authentication packages and system services use.
 *
 * Part of clang-retro win32-sdk, written from the published documentation
 * of the API. scripts/fix-api-headers.sh copies this file into the
 * sysroot. docs/completeness.md tells which headers the Windows DDKs have
 * and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _NTMSV1_0_
#define _NTMSV1_0_

#include <ntsecapi.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The ParameterControl flags of MSV1_0_GETCHALLENRESP_REQUEST. */
#define USE_PRIMARY_PASSWORD            0x01
#define RETURN_PRIMARY_USERNAME         0x02
#define RETURN_PRIMARY_LOGON_DOMAINNAME 0x04
#define RETURN_NON_NT_USER_SESSION_KEY  0x08
#define GENERATE_CLIENT_CHALLENGE       0x10
#define GCR_NTLM3_PARMS                 0x20
#define GCR_TARGET_INFO                 0x40
#define RETURN_RESERVED_PARAMETER       0x80
#define GCR_ALLOW_NTLM                  0x100
#define GCR_USE_OEM_SET                 0x200
#define GCR_MACHINE_CREDENTIAL          0x400
#define GCR_USE_OWF_PASSWORD            0x800
#define GCR_ALLOW_LM                    0x1000
#define GCR_ALLOW_NO_TARGET             0x2000

/* MsV1_0Lm20ChallengeRequest: get a challenge for a network logon. */
typedef struct _MSV1_0_LM20_CHALLENGE_REQUEST {
  MSV1_0_PROTOCOL_MESSAGE_TYPE MessageType;
} MSV1_0_LM20_CHALLENGE_REQUEST, *PMSV1_0_LM20_CHALLENGE_REQUEST;

typedef struct _MSV1_0_LM20_CHALLENGE_RESPONSE {
  MSV1_0_PROTOCOL_MESSAGE_TYPE MessageType;
  UCHAR ChallengeToClient[MSV1_0_CHALLENGE_LENGTH];
} MSV1_0_LM20_CHALLENGE_RESPONSE, *PMSV1_0_LM20_CHALLENGE_RESPONSE;

/* MsV1_0Lm20GetChallengeResponse: compute the responses to a challenge
 * with the credentials of a logon session. The first version has no
 * user, domain and server names. */
typedef struct _MSV1_0_GETCHALLENRESP_REQUEST_V1 {
  MSV1_0_PROTOCOL_MESSAGE_TYPE MessageType;
  ULONG ParameterControl;
  LUID LogonId;
  UNICODE_STRING Password;
  UCHAR ChallengeToClient[MSV1_0_CHALLENGE_LENGTH];
} MSV1_0_GETCHALLENRESP_REQUEST_V1, *PMSV1_0_GETCHALLENRESP_REQUEST_V1;

typedef struct _MSV1_0_GETCHALLENRESP_REQUEST {
  MSV1_0_PROTOCOL_MESSAGE_TYPE MessageType;
  ULONG ParameterControl;
  LUID LogonId;
  UNICODE_STRING Password;
  UCHAR ChallengeToClient[MSV1_0_CHALLENGE_LENGTH];
  UNICODE_STRING UserName;
  UNICODE_STRING LogonDomainName;
  UNICODE_STRING ServerName;
} MSV1_0_GETCHALLENRESP_REQUEST, *PMSV1_0_GETCHALLENRESP_REQUEST;

typedef struct _MSV1_0_GETCHALLENRESP_RESPONSE {
  MSV1_0_PROTOCOL_MESSAGE_TYPE MessageType;
  STRING CaseSensitiveChallengeResponse;
  STRING CaseInsensitiveChallengeResponse;
  UNICODE_STRING UserName;
  UNICODE_STRING LogonDomainName;
  UCHAR UserSessionKey[MSV1_0_USER_SESSION_KEY_LENGTH];
  UCHAR LanmanSessionKey[MSV1_0_LANMAN_SESSION_KEY_LENGTH];
} MSV1_0_GETCHALLENRESP_RESPONSE, *PMSV1_0_GETCHALLENRESP_RESPONSE;

/* MsV1_0EnumerateUsers: list the logon sessions of MSV1_0. */
typedef struct _MSV1_0_ENUMUSERS_REQUEST {
  MSV1_0_PROTOCOL_MESSAGE_TYPE MessageType;
} MSV1_0_ENUMUSERS_REQUEST, *PMSV1_0_ENUMUSERS_REQUEST;

typedef struct _MSV1_0_ENUMUSERS_RESPONSE {
  MSV1_0_PROTOCOL_MESSAGE_TYPE MessageType;
  ULONG NumberOfLoggedOnUsers;
  PLUID LogonIds;
  PULONG EnumHandles;
} MSV1_0_ENUMUSERS_RESPONSE, *PMSV1_0_ENUMUSERS_RESPONSE;

/* MsV1_0GetUserInfo: get the user of a logon session. */
typedef struct _MSV1_0_GETUSERINFO_REQUEST {
  MSV1_0_PROTOCOL_MESSAGE_TYPE MessageType;
  LUID LogonId;
} MSV1_0_GETUSERINFO_REQUEST, *PMSV1_0_GETUSERINFO_REQUEST;

typedef struct _MSV1_0_GETUSERINFO_RESPONSE {
  MSV1_0_PROTOCOL_MESSAGE_TYPE MessageType;
  PSID UserSid;
  UNICODE_STRING UserName;
  UNICODE_STRING LogonDomainName;
  UNICODE_STRING LogonServer;
  SECURITY_LOGON_TYPE LogonType;
} MSV1_0_GETUSERINFO_RESPONSE, *PMSV1_0_GETUSERINFO_RESPONSE;

/* MsV1_0ReLogonUsers: log on the users again through a server. */
typedef struct _MSV1_0_RELOGON_REQUEST {
  MSV1_0_PROTOCOL_MESSAGE_TYPE MessageType;
  UNICODE_STRING LogonServer;
} MSV1_0_RELOGON_REQUEST, *PMSV1_0_RELOGON_REQUEST;

/* The RequestFlags of MSV1_0_CACHE_LOGON_REQUEST. */
#define MSV1_0_CACHE_LOGON_REQUEST_MIT_LOGON 0x00000001
#define MSV1_0_CACHE_LOGON_REQUEST_INFO4     0x00000002
#define MSV1_0_CACHE_LOGON_DELETE_ENTRY      0x00000004

/* MsV1_0CacheLogon: put a logon into the logon cache. */
typedef struct _MSV1_0_CACHE_LOGON_REQUEST {
  MSV1_0_PROTOCOL_MESSAGE_TYPE MessageType;
  PVOID LogonInformation;
  PVOID ValidationInformation;
  PVOID SupplementalCacheData;
  ULONG SupplementalCacheDataLength;
  ULONG RequestFlags; /* MSV1_0_CACHE_LOGON_ flags */
} MSV1_0_CACHE_LOGON_REQUEST, *PMSV1_0_CACHE_LOGON_REQUEST;

/* The CredentialType of MSV1_0_CACHE_LOOKUP_REQUEST. */
#define MSV1_0_CACHE_LOOKUP_CREDTYPE_NONE  0
#define MSV1_0_CACHE_LOOKUP_CREDTYPE_RAW   1
#define MSV1_0_CACHE_LOOKUP_CREDTYPE_NTOWF 2

/* MsV1_0CacheLookup: find a logon in the logon cache. */
typedef struct _MSV1_0_CACHE_LOOKUP_REQUEST {
  MSV1_0_PROTOCOL_MESSAGE_TYPE MessageType;
  UNICODE_STRING UserName;
  UNICODE_STRING DomainName;
  ULONG CredentialType;
  ULONG CredentialInfoLength;
  UCHAR CredentialSubmitBuffer[1];
} MSV1_0_CACHE_LOOKUP_REQUEST, *PMSV1_0_CACHE_LOOKUP_REQUEST;

typedef struct _MSV1_0_CACHE_LOOKUP_RESPONSE {
  MSV1_0_PROTOCOL_MESSAGE_TYPE MessageType;
  PVOID ValidationInformation;
  PVOID SupplementalCacheData;
  ULONG SupplementalCacheDataLength;
} MSV1_0_CACHE_LOOKUP_RESPONSE, *PMSV1_0_CACHE_LOOKUP_RESPONSE;

/* The DeriveCredType of MSV1_0_DERIVECRED_REQUEST. */
#define MSV1_0_DERIVECRED_TYPE_SHA1    0
#define MSV1_0_DERIVECRED_TYPE_SHA1_V2 1

/* MsV1_0DeriveCredential: derive a credential from the credentials of a
 * logon session. */
typedef struct _MSV1_0_DERIVECRED_REQUEST {
  MSV1_0_PROTOCOL_MESSAGE_TYPE MessageType;
  LUID LogonId;
  ULONG DeriveCredType;
  ULONG DeriveCredInfoLength;
  UCHAR DeriveCredSubmitBuffer[1];
} MSV1_0_DERIVECRED_REQUEST, *PMSV1_0_DERIVECRED_REQUEST;

typedef struct _MSV1_0_DERIVECRED_RESPONSE {
  MSV1_0_PROTOCOL_MESSAGE_TYPE MessageType;
  ULONG DeriveCredInfoLength;
  UCHAR DeriveCredReturnBuffer[1];
} MSV1_0_DERIVECRED_RESPONSE, *PMSV1_0_DERIVECRED_RESPONSE;

/* The ProcessOptions of MSV1_0_SETPROCESSOPTION_REQUEST. */
#define MSV1_0_OPTION_ALLOW_BLANK_PASSWORD  0x01
#define MSV1_0_OPTION_DISABLE_ADMIN_LOCKOUT 0x02
#define MSV1_0_OPTION_DISABLE_FORCE_GUEST   0x04
#define MSV1_0_OPTION_TRY_CACHE_FIRST       0x10

/* MsV1_0SetProcessOption: set or clear options for the calling
 * process. */
typedef struct _MSV1_0_SETPROCESSOPTION_REQUEST {
  MSV1_0_PROTOCOL_MESSAGE_TYPE MessageType;
  ULONG ProcessOptions;
  BOOLEAN DisableOptions;
} MSV1_0_SETPROCESSOPTION_REQUEST, *PMSV1_0_SETPROCESSOPTION_REQUEST;

#ifdef __cplusplus
}
#endif

#endif /* _NTMSV1_0_ */
