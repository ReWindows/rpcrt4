#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 26 member(s).
class SECURITY_CONTEXT {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AcceptFirstTime@SECURITY_CONTEXT@@QEAAJPEAVSECURITY_CREDENTIALS@@PEAU_SecBufferDesc@@1KKK@Z
    long AcceptFirstTime(SECURITY_CREDENTIALS *, _SecBufferDesc *, _SecBufferDesc *, unsigned long, unsigned long, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?AcceptThirdLeg@SECURITY_CONTEXT@@QEAAJKPEAU_SecBufferDesc@@0@Z
    long AcceptThirdLeg(unsigned long, _SecBufferDesc *, _SecBufferDesc *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CheckForFailedThirdLeg@SECURITY_CONTEXT@@QEAAJXZ
    long CheckForFailedThirdLeg();
    // Category: Method | Source: PDB Internal
    // Symbol: ?CompleteSecurityToken@SECURITY_CONTEXT@@QEAAJPEAU_SecBufferDesc@@@Z
    long CompleteSecurityToken(_SecBufferDesc *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DeletePac@SECURITY_CONTEXT@@QEAAXPEAX@Z
    void DeletePac(void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?DeleteSecurityContext@SECURITY_CONTEXT@@QEAAXXZ
    void DeleteSecurityContext();
    // Category: Method | Source: PDB Internal
    // Symbol: ?EnsureIntegrityAuthenticationLevelIfLoopbackConnection@SECURITY_CONTEXT@@QEAAJXZ
    long EnsureIntegrityAuthenticationLevelIfLoopbackConnection();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetAccessToken@SECURITY_CONTEXT@@QEAAJPEAPEAXPEAH@Z
    long GetAccessToken(void * *, int *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetAdditionalSpaceForSecurityBestEffort@SECURITY_CONTEXT@@QEAAIXZ
    unsigned int GetAdditionalSpaceForSecurityBestEffort();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetDceInfo@SECURITY_CONTEXT@@QEAAJPEAPEAXPEAK@Z
    long GetDceInfo(void * *, unsigned long *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetWireIdForSnego@SECURITY_CONTEXT@@QEAAJPEAK@Z
    long GetWireIdForSnego(unsigned long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ImpersonateClient@SECURITY_CONTEXT@@QEAAJXZ
    long ImpersonateClient();
    // Category: Method | Source: PDB Internal
    // Symbol: ?InitializeFirstTime@SECURITY_CONTEXT@@QEAAJPEAVSECURITY_CREDENTIALS@@PEAGKPEAU_SecBufferDesc@@H@Z
    long InitializeFirstTime(SECURITY_CREDENTIALS *, unsigned short *, unsigned long, _SecBufferDesc *, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InitializeThirdLeg@SECURITY_CONTEXT@@QEAAJPEAVSECURITY_CREDENTIALS@@KPEAU_SecBufferDesc@@1@Z
    long InitializeThirdLeg(SECURITY_CREDENTIALS *, unsigned long, _SecBufferDesc *, _SecBufferDesc *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InqMarshalledTargetInfo@SECURITY_CONTEXT@@QEAAJPEAKPEAPEAE@Z
    long InqMarshalledTargetInfo(unsigned long *, unsigned char * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InqSecurityContextKeyInfo@SECURITY_CONTEXT@@QEAAJPEAX@Z
    long InqSecurityContextKeyInfo(void *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsServerNullSession@SECURITY_CONTEXT@@QEAAHXZ
    int IsServerNullSession();
    // Category: Method | Source: PDB Internal
    // Symbol: ?PacketMissedNotification@SECURITY_CONTEXT@@QEAAXXZ
    void PacketMissedNotification();
    // Category: Method | Source: PDB Internal
    // Symbol: ?RevertToSelf@SECURITY_CONTEXT@@QEAAXXZ
    void RevertToSelf();
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0SECURITY_CONTEXT@@QEAA@PEAUCLIENT_AUTH_INFO@@IHPEAJ@Z
    SECURITY_CONTEXT(CLIENT_AUTH_INFO *, unsigned int, int, long *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetMaximumLengths@SECURITY_CONTEXT@@QEAAJXZ
    long SetMaximumLengths();
    // Category: Method | Source: PDB Internal
    // Symbol: ?SignOrSeal@SECURITY_CONTEXT@@QEAAJKIPEAU_SecBufferDesc@@@Z
    long SignOrSeal(unsigned long, unsigned int, _SecBufferDesc *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?UpdateAdditionalSpaceForSecurity@SECURITY_CONTEXT@@QEAAXH@Z
    void UpdateAdditionalSpaceForSecurity(int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?VerifyOrUnseal@SECURITY_CONTEXT@@QEAAJKIPEAU_SecBufferDesc@@HHPEAX@Z
    long VerifyOrUnseal(unsigned long, unsigned int, _SecBufferDesc *, int, int, void *);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1SECURITY_CONTEXT@@QEAA@XZ
    ~SECURITY_CONTEXT();
protected:
    // Category: Method | Source: PDB Internal
    // Symbol: ?VerifyCertificate@SECURITY_CONTEXT@@IEAAJXZ
    long VerifyCertificate();
};
