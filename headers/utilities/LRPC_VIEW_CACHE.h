#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 2 member(s).
class LRPC_VIEW_CACHE {
public:
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetView@LRPC_VIEW_CACHE@@QEAAH_KPEAPEAX1PEA_K@Z
    int GetView(uint64_t, void * *, void * *, uint64_t *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InsertView@LRPC_VIEW_CACHE@@QEAAHPEAX0_K@Z
    int InsertView(void *, void *, uint64_t);
};
