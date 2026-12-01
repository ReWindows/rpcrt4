#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 7 member(s).
class SIMPLE_DICT {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?Delete@SIMPLE_DICT@@QEAAPEAXI@Z
    void * Delete(unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DeleteItemByBruteForce@SIMPLE_DICT@@QEAAPEAXPEAX@Z
    void * DeleteItemByBruteForce(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ExpandToSize@SIMPLE_DICT@@QEAAII@Z
    unsigned int ExpandToSize(unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Insert@SIMPLE_DICT@@QEAAIPEAX@Z
    unsigned int Insert(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Next@SIMPLE_DICT@@QEAAPEAXAEAI@Z
    void * Next(unsigned int &);
    // Category: Method | Source: PDB Internal
    // Symbol: ?NextWithKey@SIMPLE_DICT@@QEAAPEAXAEAIPEAI@Z
    void * NextWithKey(unsigned int &, unsigned int *);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1SIMPLE_DICT@@QEAA@XZ
    ~SIMPLE_DICT();
};
