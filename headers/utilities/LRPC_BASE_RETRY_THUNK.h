#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 2 member(s).
class LRPC_BASE_RETRY_THUNK {
public:
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsRetryErrorCode@LRPC_BASE_RETRY_THUNK@@QEAAHJ@Z
    int IsRetryErrorCode(long);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0LRPC_BASE_RETRY_THUNK@@QEAA@PEAVLRPC_CLIENT_IO@@PEAVCLIENT_IO_PROVIDER@@PEAVMUTEX@@P6AJ10PEAV0@@ZPEBJ@Z
    LRPC_BASE_RETRY_THUNK(LRPC_CLIENT_IO *, CLIENT_IO_PROVIDER *, MUTEX *, long ( *)(CLIENT_IO_PROVIDER *, LRPC_CLIENT_IO *, LRPC_BASE_RETRY_THUNK *), long const *);
};
