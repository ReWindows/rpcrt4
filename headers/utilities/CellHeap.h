#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 8 member(s).
class CellHeap {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AllocateCell@CellHeap@@QEAAPEAUtagDebugFreeCell@@PEAH@Z
    tagDebugFreeCell * AllocateCell(int *);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0CellHeap@@QEAA@PEAJ@Z
    CellHeap(long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeCell@CellHeap@@QEAAXPEAXPEAH@Z
    void FreeCell(void *, int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InitializeServerSideCellHeap@CellHeap@@QEAAJXZ
    long InitializeServerSideCellHeap();
    // Category: Method | Source: PDB Internal
    // Symbol: ?SectionCreatedNotify@CellHeap@@QEAAJPEAVCellSection@@PEAKPEAUtagDebugFreeCell@@2@Z
    long SectionCreatedNotify(CellSection *, unsigned long *, tagDebugFreeCell *, tagDebugFreeCell *);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1CellHeap@@QEAA@XZ
    ~CellHeap();
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AllocateCellSection@CellHeap@@AEAAJH@Z
    long AllocateCellSection(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CreateSecurityDescriptor@CellHeap@@AEAAJXZ
    long CreateSecurityDescriptor();
};
