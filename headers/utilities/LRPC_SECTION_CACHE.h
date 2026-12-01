#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 3 member(s).
class LRPC_SECTION_CACHE {
public:
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetSectionAndView@LRPC_SECTION_CACHE@@QEAAH_KP6AHPEAVLRPC_CACHED_SECTION@@PEAXPEAPEAX@Z2U_CLIENT_ID@@33PEA_K@Z
    int GetSectionAndView(uint64_t, int ( *)(LRPC_CACHED_SECTION *, void *, void * *), void *, _CLIENT_ID, void * *, void * *, uint64_t *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?InsertSection@LRPC_SECTION_CACHE@@QEAAHPEAX_KU_CLIENT_ID@@@Z
    int InsertSection(void *, uint64_t, _CLIENT_ID);
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?PrepareSectionForUse@LRPC_SECTION_CACHE@@AEAAHPEAVLRPC_CACHED_SECTION@@PEAVSectionReadyForUseInfo@@PEAPEAX@Z
    int PrepareSectionForUse(LRPC_CACHED_SECTION *, SectionReadyForUseInfo *, void * *);
};
