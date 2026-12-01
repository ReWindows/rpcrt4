#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 4 member(s).
class BCache2 {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?Alloc@BCache2@@QEAAPEAX_K@Z
    void * Alloc(uint64_t);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Free@BCache2@@QEAAXPEAX@Z
    void Free(void *);
protected:
    // Category: Method | Source: PDB Internal
    // Symbol: ?PrepareCaching@BCache2@@IEAAHXZ
    int PrepareCaching();
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AllocFromTheHeap@BCache2@@AEAAPEAXH_K@Z
    void * AllocFromTheHeap(int, uint64_t);
};
