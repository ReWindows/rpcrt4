#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 81 member(s).
class LRPC_SCALL {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AbortAsyncCall@LRPC_SCALL@@UEAAJK@Z
    virtual long AbortAsyncCall(unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AsyncReceive@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z
    virtual long AsyncReceive(_RPC_MESSAGE *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AsyncSend@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long AsyncSend(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AsyncSendFailure@LRPC_SCALL@@QEAAXJ@Z
    void AsyncSendFailure(long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AsyncSendFailureAndAbort@LRPC_SCALL@@QEAAXJ@Z
    void AsyncSendFailureAndAbort(long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CleanupSystemHandles@LRPC_SCALL@@UEAAHK@Z
    virtual int CleanupSystemHandles(unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ConvertToPipeCall@LRPC_SCALL@@QEAAJ_K@Z
    long ConvertToPipeCall(uint64_t);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ConvertToServerBinding@LRPC_SCALL@@UEAAJPEAPEAX@Z
    virtual long ConvertToServerBinding(void * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DispatchRequest@LRPC_SCALL@@QEAAJPEAH@Z
    long DispatchRequest(int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FailQueuedCall@LRPC_SCALL@@QEAAXJ@Z
    void FailQueuedCall(long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FindOrCreateCacheEntry@LRPC_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z
    virtual long FindOrCreateCacheEntry(RPC_INTERFACE *, SecurityCacheEntry * *);
    // Category: Method | Source: PE Export
    // Symbol: ?FreeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z
    virtual void FreeBuffer(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeClientView@LRPC_SCALL@@QEAAXXZ
    void FreeClientView();
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeObject@LRPC_SCALL@@UEAAXXZ
    virtual void FreeObject();
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreePipeBuffer@LRPC_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z
    virtual void FreePipeBuffer(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?GenerateCorrelationID@LRPC_SCALL@@UEAAXAEAU_GUID@@@Z
    virtual void GenerateCorrelationID(_GUID &);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetAssociationContextCollection@LRPC_SCALL@@UEAAJPEAPEAVContextCollection@@@Z
    virtual long GetAssociationContextCollection(ContextCollection * *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetAssociationID@LRPC_SCALL@@UEAAKXZ
    virtual unsigned long GetAssociationID();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetAuthorizationContext@LRPC_SCALL@@UEAAJHPEAUAUTHZ_RESOURCE_MANAGER_HANDLE__@@PEAT_LARGE_INTEGER@@U_LUID@@KPEAXPEAPEAUAUTHZ_CLIENT_CONTEXT_HANDLE__@@@Z
    virtual long GetAuthorizationContext(int, AUTHZ_RESOURCE_MANAGER_HANDLE__*, _LARGE_INTEGER *, _LUID, unsigned long, void *, AUTHZ_CLIENT_CONTEXT_HANDLE__* *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetBuffer@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z
    virtual long GetBuffer(_RPC_MESSAGE *, _GUID *);
    // Category: Accessor | Source: PE Export
    // Symbol: ?GetCallStatus@LRPC_SCALL@@UEAAJXZ
    virtual long GetCallStatus();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetClientSid@LRPC_SCALL@@QEAAJPEAPEAX@Z
    long GetClientSid(void * *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetCurrentInterface@LRPC_SCALL@@UEAAPEAVRPC_INTERFACE@@XZ
    virtual RPC_INTERFACE * GetCurrentInterface();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetInterface@LRPC_SCALL@@UEAAPEAVRPC_INTERFACE@@XZ
    virtual RPC_INTERFACE * GetInterface();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetSystemHandle@LRPC_SCALL@@UEAAJKEKPEAPEAX@Z
    virtual long GetSystemHandle(unsigned long, unsigned char, unsigned long, void * *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetTransportSecurityDescriptor@LRPC_SCALL@@UEAAPEAXXZ
    virtual void * GetTransportSecurityDescriptor();
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleAckOrNackCallback@LRPC_SCALL@@QEAAXPEAU_LRPC_SHORT_CTRL_MESSAGE@@@Z
    void HandleAckOrNackCallback(_LRPC_SHORT_CTRL_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleCallbackReply@LRPC_SCALL@@QEAAXJPEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z
    void HandleCallbackReply(long, _LRPC_RESPONSE_MESSAGE *, RPCP_ALPC_MESSAGE_ATTRIBUTES *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandlePipeAckOrPull@LRPC_SCALL@@QEAAJPEAPEAU_LRPC_PIPE_ACK@@@Z
    long HandlePipeAckOrPull(_LRPC_PIPE_ACK * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleRequest@LRPC_SCALL@@QEAAXPEAU_PORT_MESSAGE@@0PEAX_KPEAVRPCP_ALPC_HANDLE_ATTR@@@Z
    void HandleRequest(_PORT_MESSAGE *, _PORT_MESSAGE *, void *, uint64_t, RPCP_ALPC_HANDLE_ATTR *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ImpersonateClient@LRPC_SCALL@@UEAAJK@Z
    virtual long ImpersonateClient(unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ImpersonateClientContainer@LRPC_SCALL@@UEAAJXZ
    virtual long ImpersonateClientContainer();
    // Category: Method | Source: PDB Internal
    // Symbol: ?InqTransportType@LRPC_SCALL@@UEAAXPEAI@Z
    virtual void InqTransportType(unsigned int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InquireAuthClient@LRPC_SCALL@@UEAAJPEAPEAXPEAPEAGPEAK22K@Z
    virtual long InquireAuthClient(void * *, unsigned short * *, unsigned long *, unsigned long *, unsigned long *, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InquireCallAttributes@LRPC_SCALL@@UEAAJPEAX@Z
    virtual long InquireCallAttributes(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InquireIfUuid@LRPC_SCALL@@UEAAXPEAU_GUID@@@Z
    virtual void InquireIfUuid(_GUID *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InquireObjectUuid@LRPC_SCALL@@UEAAXPEAVRPC_UUID@@@Z
    virtual void InquireObjectUuid(RPC_UUID *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InquireProcNum@LRPC_SCALL@@UEAAGXZ
    virtual unsigned short InquireProcNum();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsClientDisconnected@LRPC_SCALL@@UEAAXPEAH@Z
    virtual void IsClientDisconnected(int *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsClientLocal@LRPC_SCALL@@UEAAJPEAI@Z
    virtual long IsClientLocal(unsigned int *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsSyncCall@LRPC_SCALL@@UEAAHXZ
    virtual int IsSyncCall();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsSystemHandleSet@LRPC_SCALL@@UEAAHXZ
    virtual int IsSystemHandleSet();
    // Category: Method | Source: PDB Internal
    // Symbol: ?KillPipe@LRPC_SCALL@@QEAAXJHH@Z
    void KillPipe(long, int, int);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0LRPC_SCALL@@QEAA@PEAJPEAVLRPC_SASSOCIATION@@K@Z
    LRPC_SCALL(long *, LRPC_SASSOCIATION *, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?NegotiateTransferSyntax@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long NegotiateTransferSyntax(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?NotifyAssociationClosePending@LRPC_SCALL@@QEAAHXZ
    int NotifyAssociationClosePending();
    // Category: Method | Source: PDB Internal
    // Symbol: ?PerformDelayedDispatch@LRPC_SCALL@@UEAAXJ@Z
    virtual void PerformDelayedDispatch(long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ReallocPipeBuffer@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z
    virtual long ReallocPipeBuffer(_RPC_MESSAGE *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Receive@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z
    virtual long Receive(_RPC_MESSAGE *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ReclaimReceivedBuffer@LRPC_SCALL@@QEAAX_K@Z
    void ReclaimReceivedBuffer(uint64_t);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ReleaseCacheEntry@LRPC_SCALL@@UEAAXPEAVSecurityCacheEntry@@@Z
    virtual void ReleaseCacheEntry(SecurityCacheEntry *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ReplyWithLargeData@LRPC_SCALL@@QEAAJXZ
    long ReplyWithLargeData();
    // Category: Method | Source: PDB Internal
    // Symbol: ?RevertContainerImpersonation@LRPC_SCALL@@UEAAJXZ
    virtual long RevertContainerImpersonation();
    // Category: Method | Source: PDB Internal
    // Symbol: ?RevertToSelf@LRPC_SCALL@@UEAAJXZ
    virtual long RevertToSelf();
    // Category: Method | Source: PDB Internal
    // Symbol: ?SaveClientToken@LRPC_SCALL@@QEAAJPEAPEAX@Z
    long SaveClientToken(void * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Send@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long Send(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendReceive@LRPC_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long SendReceive(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendReply@LRPC_SCALL@@QEAAXXZ
    void SendReply();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetAsyncHandle@LRPC_SCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z
    virtual long SetAsyncHandle(_RPC_ASYNC_STATE *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetSystemHandle@LRPC_SCALL@@UEAAJPEAXEKPEAK@Z
    virtual long SetSystemHandle(void *, unsigned char, unsigned long, unsigned long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TestCancel@LRPC_SCALL@@UEAAIXZ
    virtual unsigned int TestCancel();
    // Category: Method | Source: PDB Internal
    // Symbol: ?ToStringBinding@LRPC_SCALL@@UEAAJPEAPEAG@Z
    virtual long ToStringBinding(unsigned short * *);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1LRPC_SCALL@@UEAA@XZ
    virtual ~LRPC_SCALL();
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AckAndFreePipeBuffers@LRPC_SCALL@@AEAAXPEAU_LIST_ENTRY@@HJ@Z
    void AckAndFreePipeBuffers(_LIST_ENTRY *, int, long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AlpcPipeSend@LRPC_SCALL@@AEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAX1KK_KH@Z
    long AlpcPipeSend(_LRPC_REQUEST_MESSAGE *, void *, void *, unsigned long, unsigned long, uint64_t, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AsyncPipeSend@LRPC_SCALL@@AEAAJPEAU_RPC_MESSAGE@@@Z
    long AsyncPipeSend(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ClearPipeMutex@LRPC_SCALL@@AEAAXXZ
    void ClearPipeMutex();
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreePipeChunk@LRPC_SCALL@@AEAAXPEAU_LRPC_REQUEST_MESSAGE@@PEAX1K@Z
    void FreePipeChunk(_LRPC_REQUEST_MESSAGE *, void *, void *, unsigned long);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetRpcpStrictAlpcToRpcStatus@LRPC_SCALL@@EEAAJJ@Z
    virtual long GetRpcpStrictAlpcToRpcStatus(long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ImpersonateFromCallbackData@LRPC_SCALL@@AEAAJXZ
    long ImpersonateFromCallbackData();
    // Category: Method | Source: PDB Internal
    // Symbol: ?InitOutPipeData@LRPC_SCALL@@AEAAJXZ
    long InitOutPipeData();
    // Category: Method | Source: PDB Internal
    // Symbol: ?NotifyAssociationClosePendingForCallback@LRPC_SCALL@@AEAAXXZ
    void NotifyAssociationClosePendingForCallback();
    // Category: Method | Source: PDB Internal
    // Symbol: ?PostDispatchCleanup@LRPC_SCALL@@AEAAXJH@Z
    void PostDispatchCleanup(long, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?PrepareForCallbackIfNecessary@LRPC_SCALL@@AEAAJXZ
    long PrepareForCallbackIfNecessary();
    // Category: Method | Source: PDB Internal
    // Symbol: ?PrepareViewDataForFreeing@LRPC_SCALL@@AEAAHPEAPEAX@Z
    int PrepareViewDataForFreeing(void * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?QueueOrDispatchCall@LRPC_SCALL@@AEAAXXZ
    void QueueOrDispatchCall();
    // Category: Method | Source: PDB Internal
    // Symbol: ?RecordSuccessfulPipeSend@LRPC_SCALL@@AEAAXH@Z
    void RecordSuccessfulPipeSend(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ReplyWithPipeFault@LRPC_SCALL@@AEAAJPEAU_LRPC_FAULT_MESSAGE@@HJ@Z
    long ReplyWithPipeFault(_LRPC_FAULT_MESSAGE *, int, long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RequestPipeMutex@LRPC_SCALL@@AEAAXXZ
    void RequestPipeMutex();
};
