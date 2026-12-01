#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 2 member(s).
class CSpinLock {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?Lock@CSpinLock@@QEAAXXZ
    void Lock();
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?_LockSpin@CSpinLock@@AEAAXXZ
    void _LockSpin();
};
