#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 4 member(s).
class SecurityCacheEntry {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?InitializeProcCount@SecurityCacheEntry@@QEAAJK@Z
    long InitializeProcCount(unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RememberCall@SecurityCacheEntry@@QEAAXKK@Z
    void RememberCall(unsigned long, unsigned long);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1SecurityCacheEntry@@QEAA@XZ
    ~SecurityCacheEntry();
};
