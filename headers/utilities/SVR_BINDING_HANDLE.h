#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 22 member(s).
class SVR_BINDING_HANDLE {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?BindingCopy@SVR_BINDING_HANDLE@@UEAAJPEAPEAVBINDING_HANDLE@@I@Z
    virtual long BindingCopy(BINDING_HANDLE * *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?BindingFree@SVR_BINDING_HANDLE@@UEAAXXZ
    virtual void BindingFree();
    // Category: Method | Source: PDB Internal
    // Symbol: ?BindingReset@SVR_BINDING_HANDLE@@UEAAJXZ
    virtual long BindingReset();
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeBuffer@SVR_BINDING_HANDLE@@UEAAXPEAU_RPC_MESSAGE@@@Z
    virtual void FreeBuffer(_RPC_MESSAGE *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetBindingOptions@SVR_BINDING_HANDLE@@UEAAQEAGXZ
    virtual unsigned short * const GetBindingOptions();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetBuffer@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z
    virtual long GetBuffer(_RPC_MESSAGE *, _GUID *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetEndpointUnsafe@SVR_BINDING_HANDLE@@UEAAPEAGXZ
    virtual unsigned short * GetEndpointUnsafe();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetNetworkAddress@SVR_BINDING_HANDLE@@UEAAQEAGXZ
    virtual unsigned short * const GetNetworkAddress();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetProtSeq@SVR_BINDING_HANDLE@@UEAAKXZ
    virtual unsigned long GetProtSeq();
    // Category: Method | Source: PDB Internal
    // Symbol: ?InquireDynamicEndpoint@SVR_BINDING_HANDLE@@UEAAJPEAPEAG@Z
    virtual long InquireDynamicEndpoint(unsigned short * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InquireTransportType@SVR_BINDING_HANDLE@@UEAAJPEAI@Z
    virtual long InquireTransportType(unsigned int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?NegotiateTransferSyntax@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long NegotiateTransferSyntax(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?PrepareBindingHandle@SVR_BINDING_HANDLE@@UEAAJPEAVTRANS_INFO@@PEAVDCE_BINDING@@@Z
    virtual long PrepareBindingHandle(TRANS_INFO *, DCE_BINDING *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ResolveBinding@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z
    virtual long ResolveBinding(_RPC_CLIENT_INTERFACE *);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0SVR_BINDING_HANDLE@@QEAA@PEAVDCE_BINDING@@PEAGI@Z
    SVR_BINDING_HANDLE(DCE_BINDING *, unsigned short *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendReceive@SVR_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long SendReceive(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ToStaticStringBinding@SVR_BINDING_HANDLE@@QEAAJPEAPEAG@Z
    long ToStaticStringBinding(unsigned short * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ToStringBinding@SVR_BINDING_HANDLE@@UEAAJPEAPEAG@Z
    virtual long ToStringBinding(unsigned short * *);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1SVR_BINDING_HANDLE@@UEAA@XZ
    virtual ~SVR_BINDING_HANDLE();
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?InsureRealBindingHandle@SVR_BINDING_HANDLE@@AEAAJXZ
    long InsureRealBindingHandle();
};
