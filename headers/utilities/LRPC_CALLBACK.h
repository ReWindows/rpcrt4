#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 8 member(s).
class LRPC_CALLBACK {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreePeerResponseIfNecessary@LRPC_CALLBACK@@QEAAXXZ
    void FreePeerResponseIfNecessary();
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleCallbackReply@LRPC_CALLBACK@@QEAAXJPEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z
    void HandleCallbackReply(long, _LRPC_RESPONSE_MESSAGE *, RPCP_ALPC_MESSAGE_ATTRIBUTES *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleCallbackRequest@LRPC_CALLBACK@@QEAAXPEAU_LRPC_REQUEST_MESSAGE@@PEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z
    void HandleCallbackRequest(_LRPC_REQUEST_MESSAGE *, _LRPC_RESPONSE_MESSAGE *, RPCP_ALPC_MESSAGE_ATTRIBUTES *);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0LRPC_CALLBACK@@QEAA@PEAVLRPC_ADDRESS@@PEAJ@Z
    LRPC_CALLBACK(LRPC_ADDRESS *, long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?PostDispatch@LRPC_CALLBACK@@UEAAXPEAT_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA@@@Z
    virtual void PostDispatch(_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?PreDispatch@LRPC_CALLBACK@@UEAAXPEAT_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA@@@Z
    virtual void PreDispatch(_LRPC_CALLBACK_CLIENT_OR_SERVER_DATA *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendReceiveLoop@LRPC_CALLBACK@@QEAAJHPEAU_RPC_SYNTAX_IDENTIFIER@@PEAURPC_DISPATCH_TABLE@@PEAU_RPC_MESSAGE@@KHPEAVRPC_UUID@@PEAVLRPC_SBINDING@@@Z
    long SendReceiveLoop(int, _RPC_SYNTAX_IDENTIFIER *, RPC_DISPATCH_TABLE *, _RPC_MESSAGE *, unsigned long, int, RPC_UUID *, LRPC_SBINDING *);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1LRPC_CALLBACK@@QEAA@XZ
    ~LRPC_CALLBACK();
};
