#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 6 member(s).
class LRPC_CCALL_AVRF {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AsyncSend@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long AsyncSend(_RPC_MESSAGE *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetBuffer@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z
    virtual long GetBuffer(_RPC_MESSAGE *, _GUID *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Send@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long Send(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendReceive@LRPC_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long SendReceive(_RPC_MESSAGE *);
};
