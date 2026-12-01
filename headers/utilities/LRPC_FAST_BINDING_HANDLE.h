#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 31 member(s).
class LRPC_FAST_BINDING_HANDLE {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AbortAssociation@LRPC_FAST_BINDING_HANDLE@@UEAAXJPEAVLRPC_BASE_CCALL@@@Z
    virtual void AbortAssociation(long, LRPC_BASE_CCALL *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AllocateCall@LRPC_FAST_BINDING_HANDLE@@QEAAJHKPEAU_RPC_CLIENT_INTERFACE@@PEAPEAVLRPC_FAST_BIND_CCALL@@@Z
    long AllocateCall(int, unsigned long, _RPC_CLIENT_INTERFACE *, LRPC_FAST_BIND_CCALL * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Bind@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAU_RPC_ASYNC_STATE@@PEAX@Z
    virtual long Bind(_RPC_ASYNC_STATE *, void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?BindingCopy@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z
    virtual long BindingCopy(BINDING_HANDLE * *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CallStateChangeNotify@LRPC_FAST_BINDING_HANDLE@@UEAAXW4tagLrpcCallStates@@PEAVLRPC_BASE_CCALL@@@Z
    virtual void CallStateChangeNotify(int, LRPC_BASE_CCALL *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CommitBindingCopy@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAVLRPC_BASE_BINDING_HANDLE@@PEAX@Z
    virtual void CommitBindingCopy(LRPC_BASE_BINDING_HANDLE *, void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CopyBindingHandleWithFailurePath@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAX@Z
    virtual long CopyBindingHandleWithFailurePath(void * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CopyBindingHandleWithoutFailurePath@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAVLRPC_BASE_BINDING_HANDLE@@@Z
    virtual void CopyBindingHandleWithoutFailurePath(LRPC_BASE_BINDING_HANDLE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeEndpoint@LRPC_FAST_BINDING_HANDLE@@UEAAXXZ
    virtual void FreeEndpoint();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetCallStatus@LRPC_FAST_BINDING_HANDLE@@UEAAJXZ
    virtual long GetCallStatus();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetDefaultEffectiveOnly@LRPC_FAST_BINDING_HANDLE@@UEAAHXZ
    virtual int GetDefaultEffectiveOnly();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetDefaultIdentityTracking@LRPC_FAST_BINDING_HANDLE@@UEAA?AW4tagLrpcIdentityTracking@@XZ
    virtual int GetDefaultIdentityTracking();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetEndpoint@LRPC_FAST_BINDING_HANDLE@@UEAAPEAGXZ
    virtual unsigned short * GetEndpoint();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetEndpointUnsafe@LRPC_FAST_BINDING_HANDLE@@UEAAPEAGXZ
    virtual unsigned short * GetEndpointUnsafe();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetErrorAndErrorClass@LRPC_FAST_BINDING_HANDLE@@UEAA?AVLRPC_ERROR_CLASS@@PEAJPEAVLRPC_BASE_CCALL@@@Z
    virtual LRPC_ERROR_CLASS GetErrorAndErrorClass(long *, LRPC_BASE_CCALL *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsFastBindingHandle@LRPC_FAST_BINDING_HANDLE@@UEAAHXZ
    virtual int IsFastBindingHandle();
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0LRPC_FAST_BINDING_HANDLE@@QEAA@PEAU_RPC_BINDING_HANDLE_TEMPLATE_V1_W@@PEAU_RPC_BINDING_HANDLE_SECURITY_V1_W@@PEAU_RPC_BINDING_HANDLE_OPTIONS_V1@@PEAJ@Z
    LRPC_FAST_BINDING_HANDLE(_RPC_BINDING_HANDLE_TEMPLATE_V1_W *, _RPC_BINDING_HANDLE_SECURITY_V1_W *, _RPC_BINDING_HANDLE_OPTIONS_V1*, long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?NegotiateTransferSyntax@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long NegotiateTransferSyntax(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?PrepareForRetry@LRPC_FAST_BINDING_HANDLE@@UEAAJJPEAVLRPC_BIND_CCALL@@@Z
    virtual long PrepareForRetry(long, LRPC_BIND_CCALL *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ResetBindState@LRPC_FAST_BINDING_HANDLE@@QEAAXH@Z
    void ResetBindState(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RollbackBindingCopy@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAX@Z
    virtual void RollbackBindingCopy(void *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetAuthInformation@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z
    virtual long SetAuthInformation(unsigned short *, unsigned long, unsigned long, void *, void *, unsigned long, SECURITY_CREDENTIALS *, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, void *, void *, int, int, void *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetEndpoint@LRPC_FAST_BINDING_HANDLE@@UEAAXPEAG@Z
    virtual void SetEndpoint(unsigned short *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetTransportOption@LRPC_FAST_BINDING_HANDLE@@UEAAJK_K@Z
    virtual long SetTransportOption(unsigned long, uint64_t);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ToStringBinding@LRPC_FAST_BINDING_HANDLE@@UEAAJPEAPEAG@Z
    virtual long ToStringBinding(unsigned short * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Unbind@LRPC_FAST_BINDING_HANDLE@@UEAAXH@Z
    virtual void Unbind(int);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1LRPC_FAST_BINDING_HANDLE@@UEAA@XZ
    virtual ~LRPC_FAST_BINDING_HANDLE();
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AssociationReady@LRPC_FAST_BINDING_HANDLE@@EEAAXXZ
    virtual void AssociationReady();
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0LRPC_FAST_BINDING_HANDLE@@AEAA@PEAJ@Z
    LRPC_FAST_BINDING_HANDLE(long *);
};
