#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 14 member(s).
class RPCP_INTERFACE_GROUP {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?BeginActivity@RPCP_INTERFACE_GROUP@@QEAAXXZ
    void BeginActivity();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CancelIdleTimer@RPCP_INTERFACE_GROUP@@QEAAXXZ
    void CancelIdleTimer();
    // Category: Method | Source: PDB Internal
    // Symbol: ?EndActivity@RPCP_INTERFACE_GROUP@@QEAAXXZ
    void EndActivity();
    // Category: Method | Source: PDB Internal
    // Symbol: ?IdlePeriodInSeconds@RPCP_INTERFACE_GROUP@@QEAAKXZ
    unsigned long IdlePeriodInSeconds();
    // Category: Method | Source: PDB Internal
    // Symbol: ?PerformIdleChangeNotification@RPCP_INTERFACE_GROUP@@QEAAXXZ
    void PerformIdleChangeNotification();
    // Category: Method | Source: PDB Internal
    // Symbol: ?PruneForEpRegistration@RPCP_INTERFACE_GROUP@@QEAAJXZ
    long PruneForEpRegistration();
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0RPCP_INTERFACE_GROUP@@QEAA@PEAURPC_INTERFACE_TEMPLATEW@@KPEAURPC_ENDPOINT_TEMPLATEW@@KKP6AXPEAX2K@Z2PEAJ@Z
    RPCP_INTERFACE_GROUP(RPC_INTERFACE_TEMPLATEW *, unsigned long, RPC_ENDPOINT_TEMPLATEW *, unsigned long, unsigned long, void ( *)(void *, void *, unsigned long), void *, long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RestartIdleTimer@RPCP_INTERFACE_GROUP@@QEAAXXZ
    void RestartIdleTimer();
    // Category: Method | Source: PDB Internal
    // Symbol: ?RundownContextHandles@RPCP_INTERFACE_GROUP@@QEAAXPEAU_RPC_SERVER_INTERFACE@@H@Z
    void RundownContextHandles(_RPC_SERVER_INTERFACE *, int);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1RPCP_INTERFACE_GROUP@@UEAA@XZ
    virtual ~RPCP_INTERFACE_GROUP();
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?Cleanup@RPCP_INTERFACE_GROUP@@AEAAXXZ
    void Cleanup();
    // Category: Method | Source: PDB Internal
    // Symbol: ?PostIdleChangeNotification@RPCP_INTERFACE_GROUP@@AEAAXXZ
    void PostIdleChangeNotification();
};
