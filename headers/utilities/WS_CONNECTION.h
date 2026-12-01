#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 5 member(s).
class WS_CONNECTION {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?Abort@WS_CONNECTION@@UEAAJXZ
    virtual long Abort();
    // Category: Method | Source: PDB Internal
    // Symbol: ?Receive@WS_CONNECTION@@UEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z
    virtual long Receive(void *, void *, unsigned long, unsigned long *, _OVERLAPPED *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RestoreKeepAlivesIfNecessary@WS_CONNECTION@@UEAAJPEAXH@Z
    virtual long RestoreKeepAlivesIfNecessary(void *, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Send@WS_CONNECTION@@UEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z
    virtual long Send(void *, void const *, unsigned long, unsigned long *, _OVERLAPPED *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TurnOnKeepAlivesTemp@WS_CONNECTION@@UEAAJPEAXHKK@Z
    virtual long TurnOnKeepAlivesTemp(void *, int, unsigned long, unsigned long);
};
