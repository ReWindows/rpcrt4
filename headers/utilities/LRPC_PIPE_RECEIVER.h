#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 5 member(s).
class LRPC_PIPE_RECEIVER {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?KillPipe@LRPC_PIPE_RECEIVER@@UEAAXJHPEAHPEAU_LIST_ENTRY@@@Z
    virtual void KillPipe(long, int, int *, _LIST_ENTRY *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?PullData@LRPC_PIPE_RECEIVER@@QEAAJKPEAKPEAPEAX0PEAHPEAU_LIST_ENTRY@@@Z
    long PullData(unsigned long, unsigned long *, void * *, unsigned long *, int *, _LIST_ENTRY *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RequestBufferReceived@LRPC_PIPE_RECEIVER@@QEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAXKPEAU_PORT_MESSAGE@@PEAH3@Z
    long RequestBufferReceived(_LRPC_REQUEST_MESSAGE *, void *, unsigned long, _PORT_MESSAGE *, int *, int *);
private:
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsClientReceiver@LRPC_PIPE_RECEIVER@@EEAAHXZ
    virtual int IsClientReceiver();
    // Category: Method | Source: PDB Internal
    // Symbol: ?UpdateSequentialSegment@LRPC_PIPE_RECEIVER@@AEAAXPEAVLRPC_RECV_PIPE_BUFFER_DESCRIPTOR@@@Z
    void UpdateSequentialSegment(LRPC_RECV_PIPE_BUFFER_DESCRIPTOR *);
};
