#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 5 member(s).
class LPC_NORMALIZED_SID {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?CancelPrepareIteration@LPC_NORMALIZED_SID@@QEAA?AW4tagLrpcCancelCleansing@@PEAVLRPC_CLIENT_IO@@@Z
    int CancelPrepareIteration(LRPC_CLIENT_IO *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?IterateAndVerify@LPC_NORMALIZED_SID@@QEAAJPEAV1@PEAVLRPC_CASSOCIATION@@@Z
    long IterateAndVerify(LPC_NORMALIZED_SID *, LRPC_CASSOCIATION *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?PrepareIteration@LPC_NORMALIZED_SID@@QEAAJHPEAVLRPC_CLIENT_IO@@K@Z
    long PrepareIteration(int, LRPC_CLIENT_IO *, unsigned long);
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeOldSid@LPC_NORMALIZED_SID@@AEAAXXZ
    void FreeOldSid();
    // Category: Method | Source: PDB Internal
    // Symbol: ?PrepareIterationInternal@LPC_NORMALIZED_SID@@AEAAJPEAV1@PEAVLRPC_CASSOCIATION@@HPEAVLRPC_CLIENT_IO@@K@Z
    long PrepareIterationInternal(LPC_NORMALIZED_SID *, LRPC_CASSOCIATION *, int, LRPC_CLIENT_IO *, unsigned long);
};
