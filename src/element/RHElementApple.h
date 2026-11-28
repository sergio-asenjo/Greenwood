#ifndef RHELEMENTAPPLE_H
#define RHELEMENTAPPLE_H

#include "RHElementProjectile.h"

// VTABLE: GAME 0x006781f8
class RHElementApple : public RHElementProjectile
{
public:
    RHElementApple(RHElementActorHuman *actor);
    virtual bool IsFocusable(const SBGeoPoint2D &, RHElementActorPC *, RHfocus) const { return false; }
    virtual int FUN_004b8da0() const;
    virtual void FUN_004b8230();
    virtual bool HitTarget(void *target);
    void *InteractionTarget() const { return m_12c; }
    bool HitHuman(RHElementActorHuman *actor);
    virtual char FUN_004b9f40();
};

#endif
