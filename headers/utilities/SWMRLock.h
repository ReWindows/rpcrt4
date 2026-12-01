#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 3 member(s).
class SWMRLock {
public:
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1SWMRLock@@QEAA@XZ
    ~SWMRLock();
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?Wait@SWMRLock@@AEAAJW4RequestorType@1@@Z
    long Wait(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Wake@SWMRLock@@AEAAXW4RequestorType@1@@Z
    void Wake(int);
};
