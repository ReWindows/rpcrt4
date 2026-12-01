#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 9 member(s).
class CLIENT_IO_PROVIDER {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?Cancel@CLIENT_IO_PROVIDER@@QEAA?AW4tagLrpcCancelCleansing@@PEAVMUTEX@@PEAVLRPC_CLIENT_IO@@@Z
    int Cancel(MUTEX *, LRPC_CLIENT_IO *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Complete@CLIENT_IO_PROVIDER@@QEAAJPEAVMUTEX@@PEAVLRPC_CLIENT_IO@@HHJ@Z
    long Complete(MUTEX *, LRPC_CLIENT_IO *, int, int, long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CompleteOnePart@CLIENT_IO_PROVIDER@@QEAAXXZ
    void CompleteOnePart();
    // Category: Method | Source: PDB Internal
    // Symbol: ?Register@CLIENT_IO_PROVIDER@@QEAAJPEAVMUTEX@@PEAVLRPC_CLIENT_IO@@HH@Z
    long Register(MUTEX *, LRPC_CLIENT_IO *, int, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SignalAllIos@CLIENT_IO_PROVIDER@@QEAAXJPEAVMUTEX@@H@Z
    void SignalAllIos(long, MUTEX *, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SyncWait@CLIENT_IO_PROVIDER@@QEAAJKPEAVLRPC_CLIENT_IO@@PEAVMUTEX@@@Z
    long SyncWait(unsigned long, LRPC_CLIENT_IO *, MUTEX *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?UnregisterWithHandleLastIo@CLIENT_IO_PROVIDER@@QEAAHPEAVMUTEX@@PEAVLRPC_CLIENT_IO@@H@Z
    int UnregisterWithHandleLastIo(MUTEX *, LRPC_CLIENT_IO *, int);
protected:
    // Category: Method | Source: PDB Internal
    // Symbol: ?CancelAndWaitToDisappear@CLIENT_IO_PROVIDER@@IEAAXPEAVMUTEX@@PEAVLRPC_CLIENT_IO@@@Z
    void CancelAndWaitToDisappear(MUTEX *, LRPC_CLIENT_IO *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsClientIoInList@CLIENT_IO_PROVIDER@@IEAAHPEAVLRPC_CLIENT_IO@@@Z
    int IsClientIoInList(LRPC_CLIENT_IO *);
};
