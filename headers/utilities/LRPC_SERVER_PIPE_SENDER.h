#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 6 member(s).
class LRPC_SERVER_PIPE_SENDER {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?KillPipe@LRPC_SERVER_PIPE_SENDER@@UEAAXJHPEAHPEAPEAVLRPC_SEND_PIPE_BUFFER_DESCRIPTOR@@PEAU_LIST_ENTRY@@@Z
    virtual void KillPipe(long, int, int *, LRPC_SEND_PIPE_BUFFER_DESCRIPTOR * *, _LIST_ENTRY *);
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AllocateSentPipeChunkInfo@LRPC_SERVER_PIPE_SENDER@@EEAAPEAVLRPC_SENT_PIPE_BUFFER_INFO@@_KKPEAX@Z
    virtual LRPC_SENT_PIPE_BUFFER_INFO * AllocateSentPipeChunkInfo(uint64_t, unsigned long, void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CanSendThisBuffer@LRPC_SERVER_PIPE_SENDER@@EEAAHK@Z
    virtual int CanSendThisBuffer(unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandlePipeAckBuffer@LRPC_SERVER_PIPE_SENDER@@EEAAJPEAU_LRPC_PIPE_ACK@@@Z
    virtual long HandlePipeAckBuffer(_LRPC_PIPE_ACK *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsClientSender@LRPC_SERVER_PIPE_SENDER@@EEAAHXZ
    virtual int IsClientSender();
    // Category: Method | Source: PDB Internal
    // Symbol: ?PreinitRequestAlpcHeaders@LRPC_SERVER_PIPE_SENDER@@EEAAXPEAU_LRPC_REQUEST_MESSAGE@@@Z
    virtual void PreinitRequestAlpcHeaders(_LRPC_REQUEST_MESSAGE *);
};
