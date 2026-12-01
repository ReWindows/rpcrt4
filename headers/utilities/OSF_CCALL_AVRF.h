#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 7 member(s).
class OSF_CCALL_AVRF {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AsyncSend@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long AsyncSend(_RPC_MESSAGE *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetBuffer@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z
    virtual long GetBuffer(_RPC_MESSAGE *, _GUID *);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0OSF_CCALL_AVRF@@QEAA@PEAJ@Z
    OSF_CCALL_AVRF(long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Send@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long Send(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendReceive@OSF_CCALL_AVRF@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long SendReceive(_RPC_MESSAGE *);
};
