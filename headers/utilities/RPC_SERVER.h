#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 35 member(s).
class RPC_SERVER {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AcquireCredentials@RPC_SERVER@@QEAAJKKPEAPEAVSECURITY_CREDENTIALS@@@Z
    long AcquireCredentials(unsigned long, unsigned long, SECURITY_CREDENTIALS * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ActivateInterfaceGroup@RPC_SERVER@@QEAAJPEAXH@Z
    long ActivateInterfaceGroup(void *, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AddAddress@RPC_SERVER@@QEAAHPEAVRPC_ADDRESS@@@Z
    int AddAddress(RPC_ADDRESS *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AutoRegisterAuthSvc@RPC_SERVER@@QEAAJPEAGK@Z
    long AutoRegisterAuthSvc(unsigned short *, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CloseInterfaceGroup@RPC_SERVER@@QEAAJPEAX@Z
    long CloseInterfaceGroup(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CreateInterfaceGroup@RPC_SERVER@@QEAAJPEAURPC_INTERFACE_TEMPLATEW@@KPEAURPC_ENDPOINT_TEMPLATEW@@KKP6AXPEAX2K@Z2PEAPEAX@Z
    long CreateInterfaceGroup(RPC_INTERFACE_TEMPLATEW *, unsigned long, RPC_ENDPOINT_TEMPLATEW *, unsigned long, unsigned long, void ( *)(void *, void *, unsigned long), void *, void * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CreateOrUpdateAddresses@RPC_SERVER@@QEAAXXZ
    void CreateOrUpdateAddresses();
    // Category: Method | Source: PDB Internal
    // Symbol: ?DeactivateInterfaceGroup@RPC_SERVER@@QEAAJPEAXHHH@Z
    long DeactivateInterfaceGroup(void *, int, int, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DeleteAddressIfNecessary@RPC_SERVER@@QEAAXPEAVRPC_ADDRESS@@@Z
    void DeleteAddressIfNecessary(RPC_ADDRESS *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?EnumerateAndCallEachAddress@RPC_SERVER@@QEAAJW4AddressCallbackType@1@PEAX@Z
    long EnumerateAndCallEachAddress(int, void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?EnumerateAndCallEachInterface@RPC_SERVER@@QEAAJW4InterfaceCallbackType@1@@Z
    long EnumerateAndCallEachInterface(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FindInterface@RPC_SERVER@@QEAAPEAVRPC_INTERFACE@@PEAU_RPC_SERVER_INTERFACE@@@Z
    RPC_INTERFACE * FindInterface(_RPC_SERVER_INTERFACE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FindInterfaceTransfer@RPC_SERVER@@QEAAJPEAU_RPC_SYNTAX_IDENTIFIER@@0I0PEAPEAVRPC_INTERFACE@@PEAH22@Z
    long FindInterfaceTransfer(_RPC_SYNTAX_IDENTIFIER *, _RPC_SYNTAX_IDENTIFIER *, unsigned int, _RPC_SYNTAX_IDENTIFIER *, RPC_INTERFACE * *, int *, int *, int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FindOrCreateInterface@RPC_SERVER@@QEAAPEAVRPC_INTERFACE@@PEAU_RPC_SERVER_INTERFACE@@PEAJ@Z
    RPC_INTERFACE * FindOrCreateInterface(_RPC_SERVER_INTERFACE *, long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InquireBindings@RPC_SERVER@@QEAAJPEAPEAU_RPC_BINDING_VECTOR@@PEAVRPCP_INTERFACE_GROUP@@PEAX@Z
    long InquireBindings(_RPC_BINDING_VECTOR * *, RPCP_INTERFACE_GROUP *, void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InquireInterfaceIds@RPC_SERVER@@QEAAJPEAPEAURPC_IF_ID_VECTOR@@@Z
    long InquireInterfaceIds(RPC_IF_ID_VECTOR * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InquireManagerEpv@RPC_SERVER@@QEAAJPEAU_RPC_SERVER_INTERFACE@@PEAVRPC_UUID@@PEAPEAX@Z
    long InquireManagerEpv(_RPC_SERVER_INTERFACE *, RPC_UUID *, void * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InquirePrincipalName@RPC_SERVER@@QEAAJKPEAPEAG@Z
    long InquirePrincipalName(unsigned long, unsigned short * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InterfaceExported@RPC_SERVER@@QEAAJPEAU_RPC_SERVER_INTERFACE@@PEAU_UUID_VECTOR@@PEAEH@Z
    long InterfaceExported(_RPC_SERVER_INTERFACE *, _UUID_VECTOR *, unsigned char *, int);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsEndpointRegistered@RPC_SERVER@@QEAAHPEAG0@Z
    int IsEndpointRegistered(unsigned short *, unsigned short *);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0RPC_SERVER@@QEAA@PEAJ@Z
    RPC_SERVER(long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RegisterAuthInfoHelper@RPC_SERVER@@QEAAJPEAGKP6AXPEAX0KPEAPEAXPEAJ@Z1@Z
    long RegisterAuthInfoHelper(unsigned short *, unsigned long, void ( *)(void *, unsigned short *, unsigned long, void * *, long *), void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RegisterAuthInformation@RPC_SERVER@@QEAAJPEAGKP6AXPEAX0KPEAPEAXPEAJ@Z1@Z
    long RegisterAuthInformation(unsigned short *, unsigned long, void ( *)(void *, unsigned short *, unsigned long, void * *, long *), void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RegisterInterface@RPC_SERVER@@QEAAJPEAU_RPC_SERVER_INTERFACE@@PEAVRPC_UUID@@PEAXIIIP6AJ22@Z2PEAVRPCP_INTERFACE_GROUP@@@Z
    long RegisterInterface(_RPC_SERVER_INTERFACE *, RPC_UUID *, void *, unsigned int, unsigned int, unsigned int, long ( *)(void *, void *), void *, RPCP_INTERFACE_GROUP *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RemoveInterface@RPC_SERVER@@QEAAHPEAVRPC_INTERFACE@@@Z
    int RemoveInterface(RPC_INTERFACE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ServerListen@RPC_SERVER@@QEAAJIII@Z
    long ServerListen(unsigned int, unsigned int, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?UnregisterIf@RPC_SERVER@@QEAAJPEAU_RPC_SERVER_INTERFACE@@PEAVRPC_UUID@@IPEAVRPCP_INTERFACE_GROUP@@@Z
    long UnregisterIf(_RPC_SERVER_INTERFACE *, RPC_UUID *, unsigned int, RPCP_INTERFACE_GROUP *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?UpdateIfDictCopy@RPC_SERVER@@QEAAHPEAVRPC_INTERFACE_DICT@@@Z
    int UpdateIfDictCopy(RPC_INTERFACE_DICT *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?UseRpcProtocolSequence@RPC_SERVER@@QEAAJPEAG0I0PEAXKKPEAPEAGHPEAVMTMLinkSymmetric@@PEAVRPCP_INTERFACE_GROUP@@@Z
    long UseRpcProtocolSequence(unsigned short *, unsigned short *, unsigned int, unsigned short *, void *, unsigned long, unsigned long, unsigned short * *, int, MTMLinkSymmetric *, RPCP_INTERFACE_GROUP *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?WaitForStopServerListening@RPC_SERVER@@QEAAJXZ
    long WaitForStopServerListening();
    // Category: Method | Source: PDB Internal
    // Symbol: ?WaitServerListen@RPC_SERVER@@QEAAJXZ
    long WaitServerListen();
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1RPC_SERVER@@QEAA@XZ
    ~RPC_SERVER();
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?DeactivateInterfaceGroupEndpoints@RPC_SERVER@@AEAAJPEAVRPCP_INTERFACE_GROUP@@HH@Z
    long DeactivateInterfaceGroupEndpoints(RPCP_INTERFACE_GROUP *, int, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FindOrCreateInterfaceInternal@RPC_SERVER@@AEAAPEAVRPC_INTERFACE@@PEAU_RPC_SERVER_INTERFACE@@IIIP6AJPEAX1@Z1PEAJPEAHPEAVRPCP_INTERFACE_GROUP@@@Z
    RPC_INTERFACE * FindOrCreateInterfaceInternal(_RPC_SERVER_INTERFACE *, unsigned int, unsigned int, unsigned int, long ( *)(void *, void *), void *, long *, int *, RPCP_INTERFACE_GROUP *);
};
