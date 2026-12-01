#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 31 member(s).
class LRPC_CCALL {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AbortCall@LRPC_CCALL@@UEAAXJ@Z
    virtual void AbortCall(long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AsyncSend@LRPC_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long AsyncSend(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CallBound@LRPC_CCALL@@UEAAJH@Z
    virtual long CallBound(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CallbackSendReceive@LRPC_CCALL@@QEAAJPEAU_RPC_MESSAGE@@@Z
    long CallbackSendReceive(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CopyLargeDataIfNecessary@LRPC_CCALL@@UEAAJXZ
    virtual long CopyLargeDataIfNecessary();
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeBuffer@LRPC_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z
    virtual void FreeBuffer(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeObject@LRPC_CCALL@@UEAAXXZ
    virtual void FreeObject();
    // Category: Method | Source: PDB Internal
    // Symbol: ?GenerateCorrelationID@LRPC_CCALL@@UEAAXAEAU_GUID@@@Z
    virtual void GenerateCorrelationID(_GUID &);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleAsyncSendFailure@LRPC_CCALL@@UEAAJJH@Z
    virtual long HandleAsyncSendFailure(long, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleCallbackReplyResponse@LRPC_CCALL@@QEAAHJPEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z
    int HandleCallbackReplyResponse(long, _LRPC_RESPONSE_MESSAGE *, RPCP_ALPC_MESSAGE_ATTRIBUTES *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleCancelMessage@LRPC_CCALL@@UEAAXH@Z
    virtual void HandleCancelMessage(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleReply@LRPC_CCALL@@UEAAHJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z
    virtual int HandleReply(long, _LRPC_PACKET_HEADER *, RPCP_ALPC_MESSAGE_ATTRIBUTES *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsCallbackDataPresent@LRPC_CCALL@@UEAAHXZ
    virtual int IsCallbackDataPresent();
    // Category: Method | Source: PDB Internal
    // Symbol: ?IssueNotification@LRPC_CCALL@@UEAAHW4_RPC_ASYNC_EVENT@@@Z
    virtual int IssueNotification(int);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0LRPC_CCALL@@QEAA@PEAJPEAVLRPC_BINDING_HANDLE@@PEAVLRPC_CASSOCIATION@@HHKPEAU_RPC_CLIENT_INTERFACE@@PEAVLRPC_CAUSAL_FLOW@@@Z
    LRPC_CCALL(long *, LRPC_BINDING_HANDLE *, LRPC_CASSOCIATION *, int, int, unsigned long, _RPC_CLIENT_INTERFACE *, LRPC_CAUSAL_FLOW *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?NegotiateTransferSyntax@LRPC_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long NegotiateTransferSyntax(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RegisterCallForCancels@LRPC_CCALL@@QEAAJXZ
    long RegisterCallForCancels();
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendReceive@LRPC_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long SendReceive(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SyncCancelCallback@LRPC_CCALL@@QEAAXXZ
    void SyncCancelCallback();
    // Category: Method | Source: PDB Internal
    // Symbol: ?UnregisterCallForCancels@LRPC_CCALL@@UEAAXXZ
    virtual void UnregisterCallForCancels();
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1LRPC_CCALL@@UEAA@XZ
    virtual ~LRPC_CCALL();
protected:
    // Category: Method | Source: PDB Internal
    // Symbol: ?ActualCancelCall@LRPC_CCALL@@MEAAXW4tagLrpcCallStates@@PEAVLRPC_CASSOCIATION@@PEAVLRPC_BASE_BINDING_HANDLE@@PEAVLRPC_FAST_CAUSAL_FLOW@@@Z
    virtual void ActualCancelCall(int, LRPC_CASSOCIATION *, LRPC_BASE_BINDING_HANDLE *, LRPC_FAST_CAUSAL_FLOW *);
private:
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetPresentationContext@LRPC_CCALL@@EEAAHXZ
    virtual int GetPresentationContext();
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleCallbackSequence@LRPC_CCALL@@EEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long HandleCallbackSequence(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleReinitSecurityAttributes@LRPC_CCALL@@EEAAJPEAVRPCP_ALPC_SECURITY_ATTR@@@Z
    virtual long HandleReinitSecurityAttributes(RPCP_ALPC_SECURITY_ATTR *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleSendReceiveFailure@LRPC_CCALL@@EEAAJJ@Z
    virtual long HandleSendReceiveFailure(long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?NotifyPreStateChange@LRPC_CCALL@@EEAAXW4tagLrpcCallStates@@@Z
    virtual void NotifyPreStateChange(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?PrepareCallForCaching@LRPC_CCALL@@EEAAHXZ
    virtual int PrepareCallForCaching();
    // Category: Method | Source: PDB Internal
    // Symbol: ?PrepareForCallbackIfNecessary@LRPC_CCALL@@AEAAJXZ
    long PrepareForCallbackIfNecessary();
};
