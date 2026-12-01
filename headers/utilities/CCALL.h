#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 5 member(s).
class CCALL {
public:
    // Category: Method | Source: PE Export
    // Symbol: ?BindingHandleIsDestroyed@CCALL@@UEAAXXZ
    virtual void BindingHandleIsDestroyed();
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0CCALL@@QEAA@XZ
    CCALL();
    // Category: Method | Source: PDB Internal
    // Symbol: ?IssueNotification@CCALL@@UEAAHW4_RPC_ASYNC_EVENT@@@Z
    virtual int IssueNotification(int);
protected:
    // Category: Method | Source: PDB Internal
    // Symbol: ?IssueNotificationEntry@CCALL@@IEAAHW4_RPC_ASYNC_EVENT@@@Z
    int IssueNotificationEntry(int);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetDebugClientCallInformation@CCALL@@IEAAJPEAPEAUtagDebugClientCallInfo@@PEAHPEAPEAUtagDebugCallTargetInfo@@1PEAU_RPC_MESSAGE@@PEAUtagDebugThreadInfo@@H@Z
    long SetDebugClientCallInformation(tagDebugClientCallInfo * *, int *, tagDebugCallTargetInfo * *, int *, _RPC_MESSAGE *, tagDebugThreadInfo *, int);
};
