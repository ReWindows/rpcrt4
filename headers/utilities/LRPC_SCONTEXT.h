#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 3 member(s).
class LRPC_SCONTEXT {
public:
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetUserNameW@LRPC_SCONTEXT@@QEAAJPEAKPEAPEAG@Z
    long GetUserNameW(unsigned long *, unsigned short * *);
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?LookupUser@LRPC_SCONTEXT@@CAJPEAU_SID@@PEAPEAG@Z
    static long LookupUser(_SID *, unsigned short * *);
};
