#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 4 member(s).
class OsfCCallSequence {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AddToSequenceForThisThread@OsfCCallSequence@@SAJPEAU_LIST_ENTRY@@@Z
    static long AddToSequenceForThisThread(_LIST_ENTRY *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Remove@OsfCCallSequence@@QEAAPEAU_LIST_ENTRY@@XZ
    _LIST_ENTRY * Remove();
    // Category: Method | Source: PDB Internal
    // Symbol: ?ThreadFreed@OsfCCallSequence@@QEAAXXZ
    void ThreadFreed();
};
