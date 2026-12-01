#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 22 member(s).
class OSF_ADDRESS {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AddAssociation@OSF_ADDRESS@@QEAAHPEAVOSF_ASSOCIATION@@@Z
    int AddAssociation(OSF_ASSOCIATION *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CommitDeactivateAddress@OSF_ADDRESS@@UEAAXXZ
    virtual void CommitDeactivateAddress();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CompleteListen@OSF_ADDRESS@@UEAAJXZ
    virtual long CompleteListen();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CompleteListenAbort@OSF_ADDRESS@@UEAAXXZ
    virtual void CompleteListenAbort();
    // Category: Method | Source: PDB Internal
    // Symbol: ?DestroyContextHandlesForInterface@OSF_ADDRESS@@UEAAXPEAU_RPC_SERVER_INTERFACE@@H@Z
    virtual void DestroyContextHandlesForInterface(_RPC_SERVER_INTERFACE *, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FindAssociation@OSF_ADDRESS@@QEAAPEAVOSF_ASSOCIATION@@KPEAVRPC_CLIENT_PROCESS_IDENTIFIER@@@Z
    OSF_ASSOCIATION * FindAssociation(unsigned long, RPC_CLIENT_PROCESS_IDENTIFIER *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetNetworkAddressVector@OSF_ADDRESS@@UEAAPEAUNETWORK_ADDRESS_VECTOR@@XZ
    virtual NETWORK_ADDRESS_VECTOR * GetNetworkAddressVector();
    // Category: Method | Source: PDB Internal
    // Symbol: ?NewConnection@OSF_ADDRESS@@QEAAPEAVOSF_SCONNECTION@@XZ
    OSF_SCONNECTION * NewConnection();
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0OSF_ADDRESS@@QEAA@PEAVTRANS_INFO@@PEAJ@Z
    OSF_ADDRESS(TRANS_INFO *, long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?PnpNotify@OSF_ADDRESS@@UEAAXXZ
    virtual void PnpNotify();
    // Category: Method | Source: PDB Internal
    // Symbol: ?PrepareDeactivateAddress@OSF_ADDRESS@@UEAAJXZ
    virtual long PrepareDeactivateAddress();
    // Category: Method | Source: PDB Internal
    // Symbol: ?RemoveAssociation@OSF_ADDRESS@@QEAAPEAVOSF_ASSOCIATION@@HPEAV2@@Z
    OSF_ASSOCIATION * RemoveAssociation(int, OSF_ASSOCIATION *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RevertDeactivateAddress@OSF_ADDRESS@@UEAAXXZ
    virtual void RevertDeactivateAddress();
    // Category: Method | Source: PDB Internal
    // Symbol: ?ServerSetupAddress@OSF_ADDRESS@@UEAAJPEAGPEAPEAGIPEAXKK@Z
    virtual long ServerSetupAddress(unsigned short *, unsigned short * *, unsigned int, void *, unsigned long, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ServerStartingToListen@OSF_ADDRESS@@UEAAJII@Z
    virtual long ServerStartingToListen(unsigned int, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ServerStopAddress@OSF_ADDRESS@@UEAAXXZ
    virtual void ServerStopAddress();
    // Category: Method | Source: PDB Internal
    // Symbol: ?ServerStoppedListening@OSF_ADDRESS@@UEAAXXZ
    virtual void ServerStoppedListening();
    // Category: Method | Source: PDB Internal
    // Symbol: ?TransSecondary@OSF_ADDRESS@@UEAAJPEAEI@Z
    virtual long TransSecondary(unsigned char *, unsigned int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TransSecondarySize@OSF_ADDRESS@@UEAAIXZ
    virtual unsigned int TransSecondarySize();
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1OSF_ADDRESS@@UEAA@XZ
    virtual ~OSF_ADDRESS();
};
