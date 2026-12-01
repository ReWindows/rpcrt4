#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 4 member(s).
class OSF_CLIENT_MESSAGE_SENDER {
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AutoRetryCall@OSF_CLIENT_MESSAGE_SENDER@@CAJPEAU_RPC_MESSAGE@@HPEAVOSF_BINDING_HANDLE@@JPEAU_RPC_ASYNC_STATE@@@Z
    static long AutoRetryCall(_RPC_MESSAGE *, int, OSF_BINDING_HANDLE *, long, _RPC_ASYNC_STATE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?NegotiateTransferSyntaxAndGetBuffer@OSF_CLIENT_MESSAGE_SENDER@@CAJPEAU_RPC_MESSAGE@@PEAU_RPC_SYNTAX_IDENTIFIER@@PEAU_GUID@@@Z
    static long NegotiateTransferSyntaxAndGetBuffer(_RPC_MESSAGE *, _RPC_SYNTAX_IDENTIFIER *, _GUID *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Send@OSF_CLIENT_MESSAGE_SENDER@@CAJPEAU_RPC_MESSAGE@@PEAU_RPC_ASYNC_STATE@@PEAVOSF_BINDING_HANDLE@@@Z
    static long Send(_RPC_MESSAGE *, _RPC_ASYNC_STATE *, OSF_BINDING_HANDLE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendReceive@OSF_CLIENT_MESSAGE_SENDER@@CAJPEAU_RPC_MESSAGE@@PEAVOSF_BINDING_HANDLE@@@Z
    static long SendReceive(_RPC_MESSAGE *, OSF_BINDING_HANDLE *);
};
