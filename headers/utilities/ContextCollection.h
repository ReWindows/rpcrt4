#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 2 member(s).
class ContextCollection {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AllocateContextCollection@ContextCollection@@SAJPEAPEAV1@@Z
    static long AllocateContextCollection(ContextCollection * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Remove@ContextCollection@@QEAAXPEAVServerContextHandle@@@Z
    void Remove(ServerContextHandle *);
};
