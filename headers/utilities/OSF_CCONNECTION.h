#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 51 member(s).
class OSF_CCONNECTION {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AcquireCausalOrder@OSF_CCONNECTION@@QEAAHK@Z
    int AcquireCausalOrder(unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ActuallyDoBinding@OSF_CCONNECTION@@QEAAJPEAVOSF_CCALL@@HKPEAPEAVOSF_BINDING@@PEAHPEAW4FAILURE_COUNT_STATE@@@Z
    long ActuallyDoBinding(OSF_CCALL *, int, unsigned long, OSF_BINDING * *, int *, int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AddActiveCall@OSF_CCONNECTION@@QEAAJKPEAVOSF_CCALL@@@Z
    long AddActiveCall(unsigned long, OSF_CCALL *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AddCall@OSF_CCONNECTION@@QEAAJPEAVOSF_CCALL@@@Z
    long AddCall(OSF_CCALL *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AddPContext@OSF_CCONNECTION@@QEAAHPEAVOSF_BINDING@@@Z
    int AddPContext(OSF_BINDING *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AdvanceToNextCall@OSF_CCONNECTION@@QEAAXXZ
    void AdvanceToNextCall();
    // Category: Method | Source: PDB Internal
    // Symbol: ?AllocateCCall@OSF_CCONNECTION@@QEAAJPEAPEAVOSF_CCALL@@@Z
    long AllocateCCall(OSF_CCALL * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ConnectionAborted@OSF_CCONNECTION@@QEAAXJH@Z
    void ConnectionAborted(long, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DealWithAlterContextResp@OSF_CCONNECTION@@QEAAJPEAVOSF_CCALL@@PEAPEAUrpcconn_common@@PEAH2@Z
    long DealWithAlterContextResp(OSF_CCALL *, rpcconn_common * *, int *, int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DeleteConnection@OSF_CCONNECTION@@QEAAXXZ
    void DeleteConnection();
    // Category: Method | Source: PDB Internal
    // Symbol: ?DeletePContext@OSF_CCONNECTION@@QEAAXPEAVOSF_BINDING@@@Z
    void DeletePContext(OSF_BINDING *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?EatAuthInfoFromDroppedPacket@OSF_CCONNECTION@@QEAAJPEAUrpcconn_common@@I@Z
    long EatAuthInfoFromDroppedPacket(rpcconn_common *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FinishSecurityContextSetup@OSF_CCONNECTION@@QEAAJPEAVOSF_CCALL@@PEAPEAUrpcconn_common@@PEAIPEAHK@Z
    long FinishSecurityContextSetup(OSF_CCALL *, rpcconn_common * *, unsigned int *, int *, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeCCall@OSF_CCONNECTION@@QEAAXPEAVOSF_CCALL@@JK@Z
    void FreeCCall(OSF_CCALL *, long, unsigned long);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsVerificationTrailerNecessary@OSF_CCONNECTION@@QEAAHPEAVCSECURITY_CONTEXT@@@Z
    int IsVerificationTrailerNecessary(CSECURITY_CONTEXT *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?KeepConnectionOnAccessDenied@OSF_CCONNECTION@@QEAAHXZ
    int KeepConnectionOnAccessDenied();
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0OSF_CCONNECTION@@QEAA@PEAVOSF_CASSOCIATION@@PEAURPC_CONNECTION_TRANSPORT@@IPEAUCLIENT_AUTH_INFO@@HHPEAVOSF_CCALL@@PEAJ@Z
    OSF_CCONNECTION(OSF_CASSOCIATION *, RPC_CONNECTION_TRANSPORT *, unsigned int, CLIENT_AUTH_INFO *, int, int, OSF_CCALL *, long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?OpenConnectionAndBind@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@KHPEAW4FAILURE_COUNT_STATE@@@Z
    long OpenConnectionAndBind(OSF_BINDING_HANDLE *, unsigned long, int, int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?OsfDeleteIdleConnections@OSF_CCONNECTION@@SAXXZ
    static void OsfDeleteIdleConnections();
    // Category: Method | Source: PDB Internal
    // Symbol: ?ProcessReceiveComplete@OSF_CCONNECTION@@QEAAXJPEAEI@Z
    void ProcessReceiveComplete(long, unsigned char *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ProcessSendComplete@OSF_CCONNECTION@@UEAAXJPEAE@Z
    virtual void ProcessSendComplete(long, unsigned char *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ReleaseCausalOrder@OSF_CCONNECTION@@QEAAXXZ
    void ReleaseCausalOrder();
    // Category: Method | Source: PDB Internal
    // Symbol: ?ResetCallId@OSF_CCONNECTION@@QEAAJPEAVOSF_CCALL@@@Z
    long ResetCallId(OSF_CCALL *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendBindPacket@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@HPEAVOSF_CCALL@@EKPEAW4AssocGroupIdLockMode@@HPEAPEAUrpcconn_common@@PEAIPEAU5@I@Z
    long SendBindPacket(OSF_BINDING_HANDLE *, int, OSF_CCALL *, unsigned char, unsigned long, int *, int, rpcconn_common * *, unsigned int *, rpcconn_common *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SendFragment@OSF_CCONNECTION@@QEAAJPEAUrpcconn_common@@PEAVOSF_CCALL@@IIIIIPEAEHPEAXKPEAPEAXPEAI@Z
    long SendFragment(rpcconn_common *, OSF_CCALL *, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned char *, int, void *, unsigned long, void * *, unsigned int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SupportedAuthInfo@OSF_CCONNECTION@@QEAAJPEAUCLIENT_AUTH_INFO@@W4tagNamedPipeType@@HPEAPEAVCSECURITY_CONTEXT@@PEAHPEAK@Z
    long SupportedAuthInfo(CLIENT_AUTH_INFO *, int, int, CSECURITY_CONTEXT * *, int *, unsigned long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SupportedPContext@OSF_CCONNECTION@@QEAAHPEAHH0@Z
    int SupportedPContext(int *, int, int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SupportedPContextLocked@OSF_CCONNECTION@@QEAAHPEAHH0@Z
    int SupportedPContextLocked(int *, int, int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TransAbortConnection@OSF_CCONNECTION@@QEAAXXZ
    void TransAbortConnection();
    // Category: Method | Source: PDB Internal
    // Symbol: ?TransAsyncReceive@OSF_CCONNECTION@@QEAAJXZ
    long TransAsyncReceive();
    // Category: Method | Source: PDB Internal
    // Symbol: ?TransAsyncSend@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAXI1@Z
    long TransAsyncSend(OSF_BINDING_HANDLE *, void *, unsigned int, void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TransCheckForShutdown@OSF_CCONNECTION@@QEAAJXZ
    long TransCheckForShutdown();
    // Category: Method | Source: PDB Internal
    // Symbol: ?TransClose@OSF_CCONNECTION@@QEAAXXZ
    void TransClose();
    // Category: Method | Source: PE Export
    // Symbol: ?TransFreeBuffer@OSF_CCONNECTION@@QEAAXPEAX@Z
    void TransFreeBuffer(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TransGetBuffer@OSF_CCONNECTION@@QEAAJPEAPEAXI@Z
    long TransGetBuffer(void * *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TransInitComplete@OSF_CCONNECTION@@QEAAXXZ
    void TransInitComplete();
    // Category: Method | Source: PDB Internal
    // Symbol: ?TransInitialize@OSF_CCONNECTION@@QEAAJPEAG0@Z
    long TransInitialize(unsigned short *, unsigned short *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TransOpen@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAG111PEAXHK@Z
    long TransOpen(OSF_BINDING_HANDLE *, unsigned short *, unsigned short *, unsigned short *, unsigned short *, void *, int, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TransPostEvent@OSF_CCONNECTION@@QEAAJPEAX@Z
    long TransPostEvent(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TransReceive@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAPEAXPEAIK@Z
    long TransReceive(OSF_BINDING_HANDLE *, void * *, unsigned int *, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TransSend@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAXIHHK@Z
    long TransSend(OSF_BINDING_HANDLE *, void *, unsigned int, int, int, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TransSendReceive@OSF_CCONNECTION@@QEAAJPEAVOSF_BINDING_HANDLE@@PEAXIPEAPEAXPEAIK@Z
    long TransSendReceive(OSF_BINDING_HANDLE *, void *, unsigned int, void * *, unsigned int *, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TransSetSendBufferSize@OSF_CCONNECTION@@QEAAJK@Z
    long TransSetSendBufferSize(unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TransferDefaultSecurityContextToCall@OSF_CCONNECTION@@QEAAXPEAVOSF_CCALL@@@Z
    void TransferDefaultSecurityContextToCall(OSF_CCALL *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TurnOnOffKeepAlives@OSF_CCONNECTION@@QEAAJHK@Z
    long TurnOnOffKeepAlives(int, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ValidateHeader@OSF_CCONNECTION@@QEAAJPEAUrpcconn_common@@K@Z
    long ValidateHeader(rpcconn_common *, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?WaitForSend@OSF_CCONNECTION@@QEAAXXZ
    void WaitForSend();
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1OSF_CCONNECTION@@UEAA@XZ
    virtual ~OSF_CCONNECTION();
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?TransQueryServerIpAddress@OSF_CCONNECTION@@AEAAXPEAVRPC_CLIENT_IP_ADDRESS@@@Z
    void TransQueryServerIpAddress(RPC_CLIENT_IP_ADDRESS *);
};
