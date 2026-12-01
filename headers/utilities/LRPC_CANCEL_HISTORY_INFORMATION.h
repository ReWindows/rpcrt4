#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 2 member(s).
class LRPC_CANCEL_HISTORY_INFORMATION {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AdvanceRecord@LRPC_CANCEL_HISTORY_INFORMATION@@QEAAXKPEAVMUTEX@@@Z
    void AdvanceRecord(unsigned long, MUTEX *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CallIsCanceled@LRPC_CANCEL_HISTORY_INFORMATION@@QEAAXKPEAVMUTEX@@@Z
    void CallIsCanceled(unsigned long, MUTEX *);
};
