#include "SBNullstr.h"
#include "RHPositionInterface.h"
#include "RHEngine.h"
#include "RHElementActorHumanCore.h"
#include "RHElementObject.h"
#include "RHFastFindUniqueList.h"
#include "RHRepulsivePointList.h"
#include "RHSpatialLines.h"
#include "RHSpriteCore.h"

DECOMP_SIZE_ASSERT(SBList<RHElement *>, 0x24)
DECOMP_SIZE_ASSERT(RHFastFindUniqueList, 0x24)
DECOMP_SIZE_ASSERT(RHRepulsivePointList, 0x24)
DECOMP_SIZE_ASSERT(RHRepulsiveLineList, 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_elements) == 0x48d8)

template<class T> static inline RHFastFindUniqueList &RHGridCollisionList(SBList<T> &list)
{
    return reinterpret_cast<RHFastFindUniqueList &>(list);
}

static inline bool RHActorAhead(const RHPositionInterface &position, RHElementActor *actor,
                                RHElementActor *other, const SBGeoBoundingBox2D &bounds)
{
    RHSprite *sprite = other->m_50;
    if (other->m_110 || other == actor->m_50->m_120 || !sprite->m_20.FUN_005fc0e0(position.m_20))
        return false;
    if ((other->RHElement::m_04 & 7) == 4 && sprite->m_88 == 7)
        return false;
    if ((actor->RHElement::m_04 & 7) == 4 && static_cast<RHElementActorHuman *>(actor)->m_260.count)
    {
        if (sprite->m_88 == 3 || sprite->m_88 == 12 || sprite->m_88 == 17)
            return false;
    }
    return bounds.FUN_00608400(sprite->m_20) &&
           position.m_6c.FUN_005fc660(sprite->m_20.Unk005fc110(position.m_20)) >= 5.0f;
}

static inline bool RHFinishDirectStep(RHPositionInterface &position, const SBGeoPoint2D &next,
                                      SBList<RHElement *> &mobiles, bool hasMobiles, bool &blockedByMobile)
{
    if (position.m_fe)
    {
        if (hasMobiles && position.IsBlockedByMobile(position.m_20, next, &mobiles))
        {
            blockedByMobile = true;
            return true;
        }
        position.m_fe = 0;
        position.SetPoint(next);
        position.m_8 = 0;
        static_cast<RHMobilePosition &>(position).FUN_0055fc20(true);
    }
    else
        position.SetPoint(next);
    return false;
}

// TEMPLATE: GAME 0x004e6c10 FOLDED
// ?clear@?$list@PAVRHElementActor@@V?$allocator@PAVRHElementActor@@@std@@@std@@QAEXXZ

// TEMPLATE: GAME 0x004e6c10 FOLDED
// ?clear@?$list@PAVRHUnk00520ae0@@V?$allocator@PAVRHUnk00520ae0@@@std@@@std@@QAEXXZ

// TEMPLATE: GAME 0x004e6c10 FOLDED
// ?clear@?$list@PAVRHMobileUnk0051fd10@@V?$allocator@PAVRHMobileUnk0051fd10@@@std@@@std@@QAEXXZ

// STUB: GAME 0x00561040
bool RHPositionInterface::UpdatePositionAntiCollision(RHElementActor *actor, float distance, bool &blockedByMobile, bool reverse)
{
    SBList<RHElementActor *> nearbyActors;
    SBList<RHElement *> mobiles;
    SBGeoPoint2D next;
    SBGeoBoundingBox2D search;
    SBList<RHUnk00520ae0 *> points;
    SBList<RHMobileUnk0051fd10 *> lines;
    SBList<RHUnk00520ae0 *> staticPoints;
    SBList<RHMobileUnk0051fd10 *> staticLines;
    SBList<float> pointDistances;
    SBList<float> lineDistances;
    float radius = m_118 + 60.0f;
    SBGeoVector2D extent(radius, radius);
    RHFastFindGrid *grid = g_unk0x6c0a9c;
    bool deviated = false;
    blockedByMobile = false;
    next = m_20.Unk005fc190(distance * m_6c);
    search.FUN_00609050(next.FUN_005fc200(extent), next.Unk005fc190(extent));

    unsigned short count = g_pEngine->m_elements.size();
    for (unsigned short i = 0; i < count; ++i)
    {
        RHElement *other = g_pEngine->m_elements[i];
        if (other == actor || !other->m_12 || other == actor->m_50->m_120 ||
            other->m_50->Layer() != Layer() || other->m_50->m_dc != m_dc)
            continue;
        if ((other->m_04 & 3) == 0)
        {
            RHElementActor *otherActor = static_cast<RHElementActor *>(other);
            if (!RHActorAhead(*this, actor, otherActor, search))
                continue;
            nearbyActors.InsertLast(otherActor);
        }
        else if ((other->m_04 & 3) != 3 || !static_cast<RHElementObject *>(other)->V68() ||
                 !search.FUN_00608400(other->m_50->m_20))
            continue;
        other->GetRepulsiveObjects(reinterpret_cast<RHRepulsivePointList &>(points),
                                   reinterpret_cast<RHRepulsiveLineList &>(lines), actor);
    }
    bool hasMobiles = grid->FUN_004ecc60(RHGridCollisionList(mobiles), RHGridCollisionList(points),
                                         RHGridCollisionList(lines), Layer(), search);
    grid->FUN_004ecb50(RHGridCollisionList(points), Layer(), search, m_0);
    if (points.empty() && lines.empty())
    {
        if (!m_fe || grid->IsReachableThick(next, m_44, Layer(), FUN_004a4a10()))
            return RHFinishDirectStep(*this, next, mobiles, hasMobiles, blockedByMobile);
    }
    else
    {
        grid->FUN_004ed070(RHGridCollisionList(staticLines), Layer(), search, 0x80);
        grid->FUN_004ec560(RHGridCollisionList(staticPoints), Layer(), search, 2);
    }
    unsigned short pointCount = staticPoints.size();
    for (unsigned short p = 0; p < pointCount; ++p)
    {
        reinterpret_cast<RHSectorActorList &>(staticPoints).Unk005c8e40(p);
        RHUnk00520ae0 *point = *staticPoints.m_current;
        float separation = m_20.Unk005fc110(SBGeoPoint2D(*point)).Unk005fc6a0(1.0f);
        if (separation <= point->m_24 + point->m_30)
            points.InsertLast(point);
    }
    unsigned short lineCount = staticLines.size();
    for (unsigned short l = 0; l < lineCount; ++l)
    {
        reinterpret_cast<RHSectorActorList &>(staticLines).Unk005c8e40(l);
        RHMobileUnk0051fd10 *line = *staticLines.m_current;
        float separation = m_20.Unk005fc110(line->First()).FUN_005fc660(line->m_34);
        if (separation <= line->m_24 + line->m_28)
            lines.InsertLast(line);
    }

    SBGeoVector2D deviation;
    SBGeoVector2D step = next.Unk005fc110(m_20);
    if (step.m_x == 0.0f && step.m_y == 0.0f)
        return true;
    pointDistances.resize(points.size(), 0.0f);
    lineDistances.resize(lines.size(), 0.0f);
    SortRepulsiveObjects(next, points, pointDistances, lines, lineDistances);
    while ((unsigned short)points.size() || (unsigned short)lines.size())
    {
        float separation;
        bool changed;
        bool usePoint = (unsigned short)points.size() &&
                        (!(unsigned short)lines.size() || pointDistances.front() <= lineDistances.front());
        if (usePoint)
        {
            RHUnk00520ae0 *point = points.front();
            changed = point->FUN_00520ce0(next, separation) &&
                      point->ComputeDeviation(deviation, step, m_20, next, distance, separation, m_118);
        }
        else
        {
            RHMobileUnk0051fd10 *line = lines.front();
            changed = line->FUN_0051fea0(next, separation) &&
                      line->ComputeDeviation(deviation, step, m_20, next, distance, separation, m_118);
        }
        if (changed)
        {
            step = deviation;
            next = m_20.Unk005fc190(step);
            search.FUN_00609050(next.FUN_005fc200(extent), next.Unk005fc190(extent));
            deviated = true;
        }
        if (usePoint)
        {
            pointDistances.pop_front();
            pointDistances.m_dirty = true;
            points.pop_front();
            points.m_dirty = true;
        }
        else
        {
            lineDistances.pop_front();
            lineDistances.m_dirty = true;
            lines.pop_front();
            lines.m_dirty = true;
        }
        SortRepulsiveObjects(next, points, pointDistances, lines, lineDistances);
    }
    if (!deviated && (!m_fe || grid->IsReachableThick(next, m_44, Layer(), FUN_004a4a10())))
        return RHFinishDirectStep(*this, next, mobiles, hasMobiles, blockedByMobile);

    SBGeoBoundingBox2D box = Box();
    SBGeoVector2D clearance = FUN_004a4a10();
    if (grid->Unk004f9170(m_20, next, Layer(), &box) && grid->IsReachableThick(next, m_44, Layer(), clearance))
    {
        if (hasMobiles && IsBlockedByMobile(m_20, next, &mobiles))
        {
            blockedByMobile = true;
            return true;
        }
        if (static_cast<RHSpritePositionCalls *>(this)->FUN_00563ed0(next))
        {
            SBGeoVector2D direction = next.Unk005fc110(m_20);
            if (direction.m_x != 0.0f || direction.m_y != 0.0f)
            {
                unsigned short heading = direction.FUN_005fcc50(1.0f);
                SetHeading(reverse ? heading - 8 : heading);
                SetPoint(next);
                m_8 = 0;
                static_cast<RHMobilePosition *>(this)->FUN_0055fc20(false);
            }
        }
    }
    else
    {
        ++m_100;
        if (m_118 > 1.0f)
            m_118 -= 0.2f;
    }
    if (m_100)
    {
        if (hasMobiles && IsBlockedByMobile(m_20, next, &mobiles))
        {
            blockedByMobile = true;
            return true;
        }
        step = m_44.Unk005fc110(m_20);
        step.FUN_005fc7c0(1.0f);
        step.FUN_005fc4d0(distance);
        SetHeading(step.FUN_005fcc50(1.0f));
        next = m_20.Unk005fc190(step);
        box.SetBounds(box.m_p0.m_x + 1.0f, box.m_p0.m_y + 1.0f, box.m_p1.m_x - 1.0f, box.m_p1.m_y - 1.0f);
        if (grid->FUN_004f5750(box.FUN_006090d0(SBGeoVector2D(next)), Layer()))
        {
            m_20.FUN_005fc1e0(step);
            UpdateBox();
            m_4 = 2;
        }
        else
        {
            float remaining = distance;
            while (remaining > 0.1f)
            {
                if (grid->FUN_004f5750(box.FUN_006090d0(SBGeoVector2D(next)), Layer()))
                {
                    m_20.FUN_005fc1e0(step);
                    UpdateBox();
                    m_4 = 2;
                    break;
                }
                remaining *= 0.8f;
                step.FUN_005fc4d0(0.8f);
                next = m_20.Unk005fc190(step);
            }
            if (remaining <= 0.1f)
            {
                SBGeoBoundingBox2D bounds = Box().FUN_006090d0(SBGeoVector2D(next));
                bounds.SetBounds(bounds.m_p0.m_x - 0.2f, bounds.m_p0.m_y - 0.2f,
                                 bounds.m_p1.m_x + 0.2f, bounds.m_p1.m_y + 0.2f);
                if (grid->FUN_004f5890(bounds, Layer()))
                    SetPoint(bounds.FUN_00608f40());
            }
        }
    }
    m_fe = 1;
    return true;
}
