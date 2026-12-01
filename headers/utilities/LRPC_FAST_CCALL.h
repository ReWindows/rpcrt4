#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 14 member(s).
class LRPC_FAST_CCALL {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AbortCall@LRPC_FAST_CCALL@@UEAAXJ@Z
    virtual void AbortCall(long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AsyncSend@LRPC_FAST_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long AsyncSend(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CallBound@LRPC_FAST_CCALL@@UEAAJH@Z
    virtual long CallBound(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ForceCallFailure@LRPC_FAST_CCALL@@QEAAXXZ
    void ForceCallFailure();
    // Category: Method | Source: PDB Internal
    // Symbol: ?GenerateCorrelationID@LRPC_FAST_CCALL@@UEAAXAEAU_GUID@@@Z
    virtual void GenerateCorrelationID(_GUID &);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleAsyncSendFailure@LRPC_FAST_CCALL@@UEAAJJH@Z
    virtual long HandleAsyncSendFailure(long, int);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0LRPC_FAST_CCALL@@QEAA@PEAJPEAVLRPC_FAST_BINDING_HANDLE@@PEAVLRPC_CASSOCIATION@@HHKPEAVLRPC_FAST_CAUSAL_FLOW@@@Z
    LRPC_FAST_CCALL(long *, LRPC_FAST_BINDING_HANDLE *, LRPC_CASSOCIATION *, int, int, unsigned long, LRPC_FAST_CAUSAL_FLOW *);
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?ActualCancelCall@LRPC_FAST_CCALL@@EEAAXW4tagLrpcCallStates@@PEAVLRPC_CASSOCIATION@@PEAVLRPC_BASE_BINDING_HANDLE@@PEAVLRPC_FAST_CAUSAL_FLOW@@@Z
    virtual void ActualCancelCall(int, LRPC_CASSOCIATION *, LRPC_BASE_BINDING_HANDLE *, LRPC_FAST_CAUSAL_FLOW *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetPresentationContext@LRPC_FAST_CCALL@@EEAAHXZ
    virtual int GetPresentationContext();
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleSendReceiveFailure@LRPC_FAST_CCALL@@EEAAJJ@Z
    virtual long HandleSendReceiveFailure(long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?NotifyPreStateChange@LRPC_FAST_CCALL@@EEAAXW4tagLrpcCallStates@@@Z
    virtual void NotifyPreStateChange(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?PrepareCallForCaching@LRPC_FAST_CCALL@@EEAAHXZ
    virtual int PrepareCallForCaching();
};
