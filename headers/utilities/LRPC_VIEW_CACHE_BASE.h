#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 4 member(s).
class LRPC_VIEW_CACHE_BASE {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?FetchViewsForFreeing@LRPC_VIEW_CACHE_BASE@@QEAAXHPEAU_LIST_ENTRY@@@Z
    void FetchViewsForFreeing(int, _LIST_ENTRY *);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0LRPC_VIEW_CACHE_BASE@@QEAA@PEAVMUTEX@@@Z
    LRPC_VIEW_CACHE_BASE(MUTEX *);
protected:
    // Category: Method | Source: PDB Internal
    // Symbol: ?IncreaseNumberOfItemsInCache@LRPC_VIEW_CACHE_BASE@@IEAAXXZ
    void IncreaseNumberOfItemsInCache();
    // Category: Method | Source: PDB Internal
    // Symbol: ?InsertView@LRPC_VIEW_CACHE_BASE@@IEAAXPEAVLRPC_CACHED_VIEW_BASE@@K@Z
    void InsertView(LRPC_CACHED_VIEW_BASE *, unsigned long);
};
