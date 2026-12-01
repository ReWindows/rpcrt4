#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 5 member(s).
class QUEUE {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?FindAndTakeOffQueue@QUEUE@@QEAAHPEAX@Z
    int FindAndTakeOffQueue(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?PutOnFrontOfQueue@QUEUE@@QEAAHPEAXI@Z
    int PutOnFrontOfQueue(void *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?PutOnQueue@QUEUE@@QEAAHPEAXI@Z
    int PutOnQueue(void *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TakeOffQueue@QUEUE@@QEAAPEAXPEAI@Z
    void * TakeOffQueue(unsigned int *);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1QUEUE@@QEAA@XZ
    ~QUEUE();
};
