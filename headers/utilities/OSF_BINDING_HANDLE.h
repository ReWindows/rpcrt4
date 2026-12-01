#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 41 member(s).
class OSF_BINDING_HANDLE {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AcquireCredentialsForTokenIfNecessary@OSF_BINDING_HANDLE@@QEAAJPEAPEAX@Z
    long AcquireCredentialsForTokenIfNecessary(void * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AcquireTokenForTransport@OSF_BINDING_HANDLE@@QEAAJPEAPEAX@Z
    long AcquireTokenForTransport(void * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AddRecursiveEntry@OSF_BINDING_HANDLE@@QEAAJPEAVOSF_CCALL@@PEAU_RPC_CLIENT_INTERFACE@@@Z
    long AddRecursiveEntry(OSF_CCALL *, _RPC_CLIENT_INTERFACE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AddReference@OSF_BINDING_HANDLE@@UEAAXXZ
    virtual void AddReference();
    // Category: Method | Source: PDB Internal
    // Symbol: ?AllocateCCall@OSF_BINDING_HANDLE@@QEAAJPEAPEAVOSF_CCALL@@PEAU_RPC_MESSAGE@@PEAHH@Z
    long AllocateCCall(OSF_CCALL * *, _RPC_MESSAGE *, int *, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AllocateCCallAsync@OSF_BINDING_HANDLE@@QEAAJPEAVOSF_CCALL@@@Z
    long AllocateCCallAsync(OSF_CCALL *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?BindingCopy@OSF_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z
    virtual long BindingCopy(BINDING_HANDLE * *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?BindingFree@OSF_BINDING_HANDLE@@UEAAXXZ
    virtual void BindingFree();
    // Category: Method | Source: PDB Internal
    // Symbol: ?BindingReset@OSF_BINDING_HANDLE@@UEAAJXZ
    virtual long BindingReset();
    // Category: Method | Source: PDB Internal
    // Symbol: ?ConstructSPN@OSF_BINDING_HANDLE@@UEAAJPEAPEAG@Z
    virtual long ConstructSPN(unsigned short * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FindOrCreateAssociation@OSF_BINDING_HANDLE@@QEAAPEAVOSF_CASSOCIATION@@PEAVDCE_BINDING@@PEAVTRANS_INFO@@PEAU_RPC_CLIENT_INTERFACE@@@Z
    OSF_CASSOCIATION * FindOrCreateAssociation(DCE_BINDING *, TRANS_INFO *, _RPC_CLIENT_INTERFACE *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetBindingOptions@OSF_BINDING_HANDLE@@UEAAQEAGXZ
    virtual unsigned short * const GetBindingOptions();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetBuffer@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z
    virtual long GetBuffer(_RPC_MESSAGE *, _GUID *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetEndpointUnsafe@OSF_BINDING_HANDLE@@UEAAPEAGXZ
    virtual unsigned short * GetEndpointUnsafe();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetNetworkAddress@OSF_BINDING_HANDLE@@UEAAQEAGXZ
    virtual unsigned short * const GetNetworkAddress();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetProtSeq@OSF_BINDING_HANDLE@@UEAAKXZ
    virtual unsigned long GetProtSeq();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetProtocolSequence@OSF_BINDING_HANDLE@@QEAAKXZ
    unsigned long GetProtocolSequence();
    // Category: Method | Source: PDB Internal
    // Symbol: ?InitCCallWithAssociation@OSF_BINDING_HANDLE@@QEAAJPEAU_RPC_MESSAGE@@PEAUCLIENT_AUTH_INFO@@HPEAPEAVOSF_CCALL@@HPEAH@Z
    long InitCCallWithAssociation(_RPC_MESSAGE *, CLIENT_AUTH_INFO *, int, OSF_CCALL * *, int, int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InqTransportOption@OSF_BINDING_HANDLE@@UEAAJKPEA_K@Z
    virtual long InqTransportOption(unsigned long, uint64_t *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InquireTransportType@OSF_BINDING_HANDLE@@UEAAJPEAI@Z
    virtual long InquireTransportType(unsigned int *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsEndpointResolved@OSF_BINDING_HANDLE@@QEAAHXZ
    int IsEndpointResolved();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsServerLocal@OSF_BINDING_HANDLE@@UEAAJPEAI@Z
    virtual long IsServerLocal(unsigned int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?MapAuthenticationLevel@OSF_BINDING_HANDLE@@UEAAKK@Z
    virtual unsigned long MapAuthenticationLevel(unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?MarshalBindingHandleAndInterfaceForNDF@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@PEAPEAXPEAK12@Z
    virtual long MarshalBindingHandleAndInterfaceForNDF(_RPC_CLIENT_INTERFACE *, void * *, unsigned long *, void * *, unsigned long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?NegotiateTransferSyntax@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long NegotiateTransferSyntax(_RPC_MESSAGE *);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0OSF_BINDING_HANDLE@@QEAA@XZ
    OSF_BINDING_HANDLE();
    // Category: Method | Source: PDB Internal
    // Symbol: ?PrepareBindingHandle@OSF_BINDING_HANDLE@@UEAAJPEAVTRANS_INFO@@PEAVDCE_BINDING@@@Z
    virtual long PrepareBindingHandle(TRANS_INFO *, DCE_BINDING *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RemoveRecursiveCall@OSF_BINDING_HANDLE@@QEAAXPEAVOSF_CCALL@@@Z
    void RemoveRecursiveCall(OSF_CCALL *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ResolveBinding@OSF_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z
    virtual long ResolveBinding(_RPC_CLIENT_INTERFACE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ResolveBindingWorker@OSF_BINDING_HANDLE@@QEAAJPEAU_RPC_CLIENT_INTERFACE@@KK@Z
    long ResolveBindingWorker(_RPC_CLIENT_INTERFACE *, unsigned long, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ResolveEndpointWithEpMapper@OSF_BINDING_HANDLE@@QEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z
    long ResolveEndpointWithEpMapper(_RPC_CLIENT_INTERFACE *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetPrivateOption@OSF_BINDING_HANDLE@@UEAAJK_K@Z
    virtual long SetPrivateOption(unsigned long, uint64_t);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetRdrData@OSF_BINDING_HANDLE@@QEAAJPEBVRPC_HTTP_RDR_DATA@@@Z
    long SetRdrData(RPC_HTTP_RDR_DATA const *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetTransportOption@OSF_BINDING_HANDLE@@UEAAJK_K@Z
    virtual long SetTransportOption(unsigned long, uint64_t);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SwapToken@OSF_BINDING_HANDLE@@QEAAHPEAPEAX@Z
    int SwapToken(void * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ToStringBinding@OSF_BINDING_HANDLE@@UEAAJPEAPEAG@Z
    virtual long ToStringBinding(unsigned short * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Unbind@OSF_BINDING_HANDLE@@UEAAXXZ
    virtual void Unbind();
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1OSF_BINDING_HANDLE@@UEAA@XZ
    virtual ~OSF_BINDING_HANDLE();
private:
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetDceBinding@OSF_BINDING_HANDLE@@AEAAPEAVDCE_BINDING@@XZ
    DCE_BINDING * GetDceBinding();
};
