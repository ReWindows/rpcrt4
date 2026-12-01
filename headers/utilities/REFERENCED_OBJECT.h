#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 8 member(s).
class REFERENCED_OBJECT {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AddReference@REFERENCED_OBJECT@@QEAAHXZ
    int AddReference();
    // Category: Method | Source: PDB Internal
    // Symbol: ?AddReferenceIfNotZero@REFERENCED_OBJECT@@QEAAHXZ
    int AddReferenceIfNotZero();
    // Category: Method | Source: PDB Internal
    // Symbol: ?Delete@REFERENCED_OBJECT@@QEAAXXZ
    void Delete();
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeObject@REFERENCED_OBJECT@@UEAAXXZ
    virtual void FreeObject();
    // Category: Method | Source: PDB Internal
    // Symbol: ?ProcessSendComplete@REFERENCED_OBJECT@@UEAAXJPEAE@Z
    virtual void ProcessSendComplete(long, unsigned char *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RemoveReference@REFERENCED_OBJECT@@UEAAXXZ
    virtual void RemoveReference();
    // Category: Method | Source: PDB Internal
    // Symbol: ?SingleThreadedAddMultipleReferences@REFERENCED_OBJECT@@QEAAXJ@Z
    void SingleThreadedAddMultipleReferences(long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SingleThreadedAddReference@REFERENCED_OBJECT@@QEAAXXZ
    void SingleThreadedAddReference();
};
