#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 18 member(s).
class NDR_PIPE_HELPER64 {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?BufferSizeChunkCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z
    virtual void BufferSizeChunkCounter(_NDR_PIPE_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?BufferSizeChunkTailCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z
    virtual void BufferSizeChunkTailCounter(_NDR_PIPE_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?BufferSizeType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z
    virtual void BufferSizeType(_NDR_PIPE_MESSAGE *, unsigned char *, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?ConvertType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z
    virtual void ConvertType(_NDR_PIPE_MESSAGE *, unsigned long);
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetParamArgument@NDR_PIPE_HELPER64@@UEAAPEADXZ
    virtual char * GetParamArgument();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetParamPipeFlags@NDR_PIPE_HELPER64@@UEAAGXZ
    virtual unsigned short GetParamPipeFlags();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetParamTypeFormat@NDR_PIPE_HELPER64@@UEAAPEBEXZ
    virtual unsigned char const * GetParamTypeFormat();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetPipeDesc@NDR_PIPE_HELPER64@@UEAAPEAU_NDR_PIPE_DESC@@XZ
    virtual _NDR_PIPE_DESC * GetPipeDesc();
    // Category: Method | Source: PDB Internal
    // Symbol: ?GotoNextParam@NDR_PIPE_HELPER64@@UEAA_NXZ
    virtual bool GotoNextParam();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?HasChunkTailCounter@NDR_PIPE_HELPER64@@UEAA_NXZ
    virtual bool HasChunkTailCounter();
    // Category: Method | Source: PDB Internal
    // Symbol: ?InitParamEnum@NDR_PIPE_HELPER64@@UEAA_NXZ
    virtual bool InitParamEnum();
    // Category: Method | Source: PDB Internal
    // Symbol: ?InitPipeStateWithType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@@Z
    virtual void InitPipeStateWithType(_NDR_PIPE_MESSAGE *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?MarshallChunkCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z
    virtual void MarshallChunkCounter(_NDR_PIPE_MESSAGE *, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?MarshallChunkTailCounter@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@K@Z
    virtual void MarshallChunkTailCounter(_NDR_PIPE_MESSAGE *, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?MarshallType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z
    virtual void MarshallType(_NDR_PIPE_MESSAGE *, unsigned char *, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?UnmarshallChunkCounter@NDR_PIPE_HELPER64@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@PEAK@Z
    virtual bool UnmarshallChunkCounter(_NDR_PIPE_MESSAGE *, unsigned long *);
    // Category: Method | Source: PDB Internal
    // Symbol: ?UnmarshallType@NDR_PIPE_HELPER64@@UEAAXPEAU_NDR_PIPE_MESSAGE@@PEAEK@Z
    virtual void UnmarshallType(_NDR_PIPE_MESSAGE *, unsigned char *, unsigned long);
    // Category: Method | Source: PDB Internal
    // Symbol: ?VerifyChunkTailCounter@NDR_PIPE_HELPER64@@UEAA_NPEAU_NDR_PIPE_MESSAGE@@K@Z
    virtual bool VerifyChunkTailCounter(_NDR_PIPE_MESSAGE *, unsigned long);
};
