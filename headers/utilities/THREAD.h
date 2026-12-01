#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 10 member(s).
class THREAD {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AttemptConvertToLongRunning@THREAD@@QEAAJXZ
    long AttemptConvertToLongRunning();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CancelCall@THREAD@@QEAAJHJ@Z
    long CancelCall(int, long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CommonConstructor@THREAD@@QEAAXXZ
    void CommonConstructor();
    // Category: Method | Source: PDB Internal
    // Symbol: ?LrpcCancelThread@THREAD@@SAJPEAXJ@Z
    static long LrpcCancelThread(void *, long);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0THREAD@@QEAA@PEAJ@Z
    THREAD(long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ThreadHandle@THREAD@@QEAAPEAXXZ
    void * ThreadHandle();
    // Category: Method | Source: PDB Internal
    // Symbol: ?UnregisterForCancels@THREAD@@QEAAXXZ
    void UnregisterForCancels();
    // Category: Method | Source: PDB Internal
    // Symbol: ?UnregisterLrpcCallForCancels@THREAD@@QEAAXPEAVCCALL@@0@Z
    void UnregisterLrpcCallForCancels(CCALL *, CCALL *);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1THREAD@@QEAA@XZ
    ~THREAD();
};
