#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 8 member(s).
class LRPC_SCAUSAL_FLOW {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?DispatchQueuedCalls@LRPC_SCAUSAL_FLOW@@QEAAXHKPEAH@Z
    void DispatchQueuedCalls(int, unsigned long, int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FailQueuedCalls@LRPC_SCAUSAL_FLOW@@QEAAXJH@Z
    void FailQueuedCalls(long, int);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0LRPC_SCAUSAL_FLOW@@QEAA@_K@Z
    LRPC_SCAUSAL_FLOW(uint64_t);
    // Category: Method | Source: PDB Internal
    // Symbol: ?MaybeQueueCall@LRPC_SCAUSAL_FLOW@@QEAAJPEAVLRPC_SCALL@@PEAH1@Z
    long MaybeQueueCall(LRPC_SCALL *, int *, int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RecordCausalFlowOOMDispatchFailure@LRPC_SCAUSAL_FLOW@@QEAAHK@Z
    int RecordCausalFlowOOMDispatchFailure(unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RecordGapInFlow@LRPC_SCAUSAL_FLOW@@QEAAJKPEAVLRPC_SASSOCIATION@@@Z
    long RecordGapInFlow(unsigned long, LRPC_SASSOCIATION *);
};
