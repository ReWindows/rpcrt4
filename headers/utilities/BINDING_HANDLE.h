#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 32 member(s).
class BINDING_HANDLE {
public:
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0BINDING_HANDLE@@QEAA@XZ
    BINDING_HANDLE();
    // Category: Method | Source: PDB Internal
    // Symbol: ?BaseClone@BINDING_HANDLE@@QEAAJPEAV1@@Z
    long BaseClone(BINDING_HANDLE *);
    // Category: Method | Source: PE Export
    // Symbol: ?Bind@BINDING_HANDLE@@UEAAJPEAU_RPC_ASYNC_STATE@@PEAX@Z
    virtual long Bind(_RPC_ASYNC_STATE *, void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Clone@BINDING_HANDLE@@QEAAJPEAV1@@Z
    long Clone(BINDING_HANDLE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ConstructSPN@BINDING_HANDLE@@UEAAJPEAPEAG@Z
    virtual long ConstructSPN(unsigned short * *);
    // Category: Method | Source: PE Export
    // Symbol: ?FreeBuffer@BINDING_HANDLE@@UEAAXPEAU_RPC_MESSAGE@@@Z
    virtual void FreeBuffer(_RPC_MESSAGE *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetAuthenticationLevel@BINDING_HANDLE@@QEAAKXZ
    unsigned long GetAuthenticationLevel();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetAuthenticationService@BINDING_HANDLE@@QEAAKXZ
    unsigned long GetAuthenticationService();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetImpersonationLevel@BINDING_HANDLE@@QEAAKXZ
    unsigned long GetImpersonationLevel();
    // Category: Method | Source: PDB Internal
    // Symbol: ?InqPrivateOption@BINDING_HANDLE@@UEAAJKPEA_K@Z
    virtual long InqPrivateOption(unsigned long, uint64_t *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InqTransportOption@BINDING_HANDLE@@UEAAJKPEA_K@Z
    virtual long InqTransportOption(unsigned long, uint64_t *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InquireAuthInformation@BINDING_HANDLE@@UEAAPEAUCLIENT_AUTH_INFO@@XZ
    virtual CLIENT_AUTH_INFO * InquireAuthInformation();
    // Category: Method | Source: PDB Internal
    // Symbol: ?InquireDynamicEndpoint@BINDING_HANDLE@@UEAAJPEAPEAG@Z
    virtual long InquireDynamicEndpoint(unsigned short * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InquireSecondaryAuthInformation@BINDING_HANDLE@@UEAAPEAUCLIENT_AUTH_INFO@@XZ
    virtual CLIENT_AUTH_INFO * InquireSecondaryAuthInformation();
    // Category: Accessor | Source: PE Export
    // Symbol: ?IsServerLocal@BINDING_HANDLE@@UEAAJPEAI@Z
    virtual long IsServerLocal(unsigned int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?MapAuthenticationLevel@BINDING_HANDLE@@UEAAKK@Z
    virtual unsigned long MapAuthenticationLevel(unsigned long);
    // Category: Method | Source: PE Export
    // Symbol: ?MarshalBindingHandleAndInterfaceForNDF@BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@PEAPEAXPEAK12@Z
    virtual long MarshalBindingHandleAndInterfaceForNDF(_RPC_CLIENT_INTERFACE *, void * *, unsigned long *, void * *, unsigned long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ReAcquireCredentialsIfNecessary@BINDING_HANDLE@@UEAAJH@Z
    virtual long ReAcquireCredentialsIfNecessary(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ReAcquireCredentialsIfNecessary_old@BINDING_HANDLE@@UEAAJXZ
    virtual long ReAcquireCredentialsIfNecessary_old();
    // Category: Method | Source: PDB Internal
    // Symbol: ?Receive@BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@I@Z
    virtual long Receive(_RPC_MESSAGE *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Send@BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long Send(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendReceive@BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long SendReceive(_RPC_MESSAGE *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetAuthInformation@BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z
    virtual long SetAuthInformation(unsigned short *, unsigned long, unsigned long, void *, void *, unsigned long, SECURITY_CREDENTIALS *, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, void *, void *, int, int, void *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetObjectUuid@BINDING_HANDLE@@QEAAXPEAVRPC_UUID@@@Z
    void SetObjectUuid(RPC_UUID *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetPrivateOption@BINDING_HANDLE@@UEAAJK_K@Z
    virtual long SetPrivateOption(unsigned long, uint64_t);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetSecondaryAuthInformation@BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z
    virtual long SetSecondaryAuthInformation(unsigned short *, unsigned long, unsigned long, void *, void *, unsigned long, SECURITY_CREDENTIALS *, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, void *, void *, int, int, void *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetTransportAuthentication@BINDING_HANDLE@@UEAAHKKPEAJ@Z
    virtual int SetTransportAuthentication(unsigned long, unsigned long, long *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetTransportOption@BINDING_HANDLE@@UEAAJK_K@Z
    virtual long SetTransportOption(unsigned long, uint64_t);
    // Category: Method | Source: PE Export
    // Symbol: ?Unbind@BINDING_HANDLE@@UEAAXXZ
    virtual void Unbind();
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1BINDING_HANDLE@@UEAA@XZ
    virtual ~BINDING_HANDLE();
protected:
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetDecryptedAuthIdentity@BINDING_HANDLE@@KAJPEAXPEAPEAX@Z
    static long GetDecryptedAuthIdentity(void *, void * *);
private:
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetAuthInformationInternal@BINDING_HANDLE@@AEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1H@Z
    long SetAuthInformationInternal(unsigned short *, unsigned long, unsigned long, void *, void *, unsigned long, SECURITY_CREDENTIALS *, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, void *, void *, int, int, void *, int);
};
