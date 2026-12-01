/*
 * Functions of rpcrt4.dll for <rpcndr.h>: the NDR conversion functions of the first MIDL stubs, the hard structure and pipe functions of NT 4.0, and the MIDL wide string helpers.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh includes this
 * file at the end of <rpcndr.h>. docs/completeness.md tells which functions
 * the Win32 SDKs declare and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_RPCNDR_EXT_H
#define _RETRO_RPCNDR_EXT_H

#ifdef __cplusplus
extern "C" {
#endif

/* Returns the number of characters in a wide string, as MIDL stubs use it. */
size_t RPC_ENTRY MIDL_wchar_strlen(wchar_t *s);
/* Copies a wide string, with its terminator, to t. */
void RPC_ENTRY MIDL_wchar_strcpy(void *t, wchar_t *s);

/* The NDR conversion functions of the MIDL 1.0 stubs. Each one reads a
   value or an array from the buffer of the message, converts it to the
   data representation of this computer and moves the buffer pointer. */
void RPC_ENTRY char_from_ndr(PRPC_MESSAGE SourceMessage, unsigned char *Target);
void RPC_ENTRY char_array_from_ndr(PRPC_MESSAGE SourceMessage, unsigned long LowerIndex, unsigned long UpperIndex, unsigned char *Target);
void RPC_ENTRY short_from_ndr(PRPC_MESSAGE source, unsigned short *target);
void RPC_ENTRY short_array_from_ndr(PRPC_MESSAGE SourceMessage, unsigned long LowerIndex, unsigned long UpperIndex, unsigned short *Target);
void RPC_ENTRY short_from_ndr_temp(unsigned char **source, unsigned short *target, unsigned long format);
void RPC_ENTRY long_from_ndr(PRPC_MESSAGE source, unsigned long *target);
void RPC_ENTRY long_array_from_ndr(PRPC_MESSAGE SourceMessage, unsigned long LowerIndex, unsigned long UpperIndex, unsigned long *Target);
void RPC_ENTRY long_from_ndr_temp(unsigned char **source, unsigned long *target, unsigned long format);
void RPC_ENTRY enum_from_ndr(PRPC_MESSAGE SourceMessage, unsigned int *Target);
void RPC_ENTRY float_from_ndr(PRPC_MESSAGE SourceMessage, void *Target);
void RPC_ENTRY float_array_from_ndr(PRPC_MESSAGE SourceMessage, unsigned long LowerIndex, unsigned long UpperIndex, void *Target);
void RPC_ENTRY double_from_ndr(PRPC_MESSAGE SourceMessage, void *Target);
void RPC_ENTRY double_array_from_ndr(PRPC_MESSAGE SourceMessage, unsigned long LowerIndex, unsigned long UpperIndex, void *Target);
/* Convert a structure or a tree of structures that a format string
   describes, from the message or into it, or calculate its size. */
void RPC_ENTRY data_from_ndr(PRPC_MESSAGE source, void *target, char *format, unsigned char MscPak);
void RPC_ENTRY data_into_ndr(void *source, PRPC_MESSAGE target, char *format, unsigned char MscPak);
void RPC_ENTRY tree_into_ndr(void *source, PRPC_MESSAGE target, char *format, unsigned char MscPak);
void RPC_ENTRY data_size_ndr(void *source, PRPC_MESSAGE target, char *format, unsigned char MscPak);
void RPC_ENTRY tree_size_ndr(void *source, PRPC_MESSAGE target, char *format, unsigned char MscPak);
void RPC_ENTRY tree_peek_ndr(PRPC_MESSAGE source, unsigned char **buffer, char *format, unsigned char MscPak);

/* The NDR engine functions for hard structures (MIDL 2.0, NT 4.0). */
unsigned char *RPC_ENTRY NdrHardStructMarshall(PMIDL_STUB_MESSAGE pStubMsg, unsigned char *pMemory, PFORMAT_STRING pFormat);
unsigned char *RPC_ENTRY NdrHardStructUnmarshall(PMIDL_STUB_MESSAGE pStubMsg, unsigned char **ppMemory, PFORMAT_STRING pFormat, unsigned char fMustAlloc);
void RPC_ENTRY NdrHardStructBufferSize(PMIDL_STUB_MESSAGE pStubMsg, unsigned char *pMemory, PFORMAT_STRING pFormat);
unsigned long RPC_ENTRY NdrHardStructMemorySize(PMIDL_STUB_MESSAGE pStubMsg, PFORMAT_STRING pFormat);
void RPC_ENTRY NdrHardStructFree(PMIDL_STUB_MESSAGE pStubMsg, unsigned char *pMemory, PFORMAT_STRING pFormat);

/* The pipe support of the NT 4.0 NDR engine. */
#ifndef _RETRO_NDR_PIPE_TYPES
#define _RETRO_NDR_PIPE_TYPES
typedef struct {
  int CurrentState;
  int ElemsInChunk;
  int ElemAlign;
  int ElemWireSize;
  int ElemMemSize;
  int PartialBufferSize;
  unsigned char *PartialElem;
  int PartialElemSize;
  int PartialOffset;
  int EndOfPipe;
} NDR_PIPE_STATE;

typedef struct _PIPE_MESSAGE {
  unsigned short Signature;
  unsigned short PipeId;
  void *pPipeType;
  PFORMAT_STRING pTypeFormat;
  unsigned short PipeStatus;
  unsigned short PipeFlags;
  struct _MIDL_STUB_MESSAGE *pStubMsg;
} NDR_PIPE_MESSAGE, *PNDR_PIPE_MESSAGE;

typedef struct _NDR_PIPE_DESC {
  NDR_PIPE_MESSAGE *pPipeMsg;
  short CurrentPipe;
  short InPipes;
  short OutPipes;
  short TotalPipes;
  short PipeVersion;
  short Flags;
  unsigned char *DispatchBuffer;
  unsigned char *LastPartialBuffer;
  unsigned long LastPartialSize;
  unsigned char *BufferSave;
  unsigned long LengthSave;
  NDR_PIPE_STATE RuntimeState;
} NDR_PIPE_DESC, *PNDR_PIPE_DESC;
#endif

unsigned char *RPC_ENTRY NdrGetPipeBuffer(PMIDL_STUB_MESSAGE pStubMsg, unsigned long BufferLength, RPC_BINDING_HANDLE Handle);
void RPC_ENTRY NdrGetPartialBuffer(PMIDL_STUB_MESSAGE pStubMsg);
void RPC_ENTRY NdrPipeSendReceive(PMIDL_STUB_MESSAGE pStubMsg, NDR_PIPE_DESC *pPipeDesc);
void RPC_ENTRY NdrPipesInitialize(PMIDL_STUB_MESSAGE pStubMsg, PFORMAT_STRING pParamDesc, NDR_PIPE_DESC *pPipeDesc, NDR_PIPE_MESSAGE *pPipeMsg, char *pStackTop, unsigned long NumberParams);
void RPC_ENTRY NdrMarkNextActivePipe(NDR_PIPE_DESC *pPipeDesc, unsigned int DirectionMask);
void RPC_ENTRY NdrPipePull(char *pState, void *buf, unsigned long esize, unsigned long *ecount);
void RPC_ENTRY NdrPipePush(char *pState, void *buf, unsigned long ecount);
void RPC_ENTRY NdrIsAppDoneWithPipes(NDR_PIPE_DESC *pPipeDesc);
void RPC_ENTRY NdrPipesDone(PMIDL_STUB_MESSAGE pStubMsg);

#ifdef __cplusplus
}
#endif

#endif
