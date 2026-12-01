#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 2 member(s).
class SAN_CONNECTION {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?SANReceive@SAN_CONNECTION@@QEAAJPEAX0KPEAKPEAU_OVERLAPPED@@@Z
    long SANReceive(void *, void *, unsigned long, unsigned long *, _OVERLAPPED *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SANSend@SAN_CONNECTION@@QEAAJPEAXPEBXKPEAKPEAU_OVERLAPPED@@@Z
    long SANSend(void *, void const *, unsigned long, unsigned long *, _OVERLAPPED *);
};
