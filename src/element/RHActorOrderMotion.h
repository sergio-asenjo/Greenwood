#ifndef RHACTORORDERMOTION_H
#define RHACTORORDERMOTION_H

#include "RHElementActor.h"
#include "RHSequenceMovementConstruction.h"
#include "RHSpriteCore.h"

inline RHSequenceElementMovement *RHActorMovement(RHElementActor *actor)
{
    return reinterpret_cast<RHSequenceElementMovement *>(actor->m_130);
}

__forceinline int RHActorOrderMotion(RHElementActor *actor, RHOrder *order, int animation, int method)
{
    RHSequenceElementMovement *movement = RHActorMovement(actor);
    if (movement->m_88 & 4)
        return actor->PerformSeek(order, movement->FollowingOrder(), animation, method);
    actor->m_50->Turn();
    RHOrder *following = RHActorMovement(actor)->FollowingOrder();
    float speed = method == 5 ? 1.0f : RHActorMovement(actor)->GetSpeedFactor();
    return actor->m_50->PerformMotion(order, following, animation, method, speed, 0, false);
}

#endif
