#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 3 member(s).
class WAITABLE_INTERLOCKED_INTEGER {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?Decrement@WAITABLE_INTERLOCKED_INTEGER@@QEAAJXZ
    long Decrement();
    // Category: Method | Source: PDB Internal
    // Symbol: ?Increment@WAITABLE_INTERLOCKED_INTEGER@@QEAAJXZ
    long Increment();
    // Category: Method | Source: PDB Internal
    // Symbol: ?WaitForValue@WAITABLE_INTERLOCKED_INTEGER@@QEAAXJ@Z
    void WaitForValue(long);
};
