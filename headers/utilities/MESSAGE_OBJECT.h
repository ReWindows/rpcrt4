#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 9 member(s).
class MESSAGE_OBJECT {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AbortAsyncCall@MESSAGE_OBJECT@@UEAAJK@Z
    virtual long AbortAsyncCall(unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AsyncReceive@MESSAGE_OBJECT@@UEAAJPEAU_RPC_MESSAGE@@I@Z
    virtual long AsyncReceive(_RPC_MESSAGE *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AsyncSend@MESSAGE_OBJECT@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long AsyncSend(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?BindingCopy@MESSAGE_OBJECT@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z
    virtual long BindingCopy(BINDING_HANDLE * *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreePipeBuffer@MESSAGE_OBJECT@@UEAAXPEAU_RPC_MESSAGE@@@Z
    virtual void FreePipeBuffer(_RPC_MESSAGE *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetCallStatus@MESSAGE_OBJECT@@UEAAJXZ
    virtual long GetCallStatus();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsSyncCall@MESSAGE_OBJECT@@UEAAHXZ
    virtual int IsSyncCall();
    // Category: Method | Source: PDB Internal
    // Symbol: ?ReallocPipeBuffer@MESSAGE_OBJECT@@UEAAJPEAU_RPC_MESSAGE@@I@Z
    virtual long ReallocPipeBuffer(_RPC_MESSAGE *, unsigned int);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetAsyncHandle@MESSAGE_OBJECT@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z
    virtual long SetAsyncHandle(_RPC_ASYNC_STATE *);
};
