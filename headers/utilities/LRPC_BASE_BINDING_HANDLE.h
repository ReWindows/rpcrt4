#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 36 member(s).
class LRPC_BASE_BINDING_HANDLE {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?BaseBindingCopy@LRPC_BASE_BINDING_HANDLE@@QEAAJPEAV1@@Z
    long BaseBindingCopy(LRPC_BASE_BINDING_HANDLE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?BasePrepareForRetry@LRPC_BASE_BINDING_HANDLE@@QEAAJJPEAVLRPC_BIND_CCALL@@PEAPEAVLRPC_CASSOCIATION@@@Z
    long BasePrepareForRetry(long, LRPC_BIND_CCALL *, LRPC_CASSOCIATION * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?BaseUnbind@LRPC_BASE_BINDING_HANDLE@@QEAAXHPEAPEAVLRPC_CASSOCIATION@@@Z
    void BaseUnbind(int, LRPC_CASSOCIATION * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?BindingFree@LRPC_BASE_BINDING_HANDLE@@UEAAXXZ
    virtual void BindingFree();
    // Category: Method | Source: PDB Internal
    // Symbol: ?BindingReset@LRPC_BASE_BINDING_HANDLE@@UEAAJXZ
    virtual long BindingReset();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CancelResolveOnePart@LRPC_BASE_BINDING_HANDLE@@QEAA?AW4tagLrpcCancelCleansing@@XZ
    int CancelResolveOnePart();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CompleteOnePart@LRPC_BASE_BINDING_HANDLE@@QEAAXJJPEAVLRPC_CLIENT_IO@@HHPEAG@Z
    void CompleteOnePart(long, long, LRPC_CLIENT_IO *, int, int, unsigned short *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CopyBindingHandleWithoutFailurePath@LRPC_BASE_BINDING_HANDLE@@UEAAXPEAV1@@Z
    virtual void CopyBindingHandleWithoutFailurePath(LRPC_BASE_BINDING_HANDLE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DriveStateForward@LRPC_BASE_BINDING_HANDLE@@QEAAJHKPEAVLRPC_BIND_CCALL@@@Z
    long DriveStateForward(int, unsigned long, LRPC_BIND_CCALL *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DriveStateForwardAsyncCallback@LRPC_BASE_BINDING_HANDLE@@QEAAJHKPEAVLRPC_BIND_CCALL@@JH@Z
    long DriveStateForwardAsyncCallback(int, unsigned long, LRPC_BIND_CCALL *, long, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?EnableAsyncIfNecessary@LRPC_BASE_BINDING_HANDLE@@QEAAJXZ
    long EnableAsyncIfNecessary();
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeCallToCache@LRPC_BASE_BINDING_HANDLE@@QEAAHW4_LrpcCachedCallTypes@@PEAVLRPC_BASE_CCALL@@@Z
    int FreeCallToCache(int, LRPC_BASE_CCALL *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeObject@LRPC_BASE_BINDING_HANDLE@@UEAAXXZ
    virtual void FreeObject();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetBindingOptions@LRPC_BASE_BINDING_HANDLE@@UEAAQEAGXZ
    virtual unsigned short * const GetBindingOptions();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetBuffer@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z
    virtual long GetBuffer(_RPC_MESSAGE *, _GUID *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetCallStatus@LRPC_BASE_BINDING_HANDLE@@UEAAJXZ
    virtual long GetCallStatus();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetNetworkAddress@LRPC_BASE_BINDING_HANDLE@@UEAAQEAGXZ
    virtual unsigned short * const GetNetworkAddress();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetProtSeq@LRPC_BASE_BINDING_HANDLE@@UEAAKXZ
    virtual unsigned long GetProtSeq();
    // Category: Method | Source: PDB Internal
    // Symbol: ?InqTransportOption@LRPC_BASE_BINDING_HANDLE@@UEAAJKPEA_K@Z
    virtual long InqTransportOption(unsigned long, uint64_t *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InquireTransportType@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAI@Z
    virtual long InquireTransportType(unsigned int *);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0LRPC_BASE_BINDING_HANDLE@@QEAA@XZ
    LRPC_BASE_BINDING_HANDLE();
    // Category: Method | Source: PDB Internal
    // Symbol: ?PickAssociation@LRPC_BASE_BINDING_HANDLE@@QEAAJXZ
    long PickAssociation();
    // Category: Method | Source: PDB Internal
    // Symbol: ?PrepareBindingHandle@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAVTRANS_INFO@@PEAVDCE_BINDING@@@Z
    virtual long PrepareBindingHandle(TRANS_INFO *, DCE_BINDING *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ResolveBinding@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAU_RPC_CLIENT_INTERFACE@@@Z
    virtual long ResolveBinding(_RPC_CLIENT_INTERFACE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ResolveEndpoint@LRPC_BASE_BINDING_HANDLE@@QEAAJPEAVLRPC_CLIENT_IO@@PEAU_RPC_CLIENT_INTERFACE@@HK@Z
    long ResolveEndpoint(LRPC_CLIENT_IO *, _RPC_CLIENT_INTERFACE *, int, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ResolveEndpointComplete@LRPC_BASE_BINDING_HANDLE@@QEAAXJ@Z
    void ResolveEndpointComplete(long);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetAuthInformation@LRPC_BASE_BINDING_HANDLE@@UEAAJPEAGKKPEAX1KPEAVSECURITY_CREDENTIALS@@KKKKK11HH1@Z
    virtual long SetAuthInformation(unsigned short *, unsigned long, unsigned long, void *, void *, unsigned long, SECURITY_CREDENTIALS *, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, void *, void *, int, int, void *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetPrivateOption@LRPC_BASE_BINDING_HANDLE@@UEAAJK_K@Z
    virtual long SetPrivateOption(unsigned long, uint64_t);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetTransportOption@LRPC_BASE_BINDING_HANDLE@@UEAAJK_K@Z
    virtual long SetTransportOption(unsigned long, uint64_t);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SubmitResolveEndpointRequest@LRPC_BASE_BINDING_HANDLE@@QEAAJHPEAUCLIENT_AUTH_INFO@@PEAVRPC_UUID@@PEAU_RPC_CLIENT_INTERFACE@@KPEAPEAG@Z
    long SubmitResolveEndpointRequest(int, CLIENT_AUTH_INFO *, RPC_UUID *, _RPC_CLIENT_INTERFACE *, unsigned long, unsigned short * *);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1LRPC_BASE_BINDING_HANDLE@@UEAA@XZ
    virtual ~LRPC_BASE_BINDING_HANDLE();
protected:
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeCachedCalls@LRPC_BASE_BINDING_HANDLE@@IEAAXXZ
    void FreeCachedCalls();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetCachedCall@LRPC_BASE_BINDING_HANDLE@@IEAAPEAVLRPC_BASE_CCALL@@W4_LrpcCachedCallTypes@@@Z
    LRPC_BASE_CCALL * GetCachedCall(int);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsServerLocal@LRPC_BASE_BINDING_HANDLE@@MEAAJPEAI@Z
    virtual long IsServerLocal(unsigned int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?NormalizeServerSid@LRPC_BASE_BINDING_HANDLE@@IEAAJH@Z
    long NormalizeServerSid(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SafeFreeNormalizedIo@LRPC_BASE_BINDING_HANDLE@@IEAAXXZ
    void SafeFreeNormalizedIo();
};
