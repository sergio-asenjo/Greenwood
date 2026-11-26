#ifndef RHELEMENTSTONE_H
#define RHELEMENTSTONE_H

#include "RHElementProjectile.h"

class RHElementActorHuman;

// VTABLE: GAME 0x0067890c
class RHElementStone : public RHElementProjectile
{
public:
    RHElementStone(void *victim);
    bool FUN_004ba900(bool flag);
    virtual int FUN_004b8da0() const;
    virtual void FUN_004b8230();
    virtual char FUN_004b9f40();
    virtual bool HitHuman(RHElementActorHuman *actor);
    virtual bool HitTarget(void *target);
    void *InteractionTarget() const { return m_12c; }
};

DECOMP_SIZE_ASSERT(RHElementStone, 0x15c)
DECOMP_SIZE_ASSERT(RHElementProjectile, 0x15c)
DECOMP_SIZE_ASSERT(RHScriptNode, 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHScriptNode, prev) == 4)
DECOMP_STATIC_ASSERT(offsetof(RHScriptNode, data) == 8)
DECOMP_STATIC_ASSERT(offsetof(RHElementStone, m_b0) == 0xb0)
DECOMP_STATIC_ASSERT(offsetof(RHElementStone, m_100) == 0x100)
DECOMP_STATIC_ASSERT(offsetof(RHElementStone, impactPosition) == 0x118)
DECOMP_STATIC_ASSERT(offsetof(RHElementStone, m_12c) == 0x12c)
DECOMP_STATIC_ASSERT(offsetof(RHElementStone, m_138) == 0x138)

#endif
