#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 5 member(s).
class NDR_MINICOMPUTE_QUEUE {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?Allocate@NDR_MINICOMPUTE_QUEUE@@UEAAPEAXXZ
    virtual void * Allocate();
    // Category: Method | Source: PDB Internal
    // Symbol: ?DeQue@NDR_MINICOMPUTE_QUEUE@@QEAAPEAVNDR_MINICOMPUTE_QUEUE_ELEMENT@@H@Z
    NDR_MINICOMPUTE_QUEUE_ELEMENT * DeQue(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?EndContextIfNecessary@NDR_MINICOMPUTE_QUEUE@@QEAAXXZ
    void EndContextIfNecessary();
    // Category: Method | Source: PDB Internal
    // Symbol: ?Free@NDR_MINICOMPUTE_QUEUE@@UEAAXPEAX@Z
    virtual void Free(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?NewContext@NDR_MINICOMPUTE_QUEUE@@QEAAPEAVMINICOMPUTE_QUEUE_CONTEXT@@XZ
    MINICOMPUTE_QUEUE_CONTEXT * NewContext();
};
