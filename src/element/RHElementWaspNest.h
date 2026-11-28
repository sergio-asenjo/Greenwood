#ifndef RHELEMENTWASPNEST_H
#define RHELEMENTWASPNEST_H

#include "RHElementProjectile.h"

// VTABLE: GAME 0x00678aa0
class RHElementWaspNest : public RHElementProjectile
{
public:
    RHElementWaspNest();
    virtual bool Serialize(SBFile &file);

    void Emit(SBFile &file);
    void WaspKilled();
    virtual bool IsFocusable(const SBGeoPoint2D &, RHElementActorPC *, RHfocus) const { return false; }
    virtual void FUN_004b8230();
    virtual char FUN_004b9f40();

private:
    unsigned int m_unk15c; // [0x15c]
};

#endif
