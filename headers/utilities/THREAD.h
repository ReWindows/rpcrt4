#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 6 member(s).
class THREAD {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?CancelCall@THREAD@@QEAAJHJ@Z
    long CancelCall(int, long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?LrpcCancelThread@THREAD@@SAJPEAXJ@Z
    static long LrpcCancelThread(void *, long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ThreadHandle@THREAD@@QEAAPEAXXZ
    void * ThreadHandle();
    // Category: Method | Source: PDB Internal
    // Symbol: ?UnregisterForCancels@THREAD@@QEAAXXZ
    void UnregisterForCancels();
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1THREAD@@QEAA@XZ
    ~THREAD();
};
