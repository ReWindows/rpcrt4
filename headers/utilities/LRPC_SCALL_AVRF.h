#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 5 member(s).
class LRPC_SCALL_AVRF {
public:
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetBuffer@LRPC_SCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z
    virtual long GetBuffer(_RPC_MESSAGE *, _GUID *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ImpersonateClient@LRPC_SCALL_AVRF@@UEAAJK@Z
    virtual long ImpersonateClient(unsigned long);
private:
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetRpcpStrictAlpcToRpcStatus@LRPC_SCALL_AVRF@@EEAAJJ@Z
    virtual long GetRpcpStrictAlpcToRpcStatus(long);
};
