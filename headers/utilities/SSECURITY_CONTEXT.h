#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 6 member(s).
class SSECURITY_CONTEXT {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AddReference@SSECURITY_CONTEXT@@QEAAXXZ
    void AddReference();
    // Category: Method | Source: PDB Internal
    // Symbol: ?DeletePac@SSECURITY_CONTEXT@@QEAAXXZ
    void DeletePac();
    // Category: Method | Source: PDB Internal
    // Symbol: ?RemoveReference@SSECURITY_CONTEXT@@QEAAXXZ
    void RemoveReference();
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0SSECURITY_CONTEXT@@QEAA@PEAUCLIENT_AUTH_INFO@@IHPEAJ@Z
    SSECURITY_CONTEXT(CLIENT_AUTH_INFO *, unsigned int, int, long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ValidateUpgradeCriteria@SSECURITY_CONTEXT@@QEAAXXZ
    void ValidateUpgradeCriteria();
protected:
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1SSECURITY_CONTEXT@@IEAA@XZ
    ~SSECURITY_CONTEXT();
};
