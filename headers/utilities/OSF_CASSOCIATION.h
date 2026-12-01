#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 30 member(s).
class OSF_CASSOCIATION {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AllocateOrInitCCall@OSF_CASSOCIATION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAU_RPC_MESSAGE@@PEAUCLIENT_AUTH_INFO@@HPEAPEAVOSF_CCALL@@PEAH@Z
    long AllocateOrInitCCall(OSF_BINDING_HANDLE *, _RPC_MESSAGE *, CLIENT_AUTH_INFO *, int, OSF_CCALL * *, int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CleanupConnectionList@OSF_CASSOCIATION@@QEAAXPEAVRPC_TOKEN@@@Z
    void CleanupConnectionList(RPC_TOKEN *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ConnectionAborted@OSF_CASSOCIATION@@QEAAHPEAVOSF_CCONNECTION@@@Z
    int ConnectionAborted(OSF_CCONNECTION *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DereferenceToken@OSF_CASSOCIATION@@QEAAXPEAVRPC_TOKEN@@@Z
    void DereferenceToken(RPC_TOKEN *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DestroyBinding@OSF_CASSOCIATION@@QEAAXPEAVOSF_BINDING@@@Z
    void DestroyBinding(OSF_BINDING *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DoesBindingForInterfaceExist@OSF_CASSOCIATION@@QEAAHPEAU_RPC_CLIENT_INTERFACE@@@Z
    int DoesBindingForInterfaceExist(_RPC_CLIENT_INTERFACE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FindIdleConnection@OSF_CASSOCIATION@@QEAAPEAVOSF_CCONNECTION@@XZ
    OSF_CCONNECTION * FindIdleConnection();
    // Category: Method | Source: PDB Internal
    // Symbol: ?FindOrCreateToken@OSF_CASSOCIATION@@QEAAJPEAXPEAU_LUID@@PEAPEAVRPC_TOKEN@@PEAH@Z
    long FindOrCreateToken(void *, _LUID *, RPC_TOKEN * *, int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeAllBindings@OSF_CASSOCIATION@@QEAAXXZ
    void FreeAllBindings();
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeResolverHint@OSF_CASSOCIATION@@QEAAXPEAX@Z
    void FreeResolverHint(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?IncrementCount@OSF_CASSOCIATION@@QEAAXXZ
    void IncrementCount();
    // Category: Method | Source: PDB Internal
    // Symbol: ?LockAssocGroupId@OSF_CASSOCIATION@@QEAAXW4AssocGroupIdLockMode@@@Z
    void LockAssocGroupId(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?NotifyConnectionBindCompleted@OSF_CASSOCIATION@@QEAAXXZ
    void NotifyConnectionBindCompleted();
    // Category: Method | Source: PDB Internal
    // Symbol: ?NotifyConnectionBindInProgress@OSF_CASSOCIATION@@QEAAXXZ
    void NotifyConnectionBindInProgress();
    // Category: Method | Source: PDB Internal
    // Symbol: ?NotifyConnectionClosed@OSF_CASSOCIATION@@QEAAXXZ
    void NotifyConnectionClosed();
    // Category: Method | Source: PDB Internal
    // Symbol: ?NotifyConnectionOpen@OSF_CASSOCIATION@@QEAAXXZ
    void NotifyConnectionOpen();
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0OSF_CASSOCIATION@@QEAA@PEAVDCE_BINDING@@PEAVTRANS_INFO@@PEAVRPC_HTTP_RDR_DATA@@PEAJ@Z
    OSF_CASSOCIATION(DCE_BINDING *, TRANS_INFO *, RPC_HTTP_RDR_DATA *, long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?OsfDeleteLingeringAssociations@OSF_CASSOCIATION@@SAXXZ
    static void OsfDeleteLingeringAssociations();
    // Category: Method | Source: PDB Internal
    // Symbol: ?ReferenceToken@OSF_CASSOCIATION@@QEAAXPEAVRPC_TOKEN@@@Z
    void ReferenceToken(RPC_TOKEN *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ResetAssociation@OSF_CASSOCIATION@@QEAAXXZ
    void ResetAssociation();
    // Category: Method | Source: PDB Internal
    // Symbol: ?ShutdownRequested@OSF_CASSOCIATION@@QEAAXJPEAVOSF_CCONNECTION@@@Z
    void ShutdownRequested(long, OSF_CCONNECTION *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ToStringBinding@OSF_CASSOCIATION@@UEAAJPEAPEAGPEAVRPC_UUID@@@Z
    virtual long ToStringBinding(unsigned short * *, RPC_UUID *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?UnBind@OSF_CASSOCIATION@@QEAAXXZ
    void UnBind();
    // Category: Method | Source: PDB Internal
    // Symbol: ?UnlockAssocGroupId@OSF_CASSOCIATION@@QEAAXW4AssocGroupIdLockMode@@@Z
    void UnlockAssocGroupId(int);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1OSF_CASSOCIATION@@UEAA@XZ
    virtual ~OSF_CASSOCIATION();
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?ForceIdleLeastEfficientConnection@OSF_CASSOCIATION@@AEAAXXZ
    void ForceIdleLeastEfficientConnection();
    // Category: Method | Source: PDB Internal
    // Symbol: ?LookForExistingConnection@OSF_CASSOCIATION@@AEAAJHHKPEAUCLIENT_AUTH_INFO@@W4tagNamedPipeType@@PEAHHPEAPEAVOSF_CCONNECTION@@2PEAW4OSF_CCALL_STATE@@PEAPEAVCSECURITY_CONTEXT@@@Z
    long LookForExistingConnection(int, int, unsigned long, CLIENT_AUTH_INFO *, int, int *, int, OSF_CCONNECTION * *, int *, int *, CSECURITY_CONTEXT * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ProcessBindAckOrNak@OSF_CASSOCIATION@@AEAAJPEAUrpcconn_common@@IPEAVOSF_CCONNECTION@@PEAVOSF_CCALL@@PEAPEAVOSF_BINDING@@PEAW4FAILURE_COUNT_STATE@@@Z
    long ProcessBindAckOrNak(rpcconn_common *, unsigned int, OSF_CCONNECTION *, OSF_CCALL *, OSF_BINDING * *, int *);
};
