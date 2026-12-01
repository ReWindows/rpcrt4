#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 4 member(s).
class ASSOCIATION_HANDLE {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?BlockForcedRundown@ASSOCIATION_HANDLE@@QEAAXXZ
    void BlockForcedRundown();
    // Category: Method | Source: PDB Internal
    // Symbol: ?DestroyContextHandlesForInterface@ASSOCIATION_HANDLE@@QEAAXPEAU_RPC_SERVER_INTERFACE@@H@Z
    void DestroyContextHandlesForInterface(_RPC_SERVER_INTERFACE *, int);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetAssociationContextCollection@ASSOCIATION_HANDLE@@QEAAJPEAPEAVContextCollection@@@Z
    long GetAssociationContextCollection(ContextCollection * *);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1ASSOCIATION_HANDLE@@UEAA@XZ
    virtual ~ASSOCIATION_HANDLE();
};
