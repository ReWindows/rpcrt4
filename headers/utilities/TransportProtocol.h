#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 24 member(s).
class TransportProtocol {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AddObjectToList@TransportProtocol@@QEAAXPEAUBASE_ASYNC_OBJECT@@@Z
    void AddObjectToList(BASE_ASYNC_OBJECT *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AddObjectToProtocolList@TransportProtocol@@SAXPEAUBASE_ASYNC_OBJECT@@@Z
    static void AddObjectToProtocolList(BASE_ASYNC_OBJECT *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FunctionalProtocolDetected@TransportProtocol@@SAXH@Z
    static void FunctionalProtocolDetected(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandlePnPStateChange@TransportProtocol@@SAHXZ
    static int HandlePnPStateChange();
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandleProtocolChange@TransportProtocol@@QEAAXPEAU_WSAPROTOCOL_INFOW@@HH@Z
    void HandleProtocolChange(_WSAPROTOCOL_INFOW *, int, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InitNewAddresses@TransportProtocol@@QEAAXH@Z
    void InitNewAddresses(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RemoveObjectFromList@TransportProtocol@@QEAAXPEAUBASE_ASYNC_OBJECT@@@Z
    void RemoveObjectFromList(BASE_ASYNC_OBJECT *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RemoveObjectFromProtocolList@TransportProtocol@@SAXPEAUBASE_ASYNC_OBJECT@@@Z
    static void RemoveObjectFromProtocolList(BASE_ASYNC_OBJECT *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ResubmitQueriesIfNecessary@TransportProtocol@@SAHXZ
    static int ResubmitQueriesIfNecessary();
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0TransportProtocol@@QEAA@XZ
    TransportProtocol();
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?CancelAddressChangeRequestIfNecessary@TransportProtocol@@AEAAXHH@Z
    void CancelAddressChangeRequestIfNecessary(int, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DoesAddressSocketHaveAddress@TransportProtocol@@AEAAHH@Z
    int DoesAddressSocketHaveAddress(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FirewallTableNeedsUpdating@TransportProtocol@@AEAAHXZ
    int FirewallTableNeedsUpdating();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsAddressChangeFnDefined@TransportProtocol@@AEAAHXZ
    int IsAddressChangeFnDefined();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsAddressChangeMonitoringOn@TransportProtocol@@AEAAHH@Z
    int IsAddressChangeMonitoringOn(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?MirrorProtocolState@TransportProtocol@@AEAAXH@Z
    void MirrorProtocolState(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?MonitorFunctionalProtocolForAddressChange@TransportProtocol@@AEAAHH@Z
    int MonitorFunctionalProtocolForAddressChange(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?OpenAddressChangeRequestSocket@TransportProtocol@@AEAAHH@Z
    int OpenAddressChangeRequestSocket(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RestartProtocol@TransportProtocol@@AEAAXH@Z
    void RestartProtocol(int);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetState@TransportProtocol@@AEAAXW4TransportProtocolStates@@H@Z
    void SetState(int, int);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetStateToLoadedAndMonitorProtocolIfNecessary@TransportProtocol@@AEAAXH@Z
    void SetStateToLoadedAndMonitorProtocolIfNecessary(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?SubmitAddressChangeQuery@TransportProtocol@@AEAAHXZ
    int SubmitAddressChangeQuery();
    // Category: Method | Source: PDB Internal
    // Symbol: ?UnloadProtocol@TransportProtocol@@AEAAXH@Z
    void UnloadProtocol(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?VerifyProtocolIsFunctional@TransportProtocol@@AEAAHH@Z
    int VerifyProtocolIsFunctional(int);
};
