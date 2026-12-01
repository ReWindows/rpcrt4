#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 10 member(s).
class LRPC_CLIENT_IO {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?FullReinitAsync@LRPC_CLIENT_IO@@QEAAXP6AXPEAX@Z0@Z
    void FullReinitAsync(void ( *)(void *), void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FullReinitSync@LRPC_CLIENT_IO@@QEAAXXZ
    void FullReinitSync();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetRole@LRPC_CLIENT_IO@@QEAA?AW4tagLrpcClientIoRoles@@XZ
    int GetRole();
    // Category: Method | Source: PDB Internal
    // Symbol: ?InvokeCallback@LRPC_CLIENT_IO@@QEAAXXZ
    void InvokeCallback();
    // Category: Method | Source: PDB Internal
    // Symbol: ?ReinitCommon@LRPC_CLIENT_IO@@QEAAXXZ
    void ReinitCommon();
    // Category: Method | Source: PDB Internal
    // Symbol: ?SignalAsync@LRPC_CLIENT_IO@@QEAAXJ@Z
    void SignalAsync(long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SignalSync@LRPC_CLIENT_IO@@QEAAXJ@Z
    void SignalSync(long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ThreadPoolInvokeCallback@LRPC_CLIENT_IO@@SAXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z
    static void ThreadPoolInvokeCallback(_TP_CALLBACK_INSTANCE *, void *);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1LRPC_CLIENT_IO@@QEAA@XZ
    ~LRPC_CLIENT_IO();
};
