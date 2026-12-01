#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 9 member(s).
class LRPC_CAUSAL_FLOW {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AddToFlow@LRPC_CAUSAL_FLOW@@QEAAXPEAVLRPC_CCALL@@@Z
    void AddToFlow(LRPC_CCALL *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CancelCallIfThere@LRPC_CAUSAL_FLOW@@QEAAXPEAVLRPC_CCALL@@@Z
    void CancelCallIfThere(LRPC_CCALL *);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0LRPC_CAUSAL_FLOW@@QEAA@PEAVLRPC_BINDING_HANDLE@@@Z
    LRPC_CAUSAL_FLOW(LRPC_BINDING_HANDLE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RemoveFromFlow@LRPC_CAUSAL_FLOW@@QEAAXPEAVLRPC_CCALL@@@Z
    void RemoveFromFlow(LRPC_CCALL *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendNextCalls@LRPC_CAUSAL_FLOW@@UEAAJPEAVLRPC_BASE_CCALL@@H@Z
    virtual long SendNextCalls(LRPC_BASE_CCALL *, int);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetFlowOutOfSync@LRPC_CAUSAL_FLOW@@UEAAXK@Z
    virtual void SetFlowOutOfSync(unsigned long);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1LRPC_CAUSAL_FLOW@@UEAA@XZ
    virtual ~LRPC_CAUSAL_FLOW();
};
