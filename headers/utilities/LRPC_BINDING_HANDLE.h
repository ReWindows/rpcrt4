#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 34 member(s).
class LRPC_BINDING_HANDLE {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AbortAssociation@LRPC_BINDING_HANDLE@@UEAAXJPEAVLRPC_BASE_CCALL@@@Z
    virtual void AbortAssociation(long, LRPC_BASE_CCALL *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AddRecursiveCall@LRPC_BINDING_HANDLE@@QEAAHPEAVLRPC_CCALL@@@Z
    int AddRecursiveCall(LRPC_CCALL *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AllocateCall@LRPC_BINDING_HANDLE@@QEAAJPEAU_RPC_MESSAGE@@KPEAVLRPC_CAUSAL_FLOW@@PEAPEAVLRPC_CCALL@@@Z
    long AllocateCall(_RPC_MESSAGE *, unsigned long, LRPC_CAUSAL_FLOW *, LRPC_CCALL * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?BindingCopy@LRPC_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z
    virtual long BindingCopy(BINDING_HANDLE * *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?BindingReset@LRPC_BINDING_HANDLE@@UEAAJXZ
    virtual long BindingReset();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CallStateChangeNotify@LRPC_BINDING_HANDLE@@UEAAXW4tagLrpcCallStates@@PEAVLRPC_BASE_CCALL@@@Z
    virtual void CallStateChangeNotify(int, LRPC_BASE_CCALL *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CommitBindingCopy@LRPC_BINDING_HANDLE@@UEAAXPEAVLRPC_BASE_BINDING_HANDLE@@PEAX@Z
    virtual void CommitBindingCopy(LRPC_BASE_BINDING_HANDLE *, void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CopyBindingHandleWithFailurePath@LRPC_BINDING_HANDLE@@UEAAJPEAPEAX@Z
    virtual long CopyBindingHandleWithFailurePath(void * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?EnableCallbackIfNecessary@LRPC_BINDING_HANDLE@@QEAAJXZ
    long EnableCallbackIfNecessary();
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeEndpoint@LRPC_BINDING_HANDLE@@UEAAXXZ
    virtual void FreeEndpoint();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetDefaultEffectiveOnly@LRPC_BINDING_HANDLE@@UEAAHXZ
    virtual int GetDefaultEffectiveOnly();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetDefaultIdentityTracking@LRPC_BINDING_HANDLE@@UEAA?AW4tagLrpcIdentityTracking@@XZ
    virtual int GetDefaultIdentityTracking();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetEndpoint@LRPC_BINDING_HANDLE@@UEAAPEAGXZ
    virtual unsigned short * GetEndpoint();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetEndpointUnsafe@LRPC_BINDING_HANDLE@@UEAAPEAGXZ
    virtual unsigned short * GetEndpointUnsafe();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetErrorAndErrorClass@LRPC_BINDING_HANDLE@@UEAA?AVLRPC_ERROR_CLASS@@PEAJPEAVLRPC_BASE_CCALL@@@Z
    virtual LRPC_ERROR_CLASS GetErrorAndErrorClass(long *, LRPC_BASE_CCALL *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InquireAuthInformation@LRPC_BINDING_HANDLE@@UEAAPEAUCLIENT_AUTH_INFO@@XZ
    virtual CLIENT_AUTH_INFO * InquireAuthInformation();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsFastBindingHandle@LRPC_BINDING_HANDLE@@UEAAHXZ
    virtual int IsFastBindingHandle();
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0LRPC_BINDING_HANDLE@@QEAA@PEAJ@Z
    LRPC_BINDING_HANDLE(long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?NegotiateTransferSyntax@LRPC_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long NegotiateTransferSyntax(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?PrepareBindingHandle@LRPC_BINDING_HANDLE@@UEAAJPEAVTRANS_INFO@@PEAVDCE_BINDING@@@Z
    virtual long PrepareBindingHandle(TRANS_INFO *, DCE_BINDING *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?PrepareForCallbackIfNecessary@LRPC_BINDING_HANDLE@@QEAAJXZ
    long PrepareForCallbackIfNecessary();
    // Category: Method | Source: PDB Internal
    // Symbol: ?PrepareForRetry@LRPC_BINDING_HANDLE@@UEAAJJPEAVLRPC_BIND_CCALL@@@Z
    virtual long PrepareForRetry(long, LRPC_BIND_CCALL *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RemoveRecursiveCall@LRPC_BINDING_HANDLE@@QEAAXH@Z
    void RemoveRecursiveCall(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RollbackBindingCopy@LRPC_BINDING_HANDLE@@UEAAXPEAX@Z
    virtual void RollbackBindingCopy(void *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetAuthInformation@LRPC_BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z
    virtual long SetAuthInformation(unsigned short *, unsigned long, unsigned long, void *, void *, unsigned long, SECURITY_CREDENTIALS *, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, void *, void *, int, int, void *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetEndpoint@LRPC_BINDING_HANDLE@@UEAAXPEAG@Z
    virtual void SetEndpoint(unsigned short *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ToStringBinding@LRPC_BINDING_HANDLE@@UEAAJPEAPEAG@Z
    virtual long ToStringBinding(unsigned short * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Unbind@LRPC_BINDING_HANDLE@@UEAAXH@Z
    virtual void Unbind(int);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1LRPC_BINDING_HANDLE@@UEAA@XZ
    virtual ~LRPC_BINDING_HANDLE();
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AssociationReady@LRPC_BINDING_HANDLE@@EEAAXXZ
    virtual void AssociationReady();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CleanupOrphanedCasaulFlowEntries@LRPC_BINDING_HANDLE@@AEAAXXZ
    void CleanupOrphanedCasaulFlowEntries();
    // Category: Method | Source: PDB Internal
    // Symbol: ?FindOrCreateCausalFlow@LRPC_BINDING_HANDLE@@AEAAJPEAPEAVLRPC_CAUSAL_FLOW@@@Z
    long FindOrCreateCausalFlow(LRPC_CAUSAL_FLOW * *);
};
