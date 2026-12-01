#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 2 member(s).
class CompositeFlags {
public:
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetFlagInterlockedConditional@CompositeFlags@@QEAAHII@Z
    int SetFlagInterlockedConditional(unsigned int, unsigned int);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetFlagInterlockedOnce@CompositeFlags@@QEAAHI@Z
    int SetFlagInterlockedOnce(unsigned int);
};
