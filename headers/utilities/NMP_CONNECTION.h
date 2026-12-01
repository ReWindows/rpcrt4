#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 5 member(s).
class NMP_CONNECTION {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?Abort@NMP_CONNECTION@@UEAAJXZ
    virtual long Abort();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CompleteConnectionRelocation@NMP_CONNECTION@@UEAAXXZ
    virtual void CompleteConnectionRelocation();
    // Category: Method | Source: PDB Internal
    // Symbol: ?PrepareConnectionRelocation@NMP_CONNECTION@@UEAAXXZ
    virtual void PrepareConnectionRelocation();
    // Category: Method | Source: PDB Internal
    // Symbol: ?Receive@NMP_CONNECTION@@UEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z
    virtual long Receive(void *, void *, unsigned long, unsigned long *, _OVERLAPPED *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Send@NMP_CONNECTION@@UEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z
    virtual long Send(void *, void const *, unsigned long, unsigned long *, _OVERLAPPED *);
};
