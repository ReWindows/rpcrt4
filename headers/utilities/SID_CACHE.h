#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 3 member(s).
class SID_CACHE {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?Add@SID_CACHE@@QEAAJPEBGPEAXH@Z
    long Add(unsigned short const *, void *, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Query@SID_CACHE@@QEAAJPEBGPEAPEAX@Z
    long Query(unsigned short const *, void * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Remove@SID_CACHE@@QEAAJPEBG@Z
    long Remove(unsigned short const *);
};
