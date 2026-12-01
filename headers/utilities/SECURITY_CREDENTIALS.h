#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 8 member(s).
class SECURITY_CREDENTIALS {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AcquireCredentialsForClient@SECURITY_CREDENTIALS@@QEAAJPEAXKK@Z
    long AcquireCredentialsForClient(void *, unsigned long, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DereferenceCredentials@SECURITY_CREDENTIALS@@QEAAXXZ
    void DereferenceCredentials();
    // Category: Method | Source: PDB Internal
    // Symbol: ?FreeCredentials@SECURITY_CREDENTIALS@@QEAAXXZ
    void FreeCredentials();
    // Category: Method | Source: PDB Internal
    // Symbol: ?InquireDefaultPrincName@SECURITY_CREDENTIALS@@QEAAJPEAPEAG@Z
    long InquireDefaultPrincName(unsigned short * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ReferenceCredentials@SECURITY_CREDENTIALS@@QEAAXXZ
    void ReferenceCredentials();
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0SECURITY_CREDENTIALS@@QEAA@XZ
    SECURITY_CREDENTIALS();
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1SECURITY_CREDENTIALS@@QEAA@XZ
    ~SECURITY_CREDENTIALS();
};
