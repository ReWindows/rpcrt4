#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 9 member(s).
class LRPC_CCALLBACK {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?DealWithLargeResponse@LRPC_CCALLBACK@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long DealWithLargeResponse(_RPC_MESSAGE *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsLargeBufferInGetBuffer@LRPC_CCALLBACK@@UEAAHXZ
    virtual int IsLargeBufferInGetBuffer();
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0LRPC_CCALLBACK@@QEAA@PEAJPEAVLRPC_CCALL@@@Z
    LRPC_CCALLBACK(long *, LRPC_CCALL *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?PostDispatch@LRPC_CCALLBACK@@UEAAXPEAT_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA@@@Z
    virtual void PostDispatch(_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?PreDispatch@LRPC_CCALLBACK@@UEAAXPEAT_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA@@@Z
    virtual void PreDispatch(_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ReplyWithLargeData@LRPC_CCALLBACK@@UEAAJI@Z
    virtual long ReplyWithLargeData(unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ReplyWithSmallData@LRPC_CCALLBACK@@UEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAU_LRPC_RESPONSE_MESSAGE@@H@Z
    virtual long ReplyWithSmallData(_LRPC_REQUEST_MESSAGE *, _LRPC_RESPONSE_MESSAGE *, int);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1LRPC_CCALLBACK@@QEAA@XZ
    ~LRPC_CCALLBACK();
};
