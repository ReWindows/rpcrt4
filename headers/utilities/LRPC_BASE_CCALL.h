#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 63 member(s).
class LRPC_BASE_CCALL {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AlpcNonPipeSend@LRPC_BASE_CCALL@@QEAAJXZ
    long AlpcNonPipeSend();
    // Category: Method | Source: PDB Internal
    // Symbol: ?AlpcPipeSend@LRPC_BASE_CCALL@@QEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAX1KK_KHHHPEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z
    long AlpcPipeSend(_LRPC_REQUEST_MESSAGE *, void *, void *, unsigned long, unsigned long, uint64_t, int, int, int, LRPC_PIPE_CHUNK_SEND_CONTEXT *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AlpcSend@LRPC_BASE_CCALL@@QEAAJPEAXPEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z
    long AlpcSend(void *, RPCP_ALPC_MESSAGE_ATTRIBUTES *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AsyncReceive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z
    virtual long AsyncReceive(_RPC_MESSAGE *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?BindingHandleIsDestroyed@LRPC_BASE_CCALL@@UEAAXXZ
    virtual void BindingHandleIsDestroyed();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CancelAsyncCall@LRPC_BASE_CCALL@@UEAAJH@Z
    virtual long CancelAsyncCall(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CleanupSystemHandles@LRPC_BASE_CCALL@@UEAAHK@Z
    virtual int CleanupSystemHandles(unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeBuffer@LRPC_BASE_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z
    virtual void FreeBuffer(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeObject@LRPC_BASE_CCALL@@UEAAXXZ
    virtual void FreeObject();
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreePipeBuffer@LRPC_BASE_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z
    virtual void FreePipeBuffer(_RPC_MESSAGE *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetBindingHandle@LRPC_BASE_CCALL@@UEAAPEAXXZ
    virtual void * GetBindingHandle();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetBuffer@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z
    virtual long GetBuffer(_RPC_MESSAGE *, _GUID *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetCallStatus@LRPC_BASE_CCALL@@UEAAJXZ
    virtual long GetCallStatus();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetSystemHandle@LRPC_BASE_CCALL@@UEAAJKEKPEAPEAX@Z
    virtual long GetSystemHandle(unsigned long, unsigned char, unsigned long, void * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleAsyncSendFailure@LRPC_BASE_CCALL@@UEAAJJH@Z
    virtual long HandleAsyncSendFailure(long, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleCancelMessage@LRPC_BASE_CCALL@@UEAAXH@Z
    virtual void HandleCancelMessage(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandlePipeAck@LRPC_BASE_CCALL@@QEAAXPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z
    void HandlePipeAck(_LRPC_PACKET_HEADER *, RPCP_ALPC_MESSAGE_ATTRIBUTES *, LRPC_PIPE_CHUNK_SEND_CONTEXT *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandlePipeChunk@LRPC_BASE_CCALL@@QEAAXJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z
    void HandlePipeChunk(long, _PORT_MESSAGE *, RPCP_ALPC_MESSAGE_ATTRIBUTES *, LRPC_PIPE_CHUNK_SEND_CONTEXT *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandlePipeFault@LRPC_BASE_CCALL@@QEAAXJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z
    void HandlePipeFault(long, _PORT_MESSAGE *, RPCP_ALPC_MESSAGE_ATTRIBUTES *, LRPC_PIPE_CHUNK_SEND_CONTEXT *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandlePipePull@LRPC_BASE_CCALL@@QEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z
    void HandlePipePull(_PORT_MESSAGE *, RPCP_ALPC_MESSAGE_ATTRIBUTES *, LRPC_PIPE_CHUNK_SEND_CONTEXT *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleReply@LRPC_BASE_CCALL@@UEAAHJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z
    virtual int HandleReply(long, _LRPC_PACKET_HEADER *, RPCP_ALPC_MESSAGE_ATTRIBUTES *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsSystemHandleSet@LRPC_BASE_CCALL@@UEAAHXZ
    virtual int IsSystemHandleSet();
    // Category: Method | Source: PDB Internal
    // Symbol: ?IssueNotification@LRPC_BASE_CCALL@@UEAAHW4_RPC_ASYNC_EVENT@@@Z
    virtual int IssueNotification(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?KillPipe@LRPC_BASE_CCALL@@QEAAXJH@Z
    void KillPipe(long, int);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0LRPC_BASE_CCALL@@QEAA@PEAJPEAVLRPC_BASE_BINDING_HANDLE@@PEAVLRPC_CASSOCIATION@@HHK@Z
    LRPC_BASE_CCALL(long *, LRPC_BASE_BINDING_HANDLE *, LRPC_CASSOCIATION *, int, int, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?NegotiateTransferSyntax@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long NegotiateTransferSyntax(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ProcessDeferredNotify@LRPC_BASE_CCALL@@QEAAXXZ
    void ProcessDeferredNotify();
    // Category: Method | Source: PDB Internal
    // Symbol: ?ReallocPipeBuffer@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z
    virtual long ReallocPipeBuffer(_RPC_MESSAGE *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Receive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z
    virtual long Receive(_RPC_MESSAGE *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RemoveFromCausalFlowNotify@LRPC_BASE_CCALL@@QEAAXXZ
    void RemoveFromCausalFlowNotify();
    // Category: Method | Source: PDB Internal
    // Symbol: ?Send@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long Send(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendReceive@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long SendReceive(_RPC_MESSAGE *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetAssociation@LRPC_BASE_CCALL@@QEAAXPEAVLRPC_CASSOCIATION@@@Z
    void SetAssociation(LRPC_CASSOCIATION *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetAsyncHandle@LRPC_BASE_CCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z
    virtual long SetAsyncHandle(_RPC_ASYNC_STATE *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetSystemHandle@LRPC_BASE_CCALL@@UEAAJPEAXEKPEAK@Z
    virtual long SetSystemHandle(void *, unsigned char, unsigned long, unsigned long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?UnregisterCallForCancels@LRPC_BASE_CCALL@@UEAAXXZ
    virtual void UnregisterCallForCancels();
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1LRPC_BASE_CCALL@@UEAA@XZ
    virtual ~LRPC_BASE_CCALL();
protected:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AckAndFreePipeBuffers@LRPC_BASE_CCALL@@IEAAJPEAU_LIST_ENTRY@@@Z
    long AckAndFreePipeBuffers(_LIST_ENTRY *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AsyncPipeReceive@LRPC_BASE_CCALL@@IEAAJPEAU_RPC_MESSAGE@@I@Z
    long AsyncPipeReceive(_RPC_MESSAGE *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?BasePrepareCallForCaching@LRPC_BASE_CCALL@@IEAAHXZ
    int BasePrepareCallForCaching();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CancelCall@LRPC_BASE_CCALL@@IEAAXXZ
    void CancelCall();
    // Category: Method | Source: PDB Internal
    // Symbol: ?DoAbortStateTransitions@LRPC_BASE_CCALL@@IEAAHJ@Z
    int DoAbortStateTransitions(long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DoAsyncSend@LRPC_BASE_CCALL@@IEAAJH@Z
    long DoAsyncSend(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DoSendReceive@LRPC_BASE_CCALL@@IEAAJXZ
    long DoSendReceive();
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeAlpcSectionAndView@LRPC_BASE_CCALL@@IEAAXH@Z
    void FreeAlpcSectionAndView(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeAlpcView@LRPC_BASE_CCALL@@IEAAXXZ
    void FreeAlpcView();
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreePipeChunk@LRPC_BASE_CCALL@@IEAAXPEAU_LRPC_REQUEST_MESSAGE@@PEAX1KH@Z
    void FreePipeChunk(_LRPC_REQUEST_MESSAGE *, void *, void *, unsigned long, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeSendContextFromReceive@LRPC_BASE_CCALL@@IEAAXPEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z
    void FreeSendContextFromReceive(LRPC_PIPE_CHUNK_SEND_CONTEXT *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetPresentationContext@LRPC_BASE_CCALL@@MEAAHXZ
    virtual int GetPresentationContext();
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleCallbackSequence@LRPC_BASE_CCALL@@MEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long HandleCallbackSequence(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleReinitSecurityAttributes@LRPC_BASE_CCALL@@MEAAJPEAVRPCP_ALPC_SECURITY_ATTR@@@Z
    virtual long HandleReinitSecurityAttributes(RPCP_ALPC_SECURITY_ATTR *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleSendReceiveFailure@LRPC_BASE_CCALL@@MEAAJJ@Z
    virtual long HandleSendReceiveFailure(long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InitAndSendPipeAck@LRPC_BASE_CCALL@@IEAAJPEAU_LRPC_PIPE_ACK@@_K1H@Z
    long InitAndSendPipeAck(_LRPC_PIPE_ACK *, uint64_t, uint64_t, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InitializeInPipeRequestAndAttributes@LRPC_BASE_CCALL@@IEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAX1KHHPEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z
    long InitializeInPipeRequestAndAttributes(_LRPC_REQUEST_MESSAGE *, void *, void *, unsigned long, int, int, LRPC_PIPE_CHUNK_SEND_CONTEXT *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InitializeOutPipeRequestAndAttributes@LRPC_BASE_CCALL@@IEAAXPEAU_LRPC_PIPE_ACK@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z
    void InitializeOutPipeRequestAndAttributes(_LRPC_PIPE_ACK *, LRPC_PIPE_CHUNK_SEND_CONTEXT *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InitializeRequestAndAttributes@LRPC_BASE_CCALL@@IEAAJH@Z
    long InitializeRequestAndAttributes(int);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsCallbackDataPresent@LRPC_BASE_CCALL@@MEAAHXZ
    virtual int IsCallbackDataPresent();
    // Category: Method | Source: PDB Internal
    // Symbol: ?PrepareCallForCaching@LRPC_BASE_CCALL@@MEAAHXZ
    virtual int PrepareCallForCaching();
    // Category: Method | Source: PDB Internal
    // Symbol: ?RecordSuccessfulPipeSend@LRPC_BASE_CCALL@@IEAAXH@Z
    void RecordSuccessfulPipeSend(int);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetState@LRPC_BASE_CCALL@@IEAAJW4tagLrpcCallStates@@@Z
    long SetState(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SetupOutPipe@LRPC_BASE_CCALL@@IEAAJW4tagLrpcCOutPipeStates@@@Z
    long SetupOutPipe(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?UnpackPipeChunk@LRPC_BASE_CCALL@@IEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAX_KPEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@@Z
    long UnpackPipeChunk(_LRPC_REQUEST_MESSAGE *, void *, uint64_t, LRPC_PIPE_CHUNK_SEND_CONTEXT *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?UnpackResponse@LRPC_BASE_CCALL@@IEAAJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAPEAUtagExtendedErrorInfo@@@Z
    long UnpackResponse(_LRPC_PACKET_HEADER *, RPCP_ALPC_MESSAGE_ATTRIBUTES *, tagExtendedErrorInfo * *);
};
