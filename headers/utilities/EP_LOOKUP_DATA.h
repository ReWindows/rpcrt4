#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 13 member(s).
class EP_LOOKUP_DATA {
public:
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0EP_LOOKUP_DATA@@QEAA@PEAV0@PEAVMUTEX@@PEAJ@Z
    EP_LOOKUP_DATA(EP_LOOKUP_DATA *, MUTEX *, long *);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0EP_LOOKUP_DATA@@QEAA@P6AXPEAVEP_LOOKUP@@@ZPEAXPEAUCLIENT_AUTH_INFO@@HPEAU_GUID@@PEAG5PEAU_RPC_CLIENT_INTERFACE@@PEAVMUTEX@@@Z
    EP_LOOKUP_DATA(void ( *)(EP_LOOKUP *), void *, CLIENT_AUTH_INFO *, int, _GUID *, unsigned short *, unsigned short *, _RPC_CLIENT_INTERFACE *, MUTEX *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FatalLookupErrorEncountered@EP_LOOKUP_DATA@@QEAAJXZ
    long FatalLookupErrorEncountered();
    // Category: Method | Source: PDB Internal
    // Symbol: ?LookupFailedCleanup@EP_LOOKUP_DATA@@QEAAXXZ
    void LookupFailedCleanup();
    // Category: Method | Source: PDB Internal
    // Symbol: ?LookupNextChunk@EP_LOOKUP_DATA@@QEAAJXZ
    long LookupNextChunk();
    // Category: Method | Source: PDB Internal
    // Symbol: ?LookupNotifyRoutine@EP_LOOKUP_DATA@@QEAAXXZ
    void LookupNotifyRoutine();
    // Category: Method | Source: PDB Internal
    // Symbol: ?ProcessNextChunk@EP_LOOKUP_DATA@@QEAAJXZ
    long ProcessNextChunk();
    // Category: Method | Source: PDB Internal
    // Symbol: ?ResolveEndpoint@EP_LOOKUP_DATA@@QEAAJPEAG00IKKPEAVRPC_HTTP_RDR_DATA@@PEAPEAG@Z
    long ResolveEndpoint(unsigned short *, unsigned short *, unsigned short *, unsigned int, unsigned long, unsigned long, RPC_HTTP_RDR_DATA *, unsigned short * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ReturnLookupValues@EP_LOOKUP_DATA@@QEAAJPEAPEAG@Z
    long ReturnLookupValues(unsigned short * *);
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?CommonInit@EP_LOOKUP_DATA@@AEAAXXZ
    void CommonInit();
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeOldLookupData@EP_LOOKUP_DATA@@AEAAXXZ
    void FreeOldLookupData();
    // Category: Method | Source: PDB Internal
    // Symbol: ?ResetLookupData@EP_LOOKUP_DATA@@AEAAXXZ
    void ResetLookupData();
};
