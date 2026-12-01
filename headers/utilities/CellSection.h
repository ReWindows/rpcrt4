#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 4 member(s).
class CellSection {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AllocateCellSection@CellSection@@SAPEAV1@PEAJHPEAU_SECURITY_DESCRIPTOR@@PEAVCellHeap@@@Z
    static CellSection * AllocateCellSection(long *, int, _SECURITY_DESCRIPTOR *, CellHeap *);
private:
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0CellSection@@AEAA@PEAJPEAXPEAVCellHeap@@PEAK@Z
    CellSection(long *, void *, CellHeap *, unsigned long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ExtendSection@CellSection@@AEAAJPEAVCellHeap@@@Z
    long ExtendSection(CellHeap *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InitializeNewPage@CellSection@@AEAAXPEAX@Z
    void InitializeNewPage(void *);
};
