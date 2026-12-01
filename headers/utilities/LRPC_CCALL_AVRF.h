#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 7 member(s).
class LRPC_CCALL_AVRF {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AsyncSend@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long AsyncSend(_RPC_MESSAGE *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetBuffer@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z
    virtual long GetBuffer(_RPC_MESSAGE *, _GUID *);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0LRPC_CCALL_AVRF@@QEAA@PEAJPEAVLRPC_BINDING_HANDLE@@PEAVLRPC_CASSOCIATION@@HHKPEAU_RPC_CLIENT_INTERFACE@@PEAVLRPC_CAUSAL_FLOW@@@Z
    LRPC_CCALL_AVRF(long *, LRPC_BINDING_HANDLE *, LRPC_CASSOCIATION *, int, int, unsigned long, _RPC_CLIENT_INTERFACE *, LRPC_CAUSAL_FLOW *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Send@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long Send(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendReceive@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long SendReceive(_RPC_MESSAGE *);
};
