#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 4 member(s).
class LRPC_SCONTEXT {
public:
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetUserNameW@LRPC_SCONTEXT@@QEAAJPEAKPEAPEAG@Z
    long GetUserNameW(unsigned long *, unsigned short * *);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1LRPC_SCONTEXT@@QEAA@XZ
    ~LRPC_SCONTEXT();
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?LookupUser@LRPC_SCONTEXT@@CAJPEAU_SID@@PEAPEAG@Z
    static long LookupUser(_SID *, unsigned short * *);
};
