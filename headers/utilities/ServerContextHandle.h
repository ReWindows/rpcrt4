#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 4 member(s).
class ServerContextHandle {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AddReference@ServerContextHandle@@QEAAXXZ
    void AddReference();
    // Category: Method | Source: PDB Internal
    // Symbol: ?RemoveReference@ServerContextHandle@@QEAAJXZ
    long RemoveReference();
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0ServerContextHandle@@QEAA@PEAUCTXT_HANDLE_INFO@@PEAVSCALL@@@Z
    ServerContextHandle(CTXT_HANDLE_INFO *, SCALL *);
};
