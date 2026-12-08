#ifndef RHSECTORDOORCORE_H
#define RHSECTORDOORCORE_H

#include "RHSectorCore.h"

class RHUnk0051aa00;

// VTABLE: GAME 0x00679c6c
class RHSectorDoor : public RHSector
{
public:
    RHSectorDoor();
    virtual ~RHSectorDoor();
    virtual bool Serialize(SBFile &file);
    RHUnk0051aa00 *m_gate;
};

#endif
