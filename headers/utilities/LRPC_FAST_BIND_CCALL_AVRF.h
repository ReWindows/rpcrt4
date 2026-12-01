#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 5 member(s).
class LRPC_FAST_BIND_CCALL_AVRF {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AsyncSend@LRPC_FAST_BIND_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long AsyncSend(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Send@LRPC_FAST_BIND_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long Send(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendReceive@LRPC_FAST_BIND_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long SendReceive(_RPC_MESSAGE *);
};
