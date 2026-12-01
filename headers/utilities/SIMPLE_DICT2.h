#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 6 member(s).
class SIMPLE_DICT2 {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?Delete@SIMPLE_DICT2@@QEAAPEAXPEAX@Z
    void * Delete(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Find@SIMPLE_DICT2@@QEAAPEAXPEAX@Z
    void * Find(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Insert@SIMPLE_DICT2@@QEAAHPEAX0@Z
    int Insert(void *, void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Next@SIMPLE_DICT2@@QEAAPEAXAEAIH@Z
    void * Next(unsigned int &, int);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0SIMPLE_DICT2@@QEAA@XZ
    SIMPLE_DICT2();
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1SIMPLE_DICT2@@QEAA@XZ
    ~SIMPLE_DICT2();
};
