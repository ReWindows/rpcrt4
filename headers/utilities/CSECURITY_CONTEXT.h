#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 4 member(s).
class CSECURITY_CONTEXT {
public:
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0CSECURITY_CONTEXT@@QEAA@PEAUCLIENT_AUTH_INFO@@IHPEAJ@Z
    CSECURITY_CONTEXT(CLIENT_AUTH_INFO *, unsigned int, int, long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Lock@CSECURITY_CONTEXT@@QEAAXXZ
    void Lock();
    // Category: Method | Source: PDB Internal
    // Symbol: ?Unlock@CSECURITY_CONTEXT@@QEAAXXZ
    void Unlock();
};
