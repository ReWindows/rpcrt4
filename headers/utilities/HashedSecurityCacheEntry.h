#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 2 member(s).
class HashedSecurityCacheEntry {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?RemoveReference@HashedSecurityCacheEntry@@QEAAXXZ
    void RemoveReference();
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?CompareLuid@HashedSecurityCacheEntry@@CAHAEBU_LUID@@0@Z
    static int CompareLuid(_LUID const &, _LUID const &);
};
