#ifndef RHACTORINTERACTIONDISTANCE_H
#define RHACTORINTERACTIONDISTANCE_H

#include "RHSpriteCore.h"

static inline float RHActorInteractionDistance(RHSprite *sprite, int animation)
{
    SBGeoVector2D offset(sprite->m_18);
    short heading = sprite->m_d4;
    RHUnk005b5e00 *frames = reinterpret_cast<RHUnk005b5e00 *>(sprite);
    RHSpriteFrameTable *table = static_cast<RHSpriteFrameTable *>(frames->Unk());
    unsigned short *entries = table->m_04;
    SBGeoPoint2D *point = frames->Unk005bdd30(entries[animation] + heading);
    return point->Unk005fc190(offset).Unk005fc110(sprite->m_20).Unk005fc6a0(1.0f);
}

#endif
