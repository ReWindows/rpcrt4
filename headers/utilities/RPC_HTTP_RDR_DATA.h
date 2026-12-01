#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 8 member(s).
class RPC_HTTP_RDR_DATA {
public:
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsEqual@RPC_HTTP_RDR_DATA@@QEAAHPEBV1@@Z
    int IsEqual(RPC_HTTP_RDR_DATA const *);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0RPC_HTTP_RDR_DATA@@QEAA@PEBV0@PEAJ@Z
    RPC_HTTP_RDR_DATA(RPC_HTTP_RDR_DATA const *, long *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetCookieAuth@RPC_HTTP_RDR_DATA@@QEAAJPEBU_RPC_C_OPT_COOKIE_AUTH_DESCRIPTOR@@@Z
    long SetCookieAuth(_RPC_C_OPT_COOKIE_AUTH_DESCRIPTOR const *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetResourceTypeUuid@RPC_HTTP_RDR_DATA@@QEAAJPEBU_GUID@@@Z
    long SetResourceTypeUuid(_GUID const *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetSessionId@RPC_HTTP_RDR_DATA@@QEAAJPEBU_GUID@@@Z
    long SetSessionId(_GUID const *);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1RPC_HTTP_RDR_DATA@@QEAA@XZ
    ~RPC_HTTP_RDR_DATA();
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?CommonConstructor@RPC_HTTP_RDR_DATA@@AEAAJPEBU_GUID@@PEBU_RPC_C_OPT_COOKIE_AUTH_DESCRIPTOR@@0H@Z
    long CommonConstructor(_GUID const *, _RPC_C_OPT_COOKIE_AUTH_DESCRIPTOR const *, _GUID const *, int);
};
