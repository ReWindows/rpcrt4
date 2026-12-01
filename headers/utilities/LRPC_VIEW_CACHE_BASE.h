#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 6 member(s).
class LRPC_VIEW_CACHE_BASE {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?FetchViewsForFreeing@LRPC_VIEW_CACHE_BASE@@QEAAXHPEAU_LIST_ENTRY@@@Z
    void FetchViewsForFreeing(int, _LIST_ENTRY *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetBucketIndex@LRPC_VIEW_CACHE_BASE@@QEAAK_K@Z
    unsigned long GetBucketIndex(uint64_t);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0LRPC_VIEW_CACHE_BASE@@QEAA@PEAVMUTEX@@@Z
    LRPC_VIEW_CACHE_BASE(MUTEX *);
protected:
    // Category: Method | Source: PDB Internal
    // Symbol: ?CheckForSpaceInCache@LRPC_VIEW_CACHE_BASE@@IEAAHK@Z
    int CheckForSpaceInCache(unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?IncreaseNumberOfItemsInCache@LRPC_VIEW_CACHE_BASE@@IEAAXXZ
    void IncreaseNumberOfItemsInCache();
    // Category: Method | Source: PDB Internal
    // Symbol: ?InsertView@LRPC_VIEW_CACHE_BASE@@IEAAXPEAVLRPC_CACHED_VIEW_BASE@@K@Z
    void InsertView(LRPC_CACHED_VIEW_BASE *, unsigned long);
};
