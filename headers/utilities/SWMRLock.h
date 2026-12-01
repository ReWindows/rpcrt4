#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 2 member(s).
class SWMRLock {
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?Wait@SWMRLock@@AEAAJW4RequestorType@1@@Z
    long Wait(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Wake@SWMRLock@@AEAAXW4RequestorType@1@@Z
    void Wake(int);
};
