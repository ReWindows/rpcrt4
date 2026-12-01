#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 7 member(s).
class RPC_THREAD_POOL {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?CreateAlpc@RPC_THREAD_POOL@@SAJPEAXP6AXPEAU_TP_CALLBACK_INSTANCE@@0PEAU_TP_ALPC@@0@Z0PEAPEAVRPC_THREAD_POOL_ALPC@@@Z
    static long CreateAlpc(void *, void ( *)(_TP_CALLBACK_INSTANCE *, void *, _TP_ALPC *, void *), void *, RPC_THREAD_POOL_ALPC * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CreateIoEx@RPC_THREAD_POOL@@SAJPEAXP6AXPEAU_TP_CALLBACK_INSTANCE@@00K_KPEAU_TP_IO@@@Z0HPEAPEAVRPC_THREAD_POOL_IO@@@Z
    static long CreateIoEx(void *, void ( *)(_TP_CALLBACK_INSTANCE *, void *, void *, unsigned long, uint64_t, _TP_IO *), void *, int, RPC_THREAD_POOL_IO * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CreateTimer@RPC_THREAD_POOL@@SAJP6AXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_TIMER@@@Z1PEAPEAVRPC_THREAD_POOL_TIMER@@@Z
    static long CreateTimer(void ( *)(_TP_CALLBACK_INSTANCE *, void *, _TP_TIMER *), void *, RPC_THREAD_POOL_TIMER * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CreateWork@RPC_THREAD_POOL@@SAJP6AXPEAU_TP_CALLBACK_INSTANCE@@PEAXPEAU_TP_WORK@@@Z1PEAPEAVRPC_THREAD_POOL_WORK@@@Z
    static long CreateWork(void ( *)(_TP_CALLBACK_INSTANCE *, void *, _TP_WORK *), void *, RPC_THREAD_POOL_WORK * *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?SetStackSize@RPC_THREAD_POOL@@SAJ_K0@Z
    static long SetStackSize(uint64_t, uint64_t);
    // Category: Method | Source: PDB Internal
    // Symbol: ?TrySubmitWork@RPC_THREAD_POOL@@SAJP6AXPEAU_TP_CALLBACK_INSTANCE@@PEAX@Z1@Z
    static long TrySubmitWork(void ( *)(_TP_CALLBACK_INSTANCE *, void *), void *);
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?InitializeCallbackEnvironmentIfNecessary@RPC_THREAD_POOL@@CAJXZ
    static long InitializeCallbackEnvironmentIfNecessary();
};
