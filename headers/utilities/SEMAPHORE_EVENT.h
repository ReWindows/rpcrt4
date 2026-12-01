#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 3 member(s).
class SEMAPHORE_EVENT {
public:
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0SEMAPHORE_EVENT@@QEAA@PEAJ@Z
    SEMAPHORE_EVENT(long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Wait@SEMAPHORE_EVENT@@QEAAHJ@Z
    int Wait(long);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1SEMAPHORE_EVENT@@QEAA@XZ
    ~SEMAPHORE_EVENT();
};
