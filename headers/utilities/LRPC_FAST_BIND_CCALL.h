#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 15 member(s).
class LRPC_FAST_BIND_CCALL {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AbortCall@LRPC_FAST_BIND_CCALL@@UEAAXJ@Z
    virtual void AbortCall(long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ActualCancelCall@LRPC_FAST_BIND_CCALL@@UEAAXW4tagLrpcCallStates@@PEAVLRPC_CASSOCIATION@@PEAVLRPC_BASE_BINDING_HANDLE@@PEAVLRPC_FAST_CAUSAL_FLOW@@@Z
    virtual void ActualCancelCall(int, LRPC_CASSOCIATION *, LRPC_BASE_BINDING_HANDLE *, LRPC_FAST_CAUSAL_FLOW *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AsyncReceive@LRPC_FAST_BIND_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z
    virtual long AsyncReceive(_RPC_MESSAGE *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Bind@LRPC_FAST_BIND_CCALL@@UEAAJHKHPEAVLRPC_BINDING@@@Z
    virtual long Bind(int, unsigned long, int, LRPC_BINDING *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CallBound@LRPC_FAST_BIND_CCALL@@UEAAJH@Z
    virtual long CallBound(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CopyLargeDataIfNecessary@LRPC_FAST_BIND_CCALL@@UEAAJXZ
    virtual long CopyLargeDataIfNecessary();
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeAPCInfo@LRPC_FAST_BIND_CCALL@@UEAAXPEAURPC_APC_INFO@@@Z
    virtual void FreeAPCInfo(RPC_APC_INFO *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeBuffer@LRPC_FAST_BIND_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z
    virtual void FreeBuffer(_RPC_MESSAGE *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetBuffer@LRPC_FAST_BIND_CCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z
    virtual long GetBuffer(_RPC_MESSAGE *, _GUID *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?IssueNotification@LRPC_FAST_BIND_CCALL@@UEAAHW4_RPC_ASYNC_EVENT@@@Z
    virtual int IssueNotification(int);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0LRPC_FAST_BIND_CCALL@@QEAA@PEAJPEAVLRPC_FAST_BINDING_HANDLE@@HKPEAU_RPC_CLIENT_INTERFACE@@@Z
    LRPC_FAST_BIND_CCALL(long *, LRPC_FAST_BINDING_HANDLE *, int, unsigned long, _RPC_CLIENT_INTERFACE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendReceive@LRPC_FAST_BIND_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long SendReceive(_RPC_MESSAGE *);
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?NotifyPreStateChange@LRPC_FAST_BIND_CCALL@@EEAAXW4tagLrpcCallStates@@@Z
    virtual void NotifyPreStateChange(int);
};
