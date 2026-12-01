#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 9 member(s).
class LRPC_BIND_CCALL {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AsyncSend@LRPC_BIND_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long AsyncSend(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AttemptRetry@LRPC_BIND_CCALL@@QEAAHJ@Z
    int AttemptRetry(long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?BaseBind@LRPC_BIND_CCALL@@QEAAJHKH_KHPEAVLRPC_BINDING@@@Z
    long BaseBind(int, unsigned long, int, uint64_t, int, LRPC_BINDING *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Bind@LRPC_BIND_CCALL@@UEAAJHKHPEAVLRPC_BINDING@@@Z
    virtual long Bind(int, unsigned long, int, LRPC_BINDING *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleReply@LRPC_BIND_CCALL@@UEAAHJPEAU_LRPC_PACKET_HEADER@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z
    virtual int HandleReply(long, _LRPC_PACKET_HEADER *, RPCP_ALPC_MESSAGE_ATTRIBUTES *);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0LRPC_BIND_CCALL@@QEAA@PEAJPEAVLRPC_BASE_BINDING_HANDLE@@PEAVLRPC_CASSOCIATION@@HHKPEAU_RPC_CLIENT_INTERFACE@@@Z
    LRPC_BIND_CCALL(long *, LRPC_BASE_BINDING_HANDLE *, LRPC_CASSOCIATION *, int, int, unsigned long, _RPC_CLIENT_INTERFACE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?NotifyBHStateChange@LRPC_BIND_CCALL@@QEAAJW4tagLrpcBHStates@@PEAPEAVLRPC_CASSOCIATION@@@Z
    long NotifyBHStateChange(int, LRPC_CASSOCIATION * *);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1LRPC_BIND_CCALL@@UEAA@XZ
    virtual ~LRPC_BIND_CCALL();
protected:
    // Category: Method | Source: PDB Internal
    // Symbol: ?ActualCancelCall@LRPC_BIND_CCALL@@MEAAXW4tagLrpcCallStates@@PEAVLRPC_CASSOCIATION@@PEAVLRPC_BASE_BINDING_HANDLE@@PEAVLRPC_FAST_CAUSAL_FLOW@@@Z
    virtual void ActualCancelCall(int, LRPC_CASSOCIATION *, LRPC_BASE_BINDING_HANDLE *, LRPC_FAST_CAUSAL_FLOW *);
};
