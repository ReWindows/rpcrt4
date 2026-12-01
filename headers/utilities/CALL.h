#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 26 member(s).
class CALL {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AbortAsyncCall@CALL@@UEAAJK@Z
    virtual long AbortAsyncCall(unsigned long);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0CALL@@QEAA@XZ
    CALL();
    // Category: Method | Source: PDB Internal
    // Symbol: ?Cancel@CALL@@UEAAJPEAX@Z
    virtual long Cancel(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CancelAsyncCall@CALL@@UEAAJH@Z
    virtual long CancelAsyncCall(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CleanupSystemHandles@CALL@@UEAAHK@Z
    virtual int CleanupSystemHandles(unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CreateAndSetActivityId@CALL@@QEAAXXZ
    void CreateAndSetActivityId();
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeAPCInfo@CALL@@UEAAXPEAURPC_APC_INFO@@@Z
    virtual void FreeAPCInfo(RPC_APC_INFO *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?GenerateCorrelationID@CALL@@UEAAXAEAU_GUID@@@Z
    virtual void GenerateCorrelationID(_GUID &);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetCallStatus@CALL@@UEAAJXZ
    virtual long GetCallStatus();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetSystemHandle@CALL@@UEAAJKEKPEAPEAX@Z
    virtual long GetSystemHandle(unsigned long, unsigned char, unsigned long, void * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InqSecurityContext@CALL@@UEAAJPEAPEAX@Z
    virtual long InqSecurityContext(void * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InqSecurityContextKeyInfo@CALL@@UEAAJPEAX@Z
    virtual long InqSecurityContextKeyInfo(void *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsSystemHandleSet@CALL@@UEAAHXZ
    virtual int IsSystemHandleSet();
    // Category: Method | Source: PDB Internal
    // Symbol: ?ProcessEvent@CALL@@UEAAXXZ
    virtual void ProcessEvent();
    // Category: Method | Source: PDB Internal
    // Symbol: ?ProcessResponse@CALL@@UEAAXH@Z
    virtual void ProcessResponse(int);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetActivityIDFromThread@CALL@@QEAAXXZ
    void SetActivityIDFromThread();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetAsyncHandle@CALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z
    virtual long SetAsyncHandle(_RPC_ASYNC_STATE *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetSystemHandle@CALL@@UEAAJPEAXEKPEAK@Z
    virtual long SetSystemHandle(void *, unsigned char, unsigned long, unsigned long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TestCancel@CALL@@UEAAIXZ
    virtual unsigned int TestCancel();
    // Category: Method | Source: PDB Internal
    // Symbol: ?TransferActivityId@CALL@@QEAAHAEAU_GUID@@@Z
    int TransferActivityId(_GUID &);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1CALL@@UEAA@XZ
    virtual ~CALL();
protected:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AllocateReservedNotificationInfoIfNecessary@CALL@@IEAAJW4_RPC_ASYNC_EVENT@@W4_RPC_NOTIFICATION_TYPES@@@Z
    long AllocateReservedNotificationInfoIfNecessary(int, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeReservedNotificationInfo@CALL@@IEAAXW4_RPC_ASYNC_EVENT@@@Z
    void FreeReservedNotificationInfo(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?IssueNotificationMain@CALL@@IEAAXW4_RPC_NOTIFICATION_TYPES@@PEAT_RPC_ASYNC_NOTIFICATION_INFO@@PEAU_RPC_ASYNC_STATE@@W4_RPC_ASYNC_EVENT@@@Z
    void IssueNotificationMain(int, _RPC_ASYNC_NOTIFICATION_INFO *, _RPC_ASYNC_STATE *, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?QueueAPC@CALL@@IEAAXW4_RPC_ASYNC_EVENT@@PEAT_RPC_ASYNC_NOTIFICATION_INFO@@PEAU_RPC_ASYNC_STATE@@@Z
    void QueueAPC(int, _RPC_ASYNC_NOTIFICATION_INFO *, _RPC_ASYNC_STATE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?QueueIOCompletion@CALL@@IEAAXW4_RPC_ASYNC_EVENT@@PEAT_RPC_ASYNC_NOTIFICATION_INFO@@PEAU_RPC_ASYNC_STATE@@@Z
    void QueueIOCompletion(int, _RPC_ASYNC_NOTIFICATION_INFO *, _RPC_ASYNC_STATE *);
};
