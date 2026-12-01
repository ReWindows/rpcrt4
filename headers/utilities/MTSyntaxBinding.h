#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 1 member(s).
class MTSyntaxBinding {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?FindOrCreateBinding@MTSyntaxBinding@@SAJPEAU_RPC_CLIENT_INTERFACE@@PEAVSIMPLE_DICT@@P6APEAV1@PEAU_RPC_SYNTAX_IDENTIFIER@@PEAVTRANSFER_SYNTAX_STUB_INFO@@H@ZP6AHPEAV1@PEAX@Z6PEAHQEAPEAV1@QEAH@Z
    static long FindOrCreateBinding(_RPC_CLIENT_INTERFACE *, SIMPLE_DICT *, MTSyntaxBinding * ( *)(_RPC_SYNTAX_IDENTIFIER *, TRANSFER_SYNTAX_STUB_INFO *, int), int ( *)(MTSyntaxBinding *, void *), void *, int *, MTSyntaxBinding * * const, int * const);
};
