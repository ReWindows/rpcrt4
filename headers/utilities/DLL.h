#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 4 member(s).
class DLL {
public:
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0DLL@@QEAA@PEAGPEAJ@Z
    DLL(unsigned short *, long *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetEntryPoint@DLL@@QEAAPEAXPEAD@Z
    void * GetEntryPoint(char *);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1DLL@@QEAA@XZ
    ~DLL();
};
