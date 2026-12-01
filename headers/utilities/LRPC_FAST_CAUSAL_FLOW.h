#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 4 member(s).
class LRPC_FAST_CAUSAL_FLOW {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendNextCalls@LRPC_FAST_CAUSAL_FLOW@@UEAAJPEAVLRPC_BASE_CCALL@@H@Z
    virtual long SendNextCalls(LRPC_BASE_CCALL *, int);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetFlowOutOfSync@LRPC_FAST_CAUSAL_FLOW@@UEAAXK@Z
    virtual void SetFlowOutOfSync(unsigned long);
};
