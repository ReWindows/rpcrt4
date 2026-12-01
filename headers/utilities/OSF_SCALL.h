#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 92 member(s).
class OSF_SCALL {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AbortAsyncCall@OSF_SCALL@@UEAAJK@Z
    virtual long AbortAsyncCall(unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AbortCall@OSF_SCALL@@QEAAXXZ
    void AbortCall();
    // Category: Method | Source: PDB Internal
    // Symbol: ?ActivateCall@OSF_SCALL@@QEAAXXZ
    void ActivateCall();
    // Category: Method | Source: PDB Internal
    // Symbol: ?AsyncReceive@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z
    virtual long AsyncReceive(_RPC_MESSAGE *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AsyncSend@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long AsyncSend(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AuditInboundRpcCall@OSF_SCALL@@QEAAJPEAU_GUID@@PEAGKPEAVRPC_CLIENT_IP_ADDRESS@@11H@Z
    long AuditInboundRpcCall(_GUID *, unsigned short *, unsigned long, RPC_CLIENT_IP_ADDRESS *, unsigned short *, unsigned short *, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AuditInboundRpcCall_new@OSF_SCALL@@QEAAJPEAU_GUID@@PEAGKPEAVRPC_CLIENT_IP_ADDRESS@@11H@Z
    long AuditInboundRpcCall_new(_GUID *, unsigned short *, unsigned long, RPC_CLIENT_IP_ADDRESS *, unsigned short *, unsigned short *, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AuditInboundRpcCall_old@OSF_SCALL@@QEAAJPEAU_GUID@@PEAGKH@Z
    long AuditInboundRpcCall_old(_GUID *, unsigned short *, unsigned long, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AuditRemoteRpcCall@OSF_SCALL@@QEAAXPEAUrpcconn_request@@KI@Z
    void AuditRemoteRpcCall(rpcconn_request *, unsigned long, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AuditRemoteRpcCallBlocked@OSF_SCALL@@QEAAXJI@Z
    void AuditRemoteRpcCallBlocked(long, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?BeginRpcCall@OSF_SCALL@@QEAAHPEAUrpcconn_common@@I@Z
    int BeginRpcCall(rpcconn_common *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Cancel@OSF_SCALL@@UEAAJPEAX@Z
    virtual long Cancel(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CheckVerificationTrailer@OSF_SCALL@@QEAAHPEAE0PEAU_RPC_MESSAGE@@@Z
    int CheckVerificationTrailer(unsigned char *, unsigned char *, _RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CleanupCall@OSF_SCALL@@QEAAXXZ
    void CleanupCall();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CleanupCallAndSendFault@OSF_SCALL@@QEAAXJH@Z
    void CleanupCallAndSendFault(long, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CleanupFailedCall@OSF_SCALL@@QEAAHJPEAUrpcconn_common@@@Z
    int CleanupFailedCall(long, rpcconn_common *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ConvertToServerBinding@OSF_SCALL@@UEAAJPEAPEAX@Z
    virtual long ConvertToServerBinding(void * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DeactivateCall@OSF_SCALL@@QEAAXXZ
    void DeactivateCall();
    // Category: Method | Source: PDB Internal
    // Symbol: ?DispatchHelper@OSF_SCALL@@QEAAXXZ
    void DispatchHelper();
    // Category: Method | Source: PDB Internal
    // Symbol: ?DispatchRPCCall@OSF_SCALL@@QEAAHE@Z
    int DispatchRPCCall(unsigned char);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DoSecurityCallbackAndAccessCheck@OSF_SCALL@@QEAAJPEAUrpcconn_request@@PEAI@Z
    long DoSecurityCallbackAndAccessCheck(rpcconn_request *, unsigned int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?EatAuthInfoFromPacket@OSF_SCALL@@QEAAJPEAUrpcconn_request@@PEAKHPEAI@Z
    long EatAuthInfoFromPacket(rpcconn_request *, unsigned long *, int, unsigned int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?EatAuthInfoFromPacket_new@OSF_SCALL@@QEAAJPEAUrpcconn_request@@PEAKHPEAI@Z
    long EatAuthInfoFromPacket_new(rpcconn_request *, unsigned long *, int, unsigned int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?EatAuthInfoFromPacket_old@OSF_SCALL@@QEAAJPEAUrpcconn_request@@PEAKH@Z
    long EatAuthInfoFromPacket_old(rpcconn_request *, unsigned long *, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FindOrCreateAuditCacheEntry@OSF_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z
    virtual long FindOrCreateAuditCacheEntry(RPC_INTERFACE *, SecurityCacheEntry * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FindOrCreateCacheEntry@OSF_SCALL@@UEAAJPEAVRPC_INTERFACE@@PEAPEAVSecurityCacheEntry@@@Z
    virtual long FindOrCreateCacheEntry(RPC_INTERFACE *, SecurityCacheEntry * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeBuffer@OSF_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z
    virtual void FreeBuffer(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeObject@OSF_SCALL@@UEAAXXZ
    virtual void FreeObject();
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreePipeBuffer@OSF_SCALL@@UEAAXPEAU_RPC_MESSAGE@@@Z
    virtual void FreePipeBuffer(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FwFilter@OSF_SCALL@@QEAAJPEAU_GUID@@GPEAGPEAHPEAI@Z
    long FwFilter(_GUID *, unsigned short, unsigned short *, int *, unsigned int *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetActualAuthService@OSF_SCALL@@QEAAJPEAK@Z
    long GetActualAuthService(unsigned long *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetAdditionalSpaceForSecurity@OSF_SCALL@@QEAAIXZ
    unsigned int GetAdditionalSpaceForSecurity();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetAssociationContextCollection@OSF_SCALL@@UEAAJPEAPEAVContextCollection@@@Z
    virtual long GetAssociationContextCollection(ContextCollection * *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetAssociationID@OSF_SCALL@@UEAAKXZ
    virtual unsigned long GetAssociationID();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetAuthLevel@OSF_SCALL@@QEAAKXZ
    unsigned long GetAuthLevel();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetAuthorizationContext@OSF_SCALL@@UEAAJHPEAUAUTHZ_RESOURCE_MANAGER_HANDLE__@@PEAT_LARGE_INTEGER@@U_LUID@@KPEAXPEAPEAUAUTHZ_CLIENT_CONTEXT_HANDLE__@@@Z
    virtual long GetAuthorizationContext(int, AUTHZ_RESOURCE_MANAGER_HANDLE__*, _LARGE_INTEGER *, _LUID, unsigned long, void *, AUTHZ_CLIENT_CONTEXT_HANDLE__* *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetBuffer@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@PEAU_GUID@@@Z
    virtual long GetBuffer(_RPC_MESSAGE *, _GUID *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetBufferDo@OSF_SCALL@@QEAAJPEAPEAXIHIK@Z
    long GetBufferDo(void * *, unsigned int, int, unsigned int, unsigned long);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetCoalescedBuffer@OSF_SCALL@@QEAAJPEAU_RPC_MESSAGE@@H@Z
    long GetCoalescedBuffer(_RPC_MESSAGE *, int);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetCurrentInterface@OSF_SCALL@@UEAAPEAVRPC_INTERFACE@@XZ
    virtual RPC_INTERFACE * GetCurrentInterface();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetInterface@OSF_SCALL@@UEAAPEAVRPC_INTERFACE@@XZ
    virtual RPC_INTERFACE * GetInterface();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetProtocolSequence@OSF_SCALL@@QEAAKXZ
    unsigned long GetProtocolSequence();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetRpcCallAuditParmeters@OSF_SCALL@@QEAAHPEAU_RPC_AUDIT_PARAMETERS@@@Z
    int GetRpcCallAuditParmeters(_RPC_AUDIT_PARAMETERS *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetRpcCallConnectionAuditParmeters@OSF_SCALL@@QEAAXPEAU_RPC_AUDIT_PARAMETERS@@@Z
    void GetRpcCallConnectionAuditParmeters(_RPC_AUDIT_PARAMETERS *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetServerPrincipalName@OSF_SCALL@@QEAAJKPEAPEAG@Z
    long GetServerPrincipalName(unsigned long, unsigned short * *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetTransportSecurityDescriptor@OSF_SCALL@@UEAAPEAXXZ
    virtual void * GetTransportSecurityDescriptor();
    // Category: Method | Source: PDB Internal
    // Symbol: ?ImpersonateClient@OSF_SCALL@@UEAAJK@Z
    virtual long ImpersonateClient(unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InqClientTransportIdentity@OSF_SCALL@@UEAAJPEAVRPC_CLIENT_TRANSPORT_SEC_IDENTIFIER@@@Z
    virtual long InqClientTransportIdentity(RPC_CLIENT_TRANSPORT_SEC_IDENTIFIER *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InqSecurityContext@OSF_SCALL@@UEAAJPEAPEAX@Z
    virtual long InqSecurityContext(void * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InqSecurityContextKeyInfo@OSF_SCALL@@UEAAJPEAX@Z
    virtual long InqSecurityContextKeyInfo(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InqTransportType@OSF_SCALL@@UEAAXPEAI@Z
    virtual void InqTransportType(unsigned int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InquireAuthClient@OSF_SCALL@@UEAAJPEAPEAXPEAPEAGPEAK22K@Z
    virtual long InquireAuthClient(void * *, unsigned short * *, unsigned long *, unsigned long *, unsigned long *, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InquireCallAttributes@OSF_SCALL@@UEAAJPEAX@Z
    virtual long InquireCallAttributes(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InquireIfUuid@OSF_SCALL@@UEAAXPEAU_GUID@@@Z
    virtual void InquireIfUuid(_GUID *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InquireObjectUuid@OSF_SCALL@@UEAAXPEAVRPC_UUID@@@Z
    virtual void InquireObjectUuid(RPC_UUID *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InquireProcNum@OSF_SCALL@@UEAAGXZ
    virtual unsigned short InquireProcNum();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsClientDisconnected@OSF_SCALL@@UEAAXPEAH@Z
    virtual void IsClientDisconnected(int *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsClientLocal@OSF_SCALL@@UEAAJPEAI@Z
    virtual long IsClientLocal(unsigned int *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsExemptCall@OSF_SCALL@@QEAAHK@Z
    int IsExemptCall(unsigned long);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsSecureSendFragment@OSF_SCALL@@QEAAHXZ
    int IsSecureSendFragment();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsSyncCall@OSF_SCALL@@UEAAHXZ
    virtual int IsSyncCall();
    // Category: Method | Source: PDB Internal
    // Symbol: ?NegotiateTransferSyntax@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long NegotiateTransferSyntax(_RPC_MESSAGE *);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0OSF_SCALL@@QEAA@PEAVOSF_SCONNECTION@@PEAJ@Z
    OSF_SCALL(OSF_SCONNECTION *, long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?PerformDelayedDispatch@OSF_SCALL@@UEAAXJ@Z
    virtual void PerformDelayedDispatch(long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ProcessReceivedPDU@OSF_SCALL@@QEAAHPEAUrpcconn_common@@IH@Z
    int ProcessReceivedPDU(rpcconn_common *, unsigned int, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ProcessSendComplete@OSF_SCALL@@UEAAXJPEAE@Z
    virtual void ProcessSendComplete(long, unsigned char *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ProcessVerificationTrailer@OSF_SCALL@@QEAAHPEAUrpc_sec_verification_trailer_command@@PEAEPEAU_RPC_MESSAGE@@@Z
    int ProcessVerificationTrailer(rpc_sec_verification_trailer_command *, unsigned char *, _RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ReallocPipeBuffer@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z
    virtual long ReallocPipeBuffer(_RPC_MESSAGE *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Receive@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@I@Z
    virtual long Receive(_RPC_MESSAGE *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ReleaseRpcCallAuditParmeters@OSF_SCALL@@QEAAXPEAU_RPC_AUDIT_PARAMETERS@@@Z
    void ReleaseRpcCallAuditParmeters(_RPC_AUDIT_PARAMETERS *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RemoveReference@OSF_SCALL@@UEAAXXZ
    virtual void RemoveReference();
    // Category: Method | Source: PDB Internal
    // Symbol: ?RevertToSelf@OSF_SCALL@@UEAAJXZ
    virtual long RevertToSelf();
    // Category: Method | Source: PDB Internal
    // Symbol: ?Send@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long Send(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendFault@OSF_SCALL@@QEAAXJH@Z
    void SendFault(long, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendNextFragment@OSF_SCALL@@QEAAJXZ
    long SendNextFragment();
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendReceive@OSF_SCALL@@UEAAJPEAU_RPC_MESSAGE@@@Z
    virtual long SendReceive(_RPC_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendRequestOrResponse@OSF_SCALL@@QEAAJPEAU_RPC_MESSAGE@@E@Z
    long SendRequestOrResponse(_RPC_MESSAGE *, unsigned char);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetAsyncHandle@OSF_SCALL@@UEAAJPEAU_RPC_ASYNC_STATE@@@Z
    virtual long SetAsyncHandle(_RPC_ASYNC_STATE *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetSecurityContext@OSF_SCALL@@QEAAXPEAVSSECURITY_CONTEXT@@@Z
    void SetSecurityContext(SSECURITY_CONTEXT *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetSendBufferSizeIfNecessary@OSF_SCALL@@QEAAXXZ
    void SetSendBufferSizeIfNecessary();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetTransportOption@OSF_SCALL@@UEAAXK_K@Z
    virtual void SetTransportOption(unsigned long, uint64_t);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TestCancel@OSF_SCALL@@UEAAIXZ
    virtual unsigned int TestCancel();
    // Category: Method | Source: PDB Internal
    // Symbol: ?ToStringBinding@OSF_SCALL@@UEAAJPEAPEAG@Z
    virtual long ToStringBinding(unsigned short * *);
    // Category: Method | Source: PE Export
    // Symbol: ?TransFreeBuffer@OSF_SCALL@@UEAAXPEAX@Z
    virtual void TransFreeBuffer(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TransGetBuffer@OSF_SCALL@@QEAAJPEAPEAXI@Z
    long TransGetBuffer(void * *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TurnOnOffKeepAlives@OSF_SCALL@@UEAAJHKK@Z
    virtual long TurnOnOffKeepAlives(int, unsigned long, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?UnBlockNewCallsIfNecessary@OSF_SCALL@@QEAAXXZ
    void UnBlockNewCallsIfNecessary();
    // Category: Method | Source: PDB Internal
    // Symbol: ?WakeUpPipeThreadIfNecessary@OSF_SCALL@@QEAAHJ@Z
    int WakeUpPipeThreadIfNecessary(long);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1OSF_SCALL@@UEAA@XZ
    virtual ~OSF_SCALL();
};
