#include "SBGeoPoint2D.h"
#include "SBNullstr.h"
#include "RHSpriteCore.h"
#include "RHElement.h"
#include "RHEngine.h"
#include "RHSectorMaterial.h"
#include "RHSectorObstacle.h"
#include "RHJumpSector.h"
#include "RHUnk005a3450.h"
#include "RHFastFindCell.h"
#include "SBDrawManagerCore.h"
#include <new>
#include <string.h>
#include <stddef.h>

class RHFrameHolder;

extern unsigned g_unk0x006c081c;
extern RHEngine *g_pEngine;
extern RHFrameHolder *g_unk0x006c0b1c;
extern SBDrawManager *g_unk0x6c11d0;

DECOMP_SIZE_ASSERT(RHElement, 0xa8)
DECOMP_SIZE_ASSERT(SBGeoPoint2D, 0x08)
DECOMP_SIZE_ASSERT(RHBonusInfoBase, 0xfc)
DECOMP_SIZE_ASSERT(RHUnk005df510, 0x0c)
DECOMP_SIZE_ASSERT(RHUnk00613e90, 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00613e90, x) == 0)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00613e90, y) == 4)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00613e90, z) == 8)
DECOMP_SIZE_ASSERT(RHElevationLine, 0x2c)
DECOMP_SIZE_ASSERT(RHElementArea, 0x64)
DECOMP_SIZE_ASSERT(RHElementAreaNode, 0x0c)
DECOMP_SIZE_ASSERT(RHElementAreaIter, 0x04)
DECOMP_SIZE_ASSERT(RHElementAreaListBase, 0x0c)
DECOMP_SIZE_ASSERT(RHElementAreaList, 0x18)
DECOMP_SIZE_ASSERT(RHElementAreaTransientList, 0x24)
DECOMP_SIZE_ASSERT(RHElementAreaTransientList::Node, 0x0c)
DECOMP_SIZE_ASSERT(RHUnk0045aaf0, 0x3c)
DECOMP_STATIC_ASSERT(offsetof(RHElement, m_14) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHElement, m_50) == 0x50)
DECOMP_STATIC_ASSERT(offsetof(RHElement, m_68) == 0x68)
DECOMP_STATIC_ASSERT(offsetof(RHElement, m_74) == 0x74)
DECOMP_STATIC_ASSERT(offsetof(RHElement, m_80) == 0x80)
DECOMP_STATIC_ASSERT(offsetof(RHElement, m_90) == 0x90)
DECOMP_STATIC_ASSERT(offsetof(RHElement, m_a6) == 0xa6)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_draw) == 0xdc)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_grid) == 0x11c)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_sequenceManager) == 0x43f8)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_4aa8) == 0x4aa8)

// FUNCTION: GAME 0x00462010
RHElement::RHElement(int type, char flag) : m_04(type), m_08(flag)
{
    m_0c = g_unk0x006c081c;
    g_unk0x006c081c++;
    m_12 = 1;
    m_8e = 1;
    m_50 = new RHSprite(m_04);
    m_60 = g_pEngine->m_draw;
    m_64 = &g_pEngine->m_grid;
    m_68 = g_unk0x006c0b1c;
    m_5c = &g_pEngine->m_sequenceManager;
    m_71 = 0;
    m_70 = 0;
    m_88 = 0;
    m_8a = 0xffff;
    m_58 = -1;
    m_54 = -1;
    m_8c = 1;
    m_90 = g_pEngine->FUN_004d2340(15);
    memset(m_94, 0, sizeof(m_94));
    m_a0 = 0;
    m_a4 = 2;
    m_92 = 0;
    m_08 = m_08 && !g_pEngine->m_4aa8;
    m_a6 = 0;
}

// FUNCTION: GAME 0x00462190
int RHElement::FUN_00462190() const { return 3; }

// FUNCTION: GAME 0x004621a0
SBGeoVector2D RHElement::GetMotionDirection()
{
    return SBGeoVector2D(0, 0);
}

// FUNCTION: GAME 0x004621c0
float RHElement::GetAverageSpeed() const
{
    return m_50->FUN_005bdcb0();
}

// FUNCTION: GAME 0x004621d0
void RHElement::FUN_004621d0(RHUnk005df510 &point) const
{
    point = m_50->m_c;
}

// FUNCTION: GAME 0x00463240
void RHElement::GetRepulsiveObjects(RHRepulsivePointList &, RHRepulsiveLineList &, RHElementActor *)
{
}

// FUNCTION: GAME 0x004621f0
void RHElement::RevealBlip() { m_08 = 0; }

// FUNCTION: GAME 0x00462200
char RHElement::IsDead() const { return 1; }

// FUNCTION: GAME 0x00462210
char RHElement::Instruct(RHSequenceElementCalls *) { return 0; }

// SYNTHETIC: GAME 0x00462220
// RHElement::`scalar deleting destructor'

// FUNCTION: GAME 0x00462240
RHElement::~RHElement()
{
    delete m_50;
    if (m_58 != -1)
        ((SBDrawManager *)g_unk0x6c11d0)->FUN_005e5160(m_58);
    if (m_54 != -1)
        ((SBDrawManager *)g_unk0x6c11d0)->FUN_005e5160(m_54);
}

// FUNCTION: GAME 0x004622d0
void *RHElement::FUN_004622d0() const { return (char *)m_50 + 0x1a0; }

// FUNCTION: GAME 0x00462330
bool RHElement::Serialize(SBFile &file)
{
    // STRING: GAME 0x006ae088
    RHSerializeName(file, "RHElement");
    if (!file.m_bLoading)
    {
        if (file.Access(&m_0c, 4) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            // STRING: GAME 0x006ae040
            SBAssert(0, "P:\\Robin Hood\\RHelement.cpp", 174, "Serialize failed reason is %s", reason);
            return false;
        }
    }
    else
    {
        int value;
        if (file.Access(&value, 4) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, "P:\\Robin Hood\\RHelement.cpp", 179, "Serialize failed reason is %s", reason);
            return false;
        }
        if (value != m_0c)
        {
            SBAssert(0, "P:\\Robin Hood\\RHelement.cpp", 184,
                     // STRING: GAME 0x006ae05c
                     "STRENG VERBOTEN ! Creation order error !");
        }
    }
    if (file.Access(m_94, 10) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHelement.cpp", 188, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(&m_a0, 4) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHelement.cpp", 189, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(&m_a4, 2) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHelement.cpp", 190, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(&m_8c, 2) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHelement.cpp", 192, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(&m_12, 1) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHelement.cpp", 195, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(&m_71, 1) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHelement.cpp", 196, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(&m_70, 1) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHelement.cpp", 197, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(&m_10, 2) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHelement.cpp", 198, "Serialize failed reason is %s", reason);
        return false;
    }
    m_80.Serialize(file);
    m_74.Serialize(file);
    if (file.Access(&m_88, 1) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHelement.cpp", 204, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(&m_8a, 2) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHelement.cpp", 205, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.m_bLoading && file.m_version < 4)
    {
        short value;
        if (file.Access(&value, 2) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, "P:\\Robin Hood\\RHelement.cpp", 210, "Serialize failed reason is %s", reason);
            return false;
        }
    }
    if (file.Access(&m_08, 1) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHelement.cpp", 219, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.m_version >= 24)
    {
        if (file.Access(&m_a6, 1) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, "P:\\Robin Hood\\RHelement.cpp", 223, "Serialize failed reason is %s", reason);
            return false;
        }
    }
    return m_50->FUN_005b5ed0(file);
}

// FUNCTION: GAME 0x00462940
void RHElement::FUN_00462940(int action)
{
    if (action == 7 || (m_50->m_88 != 12 && m_50->m_88 != 13))
        m_50->FUN_00462970(action);
}

// STUB: GAME 0x00462aa0
void RHElement::CrossElevationLine(RHElevationLine *line)
{
    if (line->m_20 == 0)
        line->m_22 = 64000;
    else
        line->m_22 = 4000;
    line->m_20 = 10;

    if (m_50->m_e8 == line->m_28)
    {
        m_50->SetObstacleAndMaterial(line->m_24);
        ((RHBonusInfoBase *)((char *)m_50 + 4))->FUN_0055f290();
        return;
    }
    if (m_50->m_e8 == line->m_24)
    {
        m_50->SetObstacleAndMaterial(line->m_28);
        ((RHBonusInfoBase *)((char *)m_50 + 4))->FUN_0055f290();
        return;
    }

    bool failed = true;
    {
        SBListUnique<RHSector *> areas;
        SBAssert(0, "P:\\Robin Hood\\RHelement.cpp", 485,
                 // STRING: GAME 0x006ae150
                 "VERBOTEN : Illegal bond crossing : (%f,%f) - (%f,%f) !\n",
                 line->m_04, line->m_08, line->m_0c, line->m_10);
        const SBGeoPoint2D &point = m_50->m_20;
        RHFastFindGrid *grid = m_64;
        grid->FUN_004e89d0(areas,
            (short)((short)point.m_y >> 6) * grid->m_width + (short)((short)point.m_x >> 6), 0x20);
        for (unsigned count = (unsigned short)areas.size(), index = 0; count != 0; ++index, --count)
        {
            RHUnk0057d3a0 *area = static_cast<RHUnk0057d3a0 *>(areas.At(index));
            if (area->m_58->m_layer == m_50->Layer()
                && area->m_3c.FUN_00608400(m_50->m_20)
                && static_cast<RHUnkSectorPoints *>(area)->FUN_0060c660(m_50->m_20))
            {
                failed = false;
                m_50->SetObstacleAndMaterial(area->m_58);
            }
        }
    }

    if (!failed)
    {
        ((RHBonusInfoBase *)((char *)m_50 + 4))->FUN_0055f290();
        return;
    }
    if (m_50->IncrementMapValid())
    {
        SBListUnique<RHSector *> areas((std::allocator<RHSector *>()));
        SBAssert(0, "P:\\Robin Hood\\RHelement.cpp", 510,
                 // STRING: GAME 0x006ae0f8
                 "STRENG VERBOTEN !: No projection area was found for this bond : (%f,%f) - (%f,%f) !\n",
                 line->m_04, line->m_08, line->m_0c, line->m_10);
        {
            SBGeoPoint2D point = m_50->m_20.Unk005fc190(operator*(2.0f, m_50->m_6c));
            RHFastFindGrid *grid = m_64;
            grid->FUN_004e89d0(areas,
                (short)((short)point.m_y >> 6) * grid->m_width + (short)((short)point.m_x >> 6), 0x20);
            for (unsigned count = (unsigned short)areas.size(), index = 0; count != 0; ++index, --count)
            {
                RHUnk0057d3a0 *area = static_cast<RHUnk0057d3a0 *>(areas.At(index));
                if (area->m_58->m_layer == m_50->Layer()
                    && area->m_3c.FUN_00608400(point)
                    && static_cast<RHUnkSectorPoints *>(area)->FUN_0060c660(m_50->m_20))
                {
                    failed = false;
                    m_50->SetObstacleAndMaterial(area->m_58);
                }
            }
        }
    }
    if (!failed)
        ((RHBonusInfoBase *)((char *)m_50 + 4))->FUN_0055f290();
    else
        SBAssert(0, "P:\\Robin Hood\\RHelement.cpp", 530,
                 // STRING: GAME 0x006ae094
                 "ABSOLUT VERBOTEN !: No projection area was found for this bond at second try : (%f,%f) - (%f,%f) !\n",
                 line->m_04, line->m_08, line->m_0c, line->m_10);
}

DECOMP_SIZE_ASSERT(SBListUnique<RHSector *>, 0x24)
DECOMP_STATIC_ASSERT(offsetof(SBList<RHSector *>, m_current) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindCell, m_extraCount) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindCell, m_extraValues) == 0x14)
DECOMP_SIZE_ASSERT(RHUnk0057ee40, 0x68)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0057ee40, m_material) == 0x60)

// FUNCTION: GAME 0x004e89d0
void RHFastFindGrid::FUN_004e89d0(SBListUnique<RHSector *> &output, unsigned long cell, unsigned mask)
{
    RHFastFindCell *entry = m_cells + cell;
    RHSector **areas = entry->m_extraValues;
    unsigned short size = entry->m_extraCount;
    for (unsigned short i = 0; i < size; i++)
    {
        RHSector *value = areas[i];
        if (value->m_34 && (value->m_30 & mask) == mask)
            output.InsertUnique(value);
    }
}

// STUB: GAME 0x004e8fc0
short RHFastFindGrid::FUN_004e8fc0(const SBGeoPoint2D &point, const SBGeoPoint2D &origin, short layer,
                                  void *&sector)
{
    typedef std::list<RHSector *> SectorList;
    SectorList::iterator (SectorList::*erase)(SectorList::iterator) = &SectorList::erase;
    SBListUnique<RHSector *> list;
    int cell = (m_height * (unsigned short)layer + ((short)point.m_y >> 6)) * m_width + ((short)point.m_x >> 6);
    FUN_004e89d0(list, cell, 0x40);
    unsigned short count = (unsigned short)list.size();
    if (!count)
        return -2;
    unsigned short i;
    for (i = 0; i < count; ++i)
    {
        list.GoTo(i);
        RHSector *area = *list.m_current;
        if ((area->m_30 >> 2) & 1)
        {
            if (area->m_3c.FUN_00608400(point)
                && area->FUN_0060c660(point))
            {
                sector = area;
                return area->Index();
            }
            list.GoTo(i);
            (list.*erase)(list.m_current);
            --i;
            --count;
            list.m_dirty = true;
        }
        if (area->LiftFlag() & 1)
        {
            if (area->m_3c.FUN_00608400(point)
                && area->FUN_0060c660(point))
            {
                sector = area;
                return area->Index();
            }
            list.GoTo(i);
            (list.*erase)(list.m_current);
            --i;
            --count;
            list.m_dirty = true;
        }
        if ((area->m_30 >> 12) & 1)
        {
            if (area->m_3c.FUN_00608400(point)
                && area->FUN_0060c660(point))
            {
                sector = area;
                return area->Index();
            }
            list.GoTo(i);
            (list.*erase)(list.m_current);
            --i;
            --count;
            list.m_dirty = true;
        }
    }
    short found = -2;
    for (i = 0; i < count; ++i)
    {
        list.GoTo(i);
        RHSector *area = *list.m_current;
        if (area->SectorFlag() & 1)
        {
            if ((area->BaseFlag() & 1) && area->m_3c.FUN_00608400(point)
                && area->FUN_0060c660(point))
            {
                sector = area;
                found = area->Index();
            }
            if (!(area->BaseFlag() & 1) && area->m_3c.FUN_00608400(point)
                && area->FUN_0060c660(point))
                return -1;
        }
    }
    if (found < 0)
        return found;
    SBGeoPoint2D center;
    float best = 3.4028235e38f;
    for (i = 0; i < count; ++i)
    {
        list.GoTo(i);
        RHSector *area = *list.m_current;
        if ((area->m_30 & 0x8000) == 0x8000)
        {
            if (area->m_3c.FUN_00608400(point)
                && area->FUN_0060c660(point))
            {
                RHUnk0051e1e0 *line = static_cast<RHUnk0051e5e0 *>(area)->m_lines[0];
                center.m_x = (line->Second().m_x + line->First().m_x) * 0.5f;
                center.m_y = (line->Second().m_y + line->First().m_y) * 0.5f;
                float distance = center.Unk005fc110(origin).Unk005fc6d0(1.0f);
                if (distance < best)
                {
                    sector = area;
                    best = distance;
                }
            }
            list.GoTo(i);
            (list.*erase)(list.m_current);
            --i;
            --count;
            list.m_dirty = true;
        }
    }
    return static_cast<RHSector *>(sector)->Index();
}

// FUNCTION: GAME 0x005fc4f0
SBGeoVector2D operator*(float factor, const SBGeoVector2D &point)
{
    SBGeoVector2D result;
    result.m_x = factor * point.m_x;
    result.m_y = factor * point.m_y;
    return result;
}

// FUNCTION: GAME 0x0060c650
bool RHUnkSectorPoints::FUN_0060c650(const SBGeoBoundingBox2D &box) const
{
    return box.FUN_00608d60(*this);
}

// FUNCTION: GAME 0x0060c660
bool RHUnkSectorPoints::FUN_0060c660(const SBGeoPoint2D &point) const
{
    SBGeoPoint2D previous;
    SBGeoPoint2D current;
    float x = point.m_x;
    float y = point.m_y;
    bool single = m_24 == 3;
    unsigned count = FUN_0060ce80();
    if (count == 0)
        return false;
    --count;
    previous = FUN_0060cef0(count);
    bool below = previous.m_y < y;
    bool above = previous.m_y > y;
    float lastX = previous.m_x;
    float lastY = previous.m_y;
    bool inside = false;
    for (unsigned index = 0; index <= count; ++index)
    {
        current = FUN_0060cef0(index);
        float oldX = lastX;
        float oldY = lastY;
        lastX = current.m_x;
        lastY = current.m_y;
        bool oldRight;
        bool newRight;
        float first;
        float second;
        if (below)
        {
            if (current.m_y == y)
            {
                below = false;
                if (current.m_x == x)
                    return true;
            }
            else if (current.m_y > y)
            {
                oldRight = oldX >= x;
                newRight = current.m_x >= x;
                if (oldRight && newRight)
                    goto upwardCrossing;
                if (oldRight || newRight)
                {
                    first = (current.m_x - oldX) * (y - oldY);
                    second = (current.m_y - oldY) * (x - oldX);
                    if (!((double)first < (double)second))
                    {
upwardCrossing:
                        if (single && inside)
                            return false;
                        inside = !inside;
                    }
                }
                below = false;
                above = true;
                if ((oldX == x && current.m_x == x) || (oldRight != newRight && first == second))
                    return true;
            }
        }
        else if (above)
        {
            if (current.m_y == y)
            {
                if (current.m_x >= x)
                {
                    if (single && inside)
                        return false;
                    inside = !inside;
                }
                above = false;
                if (current.m_x == x)
                    return true;
            }
            else if (current.m_y < y)
            {
                oldRight = oldX >= x;
                newRight = current.m_x >= x;
                if (oldRight && newRight)
                    goto downwardCrossing;
                if (oldRight || newRight)
                {
                    first = (current.m_x - oldX) * (y - oldY);
                    second = (current.m_y - oldY) * (x - oldX);
                    if (!((double)first > (double)second))
                    {
downwardCrossing:
                        if (single && inside)
                            return false;
                        inside = !inside;
                    }
                }
                above = false;
                below = true;
                if ((oldX == x && current.m_x == x) || (oldRight != newRight && first == second))
                    return true;
            }
        }
        else if (current.m_y > y)
        {
            above = true;
            below = false;
            if (oldX >= x)
            {
                if (single && inside)
                    return false;
                inside = !inside;
            }
        }
        else if (current.m_y < y)
        {
            above = false;
            below = true;
        }
        else if ((oldX <= x && current.m_x >= x) || (oldX >= x && current.m_x <= x))
            return true;
        previous = current;
    }
    return inside;
}

void RHElement::Emit(SBFile &file)
{
    FUN_00462190();
    GetMotionDirection();
    RHUnk005df510 point;
    FUN_004621d0(point);
    RHElement::RevealBlip();
    IsDead();
    Instruct(0);
    FUN_004622d0();
    Serialize(file);
    CrossElevationLine(0);
    ((RHElementAreaShape *)this)->FUN_0060c660(m_80);
}
