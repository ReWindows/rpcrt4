#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 4 member(s).
class EVENT {
public:
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0EVENT@@QEAA@PEAJH@Z
    EVENT(long *, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Wait@EVENT@@QEAAHJ@Z
    int Wait(long);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1EVENT@@QEAA@XZ
    ~EVENT();
};
