#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 47 member(s).
class LRPC_SASSOCIATION {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AddActiveCall@LRPC_SASSOCIATION@@QEAAHPEAVLRPC_SCALL@@@Z
    int AddActiveCall(LRPC_SCALL *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AddBinding@LRPC_SASSOCIATION@@QEAAJPEAU_LRPC_BIND_MESSAGE@@@Z
    long AddBinding(_LRPC_BIND_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AlpcAllocateSectionAndView@LRPC_SASSOCIATION@@QEAAJ_KU_CLIENT_ID@@PEAPEAX2PEA_K@Z
    long AlpcAllocateSectionAndView(uint64_t, _CLIENT_ID, void * *, void * *, uint64_t *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AlpcFreeCallbackSection@LRPC_SASSOCIATION@@QEAAXPEAX@Z
    void AlpcFreeCallbackSection(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AlpcFreeCallbackView@LRPC_SASSOCIATION@@QEAAXPEAX@Z
    void AlpcFreeCallbackView(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AlpcFreeSection@LRPC_SASSOCIATION@@QEAAXPEAX_KU_CLIENT_ID@@@Z
    void AlpcFreeSection(void *, uint64_t, _CLIENT_ID);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AlpcSendWaitReceivePort@LRPC_SASSOCIATION@@QEAAJKPEAU_PORT_MESSAGE@@PEAU_ALPC_MESSAGE_ATTRIBUTES@@0PEA_K1PEAT_LARGE_INTEGER@@@Z
    long AlpcSendWaitReceivePort(unsigned long, _PORT_MESSAGE *, _ALPC_MESSAGE_ATTRIBUTES *, _PORT_MESSAGE *, uint64_t *, _ALPC_MESSAGE_ATTRIBUTES *, _LARGE_INTEGER *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CFCallDispatchFailure@LRPC_SASSOCIATION@@QEAAHPEAU_LRPC_REQUEST_MESSAGE@@@Z
    int CFCallDispatchFailure(_LRPC_REQUEST_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CleanupIdleSContexts@LRPC_SASSOCIATION@@QEAAXXZ
    void CleanupIdleSContexts();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CleanupSparsePipes@LRPC_SASSOCIATION@@QEAAXXZ
    void CleanupSparsePipes();
    // Category: Method | Source: PDB Internal
    // Symbol: ?DeleteCausalFlowEntry@LRPC_SASSOCIATION@@QEAAXPEAVLRPC_SCAUSAL_FLOW@@H@Z
    void DeleteCausalFlowEntry(LRPC_SCAUSAL_FLOW *, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DeleteFlowsFromRequest@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_DELETE_FLOW_INFO@@K@Z
    void DeleteFlowsFromRequest(_LRPC_DELETE_FLOW_INFO *, unsigned long);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetClientName@LRPC_SASSOCIATION@@QEAAJPEAVLRPC_SCALL@@PEAKPEAPEAG@Z
    long GetClientName(LRPC_SCALL *, unsigned long *, unsigned short * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleAckOrNackCallback@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_SHORT_CTRL_MESSAGE@@@Z
    void HandleAckOrNackCallback(_LRPC_SHORT_CTRL_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleBrokenPipeMessage@LRPC_SASSOCIATION@@QEAAXPEAU_PORT_MESSAGE@@PEAU_LRPC_BROKEN_PIPE_MESSAGE@@@Z
    void HandleBrokenPipeMessage(_PORT_MESSAGE *, _LRPC_BROKEN_PIPE_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleCallbackRequest@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_REQUEST_MESSAGE@@PEAU_LRPC_RESPONSE_MESSAGE@@PEAVRPCP_ALPC_MESSAGE_ATTRIBUTES@@@Z
    void HandleCallbackRequest(_LRPC_REQUEST_MESSAGE *, _LRPC_RESPONSE_MESSAGE *, RPCP_ALPC_MESSAGE_ATTRIBUTES *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleCancelMessage@LRPC_SASSOCIATION@@QEAAXK@Z
    void HandleCancelMessage(unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandlePipeAckOrPull@LRPC_SASSOCIATION@@QEAAJPEAPEAU_PORT_MESSAGE@@@Z
    long HandlePipeAckOrPull(_PORT_MESSAGE * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleRequest@LRPC_SASSOCIATION@@QEAAXPEAU_PORT_MESSAGE@@0PEAX_KHPEAVRPCP_ALPC_TOKEN_ATTR@@PEAVRPCP_ALPC_HANDLE_ATTR@@@Z
    void HandleRequest(_PORT_MESSAGE *, _PORT_MESSAGE *, void *, uint64_t, int, RPCP_ALPC_TOKEN_ATTR *, RPCP_ALPC_HANDLE_ATTR *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleRumpMessage@LRPC_SASSOCIATION@@QEAAXPEAVLRPC_SCALL@@@Z
    void HandleRumpMessage(LRPC_SCALL *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ImpersonateClient@LRPC_SASSOCIATION@@QEAAJPEAU_PORT_MESSAGE@@@Z
    long ImpersonateClient(_PORT_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ImpersonateClientContainer@LRPC_SASSOCIATION@@QEAAJPEAU_PORT_MESSAGE@@@Z
    long ImpersonateClientContainer(_PORT_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ImpersonateClientEx@LRPC_SASSOCIATION@@QEAAJPEAU_PORT_MESSAGE@@@Z
    long ImpersonateClientEx(_PORT_MESSAGE *);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0LRPC_SASSOCIATION@@QEAA@PEAVLRPC_ADDRESS@@@Z
    LRPC_SASSOCIATION(LRPC_ADDRESS *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?LookupBinding@LRPC_SASSOCIATION@@QEAAPEAVLRPC_SBINDING@@K@Z
    LRPC_SBINDING * LookupBinding(unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?MaybeQueueCall@LRPC_SASSOCIATION@@QEAAJPEAVLRPC_SCALL@@PEAHPEAPEAVLRPC_SCAUSAL_FLOW@@@Z
    long MaybeQueueCall(LRPC_SCALL *, int *, LRPC_SCAUSAL_FLOW * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?MessageReceived@LRPC_SASSOCIATION@@QEAAXXZ
    void MessageReceived();
    // Category: Method | Source: PDB Internal
    // Symbol: ?ProcessCausalFlowGapBatch@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_BROKEN_FLOWS_MESSAGE@@@Z
    void ProcessCausalFlowGapBatch(_LRPC_BROKEN_FLOWS_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ProcessCausalFlowGapSingle@LRPC_SASSOCIATION@@QEAAXPEAU_LRPC_BROKEN_FLOW_ELEMENT@@HPEAVLRPC_SCAUSAL_FLOW@@@Z
    void ProcessCausalFlowGapSingle(_LRPC_BROKEN_FLOW_ELEMENT *, int, LRPC_SCAUSAL_FLOW *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RemoveActiveCall@LRPC_SASSOCIATION@@QEAAXPEAVLRPC_SCALL@@@Z
    void RemoveActiveCall(LRPC_SCALL *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RemoveFromAddressDictionary@LRPC_SASSOCIATION@@QEAAXXZ
    void RemoveFromAddressDictionary();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetDisconnectNotificationEvent@LRPC_SASSOCIATION@@QEAAJPEAX@Z
    long SetDisconnectNotificationEvent(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TrimCachedSections@LRPC_SASSOCIATION@@QEAAXH@Z
    void TrimCachedSections(int);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1LRPC_SASSOCIATION@@UEAA@XZ
    virtual ~LRPC_SASSOCIATION();
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AgeOldestCachedSContext@LRPC_SASSOCIATION@@AEAAXXZ
    void AgeOldestCachedSContext();
    // Category: Method | Source: PDB Internal
    // Symbol: ?AllocateCall@LRPC_SASSOCIATION@@AEAAJPEAPEAVLRPC_SCALL@@K@Z
    long AllocateCall(LRPC_SCALL * *, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FindActiveCall@LRPC_SASSOCIATION@@AEAAPEAVLRPC_SCALL@@_KW4tagActiveCallTypes@@@Z
    LRPC_SCALL * FindActiveCall(uint64_t, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FindOrCreateCausalFlow@LRPC_SASSOCIATION@@AEAAPEAVLRPC_SCAUSAL_FLOW@@_KHHH@Z
    LRPC_SCAUSAL_FLOW * FindOrCreateCausalFlow(uint64_t, int, int, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeAllCausalFlows@LRPC_SASSOCIATION@@AEAAXXZ
    void FreeAllCausalFlows();
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeCachedCalls@LRPC_SASSOCIATION@@AEAAXXZ
    void FreeCachedCalls();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetRpcpStrictAlpcToRpcStatus@LRPC_SASSOCIATION@@EEAAJJ@Z
    virtual long GetRpcpStrictAlpcToRpcStatus(long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandlePipeChunk@LRPC_SASSOCIATION@@AEAAXPEAU_LRPC_REQUEST_MESSAGE@@PEAU_PORT_MESSAGE@@PEAX_KH@Z
    void HandlePipeChunk(_LRPC_REQUEST_MESSAGE *, _PORT_MESSAGE *, void *, uint64_t, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?MessageReceivedWithClosePending@LRPC_SASSOCIATION@@AEAAXXZ
    void MessageReceivedWithClosePending();
    // Category: Method | Source: PDB Internal
    // Symbol: ?NotifyAllActiveCalls@LRPC_SASSOCIATION@@AEAAXXZ
    void NotifyAllActiveCalls();
    // Category: Method | Source: PDB Internal
    // Symbol: ?SparsePipeDetected@LRPC_SASSOCIATION@@AEAAJPEAVLRPC_SCALL@@@Z
    long SparsePipeDetected(LRPC_SCALL *);
};
