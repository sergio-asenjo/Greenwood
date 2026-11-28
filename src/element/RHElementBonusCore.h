#ifndef RHELEMENTBONUSCORE_H
#define RHELEMENTBONUSCORE_H

#include "RHElementObject.h"
#include "RHElementObjectTypeBits.h"

class SBFile;
class RHBonusInfo;
class RHUnk005a3450;
typedef RHUnk005a3450 RHBonusProjection;

// VTABLE: GAME 0x00678328
class RHElementBonus : public RHElementObject
{
public:
    enum BonusType { BONUS_UNKNOWN = 0 };
    RHElementBonus(int action, bool flag, unsigned short quantity);
    RHElementBonus(BonusType type, bool flag, unsigned short quantity);
    RHElementBonus(RHobjectType type, bool flag, unsigned short quantity);
    virtual char FUN_004b9f40();
    virtual unsigned V68() { return 0; }
    virtual bool IsFocusable(const SBGeoPoint2D &point, RHElementActorPC *actor, RHfocus focus) const;
    virtual bool FUN_004b2420(void *actor) const;
    bool FUN_004a7b00() const;
    virtual void SetQuantity(unsigned short quantity);
    void Initialize(RHobjectType type, unsigned short quantity);
    void RefreshDiscovered();
    void ApplyProjection(RHBonusProjection *projection);
    RHBonusInfo *&Info() { return *(RHBonusInfo **)((char *)this + 0x50); }
    static RHElementBonus *CreateBonusFromMissionStream(SBFile &file);
};

#endif
