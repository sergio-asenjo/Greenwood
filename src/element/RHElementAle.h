#ifndef RHELEMENTALE_H
#define RHELEMENTALE_H

#include "RHElementObject.h"

// VTABLE: GAME 0x00678184
class RHElementAle : public RHElementObject
{
public:
    RHElementAle();
    bool Create();
    virtual void *Refresh(unsigned long surface, float scale, const SBGeoBoundingBox2D &box, unsigned long flags);
    virtual char FUN_004b9f40();
    // FUNCTION: GAME 0x004a6050
    virtual unsigned V68() { return 5; }
};

#endif
