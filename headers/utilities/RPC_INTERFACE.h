#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 36 member(s).
class RPC_INTERFACE {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?BeginAutoListenCall@RPC_INTERFACE@@QEAAXH@Z
    void BeginAutoListenCall(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?BeginNullManagerCall@RPC_INTERFACE@@QEAAXXZ
    void BeginNullManagerCall();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CheckAuditCachedSuccess@RPC_INTERFACE@@QEAAHPEAVSCALL@@PEAVSecurityCacheEntry@@@Z
    int CheckAuditCachedSuccess(SCALL *, SecurityCacheEntry *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CheckForCachedSuccess@RPC_INTERFACE@@QEAAHPEAVSCALL@@PEAVSecurityCacheEntry@@@Z
    int CheckForCachedSuccess(SCALL *, SecurityCacheEntry *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DispatchToStub@RPC_INTERFACE@@QEAAJPEAU_RPC_MESSAGE@@IHPEAJPEAVRPCP_INTERFACE_GROUP@@@Z
    long DispatchToStub(_RPC_MESSAGE *, unsigned int, int, long *, RPCP_INTERFACE_GROUP *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DispatchToStubWithObject@RPC_INTERFACE@@QEAAJPEAU_RPC_MESSAGE@@PEAVRPC_UUID@@IHPEAJPEAVRPCP_INTERFACE_GROUP@@@Z
    long DispatchToStubWithObject(_RPC_MESSAGE *, RPC_UUID *, unsigned int, int, long *, RPCP_INTERFACE_GROUP *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DoAsyncSecurityCallback@RPC_INTERFACE@@QEAAJPEAX@Z
    long DoAsyncSecurityCallback(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DoAuditCacheSuccess@RPC_INTERFACE@@QEAAXPEAVSCALL@@PEAVSecurityCacheEntry@@@Z
    void DoAuditCacheSuccess(SCALL *, SecurityCacheEntry *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DoCacheSuccess@RPC_INTERFACE@@QEAAXPEAVSCALL@@PEAVSecurityCacheEntry@@@Z
    void DoCacheSuccess(SCALL *, SecurityCacheEntry *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DoSecurityCallbackHelper@RPC_INTERFACE@@QEAAJPEAXPEAH@Z
    long DoSecurityCallbackHelper(void *, int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DoSyncSecurityCallback@RPC_INTERFACE@@QEAAJPEAX@Z
    long DoSyncSecurityCallback(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?EndAutoListenCall@RPC_INTERFACE@@QEAAXH@Z
    void EndAutoListenCall(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?EndCall@RPC_INTERFACE@@QEAAXIH@Z
    void EndCall(unsigned int, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?EndNullManagerCall@RPC_INTERFACE@@QEAAXXZ
    void EndNullManagerCall();
    // Category: Method | Source: PDB Internal
    // Symbol: ?EnforceInterfaceSecurityDescriptor@RPC_INTERFACE@@QEAAJPEAX@Z
    long EnforceInterfaceSecurityDescriptor(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?EpAdd@RPC_INTERFACE@@QEAAXPEAU_FwEp@@@Z
    void EpAdd(_FwEp *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?EpAddOn@RPC_INTERFACE@@QEAAXPEAU_FwEps@@@Z
    void EpAddOn(_FwEps *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?EpDelete@RPC_INTERFACE@@QEAAXPEAU_FwEp@@@Z
    void EpDelete(_FwEp *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FindInterfaceManager@RPC_INTERFACE@@QEAAPEAVRPC_INTERFACE_MANAGER@@PEAVRPC_UUID@@@Z
    RPC_INTERFACE_MANAGER * FindInterfaceManager(RPC_UUID *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetEpAddAddrForEp@RPC_INTERFACE@@QEAAPEAVRPC_ADDRESS@@PEAU_FwEp@@@Z
    RPC_ADDRESS * GetEpAddAddrForEp(_FwEp *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetSelectedTransferSyntaxAndDispatchTable@RPC_INTERFACE@@QEAAXHPEAPEAU_RPC_SYNTAX_IDENTIFIER@@PEAPEAURPC_DISPATCH_TABLE@@@Z
    void GetSelectedTransferSyntaxAndDispatchTable(int, _RPC_SYNTAX_IDENTIFIER * *, RPC_DISPATCH_TABLE * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InquireInterfaceId@RPC_INTERFACE@@QEAAPEAU_RPC_IF_ID@@XZ
    _RPC_IF_ID * InquireInterfaceId();
    // Category: Method | Source: PDB Internal
    // Symbol: ?InquireManagerEpv@RPC_INTERFACE@@QEAAJPEAVRPC_UUID@@PEAPEAX@Z
    long InquireManagerEpv(RPC_UUID *, void * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InterfaceExported@RPC_INTERFACE@@QEAAJPEAU_UUID_VECTOR@@PEAEH@Z
    long InterfaceExported(_UUID_VECTOR *, unsigned char *, int);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsSecure@RPC_INTERFACE@@QEAAHXZ
    int IsSecure();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsSecurityCallbackReqd@RPC_INTERFACE@@QEAAHPEAX@Z
    int IsSecurityCallbackReqd(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?NeedsUnregistration@RPC_INTERFACE@@QEAAHPEAVRPC_UUID@@@Z
    int NeedsUnregistration(RPC_UUID *);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0RPC_INTERFACE@@QEAA@PEAU_RPC_SERVER_INTERFACE@@PEAVRPC_SERVER@@IIIP6AJPEAX2@Z2PEAJPEAVRPCP_INTERFACE_GROUP@@@Z
    RPC_INTERFACE(_RPC_SERVER_INTERFACE *, RPC_SERVER *, unsigned int, unsigned int, unsigned int, long ( *)(void *, void *), void *, long *, RPCP_INTERFACE_GROUP *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RegisterTypeManager@RPC_INTERFACE@@QEAAJPEAVRPC_UUID@@PEAX@Z
    long RegisterTypeManager(RPC_UUID *, void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SelectTransferSyntax@RPC_INTERFACE@@QEAAIPEAU_RPC_SYNTAX_IDENTIFIER@@I0PEAH11@Z
    unsigned int SelectTransferSyntax(_RPC_SYNTAX_IDENTIFIER *, unsigned int, _RPC_SYNTAX_IDENTIFIER *, int *, int *, int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?UnregisterManagerEpv@RPC_INTERFACE@@QEAAJPEAVRPC_UUID@@I@Z
    long UnregisterManagerEpv(RPC_UUID *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?UpdateRpcInterfaceInformation@RPC_INTERFACE@@QEAAJPEAU_RPC_SERVER_INTERFACE@@IIIP6AJPEAX1@Z1PEAVRPCP_INTERFACE_GROUP@@@Z
    long UpdateRpcInterfaceInformation(_RPC_SERVER_INTERFACE *, unsigned int, unsigned int, unsigned int, long ( *)(void *, void *), void *, RPCP_INTERFACE_GROUP *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?WaitForCalls@RPC_INTERFACE@@QEAAXPEAVRPC_UUID@@@Z
    void WaitForCalls(RPC_UUID *);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1RPC_INTERFACE@@QEAA@XZ
    ~RPC_INTERFACE();
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?DispatchToStubWorker@RPC_INTERFACE@@AEAAJPEAU_RPC_MESSAGE@@IHPEAJ@Z
    long DispatchToStubWorker(_RPC_MESSAGE *, unsigned int, int, long *);
};
