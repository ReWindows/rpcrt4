#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 3 member(s).
class RPC_UUID {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?ConvertFromString@RPC_UUID@@QEAAHPEAG@Z
    int ConvertFromString(unsigned short *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ConvertToString@RPC_UUID@@QEAAPEAGPEAG@Z
    unsigned short * ConvertToString(unsigned short *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsNullUuid@RPC_UUID@@QEAAHXZ
    int IsNullUuid();
};
