#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 9 member(s).
class SWMRLock {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?ConvertToExclusive@SWMRLock@@QEAAJPEAPEAVSWMRWaiter@@@Z
    long ConvertToExclusive(SWMRWaiter * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ConvertToShared@SWMRLock@@QEAAJPEAPEAVSWMRWaiter@@H@Z
    long ConvertToShared(SWMRWaiter * *, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?UnlockExclusive@SWMRLock@@QEAAXPEAPEAVSWMRWaiter@@@Z
    void UnlockExclusive(SWMRWaiter * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?UnlockShared@SWMRLock@@QEAAXPEAPEAVSWMRWaiter@@@Z
    void UnlockShared(SWMRWaiter * *);
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AllocateWaiter@SWMRLock@@AEAAPEAVSWMRWaiter@@W4tagSWMRWaiterType@@H@Z
    SWMRWaiter * AllocateWaiter(int, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeWaiter@SWMRLock@@CAXPEAVSWMRWaiter@@@Z
    static void FreeWaiter(SWMRWaiter *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?LockSharedOnLastReader@SWMRLock@@AEAAXPEAPEAVSWMRWaiter@@PEAV2@1@Z
    void LockSharedOnLastReader(SWMRWaiter * *, SWMRWaiter *, SWMRWaiter *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?LockSharedOrExclusive@SWMRLock@@AEAAJPEAPEAVSWMRWaiter@@W4tagSWMRWaiterType@@_K@Z
    long LockSharedOrExclusive(SWMRWaiter * *, int, uint64_t);
    // Category: Method | Source: PDB Internal
    // Symbol: ?StoreOrFreeSpareWaiter@SWMRLock@@AEAAXPEAPEAVSWMRWaiter@@PEAV2@@Z
    void StoreOrFreeSpareWaiter(SWMRWaiter * *, SWMRWaiter *);
};
