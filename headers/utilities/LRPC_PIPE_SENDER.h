#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 9 member(s).
class LRPC_PIPE_SENDER {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?KillPipe@LRPC_PIPE_SENDER@@UEAAXJHPEAHPEAPEAVLRPC_SEND_PIPE_BUFFER_DESCRIPTOR@@PEAU_LIST_ENTRY@@@Z
    virtual void KillPipe(long, int, int *, LRPC_SEND_PIPE_BUFFER_DESCRIPTOR * *, _LIST_ENTRY *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?PipeAckReceived@LRPC_PIPE_SENDER@@QEAAJPEAU_LRPC_PIPE_ACK@@PEAVLRPC_PIPE_CHUNK_SEND_CONTEXT@@PEAPEAVLRPC_SEND_PIPE_BUFFER_DESCRIPTOR@@PEAPEAVLRPC_SENT_PIPE_BUFFER_INFO@@PEA_KPEAH@Z
    long PipeAckReceived(_LRPC_PIPE_ACK *, LRPC_PIPE_CHUNK_SEND_CONTEXT *, LRPC_SEND_PIPE_BUFFER_DESCRIPTOR * *, LRPC_SENT_PIPE_BUFFER_INFO * *, uint64_t *, int *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?RequestBufferSend@LRPC_PIPE_SENDER@@QEAAJPEAU_LRPC_REQUEST_MESSAGE@@PEAX1KKH1PEA_KPEAPEAVLRPC_SENT_PIPE_BUFFER_INFO@@@Z
    long RequestBufferSend(_LRPC_REQUEST_MESSAGE *, void *, void *, unsigned long, unsigned long, int, void *, uint64_t *, LRPC_SENT_PIPE_BUFFER_INFO * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ResetSenderState@LRPC_PIPE_SENDER@@QEAAXXZ
    void ResetSenderState();
protected:
    // Category: Method | Source: PDB Internal
    // Symbol: ?CanSendThisBuffer@LRPC_PIPE_SENDER@@MEAAHK@Z
    virtual int CanSendThisBuffer(unsigned long);
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AllocateSentPipeChunkInfo@LRPC_PIPE_SENDER@@EEAAPEAVLRPC_SENT_PIPE_BUFFER_INFO@@_KKPEAX@Z
    virtual LRPC_SENT_PIPE_BUFFER_INFO * AllocateSentPipeChunkInfo(uint64_t, unsigned long, void *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?HandlePipeAckBuffer@LRPC_PIPE_SENDER@@EEAAJPEAU_LRPC_PIPE_ACK@@@Z
    virtual long HandlePipeAckBuffer(_LRPC_PIPE_ACK *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?IsClientSender@LRPC_PIPE_SENDER@@EEAAHXZ
    virtual int IsClientSender();
    // Category: Method | Source: PDB Internal
    // Symbol: ?PreinitRequestAlpcHeaders@LRPC_PIPE_SENDER@@EEAAXPEAU_LRPC_REQUEST_MESSAGE@@@Z
    virtual void PreinitRequestAlpcHeaders(_LRPC_REQUEST_MESSAGE *);
};
