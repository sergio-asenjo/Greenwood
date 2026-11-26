#include "SBGeoPoint2D.h"
#include "RHPath.h"
#include "RHElementActor.h"
#include "SBGeoSegment2D.h"
#include "VMCore.h"
#include "RHFastFindGridCore.h"
#include "RHElementCore.h"
#include "RHSpriteCore.h"
#include <stddef.h>

DECOMP_SIZE_ASSERT(RHPathArray, 0x10)
DECOMP_SIZE_ASSERT(RHPathHistory, 0x14)
DECOMP_SIZE_ASSERT(RHPathHistoryNode, 0x1c)
DECOMP_SIZE_ASSERT(RHPathHistoryList, 0x18)
DECOMP_SIZE_ASSERT(RHPath, 0x24)
DECOMP_SIZE_ASSERT(RHMotionAreaList<RHUnk00571160Position>, 0x24)
DECOMP_SIZE_ASSERT(RHMotionAreaList<unsigned short>, 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHPath, m_c) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHPathHistory, m_12) == 0x12)
DECOMP_STATIC_ASSERT(offsetof(RHElement, m_50) == 0x50)
DECOMP_SIZE_ASSERT(RHUnkWaypointRef, 0x04)
DECOMP_SIZE_ASSERT(RHWaypoint, 0x7c)
DECOMP_SIZE_ASSERT(SBSimpleVirtualMachine, 0x5c)
DECOMP_SIZE_ASSERT(VMCoreCustom, 0x60)
DECOMP_SIZE_ASSERT(RHScript, 4)
DECOMP_STATIC_ASSERT(offsetof(RHWaypoint, m_name) == 0x48)
DECOMP_STATIC_ASSERT(offsetof(RHWaypoint, m_bound) == 0x58)
DECOMP_STATIC_ASSERT(offsetof(RHWaypoint, m_0) == 0x60)
DECOMP_STATIC_ASSERT(offsetof(RHWaypoint, m_64) == 0x64)
DECOMP_STATIC_ASSERT(offsetof(RHWaypoint, m_68) == 0x68)
DECOMP_STATIC_ASSERT(offsetof(RHWaypoint, m_6c) == 0x6c)
DECOMP_STATIC_ASSERT(offsetof(RHWaypoint, m_70) == 0x70)
DECOMP_STATIC_ASSERT(offsetof(RHWaypoint, m_74) == 0x74)
DECOMP_STATIC_ASSERT(offsetof(RHWaypoint, m_78) == 0x78)
DECOMP_SIZE_ASSERT(SBGeoVector2D, 0x08)
DECOMP_SIZE_ASSERT(SBGeoBoundingBox2D, 0x14)
DECOMP_SIZE_ASSERT(RHMalignitySegment, 0x10)
DECOMP_SIZE_ASSERT(RHMalignityRectangle, 0x50)
DECOMP_SIZE_ASSERT(RHPathHelperNode, 0x0c)
DECOMP_SIZE_ASSERT(RHPathHelperList, 0x18)
DECOMP_SIZE_ASSERT(RHMalignityQueryList, 0x24)
DECOMP_SIZE_ASSERT(RHUnk004dab90Rectangle, 0x50)
DECOMP_SIZE_ASSERT(RHUnk004f9260List, 0x24)

// FUNCTION: GAME 0x00408660
int RHUnkWaypointRef::Unk00408660()
{
    ((VMCore *)m_0)->FUN_00639300(&std::string("Initialize"));
    int value;
    ((VMCore *)m_0)->FUN_00639360(value);
    return value;
}

// FUNCTION: GAME 0x00408750
int RHUnkWaypointRef::Unk00408750(void *actor)
{
    ((VMCore *)m_0)->FUN_006392e0(&actor, 4);
    // STRING: GAME 0x006a6ce8
    ((VMCore *)m_0)->FUN_00639300(&std::string("ReachPoint"));
    int value;
    ((VMCore *)m_0)->FUN_00639360(value);
    return value;
}

// Parked: frame layout, register allocation and coupled calls.
// Parked at 0.4604: unannotated park from the asymmetric-comparator era; residual scheduling/registers.
// STUB: GAME 0x004dab90
void RHUnkPathEngine::Unk004dab90(RHPathArray *path, unsigned short index)
{
    SBGeoPoint2D previous;
    SBGeoPoint2D current;
    RHPathHelperList &list = RHPathField<RHPathHelperList>(this, 0x4c9c);
    unsigned count = list.m_count;
    for (unsigned short i = 0; i < (unsigned short)count; ++i)
    {
        list.FUN_005c8e40(i);
        if (RHPathField<RHPathArray *>(list.m_cur->m_data, 0x4c) == path)
        {
            list.FUN_005c8e40(i);
            RHPathField<unsigned short *>(list.m_cur->m_data, 0x30)[index] = 0xf000;
            return;
        }
    }
    RHWaypoint *waypoint = (*path)[0];
    ((RHUnkPathPointSet *)&previous)->Set(waypoint->m_64, waypoint->m_66);
    RHMalignityRectangle *rectangle = new RHUnk004dab90Rectangle;
    RHMalignityArrayCalls &indices = RHPathField<RHMalignityArrayCalls>(rectangle, 0x2c);
    RHPathField<RHPathArray *>(rectangle, 0x4c) = path;
    unsigned short size = path->size();
    if (size > 1)
    {
        unsigned marked = index + 1;
        for (unsigned i = 1, remaining = size - 1; remaining != 0; ++i, --remaining)
        {
            waypoint = (*path)[i];
            ((RHUnkPathPointSet *)&current)->Set(waypoint->m_64, waypoint->m_66);
            ((RHMalignityArrayCalls *)rectangle)->FUN_004e62b0(RHPathField<void *>(rectangle, 8), 1, RHMalignitySegment(previous, current));
            RHPathField<undefined>(rectangle, 0x14) = 1;
            unsigned flag = i == marked ? 0xf000 : 0;
            indices.FUN_004e60a0(RHPathField<void *>(&indices, 8), 1, flag);
            RHPathField<undefined>(&indices, 0x14) = 1;
            previous = current;
        }
    }
    RHPathHelperNode *head = list.m_head;
    RHPathHelperNode *prev = head->m_prev;
    RHPathHelperNode *node = (RHPathHelperNode *)operator new(0x0c);
    node->m_next = head ? head : node;
    node->m_prev = prev ? prev : node;
    head->m_prev = node;
    node->m_prev->m_next = node;
    if (&node->m_data)
        node->m_data = rectangle;
    ++RHPathField<int>(this, 0x4ca4);
    RHPathField<undefined>(this, 0x4cac) = 1;
}

// Parked: temporary cleanup scheduling and coupled calls.
// FUNCTION: GAME 0x004f9170
bool RHFastFindGrid::Unk004f9170(const SBGeoPoint2D &a, const SBGeoPoint2D &b, unsigned short layer, const void *radius)
{
    const SBGeoBoundingBox2D *box = static_cast<const SBGeoBoundingBox2D *>(radius);
    bool blocked;
    {
        SBGeoVector2D vector((const SBGeoVector2D &)b);
        blocked = !((RHPathObstacleGrid *)this)->FUN_004f5750(box->FUN_006090d0(vector), layer);
    }
    if (blocked)
        return false;
    SBGeoVector2D extent((const SBGeoVector2D &)box->m_p1);
    return ((RHEngineReinforcementCalls *)this)->FUN_004f6c20(a, (SBGeoPoint2D &)b, layer, extent);
}

// Parked: container cleanup, frame layout and coupled calls.
// Parked at 0.4945: unannotated park from the asymmetric-comparator era; residual scheduling/registers.
// STUB: GAME 0x004f9260
bool RHUnkPathGeometry::Unk004f9260(const SBGeoPoint2D &a, const SBGeoPoint2D &b, unsigned short layer)
{
    RHMalignitySegment segment(SBGeoVector2D(0, 0), SBGeoVector2D(0, 0));
    SBGeoBoundingBox2D box;
    char allocator;
    RHUnk004f9260List lines(allocator);
    segment.m_0 = a;
    segment.m_8 = b;
    box.FUN_00607e30((const SBGeoSegment2D &)segment);
    ((RHMalignityGridCalls *)this)->FUN_004ed070((RHMalignityQueryList &)lines, layer, box, 2);
    unsigned short count = lines.m_count;
    for (unsigned short i = 0; i < count; ++i)
    {
        lines.FUN_005c8e40(i);
        if (RHPathField<SBGeoSegment2D>(lines.m_cur->m_data, 4).IsIntersecting((const SBGeoSegment2D &)segment))
            return false;
    }
    return true;
}

// FUNCTION: GAME 0x00550510
RHPath::~RHPath()
{
}

// FUNCTION: GAME 0x00550690
bool RHPath::TestIfPathIsFine(RHElementActor *actor)
{
    SBGeoPoint2D current;
    SBGeoPoint2D previous;
    bool fine = true;
    RHWaypoint *last = (*m_4)[0];
    unsigned short count = m_4 == 0 ? 0 : m_4->size();
    for (unsigned short i = 1; i < count; ++i)
    {
        RHWaypoint *waypoint = (*m_4)[i];
        if (waypoint->m_6c == last->m_6c && waypoint->m_68 == last->m_68)
        {
            ((RHUnkPathPointSet *)&current)->Set(waypoint->m_64, waypoint->m_66);
            ((RHUnkPathPointSet *)&previous)->Set(last->m_64, last->m_66);
            if (!((RHUnkPathGeometry *)g_unk0x6c0a9c)->Unk004f9260(previous, current, waypoint->m_6c))
            {
                SBAssert(0,
                         // STRING: GAME 0x006b143c
                         "P:\\Robin Hood\\RHpath.cpp", 267,
                         // STRING: GAME 0x006b14f0
                         "Path intersects obstacle between waypoints (%u, %u) and (%u, %u).",
                         (unsigned short)previous.m_x, (unsigned short)previous.m_y,
                         (unsigned short)current.m_x, (unsigned short)current.m_y);
                ((RHUnkPathEngine *)g_pEngine)->Unk004dab90(m_4, i - 1);
                fine = false;
            }
            else if (!g_unk0x6c0a9c->Unk004f9170(previous, current, waypoint->m_6c,
                         ((RHUnkPathActorView *)actor)->UnkRadius()))
            {
                ((RHUnkPathEngine *)g_pEngine)->Unk004dab90(m_4, i - 1);
                if (actor->RHElement::m_04 == 0x103 &&
                    g_unk0x6c0a9c->Unk004f9170(previous, current, waypoint->m_6c,
                        ((RHUnkPathEngineView *)g_pEngine)->Actor().UnkRadius()))
                {
                    SBAssert(0, "P:\\Robin Hood\\RHpath.cpp", 277,
                             // STRING: GAME 0x006b149c
                             "Path too near to obstacle (for a rider) between waypoints (%u, %u) and (%u, %u).",
                             (unsigned short)previous.m_x, (unsigned short)previous.m_y,
                             (unsigned short)current.m_x, (unsigned short)current.m_y);
                }
                else
                {
                    SBAssert(0, "P:\\Robin Hood\\RHpath.cpp", 281,
                             // STRING: GAME 0x006b1458
                             "Path too near to obstacle between waypoints (%u, %u) and (%u, %u).",
                             (unsigned short)previous.m_x, (unsigned short)previous.m_y,
                             (unsigned short)current.m_x, (unsigned short)current.m_y);
                }
                fine = false;
            }
        }
        last = waypoint;
    }
    return fine;
}

#define RH_PATH_ACCESS(value, bytes, line) \
    if (file.Access(&(value), bytes) < 0) \
    { \
        SBString *err = file.GetError(); \
        const char *reason = err->m_chars ? err->m_chars : ""; \
        SBAssert(0, "P:\\Robin Hood\\RHpath.cpp", line, "Serialize failed reason is %s", reason); \
        return false; \
    }

// FUNCTION: GAME 0x00550990
bool RHPath::SerializeStatus(SBFile &file)
{
    unsigned int count;
    unsigned short index;
    RHPathHistory value;
    // STRING: GAME 0x006b1534
    RHSerializeName(file, "RHPath::SerializeStatus");
    RH_PATH_ACCESS(m_0, 1, 319);
    RH_PATH_ACCESS(m_1, 1, 320);
    RH_PATH_ACCESS(m_2, 1, 321);
    if (file.m_bLoading)
    {
        RH_PATH_ACCESS(m_8, 2, 325);
        if (m_8 == 0xffff)
            m_4 = 0;
        else
            m_4 = g_unk0x6c0b9c->m_04[m_8];
        RH_PATH_ACCESS(count, 2, 337);
        RHPathHistoryList &list = m_c;
        list.clear();
        for (index = 0; index < (unsigned short)count; ++index)
        {
            RH_PATH_ACCESS(value.m_0, 4, 341);
            RH_PATH_ACCESS(value.m_4, 4, 342);
            ((RHUnkPathGeometry *)g_unk0x6c0a9c)->Unk004fbec0(file, value.m_8);
            RH_PATH_ACCESS(value.m_c, 2, 344);
            RH_PATH_ACCESS(value.m_10, 1, 345);
            RH_PATH_ACCESS(value.m_12, 2, 346);
            list.insert(list.end(), value);
            list.m_valid = 1;
        }
    }
    else
    {
        index = m_4 == 0 ? 0xffff : m_8;
        RH_PATH_ACCESS(index, 2, 362);
        count = m_c.size();
        RH_PATH_ACCESS(count, 2, 366);
        for (index = 0; index < (unsigned short)count; ++index)
        {
            value = m_c[index];
            RH_PATH_ACCESS(value.m_0, 4, 371);
            RH_PATH_ACCESS(value.m_4, 4, 372);
            ((RHUnkPathGeometry *)g_unk0x6c0a9c)->Unk004fbec0(file, value.m_8);
            RH_PATH_ACCESS(value.m_c, 2, 374);
            RH_PATH_ACCESS(value.m_10, 1, 375);
            RH_PATH_ACCESS(value.m_12, 2, 376);
        }
    }
    return true;
}

// FUNCTION: GAME 0x00550fd0
RHWaypoint *RHPath::LookupNextWaypoint() const
{
    if (GetWaypointCount() == 1)
        return (*m_4)[0];
    if ((unsigned char)m_0 == 0)
        return (*m_4)[1];
    if ((unsigned char)m_0 != GetWaypointCount() - 1 && m_2)
        return (*m_4)[(unsigned short)((unsigned char)m_0 + 1)];
    return (*m_4)[(unsigned short)((unsigned char)m_0 - 1)];
}

// FUNCTION: GAME 0x00551060
void RHPath::ResetHistory()
{
    if (m_4)
    {
        m_c.RHMotionAreaListStorage<RHPathHistory>::clear();
        m_c.m_valid = 1;
    }
}

RHWaypoint *EmitRHPathLookup(RHPath &path)
{
    path.ResetHistory();
    return path.LookupNextWaypoint();
}

// FUNCTION: GAME 0x005510b0
void RHPath::InitializeHistoryEntriesOnPath()
{
    SBGeoVector2D direction;
    SBGeoPoint2D current;
    SBGeoPoint2D next;
    unsigned short distance = 0;
    for (unsigned short index = 0; index < (unsigned char)m_0; ++index)
    {
        RHPathHistory history;
        RHWaypoint *waypoint = (*m_4)[index];
        history.m_0 = current.m_x = waypoint->m_64;
        history.m_4 = current.m_y = waypoint->m_66;
        history.m_8 = waypoint->m_68;
        history.m_c = waypoint->m_6c;
        history.m_12 = distance;
        waypoint = (*m_4)[(unsigned short)(index + 1)];
        ((RHUnkPathPointSet *)&next)->Set(waypoint->m_64, waypoint->m_66);
        direction = next.Unk005fc110(current);
        history.m_10 = ((RHUnk005fc3b0 *)&direction)->FUN_005fcc50(0.57357645f);
        m_c.push_back(history);
        m_c.m_valid = 1;
        distance += ((RHUnk005fc3b0 *)&direction)->Unk005fc6a0(0.57357645f);
    }
}

void EmitRHPathHistory(RHPath &path)
{
    path.InitializeHistoryEntriesOnPath();
}

#include "RHMalignityPosition.h"
#include "RHUnk00571160Position.h"

SBGeoVector2D FUN_0040ec20(const RHMalignityPosition &first, RHMalignityPosition second);

// Native inlines the cached history seek through the folded list begin/advance.
// STUB: GAME 0x005512a0
void RHPath::FUN_005512a0(RHElement *actor)
{
    SBGeoPoint2D point;
    RHUnk00571160Position position;
    actor->m_50->GetPosition(position);
    unsigned short heading = actor->m_50->m_d4;
    RHPathHistory entry = {0};
    entry.m_0 = position.x;
    entry.m_4 = position.y;
    entry.m_8 = position.area;
    entry.m_c = (unsigned short)position.layer;
    entry.m_10 = (char)heading;
    if (m_c.size() != 0)
    {
        const RHPathHistory &last = m_c.back();
        const RHMalignityPosition current = {entry.m_0, entry.m_4, entry.m_8, entry.m_c};
        const RHMalignityPosition previous = {last.m_0, last.m_4, last.m_8, last.m_c};
        SBGeoVector2D delta = FUN_0040ec20(current, previous);
        RHUnk005fc3b0 direction;
        direction.m_x = delta.m_x;
        direction.m_y = delta.m_y;
        unsigned short step = (unsigned short)direction.Unk005fc6a0(0.57357645f);
        if (step == 0)
            return;
        entry.m_12 = last.m_12 + step;
        heading = actor->m_50->m_d4;
        entry.m_10 = (char)heading;
        if (entry.m_12 > 1000)
        {
            unsigned short first = m_c.front().m_12;
            unsigned short count = m_c.size();
            for (unsigned short index = 0; index < count; ++index)
                m_c[index].m_12 -= first;
            entry.m_12 -= first;
        }
    }
    else
        entry.m_12 = 0;
    m_c.push_back(entry);
    m_c.m_valid = 1;
}

// STUB: GAME 0x00551530
void RHPath::FUN_00551530(RHMotionAreaList<RHUnk00571160Position> &positions,
                         RHMotionAreaList<unsigned short> &headings, unsigned short count,
                         const RHElement &actor)
{
    RHUnk005fc3b0 offset;
    SBGeoPoint2D origin;
    SBGeoPoint2D destination;
    SBGeoBoundingBox2D bounds;
    if (m_c.empty())
        return;

    int index = m_c.size() - 1;
    int distance = 0;
    unsigned short lastDistance = m_c.back().m_12;
    bounds = actor.m_50->Box();
    bounds.m_p0.m_x -= 3.0f;
    bounds.m_flag = true;
    bounds.m_p1.m_x += 3.0f;
    bounds.m_p0.m_y -= 3.0f;
    bounds.m_p1.m_y += 3.0f;
    RHPathHistory *entry = 0;
    RHUnk00571160Position sample;
    for (unsigned position = 0; (unsigned short)position < count; ++position)
    {
        if ((position & 1) == 0)
        {
            distance += 30;
            do
            {
                if ((short)--index < 0)
                    return;
                entry = &m_c[(short)index];
            } while ((unsigned short)(lastDistance - entry->m_12) < (unsigned short)distance);
            sample.x = entry->m_0;
            sample.y = entry->m_4;
            sample.area = entry->m_8;
            sample.layer = entry->m_c;
            if ((unsigned short)position < count - 1)
            {
                offset.Unk005fcd40((entry->m_10 + 4) & 15, 0.57357645f);
                offset.FUN_005fc4d0(20.0f);
            }
            else
                offset.Set(0.0f, 0.0f);
        }
        else
            offset.FUN_005fc4d0(-1.0f);

        origin.Set(sample.x, sample.y);
        destination = origin.Unk005fc190(offset);
        if (!g_unk0x6c0a9c->Unk004f9170(origin, destination, sample.layer, &bounds))
        {
            destination = origin.Unk005fc190(0.6f * offset);
            if (!g_unk0x6c0a9c->Unk004f9170(origin, destination, sample.layer, &bounds))
            {
                destination = origin.Unk005fc190(0.3f * offset);
                if (!g_unk0x6c0a9c->Unk004f9170(origin, destination, sample.layer, &bounds))
                    destination = origin;
            }
        }
        RHUnk00571160Position result = {destination.m_x, destination.m_y, sample.area, sample.layer};
        positions.InsertLast(result);
        headings.InsertLast((unsigned char)entry->m_10);
    }

    if ((short)--index >= 0)
        m_c.EraseThrough((short)index);
}

// FUNCTION: GAME 0x00551a70
RHWaypoint::RHWaypoint()
{
    m_74 = 0;
    m_78 = 0;
}

void EmitRHWaypointConstruction()
{
    new RHWaypoint;
}

// SYNTHETIC: GAME 0x00551af0
// RHWaypoint::`scalar deleting destructor'

// FUNCTION: GAME 0x00551b20
RHWaypoint::~RHWaypoint()
{
    if (m_74)
        operator delete(m_74);
    if (m_78)
        operator delete(m_78);
}

void EmitRHWaypointLifetime(RHWaypoint *waypoint)
{
    waypoint->RHWaypoint::~RHWaypoint();
}

// FUNCTION: GAME 0x00551bb0
unsigned int RHWaypoint::LoadDataFromFile(SBFile &file)
{
    file.Access(&m_64, 2);
    file.Access(&m_66, 2);
    ((RHUnkPathGeometry *)g_unk0x6c0a9c)->Unk004fbec0(file, m_68);
    file.Access(&m_6c, 2);
    file.Access(&m_6e, 1);
    file.Access(&m_70, 2);
    unsigned int size = 11;
    if (m_70 > 0)
    {
        if (m_6e)
        {
            m_78 = new char[m_70 + 1];
            file.Access(m_78, m_70);
            m_78[m_70] = 0;
            size += m_70;
            if (g_unk0x6c0691)
            {
                if (!((RHUnkSectorScript *)this)->Unk00639a30(m_78))
                    SBAssert(1, "P:\\Robin Hood\\RHpath.cpp", 819,
                             // STRING: GAME 0x006b154c
                             "Structural error in RHD, a Waypoint has got a script reference that does not exist !");
                m_0 = this;
                Unk00408660();
            }
        }
        else
        {
            m_74 = new char[m_70];
            file.Access(m_74, m_70);
            size += m_70;
        }
    }
    return size;
}

// TEMPLATE: GAME 0x0057c9c0 FOLDED
// ??Eiterator@?$list@URHPathHistory@@V?$allocator@URHPathHistory@@@std@@@std@@QAE?AV012@H@Z

void RHPath::Emit(SBFile &file, RHElementActor *actor)
{
    TestIfPathIsFine(actor);
    SerializeStatus(file);
}

void RHWaypoint::Emit(SBFile &file)
{
    LoadDataFromFile(file);
}
