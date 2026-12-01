#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 10 member(s).
class BASE_CONNECTION {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?CleanupPartialReceiveQuotaIfNecessary@BASE_CONNECTION@@QEAAXXZ
    void CleanupPartialReceiveQuotaIfNecessary();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CompleteConnectionRelocation@BASE_CONNECTION@@UEAAXXZ
    virtual void CompleteConnectionRelocation();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsIoStarting@BASE_CONNECTION@@QEAAHXZ
    int IsIoStarting();
    // Category: Method | Source: PDB Internal
    // Symbol: ?PrepareConnectionRelocation@BASE_CONNECTION@@UEAAXXZ
    virtual void PrepareConnectionRelocation();
    // Category: Method | Source: PDB Internal
    // Symbol: ?ProcessRead@BASE_CONNECTION@@UEAAJKPEAPEAEPEAI@Z
    virtual long ProcessRead(unsigned long, unsigned char * *, unsigned int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ReleasePartialReceiveQuotaIfNecessary@BASE_CONNECTION@@QEAAXXZ
    void ReleasePartialReceiveQuotaIfNecessary();
    // Category: Method | Source: PDB Internal
    // Symbol: ?ReleasePartialReceiveReserveIfNecessary@BASE_CONNECTION@@QEAAXXZ
    void ReleasePartialReceiveReserveIfNecessary();
    // Category: Method | Source: PDB Internal
    // Symbol: ?RequestPartialReceiveQuota@BASE_CONNECTION@@QEAAHK@Z
    int RequestPartialReceiveQuota(unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RestoreKeepAlivesIfNecessary@BASE_CONNECTION@@UEAAJPEAXH@Z
    virtual long RestoreKeepAlivesIfNecessary(void *, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TurnOnKeepAlivesTemp@BASE_CONNECTION@@UEAAJPEAXHKK@Z
    virtual long TurnOnKeepAlivesTemp(void *, int, unsigned long, unsigned long);
};
