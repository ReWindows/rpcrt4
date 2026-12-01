#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 7 member(s).
class LRPC_SCALLBACK {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?DealWithLargeResponse@LRPC_SCALLBACK@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long DealWithLargeResponse(_RPC_MESSAGE *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsLargeBufferInGetBuffer@LRPC_SCALLBACK@@UEAAHXZ
    virtual int IsLargeBufferInGetBuffer();
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0LRPC_SCALLBACK@@QEAA@PEAJPEAVLRPC_SCALL@@@Z
    LRPC_SCALLBACK(long *, LRPC_SCALL *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ReplyWithLargeData@LRPC_SCALLBACK@@UEAAJI@Z
    virtual long ReplyWithLargeData(unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ReplyWithSmallData@LRPC_SCALLBACK@@UEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAU_LRPC_RESPONSE_MESSAGE@@H@Z
    virtual long ReplyWithSmallData(_LRPC_REQUEST_MESSAGE *, _LRPC_RESPONSE_MESSAGE *, int);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1LRPC_SCALLBACK@@QEAA@XZ
    ~LRPC_SCALLBACK();
};
