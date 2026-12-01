#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 4 member(s).
class LRPC_C_IN_OUT_PIPE {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?KillPipe@LRPC_C_IN_OUT_PIPE@@QEAAXJPEAUtagExtendedErrorInfo@@HPEAVLRPC_C_KILL_PIPE_OUTPUT@@@Z
    void KillPipe(long, tagExtendedErrorInfo *, int, LRPC_C_KILL_PIPE_OUTPUT *);
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0LRPC_C_IN_OUT_PIPE@@QEAA@PEAJ@Z
    LRPC_C_IN_OUT_PIPE(long *);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1LRPC_C_IN_OUT_PIPE@@QEAA@XZ
    ~LRPC_C_IN_OUT_PIPE();
};
