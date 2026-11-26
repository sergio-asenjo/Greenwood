#include "SBNullstr.h"
#include "SBGeoPoint2D.h"
#include "SBGeoBoundingBox2DCore.h"
extern float g_unk0x006774e4;
#include "RHElementProjectile.h"
#include "RHSectorMaterial.h"
#include "RHUnk005a3450.h"

#include "RHProjectileVector.h"
#include "RHspriteRenderingInfoCore.h"
#include "RHElementActor.h"
#include "RHElementActorHumanCore.h"
#include "RHHumanActorCalls.h"
#include "RHMalignityActorCalls.h"
#include "RHElementArrow.h"
#include "RHSpriteCore.h"

class RHMessenger;
RHMessenger *RHUnk00546050();
void *FUN_0048f170(void *value);

#include "SBDrawManagerCore.h"

float g_unk0x00677580 = 0.1f;

// STUB: GAME 0x004b6400
int RHElementProjectile::DetermineMaterial(RHUnk0057ee40 *&sector, RHUnk005a3450 *obstacle, const SBGeoPoint2D &point)
{
    SBListUnique<RHSector *> candidates;
    if (!obstacle)
    {
        short x = (short)point.m_x;
        short y = (short)point.m_y;
        if (x >= 0 && x < (m_64->m_width << 6) && y >= 0 && y < (m_64->m_height << 6))
        {
            candidates.RemoveAll();
            m_64->FUN_004e89d0(candidates, (short)((short)point.m_y >> 6) * m_64->m_width + (short)((short)point.m_x >> 6), 0x10);
            unsigned short count = (unsigned short)candidates.size();
            for (unsigned short i = 0; i < count; ++i)
            {
                sector = static_cast<RHUnk0057ee40 *>(candidates.At(i));
                if (sector->m_3c.FUN_00608400(point) && static_cast<RHUnkSectorPoints *>(sector)->FUN_0060c660(point))
                    return sector->m_material;
            }
        }
    }
    else
    {
        unsigned short count = (unsigned short)obstacle->m_materials.size();
        for (unsigned short i = 0; i < count; ++i)
        {
            sector = obstacle->m_materials.At(i);
            if (sector->m_3c.FUN_00608400(point) && static_cast<RHUnkSectorPoints *>(sector)->FUN_0060c660(point))
                return sector->m_material;
        }
        return obstacle->m_defaultMaterial;
    }
    sector = 0;
    return m_64->m_defaultMaterial;
}

// STUB: GAME 0x004b6720
int RHElementProjectile::DetermineWaterHole(RHUnk0057ee40 *&sector, RHUnk005a3450 *obstacle, const SBGeoPoint2D &point)
{
    SBListUnique<RHSector *> candidates;
    if (!obstacle)
    {
        RHFastFindGrid *grid = m_64;
        short x = (short)point.m_x;
        short y = (short)point.m_y;
        if (x >= 0 && x < (grid->m_width << 6) && y >= 0 && y < (grid->m_height << 6))
        {
            candidates.RemoveAll();
            grid = m_64;
            short cellY = (short)point.m_y;
            cellY >>= 6;
            int row = cellY * grid->m_width;
            short cellX = (short)point.m_x;
            cellX >>= 6;
            grid->FUN_004e89d0(candidates, row + cellX, 0x10);
            unsigned short count = (unsigned short)candidates.size();
            for (unsigned short i = 0; i < count; ++i)
            {
                sector = static_cast<RHUnk0057ee40 *>(candidates.At(i));
                int material = sector->m_material;
                if ((material == 5 || material == 8) && sector->m_3c.FUN_00608400(point) && static_cast<RHUnkSectorPoints *>(sector)->FUN_0060c660(point))
                    return material;
            }
        }
    }
    else
    {
        unsigned short count = (unsigned short)obstacle->m_materials.size();
        if (obstacle->m_defaultMaterial == 5)
        {
            for (unsigned short i = 0; i < count; ++i)
            {
                sector = obstacle->m_materials.At(i);
                if (sector->m_3c.FUN_00608400(point) && static_cast<RHUnkSectorPoints *>(sector)->FUN_0060c660(point))
                    return 9;
            }
            return 5;
        }
        for (unsigned short i = 0; i < count; ++i)
        {
            sector = obstacle->m_materials.At(i);
            int material = sector->m_material;
            if ((material == 5 || material == 8) && sector->m_3c.FUN_00608400(point) && static_cast<RHUnkSectorPoints *>(sector)->FUN_0060c660(point))
                return material;
        }
    }
    sector = 0;
    return 9;
}

// FUNCTION: GAME 0x004b4020
RHElementProjectile::RHElementProjectile(int action, void *victim)
    : RHElementObject(7, false, action), m_12c(victim), m_130(0),
      m_132(0), m_133(0), m_134(0), m_138(*(unsigned char *)&action)
{
    m_12 = true;
    *(unsigned long *)this = 0x00678758;
    m_135 = 0;
    m_120 = 0;
}

// FUNCTION: GAME 0x004b40f0
void *RHElementProjectile::FUN_004b40f0(unsigned flags)
{
    RHElementProjectile::~RHElementProjectile();
    if (flags & 1)
        operator delete(this);
    return this;
}

// STUB: GAME 0x004b4110
RHElementProjectile::~RHElementProjectile()
{
    RHUnk0046eb30 *tail = (RHUnk0046eb30 *)&m_138;
    int count = m_138.m_count;
    if ((unsigned short)count != 0)
    {
        count &= 0xffff;
        RHProjectileList *entries = &m_138;
        for (int index = 0, remaining = count; remaining != 0; ++index, --remaining)
        {
            ((RHSectorActorList *)entries)->Unk005c8e40(index);
            operator delete(entries->m_cursor.node->data);
        }
    }
    while (tail->count != 0)
    {
        RHScriptNode *node = tail->head->next;
        FUN_0048f170(node);
        RHScriptNode *next = node->next;
        RHScriptNode *previous = node->prev;
        previous->next = next;
        next->prev = previous;
        operator delete(node);
        --tail->count;
    }
    tail->valid = true;
    while (tail->head->next != tail->head)
        tail->erase(RHScriptIter(tail->head->next));
    operator delete(tail->head);
    tail->head = 0;
    tail->count = 0;
}




struct RHProjectilePathStep
{
    RHProjectilePathStep()
    {
        ((RHUnk00613e90 *)this)->RHUnk00613e90::RHUnk00613e90();
    }
    unsigned long values[5];
};

struct RHProjectilePathList
{
    void Clear()
    {
        RHScriptNode *last = head;
        for (RHScriptNode *position = last->next; position != last;) {
            RHScriptNode *removed = position;
            position = position->next;
            typedef RHScriptIter (RHUnk0046eb30::*Erase)(RHScriptNode *);
            (((RHUnk0046eb30 *)this)->*reinterpret_cast<Erase>(&RHUnk0046eb30::erase))(removed);
        }
        dirty = true;
    }
    void PushBack(RHProjectilePathStep *value)
    {
        RHScriptNode *next = head;
        RHScriptNode *previous = next->prev;
        RHScriptNode *created = (RHScriptNode *)operator new(12);
        created->next = next ? next : created;
        created->prev = previous ? previous : created;
        next->prev = created;
        created->prev->next = created;
        void **payload = &created->data;
        if (payload)
            *payload = value;
        ++count;
        dirty = true;
    }
    void Advance(int distance)
    {
        std::bidirectional_iterator_tag category;
        FUN_005c9010((RHUnk005c9010Iterator &)cursor, distance, category);
    }
    RHScriptNode *&SetCursor(RHScriptNode *node)
    {
        *(RHScriptNode *volatile *)&cursor = node;
        return cursor;
    }
    void ResetAndAdvance(RHScriptNode *node, int distance)
    {
        std::bidirectional_iterator_tag category;
        FUN_005c9010((RHUnk005c9010Iterator &)SetCursor(node), distance, category);
    }
    void InlineAdvance(int distance)
    {
        while (distance > 0) {
            cursor = cursor->next;
            --distance;
        }
        while (distance < 0) {
            cursor = cursor->prev;
            ++distance;
        }
    }
    RHProjectilePathStep *Get(int wanted, bool InlineHead)
    {
        int size = count;
        if (dirty) {
            if (wanted <= (size + 1) / 2) {
                ResetAndAdvance(InlineHead ? *(RHScriptNode *volatile *)&head->next : ((RHUnk0046eb30 *)this)->FUN_0046eb80().node, wanted);
            }
            else {
                RHScriptNode *node = *(RHScriptNode *volatile *)&head;
                cursor = node;
                Advance(wanted - size);
            }
            dirty = false;
            index = wanted;
        }
        else {
            int previous = index;
            if (wanted != previous) {
                if (wanted < previous) {
                    if (wanted < (previous + 1) / 2) {
                        if (InlineHead) {
                            std::bidirectional_iterator_tag category;
                            RHScriptIter &position = *(RHScriptIter *)&cursor;
                            FUN_005c9010((RHUnk005c9010Iterator &)(position =
                                RHScriptIter(*(RHScriptNode *volatile *)&head->next)), wanted, category);
                        }
                        else {
                            ResetAndAdvance(((RHUnk0046eb30 *)this)->FUN_0046eb80().node, wanted);
                        }
                    }
                    else
                        Advance(wanted - previous);
                }
                else if (wanted < (size + previous) / 2) {
                    if (InlineHead)
                        InlineAdvance(wanted - previous);
                    else
                        Advance(wanted - previous);
                }
                else {
                    cursor = head;
                    if (InlineHead)
                        InlineAdvance(wanted - size);
                    else
                        Advance(wanted - size);
                }
                index = wanted;
            }
        }
        return (RHProjectilePathStep *)cursor->data;
    }
    unsigned char allocator;
    RHScriptNode *head;
    int count;
    RHScriptNode *cursor;
    bool dirty;
    int index;
};

extern float g_unk0x006777c4;

// Parked: vector copies coalesce; frame is 0x28 versus 0x34 and float operand order differs.
// STUB: GAME 0x004b4260
RHProjectileVector RHElementProjectile::ComputeInitialThrowVelocity(const RHProjectileVector &direction, float distance, float gravity, unsigned short frames, const void *actor)
{
    float traveled = 0.0f;
    RHProjectileVector result;
    if (frames == 0) {
        float acceleration = gravity;
        traveled = 0.0f;
        acceleration *= 16.02f;
        while (traveled < distance) {
            ++frames;
            traveled += frames * acceleration;
        }
        frames *= 2;
    }
    if (frames == 1)
        result = direction.Scaled(0.5f);
    else {
        struct RawVector { float x; float y; float z; };
        RawVector half = *(RawVector *)&direction.Scaled(0.5f);
        float scale = 1.0f / (frames + 1);
        result = ((RHProjectileVector *)&half)->Scaled(scale);
        result.z -= (frames * gravity) * (-8.01f);
    }
    if (actor) {
        struct RawVector { float x; float y; float z; };
        RawVector half = *(RawVector *)&((const RHProjectileVector *)((char *)*(void **)((char *)actor + 0x50) + 0x138))->Scaled(0.5f);
        RHProjectileVector offset = ((RHProjectileVector *)&half)->Scaled(g_unk0x006777c4);
        result.x += offset.x;
        result.y += offset.y;
        result.z += offset.z;
    }
    return result;
}

#include "SBGeoPoint2D.h"
#include "SBGeoSegment2D.h"
#include "SBGeoIntersection2D.h"
#include "RHUnk005fc3b0.h"
#include "RHUnkSectorPoints.h"
#include "RHUnk0053bf20.h"
#include "SCQuad.h"

DECOMP_SIZE_ASSERT(RHUnk00613e90, 0x0c)
DECOMP_SIZE_ASSERT(RHProjectileVector, 0x0c)
DECOMP_SIZE_ASSERT(RHProjectileSerializedStep, 0x14)
DECOMP_SIZE_ASSERT(RHProjectilePathStep, 0x14)
DECOMP_SIZE_ASSERT(RHProjectilePathList, 0x18)

void RHProjectileList::ClearNodes()
{
    RHScriptNode *node = m_head->next;
    while (node != m_head)
    {
        RHScriptNode *next = node->next;
        node->prev->next = next;
        next->prev = node->prev;
        operator delete(node);
        --m_count;
        node = next;
    }
    m_valid = true;
}

void RHProjectileList::DeleteSteps()
{
    unsigned short count = (unsigned short)m_count;
    for (unsigned short index = 0; index < count; ++index)
    {
        ((RHSectorActorList *)this)->Unk005c8e40(index);
        delete static_cast<RHProjectileSerializedStep *>(m_cursor.node->data);
    }
    ClearNodes();
}

void RHProjectileList::Append(RHProjectileSerializedStep *value)
{
    RHScriptNode *node = new RHScriptNode;
    node->next = m_head;
    node->prev = m_head->prev;
    node->data = value;
    m_head->prev = node;
    node->prev->next = node;
    ++m_count;
    m_valid = true;
}

static inline float TrajectorySquare(const RHUnk00613e90 &vector)
{
    return vector.z * vector.z + vector.y * vector.y + vector.x * vector.x;
}

// STUB: GAME 0x004b44b0
void RHElementProjectile::ComputeTrajectory(const RHUnk00613e90 &from, const RHUnk00613e90 &initialVelocity)
{
    RHUnk00613e90 velocity;
    RHUnk00613e90 impact;
    RHUnk00613e90 normal;
    RHUnk00613e90 reflected;
    SBGeoPoint2D mapPoint;
    RHUnk00613e90 current;
    RHUnk00613e90 next;
    RHUnk00613e90 candidate;
    SBListUnique<RHSector *> sectors;
    RHUnk005fc3b0 heading;
    m_100 = from;
    heading.m_x = initialVelocity.x;
    heading.m_y = initialVelocity.y;
    m_128 = heading.FUN_005fcc50(0.57357645f);
    float gravity = 0.0f;
    float verticalRestitution = 1.0f;
    float horizontalRestitution = 1.0f;
    bool bouncing = false;
    bool checkMaterial = false;
    switch (m_b0)
    {
    case 1:
        gravity = -5.607f;
        break;
    case 4:
        gravity = -6.4080005f;
        break;
    case 5:
        gravity = static_cast<RHElementArrow *>(this)->UsesPreviewTrajectory() ? -0.80100006f : -7.209f;
        break;
    case 6:
        gravity = -0.80100006f;
        break;
    case 7:
        gravity = -1.6020001f;
        checkMaterial = true;
        break;
    case 8:
        gravity = -0.80100006f;
        verticalRestitution = 0.33f;
        horizontalRestitution = 0.3f;
        checkMaterial = true;
        break;
    case 9:
        gravity = -4.806f;
        verticalRestitution = 0.1f;
        horizontalRestitution = 0.1f;
        bouncing = true;
        break;
    case 11:
        gravity = -4.005f;
        verticalRestitution = 0.33f;
        horizontalRestitution = 0.3f;
        bouncing = true;
        break;
    }
    m_132 = true;
    m_130 = 0;
    m_138.ClearNodes();
    m_50->m_c = from;
    m_50->SetValidity(1);
    m_50->SetLayer(0xffff);
    m_50->SetArea(0);
    m_50->SetProjection(0);
    m_50->m_4 |= 1;
    velocity = initialVelocity;
    current = from;
    float acceleration = gravity + gravity;
    RHUnk005a3450 *obstacle = 0;
    int impactType = 0;
    for (unsigned short i = 0; i < 50; ++i)
    {
        float nextZ = acceleration + velocity.z;
        if ((current.z < 0.0f || (bouncing && impactType == 1)) && nextZ <= 0.0f)
        {
            if (!bouncing)
                return;
            goto resolveLanding;
        }
        if (bouncing && impactType == 3 &&
            (velocity.FUN_005df5f0(obstacle->FirstPlane().Normal()) < 0.0f || velocity.Norm() < 5.0f))
            goto resolveLanding;

        next.x = velocity.x + velocity.x + current.x;
        next.y = velocity.y + velocity.y + current.y;
        next.z = velocity.z + velocity.z + current.z;
        bool reachable = m_135 || (bouncing ?
            m_64->IsReachableImpactBounce(current, next, impact, normal, impactType, obstacle, 1) :
            m_64->IsReachableImpact(current, next, impact, obstacle, 1));
        RHProjectileSerializedStep *step = new RHProjectileSerializedStep;
        if (reachable)
        {
            step->m_0c = 4;
            step->m_00 = next;
            step->m_0e = 0;
            m_10c = next;
            m_138.Append(step);
            velocity.z = nextZ;
            current = next;
            impactType = 0;
            continue;
        }

        RHUnk00613e90 distance = impact.FUN_005df550(current);
        RHUnk00613e90 intended = next.FUN_005df550(current);
        float fraction = (float)sqrt(TrajectorySquare(distance) / TrajectorySquare(intended));
        step->m_0c = (short)(fraction * 4.0f);
        if (!bouncing && step->m_0c == 0)
            step->m_0c = 1;
        step->m_00 = impact;
        step->m_0e = 1;
        m_138.Append(step);
        m_10c = impact;
        RHUnk0057ee40 *materialSector;
        int material;
        if (checkMaterial)
        {
            material = DetermineMaterial(materialSector, obstacle, SBGeoPoint2D(impact.x, impact.y - impact.z));
            step->m_10 = material;
        }
        else
            material = DetermineWaterHole(materialSector, obstacle, SBGeoPoint2D(impact.x, impact.y - impact.z));
        if (material == 5)
        {
            m_133 = true;
            return;
        }
        if (material == 8)
        {
            AddTrajectoryFallIntoHole(materialSector);
            return;
        }
        if (!checkMaterial)
            step->m_10 = 9;
        current = impact;
        if (!bouncing)
            goto resolveLanding;
        if (impactType == 1)
        {
            velocity.x *= horizontalRestitution;
            velocity.y *= horizontalRestitution;
            velocity.z = -velocity.z * verticalRestitution;
        }
        else
        {
            normal.x *= 1.7434468f;
            if (impactType != 2)
                normal.z *= 1.7434468f;
            float inverse = 1.0f / (float)sqrt(
                normal.x * normal.x + normal.y * normal.y + (impactType == 2 ? 0.0f : normal.z * normal.z));
            normal.x *= inverse;
            normal.y *= inverse;
            if (impactType != 2)
                normal.z *= inverse;
            float dot = normal.x * velocity.x + normal.y * velocity.y;
            if (impactType != 2)
                dot += normal.z * velocity.z;
            reflected.x = dot * normal.x * -2.0f;
            reflected.y = dot * normal.y * -2.0f;
            velocity.x = (reflected.x + velocity.x) * obstacle->m_164 * horizontalRestitution;
            velocity.y = (reflected.y + velocity.y) * obstacle->m_164 * horizontalRestitution * 0.57357645f;
            if (impactType != 2)
            {
                reflected.z = normal.z * dot * -2.0f;
                velocity.z = (reflected.z + velocity.z) * obstacle->m_160 * verticalRestitution;
            }
        }
    }
    return;

resolveLanding:
    unsigned short layer = 0;
    if (obstacle)
    {
        m_50->SetProjection(obstacle);
        m_50->m_4 |= 1;
        if (!(obstacle->ProjectionFlag() & 1))
            return;
        layer = obstacle->m_layer;
    }
    mapPoint.m_x = current.x;
    mapPoint.m_y = current.y - current.z;
    short x = (short)mapPoint.m_x;
    short y = (short)mapPoint.m_y;
    if (x < 0 || y < 0 || x >= m_64->m_width * 64 || y >= m_64->m_height * 64)
        return;
    m_64->FUN_004e89d0(sectors, (m_64->m_height * layer + (y >> 6)) * m_64->m_width + (x >> 6), 2);
    unsigned short count = (unsigned short)sectors.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        RHSector *sector = sectors.At(index);
        if (sector->Bounds().FUN_00608400(mapPoint) && sector->FUN_0060c660(mapPoint))
        {
            if (!(sector->BaseFlag() & 1))
            {
                m_50->SetArea(0);
                return;
            }
            m_50->SetArea(sector);
        }
    }
    if (m_50->m_dc)
        m_50->SetLayer(layer);
}

// STUB: GAME 0x004b5ab0
void RHElementProjectile::AddTrajectoryFallIntoHole(void *material)
{
    m_134 = true;
    unsigned count = m_138.m_count;
    if (count >= 2) {
        RHProjectilePathList &path = *(RHProjectilePathList *)&m_138;
        ((RHProfileListCursor *)&path)->GoTo(count - 1);
        RHProjectileVector last = *(RHProjectileVector *)path.cursor->data;
        ((RHProfileListCursor *)&path)->GoTo(count - 2);
        RHProjectileVector previous = *(RHProjectileVector *)path.cursor->data;
        SBGeoPoint2D end(last.x, last.y - last.z);
        SBGeoPoint2D start(previous.x, previous.y - previous.z);
        RHUnk0060fbf0 intersection;
        RHMobileUnk006100e0 line(end, start);
        SBGeoPoint2D lowest(end);
        lowest.m_y += 2000.0f;
        bool found = false;
        bool alternate = false;
        SBGeoSegment2D edge(SBGeoPoint2D(0.0f, 0.0f), SBGeoPoint2D(0.0f, 0.0f));
        edge.First() = start;
        RHUnkSectorPoints &points = *(RHUnkSectorPoints *)((char *)material + 4);
        unsigned size = points.Unk0060ce80();
        for (unsigned index = 0; index < size; ++index) {
            if (alternate) {
                edge.First() = points.Unk0060cef0(index);
                alternate = false;
            }
            else {
                edge.Second() = points.Unk0060cef0(index);
                alternate = true;
            }
            intersection.FUN_0060fca0(line.FUN_006101c0(edge.Line()));
            if (((SCQuadArg *)&intersection)->GetType() == 1 &&
                ((SBGeoPoint2D *)((RHUnk0053bf20 *)&intersection)->FUN_0053bf20())->m_y > end.m_y &&
                ((SBGeoPoint2D *)((RHUnk0053bf20 *)&intersection)->FUN_0053bf20())->m_y < lowest.m_y) {
                lowest = *(SBGeoPoint2D *)((RHUnk0053bf20 *)&intersection)->FUN_0053bf20();
                found = true;
            }
        }
        if (found) {
            ((RHProfileListCursor *)&path)->GoTo(count - 1);
            float scale = (unsigned short)((RHProjectileSerializedStep *)path.cursor->data)->m_0c /
                ((RHUnk005fc3b0 *)&end.Unk005fc110(start))->Unk005fc6a0(1.0f);
            RHProjectileSerializedStep *step = new RHProjectileSerializedStep;
            step->m_0e = 0;
            ((RHProjectileVector *)step)->Set(lowest.m_x, lowest.m_y + last.z, last.z);
            step->m_0c = ((RHUnk005fc3b0 *)&lowest.Unk005fc110(end))->Unk005fc6a0(1.0f) * scale;
            ((SBListCursorStorage<std::list<RHProjectileSerializedStep *> > *)&path)->InsertLast(step);
        }
    }
}

void EmitRHProjectileFall(RHElementProjectile *projectile, void *material)
{
    projectile->AddTrajectoryFallIntoHole(material);
}

// Parked: allocation and cached-cursor live ranges select different registers and schedules.
// STUB: GAME 0x004b5ee0
void RHElementProjectile::CopyTrajectory(RHElementProjectile *other)
{
    unsigned count = other->m_138.m_count;
    ((RHProjectilePathList *)&m_138)->Clear();
    int index = 0;
    unsigned remaining = (unsigned short)count;
    while (remaining != 0) {
        RHProjectilePathStep *value = new RHProjectilePathStep;
        *value = *((RHProjectilePathList *)&other->m_138)->Get(index, false);
        ((RHProjectilePathList *)&m_138)->PushBack(value);
        ++index;
        --remaining;
    }
    m_100 = other->m_100;
    struct TrajectoryState { unsigned long values[4]; };
    *(TrajectoryState *)m_118 = *(TrajectoryState *)other->m_118;
    m_133 = other->m_133;
    m_12c = other->m_12c;
    m_130 = other->m_130;
}

// FUNCTION: GAME 0x004b6170
void RHElementProjectile::ComputeTrajectoryJump(const RHProjectileVector &from, const RHProjectileVector &to)
{
    RHProjectileVector direction;
    RHProjectileVector velocity;
    RHProjectileVector nextVelocity;
    RHProjectileVector position;
    RHProjectileVector nextPosition;
    RHProjectilePathList &path = *(RHProjectilePathList *)&m_138;
    path.Clear();
    *(RHProjectileVector *)&m_100 = from;
    direction = to;
    direction.x -= from.x;
    direction.y -= from.y;
    direction.z -= from.z;
    velocity = ComputeInitialThrowVelocity(direction, 0.5f, 0.7f, 0, 0);
    position = from;
    for (unsigned short count = 0; count < 50; ++count) {
        nextVelocity.z = velocity.z - 11.214f;
        if (position.z < 0.0f && nextVelocity.z <= 0.0f)
            return;
        nextPosition.x = position.x + velocity.x * 2.0f;
        nextPosition.y = position.y + velocity.y * 2.0f;
        nextPosition.z = position.z + velocity.z * 2.0f;
        RHProjectileSerializedStep *step = new RHProjectileSerializedStep;
        path.PushBack((RHProjectilePathStep *)step);
        step->m_0c = 4;
        if (((RHUnk00613e90 *)&direction)->FUN_005df5f0(
                ((RHUnk00613e90 *)&nextPosition)->FUN_005df550((const RHUnk00613e90 &)to)) > -0.1f) {
            *(RHProjectileVector *)step = to;
            return;
        }
        else {
            *(RHProjectileVector *)step = nextPosition;
            velocity.z = nextVelocity.z;
            position = nextPosition;
        }
    }
}

void EmitRHProjectileTrajectory(RHElementProjectile *projectile, const RHProjectileVector &from, const RHProjectileVector &to)
{
    projectile->ComputeTrajectoryJump(from, to);
}

#define RH_PROJECTILE_ACCESS(field, width, line) \
    if (file.Access(&(field), width) < 0) \
    { \
        SBString *error = file.GetError(); \
        const char *reason = error->m_chars ? error->m_chars : ""; \
        SBAssert(0, g_projectileFile, line, "Serialize failed reason is %s", reason); \
        return false; \
    }

// GLOBAL: GAME 0x006aed38
static const char g_projectileFile[] = "P:\\Robin Hood\\RHelementprojectile.cpp";
// GLOBAL: GAME 0x006aed60
static const char g_projectileNestedFile[] = "P:\\Robin Hood\\RHelementprojectile.cpp";

// Parked: frame and cursor scheduling; unannotated to preserve matched callers.
bool RHElementProjectile::Serialize(SBFile &file)
{
    unsigned count;
    // STRING: GAME 0x006aed88
    RHSerializeName(file, "RHElementProjectile");
    RH_PROJECTILE_ACCESS(m_132, 1, 1404);
    RH_PROJECTILE_ACCESS(m_133, 1, 1405);
    RH_PROJECTILE_ACCESS(m_135, 1, 1406);
    RH_PROJECTILE_ACCESS(m_130, 2, 1407);
    RH_PROJECTILE_ACCESS(m_118, 16, 1408);
    if (!((RHUnkPathGeometry *)g_unk0x6c0a9c)->Unk004fbec0(file, m_120))
    {
        SBAssert(1, g_projectileNestedFile, 1409, "Serialization failed");
        return false;
    }
    RH_PROJECTILE_ACCESS(m_128, 2, 1411);
    m_100.Serialize(file);
    unsigned version = file.m_version;
    if (version >= 44)
        m_10c.Serialize(file);
    g_pEngine->FUN_004c3bd0(file, m_12c);
    if (!file.m_bLoading)
    {
        count = m_138.m_count;
        RH_PROJECTILE_ACCESS(count, 4, 1427);
        for (unsigned i = 0; i < count; ++i)
        {
            RHProjectileList &list = m_138;
            ((RHTitbitList *)&list)->At(i);
            RHProjectileSerializedStep *value = (RHProjectileSerializedStep *)list.m_cursor.node->data;
            RH_PROJECTILE_ACCESS(value->m_0c, 2, 1433);
            RH_PROJECTILE_ACCESS(value->m_0e, 1, 1434);
            RH_PROJECTILE_ACCESS(value->m_10, 4, 1435);
            value->m_00.Serialize(file);
        }
    }
    else
    {
        RH_PROJECTILE_ACCESS(count, 4, 1441);
        m_138.Resize(count);
        for (unsigned i = 0; i < count; ++i)
        {
            RHProjectileSerializedStep *value = new RHProjectileSerializedStep;
            RH_PROJECTILE_ACCESS(value->m_0c, 2, 1448);
            RH_PROJECTILE_ACCESS(value->m_0e, 1, 1449);
            RH_PROJECTILE_ACCESS(value->m_10, 4, 1450);
            value->m_00.Serialize(file);
            m_138.Get(i) = value;
        }
    }
    RHElementObject::Serialize(file);
    if (file.m_version < 44)
    {
        const RHUnk005df510 *value;
        if (m_138.m_count == 0)
            value = (RHUnk005df510 *)((char *)*(void **)((char *)this + 0x50) + 0x10);
        else
            value = (RHUnk005df510 *)m_138.m_head->prev->data;
        m_10c = *value;
    }
    return true;
}

void RHElementProjectile::Emit(SBFile &file)
{
    Serialize(file);
}

#include "RHBonusInfo.h"

// STUB: GAME 0x004b7040
void *RHElementProjectile::Refresh(unsigned long surface, float value, const SBGeoBoundingBox2D &box, unsigned long flags)
{
    SBGeoBoundingBox2D sourceBox;
    SBGeoBoundingBox2D destinationBox;
    RHspriteRenderingInfo info;

    info.m_surface = 0;
    info.m_04 = 0;
    info.m_05 = 0;
    info.m_flags = 0;
    info.m_kind = 0;
    info.m_masks = 0;
    info.m_color = 0;
    info.m_14 = 0;
    info.m_18 = 0;

    if (*(unsigned char *)((char *)this + 0x12) == 0)
        return 0;

    RHSprite *sprite = *(RHSprite **)((char *)this + 0x50);
    void *result = 0;
    unsigned short frame = sprite->FUN_005bb5f0();
    if (frame != 0)
    {
        ((RHUnk0045aaf0 *)((char *)this + 0x14))->FUN_0045abf0(frame, *(SBGeoPoint2D *)((char *)sprite + 0x24),
            *(int *)((char *)sprite + 0xfc), 0);
        result = (char *)this + 0x14;
    }

    int type = *(int *)((char *)this + 0xb0);
    int state = *(int *)((char *)this + 0xb4);
    bool basic = type == 5 ||
        ((type == 9 || type == 8 || type == 7) && state != 0xc4);

    if (!basic)
    {
        RHUnk00613e90 impact;
        RHUnk00613e90 saved = *(RHUnk00613e90 *)((char *)sprite + 0x10);
        if (*(unsigned char *)((char *)this + 0x132))
        {
            RHUnk00613e90 current = saved;
            current.z += 0.5f;
            void *blocker = 0;
            ((RHFastFindGrid *)*(void **)((char *)this + 0x64))->FUN_004f2d10(current, 0.0f, impact, blocker, 1);
            impact.z += 0.1f;
            *(RHUnk00613e90 *)((char *)sprite + 0x10) = impact;
            *(int *)((char *)sprite + 8) = 1;
            ((RHBonusInfoBase *)((char *)sprite + 4))->FUN_0055f290();

            sprite = *(RHSprite **)((char *)this + 0x50);
            ++*(unsigned short *)((char *)sprite + 0x186);
            if (sprite->FUN_005b9b60(box, value))
            {
                if (state != 0x120 && state != 0x121)
                {
                    info.m_surface = *(unsigned long *)((char *)this + 0x54);
                    info.m_05 = *(unsigned char *)((char *)RHUnk00546050() + 0x17);
                    info.m_color = *(unsigned short *)((char *)this + 0x98);
                    info.m_masks = 1;
                    info.m_kind = 1;
                    info.m_flags = 0;
                    if (*(unsigned char *)((char *)this + 0xad))
                    {
                        info.m_18 = g_pEngine->FUN_004c7d50();
                        if ((info.m_18 == 2 || info.m_18 == 1) && *(unsigned short *)((char *)sprite + 0xde) != 0xffff &&
                            ((RHFastFindGrid *)g_unk0x6c0a9c)->FUN_004e9570(
                                *(SBGeoPoint2D *)((char *)sprite + 0x24), *(unsigned short *)((char *)sprite + 0xde)))
                            info.m_18 = 0;
                    }
                    sprite->CreateTargetSprite(info);
                    if (sprite->FUN_005ba130(box, value, sourceBox, destinationBox))
                    {
                        unsigned short key = *(unsigned short *)(*(char **)((char *)this + 0x68) + 0x48);
                        unsigned short opacity = *(unsigned short *)((char *)this + 0x90);
                        if (*(unsigned char *)((char *)this + 0x8e) == 1)
                            ((SBDrawManager *)*(void **)((char *)this + 0x60))->BlitAlphaKeying(
                                *(unsigned long *)((char *)this + 0x54), &sourceBox, surface, &destinationBox, key, opacity, 1);
                        else
                            ((SBDrawManager *)*(void **)((char *)this + 0x60))->FUN_005e6440(
                                *(unsigned long *)((char *)this + 0x54), &sourceBox, surface, &destinationBox, 1);
                    }
                }
            }

            sprite = *(RHSprite **)((char *)this + 0x50);
            *(RHUnk00613e90 *)((char *)sprite + 0x10) = saved;
            *(int *)((char *)sprite + 8) = 0;
            ((RHBonusInfoBase *)((char *)sprite + 4))->FUN_0055f290();
            --*(unsigned short *)((char *)sprite + 0x186);
        }
    }

    sprite = *(RHSprite **)((char *)this + 0x50);
    if (sprite->FUN_005b9b60(box, value))
    {
        info.m_surface = *(unsigned long *)((char *)this + 0x54);
        info.m_05 = *(unsigned char *)((char *)RHUnk00546050() + 0x17);
        info.m_color = *(unsigned short *)((char *)this + 0x98);
        info.m_masks = 1;
        info.m_kind = 1;
        info.m_flags = 0;
        if (*(unsigned char *)((char *)this + 0xad))
        {
            info.m_18 = g_pEngine->FUN_004c7d50();
            if ((info.m_18 == 2 || info.m_18 == 1) && *(unsigned short *)((char *)sprite + 0xde) != 0xffff &&
                ((RHFastFindGrid *)g_unk0x6c0a9c)->FUN_004e9570(
                    *(SBGeoPoint2D *)((char *)sprite + 0x24), *(unsigned short *)((char *)sprite + 0xde)))
                info.m_18 = 0;
        }
        sprite->CreateTargetSprite(info);
        if (sprite->FUN_005ba130(box, value, sourceBox, destinationBox))
        {
            unsigned short key = *(unsigned short *)(*(char **)((char *)this + 0x68) + 0x48);
            unsigned short opacity = *(unsigned short *)((char *)this + 0x90);
            ((SBDrawManager *)*(void **)((char *)this + 0x60))->BlitAlphaKeying(
                *(unsigned long *)((char *)this + 0x54), &sourceBox, surface, &destinationBox, key, opacity, 1);
        }
    }
    return result;
}

// FUNCTION: GAME 0x004b7fc0
int RHProjectileVector::FUN_004b7fc0(const RHProjectileVector &other) const
{
    if (x == other.x && y == other.y && z == other.z)
        return 0;
    return 1;
}

#include "RHElementTarget.h"
#include "RHScriptEngineCalls.h"
#include "RHElementObjectTypeBits.h"

static inline RHobjectType RHProjectileObjectType(const void *element)
{
    return (RHobjectType)((const RHElementObjectTypeBits *)((const char *)element + 4))->type;
}

static inline float RHProjectileTargetNorm(const RHUnk00613e90 &delta)
{
    float y = *(const volatile float *)&delta.y;
    float z = *(const volatile float *)&delta.z;
    return (float)sqrt(delta.x * delta.x + y * y + z * z);
}

// STUB: GAME 0x004b7b30
void *RHElementProjectile::FUN_004b7b30()
{
    RHElementProjectile *self = this;
    void *result;
    if (m_b0 == 9)
        return 0;
    result = 0;
    RHUnk00613e90 offset;
    {
        char *info = *(char **)((char *)self + 0x50);
        offset = *(RHUnk00613e90 *)(info + 0x10);
        offset.x -= *(float *)(info + 0x2c);
        offset.y -= *(float *)(info + 0x30);
        offset.z -= *(float *)(info + 0x34);
    }
    float length = offset.Norm();
    if (!m_12c)
        return 0;
    if (!((RHProjectileVector *)(*(char **)((char *)self + 0x50) + 0x10))->FUN_004b7fc0(
            *(const RHProjectileVector *)(*(char **)((char *)self + 0x50) + 0x2c)))
        return 0;
    unsigned short count = 0;
    if (*(void ***)((char *)g_pEngine + 0x491c) != 0)
        count = (unsigned short)(*(void ***)((char *)g_pEngine + 0x4920)
            - *(void ***)((char *)g_pEngine + 0x491c));
    for (unsigned short index = 0; index < count; ++index)
    {
        RHUnk00613e90 point;
        RHUnk00613e90 distance;
        RHUnk00613e90 delta;
        RHElementActor *actor =
            (RHElementActor *)(*(void ***)((char *)g_pEngine + 0x491c))[index];
        if ((*(unsigned *)((char *)actor + 4) & 7) != 4)
            continue;
        if (actor == self->m_12c)
            continue;
        char mode = *(char *)((char *)g_pEngine + 0x4aa8);
        bool targetIdle = false;
        if ((*(unsigned *)((char *)self->m_12c + 4) & 0x1f) == 0x14)
        {
            targetIdle = true;
            if (((RHMalignityActorCalls *)self->m_12c)->V130() != 0)
                targetIdle = false;
        }
        bool actorIdle = false;
        if ((*(unsigned *)((char *)actor + 4) & 0x1f) == 0x14
            && ((RHMalignityActorCalls *)actor)->V130() == 0)
            actorIdle = true;
        int actorValue = ((RHMalignityActorCalls *)actor)->V130();
        int targetValue = ((RHMalignityActorCalls *)self->m_12c)->V130();
        if (self->m_b0 > 3 && self->m_b0 < 6)
            ((RHElementActorHuman *)actor)->FUN_00479320(point);
        else if (self->m_b0 == 6)
            actor->FUN_00478c20(point, 0);
        unsigned targetFlags = *(unsigned *)((char *)self->m_12c + 4);
        if ((mode && targetIdle && actorIdle)
            || ((targetFlags & 0x1f) == 0x14
                && ((*(unsigned *)((char *)actor + 4) & 0x1f) == 4 || targetValue == actorValue)))
            continue;
        if ((targetFlags & 0xf) == 0xc && (*(unsigned *)((char *)actor + 4) & 0xf) == 0xc)
        {
            int state = actor->m_144;
            if (state == 0xc || state == 0xe || state == 0xd)
                continue;
        }
        switch (*(int *)(*(char **)((char *)actor + 0x50) + 0x8c))
        {
        case 3:
        case 7:
        case 0xc:
        case 0xd:
        case 0x11:
        case 0x12:
        case 0x16:
            break;
        default:
        {
            distance = point.DistanceVectorToLine(
                *(RHUnk00613e90 *)(*(char **)((char *)self + 0x50) + 0x10),
                *(RHUnk00613e90 *)(*(char **)((char *)self + 0x50) + 0x2c));
            delta = *(RHUnk00613e90 *)(*(char **)((char *)self + 0x50) + 0x2c);
            delta.x -= point.x;
            delta.y -= point.y;
            delta.z -= point.z;
            if (*(char *)((char *)actor + 0x12) == 0
                || RHProjectileTargetNorm(distance) > g_unk0x006774e4
                || RHProjectileTargetNorm(delta) > length)
            {
                if (self->m_b0 == 5 && distance.FUN_005df680() <= 100.0f
                    && *(int *)(*(char **)((char *)actor + 0x50) + 0x8c) == 0x13)
                {
                    actor->FUN_00478c20(point, 0);
                    distance = point.DistanceVectorToLine(
                        *(RHUnk00613e90 *)(*(char **)((char *)self + 0x50) + 0x10),
                        *(RHUnk00613e90 *)(*(char **)((char *)self + 0x50) + 0x2c));
                    delta = *(RHUnk00613e90 *)(*(char **)((char *)self + 0x50) + 0x10);
                    delta.x -= point.x;
                    delta.y -= point.y;
                    delta.z -= point.z;
                    if (*(char *)((char *)actor + 0x12) != 0
                        && RHProjectileTargetNorm(distance) <= g_unk0x006774e4
                        && RHProjectileTargetNorm(delta) <= length)
                        result = actor;
                }
            }
            else
                result = actor;
            break;
        }
        }
    }
    return result;
}

// FUNCTION: GAME 0x004b8000
void *RHElementProjectile::FUN_004b8000() const
{
    unsigned mask;
    switch (*(const int *)((const char *)this + 0xb0)) {
    case 4:
        mask = 0x40;
        break;
    case 5:
        mask = 1;
        break;
    case 6:
        mask = 0x20;
        break;
    default:
        return 0;
    }
    RHEngine *engine = g_pEngine;
    void *result = 0;
    RHUnk00613e90 movement;
    char *sprite = *(char **)((char *)this + 0x50);
    movement = *(RHUnk00613e90 *)(sprite + 0x10);
    movement.x -= *(float *)(sprite + 0x2c);
    movement.y -= *(float *)(sprite + 0x30);
    movement.z -= *(float *)(sprite + 0x34);
    float length = movement.Norm();
    void **first = *(void ***)((char *)engine + 0x48dc);
    unsigned size;
    if (!first)
        size = 0;
    else
        size = *(void ***)((char *)engine + 0x48e0) - first;
    for (unsigned index = 0; index < size; ++index) {
        char *target = (char *)(*(void ***)((char *)engine + 0x48dc))[index];
        if (RHProjectileObjectType(target) == 9) {
            RHProjectileVector center = *(RHProjectileVector *)&reinterpret_cast<const RHElementTarget *>(target)->GetCenter();
            RHUnk00613e90 distance;
            RHUnk00613e90 delta;
            sprite = *(char **)((char *)this + 0x50);
            distance = ((RHUnk00613e90 *)&center)->DistanceVectorToLine(*(RHUnk00613e90 *)(sprite + 0x10), *(RHUnk00613e90 *)(sprite + 0x2c));
            sprite = *(char **)((char *)this + 0x50);
            delta = *(RHUnk00613e90 *)(sprite + 0x10);
            delta.x -= center.x;
            delta.y -= center.y;
            delta.z -= center.z;
            if (*(bool *)(target + 0x12) && distance.Norm() <= g_unk0x006774e4 && RHProjectileTargetNorm(delta) <= length &&
                (mask & ((RHScriptBatchCalls *)target)->Unk004baea0()) > 0) {
                result = target;
                break;
            }
        }
    }
    return result;
}

void *EmitRHProjectileTarget(RHElementProjectile *projectile)
{
    return projectile->FUN_004b8000();
}

#include "RHUnk00571160Position.h"
#include "RHPositionInterfaceCore.h"
#include "RHUnk005df9e0.h"
#include "RHElementActorNPC.h"

extern float g_unk0x006774cc;

// FUNCTION: GAME 0x004b8230
void RHElementProjectile::FUN_004b8230()
{
    unsigned char position[16];
    ((RHPositionInterface *)((char *)*(void **)((char *)this + 0x50) + 4))->GetPosition(*(RHUnk00571160Position *)position);
    char *sprite = *(char **)((char *)this + 0x50);
    void *material = *(void **)(sprite + 0xec);
    if (!material) {
        *(float *)(sprite + 0x18) = 0.001f;
        *(int *)(sprite + 8) = 1;
    }
    else if (*(unsigned short *)(sprite + 0xde) != 0xffff && *(int *)((char *)this + 0xb0) != 5) {
        float height = ((RHShadowUnk005df9e0 *)((char *)material + 0xa8))->FUN_005df9e0(*(float *)(sprite + 0x10), *(float *)(sprite + 0x14)) + g_unk0x006774cc;
        sprite = *(char **)((char *)this + 0x50);
        ((RHBonusInfoBase *)(sprite + 4))->SetHeight(height);
    }
    ((RHBonusInfoBase *)((char *)*(void **)((char *)this + 0x50) + 4))->FUN_0055f290();
    if (*(int *)((char *)this + 0xb0) == 5)
        RHElementActorNPC::Noise(2, *(RHAnimalNoisePosition *)position, ((RHBonusInfoBase *)((char *)*(void **)((char *)this + 0x50) + 4))->Height(), 0);
}

#include "RHOrderCore.h"
#include "RHSequenceGenericCalls.h"
#include "RHSequenceManager.h"

extern RHTitbits *g_unk0x6c10e8;

DECOMP_SIZE_ASSERT(RHProjectileList, 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHProjectileList, m_head) == 0x04)
DECOMP_STATIC_ASSERT(offsetof(RHProjectileList, m_count) == 0x08)
DECOMP_STATIC_ASSERT(offsetof(RHProjectileList, m_cursor) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHProjectileList, m_valid) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHProjectileSerializedStep, m_0c) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHProjectileSerializedStep, m_10) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHElementProjectile, m_138) == 0x138)

// STUB: GAME 0x004b82e0
char RHElementProjectile::FUN_004b9f40()
{
    RHUnk00613e90 velocity;
    if (!m_12)
        return 0;

    m_50->m_28 = m_50->m_c;
    m_50->m_3c = m_50->m_20;
    if (!m_132)
        return 1;

    if (m_130 > 0)
        --m_130;
    else if (m_138.m_count > 0)
    {
        RHProjectileSerializedStep *step = static_cast<RHProjectileSerializedStep *>(m_138.m_head->next->data);
        m_130 = step->m_0c - 1;
        velocity = step->m_00.FUN_005df550(m_50->m_c);
        if (step->m_0c > 0)
        {
            float inverse = 1.0f / (unsigned short)step->m_0c;
            velocity.x *= inverse;
            velocity.y *= inverse;
            velocity.z *= inverse;
        }
        m_50->m_8 = 2;
        m_50->m_60 = velocity;
        m_50->m_f8 = step->m_10;
        delete step;
        ((RHUnk0046eb30 *)&m_138)->erase(m_138.begin());
        m_138.m_valid = true;
    }
    else
    {
        m_132 = 0;
        m_130 = -1;
        RHUnk00613e90 stopped(0.0f, 0.0f, 0.0f);
        m_50->m_8 = 2;
        m_50->m_60 = stopped;
    }

    RHSprite *sprite = m_50;
    sprite->m_c.x = sprite->m_60.x + sprite->m_c.x;
    sprite->m_c.y = sprite->m_60.y + sprite->m_c.y;
    sprite->m_c.z = sprite->m_60.z + sprite->m_c.z;
    sprite->m_4 = 1;
    m_actorInfo->m_4.FUN_0055f290();
    m_actorInfo->FUN_005bd560(0, true);

    if (!IsFalling())
    {
        RHElementActorHuman *holder = GetHitShieldHolder();
        if (holder)
        {
            HitShield(holder);
            PlayImpactSound(&holder->m_50->m_20, false);
            if (!holder->m_134 || holder->m_134->m_24 != 0xac)
            {
                RHUnk00584d60 *action = new RHUnk00584d60(1, 0x6c, holder);
                static_cast<RHSequenceManager *>(m_5c)->Unk0058a940("", 0, action);
            }
            return 1;
        }
    }

    RHElementActorHuman *human = static_cast<RHElementActorHuman *>(FUN_004b7b30());
    if (human)
    {
        if (HitHuman(human))
        {
            sprite = m_50;
            sprite->m_c = sprite->m_28;
            sprite->m_4 = 1;
            m_132 = 0;
            m_138.DeleteSteps();
            PlayImpactSound(&human->m_50->m_20, false);
            m_actorInfo->m_4.FUN_0055f290();
            return 1;
        }
        PlayImpactSound(&human->m_50->m_20, false);
    }
    else
    {
        RHElementTarget *target = static_cast<RHElementTarget *>(FUN_004b8000());
        if (target && HitTarget(target))
        {
            m_132 = 0;
            m_138.DeleteSteps();
            PlayImpactSound(&target->m_50->m_20, false);
            return 1;
        }
    }

    if (m_132)
        return 1;

    if (m_133)
    {
        g_unk0x6c10e8->AddTitbit(m_50->m_c, m_50->m_da, (RHtitbitKind)0xb, 0, 0, 0, false, -1);
        m_130 = 0;
        m_138.DeleteSteps();
        RHUnk00571160Position position;
        m_50->GetPosition(position);
        RHAnimalNoisePosition noise = { position.x, position.y, (int)position.area, (unsigned short)position.layer };
        RHElementActorNPC::Noise(0, noise, m_50->m_c.z, 0);
        PlayImpactSound(&m_50->m_20, true);
        return 0;
    }

    if (m_134)
        return 0;
    FUN_004b8230();
    PlayImpactSound(&m_50->m_20, false);
    return 1;
}

// FUNCTION: GAME 0x004b8840
void RHProjectileVector::FUN_004b8840(const RHProjectileVector &other)
{
    x = other.x + x;
    y = other.y + y;
    z = other.z + z;
}

class RHProjectileImpactVirtuals
{
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5c();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6c();
    virtual void V70(); virtual int V74() const;
};

#include "RHSoundCore.h"
class RHArtificialIntelligenceSoundCalls;
extern RHArtificialIntelligenceSoundCalls *g_unk0x006c1070;

// FUNCTION: GAME 0x004b8860
void RHElementProjectile::PlayImpactSound(const void *position, bool special) const
{
    int sound;
    if (special)
        sound = 0x1d6;
    else {
        sound = ((const RHProjectileImpactVirtuals *)this)->V74();
        if (sound == -1)
            return;
    }
    ((RHSound *)g_unk0x006c1070)->FUN_005a8070(sound, *(const SBGeoPoint2D *)position, 9);
}

typedef SBListUnique<RHElementActorHuman *> RHProjectileHumanList;

DECOMP_SIZE_ASSERT(RHObstaclePointerList, 0x24)
DECOMP_SIZE_ASSERT(RHProjectileHumanList, 0x24)

// TEMPLATE: GAME 0x004e6c10 FOLDED
// ?clear@?$list@PAVRHUnk005a3450@@V?$allocator@PAVRHUnk005a3450@@@std@@@std@@QAEXXZ

// TEMPLATE: GAME 0x0046eb80 FOLDED
// ?begin@?$list@PAVRHElementActorHuman@@V?$allocator@PAVRHElementActorHuman@@@std@@@std@@QAE?AViterator@12@XZ

// TEMPLATE: GAME 0x0044e8b0 FOLDED
// ?erase@?$list@PAVRHElementActorHuman@@V?$allocator@PAVRHElementActorHuman@@@std@@@std@@QAE?AViterator@12@V312@0@Z

// TEMPLATE: GAME 0x004e52a0 FOLDED
// ??1?$list@PAVRHElementActorHuman@@V?$allocator@PAVRHElementActorHuman@@@std@@@std@@QAE@XZ

// TEMPLATE: GAME 0x004b8f80 FOLDED
// ?Find@?$SBList@PAVRHUnk005a3450@@@@QAEHABQAVRHUnk005a3450@@_N@Z
template<> int SBList<RHUnk005a3450 *>::Find(RHUnk005a3450 *const &value, bool forward)
{
    m_20 = value;
    int count = _Size;
    if (forward == true)
    {
        m_searching = true;
        m_current = begin();
        int index;
        for (index = 0; index < count; ++index, ++m_current)
        {
            if (*m_current == m_20)
                break;
        }
        if (index < count)
        {
            m_found = index;
            m_dirty = false;
            m_index = index;
        }
        else
        {
            m_found = -1;
            m_dirty = true;
        }
        return m_found;
    }
    m_searching = false;
    m_current = end();
    --m_current;
    while (count > 0)
    {
        if (*m_current == m_20)
            break;
        --m_current;
        --count;
    }
    if (count > 0)
    {
        --count;
        m_dirty = false;
        m_found = count;
        m_index = count;
    }
    else
    {
        m_found = -1;
        m_dirty = true;
    }
    return m_found;
}

template<> inline void RHObstaclePointerList::InsertUnique(RHUnk005a3450 *const &value)
{
    if (Find(value, true) == -1)
        InsertLast(value);
}

// STUB: GAME 0x004b8890
RHElementActorHuman *RHElementProjectile::GetHitShieldHolder()
{
    {
        RHObstaclePointerList obstacles;
        RHProjectileHumanList actors;
        SBGeoVector2D front;
        SBGeoVector2D velocity;
        RHUnk00613e90 motion;

        RHEngine *engine = g_pEngine;
        unsigned count = engine->m_actors.size();
        for (unsigned short i = 0; i < (unsigned short)count; ++i)
        {
            RHElementActor *actor = engine->m_actors[i];
            if ((actor->RHElement::m_04 & 7) == 4)
            {
                int posture = actor->m_144;
                if (posture == 12 || posture == 14 || posture == 13)
                {
                    RHElementActorHuman *holder = static_cast<RHElementActorHuman *>(actor);
                    obstacles.Clear();
                    obstacles.InsertUnique(&holder->m_294);

                    front = holder->FUN_004135b0();
                    front.m_y *= 1.7434468269348145f;
                    motion = m_50->m_60;
                    velocity.Set((float)(double)motion.x, motion.y * 1.7434468269348145f);
                    if (front.FUN_005fc660(velocity) < 0.0f &&
                        !m_64->FUN_004f0230(m_50->m_c, m_50->m_28, obstacles, true, true))
                        return holder;
                    engine = g_pEngine;
                }
            }
        }
    }
    return 0;
}

// FUNCTION: GAME 0x004b8bd0
unsigned RHElementProjectile::ComputeNumberOfFramesLeft() const
{
    unsigned total = 0;
    unsigned count = m_138.m_count;
    for (int index = 0; (unsigned)index < count; ++index) {
        RHProjectilePathStep *value = ((RHProjectilePathList *)&m_138)->Get(index, true);
        total += *(unsigned short *)((char *)value + 0xc);
    }
    return total;
}

// FUNCTION: GAME 0x004b8d70
bool RHElementProjectile::FUN_004b23c0(const void *first, void *second, int third)
{
    return !m_132 && RHElementObject::FUN_004b23c0(first, second, third);
}

// FUNCTION: GAME 0x004b8da0
int RHElementProjectile::FUN_004b8da0() const
{
    return -1;
}

// TEMPLATE: GAME 0x004b8f80 FOLDED
// ?Unk004b8f80@RHSectorActorList@@QAEHABQAVRHElementActor@@_N@Z
int RHSectorActorList::Unk004b8f80(RHElementActor *const &value, bool mode)
{
    return Find(value, mode);
}

#include "RHHumanActorCalls.h"

bool RHElementProjectile::HitHuman(RHElementActorHuman *)
{
    return false;
}

bool RHElementProjectile::HitTarget(void *)
{
    return false;
}

void RHElementProjectile::HitShield(void *)
{
}

char RHElementProjectile::IsFalling()
{
    return false;
}

static inline RHobjectType RHProjectileBaseType(const void *element)
{
    return (RHobjectType)(((const RHElementObjectTypeBits *)((const char *)element + 4))->type & 7);
}

// STUB: GAME 0x004b8db0
bool RHElementProjectile::WillHit(void *target)
{
    RHUnk00613e90 center;
    if (RHProjectileBaseType(target) == 4)
        ((RHElementActorHuman *)target)->FUN_00479320(center);
    else if (RHProjectileObjectType(target) == 9)
        center = static_cast<const RHElementTarget *>(target)->GetCenter();
    else
        center = *(RHUnk00613e90 *)(*(char **)((char *)target + 0x50) + 0x10);
    RHUnk00613e90 first;
    RHUnk00613e90 second;
    unsigned count = m_138.m_count;
    if (count)
        first = *(RHUnk00613e90 *)m_138.m_head->next->data;
    for (unsigned index = 1; index < count; ++index) {
        RHProjectilePathList &path = *(RHProjectilePathList *)&m_138;
        ((RHProfileListCursor *)&path)->GoTo(index);
        second = *(RHUnk00613e90 *)path.cursor->data;
        float length = second.FUN_005df550(first).Norm();
        if (first.FUN_005df550(center).Norm() < length &&
            center.DistanceVectorToLine(first, second).Norm() <= g_unk0x006774e4)
            return true;
        first = second;
    }
    return false;
}

void EmitRHProjectileMedium(RHElementProjectile *projectile, RHProjectileVector *vector)
{
    projectile->ComputeInitialThrowVelocity(*vector, 1.0f, 1.0f, 1, projectile);
    projectile->CopyTrajectory(projectile);
    vector->FUN_004b7fc0(*vector);
    projectile->RHElementProjectile::FUN_004b8230();
    vector->FUN_004b8840(*vector);
    projectile->PlayImpactSound(vector, false);
    projectile->ComputeNumberOfFramesLeft();
    projectile->RHElementProjectile::FUN_004b23c0(0, 0, 0);
    projectile->RHElementProjectile::FUN_004b8da0();
    projectile->WillHit(projectile);
}
