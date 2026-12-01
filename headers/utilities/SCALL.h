#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 18 member(s).
class SCALL {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AddToActiveContextHandles@SCALL@@QEAAJPEAVServerContextHandle@@@Z
    long AddToActiveContextHandles(ServerContextHandle *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CompleteAsyncSecurityCallback@SCALL@@QEAAXJ@Z
    void CompleteAsyncSecurityCallback(long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DoPostDispatchProcessing@SCALL@@QEAAXXZ
    void DoPostDispatchProcessing();
    // Category: Method | Source: PDB Internal
    // Symbol: ?FindOrCreateAuditCacheEntry@SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z
    virtual long FindOrCreateAuditCacheEntry(RPC_INTERFACE *, SecurityCacheEntry * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ImpersonateClientContainer@SCALL@@UEAAJXZ
    virtual long ImpersonateClientContainer();
    // Category: Method | Source: PDB Internal
    // Symbol: ?InqClientTransportIdentity@SCALL@@UEAAJPEAVRPC_CLIENT_TRANSPORT_SEC_IDENTIFIER@@@Z
    virtual long InqClientTransportIdentity(RPC_CLIENT_TRANSPORT_SEC_IDENTIFIER *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?IssueNotification@SCALL@@UEAAHW4_RPC_ASYNC_EVENT@@@Z
    virtual int IssueNotification(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ReleaseAuditCacheEntry@SCALL@@UEAAXPEAVSecurityCacheEntry@@@Z
    virtual void ReleaseAuditCacheEntry(SecurityCacheEntry *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ReleaseCacheEntry@SCALL@@UEAAXPEAVSecurityCacheEntry@@@Z
    virtual void ReleaseCacheEntry(SecurityCacheEntry *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RemoveFromActiveContextHandles@SCALL@@QEAAPEAVServerContextHandle@@PEAV2@@Z
    ServerContextHandle * RemoveFromActiveContextHandles(ServerContextHandle *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RevertContainerImpersonation@SCALL@@UEAAJXZ
    virtual long RevertContainerImpersonation();
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0SCALL@@QEAA@XZ
    SCALL();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetTransportOption@SCALL@@UEAAXK_K@Z
    virtual void SetTransportOption(unsigned long, uint64_t);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SubscribeForNotification@SCALL@@QEAAJW4_RPC_NOTIFICATIONS@@W4_RPC_NOTIFICATION_TYPES@@PEAT_RPC_ASYNC_NOTIFICATION_INFO@@@Z
    long SubscribeForNotification(int, int, _RPC_ASYNC_NOTIFICATION_INFO *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TurnOnOffKeepAlives@SCALL@@UEAAJHKK@Z
    virtual long TurnOnOffKeepAlives(int, unsigned long, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?UnsubscribeForNotification@SCALL@@QEAAJW4_RPC_NOTIFICATIONS@@PEAK@Z
    long UnsubscribeForNotification(int, unsigned long *);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1SCALL@@UEAA@XZ
    virtual ~SCALL();
protected:
    // Category: Method | Source: PDB Internal
    // Symbol: ?IssueCallStatusChangeNotification@SCALL@@IEAAHW4_RPC_ASYNC_EVENT@@@Z
    int IssueCallStatusChangeNotification(int);
};
