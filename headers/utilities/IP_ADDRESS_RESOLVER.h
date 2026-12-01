#pragma once
#include "../windissect_forwards.h"

// Reconstructed from rpcrt4.dll by Windissect. 3 member(s).
class IP_ADDRESS_RESOLVER {
public:
    // Category: Ctor | Source: PDB Internal
    // Symbol: ??0IP_ADDRESS_RESOLVER@@QEAA@PEAGW4tagClientOrServer@@W4tagIPVersionToUse@@@Z
    IP_ADDRESS_RESOLVER(unsigned short *, int, int);
    // Category: Method | Source: PDB Internal
    // Symbol: ?NextAddress@IP_ADDRESS_RESOLVER@@QEAAJPEAUsockaddr_storage@@@Z
    long NextAddress(sockaddr_storage *);
    // Category: Dtor | Source: PDB Internal
    // Symbol: ??1IP_ADDRESS_RESOLVER@@QEAA@XZ
    ~IP_ADDRESS_RESOLVER();
};
