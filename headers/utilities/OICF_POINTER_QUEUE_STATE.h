#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 2 member(s).
class OICF_POINTER_QUEUE_STATE {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?Allocate@OICF_POINTER_QUEUE_STATE@@UEAAPEAVNDR_POINTER_QUEUE_ELEMENT@@XZ
    virtual NDR_POINTER_QUEUE_ELEMENT * Allocate();
    // Category: Method | Source: PDB Internal
    // Symbol: ?Free@OICF_POINTER_QUEUE_STATE@@UEAAXPEAVNDR_POINTER_QUEUE_ELEMENT@@@Z
    virtual void Free(NDR_POINTER_QUEUE_ELEMENT *);
};
