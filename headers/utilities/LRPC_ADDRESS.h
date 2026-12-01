#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 52 member(s).
class LRPC_ADDRESS {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AlpcDeferredSend@LRPC_ADDRESS@@QEAAJPEAU_PORT_MESSAGE@@@Z
    long AlpcDeferredSend(_PORT_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AlpcFreeSection@LRPC_ADDRESS@@QEAAXPEAX@Z
    void AlpcFreeSection(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AlpcFreeView@LRPC_ADDRESS@@QEAAXPEAX@Z
    void AlpcFreeView(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AlpcSend@LRPC_ADDRESS@@QEAAJPEAU_PORT_MESSAGE@@HPEAX1_KPEAVLRPC_SYSTEM_HANDLE_DATA@@@Z
    long AlpcSend(_PORT_MESSAGE *, int, void *, void *, uint64_t, LRPC_SYSTEM_HANDLE_DATA *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CheckCompletionListUsage@LRPC_ADDRESS@@UEAAXXZ
    virtual void CheckCompletionListUsage();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CommitDeactivateAddress@LRPC_ADDRESS@@UEAAXXZ
    virtual void CommitDeactivateAddress();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CompleteListen@LRPC_ADDRESS@@UEAAJXZ
    virtual long CompleteListen();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CompleteListenAbort@LRPC_ADDRESS@@UEAAXXZ
    virtual void CompleteListenAbort();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CompletionListNeedsActivating@LRPC_ADDRESS@@QEAAXXZ
    void CompletionListNeedsActivating();
    // Category: Method | Source: PDB Internal
    // Symbol: ?FaultAlpcPipeAck@LRPC_ADDRESS@@QEAAXPEAU_LRPC_PIPE_ACK@@J@Z
    void FaultAlpcPipeAck(_LRPC_PIPE_ACK *, long);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetCallBatchesPerUnitOfTime@LRPC_ADDRESS@@QEAAKXZ
    unsigned long GetCallBatchesPerUnitOfTime();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetClientSid@LRPC_ADDRESS@@QEAAJPEAU_PORT_MESSAGE@@PEAPEAX@Z
    long GetClientSid(_PORT_MESSAGE *, void * *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetCurrentModifiedId@LRPC_ADDRESS@@QEAAJPEAU_PORT_MESSAGE@@PEAU_LUID@@@Z
    long GetCurrentModifiedId(_PORT_MESSAGE *, _LUID *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetNetworkAddressVector@LRPC_ADDRESS@@UEAAPEAUNETWORK_ADDRESS_VECTOR@@XZ
    virtual NETWORK_ADDRESS_VECTOR * GetNetworkAddressVector();
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleFailureNoAssociation@LRPC_ADDRESS@@QEAAXJPEAU_PORT_MESSAGE@@HHH@Z
    void HandleFailureNoAssociation(long, _PORT_MESSAGE *, int, int, int);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsBufferInCompletionList@LRPC_ADDRESS@@QEAAHPEAX@Z
    int IsBufferInCompletionList(void *);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0LRPC_ADDRESS@@QEAA@PEAJ@Z
    LRPC_ADDRESS(long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?PrepareDeactivateAddress@LRPC_ADDRESS@@UEAAJXZ
    virtual long PrepareDeactivateAddress();
    // Category: Method | Source: PDB Internal
    // Symbol: ?ProcessIO@LRPC_ADDRESS@@QEAAXPEAX@Z
    void ProcessIO(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RevertDeactivateAddress@LRPC_ADDRESS@@UEAAXXZ
    virtual void RevertDeactivateAddress();
    // Category: Method | Source: PDB Internal
    // Symbol: ?RpcFreeLrpcAddressBuffer@LRPC_ADDRESS@@QEAAXPEAX@Z
    void RpcFreeLrpcAddressBuffer(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ServerSetupAddress@LRPC_ADDRESS@@UEAAJPEAGPEAPEAGIPEAXKK@Z
    virtual long ServerSetupAddress(unsigned short *, unsigned short * *, unsigned int, void *, unsigned long, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ServerStartingToListen@LRPC_ADDRESS@@UEAAJII@Z
    virtual long ServerStartingToListen(unsigned int, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ServerStopAddress@LRPC_ADDRESS@@UEAAXXZ
    virtual void ServerStopAddress();
    // Category: Method | Source: PDB Internal
    // Symbol: ?ServerStoppedListening@LRPC_ADDRESS@@UEAAXXZ
    virtual void ServerStoppedListening();
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1LRPC_ADDRESS@@UEAA@XZ
    virtual ~LRPC_ADDRESS();
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?ActuallySetupAddress@LRPC_ADDRESS@@AEAAJPEAGPEAX@Z
    long ActuallySetupAddress(unsigned short *, void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AddAddressToLrpcAddressList@LRPC_ADDRESS@@AEAAXXZ
    void AddAddressToLrpcAddressList();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CleanupCachedSections@LRPC_ADDRESS@@EEAAXXZ
    virtual void CleanupCachedSections();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CleanupIdleSContexts@LRPC_ADDRESS@@EEAAXXZ
    virtual void CleanupIdleSContexts();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CleanupSparsePipes@LRPC_ADDRESS@@EEAAXXZ
    virtual void CleanupSparsePipes();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CopyAssociationDictionary@LRPC_ADDRESS@@AEAAJPEAVLRPC_SASSOCIATION_DICT@@@Z
    long CopyAssociationDictionary(LRPC_SASSOCIATION_DICT *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DestroyContextHandlesForInterface@LRPC_ADDRESS@@EEAAXPEAU_RPC_SERVER_INTERFACE@@H@Z
    virtual void DestroyContextHandlesForInterface(_RPC_SERVER_INTERFACE *, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DisconnectAlpcPort@LRPC_ADDRESS@@AEAAXPEAXPEAK@Z
    void DisconnectAlpcPort(void *, unsigned long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?EnumerateAndCallEachAssociation@LRPC_ADDRESS@@AEAAXW4AssociationCallbackType@1@PEAX@Z
    void EnumerateAndCallEachAssociation(int, void *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetRpcpStrictAlpcToRpcStatus@LRPC_ADDRESS@@EEAAJJ@Z
    virtual long GetRpcpStrictAlpcToRpcStatus(long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleAckOrNackCallback@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z
    void HandleAckOrNackCallback(_PORT_MESSAGE *, RPCP_ALPC_MESSAGE_ATTRIBUTES *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleBindRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@H@Z
    void HandleBindRequest(_PORT_MESSAGE *, RPCP_ALPC_MESSAGE_ATTRIBUTES *, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleCallbackRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@H@Z
    void HandleCallbackRequest(_PORT_MESSAGE *, RPCP_ALPC_MESSAGE_ATTRIBUTES *, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleCommonFailure@LRPC_ADDRESS@@AEAAXJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@HHH@Z
    void HandleCommonFailure(long, _PORT_MESSAGE *, RPCP_ALPC_MESSAGE_ATTRIBUTES *, int, int, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleConnectionClose@LRPC_ADDRESS@@AEAAXPEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z
    void HandleConnectionClose(RPCP_ALPC_MESSAGE_ATTRIBUTES *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandlePipeAck@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@H@Z
    void HandlePipeAck(_PORT_MESSAGE *, RPCP_ALPC_MESSAGE_ATTRIBUTES *, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleReply@LRPC_ADDRESS@@AEAAXJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z
    void HandleReply(long, _PORT_MESSAGE *, RPCP_ALPC_MESSAGE_ATTRIBUTES *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@0H@Z
    void HandleRequest(_PORT_MESSAGE *, RPCP_ALPC_MESSAGE_ATTRIBUTES *, _PORT_MESSAGE *, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleReservedMessageRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z
    void HandleReservedMessageRequest(_PORT_MESSAGE *, RPCP_ALPC_MESSAGE_ATTRIBUTES *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleRumpMessage@LRPC_ADDRESS@@AEAAXPEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z
    void HandleRumpMessage(RPCP_ALPC_MESSAGE_ATTRIBUTES *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?NewConnectionRequest@LRPC_ADDRESS@@AEAAJPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z
    long NewConnectionRequest(_PORT_MESSAGE *, RPCP_ALPC_MESSAGE_ATTRIBUTES *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RejectNewConnectionRequest@LRPC_ADDRESS@@AEAAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z
    void RejectNewConnectionRequest(_PORT_MESSAGE *, RPCP_ALPC_MESSAGE_ATTRIBUTES *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ShutdownAddress@LRPC_ADDRESS@@AEAAXH@Z
    void ShutdownAddress(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?UnlockCompletionListZone@LRPC_ADDRESS@@AEAAXXZ
    void UnlockCompletionListZone();
};
