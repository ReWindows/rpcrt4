#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 4 member(s).
class NONOICF_POINTER_QUEUE_STATE {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?Allocate@NONOICF_POINTER_QUEUE_STATE@@UEAAPEAVNDR_POINTER_QUEUE_ELEMENT@@XZ
    virtual NDR_POINTER_QUEUE_ELEMENT * Allocate();
    // Category: Method | Source: PDB Internal
    // Symbol: ?Free@NONOICF_POINTER_QUEUE_STATE@@UEAAXPEAVNDR_POINTER_QUEUE_ELEMENT@@@Z
    virtual void Free(NDR_POINTER_QUEUE_ELEMENT *);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1NONOICF_POINTER_QUEUE_STATE@@QEAA@XZ
    ~NONOICF_POINTER_QUEUE_STATE();
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?InternalAllocate@NONOICF_POINTER_QUEUE_STATE@@AEAAPEAVNDR_POINTER_QUEUE_ELEMENT@@XZ
    NDR_POINTER_QUEUE_ELEMENT * InternalAllocate();
};
