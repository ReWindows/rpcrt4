#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 2 member(s).
class WS_SAN_CLIENT_CONNECTION {
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?Receive@WS_SAN_CLIENT_CONNECTION@@EEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z
    virtual long Receive(void *, void *, unsigned long, unsigned long *, _OVERLAPPED *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Send@WS_SAN_CLIENT_CONNECTION@@EEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z
    virtual long Send(void *, void const *, unsigned long, unsigned long *, _OVERLAPPED *);
};
