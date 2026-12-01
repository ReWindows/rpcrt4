#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 2 member(s).
class LRPC_S_IN_OUT_PIPE {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?KillPipe@LRPC_S_IN_OUT_PIPE@@QEAAXJPEAUtagExtendedErrorInfo@@HPEAVLRPC_S_KILL_PIPE_OUTPUT@@@Z
    void KillPipe(long, tagExtendedErrorInfo *, int, LRPC_S_KILL_PIPE_OUTPUT *);
};
