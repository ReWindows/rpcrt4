#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 2 member(s).
class LRPC_S_OUT_PIPE {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?KillPipe@LRPC_S_OUT_PIPE@@QEAAXJHPEAVLRPC_S_KILL_PIPE_OUTPUT@@@Z
    void KillPipe(long, int, LRPC_S_KILL_PIPE_OUTPUT *);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1LRPC_S_OUT_PIPE@@QEAA@XZ
    ~LRPC_S_OUT_PIPE();
};
