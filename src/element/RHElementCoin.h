#ifndef RHELEMENTCOIN_H
#define RHELEMENTCOIN_H

#include "RHElementProjectile.h"

class RHElementPurse;

// VTABLE: GAME 0x00678410
class RHElementCoin : public RHElementProjectile
{
public:
    RHElementCoin(RHElementActorHuman *victim);
    bool Create(bool flag);
    virtual bool FUN_004b26a0(const SBGeoPoint2D *first, unsigned short second, RHElementActorPC *third);
    virtual char FUN_004b9f40();
    virtual unsigned V68();
    virtual void FUN_004b8230();
    bool Serialize(SBFile &file);
    virtual void GetRepulsiveObjects(RHRepulsivePointList &points, RHRepulsiveLineList &lines, RHElementActor *actor);
    RHElementPurse *m_sourcePurse;
};

#endif
