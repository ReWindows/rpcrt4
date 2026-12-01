#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 8 member(s).
class CLIENT_AUTH_INFO {
public:
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0CLIENT_AUTH_INFO@@QEAA@PEBU0@PEAJ@Z
    CLIENT_AUTH_INFO(CLIENT_AUTH_INFO const *, long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CompareSPNAndSID@CLIENT_AUTH_INFO@@QEBAJPEBU1@PEAH@Z
    long CompareSPNAndSID(CLIENT_AUTH_INFO const *, int *) const;
    // Category: Method | Source: PDB Internal
    // Symbol: ?CredentialsMatch@CLIENT_AUTH_INFO@@QEBAHPEAVSECURITY_CREDENTIALS@@@Z
    int CredentialsMatch(SECURITY_CREDENTIALS *) const;
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsStdCredsSecurityProvider@CLIENT_AUTH_INFO@@SAHK@Z
    static int IsStdCredsSecurityProvider(unsigned long);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsSupportedAuthInfo@CLIENT_AUTH_INFO@@QEBAJPEBU1@W4tagNamedPipeType@@HPEAH@Z
    long IsSupportedAuthInfo(CLIENT_AUTH_INFO const *, int, int, int *) const;
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsSupportedHttpTransAuthInfo@CLIENT_AUTH_INFO@@QEBAHPEBU1@@Z
    int IsSupportedHttpTransAuthInfo(CLIENT_AUTH_INFO const *) const;
    // Category: Method | Source: PDB Internal
    // Symbol: ?ReferenceCredentials@CLIENT_AUTH_INFO@@QEBAXXZ
    void ReferenceCredentials() const;
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1CLIENT_AUTH_INFO@@QEAA@XZ
    ~CLIENT_AUTH_INFO();
};
