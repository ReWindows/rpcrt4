#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 5 member(s).
class BCACHE {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?Allocate@BCACHE@@QEAAPEAX_K@Z
    void * Allocate(uint64_t);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0BCACHE@@QEAA@XZ
    BCACHE();
    // Category: Method | Source: PDB Internal
    // Symbol: ?Flush@BCACHE@@QEAAXXZ
    void Flush();
    // Category: Method | Source: PDB Internal
    // Symbol: ?Free@BCACHE@@QEAAXPEAX@Z
    void Free(void *);
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AllocBlock@BCACHE@@AEAAPEAX_K@Z
    void * AllocBlock(uint64_t);
};
