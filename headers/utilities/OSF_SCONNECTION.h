#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 37 member(s).
class OSF_SCONNECTION {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AbortConnection@OSF_SCONNECTION@@QEAAXXZ
    void AbortConnection();
    // Category: Method | Source: PDB Internal
    // Symbol: ?AbortQueuedCalls@OSF_SCONNECTION@@QEAAXXZ
    void AbortQueuedCalls();
    // Category: Method | Source: PDB Internal
    // Symbol: ?AcceptFirstTime@OSF_SCONNECTION@@QEAAJPEAVSECURITY_CREDENTIALS@@PEAU_SecBufferDesc@@1KKK@Z
    long AcceptFirstTime(SECURITY_CREDENTIALS *, _SecBufferDesc *, _SecBufferDesc *, unsigned long, unsigned long, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AcceptThirdLeg@OSF_SCONNECTION@@QEAAJKPEAU_SecBufferDesc@@0@Z
    long AcceptThirdLeg(unsigned long, _SecBufferDesc *, _SecBufferDesc *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AlterContextRequested@OSF_SCONNECTION@@QEAAHPEAUrpcconn_bind@@I@Z
    int AlterContextRequested(rpcconn_bind *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AssociationRequested@OSF_SCONNECTION@@QEAAHPEAUrpcconn_bind@@I@Z
    int AssociationRequested(rpcconn_bind *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DispatchQueuedCalls@OSF_SCONNECTION@@QEAAXXZ
    void DispatchQueuedCalls();
    // Category: Method | Source: PDB Internal
    // Symbol: ?FindCall@OSF_SCONNECTION@@QEAAPEAVOSF_SCALL@@K@Z
    OSF_SCALL * FindCall(unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FindSecurityContext@OSF_SCONNECTION@@QEAAPEAVSSECURITY_CONTEXT@@KKK@Z
    SSECURITY_CONTEXT * FindSecurityContext(unsigned long, unsigned long, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeObject@OSF_SCONNECTION@@UEAAXXZ
    virtual void FreeObject();
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeSCall@OSF_SCONNECTION@@QEAAXPEAVOSF_SCALL@@H@Z
    void FreeSCall(OSF_SCALL *, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ImpersonateClient@OSF_SCONNECTION@@QEAAJXZ
    long ImpersonateClient();
    // Category: Method | Source: PDB Internal
    // Symbol: ?InqRemoteConnAddress@OSF_SCONNECTION@@QEAAJPEAXPEAK1@Z
    long InqRemoteConnAddress(void *, unsigned long *, unsigned long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InqTransportType@OSF_SCONNECTION@@UEAAXPEAI@Z
    virtual void InqTransportType(unsigned int *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsClientLocal@OSF_SCONNECTION@@QEAAJPEAI@Z
    long IsClientLocal(unsigned int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?LookupBinding@OSF_SCONNECTION@@QEAAPEAVOSF_SBINDING@@G@Z
    OSF_SBINDING * LookupBinding(unsigned short);
    // Category: Method | Source: PDB Internal
    // Symbol: ?MaybeQueueThisCall@OSF_SCONNECTION@@QEAAHPEAVOSF_SCALL@@@Z
    int MaybeQueueThisCall(OSF_SCALL *);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0OSF_SCONNECTION@@QEAA@PEAVOSF_ADDRESS@@PEAURPC_CONNECTION_TRANSPORT@@PEAJ@Z
    OSF_SCONNECTION(OSF_ADDRESS *, RPC_CONNECTION_TRANSPORT *, long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?PickleEEInfoIntoPacket@OSF_SCONNECTION@@QEAAH_KPEAPEAXPEA_K@Z
    int PickleEEInfoIntoPacket(uint64_t, void * *, uint64_t *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ProcessReceiveComplete@OSF_SCONNECTION@@QEAAXJPEAEI@Z
    void ProcessReceiveComplete(long, unsigned char *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendBindNak@OSF_SCONNECTION@@QEAAHGK@Z
    int SendBindNak(unsigned short, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendFault@OSF_SCONNECTION@@QEAAXJHKG@Z
    void SendFault(long, int, unsigned long, unsigned short);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendFragment@OSF_SCONNECTION@@QEAAJPEAUrpcconn_common@@IIIPEAEHPEAXPEAVOSF_SCALL@@H@Z
    long SendFragment(rpcconn_common *, unsigned int, unsigned int, unsigned int, unsigned char *, int, void *, OSF_SCALL *, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TransAsyncReceive@OSF_SCONNECTION@@UEAAJXZ
    virtual long TransAsyncReceive();
    // Category: Method | Source: PDB Internal
    // Symbol: ?TransAsyncSend@OSF_SCONNECTION@@UEAAJPEAXI0@Z
    virtual long TransAsyncSend(void *, unsigned int, void *);
    // Category: Method | Source: PE Export
    // Symbol: ?TransFreeBuffer@OSF_SCONNECTION@@UEAAXPEAX@Z
    virtual void TransFreeBuffer(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TransQueryClientIpAddress@OSF_SCONNECTION@@QEAAXPEAVRPC_CLIENT_IP_ADDRESS@@@Z
    void TransQueryClientIpAddress(RPC_CLIENT_IP_ADDRESS *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TransQueryClientNetworkAddress@OSF_SCONNECTION@@QEAAJPEAPEAG@Z
    long TransQueryClientNetworkAddress(unsigned short * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TransQueryClientProcess@OSF_SCONNECTION@@QEAAHPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z
    int TransQueryClientProcess(RPC_CLIENT_PROCESS_IDENTIFIER *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TransSend@OSF_SCONNECTION@@UEAAJPEAXI@Z
    virtual long TransSend(void *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TransSetSendBufferSize@OSF_SCONNECTION@@QEAAJK@Z
    long TransSetSendBufferSize(unsigned long);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1OSF_SCONNECTION@@UEAA@XZ
    virtual ~OSF_SCONNECTION();
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?CanPContextBeAdded@OSF_SCONNECTION@@AEAAHGPEAVRPC_INTERFACE@@HPEAH@Z
    int CanPContextBeAdded(unsigned short, RPC_INTERFACE *, int, int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ProcessPContextList@OSF_SCONNECTION@@AEAAJPEAVOSF_ADDRESS@@PEAUp_cont_list_t@@PEAIHPEAUp_result_list_t@@@Z
    long ProcessPContextList(OSF_ADDRESS *, p_cont_list_t *, unsigned int *, int, p_result_list_t *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetLastSecurityContext@OSF_SCONNECTION@@AEAAXPEAVSSECURITY_CONTEXT@@@Z
    void SetLastSecurityContext(SSECURITY_CONTEXT *);
};
