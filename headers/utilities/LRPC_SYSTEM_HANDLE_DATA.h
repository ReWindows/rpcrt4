#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 5 member(s).
class LRPC_SYSTEM_HANDLE_DATA {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AddSystemHandle@LRPC_SYSTEM_HANDLE_DATA@@QEAAJPEAXEKPEAK@Z
    long AddSystemHandle(void *, unsigned char, unsigned long, unsigned long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?CleanupSystemHandles@LRPC_SYSTEM_HANDLE_DATA@@QEAAHK@Z
    int CleanupSystemHandles(unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?FromAlpcHandleAttribute@LRPC_SYSTEM_HANDLE_DATA@@QEAAJPEAXPEAU_PORT_MESSAGE@@PEAVRPCP_ALPC_HANDLE_ATTR@@@Z
    long FromAlpcHandleAttribute(void *, _PORT_MESSAGE *, RPCP_ALPC_HANDLE_ATTR *);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetSystemHandle@LRPC_SYSTEM_HANDLE_DATA@@QEAAJKEKPEAPEAX@Z
    long GetSystemHandle(unsigned long, unsigned char, unsigned long, void * *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ToAlpcHandleAttribute@LRPC_SYSTEM_HANDLE_DATA@@QEAAXPEAVRPCP_ALPC_HANDLE_ATTR@@@Z
    void ToAlpcHandleAttribute(RPCP_ALPC_HANDLE_ATTR *);
};
