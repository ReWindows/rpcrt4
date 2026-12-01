#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 18 member(s).
class RPC_ADDRESS {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?CheckCompletionListUsage@RPC_ADDRESS@@UEAAXXZ
    virtual void CheckCompletionListUsage();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CleanupCachedSections@RPC_ADDRESS@@UEAAXXZ
    virtual void CleanupCachedSections();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CleanupIdleSContexts@RPC_ADDRESS@@UEAAXXZ
    virtual void CleanupIdleSContexts();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CleanupSparsePipes@RPC_ADDRESS@@UEAAXXZ
    virtual void CleanupSparsePipes();
    // Category: Method | Source: PDB Internal
    // Symbol: ?EncourageCallCleanup@RPC_ADDRESS@@UEAAXPEAVRPC_INTERFACE@@@Z
    virtual void EncourageCallCleanup(RPC_INTERFACE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?EquivalentDynamicEndpoint@RPC_ADDRESS@@QEAAJPEAG0PEAU_SECURITY_DESCRIPTOR@@KPEAVRPCP_INTERFACE_GROUP@@IPEAH@Z
    long EquivalentDynamicEndpoint(unsigned short *, unsigned short *, _SECURITY_DESCRIPTOR *, unsigned long, RPCP_INTERFACE_GROUP *, unsigned int, int *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetListNetworkAddress@RPC_ADDRESS@@QEAAPEAGI@Z
    unsigned short * GetListNetworkAddress(unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InqNumberOfActiveCalls@RPC_ADDRESS@@UEAAJXZ
    virtual long InqNumberOfActiveCalls();
    // Category: Method | Source: PDB Internal
    // Symbol: ?InquireBinding@RPC_ADDRESS@@QEAAPEAVBINDING_HANDLE@@PEAG@Z
    BINDING_HANDLE * InquireBinding(unsigned short *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?LinkToInterfaceIfNecessary@RPC_ADDRESS@@QEAAHPEAVMTMLinkSymmetric@@@Z
    int LinkToInterfaceIfNecessary(MTMLinkSymmetric *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?PnpNotify@RPC_ADDRESS@@UEAAXXZ
    virtual void PnpNotify();
    // Category: Method | Source: PDB Internal
    // Symbol: ?RestartAddress@RPC_ADDRESS@@QEAAJII@Z
    long RestartAddress(unsigned int, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SameEndpointAndProtocolSequence@RPC_ADDRESS@@QEAAHPEAG00@Z
    int SameEndpointAndProtocolSequence(unsigned short *, unsigned short *, unsigned short *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SameSecurityDescriptor@RPC_ADDRESS@@QEAAHPEAX@Z
    int SameSecurityDescriptor(void *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetEndpointAndStuff@RPC_ADDRESS@@QEAAJPEAG00IIPEAXKKPEAVRPCP_INTERFACE_GROUP@@@Z
    long SetEndpointAndStuff(unsigned short *, unsigned short *, unsigned short *, unsigned int, unsigned int, void *, unsigned long, unsigned long, RPCP_INTERFACE_GROUP *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?WaitForCalls@RPC_ADDRESS@@UEAAXXZ
    virtual void WaitForCalls();
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1RPC_ADDRESS@@UEAA@XZ
    virtual ~RPC_ADDRESS();
protected:
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0RPC_ADDRESS@@IEAA@XZ
    RPC_ADDRESS();
};
