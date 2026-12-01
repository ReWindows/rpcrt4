#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 7 member(s).
class OSF_ASSOCIATION {
public:
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsMyAssocGroupId@OSF_ASSOCIATION@@QEAAHKPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z
    int IsMyAssocGroupId(unsigned long, RPC_CLIENT_PROCESS_IDENTIFIER *);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0OSF_ASSOCIATION@@QEAA@PEAVOSF_ADDRESS@@PEAVRPC_CLIENT_PROCESS_IDENTIFIER@@PEAJ@Z
    OSF_ASSOCIATION(OSF_ADDRESS *, RPC_CLIENT_PROCESS_IDENTIFIER *, long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RemoveConnection@OSF_ASSOCIATION@@QEAAXXZ
    void RemoveConnection();
    // Category: Method | Source: PDB Internal
    // Symbol: ?RemoveConnectionUnsafe@OSF_ASSOCIATION@@QEAAHXZ
    int RemoveConnectionUnsafe();
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1OSF_ASSOCIATION@@UEAA@XZ
    virtual ~OSF_ASSOCIATION();
};
