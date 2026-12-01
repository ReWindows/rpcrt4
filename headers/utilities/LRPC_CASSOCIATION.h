#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 56 member(s).
class LRPC_CASSOCIATION {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AbortAssociation@LRPC_CASSOCIATION@@QEAAXJ@Z
    void AbortAssociation(long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AckCallsWithPendingBrokenFlowAck@LRPC_CASSOCIATION@@QEAAXPEAU_LRPC_BROKEN_FLOWS_MESSAGE@@PEAH@Z
    void AckCallsWithPendingBrokenFlowAck(_LRPC_BROKEN_FLOWS_MESSAGE *, int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AllocateCall@LRPC_CASSOCIATION@@QEAAJPEAU_RPC_MESSAGE@@KPEAVLRPC_FAST_BINDING_HANDLE@@PEAVLRPC_FAST_CAUSAL_FLOW@@PEAPEAVLRPC_FAST_CCALL@@@Z
    long AllocateCall(_RPC_MESSAGE *, unsigned long, LRPC_FAST_BINDING_HANDLE *, LRPC_FAST_CAUSAL_FLOW *, LRPC_FAST_CCALL * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AlpcAllocateSectionAndView@LRPC_CASSOCIATION@@QEAAJ_KPEAPEAX1PEA_K@Z
    long AlpcAllocateSectionAndView(uint64_t, void * *, void * *, uint64_t *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AlpcCancelMessage@LRPC_CASSOCIATION@@QEAA?AW4_LrpcCancelResult@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z
    int AlpcCancelMessage(RPCP_ALPC_MESSAGE_ATTRIBUTES *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AlpcFreeSection@LRPC_CASSOCIATION@@QEAAXPEAX@Z
    void AlpcFreeSection(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AlpcFreeSectionAndView@LRPC_CASSOCIATION@@QEAAX_KPEAX1H@Z
    void AlpcFreeSectionAndView(uint64_t, void *, void *, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AlpcFreeView@LRPC_CASSOCIATION@@QEAAXPEAX@Z
    void AlpcFreeView(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AlpcGetDirectMessageStatus@LRPC_CASSOCIATION@@QEAAJPEAVRPCP_ALPC_CONTEXT_ATTR@@@Z
    long AlpcGetDirectMessageStatus(RPCP_ALPC_CONTEXT_ATTR *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AlpcSendCancelMessage@LRPC_CASSOCIATION@@QEAAXK@Z
    void AlpcSendCancelMessage(unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AlpcSendWaitReceivePort@LRPC_CASSOCIATION@@QEAAJKPEAU_PORT_MESSAGE@@PEAU_ALPC_MESSAGE_ATTRIBUTES@@0PEA_K1PEAT_LARGE_INTEGER@@@Z
    long AlpcSendWaitReceivePort(unsigned long, _PORT_MESSAGE *, _ALPC_MESSAGE_ATTRIBUTES *, _PORT_MESSAGE *, uint64_t *, _ALPC_MESSAGE_ATTRIBUTES *, _LARGE_INTEGER *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AlpcVerifyServerSid@LRPC_CASSOCIATION@@QEAAJPEAX@Z
    long AlpcVerifyServerSid(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AskForReservedMessage@LRPC_CASSOCIATION@@QEAAJXZ
    long AskForReservedMessage();
    // Category: Method | Source: PDB Internal
    // Symbol: ?Bind@LRPC_CASSOCIATION@@QEAAJPEAU_RPC_CLIENT_INTERFACE@@HPEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@PEAVLRPC_BASE_CCALL@@KH_KHPEAPEAVLRPC_BINDING@@PEAUtagLRPC_BIND_DATA@@@Z
    long Bind(_RPC_CLIENT_INTERFACE *, int, RPCP_ALPC_MESSAGE_ATTRIBUTES *, LRPC_BASE_CCALL *, unsigned long, int, uint64_t, int, LRPC_BINDING * *, tagLRPC_BIND_DATA *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CancelConnectOnePart@LRPC_CASSOCIATION@@QEAA?AW4tagLrpcCancelCleansing@@XZ
    int CancelConnectOnePart();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CloseSecurityContext@LRPC_CASSOCIATION@@QEAAXPEAVLRPC_C_SECURITY_CONTEXT@@@Z
    void CloseSecurityContext(LRPC_C_SECURITY_CONTEXT *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CompleteBind@LRPC_CASSOCIATION@@QEAAJPEAU_LRPC_BIND_MESSAGE@@PEAUtagLRPC_BIND_DATA@@PEAPEAVLRPC_BINDING@@@Z
    long CompleteBind(_LRPC_BIND_MESSAGE *, tagLRPC_BIND_DATA *, LRPC_BINDING * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CompleteOnePart@LRPC_CASSOCIATION@@QEAAXJJPEAVLRPC_CLIENT_IO@@HH@Z
    void CompleteOnePart(long, long, LRPC_CLIENT_IO *, int, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?Connect@LRPC_CASSOCIATION@@QEAAJPEAVLRPC_CLIENT_IO@@HKPEAVLPC_NORMALIZED_SID@@PEAX@Z
    long Connect(LRPC_CLIENT_IO *, int, unsigned long, LPC_NORMALIZED_SID *, void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ContinueAlpcConnectAfterSidNormalize@LRPC_CASSOCIATION@@QEAAXXZ
    void ContinueAlpcConnectAfterSidNormalize();
    // Category: Method | Source: PDB Internal
    // Symbol: ?DropMsgAttributes@LRPC_CASSOCIATION@@QEAAXPEAU_PORT_MESSAGE@@K@Z
    void DropMsgAttributes(_PORT_MESSAGE *, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DropUnwantedAttrIfNecessary@LRPC_CASSOCIATION@@QEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z
    void DropUnwantedAttrIfNecessary(_PORT_MESSAGE *, RPCP_ALPC_MESSAGE_ATTRIBUTES *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?EnableCallbacksIfNecessary@LRPC_CASSOCIATION@@QEAAXXZ
    void EnableCallbacksIfNecessary();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetErrorClass@LRPC_CASSOCIATION@@SA?AVLRPC_ERROR_CLASS@@J@Z
    static LRPC_ERROR_CLASS GetErrorClass(long);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetShutdownError@LRPC_CASSOCIATION@@QEAAJXZ
    long GetShutdownError();
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleReply@LRPC_CASSOCIATION@@QEAAHJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z
    int HandleReply(long, _PORT_MESSAGE *, RPCP_ALPC_MESSAGE_ATTRIBUTES *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?IoCompleted@LRPC_CASSOCIATION@@QEAAXPEAVRPCP_ALPC_CONTEXT_ATTR@@@Z
    void IoCompleted(RPCP_ALPC_CONTEXT_ATTR *);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0LRPC_CASSOCIATION@@QEAA@PEAGHW4tagLrpcImpersonationType@@W4tagLrpcIdentityTracking@@HPEAJ@Z
    LRPC_CASSOCIATION(unsigned short *, int, int, int, int, long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?LrpcDeleteLingeringAssociations@LRPC_CASSOCIATION@@SAXXZ
    static void LrpcDeleteLingeringAssociations();
    // Category: Method | Source: PDB Internal
    // Symbol: ?LrpcTrimCachedViews@LRPC_CASSOCIATION@@SAXXZ
    static void LrpcTrimCachedViews();
    // Category: Method | Source: PDB Internal
    // Symbol: ?OpenSecurityContextWorker@LRPC_CASSOCIATION@@QEAAJW4tagLrpcImpersonationType@@HPEAVLRPC_C_SECURITY_CONTEXT@@PEAX@Z
    long OpenSecurityContextWorker(int, int, LRPC_C_SECURITY_CONTEXT *, void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?PrepareForCallbackIfNecessary@LRPC_CASSOCIATION@@QEAAJXZ
    long PrepareForCallbackIfNecessary();
    // Category: Method | Source: PDB Internal
    // Symbol: ?RemoveReference@LRPC_CASSOCIATION@@UEAAXXZ
    virtual void RemoveReference();
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendCausalFlowListForCleanup@LRPC_CASSOCIATION@@QEAAXPEAU_LIST_ENTRY@@@Z
    void SendCausalFlowListForCleanup(_LIST_ENTRY *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetReservedMessageAvailable@LRPC_CASSOCIATION@@QEAAXXZ
    void SetReservedMessageAvailable();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetState@LRPC_CASSOCIATION@@QEAAXW4tagLrpcAssociationStates@@@Z
    void SetState(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SignalBrokenFlow@LRPC_CASSOCIATION@@QEAAXPEAVLRPC_BASE_CCALL@@@Z
    void SignalBrokenFlow(LRPC_BASE_CCALL *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SignalBrokenPipe@LRPC_CASSOCIATION@@QEAAXPEAVLRPC_BROKEN_PIPE_DATA@@@Z
    void SignalBrokenPipe(LRPC_BROKEN_PIPE_DATA *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?UnpickleEEInfoFromFault@LRPC_CASSOCIATION@@QEAAPEAUtagExtendedErrorInfo@@PEAU_LRPC_FAULT_MESSAGE@@@Z
    tagExtendedErrorInfo * UnpickleEEInfoFromFault(_LRPC_FAULT_MESSAGE *);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1LRPC_CASSOCIATION@@UEAA@XZ
    virtual ~LRPC_CASSOCIATION();
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AlpcConnect@LRPC_CASSOCIATION@@AEAAJHKHPEAXPEAH@Z
    long AlpcConnect(int, unsigned long, int, void *, int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AlpcCreateReservedMessage@LRPC_CASSOCIATION@@AEAAJXZ
    long AlpcCreateReservedMessage();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CleanupBindingsUsedForBind@LRPC_CASSOCIATION@@AEAAXHPEAPEAVLRPC_BINDING@@@Z
    void CleanupBindingsUsedForBind(int, LRPC_BINDING * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?EnableAsync@LRPC_CASSOCIATION@@AEAAJXZ
    long EnableAsync();
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleCallbackRequest@LRPC_CASSOCIATION@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z
    void HandleCallbackRequest(_PORT_MESSAGE *, RPCP_ALPC_MESSAGE_ATTRIBUTES *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleConnectionClose@LRPC_CASSOCIATION@@AEAAXKH@Z
    void HandleConnectionClose(unsigned long, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleReservedMessageReply@LRPC_CASSOCIATION@@AEAAXPEAU_PORT_MESSAGE@@@Z
    void HandleReservedMessageReply(_PORT_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?MessageReceived@LRPC_CASSOCIATION@@AEAAXXZ
    void MessageReceived();
    // Category: Method | Source: PDB Internal
    // Symbol: ?MessageReceivedWithClosePending@LRPC_CASSOCIATION@@AEAAXXZ
    void MessageReceivedWithClosePending();
    // Category: Method | Source: PDB Internal
    // Symbol: ?RemoveAssociationDictionaryReference@LRPC_CASSOCIATION@@AEAAXXZ
    void RemoveAssociationDictionaryReference();
    // Category: Method | Source: PDB Internal
    // Symbol: ?SafeReferenceFromDictionary@LRPC_CASSOCIATION@@CAPEAV1@PEAVHANDLE_TABLE_VERIFIER@@@Z
    static LRPC_CASSOCIATION * SafeReferenceFromDictionary(HANDLE_TABLE_VERIFIER *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendReservedMessage@LRPC_CASSOCIATION@@AEAAXXZ
    void SendReservedMessage();
    // Category: Method | Source: PDB Internal
    // Symbol: ?TriggerCloseClientPort@LRPC_CASSOCIATION@@AEAAXXZ
    void TriggerCloseClientPort();
    // Category: Method | Source: PDB Internal
    // Symbol: ?TrimCachedViews@LRPC_CASSOCIATION@@AEAAXH@Z
    void TrimCachedViews(int);
};
