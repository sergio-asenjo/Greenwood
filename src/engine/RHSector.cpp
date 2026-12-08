#include "RHSector.h"
#include "RHElementActorPC.h"
#include "RHSpriteCore.h"
#include "RHFastFindArcheryArray.h"
#include "RHFastFindGridCore.h"

DECOMP_SIZE_ASSERT(RHFastFindArcheryArray, 0x20)

// FUNCTION: GAME 0x00423ef0
RHFastFindArcheryArray::~RHFastFindArcheryArray()
{
    int count = size();
    for (int i = 0; i < count; ++i)
        delete (*this)[i];
    erase(begin(), end());
}
#include "RHEngine.h"
#include "VMCore.h"
#include "SBFilePosition.h"
#include <stddef.h>

extern RHEngine *g_pEngine;

DECOMP_SIZE_ASSERT(RHSector, 0x58)
DECOMP_SIZE_ASSERT(RHUnk00522540, 0x1c)
DECOMP_SIZE_ASSERT(RHUnkSectorPoints, 0x2c)
DECOMP_SIZE_ASSERT(RHSectorArchery, 0x84)
DECOMP_SIZE_ASSERT(RHSectorScript, 0xf8)
DECOMP_SIZE_ASSERT(RHSectorLift, 0x108)
DECOMP_SIZE_ASSERT(RHUnk0057d440, 0x5c)
DECOMP_SIZE_ASSERT(RHSectorDoor, 0x5c)
DECOMP_SIZE_ASSERT(RHSectorBuilding, 0x11c)
DECOMP_SIZE_ASSERT(RHUnk0057d490, 0xf0)
DECOMP_SIZE_ASSERT(RHMotionAreaList<void *>, 0x24)
DECOMP_SIZE_ASSERT(RHMotionAreaList<bool>, 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0057d490, m_gates) == 0x5c)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0057d490, m_sides) == 0x80)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0057d490, m_areas) == 0xa4)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0057d490, m_c8) == 0xc8)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0057d490, m_ec) == 0xec)
DECOMP_STATIC_ASSERT(offsetof(RHSectorLift, m_f0) == 0xf0)
DECOMP_STATIC_ASSERT(offsetof(RHSectorLiftArray, m_dirty) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHUnkSectorLiftGrid, m_4080) == 0x4080)
DECOMP_SIZE_ASSERT(RHBuildingActorList, 0x24)

#include "VMCore.h"
#include "RHFastFindUniqueList.h"

// TEMPLATE: GAME 0x00486190
// ?_Destroy@std@@YAXPAVSBGeoPoint2D@@@Z

// GLOBAL: GAME 0x6c100c
RHElementActor *g_unk0x6c100c;

// GLOBAL: GAME 0x6c0a9c
RHFastFindGrid *g_unk0x6c0a9c;


// GLOBAL: GAME 0x6c0691
char g_unk0x6c0691;

// GLOBAL: GAME 0x006c1016
unsigned short g_unk0x006c1016;

inline void *RHUnkSectorLookup(unsigned short sector)
{
    if (sector == 0xffff)
        return g_unk0x6c0a9c->m_4184;
    return g_unk0x6c0a9c->m_sectors[sector];
}

// TEMPLATE: GAME 0x0044e8b0 FOLDED
// ?erase@?$list@PAVRHElementActor@@V?$allocator@PAVRHElementActor@@@std@@@std@@QAE?AViterator@12@V312@0@Z

// FUNCTION: GAME 0x00408900
int RHUnkSectorScriptRef::Unk00408900()
{
    ((VMCore *)m_0)->FUN_00639300(&std::string("Initialize"));
    int value;
    ((VMCore *)m_0)->FUN_00639360(value);
    return value;
}

// FUNCTION: GAME 0x004089f0
int RHUnkSectorScriptRef::Unk004089f0(RHElementActor *actor)
{
    ((VMCore *)m_0)->FUN_006392e0(&actor, 4);
    // STRING: GAME 0x006a6cf4
    ((VMCore *)m_0)->FUN_00639300(&std::string("EnterZone"));
    int value;
    ((VMCore *)m_0)->FUN_00639360(value);
    return value;
}

// FUNCTION: GAME 0x00408af0
int RHUnkSectorScriptRef::Unk00408af0(RHElementActor *actor)
{
    ((VMCore *)m_0)->FUN_006392e0(&actor, 4);
    // STRING: GAME 0x006a6d00
    ((VMCore *)m_0)->FUN_00639300(&std::string("ExitZone"));
    int value;
    ((VMCore *)m_0)->FUN_00639360(value);
    return value;
}

// TEMPLATE: GAME 0x0046eb30 FOLDED
// ?erase@RHUnk0046eb30@@QAE?AURHScriptIter@@U2@@Z
RHScriptIter RHUnk0046eb30::erase(RHScriptIter position)
{
    RHScriptIter erased = position;
    position.node = position.node->next;
    RHScriptNode *node = erased.node;
    node->prev->next = node->next;
    node->next->prev = node->prev;
    operator delete(node);
    --count;
    return position;
}

// FUNCTION: GAME 0x00522540
RHUnk00522540::RHUnk00522540()
{
    m_18 = 0;
}

// FUNCTION: GAME 0x00522580
RHUnk00522540::~RHUnk00522540()
{
}

// FUNCTION: GAME 0x005225a0
void RHUnk00522540::Unk005225a0(SBFile &file)
{
    unsigned short x, y, sector, scratch, value;
    undefined flag;
    file.Access(&x, 2);
    file.Access(&y, 2);
    file.Access(&sector, 2);
    file.Access(&scratch, 2);
    file.Access(&flag, 1);
    file.Access(&value, 2);
    m_x = x;
    m_y = y;
    m_10 = RHUnkSectorLookup(sector);
    m_c = *(unsigned short *)((char *)m_10 + 0x36);
    m_14 = flag;
    m_16 = value;
}

// FUNCTION: GAME 0x00522680
bool RHUnk00522540::FUN_00522680(SBFile &file)
{
    return g_pEngine->FUN_004c3d90(file, m_18);
}

// FUNCTION: GAME 0x0057ca80
RHSector::RHSector()
{
    m_30 = 0;
    m_38 = g_unk0x006c1016++;
    m_34 = true;
    m_36 = 0xffff;
}

// SYNTHETIC: GAME 0x0057caf0
// RHSector::`scalar deleting destructor'

// SYNTHETIC: GAME 0x0057cb10
// RHUnkSectorPoints::~RHUnkSectorPoints

// FUNCTION: GAME 0x0057cbd0
RHSector::~RHSector()
{
}

// FUNCTION: GAME 0x0057ccd0
RHSector::RHSector(int type)
{
    m_38 = g_unk0x006c1016++;
    m_30 = type;
    m_34 = true;
    m_36 = 0xffff;
}

class RHUnk0057c920List
{
public:
    RHUnk0057c920List *m_next;
    RHUnk0057c920List *m_prev;
    char m_08[0x10];
};

class RHUnk0057c920
{
public:
    RHUnk0057c920();
    char m_0;
    char m_1[3];
    RHUnk0057c920List *m_4;
    int m_8;
    char m_c[4];
    bool m_10;
};

// FUNCTION: GAME 0x0057c920
RHUnk0057c920::RHUnk0057c920()
{
    char value;
    m_0 = value;
    RHUnk0057c920List *list = new RHUnk0057c920List;
    list->m_next = list;
    list->m_prev = list;
    m_4 = list;
    m_8 = 0;
    m_10 = 1;
}

// TEMPLATE: GAME 0x0057c9c0 FOLDED
// ??Eiterator@?$list@URHTextChunk@@V?$allocator@URHTextChunk@@@std@@@std@@QAE?AV012@H@Z

// TEMPLATE: GAME 0x0057c9c0 FOLDED
// ??Eiterator@?$list@PAVRHPlayerProfile@@V?$allocator@PAVRHPlayerProfile@@@std@@@std@@QAE?AV012@H@Z

// FUNCTION: GAME 0x0057cd60
int RHSector::Unk0057cd60(SBFile &file, bool mode)
{
    SBGeoPoint2D point;
    int start = ((ToolboxPositionFile *)&file)->FUN_005f5440();
    short width = g_unk0x6c0a9c->Width() << 6;
    short height = g_unk0x6c0a9c->Height() << 6;
    short x, y;
    undefined flag;
    unsigned short count;
    file.Access(&flag, 1);
    file.Access(&count, 2);
    for (unsigned short i = 0; i < count; ++i)
    {
        file.Access(&x, 2);
        file.Access(&y, 2);
        if (mode)
        {
            if (x < 0)
                x = 0;
            else if (x > width)
                x = width;
            if (y < 0)
                y = 0;
            else if (y > height)
                y = height;
        }
        point.Set((float)x, (float)y);
        FUN_0060ce90(point, i);
        m_3c.Unk00607dc0(point);
    }
    file.Access(&flag, 1);
    FUN_0060c2e0();
    return ((ToolboxPositionFile *)&file)->FUN_005f5440() - start;
}

#include "SBGeoVector2D.h"
#include "SBGeoIntersection2D.h"
#include "SBDrawManagerCore.h"

DECOMP_SIZE_ASSERT(SBGeoVector2D, 0x08)
DECOMP_SIZE_ASSERT(SBGeoSegment2D, 0x10)
DECOMP_SIZE_ASSERT(RHUnk0060fbf0, 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHSector, m_24) == 0x28)
DECOMP_STATIC_ASSERT(offsetof(RHSector, m_30) == 0x30)
DECOMP_STATIC_ASSERT(offsetof(RHSector, m_3c) == 0x3c)

// FUNCTION: GAME 0x0057cee0
void RHSector::FUN_0057cee0(SBDrawManager *draw, unsigned long surface, const SBGeoBoundingBox2D &box, float scale, unsigned short color)
{
    SBGeoVector2D offset;
    SBGeoPoint2D previous;
    SBGeoPoint2D current;
    SBGeoPoint2D first;
    SBGeoPoint2D second;
    SBGeoSegment2D segment(SBGeoPoint2D(0, 0), SBGeoPoint2D(0, 0));
    RHUnk0060fbf0 clipped;
    offset = box.Min();
    RHUnkSectorPoints &points = *(RHUnkSectorPoints *)((char *)this + 4);
    unsigned short count = (unsigned short)points.Unk0060ce80();
    previous = points.Unk0060cef0(count - 1);
    if (count > 0)
    {
        unsigned index = 0;
        unsigned remaining = count;
        do
        {
            current = points.Unk0060cef0(index);
            segment.First() = previous;
            segment.Second() = current;
            clipped.FUN_0060fca0(box.FUN_006093f0(segment.Line()));
            if (clipped.FUN_0063b9a0() == 4)
            {
                segment = *(SBGeoSegment2D *)clipped.FUN_0053bf20();
                first = segment.First().FUN_005fc200(offset);
                second = segment.Second().FUN_005fc200(offset);
                if (scale != 1.0f)
                {
                    first.m_x *= scale;
                    first.m_y *= scale;
                    second.m_x *= scale;
                    second.m_y *= scale;
                }
                draw->FUN_005ecbd0(surface, first, second, color);
            }
            previous = current;
            ++index;
        } while (--remaining);
    }
}

#include "RHDrawManagerCore.h"
#include "RHUnk0060bd40.h"

// STUB: GAME 0x0057d260
void RHSector::DisplayAlpha(unsigned long color, unsigned long alpha, bool mode)
{
    if (static_cast<unsigned short>(Unk0060ce80()) > 2 && m_34)
    {
        RHUnk0060bd40 polygon(*static_cast<RHUnkSectorPoints *>(this));
        RHDrawManager::mpDrawManager->DrawAlphaConstantPolygon(polygon, color, alpha, mode);
    }
}

// FUNCTION: GAME 0x0057d390
void RHSector::FUN_0057d390(void *, unsigned long, const SBGeoBoundingBox2D &, float, unsigned short)
{
}

// FUNCTION: GAME 0x0057d3a0
RHUnk0057d3a0::RHUnk0057d3a0()
{
    m_30 = 0x20;
}

// FUNCTION: GAME 0x0057d3f0
RHUnk0057d3f0::RHUnk0057d3f0()
{
    m_30 = 4;
}

// FUNCTION: GAME 0x0057d440
RHUnk0057d440::RHUnk0057d440()
{
    m_30 = 0x400;
}

// FUNCTION: GAME 0x0057d760
void RHUnk0057d490::FUN_0057d760(void *gate, bool side)
{
    ((RHMotionAreaList<void *> *)((char *)this + 0x5c))->InsertLast(gate);
    ((RHMotionAreaList<bool> *)((char *)this + 0x80))->InsertLast(side);
}

#include "RHBonusProjection.h"
#include "RHElementAreaShape.h"

DECOMP_STATIC_ASSERT(offsetof(RHBonusProjection, m_box) + offsetof(RHUnk005dfd00, m_14) == 0x20)
DECOMP_STATIC_ASSERT(offsetof(RHBonusProjection, m_otherBounds) == 0x38)
DECOMP_STATIC_ASSERT(offsetof(RHBonusProjection, m_motionArea) == 0x194)

// STUB: GAME 0x0057d800
RHBonusProjection *RHUnk0057d490::FUN_0057d800(const SBGeoPoint2D &point)
{
    unsigned count = m_areas.size();
    RHMotionAreaList<RHBonusProjection *> candidates;
    RHBonusProjection *projection;
    if ((unsigned short)count == 1)
    {
        typedef std::list<void *> List;
        List::iterator (List::*begin)() = &List::begin;
        projection = (RHBonusProjection *)*(m_areas.*begin)();
        if (projection->Inside(point) &&
            (projection->m_motionArea ? (RHElementAreaShape *)((char *)projection->m_motionArea + 4) : 0)->FUN_0060c660(point))
            return projection;
        return 0;
    }
    if ((unsigned short)count > 0)
    {
        unsigned index = 0;
        unsigned remaining = (unsigned short)count;
        do
        {
            RHMotionAreaList<void *> &areas = m_areas;
            areas.GoTo(index);
            projection = (RHBonusProjection *)areas.Current();
            if (projection->Inside(point))
                candidates.InsertLast(projection);
            ++index;
        } while (--remaining);
    }
    if (candidates.size() == 0)
        return 0;
    if (candidates.size() == 1)
    {
        projection = *candidates.begin();
        if (projection->Inside(point) &&
            (projection->m_motionArea ? (RHElementAreaShape *)((char *)projection->m_motionArea + 4) : 0)->FUN_0060c660(point))
            return projection;
        return 0;
    }
    unsigned remaining = candidates.size();
    for (unsigned short index = 0; index < (unsigned short)remaining; ++index)
    {
        candidates.GoTo(index);
        projection = candidates.Current();
        if (!(projection->m_motionArea ? (RHElementAreaShape *)((char *)projection->m_motionArea + 4) : 0)->FUN_0060c660(point))
        {
            candidates.GoTo(index);
            candidates.erase(candidates.Cursor());
            candidates.m_dirty = true;
            --index;
            remaining += 0xffff;
        }
    }
    if ((unsigned short)candidates.size() > 0)
    {
        if ((unsigned short)candidates.size() == 1)
        {
            candidates.GoTo(0);
            return candidates.Current();
        }
        RHBonusProjection *best = 0;
        float maximum = 0;
        count = candidates.size();
        if ((unsigned short)count > 0)
        {
            unsigned index = 0;
            unsigned left = (unsigned short)count;
            do
            {
                candidates.GoTo(index);
                projection = candidates.Current();
                float height = projection->m_box.m_14;
                if (height > maximum)
                {
                    best = projection;
                    maximum = height;
                }
                ++index;
            } while (--left);
        }
        return best;
    }
    return 0;
}

// FUNCTION: GAME 0x0057dc20
void RHUnk0057d490::FUN_0057d390(void *, unsigned long, const SBGeoBoundingBox2D &, float, unsigned short)
{
    int count = *(int *)((char *)this + 0x64);
    if ((unsigned short)count > 0)
    {
        unsigned index = 0;
        unsigned remaining = (unsigned short)count;
        RHSectorActorList &gates = *(RHSectorActorList *)((char *)this + 0x5c);
        do
        {
            gates.Unk005c8e40(index);
            RHElementActor *gate = gates.CurrentValue();
            if (gate->RHElement::m_04 == 1)
            {
                RHSector *sector = *(RHSector **)((char *)gate + 0xac);
                if (sector && *((char *)*(void **)((char *)sector + 0x58) + 8))
                    sector->DisplayAlpha(0x60d0, 0x60, false);
            }
            ++index;
        } while (--remaining);
    }
}

// FUNCTION: GAME 0x0057e4d0
RHSectorBuilding::RHSectorBuilding()
{
    *(int *)((char *)this + 0x30) = 0x2003;
    m_f0 = 0xffff;
}

// SYNTHETIC: GAME 0x0057e560
// RHSectorBuilding::`scalar deleting destructor'

// FUNCTION: GAME 0x0057e580
RHSectorBuilding::~RHSectorBuilding()
{
}

// TEMPLATE: GAME 0x005008e0 FOLDED
// ?_Destroy@?$vector@PAVRHUnk0051aa00@@V?$allocator@PAVRHUnk0051aa00@@@std@@@std@@IAEXPAPAVRHUnk0051aa00@@0@Z

__forceinline void RHSectorLiftArray::InsertBuildingDoor(iterator position, unsigned count, RHUnk0051aa00 *const &value)
{
    typedef RHUnk0051aa00 *Door;
    typedef std::vector<Door> Vector;
    Door *(Vector::*copy)(const Door *, const Door *, Door *) = &RHSectorLiftArray::_Ucopy;
    void (Vector::*fill)(Door *, unsigned, const Door &) = &RHSectorLiftArray::_Ufill;
    void (Vector::*destroy)(Door *, Door *) = &RHSectorLiftArray::_Destroy;
    void (*construct)(Door *, const Door &) = &std::_Construct;
    if ((unsigned)(_End - _Last) < count)
    {
        unsigned growth = count < size() ? size() : count;
        int capacity = size() + growth;
        Door *storage = std::_Allocate(capacity, (Door *)0);
        Door *destination = storage;
        for (Door *source = _First; source != position; ++source, ++destination)
            construct(destination, *source);
        (this->*fill)(destination, count, value);
        (this->*copy)(position, _Last, destination + count);
        (this->*destroy)(_First, _Last);
        allocator.deallocate(_First, _End - _First);
        _End = storage + capacity;
        _Last = storage + size() + count;
        _First = storage;
    }
    else if ((unsigned)(_Last - position) < count)
    {
        (this->*copy)(position, _Last, position + count);
        (this->*fill)(_Last, count - (_Last - position), value);
        Door *last = _Last;
        for (Door *destination = position; destination != last; ++destination)
            *destination = value;
        _Last += count;
    }
    else if (count)
    {
        (this->*copy)(_Last - count, _Last, _Last);
        std::copy_backward(position, _Last - count, _Last);
        Door *last = position + count;
        for (Door *destination = position; destination != last; ++destination)
            *destination = value;
        _Last += count;
    }
    m_dirty = 1;
}

// FUNCTION: GAME 0x0057e710
int RHSectorBuilding::FUN_0057e710(SBFile &file, RHUnkSectorLiftGrid *grid)
{
    int start = ((ToolboxPositionFile *)&file)->FUN_005f5440();
    unsigned short count;
    file.Access(&count, 2);
    for (unsigned i = 0; (unsigned short)i < count; ++i)
    {
        RHUnk0051aa00 *door = new RHUnk0051aa00;
        door->Unk0051b2a0(file, this);
        RHSectorLiftArray &doors = grid->m_4080;
        RHUnk0051aa00 *value = door;
        doors.InsertBuildingDoor(doors.end(), 1, value);
    }
    return ((ToolboxPositionFile *)&file)->FUN_005f5440() - start;
}

// FUNCTION: GAME 0x0057eb80
void RHSectorBuilding::FUN_0057d390(void *, unsigned long, const SBGeoBoundingBox2D &, float, unsigned short)
{
    unsigned count = ((RHSectorActorList *)((char *)this + 0x5c))->m_count;
    for (unsigned index = 0; index < count; ++index)
    {
        RHSectorActorList &gates = *(RHSectorActorList *)((char *)this + 0x5c);
        gates.Unk005c8e40(index);
        RHSector *sector = *(RHSector **)((char *)gates.CurrentValue() + 0xac);
        if (sector && *((char *)*(void **)((char *)sector + 0x58) + 8))
            sector->DisplayAlpha(0x60d0, 0x60, false);
    }
}

class RHSectorOccupantVisibility
{
public:
    virtual void V00() = 0;
    virtual void V04() = 0;
    virtual void V08() = 0;
    virtual void V0c() = 0;
    virtual void V10() = 0;
    virtual void V14() = 0;
    virtual void V18() = 0;
    virtual void V1c() = 0;
    virtual void V20() = 0;
    virtual void V24() = 0;
    virtual void V28() = 0;
    virtual void V2c() = 0;
    virtual void V30() = 0;
    virtual void V34() = 0;
    virtual void V38() = 0;
    virtual void V3c() = 0;
    virtual void V40() = 0;
    virtual void V44() = 0;
    virtual bool V48() = 0;
};

// FUNCTION: GAME 0x0057ebd0
void RHSectorBuilding::Enter(RHElementActor *actor)
{
    RHSectorActorList &occupants = *(RHSectorActorList *)&m_occupants;
    occupants.insert(RHSectorActorIter(occupants.m_head), actor);
    occupants.m_valid = 1;
    *((char *)actor + 0x12) = 0;
    if ((actor->RHElement::m_04 & 0xf) == 0xc)
    {
        if (static_cast<RHElementActorPC *>(actor)->m_5cc)
            Enter(static_cast<RHElementActorPC *>(actor)->m_5cc);
        int count = *(int *)((char *)this + 0xfc);
        if ((unsigned short)count > 0)
        {
            unsigned index = 0;
            unsigned remaining = (unsigned short)count;
            do
            {
                occupants.Unk005c8e40(index);
                RHElementActor *occupant = occupants.CurrentValue();
                if ((occupant->RHElement::m_04 & 7) == 4 &&
                    (((RHSectorOccupantVisibility *)occupant)->V48() || *((char *)occupant + 0x1ce)) &&
                    *(int *)((char *)occupant + 0x254) == 0)
                    *((char *)occupant + 0x12) = 1;
                ++index;
            } while (--remaining != 0);
        }
    }
}

// Parked: erase hidden-result registers and the later occupant-scan register/receiver lifetimes differ.
// STUB: GAME 0x0057ec80
void RHSectorBuilding::Leave(RHElementActor *actor)
{
    int count = *(int *)((char *)this + 0xfc);
    for (unsigned short index = 0; index < (unsigned short)count; ++index)
    {
        RHSectorActorList &occupants = *(RHSectorActorList *)&m_occupants;
        occupants.Unk005c8e40(index);
        if (occupants.CurrentValue() == actor)
        {
            occupants.Unk005c8e40(index);
            RHSectorActorIter position = occupants.Current();
            occupants.erase(position);
            occupants.m_valid = 1;
            break;
        }
    }
    *((char *)actor + 0x12) = 1;
    if ((actor->RHElement::m_04 & 0xf) == 0xc)
    {
        if (static_cast<RHElementActorPC *>(actor)->m_5cc)
            Leave(static_cast<RHElementActorPC *>(actor)->m_5cc);
        int insideCount = *(int *)((char *)this + 0xfc);
        for (unsigned short index = 0; index < (unsigned short)insideCount; ++index)
        {
            RHSectorActorList &occupants = *(RHSectorActorList *)&m_occupants;
            occupants.Unk005c8e40(index);
            if ((occupants.CurrentValue()->RHElement::m_04 & 0xf) == 0xc)
                return;
        }
        if ((unsigned short)insideCount > 0)
        {
            unsigned index = 0;
            unsigned remaining = (unsigned short)insideCount;
            do
            {
                RHSectorActorList &occupants = *(RHSectorActorList *)&m_occupants;
                occupants.Unk005c8e40(index);
                RHElementActor *occupant = occupants.CurrentValue();
                if (*((char *)occupant + 0x12))
                    *((char *)occupant + 0x12) = 0;
                ++index;
            } while (--remaining != 0);
        }
    }
}

// FUNCTION: GAME 0x0057ed80
RHSectorDoor::RHSectorDoor()
{
    m_30 = 0x1040;
}

// FUNCTION: GAME 0x0057dc80
RHSectorLift::RHSectorLift()
{
    m_f4 = 0;
    m_f6 = 0;
    m_f9 = 0;
    m_f8 = 0;
    m_fc = 0;
    m_30 = 0x203;
}


// FUNCTION: GAME 0x0057dcf0
int RHSectorLift::FUN_0057dcf0(int animation)
{
    switch (m_f0)
    {
    case 0:
        return animation == 10 ? 294 : 6;
    case 1:
        return animation == 10 ? 10 : 7;
    case 2:
        if (animation != 10)
            return animation == 143 ? 228 : 35;
        return 296;
    case 3:
        return animation == 10 ? 298 : 20;
    }
    return 7;
}

// FUNCTION: GAME 0x0057dd90
int RHSectorLift::FUN_0057dd90(int animation)
{
    switch (m_f0)
    {
    case 0:
        return animation == 10 ? 294 : 6;
    case 1:
        return animation == 10 ? 10 : 7;
    case 2:
        if (animation != 10)
            return animation == 143 ? 231 : 38;
        return 297;
    case 3:
        return animation == 10 ? 299 : 21;
    }
    return 7;
}

#include "RHScriptEngineCalls.h"

// FUNCTION: GAME 0x0057de30
bool RHSectorLift::FUN_0057de30(RHElementActor *actor)
{
    switch (m_f0)
    {
    case 1:
        if ((actor->RHElement::m_04 & 7) == 0)
        {
            int remaining = *(int *)((char *)actor + 0x1d0);
            if (--remaining != 0)
                return false;
        }
        break;
    case 2:
    {
        unsigned int flags = actor->RHElement::m_04;
        unsigned int mask = 7;
        return (flags & mask) == 4 && (flags & 0x1f) != (flags & mask);
    }
    case 3:
        return (unsigned int)((actor->RHElement::m_04 & 0xf) == 12 &&
            static_cast<RHElementActorPC *>(actor)->HasContextualAction(21));
    }
    return true;
}

// FUNCTION: GAME 0x0057dea0
void RHSectorGateCalls::FUN_0057dea0(RHElementActor *, bool)
{
    m_b4 = true;
}

// FUNCTION: GAME 0x0057deb0
bool RHSectorGateCalls::FUN_0057deb0(RHElementActor *, bool)
{
    return false;
}

// FUNCTION: GAME 0x0057dec0
bool RHSectorLift::FUN_0057dec0()
{
    if (m_fc)
    {
        --m_fc;
        return false;
    }
    return m_f4 == 0 || m_f9 == 1;
}

// FUNCTION: GAME 0x0057def0
bool RHSectorLift::FUN_0057def0()
{
    if (m_fc)
    {
        --m_fc;
        return false;
    }
    return m_f4 == 0 || m_f8 == 1;
}

#include "RHActorAreaCalls.h"

// FUNCTION: GAME 0x0057df20
void RHActorAreaCalls::FUN_0057df20(RHElementActor *actor, bool mode)
{
    RHSectorLift &lift = *(RHSectorLift *)this;
    if (mode)
    {
        ++lift.m_f4;
        if ((actor->RHElement::m_04 & 0xf) == 12)
            ++lift.m_f6;
        lift.m_f9 = 1;
        lift.m_fc = 100;
    }
    else
    {
        short count = --lift.m_f4;
        if ((actor->RHElement::m_04 & 0xf) == 12)
        {
            --lift.m_f6;
            if (lift.m_f6 < 0)
                lift.m_f6 = 0;
        }
        if (count <= 0)
        {
            lift.m_f4 = 0;
            lift.m_fc = 0;
            lift.m_f9 = 0;
            lift.m_f8 = 0;
        }
    }
}

// FUNCTION: GAME 0x0057dfc0
void RHActorAreaCalls::FUN_0057dfc0(RHElementActor *actor, bool mode)
{
    RHSectorLift &lift = *(RHSectorLift *)this;
    if (mode)
    {
        ++lift.m_f4;
        if ((actor->RHElement::m_04 & 0xf) == 12)
            ++lift.m_f6;
        lift.m_f8 = 1;
        lift.m_fc = 80;
    }
    else
    {
        short count = --lift.m_f4;
        if ((actor->RHElement::m_04 & 0xf) == 12)
        {
            --lift.m_f6;
            if (lift.m_f6 < 0)
                lift.m_f6 = 0;
        }
        if (count <= 0)
        {
            lift.m_f4 = 0;
            lift.m_fc = 0;
            lift.m_f9 = 0;
            lift.m_f8 = 0;
        }
    }
}

// FUNCTION: GAME 0x0057e060
int RHSectorLift::Unk0057e060(SBFile &file, RHUnkSectorLiftGrid *grid)
{
    int start = ((ToolboxPositionFile *)&file)->FUN_005f5440();
    unsigned char type;
    file.Access(&type, 1);
    m_f0 = type;
    if (m_f0 == 0)
    {
        SBAssert(0, "P:\\Robin Hood\\RHsector.cpp", 0x5c5,
                 // STRING: GAME 0x6b7224
                 "DIE EU-GESUNDHEITSMINISTER WARNEN : default lifts are no longer supported, please use a simple motion area with \"square\"-doors !");
        m_f0 = 1;
    }
    RHUnk0057d440 *sector = new RHUnk0057d440;
    sector->Unk0057cd60(file, false);
    sector->m_30 = 0x440;
    sector->m_58 = this;
    float minimum = 3.4028234663852886e38f;
    float maximum = -3.4028234663852886e38f;
    unsigned short count;
    file.Access(&count, 2);
    m_104 = 0;
    m_100 = 0;
    for (unsigned i = 0; (unsigned short)i < count; ++i)
    {
        RHUnk0051aa00 *gate = new RHUnk0051aa00;
        gate->Unk0051b2a0(file, 0);
        if (gate->m_18.m_y > maximum)
        {
            maximum = gate->m_18.m_y;
            m_100 = gate;
        }
        if (gate->m_18.m_y < minimum)
        {
            minimum = gate->m_18.m_y;
            m_104 = gate;
        }
        RHSectorLiftArray &gates = grid->m_4080;
        RHUnk0051aa00 *value = gate;
        gates.InsertBuildingDoor(gates.end(), 1, value);
    }
    file.Access(&m_fa, 2);
    return ((ToolboxPositionFile *)&file)->FUN_005f5440() - start;
}

// FUNCTION: GAME 0x0057e390
bool RHSectorLift::Serialize(SBFile &file)
{
    // STRING: GAME 0x6b72a8
    RHSerializeName(file, "RHSectorLift");
    if (file.Access(&m_f6, 2) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0,
                 // STRING: GAME 0x6b7208
                 "P:\\Robin Hood\\RHsector.cpp",
                 0x61e, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(&m_f4, 2) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHsector.cpp", 0x61f, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(&m_f8, 1) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHsector.cpp", 0x620, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(&m_f9, 1) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHsector.cpp", 0x621, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(&m_fc, 4) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHsector.cpp", 0x622, "Serialize failed reason is %s", reason);
        return false;
    }
    return true;
}

// FUNCTION: GAME 0x0057e970
bool RHSectorBuilding::Serialize(SBFile &file)
{
    // STRING: GAME 0x006b72b8
    RHSerializeName(file, "RHSectorBuilding");
    unsigned count;
    RHElementActor *actor;
    if (!file.m_bLoading)
    {
        count = ((RHSectorActorList *)&m_occupants)->m_count;
        if (file.Access(&count, 2) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, "P:\\Robin Hood\\RHsector.cpp", 0x6bb, "Serialize failed reason is %s", reason);
            return false;
        }
        for (unsigned short i = 0; i < (unsigned short)count; ++i)
        {
            RHSectorActorList &list = *(RHSectorActorList *)&m_occupants;
            list.Unk005c8e40(i);
            actor = list.CurrentValue();
            if (!g_pEngine->FUN_004c3af0(file, (void *&)actor))
                return false;
        }
    }
    else
    {
        RHSectorActorList &list = *(RHSectorActorList *)&m_occupants;
        {
            typedef std::list<RHElementActor *>::iterator Iterator;
            typedef Iterator (Iterator::*Increment)(int);
            typedef Iterator (RHUnk0046eb30::*Erase)(Iterator);
            typedef RHProfilePointerList::iterator Native;
            Native (Native::*advance)(int) = &Native::operator++;
            Increment increment = (Increment)advance;
            Iterator last = ((std::list<RHElementActor *> *)&list)->end();
            Iterator first = ((std::list<RHElementActor *> *)&list)->begin();
            while (first != last)
                (((RHUnk0046eb30 *)&list)->*(Erase)&RHUnk0046eb30::erase)((first.*increment)(0));
        }
        list.m_valid = 1;
        if (file.Access(&count, 2) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, "P:\\Robin Hood\\RHsector.cpp", 0x6ca, "Serialize failed reason is %s", reason);
            return false;
        }
        for (unsigned short i = 0; i < (unsigned short)count; ++i)
        {
            if (!g_pEngine->FUN_004c3af0(file, (void *&)actor))
                return false;
            ((std::list<RHElementActor *> *)&list)->push_back(actor);
            list.m_valid = 1;
        }
    }
    if (file.Access(&m_118, 1) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHsector.cpp", 0x6d8, "Serialize failed reason is %s", reason);
        return false;
    }
    return true;
}

// FUNCTION: GAME 0x0057edd0
bool RHSectorDoor::Serialize(SBFile &file)
{
    // STRING: GAME 0x6b72cc
    RHSerializeName(file, "RHSectorDoor");
    if (file.Access(&m_34, 1) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHsector.cpp", 0x7e6, "Serialize failed reason is %s", reason);
        return false;
    }
    return true;
}

// TEMPLATE: GAME 0x004582d0 FOLDED
// ?insert@?$vector@PAVRHUnk00522540@@V?$allocator@PAVRHUnk00522540@@@std@@@std@@QAEXPAPAVRHUnk00522540@@IABQAV3@@Z

// FUNCTION: GAME 0x0057f360
void RHSectorArchery::InitializeFromMissionStream(SBFile &file)
{
    unsigned sector;
    file.Access(&sector, 2);
    *(void *volatile *)&m_78 = RHUnkSectorLookup((unsigned short)sector);
    unsigned short scratch;
    file.Access(&scratch, 2);
    RHSector::Unk0057cd60(file, false);
    unsigned count;
    file.Access(&count, 2);
    m_58.Resize((unsigned short)count);
    m_7c = 0xffff;
    m_80 = 0;
    for (unsigned short i = 0; i < (unsigned short)count; ++i)
    {
        RHUnk00522540 *point = new RHUnk00522540;
        point->Unk005225a0(file);
        m_58[i] = point;
        if (point->m_14)
        {
            if (m_7c == 0xffff)
                m_7c = i;
            ++m_80;
            m_7e = i;
            if (i == 0 || i == (unsigned short)count - 1)
                SBAssert(1, "P:\\Robin Hood\\RHsector.cpp", 0x8e4,
                         // STRING: GAME 0x6b72dc
                         "Archery path with shooting point at end detected - this is not allowed!");
        }
    }
}

// FUNCTION: GAME 0x0057ee90
RHUnk0057ee90::RHUnk0057ee90()
{
    m_30 = 0x4000;
}

// SYNTHETIC: GAME 0x0057eef0
// RHUnk0057ee90::`scalar deleting destructor'

// FUNCTION: GAME 0x0057ef10
RHUnk0057ee90::~RHUnk0057ee90()
{
}

#include "RHElementGrid.h"
#include "RHUnk005fc3b0.h"
#include "RHSectorObstacle.h"
#include "RHUnk005a3450.h"

// STUB: GAME 0x0057ef70
void RHUnk0057ee90::FUN_0057ef70()
{
    unsigned short count = (unsigned short)Unk0060ce80();
    SBListUnique<RHSector *> areas((std::allocator<RHSector *>()));
    RHFastFindGrid *grid = g_unk0x6c0a9c;
    m_5c.Set(0.0f, 0.0f);
    for (unsigned short pointIndex = 0; pointIndex < count; ++pointIndex)
    {
        m_5c.FUN_005fc1e0(SBGeoVector2D(Unk0060cef0(pointIndex)));
    }
    float inverse = 1.0f / (float)count;
    volatile float &storedX = m_5c.m_x;
    volatile float &storedY = m_5c.m_y;
    storedX = m_5c.m_x * inverse;
    storedY = m_5c.m_y * inverse;
    unsigned long layerRow = (unsigned long)grid->m_height * m_36;
    short cellY = (short)m_5c.m_y;
    cellY >>= 6;
    unsigned long row = (layerRow + cellY) * grid->m_width;
    short cellX = (short)m_5c.m_x;
    cellX >>= 6;
    grid->FUN_004e89d0(areas, row + cellX, 0x20);
    unsigned short areaCount = (unsigned short)areas.size();
    if (!areaCount)
    {
        m_64.Set(m_5c.m_x, m_5c.m_y, 0.0f);
    }
    else
    {
        RHUnk0057d3a0 *found = 0;
        for (unsigned short areaIndex = 0; areaIndex < areaCount; ++areaIndex)
        {
            RHUnk0057d3a0 *value = static_cast<RHUnk0057d3a0 *>(areas.At(areaIndex));
            if (static_cast<RHUnkSectorPoints *>(value)->FUN_0060c660(m_5c))
            {
                found = value;
                break;
            }
        }
        if (found)
        {
            const RHUnk005df860 &plane = found->m_58->FirstPlane();
            float z = (plane.m_4c * m_5c.m_x + m_5c.m_y * plane.m_50 + plane.m_54) /
                (1.0f - plane.m_50) + 0.1f;
            m_64.Set(m_5c.m_x, z + m_5c.m_y, z);
        }
        else
            m_64.Set(m_5c.m_x, m_5c.m_y, 0.0f);
    }
    m_58 = 0.0f;
    for (unsigned short lengthIndex = 0; lengthIndex < count; ++lengthIndex)
    {
        m_58 += Unk0060cef0(lengthIndex).Unk005fc110(m_5c).Unk005fc6a0(1.0f);
    }
    m_58 *= inverse;
}

// FUNCTION: GAME 0x0057f230
RHSectorArchery::RHSectorArchery()
{
    m_82 = 0;
    m_30 = 0x800;
}

// SYNTHETIC: GAME 0x0057f270
// RHSectorArchery::`scalar deleting destructor'

// FUNCTION: GAME 0x0057f290
RHSectorArchery::~RHSectorArchery()
{
}

// FUNCTION: GAME 0x0057f520
bool RHSectorArchery::Serialize(SBFile &file)
{
    // STRING: GAME 0x006b7324
    RHSerializeName(file, "RHSectorArchery");
    if (file.Access(&m_82, 2) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHsector.cpp", 0x8fd, "Serialize failed reason is %s", reason);
        return false;
    }
    unsigned short count = (unsigned short)m_58.size();
    for (unsigned short i = 0; i < count; ++i)
    {
        RHUnk00522540 *entry = m_58[i];
        if (!entry->FUN_00522680(file))
            return false;
    }
    return true;
}

#include "RHElementAreaShape.h"
#include "RHUnk00571160Position.h"

// FUNCTION: GAME 0x0057f5d0
bool RHSectorArchery::IsInside(const RHUnk00571160Position &position)
{
    SBGeoPoint2D point(position.x, position.y);
    unsigned short layer = *(volatile unsigned short *)&((RHSector *)m_78)->m_36;
    if (layer != (unsigned short)position.layer)
        return false;
    return ((RHElementAreaShape *)(RHUnkSectorPoints *)this)->FUN_0060c660(point);
}

DECOMP_SIZE_ASSERT(RHSectorScript, 0xf8)
DECOMP_STATIC_ASSERT(offsetof(RHSectorScript, m_active) == 0xb8)
DECOMP_STATIC_ASSERT(offsetof(RHSectorScript, m_unk08) == 0xc0)
DECOMP_STATIC_ASSERT(offsetof(RHSectorScript, m_c8) == 0xc8)
DECOMP_STATIC_ASSERT(offsetof(RHSectorScript, m_cc) == 0xcc)
DECOMP_STATIC_ASSERT(offsetof(RHSectorScript, m_f4) == 0xf4)

// FUNCTION: GAME 0x0057f680
RHSectorScript::RHSectorScript()
{
    m_active = 0;
    m_30 = 0x88;
    m_unk04 = 2;
    m_unk08 = 0;
    m_f4 = 0xe;
}

// SYNTHETIC: GAME 0x0057f770
// RHSectorScript::`scalar deleting destructor'

// Parked: the actor-list teardown emits list<RHElementActor *> erase/increment helpers outside the folded pointer-list groups.
// STUB: GAME 0x0057f790
RHSectorScript::~RHSectorScript()
{
    if (m_active)
        delete[] m_unk08;
}

// FUNCTION: GAME 0x0057f8c0
void RHSectorScript::InitializeFromMissionStream(SBFile &file)
{
    ((RHSector *)this)->RHSector::Unk0057cd60(file, false);
    SBGeoPoint2D point;
    RHUnkSectorPoints &points = *(RHUnkSectorPoints *)((char *)this + 4);
    unsigned int count = (unsigned short)points.Unk0060ce80();
    for (unsigned int i = 0; i < count; ++i)
    {
        point = points.Unk0060cef0(i);
        float y = point.m_y;
        point.m_y = y + 0.00034836700069718063f;
        points.Unk0060ced0(point, i);
    }
    file.Access(&m_c8, 2);
    file.Access(&m_36, 2);
    file.Access(&m_active, 1);
    if (m_active)
    {
        unsigned short length;
        file.Access(&length, 2);
        m_unk08 = new char[length + 1];
        file.Access(m_unk08, length);
        m_unk08[length] = 0;
        if (g_unk0x6c0691)
        {
            if (!((RHUnkSectorScript *)((char *)this + 0x58))->Unk00639a30(m_unk08))
                SBAssert(1, "P:\\Robin Hood\\RHsector.cpp", 0x971,
                         // STRING: GAME 0x6b7334
                         "Structural error in RHD, a Sector has got a script reference that does not exist !");
            RHUnkSectorScriptRef::m_0 = this ? (RHUnkSectorScript *)((char *)this + 0x58) : 0;
            Unk00408900();
        }
        else
            m_active = 0;
    }
}

// FUNCTION: GAME 0x0057fae0
bool RHSectorScript::Serialize(SBFile &file)
{
    // STRING: GAME 0x006b7388
    RHSerializeName(file, "RHSectorScript");
    unsigned int count;
    RHElementActor *actor;
    if (!file.m_bLoading)
    {
        count = ((RHSectorActorList *)&m_cc)->m_count;
        if (file.Access(&count, 2) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, "P:\\Robin Hood\\RHsector.cpp", 0x990, "Serialize failed reason is %s", reason);
            return false;
        }
        for (unsigned short i = 0; i < (unsigned short)count; ++i)
        {
            RHSectorActorList &list = *(RHSectorActorList *)&m_cc;
            list.Unk005c8e40(i);
            actor = list.CurrentValue();
            if (!g_pEngine->FUN_004c3af0(file, (void *&)actor))
                return false;
        }
    }
    else
    {
        RHSectorActorList &list = *(RHSectorActorList *)&m_cc;
        RHSectorActorNode *last = list.m_head;
        RHSectorActorNode *it = last->m_next;
        while (it != last)
        {
            RHSectorActorNode *previous = it;
            it = it->m_next;
            ((RHUnk0046eb30 *)&list)->erase(RHScriptIter((RHScriptNode *)previous));
        }
        list.m_valid = 1;
        if (file.Access(&count, 2) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, "P:\\Robin Hood\\RHsector.cpp", 0x99f, "Serialize failed reason is %s", reason);
            return false;
        }
        for (unsigned short i = 0; i < (unsigned short)count; ++i)
        {
            if (!g_pEngine->FUN_004c3af0(file, (void *&)actor))
                return false;
            ((std::list<RHElementActor *> *)&list)->push_back(actor);
            list.m_valid = 1;
        }
    }
    if (g_unk0x6c0691 && m_active)
        VMCore::SerializeMemberVariable(file);
    return true;
}

// FUNCTION: GAME 0x0057fcc0
void RHSectorScript::Enter(RHElementActor *actor)
{
    RHSectorActorList &list = *(RHSectorActorList *)&m_cc;
    if (list.FindValue(actor) != -1)
    {
        SBAssert(0, "P:\\Robin Hood\\RHsector.cpp", 0x9c5,
                 // STRING: GAME 0x6b7398
                 "VERBOTEN : Actor entering a script sector twice (%3.2f,%3.2f) !",
                 actor->m_50->m_20.m_x, actor->m_50->m_20.m_y);
    }
    else
    {
        list.insert(RHSectorActorIter(list.m_head->m_next), actor);
        list.m_valid = 1;
    }
    if (m_active)
    {
        RHElementActor *saved = g_unk0x6c100c;
        g_unk0x6c100c = actor;
        Unk004089f0(actor);
        g_unk0x6c100c = saved;
    }
    if ((actor->RHElement::m_04 & 0xf) == 12 && static_cast<RHElementActorPC *>(actor)->m_5cc)
        Enter(static_cast<RHElementActorPC *>(actor)->m_5cc);
    if ((actor->RHElement::m_04 & 0xf) == 12 && m_f4 != 0xe)
        static_cast<RHElementActorPC *>(actor)->m_5f0 = m_f4;
}

// Recursive ILT call plus unresolved inlined-list register allocation.
// STUB: GAME 0x0057fdb0
void RHSectorScript::Leave(RHElementActor *actor)
{
    RHSectorActorList &list = *(RHSectorActorList *)&m_cc;
    unsigned short index = (unsigned short)list.Find(actor);
    if (index == 0xffff)
    {
        SBAssert(0, "P:\\Robin Hood\\RHsector.cpp", 0x9fe,
                 // STRING: GAME 0x6b73d8
                 "VERBOTEN : Actor leaving a script sector he hadn't entered (%3.2f,%3.2f) !",
                 actor->m_50->m_20.m_x, actor->m_50->m_20.m_y);
    }
    else
    {
        list.Unk005c8e40(index);
        list.erase(list.Current());
        list.m_valid = 1;
    }
    if (m_active)
    {
        RHElementActor *saved = g_unk0x6c100c;
        g_unk0x6c100c = actor;
        Unk00408af0(actor);
        g_unk0x6c100c = saved;
    }
    if ((actor->RHElement::m_04 & 0xf) == 12 && static_cast<RHElementActorPC *>(actor)->m_5cc)
        Leave(static_cast<RHElementActorPC *>(actor)->m_5cc);
    if ((actor->RHElement::m_04 & 0xf) == 12 && m_f4 != 0xe)
        static_cast<RHElementActorPC *>(actor)->m_5f0 = 0xc;
}

void RHSectorScript::Emit(RHElementActor *actor)
{
    Enter(actor);
    Leave(actor);
    FUN_0057ff00(actor);
}

void RHSectorScript::Emit(SBFile &file)
{
    InitializeFromMissionStream(file);
    Serialize(file);
}

void RHSectorBuilding::Emit(SBFile &file)
{
    Serialize(file);
    FUN_0057e710(file, 0);
}

void RHSectorArchery::Emit(SBFile &file)
{
    InitializeFromMissionStream(file);
    Serialize(file);
}

#include "RHElementAreaShape.h"

// FUNCTION: GAME 0x0057ff00
bool RHSectorScript::FUN_0057ff00(RHElementActor *actor)
{
    if (*(unsigned short *)((char *)actor->m_50 + 0xde) != m_36)
        return false;
    if (actor->FUN_004626e0() != m_c8)
        return false;
    return (this ? (RHElementAreaShape *)((char *)this + 4) : 0)->FUN_0060c660(*(SBGeoPoint2D *)((char *)actor->m_50 + 0x24));
}

// SYNTHETIC: GAME 0x0057ffc0
// ??_ERHSectorScript@@WLE@AEPAXI@Z

void RHSectorLift::Emit(SBFile &file)
{
    FUN_0057dcf0(0);
    FUN_0057dd90(0);
    FUN_0057de30(0);
    FUN_0057dec0();
    FUN_0057def0();
    Serialize(file);
}

void RHUnk0057d490::Emit(void *gate, bool side)
{
    typedef std::list<bool> Flags;
    typedef Flags::iterator (Flags::*Insert)(Flags::iterator, const bool &);
    Insert insert = &Flags::insert;
    Flags &flags = *(Flags *)((char *)this + 0x80);
    (flags.*insert)(flags.end(), side);
    FUN_0057d760(gate, side);
    FUN_0057d390(0, 0, *(SBGeoBoundingBox2D *)gate, 0, 0);
}

void RHSectorLift::Emit(SBFile &file, RHUnkSectorLiftGrid *grid)
{
    Unk0057e060(file, grid);
}

// FUNCTION: GAME 0x0060ced0
void RHUnkSectorPoints::Unk0060ced0(const SBGeoPoint2D &point, unsigned int index)
{
    m_28 = 0;
    m_29 = 0;
    FUN_006112a0(point, index);
}

// FUNCTION: GAME 0x0060cef0
SBGeoPoint2D &RHUnkSectorPoints::Unk0060cef0(unsigned int index)
{
    return FUN_006112c0(index);
}

void EmitRHSectorVariants(void *storage)
{
    delete (RHSector *)storage;
    ((RHUnk0057d3a0 *)storage)->RHUnk0057d3a0::RHUnk0057d3a0();
    ((RHUnk0057d3f0 *)storage)->RHUnk0057d3f0::RHUnk0057d3f0();
    ((RHSectorDoor *)storage)->RHSectorDoor::RHSectorDoor();
    ((RHSectorLift *)storage)->RHSectorLift::RHSectorLift();
    ((RHUnk0057d3a0 *)storage)->RHUnk0057d3a0::~RHUnk0057d3a0();
    ((RHUnk0057d3f0 *)storage)->RHUnk0057d3f0::~RHUnk0057d3f0();
    ((RHSectorDoor *)storage)->RHSectorDoor::~RHSectorDoor();
    ((RHUnk0057d440 *)storage)->RHUnk0057d440::~RHUnk0057d440();
    ((RHSectorLift *)storage)->RHSectorLift::~RHSectorLift();
}
