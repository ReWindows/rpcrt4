#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 77 member(s).
class OSF_CCALL {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?ActivateCall@OSF_CCALL@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAVOSF_BINDING@@1KW4OSF_CCALL_STATE@@PEAURPC_DISPATCH_TABLE@@PEAVOSF_CCONNECTION@@PEAVCSECURITY_CONTEXT@@@Z
    long ActivateCall(OSF_BINDING_HANDLE *, OSF_BINDING *, OSF_BINDING *, unsigned long, int, RPC_DISPATCH_TABLE *, OSF_CCONNECTION *, CSECURITY_CONTEXT *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ActivateCallWithConnection@OSF_CCALL@@QEAAJPEAVOSF_BINDING@@0KW4OSF_CCALL_STATE@@PEAURPC_DISPATCH_TABLE@@PEAVOSF_CCONNECTION@@PEAVCSECURITY_CONTEXT@@@Z
    long ActivateCallWithConnection(OSF_BINDING *, OSF_BINDING *, unsigned long, int, RPC_DISPATCH_TABLE *, OSF_CCONNECTION *, CSECURITY_CONTEXT *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ActivateCallWithoutConnection@OSF_CCALL@@QEAAXPEAVOSF_BINDING_HANDLE@@H@Z
    void ActivateCallWithoutConnection(OSF_BINDING_HANDLE *, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AsyncReceive@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z
    virtual long AsyncReceive(_RPC_MESSAGE *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AsyncSend@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long AsyncSend(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?BindCompleteNotify@OSF_CCALL@@QEAAJPEAUp_result_t@@HPEAPEAVOSF_BINDING@@@Z
    long BindCompleteNotify(p_result_t *, int, OSF_BINDING * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?BindToServer@OSF_CCALL@@QEAAJH@Z
    long BindToServer(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Cancel@OSF_CCALL@@UEAAJPEAX@Z
    virtual long Cancel(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CancelAsyncCall@OSF_CCALL@@UEAAJH@Z
    virtual long CancelAsyncCall(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CheckPipeSendForIncompleteBuffer@OSF_CCALL@@QEAAJPEAU_RPC_MESSAGE@@@Z
    long CheckPipeSendForIncompleteBuffer(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?EpResolve@OSF_CCALL@@QEAAXXZ
    void EpResolve();
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeBuffer@OSF_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z
    virtual void FreeBuffer(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeBufferDo@OSF_CCALL@@QEAAXPEAX@Z
    void FreeBufferDo(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeCCall@OSF_CCALL@@QEAAXJ@Z
    void FreeCCall(long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeObject@OSF_CCALL@@UEAAXXZ
    virtual void FreeObject();
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreePipeBuffer@OSF_CCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z
    virtual void FreePipeBuffer(_RPC_MESSAGE *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetBindingHandle@OSF_CCALL@@UEAAPEAXXZ
    virtual void * GetBindingHandle();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetBuffer@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z
    virtual long GetBuffer(_RPC_MESSAGE *, _GUID *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetBufferDo@OSF_CCALL@@QEAAJIPEAPEAX@Z
    long GetBufferDo(unsigned int, void * *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetBufferWithoutCleanup@OSF_CCALL@@QEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z
    long GetBufferWithoutCleanup(_RPC_MESSAGE *, _GUID *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetCallSecurityContext@OSF_CCALL@@QEAAPEAVCSECURITY_CONTEXT@@XZ
    CSECURITY_CONTEXT * GetCallSecurityContext();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetListOfAvaialbleBindings@OSF_CCALL@@QEAAPEAVOSF_BINDING@@PEAH@Z
    OSF_BINDING * GetListOfAvaialbleBindings(int *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsAsyncPipeCallBeforePull@OSF_CCALL@@QEAAHXZ
    int IsAsyncPipeCallBeforePull();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsAsyncPipeCallBeforePush@OSF_CCALL@@QEAAHXZ
    int IsAsyncPipeCallBeforePush();
    // Category: Method | Source: PDB Internal
    // Symbol: ?NegotiateTransferSyntax@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long NegotiateTransferSyntax(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ProcessSendComplete@OSF_CCALL@@UEAAXJPEAE@Z
    virtual void ProcessSendComplete(long, unsigned char *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ReallocPipeBuffer@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z
    virtual long ReallocPipeBuffer(_RPC_MESSAGE *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Receive@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z
    virtual long Receive(_RPC_MESSAGE *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Send@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long Send(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendCancelPDU@OSF_CCALL@@QEAAJXZ
    long SendCancelPDU();
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendData@OSF_CCALL@@QEAAJPEAE@Z
    long SendData(unsigned char *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendHelper@OSF_CCALL@@QEAAJPEAU_RPC_MESSAGE@@PEAH@Z
    long SendHelper(_RPC_MESSAGE *, int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendMoreData@OSF_CCALL@@QEAAJPEAE@Z
    long SendMoreData(unsigned char *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendOrphanPDU@OSF_CCALL@@QEAAJXZ
    long SendOrphanPDU();
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendReceive@OSF_CCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long SendReceive(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendReceiveHelper@OSF_CCALL@@QEAAJPEAU_RPC_MESSAGE@@PEAH@Z
    long SendReceiveHelper(_RPC_MESSAGE *, int *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetAsyncHandle@OSF_CCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z
    virtual long SetAsyncHandle(_RPC_ASYNC_STATE *);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1OSF_CCALL@@UEAA@XZ
    virtual ~OSF_CCALL();
protected:
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetCallState@OSF_CCALL@@IEAAXW4OSF_CCALL_STATE@@@Z
    void SetCallState(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TransferEEInfoToThread@OSF_CCALL@@IEAAXXZ
    void TransferEEInfoToThread();
    // Category: Method | Source: PDB Internal
    // Symbol: ?VerifyValidCall@OSF_CCALL@@IEAAXXZ
    void VerifyValidCall();
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?ActuallyProcessPDU@OSF_CCALL@@AEAAJPEAUrpcconn_common@@IPEAU_RPC_MESSAGE@@HPEAH@Z
    long ActuallyProcessPDU(rpcconn_common *, unsigned int, _RPC_MESSAGE *, int, int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AddVerificationTrailer@OSF_CCALL@@AEAAXPEAU_RPC_MESSAGE@@@Z
    void AddVerificationTrailer(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CalculateSendLength@OSF_CCALL@@AEAAKXZ
    unsigned long CalculateSendLength();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CallFailed@OSF_CCALL@@AEAAXJHH@Z
    void CallFailed(long, int, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CheckAsyncEpResolutionProgress@OSF_CCALL@@AEAAJPEAU_RPC_MESSAGE@@PEAH@Z
    long CheckAsyncEpResolutionProgress(_RPC_MESSAGE *, int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DealWithCallback@OSF_CCALL@@AEAAJPEAUrpcconn_request@@PEAU_RPC_MESSAGE@@@Z
    long DealWithCallback(rpcconn_request *, _RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?EatAuthInfoFromPacket@OSF_CCALL@@AEAAJPEAUrpcconn_request@@PEAI@Z
    long EatAuthInfoFromPacket(rpcconn_request *, unsigned int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FastSendReceive@OSF_CCALL@@AEAAJPEAU_RPC_MESSAGE@@PEAH@Z
    long FastSendReceive(_RPC_MESSAGE *, int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeAsyncEpResolutionDataIfNecessary@OSF_CCALL@@AEAAXXZ
    void FreeAsyncEpResolutionDataIfNecessary();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetBindingHandleTimeout@OSF_CCALL@@AEAAKPEAVOSF_BINDING_HANDLE@@@Z
    unsigned long GetBindingHandleTimeout(OSF_BINDING_HANDLE *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetCoalescedBuffer@OSF_CCALL@@AEAAJPEAU_RPC_MESSAGE@@@Z
    long GetCoalescedBuffer(_RPC_MESSAGE *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetEffectiveTimeoutForBind@OSF_CCALL@@AEAAKPEAVOSF_BINDING_HANDLE@@PEAH@Z
    unsigned long GetEffectiveTimeoutForBind(OSF_BINDING_HANDLE *, int *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetStatusForTimeout@OSF_CCALL@@AEAAJPEAVOSF_BINDING_HANDLE@@JH@Z
    long GetStatusForTimeout(OSF_BINDING_HANDLE *, long, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InqSecurityContext@OSF_CCALL@@EEAAJPEAPEAX@Z
    virtual long InqSecurityContext(void * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InqSecurityContextKeyInfo@OSF_CCALL@@EEAAJPEAX@Z
    virtual long InqSecurityContextKeyInfo(void *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsBindingReset@OSF_CCALL@@AEAAHXZ
    int IsBindingReset();
    // Category: Method | Source: PDB Internal
    // Symbol: ?IssueNotification@OSF_CCALL@@EEAAHW4_RPC_ASYNC_EVENT@@@Z
    virtual int IssueNotification(int);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0OSF_CCALL@@AEAA@PEAJ@Z
    OSF_CCALL(long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ProcessReceivedPDU@OSF_CCALL@@AEAAHPEAXH@Z
    int ProcessReceivedPDU(void *, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ProcessRequestOrResponse@OSF_CCALL@@AEAAJPEAUrpcconn_request@@IHPEAU_RPC_MESSAGE@@@Z
    long ProcessRequestOrResponse(rpcconn_request *, unsigned int, int, _RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ProcessResponse@OSF_CCALL@@AEAAJPEAUrpcconn_response@@PEAU_RPC_MESSAGE@@PEAH@Z
    long ProcessResponse(rpcconn_response *, _RPC_MESSAGE *, int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ReceiveReply@OSF_CCALL@@AEAAJPEAUrpcconn_request@@PEAU_RPC_MESSAGE@@@Z
    long ReceiveReply(rpcconn_request *, _RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RegisterCallForCancels@OSF_CCALL@@AEAAJXZ
    long RegisterCallForCancels();
    // Category: Method | Source: PDB Internal
    // Symbol: ?ReserveSpaceForSecurityIfNecessary@OSF_CCALL@@AEAAJXZ
    long ReserveSpaceForSecurityIfNecessary();
    // Category: Method | Source: PDB Internal
    // Symbol: ?SaveAsyncEpResolutionData@OSF_CCALL@@AEAAJPEAU_RPC_MESSAGE@@PEAUCLIENT_AUTH_INFO@@PEAX@Z
    long SaveAsyncEpResolutionData(_RPC_MESSAGE *, CLIENT_AUTH_INFO *, void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendAlterContextPDU@OSF_CCALL@@AEAAJXZ
    long SendAlterContextPDU();
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendFault@OSF_CCALL@@AEAAXJH@Z
    void SendFault(long, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendNextFragment@OSF_CCALL@@AEAAJEHPEAPEAXPEAI@Z
    long SendNextFragment(unsigned char, int, void * *, unsigned int *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetSendBufferSizeIfNecessary@OSF_CCALL@@AEAAXXZ
    void SetSendBufferSizeIfNecessary();
    // Category: Method | Source: PDB Internal
    // Symbol: ?SizeVerificationTrailer@OSF_CCALL@@AEAAHXZ
    int SizeVerificationTrailer();
    // Category: Method | Source: PDB Internal
    // Symbol: ?UnregisterCallForCancels@OSF_CCALL@@AEAAXXZ
    void UnregisterCallForCancels();
    // Category: Method | Source: PDB Internal
    // Symbol: ?UpdateBufferSize@OSF_CCALL@@AEAAJPEAPEAXH@Z
    long UpdateBufferSize(void * *, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?UpdateMaxFragLength@OSF_CCALL@@AEAAXK@Z
    void UpdateMaxFragLength(unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?UpdateObjectUUIDInfo@OSF_CCALL@@AEAAXPEAU_GUID@@@Z
    void UpdateObjectUUIDInfo(_GUID *);
};
