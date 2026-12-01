#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 16 member(s).
class DCE_BINDING {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AddEndpoint@DCE_BINDING@@QEAAXPEAG@Z
    void AddEndpoint(unsigned short *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AddNetworkOption@DCE_BINDING@@QEAAJPEAG@Z
    long AddNetworkOption(unsigned short *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CompareWithoutSecurityOptions@DCE_BINDING@@QEAAHPEAV1@PEAH@Z
    int CompareWithoutSecurityOptions(DCE_BINDING *, int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CreateBindingHandle@DCE_BINDING@@QEAAPEAVBINDING_HANDLE@@PEAJ@Z
    BINDING_HANDLE * CreateBindingHandle(long *);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0DCE_BINDING@@QEAA@PEAGPEBG111PEAJ@Z
    DCE_BINDING(unsigned short *, unsigned short const *, unsigned short const *, unsigned short const *, unsigned short const *, long *);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0DCE_BINDING@@QEAA@PEAGPEAJ@Z
    DCE_BINDING(unsigned short *, long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DuplicateDceBinding@DCE_BINDING@@QEAAPEAV1@XZ
    DCE_BINDING * DuplicateDceBinding();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsHttpTransport@DCE_BINDING@@QEAAHXZ
    int IsHttpTransport();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsNamedPipeTransport@DCE_BINDING@@QEAAHXZ
    int IsNamedPipeTransport();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsNullEndpoint@DCE_BINDING@@QEAAHXZ
    int IsNullEndpoint();
    // Category: Method | Source: PDB Internal
    // Symbol: ?MakePartiallyBound@DCE_BINDING@@QEAAXXZ
    void MakePartiallyBound();
    // Category: Method | Source: PDB Internal
    // Symbol: ?MaybeMakePartiallyBound@DCE_BINDING@@QEAAHPEAU_RPC_CLIENT_INTERFACE@@PEAVRPC_UUID@@@Z
    int MaybeMakePartiallyBound(_RPC_CLIENT_INTERFACE *, RPC_UUID *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ObjectUuidCompose@DCE_BINDING@@QEAAPEAGPEAJ@Z
    unsigned short * ObjectUuidCompose(long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?StringBindingCompose@DCE_BINDING@@QEAAPEAGPEAVRPC_UUID@@H@Z
    unsigned short * StringBindingCompose(RPC_UUID *, int);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1DCE_BINDING@@QEAA@XZ
    ~DCE_BINDING();
};
