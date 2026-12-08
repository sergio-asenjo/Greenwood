#include "SBNullstr.h"
#include "RHFastFindGrid.h"
#include "RHGate.h"
#include "RHCopyPointers.h"
#include "SBFilePosition.h"
#include "RHUnk0051f0f0.h"
#include "RHSectorBuilding.h"
#include "RHElementGrid.h"
#include "RHPathQueryCalls.h"
#include "RHSectorActorIterator.h"
#include "RHSectorArchery.h"
#include "RHFastFindArcheryArray.h"
#include "RHUnkMaskObstacleTable.h"
#include "RHFastFindRecords.h"
#include "RHMobileUnk00607da0.h"
#include "RHSightObstacle.h"
#include "SBGeoIntersection2D.h"
#include "RHPathMotionArea.h"
#include "RHSectorLift.h"
#include "RHUnk005df9e0.h"
#include "RHUnk0042fde0.h"
#include "SBGeoVector2D.h"
#include "SBListCursor.h"
#include <float.h>

// TEMPLATE: GAME 0x005c9010 FOLDED
// ?_Advance@std@@YAXAAViterator@?$list@PAVRHUnk005a3450@@V?$allocator@PAVRHUnk005a3450@@@std@@@1@HUbidirectional_iterator_tag@1@@Z

// TEMPLATE: GAME 0x0046eb30 FOLDED
// ?erase@?$list@PAVRHUnk005a3450@@V?$allocator@PAVRHUnk005a3450@@@std@@@std@@QAE?AViterator@12@V312@@Z

// TEMPLATE: GAME 0x00522780
// ?insert@?$vector@GV?$allocator@G@std@@@std@@QAEPAGPAGABG@Z
template class std::vector<unsigned short>;

// TEMPLATE: GAME 0x004ff210
// ?assign@?$vector@KV?$allocator@K@std@@@std@@QAEXPBK0@Z
template class std::vector<unsigned long>;

template class std::vector<RHFastFindLine *>;
template class std::vector<RHMask *>;
template class std::vector<RHPatch *>;
template class std::vector<RHUnk005209d0 *>;
template class std::vector<RHUnk005a3450 *>;

// TEMPLATE: GAME 0x004598e0 FOLDED
// ?copy@std@@YAPAKPBK0PAK@Z

// TEMPLATE: GAME 0x004598e0 FOLDED
// ?copy@std@@YAPAPAVRHUnk005a3450@@PBQAV2@0PAPAV2@@Z

// TEMPLATE: GAME 0x004598e0 FOLDED
// ?copy@std@@YAPAPAVRHUnk005209d0@@PBQAV2@0PAPAV2@@Z

// TEMPLATE: GAME 0x0059fb00 FOLDED
// ?_Construct@std@@YAXPAPAVRHUnk00521550@@ABQAV2@@Z

// TEMPLATE: GAME 0x0059fb00 FOLDED
// ?_Construct@std@@YAXPAPAVRHSector@@ABQAV2@@Z

// TEMPLATE: GAME 0x004fe450 FOLDED
// ?_Ufill@?$vector@PAVRHUnk00521550@@V?$allocator@PAVRHUnk00521550@@@std@@@std@@IAEXPAPAVRHUnk00521550@@IABQAV3@@Z

// TEMPLATE: GAME 0x004fe420 FOLDED
// ?_Ucopy@?$vector@PAVRHUnk00521550@@V?$allocator@PAVRHUnk00521550@@@std@@@std@@IAEPAPAVRHUnk00521550@@PBQAV3@0PAPAV3@@Z

// TEMPLATE: GAME 0x005008e0 FOLDED
// ?_Destroy@?$vector@PAVRHUnk00521550@@V?$allocator@PAVRHUnk00521550@@@std@@@std@@IAEXPAPAVRHUnk00521550@@0@Z

DECOMP_SIZE_ASSERT(RHFastFindAmbushArray, 0x20)
DECOMP_SIZE_ASSERT(RHFastFindSeekArray, 0x20)
DECOMP_SIZE_ASSERT(RHFastFindArcheryArray, 0x20)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindAmbushArray, m_changed) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindSeekArray, m_changed) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindArcheryArray, m_changed) == 0x14)


// GLOBAL: GAME 0x006c0bcc
unsigned long g_unk0x006c0bcc;

// GLOBAL: GAME 0x006c0ab0
unsigned long g_unk0x006c0ab0;

// GLOBAL: GAME 0x006c0ab4
unsigned long g_unk0x006c0ab4;

#include "RHArtificialIntelligenceCore.h"

#include "RHGeoStaticStorage.h"

// TEMPLATE: GAME 0x0059fba0 FOLDED
// ??0RHFastFindLayerPathVector@@QAE@ABV?$allocator@PAVRHPatch@@@std@@@Z
RHFastFindLayerPathVector::RHFastFindLayerPathVector(const std::allocator<RHPatch *> &allocator)
    : std::vector<RHPatch *>(allocator)
{
}

// FUNCTION: GAME 0x004fd7f0
RHUnk004fd7f0::~RHUnk004fd7f0()
{
}

// LIBRARY: GAME 0x00570330 FOLDED
// ??1RHFastFindLayerLineVector@@QAE@XZ
RHFastFindLayerLineVector::~RHFastFindLayerLineVector()
{
}

// LIBRARY: GAME 0x00570330 FOLDED
// ??1?$vector@PAVRHFastFindLine@@V?$allocator@PAVRHFastFindLine@@@std@@@std@@QAE@XZ

// TEMPLATE: GAME 0x004e5270 FOLDED
// ??0RHSeqList@@QAE@ABD@Z
RHSeqList::RHSeqList(const char &allocator)
{
    m_00[0] = allocator;
    RHSeqNode *head = (RHSeqNode *)operator new(0xc);
    head->m_next = head;
    head->m_prev = head;
    m_head = head;
    m_count = 0;
}

#include "RHMotionAreaList.h"
#include "RHElementAreaShape.h"
#include "RHSectorCore.h"

// FUNCTION: GAME 0x004e8bd0
void RHFastFindGrid::FUN_004e8bd0(RHSector *sector, unsigned short layer, bool mode)
{
    SBGeoBoundingBox2D bounds;
    SBGeoBoundingBox2D cellBounds;
    SBGeoPoint2D point;
    unsigned short count = m_sectors.size();
    if (sector->Index() + 1 > count)
    {
        for (unsigned short index = count; index < sector->Index(); ++index)
        {
            unsigned long empty = 0;
            reinterpret_cast<SBArray<unsigned long> &>(m_sectors).InsertSingleLast(empty);
        }
        m_sectors.InsertLast(sector);
    }
    else
        m_sectors[sector->Index()] = sector;
    if ((unsigned short)sector->Unk0060ce80() > 0)
    {
        if (mode)
        {
            m_layerRecords[layer].m_sectors.InsertLast(sector);
        }
        ((RHMobileUnk00607da0 *)&bounds)->FUN_00607da0((const RHMobileUnk00607da0 &)sector->Bounds());
        short firstX = (short)bounds.m_p0.m_x >> 6;
        short firstY = (short)bounds.m_p0.m_y >> 6;
        short lastX = (short)bounds.m_p1.m_x >> 6;
        short lastY = (short)bounds.m_p1.m_y >> 6;
        if (firstX < 0) firstX = 0;
        else if (firstX >= m_width) firstX = m_width - 1;
        if (firstY < 0) firstY = 0;
        else if (firstY >= m_height) firstY = m_height - 1;
        if (lastX < 0) lastX = 0;
        else if (lastX >= m_width) lastX = m_width - 1;
        if (lastY < 0) lastY = 0;
        else if (lastY >= m_height) lastY = m_height - 1;
        unsigned long cell = (m_height * layer + firstY) * m_width + firstX;
        int skip = m_width - (lastX - firstX) - 1;
        unsigned short endX = lastX;
        unsigned short startX = firstX;
        for (unsigned short y = firstY; y <= (unsigned short)lastY; ++y)
        {
            for (unsigned short x = startX; x <= endX; ++cell, ++x)
            {
                point.m_x = (float)(int)(x << 6);
                point.m_y = (float)(int)(y << 6);
                cellBounds.FUN_00609050(point, point.Unk005fc190(*(SBGeoPoint2D *)g_unk0x006c0aa8));
                if (sector->FUN_0060c650(cellBounds))
                    m_cellRecordArray[cell].m_40.InsertLast(sector);
            }
            cell += skip;
        }
    }
}

// Parked: list allocation binding, cleanup temporaries and coordinate shift widths differ.
// STUB: GAME 0x004e9570
bool RHFastFindGrid::FUN_004e9570(const SBGeoPoint2D &point, unsigned short layer)
{
    SBListUnique<RHSector *> sectors((std::allocator<RHSector *>()));
    FUN_004e89d0(sectors,
        ((unsigned long)m_height * layer + (short)((short)point.m_y >> 6)) * m_width + (short)((short)point.m_x >> 6), 0x4000);
    for (unsigned short index = 0; index != sectors.size(); ++index)
    {
        RHSector *sector = sectors.At(index);
        if (static_cast<RHUnkSectorPoints *>(sector)->FUN_0060c660(point))
            return true;
    }
    return false;
}

#include "RHSpatialLines.h"
#include "RHUnkSectorPoints.h"
#include <stddef.h>

DECOMP_SIZE_ASSERT(RHFastFindPointerArray, 0x20)
DECOMP_SIZE_ASSERT(RHUnk004fd7f0, 0xc0)
DECOMP_STATIC_ASSERT(offsetof(RHUnk004fd7f0, m_sectors) == 0x40)
DECOMP_STATIC_ASSERT(offsetof(RHUnk004fd7f0, m_obstacles) == 0x60)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindPointerArray, m_search) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindPointerArray, m_value) == 0x1c)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindPointerArray, m_changed) == 0x14)

DECOMP_SIZE_ASSERT(RHUnk0051f0f0, 0x20)
DECOMP_SIZE_ASSERT(RHUnk005214b0, 0x24)
DECOMP_SIZE_ASSERT(RHMobileUnk0051fd10, 0x44)
DECOMP_SIZE_ASSERT(RHUnk00521500, 0x24)
DECOMP_SIZE_ASSERT(RHUnk0051fc10, 0x34)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0051f0f0, m_00) == 4)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0051f0f0, m_14) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0051f0f0, m_18) == 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0051f0f0, m_1c) == 0x1c)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005214b0, m_20) == 0x20)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00521500, m_20) == 0x20)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0051fc10, m_30) == 0x30)
DECOMP_STATIC_ASSERT(offsetof(RHSector, m_30) == 0x30)
DECOMP_STATIC_ASSERT(offsetof(RHSector, m_34) == 0x34)
DECOMP_STATIC_ASSERT(offsetof(RHSector, m_38) == 0x38)
DECOMP_STATIC_ASSERT(offsetof(RHSector, m_54) == 0x54)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0057d490, m_ec) == 0xec)
DECOMP_SIZE_ASSERT(RHUnk0057d490, 0xf0)
DECOMP_SIZE_ASSERT(RHSectorLift, 0x108)

// FUNCTION: GAME 0x004e99e0
void RHFastFindGrid::FUN_004e99e0(void *value, unsigned short layer, bool mode)
{
    SBGeoPoint2D previous;
    SBGeoPoint2D current;
    RHSector *sector = (RHSector *)value;
    RHUnkSectorPoints &points = *(RHUnkSectorPoints *)((char *)sector + 4);
    unsigned count = points.Unk0060ce80();
    previous = points.Unk0060cef0((unsigned short)count - 1);
    if ((unsigned short)count > 0)
    {
        unsigned index = 0;
        unsigned remaining = (unsigned short)count;
        RHUnk0051f0f0 *line;
        do
        {
            current = points.Unk0060cef0(index);
            if ((unsigned char)((unsigned)sector->m_30 >> 1) & 1)
            {
                RHMobileUnk0051fd10 *repulsive = new RHMobileUnk0051fd10(0.0f, 5.0f);
                repulsive->SetReverse((unsigned char)sector->m_30 & 1);
                repulsive->SetEnabled(sector->m_34);
                repulsive->First() = previous;
                repulsive->Second() = current;
                repulsive->SetSector(sector->m_38);
                repulsive->FUN_0051fdc0();
                line = repulsive;
            }
            else
            {
                if (((unsigned char)((unsigned)sector->m_30 >> 2) & 1) &&
                    !((unsigned char)((unsigned)sector->m_30 >> 6) & 1))
                {
                    RHUnk00521500 *jump = new RHUnk00521500;
                    jump->SetEnabled(sector->m_34);
                    bool reverse = (unsigned char)sector->m_30 & 1;
                    if (reverse)
                        jump->m_14 |= 1;
                    else
                        jump->m_14 &= ~1;
                    jump->SetFlags(0x48);
                    jump->First() = previous;
                    jump->Second() = current;
                    jump->SetTarget(*(void **)((char *)sector + 0x58));
                    line = jump;
                }
                if ((unsigned char)((unsigned)sector->m_30 >> 4) & 1)
                {
                    line = new RHUnk0051f0f0;
                    line->SetFlags(0x28);
                    line->m_1c = (unsigned)sector;
                    line->SetEnabled(sector->m_34);
                    line->First() = previous;
                    line->Second() = current;
                }
                if ((unsigned char)((unsigned)sector->m_30 >> 3) & 1)
                {
                    RHUnk0051fc10 *door = new RHUnk0051fc10;
                    door->SetFlags(0x18);
                    door->m_30 = (int)sector;
                    door->SetEnabled(sector->m_34);
                    door->First() = previous;
                    door->Second() = current;
                    line = door;
                }
                if ((unsigned char)((unsigned)sector->m_30 >> 16) & 1)
                {
                    line = new RHUnk0051f0f0;
                    line->SetFlags(0x808);
                    line->m_1c = (unsigned)sector;
                    line->SetEnabled(sector->m_34);
                    line->First() = previous;
                    line->Second() = current;
                }
            }
            FUN_004ed690(line, layer, mode);
            previous = current;
            ++index;
        } while (--remaining != 0);
    }
}

// FUNCTION: GAME 0x004e9d00
void RHFastFindGrid::FUN_004e9d00(unsigned char enabled, unsigned short layer, void *sector)
{
    unsigned short identifier = *(unsigned short *)((char *)sector + 0x38);
    unsigned short count = m_layers[layer].m_lineCount;
    if (count > 0)
    {
        unsigned char state = enabled;
        unsigned offset = 0;
        unsigned remaining = count;
        do
        {
            char *line = *(char **)((char *)m_layers[layer].m_lines + offset);
            if (*(unsigned char *)(line + 0x18) != state &&
                ((unsigned char)(*(unsigned *)(line + 0x14) >> 1) & 1) &&
                *(short *)(line + 0x20) == (unsigned)identifier)
                *(unsigned char *)(line + 0x18) = state;
            offset += 4;
        } while (--remaining != 0);
    }
}

// FUNCTION: GAME 0x004e9f40
void RHFastFindGrid::CreateStaticRepulsivePoints(RHSector &sector, unsigned short layer, bool)
{
    SBGeoPoint2D previous;
    SBGeoPoint2D current;
    SBGeoPoint2D next;
    RHUnk005fc3b0 incoming;
    RHUnk005fc3b0 outgoing;
    RHUnkSectorPoints &points = *reinterpret_cast<RHUnkSectorPoints *>(reinterpret_cast<char *>(&sector) + sizeof(void *));
    unsigned count = points.Unk0060ce80();
    previous = points.Unk0060cef0(0);
    current = points.Unk0060cef0(1);
    incoming.FUN_005fc430(current.Unk005fc110(previous));
    if ((unsigned char)~sector.m_30 & 1)
    {
        if ((unsigned short)count > 2)
        {
            unsigned index = 2;
            unsigned remaining = (unsigned short)count - 2;
            do
            {
                next = points.Unk0060cef0(index);
                outgoing.FUN_005fc430(next.Unk005fc110(current));
                if (incoming.FUN_005fc680(outgoing, 1.0f) > 0.0f)
                {
                    RHUnk00520ae0 *point = new RHUnk00520ae0(current, 0.0f, 5.0f);
                    point->FUN_00520c80(incoming.FUN_005fc8f0(false, 1.0f), outgoing.FUN_005fc8f0(false, 1.0f));
                    FUN_004ebfe0(point, layer, true);
                }
                previous = current;
                current = next;
                incoming.FUN_005fc430(outgoing);
                ++index;
            } while (--remaining);
        }
        next = points.Unk0060cef0(0);
        outgoing.FUN_005fc430(next.Unk005fc110(current));
        if (incoming.FUN_005fc680(outgoing, 1.0f) > 0.0f)
        {
            RHUnk00520ae0 *point = new RHUnk00520ae0(current, 0.0f, 5.0f);
            point->FUN_00520c80(incoming.FUN_005fc8f0(false, 1.0f), outgoing.FUN_005fc8f0(false, 1.0f));
            FUN_004ebfe0(point, layer, true);
        }
        previous = current;
        current = next;
        incoming.FUN_005fc430(outgoing);
        next = points.Unk0060cef0(1);
        outgoing.FUN_005fc430(next.Unk005fc110(current));
        if (!(incoming.FUN_005fc680(outgoing, 1.0f) > 0.0f))
            return;
        RHUnk00520ae0 *point = new RHUnk00520ae0(current, 0.0f, 5.0f);
        point->FUN_00520c80(incoming.FUN_005fc8f0(false, 1.0f), outgoing.FUN_005fc8f0(false, 1.0f));
        FUN_004ebfe0(point, layer, true);
    }
    else
    {
        if ((unsigned short)count > 2)
        {
            unsigned index = 2;
            unsigned remaining = (unsigned short)count - 2;
            do
            {
                next = points.Unk0060cef0(index);
                outgoing.FUN_005fc430(next.Unk005fc110(current));
                if (incoming.FUN_005fc680(outgoing, 1.0f) < 0.0f)
                {
                    RHUnk00520ae0 *point = new RHUnk00520ae0(current, 0.0f, 5.0f);
                    point->FUN_00520c80(incoming.FUN_005fc8f0(false, 1.0f), outgoing.FUN_005fc8f0(false, 1.0f));
                    FUN_004ebfe0(point, layer, true);
                }
                previous = current;
                current = next;
                incoming.FUN_005fc430(outgoing);
                ++index;
            } while (--remaining);
        }
        next = points.Unk0060cef0(0);
        outgoing.FUN_005fc430(next.Unk005fc110(current));
        if (incoming.FUN_005fc680(outgoing, 1.0f) < 0.0f)
        {
            RHUnk00520ae0 *point = new RHUnk00520ae0(current, 0.0f, 5.0f);
            point->FUN_00520c80(incoming.FUN_005fc8f0(false, 1.0f), outgoing.FUN_005fc8f0(false, 1.0f));
            FUN_004ebfe0(point, layer, true);
        }
        previous = current;
        current = next;
        incoming.FUN_005fc430(outgoing);
        next = points.Unk0060cef0(1);
        outgoing.FUN_005fc430(next.Unk005fc110(current));
        if (incoming.FUN_005fc680(outgoing, 1.0f) < 0.0f)
        {
            RHUnk00520ae0 *point = new RHUnk00520ae0(current, 0.0f, 5.0f);
            point->FUN_00520c80(incoming.FUN_005fc8f0(false, 1.0f), outgoing.FUN_005fc8f0(false, 1.0f));
            FUN_004ebfe0(point, layer, true);
        }
    }
}

// FUNCTION: GAME 0x004ebbd0
void RHFastFindGrid::InitializeLiftsFromProtoStream(SBFile &file)
{
    FUN_005e1d50(file, 0x20415a20, 2);
    unsigned short count;
    unsigned short sectorIndex;
    file.Access(&count, 2);
    for (unsigned short i = 0; i < count; ++i)
    {
        file.Access(&sectorIndex, 2);
        RHFastFindSector *sector = (RHFastFindSector *)m_sectors[sectorIndex];
        ((RHProfileFile &)file).FUN_005f5370(2, 1);
        if (!(sector->LiftFlag() & 1))
        {
            SBAssert(1, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0xc22,
                // STRING: GAME 0x006afbd0
                "DA FALLEN MIR DIE OHREN AB : Illegal lift sector : %d !\n", sector->m_id);
        }
        sector->UnkSlot10(file, this);
    }
    FUN_005e20c0(file);
}

// FUNCTION: GAME 0x004ebc80
void RHFastFindGrid::InitializeBuildingsFromProtoStream(SBFile &file)
{
    FUN_005e1d50(file, 0x4641524d, 4);
    unsigned short count;
    file.Access(&count, 2);
    for (unsigned short i = 0; i < count; ++i)
    {
        bool isLift;
        file.Access(&isLift, 1);
        if (isLift)
        {
            void *lift = new RHSectorBuilding;
            ((RHFastFindSector *)lift)->UnkSlot10(file, this);
            fastfind_lifts.InsertLast(lift);
            FUN_004e8bd0(static_cast<RHSector *>(lift), m_layerCount - 1, true);
        }
        else
        {
            unsigned short gates;
            file.Access(&gates, 2);
            for (unsigned short j = 0; j < gates; ++j)
            {
                RHUnk0051aa00 *gate = new RHUnk0051aa00;
                gate->Unk0051b2a0(file, 0);
                if (gate->m_88 != 0 && gate->m_88 != 3 && gate->m_88 != 7)
                    SBAssert(1, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0xc9b,
                        // STRING: GAME 0x006afc0c
                        "VERBOTEN : Non-building & non-lift doors must be of type DEFAULT or GATE (%d,%d) !",
                        gate->m_94.m_x, gate->m_94.m_y);
                void *value = gate;
                fastfind_gateObjects.InsertLast(value);
            }
        }
    }
    FUN_005e20c0(file);
}

// FUNCTION: GAME 0x004ebfe0
void RHFastFindGrid::FUN_004ebfe0(RHFastFindAddress point, unsigned short layer, bool mode)
{
    RHUnk005209d0 *const &pointValue = reinterpret_cast<RHUnk005209d0 *const &>(point);
    if (mode) {
        m_layerRecords.First()[layer].m_points.InsertLast(pointValue);
    }
    const char *position = reinterpret_cast<const char *>(point);
    short x = (short)*reinterpret_cast<const float *>(position + 4) >> 6;
    short y = (short)*reinterpret_cast<const float *>(position + 8) >> 6;
    if (x < 0) x = 0;
    else if (x >= m_width) x = m_width - 1;
    if (y < 0) y = 0;
    else if (y >= m_height) y = m_height - 1;
    unsigned long cell = (m_height * layer + y) * m_width + x;
    SBArray<RHUnk005209d0 *> &points = m_cellRecordArray.First()[cell].m_00;
    points.InsertCount(points.end(), 1, pointValue);
    points.m_changed = true;
}

inline RHUnk00520ae0 *CopyFastFindRepulsive(RHUnk00520ae0 *first, RHUnk00520ae0 *last, RHUnk00520ae0 *destination)
{
    for (; first != last; ++destination, ++first)
    {
        destination->Unk004fdc20(*first);
        destination->m_14.SBGeoVector2D::operator=(first->m_14);
        destination->m_1c.SBGeoVector2D::operator=(first->m_1c);
        destination->m_24 = first->m_24;
        destination->m_28 = first->m_28;
        destination->m_2c = first->m_2c;
        destination->m_30 = first->m_30;
        destination->m_34 = first->m_34;
        destination->m_35 = first->m_35;
        destination->m_36 = first->m_36;
        destination->m_37 = first->m_37;
        destination->m_38 = first->m_38;
        destination->m_id = first->m_id;
    }
    return destination;
}

namespace std
{
template <>
inline RHUnk00520ae0 *vector<RHUnk00520ae0>::erase(RHUnk00520ae0 *position)
{
    CopyFastFindRepulsive(position + 1, end(), position);
    _Destroy(_Last - 1, _Last);
    --_Last;
    return position;
}
}

// FUNCTION: GAME 0x004eca10
void RHFastFindGrid::DeleteStaticRepulsivePoint(unsigned long id)
{
    RHUnk00520ae0 *point = m_repulsivePoints.begin();
    unsigned short *layer = m_repulsiveLayers.begin();
    for (; point != m_repulsivePoints.end(); ++point, ++layer)
    {
        if (point->m_id == id)
        {
            m_repulsivePoints.erase(point);
            m_repulsiveLayers.erase(layer);
            return;
        }
    }
    SBAssert(0, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0xdcc,
        // STRING: GAME 0x006afc60
        "ACHTUNG : Trying to delete inexisting static repulsive point (ID : %d)", id);
}

struct RHFastFindRawNode
{
    RHFastFindRawNode *next;
    RHFastFindRawNode *previous;
    void *value;
};

void *FUN_0048f170(void *value);

// FUNCTION: GAME 0x004fc590
void RHFastFindGrid::EmptyAllScriptSectors()
{
    RHFastFindPointerArray &sectors = *(RHFastFindPointerArray *)((char *)this + 0x40e0);
    unsigned short count = sectors.size();
    for (unsigned short i = 0; i < count; ++i)
    {
        void *object = sectors[i];
        if (*(int *)((char *)object + 4) == 2)
        {
            char *owner = object ? (char *)object - 0xb8 : 0;
            RHFastFindRawNode *head = *(RHFastFindRawNode **)(owner + 0xd0);
            RHFastFindRawNode *next = head->next;
            while (next != head)
            {
                RHFastFindRawNode *node = next;
                next = next->next;
                FUN_0048f170(node);
                node->previous->next = node->next;
                node->next->previous = node->previous;
                ::operator delete(node);
                --*(int *)(owner + 0xd4);
            }
            *(char *)(owner + 0xdc) = 1;
        }
    }
}

static void UpdateClosestBorderPoint(SBGeoPoint2D &border, float &closest,
    const SBGeoPoint2D &position, const RHMobileUnk0060a820 &ray,
    const SBGeoSegment2D &edge, RHUnk0060fbf0 &intersection)
{
    if (edge.FUN_0060a980(ray))
    {
        intersection.FUN_0060fca0(edge.FUN_0060ad80(ray));
        if (intersection.FUN_0063b9a0() == 1)
        {
            const SBGeoPoint2D &point = *static_cast<const SBGeoPoint2D *>(intersection.FUN_0053bf20());
            float distance = position.Unk005fc110(point).Unk005fc6d0(1.0f);
            if (distance < closest)
            {
                closest = distance;
                border = point;
            }
        }
    }
}

// STUB: GAME 0x004fc8f0
void RHFastFindGrid::ComputeBorderPoint(SBGeoPoint2D *border, SBGeoPoint2D *outside,
    const SBGeoPoint2D *position, unsigned direction)
{
    RHUnk005fc3b0 step;
    step.Unk005fcd40((unsigned char)direction, 1.0f);
    RHMobileUnk0060a820 ray(*position, position->FUN_005fc200(step));
    SBGeoSegment2D edge(SBGeoPoint2D(0.0f, 0.0f), SBGeoPoint2D(0.0f, 0.0f));
    RHUnk0060fbf0 intersection;
    float closest = 1.0e15f;
    const SBGeoBoundingBox2D &bounds = m_box;
    const SBGeoPoint2D &min = bounds.m_p0;
    const SBGeoPoint2D &max = bounds.m_p1;
    const SBGeoPoint2D lowerRight(max.m_x, min.m_y);
    const SBGeoPoint2D upperLeft(min.m_x, max.m_y);

    edge.First() = min;
    edge.Second() = lowerRight;
    UpdateClosestBorderPoint(*border, closest, *position, ray, edge, intersection);
    edge.First() = lowerRight;
    edge.Second() = max;
    UpdateClosestBorderPoint(*border, closest, *position, ray, edge, intersection);
    edge.First() = max;
    edge.Second() = upperLeft;
    UpdateClosestBorderPoint(*border, closest, *position, ray, edge, intersection);
    edge.First() = upperLeft;
    edge.Second() = min;
    UpdateClosestBorderPoint(*border, closest, *position, ray, edge, intersection);

    SBGeoBoundingBox2D footprint(-50.0f, -70.0f, 50.0f, 20.0f);
    RHUnk005fc3b0 outward(step);
    outward.FUN_005fc4d0(-10.0f);
    *outside = *border;
    do
    {
        outside->FUN_005fc1e0(outward);
        SBGeoBoundingBox2D moved = footprint.FUN_006090d0(SBGeoVector2D(*outside));
        if (!bounds.m_flag || !moved.m_flag ||
            bounds.FUN_00607f00(SBGeoSegment2D(moved.m_p0, moved.m_p1).Line()))
            break;
    } while (true);
}

// FUNCTION: GAME 0x004fcfd0
void *RHFastFindGrid::GetPatch(void *value)
{
    unsigned short count = m_patches.size();
    if (*(void **)((char *)value + 0xb0))
        return *(void **)((char *)value + 0xb0);
    for (unsigned short i = 0; i < count; ++i)
    {
        void *patch = m_patches[i];
        RHFastFindPointerArray &doors = *(RHFastFindPointerArray *)((char *)patch + 0x158);
        void **first = *(void **volatile *)&doors.First();
        unsigned short doorCount = first == 0 ? 0 : doors.Last() - first;
        for (unsigned short j = 0; j < doorCount; ++j)
            if (doors[j] == value)
                return patch;
    }
    return 0;
}

struct RHUnk005c9010Iterator;
void FUN_005c9010(RHUnk005c9010Iterator &current, int distance, std::bidirectional_iterator_tag category);

#include "RHFastFindUniqueList.h"

inline void RHFastFindUniqueList::InsertLastCall(void *const &value)
{
    ((RHUnkListSeq *)this)->insert(RHSeqIter(Head()), (RHSequence *const &)value);
    m_changed = true;
}

DECOMP_SIZE_ASSERT(RHFastFindUniqueList, 0x24)
DECOMP_SIZE_ASSERT(RHFastFindUniqueList::Iterator, 0x04)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindUniqueList, head) == 0x04)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindUniqueList, count) == 0x08)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindUniqueList, m_current) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindUniqueList, m_changed) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindUniqueNode, value) == 0x08)
DECOMP_SIZE_ASSERT(SBListUnique<RHUnk0051f0f0 *>, 0x24)
DECOMP_STATIC_ASSERT(offsetof(SBListUnique<RHUnk0051f0f0 *>, m_current) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(SBListUnique<RHUnk0051f0f0 *>, m_20) == 0x20)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0051f0f0, m_00) == 0x04)

#include "SBUIInputFieldBoxCalls.h"

#include "RHUnk00608f10.h"

class RHEngine;
extern RHEngine *g_pEngine;


class RHScriptBatchCalls
{
public:
    int Unk004ec910(void *, float, float, int);
};

void FUN_004fd680(RHUnk00520ae0 *destination, const RHUnk00520ae0 &other);

inline RHUnk00520ae0 *CopyConstructFastFindRepulsive(const RHUnk00520ae0 *first, const RHUnk00520ae0 *last, RHUnk00520ae0 *destination)
{
    for (; first != last; ++destination, ++first)
        FUN_004fd680(destination, *first);
    return destination;
}

inline void FillConstructFastFindRepulsive(RHUnk00520ae0 *destination, unsigned count, const RHUnk00520ae0 &value)
{
    for (; count > 0; --count, ++destination)
        FUN_004fd680(destination, value);
}

DECOMP_SIZE_ASSERT(RHUnk005209d0, 0x14)
DECOMP_SIZE_ASSERT(RHUnk00520ae0, 0x40)
DECOMP_SIZE_ASSERT(std::vector<RHUnk00520ae0>, 0x10)

#include "RHFastFindCell.h"

class RHMask
{
public:
    RHMask();
    ~RHMask();
    void InitializeFromProtoStream(SBFile &file, RHFastFindGrid *grid);
    bool IsAppliedToPointCharacter(const SBGeoPoint2D &point) const;
    bool IsAppliedToPoint(const RHUnk00613e90 &point, bool flag) const;

    undefined m_00[4];
    unsigned long m_flags;
    undefined m_08[0x88];
};

// STUB: GAME 0x004e74a0
RHFastFindGrid::RHFastFindGrid()
    : m_sectors(std::allocator<RHSector *>()),
      m_gates(std::allocator<void *>()),
      m_patches(std::allocator<RHPatch *>()),
      m_40c0(std::allocator<void *>()),
      m_40e0(std::allocator<void *>()),
      m_4100(std::allocator<void *>()),
      m_materials(std::allocator<void *>()),
      m_4140(std::allocator<void *>()),
      m_4160(std::allocator<SBGeoVector2D>()),
      m_repulsivePoints(std::allocator<RHUnk00520ae0>()),
      m_repulsiveLayers(std::allocator<unsigned short>())
{
    m_width = 0;
    m_height = 0;
    m_layerCount = 0;
    g_unk0x6c0a9c = this;
    RHFastFindSlot *slot = m_slots;
    unsigned remaining = sizeof(m_slots) / sizeof(*slot);
    do
    {
        slot++->m_occupied = false;
    } while (--remaining);
}

// SYNTHETIC: GAME 0x004e76d0
// RHFastFindGrid::`scalar deleting destructor'

inline void RHFastFindPointerArray::RemoveAll()
{
    void **next = FUN_004598e0(end(), end(), begin());
    typedef std::vector<void *> Storage;
    void (Storage::*destroy)(void **, void **) = &RHFastFindPointerArray::_Destroy;
    (this->*destroy)(next, end());
    Last() = next;
    m_changed = true;
}

// STUB: GAME 0x004e76f0
RHFastFindGrid::~RHFastFindGrid()
{
    delete static_cast<RHUnk005a3450 *>(m_projectionAreas[0]);
    unsigned short layerCount = m_layerCount + 1;
    if (layerCount > 0) {
        unsigned layer = 0;
        unsigned layersRemaining = layerCount;
        do {
#define RH_DESTROY_LAYER_ITEMS(Count, Items) \
        { \
            unsigned short count = m_layers[layer].Count; \
            if (count > 0) { \
                unsigned i = 0; \
                unsigned remaining = count; \
                do { \
                    delete m_layers[layer].Items[i]; \
                    ++i; \
                } while (--remaining); \
            } \
            operator delete(m_layers[layer].Items); \
        }
            RH_DESTROY_LAYER_ITEMS(m_pointCount, m_points)
            RH_DESTROY_LAYER_ITEMS(m_lineCount, m_lines)
            RH_DESTROY_LAYER_ITEMS(m_maskCount, m_masks)
            RH_DESTROY_LAYER_ITEMS(m_obstacleCount, m_obstacles)
            RH_DESTROY_LAYER_ITEMS(m_pathCount, m_paths)
#undef RH_DESTROY_LAYER_ITEMS
            operator delete(m_layers[layer].m_sectors);
            ++layer;
        } while (--layersRemaining);
    }
    unsigned short sectorCount = m_sectors.size();
    if (sectorCount > 0) {
        unsigned sector = 0;
        unsigned remaining = sectorCount;
        do {
            delete m_sectors.First()[sector];
            ++sector;
        } while (--remaining);
    }
    unsigned short gateCount = m_gates.size();
    if (gateCount > 0) {
        unsigned index = 0;
        unsigned remaining = gateCount;
        do {
            RHUnk0051a5e0 *gate = static_cast<RHUnk0051a5e0 *>(m_gates.First()[index]);
            if (gate) {
                gate->~RHUnk0051a5e0();
                operator delete(gate);
            }
            ++index;
        } while (--remaining);
    }
    unsigned short linkCount = g_gateLinks.size();
    if (linkCount > 0) {
        unsigned link = 0;
        unsigned remaining = linkCount;
        do {
            reinterpret_cast<RHProfileListCursor &>(g_gateLinks).GoTo(link);
            delete *g_gateLinks.m_cursor;
            ++link;
        } while (--remaining);
    }
    typedef std::list<RHGateLink *> GateLinks;
    GateLinks::iterator (GateLinks::*eraseLinks)(GateLinks::iterator, GateLinks::iterator) = &GateLinks::erase;
    (g_gateLinks.*eraseLinks)(g_gateLinks.begin(), g_gateLinks.end());
    g_gateLinks.m_dirty = true;

    unsigned short cellCount = (unsigned short)(m_height * m_width) * layerCount;
    if (cellCount > 0) {
        unsigned cell = 0;
        unsigned remaining = cellCount;
        do {
            if (m_cells[cell].m_lineCount) operator delete(m_cells[cell].m_lines);
            if (m_cells[cell].m_pointCount) operator delete(m_cells[cell].m_points);
            if (m_cells[cell].m_obstacleCount) operator delete(m_cells[cell].m_obstacles);
            if (m_cells[cell].m_localPointCount) operator delete(m_cells[cell].m_localPoints);
            if (m_cells[cell].m_extraCount) operator delete(m_cells[cell].m_extraValues);
            ++cell;
        } while (--remaining);
    }
    operator delete(m_cells);
    operator delete(m_layers);
    m_4100.RemoveAll();
}

#include "SBGeoSegment2D.h"
#include "RHTransientPointerList.h"
#include "RHMalignityGeometryCalls.h"
#include <stddef.h>

struct RHFastFindRepulsiveOwner
{
    undefined m_00[0x50];
    undefined *m_position;
    undefined m_54[0xf0];
    RHFastFindPointerArray m_points;
    RHFastFindPointerArray m_lines;
    undefined m_184[0x28];
    SBGeoBoundingBox2D m_bounds;
};

struct RHFastFindRepulsiveOwnerArray
{
    RHFastFindRepulsiveOwner **m_first;
    RHFastFindRepulsiveOwner **m_last;
    RHFastFindRepulsiveOwner *&operator[](unsigned index)
    {
        RHFastFindRepulsiveOwner **first = *(RHFastFindRepulsiveOwner **volatile *)&m_first;
        return first[index];
    }
};

DECOMP_STATIC_ASSERT(offsetof(RHFastFindRepulsiveOwner, m_position) == 0x50)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindRepulsiveOwner, m_points) == 0x144)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindRepulsiveOwner, m_lines) == 0x164)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindRepulsiveOwner, m_bounds) == 0x1ac)
DECOMP_SIZE_ASSERT(RHFastFindRepulsiveOwnerArray, 0x08)

// FUNCTION: GAME 0x004e8ae0
void RHFastFindGrid::FUN_004e8ae0(SBListUnique<RHSector *> &output, unsigned short layer, const SBGeoBoundingBox2D &box, unsigned long mask)
{
    const float *bounds = (const float *)&box;
    short firstX = (short)bounds[0] >> 6;
    short firstY = (short)bounds[1] >> 6;
    short lastX = (short)bounds[2] >> 6;
    short lastY = (short)bounds[3] >> 6;
    unsigned long cell = (m_height * layer + firstY) * m_width + firstX;
    int skip = m_width - (lastX - firstX) - 1;
    if ((unsigned short)firstY <= (unsigned short)lastY)
    {
        unsigned long rows = (unsigned short)lastY - (unsigned short)firstY + 1;
        do
        {
            if ((unsigned short)firstX <= (unsigned short)lastX)
            {
                unsigned long columns = (unsigned short)lastX - (unsigned short)firstX + 1;
                do
                {
                    FUN_004e89d0(output, cell, mask);
                    ++cell;
                } while (--columns);
            }
            cell += skip;
        } while (--rows);
    }
}

// Parked: frame is 0x28 rather than 0x24; owner/output registers and uniqueness-search scheduling differ.
// STUB: GAME 0x004ec240
void RHFastFindGrid::FUN_004ec240(RHFastFindUniqueList &output, unsigned short layer, const SBGeoBoundingBox2D &box, unsigned long mask)
{
    RHFastFindRepulsiveOwnerArray &owners = *(RHFastFindRepulsiveOwnerArray *)((char *)g_pEngine + 0x497c);
    unsigned short count = owners.m_first == 0 ? 0 : *(RHFastFindRepulsiveOwner ***)((char *)g_pEngine + 0x4980) - owners.m_first;
    for (unsigned short i = 0; i < count; ++i) {
        RHFastFindRepulsiveOwner *owner = owners[i];
        if (*(unsigned short *)(owner->m_position + 0xde) != layer) continue;
        if (!(unsigned char)((RHUnk00608f10 *)&owner->m_bounds)->FUN_00608f10((void *)&box)) continue;
        unsigned short lineCount = owner->m_lines.size();
        if (lineCount > 0) {
            for (unsigned short j = 0; j < lineCount; ++j) {
                void **first = *(void **volatile *)&owner->m_lines.First();
                RHUnk0051f0f0 *value = (RHUnk0051f0f0 *)first[j];
                bool intersects = ((SBUIInputFieldBoxCalls *)&box)->FUN_00608450(SBGeoSegment2D(*value));
                if (intersects) {
                    void *copy = value;
                    if (output.Find(copy) == -1) output.InsertLastExternal(copy);
                }
            }
        }
    }
}

// FUNCTION: GAME 0x004ec450
void RHFastFindGrid::FUN_004ec450(RHFastFindUniqueList &output, unsigned long cell, unsigned long mask)
{
    RHFastFindCell &entry = m_cells[cell];
    void **first = *(void **volatile *)&entry.m_localPoints;
    unsigned short count = entry.m_localPointCount;
    if (count > 0)
    {
        void **values = first;
        unsigned long remaining = count;
        do
        {
            void *value = *values;
            if (*(bool *)((char *)value + 0x10) && (*(unsigned long *)((char *)value + 0xc) & mask) == mask)
                if (output.Find(value) == -1) output.InsertLast(value);
            ++values;
        } while (--remaining);
    }
}

// FUNCTION: GAME 0x004ec560
void RHFastFindGrid::FUN_004ec560(RHFastFindUniqueList &output, unsigned short layer, const SBGeoBoundingBox2D &box, unsigned long mask)
{
    const float *bounds = (const float *)&box;
    short firstX = (short)bounds[0] >> 6;
    short firstY = (short)bounds[1] >> 6;
    short lastX = (short)bounds[2] >> 6;
    short lastY = (short)bounds[3] >> 6;
    if (firstX < 0) firstX = 0;
    else if (firstX >= m_width) firstX = m_width - 1;
    if (firstY < 0) firstY = 0;
    else if (firstY >= m_height) firstY = m_height - 1;
    if (lastX < 0) lastX = 0;
    else if (lastX >= m_width) lastX = m_width - 1;
    if (lastY < 0) lastY = 0;
    else if (lastY >= m_height) lastY = m_height - 1;
    unsigned long cell = (m_height * layer + firstY) * m_width + firstX;
    int skip = m_width - (lastX - firstX) - 1;
    for (unsigned short y = firstY; y <= (unsigned short)lastY; ++y) {
        for (unsigned short x = firstX; x <= (unsigned short)lastX; ++x, ++cell)
            FUN_004ec450(output, cell, mask);
        cell += skip;
    }
    if (mask & 2) FUN_004ec240(output, layer, box, mask);
}

// Parked: frame is 0x28 rather than 0x24; owner/output registers and uniqueness-search scheduling differ.
// STUB: GAME 0x004ec700
void RHFastFindGrid::FUN_004ec700(RHFastFindUniqueList &output, unsigned short layer, const SBGeoSegment2D &segment, unsigned long mask)
{
    RHFastFindRepulsiveOwnerArray &owners = *(RHFastFindRepulsiveOwnerArray *)((char *)g_pEngine + 0x497c);
    unsigned short count = owners.m_first == 0 ? 0 : *(RHFastFindRepulsiveOwner ***)((char *)g_pEngine + 0x4980) - owners.m_first;
    for (unsigned short i = 0; i < count; ++i) {
        RHFastFindRepulsiveOwner *owner = owners[i];
        if (*(unsigned short *)(owner->m_position + 0xde) != layer) continue;
        if (!(unsigned char)((RHUnk00608f10 *)((char *)owner + 0x128))->FUN_00608f10((void *)&segment)) continue;
        unsigned short lineCount = owner->m_lines.size();
        if (lineCount > 0) {
            for (unsigned short j = 0; j < lineCount; ++j) {
                void **first = *(void **volatile *)&owner->m_lines.First();
                RHUnk0051f0f0 *value = (RHUnk0051f0f0 *)first[j];
                bool intersects = ((SBGeoBoundingBox2D *)&segment)->FUN_00608650(SBGeoSegment2D(*value));
                if (intersects) {
                    void *copy = value;
                    if (output.Find(copy) == -1) output.InsertLastExternal(copy);
                }
            }
        }
    }
}

// Parked: frame is 0x48 rather than 0x60; coordinate spills, temporary lifetime and insertion entity differ.
// STUB: GAME 0x004ec910
int RHScriptBatchCalls::Unk004ec910(void *location, float radius, float strength, int flags)
{
    RHUnk00522470 *point = (RHUnk00522470 *)location;
    RHFastFindGrid *grid = (RHFastFindGrid *)this;
    float x = ((float *)point)[1];
    float y = ((float *)point)[2];
    RHUnk00520ae0 value(SBGeoPoint2D(x, y), radius, strength);
    unsigned bits = flags;
    ((char *)&value)[0x35] = (unsigned char)bits & 1;
    ((char *)&value)[0x37] = (unsigned char)(bits >> 2) & 1;
    ((char *)&value)[0x36] = (unsigned char)(bits >> 1) & 1;
    ((char *)&value)[0x38] = (unsigned char)(bits >> 3) & 1;
    void (std::vector<RHUnk00520ae0>::*insert)(RHUnk00520ae0 *, unsigned, const RHUnk00520ae0 &) = &std::vector<RHUnk00520ae0>::insert;
    (grid->m_repulsivePoints.*insert)(grid->m_repulsivePoints.end(), 1, value);
    unsigned short layer = point->m_layer;
    void (std::vector<unsigned short>::*insertLayer)(unsigned short *, unsigned, const unsigned short &) = &std::vector<unsigned short>::insert;
    (grid->m_repulsiveLayers.*insertLayer)(grid->m_repulsiveLayers.end(), 1, layer);
    return *(unsigned long *)((char *)&value + 0x3c);
}

// FUNCTION: GAME 0x004ecb50
bool RHFastFindGrid::FUN_004ecb50(RHFastFindUniqueList &output, unsigned short layer, const SBGeoBoundingBox2D &box, unsigned long kind)
{
    unsigned index = 0;
    for (RHUnk00520ae0 *point = m_repulsivePoints.begin(); point != m_repulsivePoints.end(); ++index, ++point) {
        if (m_repulsiveLayers[index] != layer) continue;
        if (((kind == 12 && point->m_35) || (kind == 20 && point->m_36) ||
             (kind == 4 && point->m_37) || (kind == 0 && point->m_38)) &&
            box.FUN_00608400(*(SBGeoPoint2D *)(point ? (char *)point + 4 : 0)))
            output.InsertLast(point);
    }
    return true;
}

// FUNCTION: GAME 0x004ecc60
bool RHFastFindGrid::FUN_004ecc60(RHFastFindUniqueList &owners, RHFastFindUniqueList &points, RHFastFindUniqueList &lines, unsigned short layer, const SBGeoBoundingBox2D &box)
{
    bool found = false;
    RHFastFindRepulsiveOwner ***first = (RHFastFindRepulsiveOwner ***)((char *)g_pEngine + 0x497c);
    RHFastFindRepulsiveOwner ***last = (RHFastFindRepulsiveOwner ***)((char *)g_pEngine + 0x4980);
    unsigned short count = *first == 0 ? 0 : *last - *first;
    for (unsigned short i = 0; i < count; ++i) {
        RHFastFindRepulsiveOwner *owner = (*first)[i];
        if (*(unsigned short *)(owner->m_position + 0xde) != layer) continue;
        bool added = false;
        if (!(unsigned char)((RHUnk00608f10 *)&owner->m_bounds)->FUN_00608f10((void *)&box)) continue;
        unsigned short lineCount = owner->m_lines.size();
        for (unsigned short j = 0; j < lineCount; ++j) {
            void **lineValues = *(void **volatile *)&owner->m_lines.First();
            void *line = lineValues[j];
            bool intersects = box.FUN_00608650(SBGeoSegment2D(
                *(const SBGeoSegment2D *)(line ? (char *)line + 4 : 0)));
            if (intersects) {
                lines.InsertLastCall(line);
                if (!added) {
                    void *value = owner;
                    owners.InsertLastCall(value);
                    added = true;
                    found = true;
                }
            }
        }
        unsigned short pointCount = owner->m_points.size();
        for (unsigned short k = 0; k < pointCount; ++k) {
            void **pointValues = *(void **volatile *)&owner->m_points.First();
            void *value = pointValues[k];
            bool intersects = box.FUN_00608400(SBGeoPoint2D(*(SBGeoPoint2D *)(value ? (char *)value + 4 : 0)));
            if (intersects) {
                points.InsertLast(value);
                if (!added) {
                    owners.InsertLast(owner);
                    added = true;
                    found = true;
                }
            }
        }
    }
    return found;
}

// FUNCTION: GAME 0x004ecf60
void RHFastFindGrid::FUN_004ecf60(RHFastFindUniqueList &output, unsigned long cell, unsigned long mask)
{
    RHFastFindCell &entry = m_cells[cell];
    void **first = *(void **volatile *)&entry.m_lines;
    unsigned short count = entry.m_lineCount;
    if (count > 0)
    {
        void **values = first;
        unsigned long remaining = count;
        do
        {
            void *value = *values;
            if (*(bool *)((char *)value + 0x18) && (*(unsigned long *)((char *)value + 0x14) & mask) == mask)
                if (output.Find(value) == -1) output.InsertLast(value);
            ++values;
        } while (--remaining);
    }
}

// FUNCTION: GAME 0x004ed070
void RHFastFindGrid::FUN_004ed070(RHFastFindUniqueList &output, unsigned short layer, const SBGeoBoundingBox2D &box, unsigned long mask)
{
    int previousCount = output.GetSize();
    const float *bounds = (const float *)&box;
    short firstX = (short)bounds[0] >> 6;
    short firstY = (short)bounds[1] >> 6;
    short lastX = (short)bounds[2] >> 6;
    short lastY = (short)bounds[3] >> 6;
    if (firstX < 0) firstX = 0;
    else if (firstX >= m_width) firstX = m_width - 1;
    if (firstY < 0) firstY = 0;
    else if (firstY >= m_height) firstY = m_height - 1;
    if (lastX < 0) lastX = 0;
    else if (lastX >= m_width) lastX = m_width - 1;
    if (lastY < 0) lastY = 0;
    else if (lastY >= m_height) lastY = m_height - 1;
    unsigned long cell = (m_height * layer + firstY) * m_width + firstX;
    int skip = m_width - (lastX - firstX) - 1;
    for (unsigned short y = firstY; y <= (unsigned short)lastY; ++y) {
        for (unsigned short x = firstX; x <= (unsigned short)lastX; ++x, ++cell)
            FUN_004ecf60(output, cell, mask);
        cell += skip;
    }
    unsigned short count = output.GetSize();
    for (unsigned short i = previousCount; i < count; ++i) {
        ((RHSeqList *)&output)->GoTo(i);
        void *value = output.m_current.node->value;
        if (!static_cast<RHUnk0051f0f0 *>(value)->FUN_0060ad50(box)) {
            output.Remove(i);
            --i;
            --count;
        }
    }
}

// FUNCTION: GAME 0x004ed370
void RHFastFindGrid::FUN_004ed370(RHFastFindUniqueList &output, unsigned short layer, const SBGeoSegment2D &segment, unsigned long mask)
{
    SBGeoPoint2D point;
    SBGeoBoundingBox2D box;
    int previousCount = output.GetSize();
    box.FUN_00607e30(segment);
    const float *bounds = (const float *)&box;
    short firstX = (short)bounds[0] >> 6;
    short firstY = (short)bounds[1] >> 6;
    short lastX = (short)bounds[2] >> 6;
    short lastY = (short)bounds[3] >> 6;
    if (firstX < 0) firstX = 0;
    else if (firstX >= m_width) firstX = m_width - 1;
    if (firstY < 0) firstY = 0;
    else if (firstY >= m_height) firstY = m_height - 1;
    if (lastX < 0) lastX = 0;
    else if (lastX >= m_width) lastX = m_width - 1;
    if (lastY < 0) lastY = 0;
    else if (lastY >= m_height) lastY = m_height - 1;
    unsigned long cell = (m_height * layer + firstY) * m_width + firstX;
    int skip = m_width - (lastX - firstX) - 1;
    for (unsigned short y = firstY; y <= lastY; ++y) {
        for (unsigned short x = firstX; x <= lastX; ++cell, ++x) {
            point.m_x = (float)(x << 6);
            point.m_y = (float)(y << 6);
            box.FUN_00609050(point, point.Unk005fc190(*(SBGeoPoint2D *)g_unk0x006c0aa8));
            if (segment.FUN_0060ad50(box)) FUN_004ecf60(output, cell, mask);
        }
        cell += skip;
    }
    unsigned short count = output.GetSize();
    for (unsigned short i = previousCount; i < count; ++i) {
        ((RHSeqList *)&output)->GoTo(i);
        void *value = output.m_current.node->value;
        if (!((SBGeoSegment2D *)((char *)value + 4))->IsIntersecting((const SBGeoSegment2D &)segment)) {
            ((RHSeqList *)&output)->GoTo(i);
            RHFastFindUniqueNode *node = output.m_current.node;
            node->previous->next = node->next;
            node->next->previous = node->previous;
            operator delete(node);
            --output.count;
            output.m_changed = true;
            --i;
            --count;
        }
    }
}

// FUNCTION: GAME 0x004ed690
void RHFastFindGrid::FUN_004ed690(RHFastFindLine *line, unsigned short layer, bool mode)
{
    SBGeoPoint2D point;
    SBGeoBoundingBox2D box;
    if (mode) {
        m_layerRecords[layer].m_lines.InsertLast(line);
    }
    short firstX = (short)line->FUN_0051f470() >> 6;
    short firstY = (short)line->FUN_0051f490() >> 6;
    short lastX = (short)line->FUN_0051f450() >> 6;
    short lastY = (short)line->FUN_0051f4b0() >> 6;
    if (firstX < 0) firstX = 0;
    else if (firstX >= m_width) firstX = m_width - 1;
    if (firstY < 0) firstY = 0;
    else if (firstY >= m_height) firstY = m_height - 1;
    if (lastX < 0) lastX = 0;
    else if (lastX >= m_width) lastX = m_width - 1;
    if (lastY < 0) lastY = 0;
    else if (lastY >= m_height) lastY = m_height - 1;
    unsigned long cell = (m_height * layer + firstY) * m_width + firstX;
    int skip = m_width - (lastX - firstX) - 1;
    unsigned short endX = lastX;
    unsigned short startX = firstX;
    for (unsigned short y = firstY; y <= (unsigned short)lastY; ++y) {
        for (unsigned short x = startX; x <= endX; ++cell, ++x) {
            point.m_x = (float)(x << 6);
            point.m_y = (float)(y << 6);
            box.FUN_00609050(point, point.Unk005fc190(*(SBGeoPoint2D *)g_unk0x006c0aa8));
            if (line->FUN_0060ad50(box)) {
                RHFastFindCellLines &lines = m_cellRecordArray[cell].m_20;
                SBVectorAppend<unsigned long>(lines, reinterpret_cast<const unsigned long &>(line));
                lines.m_changed = true;
            }
        }
        cell += skip;
    }
}

// FUNCTION: GAME 0x004ed9b0
void RHFastFindGrid::FUN_004ed9b0(SBFile &file)
{
    FUN_005e1d50(file, 0x30303720, 2);
    unsigned short count;
    unsigned short layer;
    file.Access(&count, 2);
    for (unsigned short i = 0; i < count; ++i) {
        RHFastFindLine *line = new RHFastFindLine;
        line->FUN_0051faf0(file, *(RHFastFindPointerArray *)((char *)this + 0x4140));
        file.Access(&layer, 2);
        FUN_004ed690(line, layer, true);
    }
    FUN_005e20c0(file);
}

// FUNCTION: GAME 0x004eda80
void RHFastFindGrid::FUN_004eda80(RHMask *value, unsigned short layer, bool mode)
{
    SBGeoBoundingBox2D box;
    if (mode)
        m_layerRecords[layer].m_masks.InsertLast(value);
    ((RHMobileUnk00607da0 *)&box)->FUN_00607da0(*(RHMobileUnk00607da0 *)((char *)value + 8));
    short firstX = (short)box.m_p0.m_x >> 6;
    short firstY = (short)box.m_p0.m_y >> 6;
    short lastX = (short)box.m_p1.m_x >> 6;
    short lastY = (short)box.m_p1.m_y >> 6;
    if (firstX < 0) firstX = 0;
    else if (firstX >= m_width) firstX = m_width - 1;
    if (firstY < 0) firstY = 0;
    else if (firstY >= m_height) firstY = m_height - 1;
    if (lastX < 0) lastX = 0;
    else if (lastX >= m_width) lastX = m_width - 1;
    if (lastY < 0) lastY = 0;
    else if (lastY >= m_height) lastY = m_height - 1;
    unsigned long cell = (m_height * layer + firstY) * m_width + firstX;
    int skip = m_width - (lastX - firstX) - 1;
    for (unsigned short y = firstY; y <= (unsigned short)lastY; ++y)
    {
        for (unsigned short x = firstX; x <= (unsigned short)lastX; ++x, ++cell)
            m_cellRecordArray[cell].m_masks.InsertLast(value);
        cell += skip;
    }
}

// FUNCTION: GAME 0x004edcf0
void RHFastFindGrid::FUN_004edcf0(RHFastFindUniqueList &output, unsigned long cell, unsigned long mask)
{
    RHFastFindCell &entry = m_cells[cell];
    void **first = *(void **volatile *)&entry.m_points;
    unsigned short count = entry.m_pointCount;
    if (count > 0)
    {
        void **values = first;
        unsigned long remaining = count;
        do
        {
            void *value = *values;
            if (*(bool *)value && (*(unsigned long *)((char *)value + 4) & mask) == mask)
                if (output.Find(value) == -1) output.InsertLast(value);
            ++values;
        } while (--remaining);
    }
}

// FUNCTION: GAME 0x004ede00
void RHFastFindGrid::FUN_004ede00(RHFastFindUniqueList &output, unsigned short layer, const SBGeoBoundingBox2D &box, void *point)
{
    int previousCount = output.GetSize();
    const float *bounds = (const float *)&box;
    short firstX = (short)bounds[0] >> 6;
    short firstY = (short)bounds[1] >> 6;
    short lastX = (short)bounds[2] >> 6;
    short lastY = (short)bounds[3] >> 6;
    if (firstX < 0) firstX = 0;
    else if (firstX >= m_width) firstX = m_width - 1;
    if (firstY < 0) firstY = 0;
    else if (firstY >= m_height) firstY = m_height - 1;
    if (lastX < 0) lastX = 0;
    else if (lastX >= m_width) lastX = m_width - 1;
    if (lastY < 0) lastY = 0;
    else if (lastY >= m_height) lastY = m_height - 1;
    unsigned long cell = (m_height * layer + firstY) * m_width + firstX;
    int skip = m_width - (lastX - firstX) - 1;
    for (unsigned short y = firstY; y <= (unsigned short)lastY; ++y)
    {
        for (unsigned short x = firstX; x <= (unsigned short)lastX; ++x, ++cell)
            FUN_004edcf0(output, cell, 1);
        cell += skip;
    }
    unsigned short count = output.GetSize();
    if (count != 0)
    {
        for (unsigned short i = previousCount; i < count; ++i)
        {
            ((RHSeqList *)&output)->GoTo(i);
            void *value = output.m_current.node->value;
            if (!(unsigned char)((RHUnk00608f10 *)((char *)value + 8))->FUN_00608f10((void *)&box) ||
                !((RHMask *)value)->IsAppliedToPointCharacter(*(const SBGeoPoint2D *)point))
            {
                output.Remove(i);
                --i;
                --count;
            }
        }
    }
}

// Parked: inlined list-seek register allocation differs after center-point construction.
// STUB: GAME 0x004ee120
void RHFastFindGrid::FUN_004ee120(RHFastFindUniqueList &output, unsigned short layer, const SBGeoBoundingBox2D &box, void *point, undefined4 mode)
{
    int previousCount = output.GetSize();
    const float *bounds = (const float *)&box;
    short firstX = (short)bounds[0] >> 6;
    short firstY = (short)bounds[1] >> 6;
    short lastX = (short)bounds[2] >> 6;
    short lastY = (short)bounds[3] >> 6;
    if (firstX < 0) firstX = 0;
    else if (firstX >= m_width) firstX = m_width - 1;
    if (firstY < 0) firstY = 0;
    else if (firstY >= m_height) firstY = m_height - 1;
    if (lastX < 0) lastX = 0;
    else if (lastX >= m_width) lastX = m_width - 1;
    if (lastY < 0) lastY = 0;
    else if (lastY >= m_height) lastY = m_height - 1;
    unsigned long cell = (m_height * layer + firstY) * m_width + firstX;
    int skip = m_width - (lastX - firstX) - 1;
    for (unsigned short y = firstY; y <= (unsigned short)lastY; ++y)
    {
        for (unsigned short x = firstX; x <= (unsigned short)lastX; ++x, ++cell)
            FUN_004edcf0(output, cell, 2);
        cell += skip;
    }
    unsigned short count = output.GetSize();
    if (count != 0)
    {
        SBGeoPoint2D center = box.FUN_00608f40();
        for (unsigned short i = previousCount; i < count; ++i)
        {
            ((RHSeqList *)&output)->GoTo(i);
            void *value = output.m_current.node->value;
            if (!(unsigned char)((RHUnk00608f10 *)((char *)value + 8))->FUN_00608f10((void *)&box) ||
                !((RHMask *)value)->IsAppliedToPoint(*(const RHUnk00613e90 *)point, *(const bool *)&mode))
            {
                output.Remove(i);
                --i;
                --count;
            }
        }
    }
}

// FUNCTION: GAME 0x004ee470
void RHFastFindGrid::FUN_004ee470(RHFastFindUniqueList &output, unsigned short layer, const SBGeoBoundingBox2D &box)
{
    int previousCount = output.GetSize();
    const float *bounds = (const float *)&box;
    short firstX = (short)bounds[0] >> 6;
    short firstY = (short)bounds[1] >> 6;
    short lastX = (short)bounds[2] >> 6;
    short lastY = (short)bounds[3] >> 6;
    if (firstX < 0) firstX = 0;
    else if (firstX >= m_width) firstX = m_width - 1;
    if (firstY < 0) firstY = 0;
    else if (firstY >= m_height) firstY = m_height - 1;
    if (lastX < 0) lastX = 0;
    else if (lastX >= m_width) lastX = m_width - 1;
    if (lastY < 0) lastY = 0;
    else if (lastY >= m_height) lastY = m_height - 1;
    unsigned long cell = (m_height * layer + firstY) * m_width + firstX;
    int skip = m_width - (lastX - firstX) - 1;
    for (unsigned short y = firstY; y <= (unsigned short)lastY; ++y)
    {
        for (unsigned short x = firstX; x <= (unsigned short)lastX; ++x, ++cell)
            FUN_004edcf0(output, cell, 4);
        cell += skip;
    }
    unsigned short count = output.GetSize();
    for (unsigned short i = previousCount; i < count; ++i)
    {
        ((RHSeqList *)&output)->GoTo(i);
        void *value = output.m_current.node->value;
        if (!(unsigned char)((RHUnk00608f10 *)((char *)value + 8))->FUN_00608f10((void *)&box))
        {
            output.Remove(i);
            --i;
            --count;
        }
    }
}

// Parked: mask-check snapshot registers and copy differ.
// STUB: GAME 0x004ee770
void RHFastFindGrid::FUN_004ee770(RHObstaclePointerList &output, unsigned long cell, unsigned long mask)
{
    RHFastFindCell &entry = m_cells[cell];
    void **first = *(void **volatile *)&entry.m_obstacles;
    unsigned short count = entry.m_obstacleCount;
    if (count > 0)
    {
        void **values = first;
        unsigned long remaining = count;
        do
        {
            RHUnk005a3450 *value = static_cast<RHUnk005a3450 *>(*values);
            if (value->m_enabled && (value->m_flags & mask) == mask)
                if (output.FindForward(value) == -1) output.InsertLastInline(value);
            ++values;
        } while (--remaining);
    }
}

struct RHFastFindMobileOwner
{
    undefined m_00[0x50];
    undefined *m_position;
    undefined m_54[0x7c];
    RHUnk005a3450 **m_first;
    RHUnk005a3450 **m_last;
    undefined m_d8[0xd4];
    SBGeoBoundingBox2D m_bounds;
};

struct RHFastFindMobileArray
{
    RHFastFindMobileOwner **m_first;
    RHFastFindMobileOwner **m_last;
    int Size() { return m_first == 0 ? 0 : m_last - m_first; }
    RHFastFindMobileOwner *&operator[](unsigned index)
    {
        RHFastFindMobileOwner **first = *(RHFastFindMobileOwner **volatile *)&m_first;
        return first[index];
    }
};

class RHEngine;
extern RHEngine *g_pEngine;

// FUNCTION: GAME 0x004ee880
void RHFastFindGrid::FUN_004ee880(RHObstaclePointerList &output, unsigned short layer, const SBGeoBoundingBox2D &box, unsigned long mask)
{
    RHFastFindMobileArray &owners = *(RHFastFindMobileArray *)((char *)g_pEngine + 0x497c);
    unsigned short count = owners.m_first == 0 ? 0 : *(RHFastFindMobileOwner ***)((char *)g_pEngine + 0x4980) - owners.m_first;
    for (unsigned short i = 0; i < count; ++i)
    {
        RHFastFindMobileOwner *owner = owners[i];
        if (*(unsigned short *)(owner->m_position + 0xde) == layer &&
            (unsigned char)((RHUnk00608f10 *)&owner->m_bounds)->FUN_00608f10((void *)&box))
        {
            unsigned short obstacleCount = owner->m_first == 0 ? 0 : owner->m_last - owner->m_first;
            for (unsigned short j = 0; j < obstacleCount; ++j)
            {
                RHUnk005a3450 *value = owner->m_first[j];
                if ((unsigned char)((RHUnk00608f10 *)&box)->FUN_00608f10(&value->m_bounds))
                {
                    if (output.FindForward(value) == -1)
                        output.InsertLastWithConstruct(value);
                }
            }
        }
    }
}

// FUNCTION: GAME 0x004eea50
void RHFastFindGrid::FUN_004eea50(RHObstaclePointerList &output, unsigned short layer, const SBGeoSegment2D &segment, unsigned long mask)
{
    RHFastFindMobileArray &owners = *(RHFastFindMobileArray *)((char *)g_pEngine + 0x497c);
    unsigned short count = owners.m_first == 0 ? 0 : *(RHFastFindMobileOwner ***)((char *)g_pEngine + 0x4980) - owners.m_first;
    for (unsigned short i = 0; i < count; ++i)
    {
        RHFastFindMobileOwner *owner = owners[i];
        if (*(unsigned short *)(owner->m_position + 0xde) == layer &&
            owner->m_bounds.FUN_00608650(segment))
        {
            unsigned short obstacleCount = owner->m_first == 0 ? 0 : owner->m_last - owner->m_first;
            for (unsigned short j = 0; j < obstacleCount; ++j)
            {
                RHUnk005a3450 *value = owner->m_first[j];
                if (value->m_bounds.FUN_00608650(segment))
                {
                    if (output.FindForward(value) == -1)
                        output.InsertLastWithConstruct(value);
                }
            }
        }
    }
}

// FUNCTION: GAME 0x004eec20
void RHFastFindGrid::FUN_004eec20(RHObstaclePointerList &output, unsigned short layer, const SBGeoBoundingBox2D &box, unsigned long mask)
{
    int previousCount = output.size();
    const float *bounds = (const float *)&box;
    short firstX = (short)bounds[0] >> 6;
    short firstY = (short)bounds[1] >> 6;
    short lastX = (short)bounds[2] >> 6;
    short lastY = (short)bounds[3] >> 6;
    if (firstX < 0) firstX = 0;
    else if (firstX >= m_width) firstX = m_width - 1;
    if (firstY < 0) firstY = 0;
    else if (firstY >= m_height) firstY = m_height - 1;
    if (lastX < 0) lastX = 0;
    else if (lastX >= m_width) lastX = m_width - 1;
    if (lastY < 0) lastY = 0;
    else if (lastY >= m_height) lastY = m_height - 1;
    unsigned long cell = (m_height * layer + firstY) * m_width + firstX;
    int skip = m_width - (lastX - firstX) - 1;
    for (unsigned short y = firstY; y <= (unsigned short)lastY; ++y)
    {
        for (unsigned short x = firstX; x <= (unsigned short)lastX; ++x, ++cell)
            FUN_004ee770(output, cell, mask);
        cell += skip;
    }
    if (mask & 3)
        FUN_004ee880(output, layer, box, mask);
    unsigned short count = output.size();
    for (unsigned short i = previousCount; i < count; ++i)
    {
        RHUnk005a3450 *value = output.At(i);
        if (!(unsigned char)((RHUnk00608f10 *)&value->m_bounds)->FUN_00608f10((void *)&box))
        {
            output.RemoveAt(i, false);
            --i;
            --count;
        }
    }
}

// Parked: segment begin/erase return slots and seek register scheduling differ.
// STUB: GAME 0x004eef30
void RHFastFindGrid::FUN_004eef30(RHObstaclePointerList &output, unsigned short layer, const SBGeoSegment2D &segment, unsigned long mask)
{
    SBGeoPoint2D point;
    SBGeoBoundingBox2D box;
    int previousCount = output.size();
    box.FUN_00607e30(segment);
    short firstX = (short)box.m_p0.m_x >> 6;
    short firstY = (short)box.m_p0.m_y >> 6;
    short lastX = (short)box.m_p1.m_x >> 6;
    short lastY = (short)box.m_p1.m_y >> 6;
    if (firstX < 0) firstX = 0;
    else if (firstX >= m_width) firstX = m_width - 1;
    if (firstY < 0) firstY = 0;
    else if (firstY >= m_height) firstY = m_height - 1;
    if (lastX < 0) lastX = 0;
    else if (lastX >= m_width) lastX = m_width - 1;
    if (lastY < 0) lastY = 0;
    else if (lastY >= m_height) lastY = m_height - 1;
    unsigned long cell = (m_height * layer + firstY) * m_width + firstX;
    int skip = m_width - (lastX - firstX) - 1;
    for (unsigned short y = firstY; y <= (unsigned short)lastY; ++y)
    {
        for (unsigned short x = firstX; x <= (unsigned short)lastX; ++cell, ++x)
        {
            point.m_x = (float)(x << 6);
            point.m_y = (float)(y << 6);
            box.FUN_00609050(point, point.Unk005fc190(*(SBGeoPoint2D *)g_unk0x006c0aa8));
            if (segment.FUN_0060ad50(box))
                FUN_004ee770(output, cell, mask);
        }
        cell += skip;
    }
    if (mask & 3)
        FUN_004eea50(output, layer, segment, mask);
    typedef std::list<RHUnk005a3450 *> ObstacleStorage;
    typedef ObstacleStorage::iterator Cursor;
    Cursor (ObstacleStorage::*eraseObstacle)(Cursor) = &ObstacleStorage::erase;
    unsigned short count = output.size();
    for (unsigned short i = previousCount; i < count; ++i)
    {
        output.GoTo(i);
        const RHUnk005a3450 *obstacle = *output.Current();
        if (!obstacle->m_bounds.FUN_00608650(segment))
        {
            output.SeekForRemoval(i, true);
            (output.*eraseObstacle)(output.m_current);
            output.m_dirty = true;
            --i;
            --count;
        }
    }
}

struct RHFastFindPatchView
{
    char m_00[0xac];
    RHFastFindUniqueList m_lines; // +0xac
    RHFastFindUniqueList m_points; // +0xd0
    char m_f4[0x54];
    void *m_148; // +0x148
};

// FUNCTION: GAME 0x004efd10
void RHFastFindGrid::FUN_004efd10(RHPatch *patch, unsigned short layer, bool mode)
{
    m_patches.InsertLast(patch);
    if (mode)
        m_layerRecords.First()[layer].m_paths.InsertLast(patch);
    RHFastFindUniqueList *list = &((RHFastFindPatchView *)patch)->m_lines;
    unsigned short count = list->GetSize();
    for (unsigned short i = 0; i < count; ++i)
    {
        ((RHSeqList *)list)->GoTo(i);
        FUN_004e8bd0(static_cast<RHSector *>(list->m_current.node->value), layer, true);
    }
    list = &((RHFastFindPatchView *)patch)->m_points;
    count = list->GetSize();
    for (unsigned short j = 0; j < count; ++j)
    {
        ((RHSeqList *)list)->GoTo(j);
        FUN_004e8bd0(static_cast<RHSector *>(list->m_current.node->value), layer, true);
    }
    void *obstacle = ((RHFastFindPatchView *)patch)->m_148;
    if (obstacle)
    {
        FUN_004e8bd0(static_cast<RHSector *>(obstacle), layer, true);
        unsigned char shifted = (unsigned char)(*(unsigned long *)((char *)obstacle + 0x30) >> 7);
        if (shifted & 1)
            FUN_004e99e0(obstacle, layer, true);
    }
}

// FUNCTION: GAME 0x004efe40
bool RHFastFindGrid::FUN_004efe40(const RHUnk00613e90 &first, const RHUnk00613e90 &second, float &slope, float &intercept)
{
    RHUnk005fc3b0 direction;
    float dy = second.y - first.y;
    float dx = second.x - first.x;
    direction.m_x = second.x - first.x;
    direction.m_y = second.y - first.y;
    if (second.x - first.x > 0)
    {
        if (second.y - first.y > 0)
        {
            if (second.x - first.x > second.y - first.y)
            {
                slope = (second.z - first.z) / dx;
                intercept = first.z - slope * first.x;
                return true;
            }
            else
            {
                slope = (second.z - first.z) / dy;
                intercept = first.z - slope * first.y;
                return false;
            }
        }
        else
        {
            if (second.x - first.x > -(second.y - first.y))
            {
                slope = (second.z - first.z) / dx;
                intercept = first.z - slope * first.x;
                return true;
            }
            else
            {
                slope = (second.z - first.z) / dy;
                intercept = first.z - slope * first.y;
                return false;
            }
        }
    }
    else
    {
        if (second.y - first.y > 0)
        {
            if (-(second.x - first.x) > second.y - first.y)
            {
                slope = (second.z - first.z) / dx;
                intercept = first.z - slope * first.x;
                return true;
            }
            else
            {
                slope = (second.z - first.z) / dy;
                intercept = first.z - slope * first.y;
                return false;
            }
        }
        else
        {
            if (second.x - first.x < second.y - first.y)
            {
                slope = (second.z - first.z) / dx;
                intercept = first.z - slope * first.x;
                return true;
            }
            else
            {
                slope = (second.z - first.z) / dy;
                intercept = first.z - slope * first.y;
                return false;
            }
        }
    }
}

struct RHFastFindVisibilityCacheEntry
{
    unsigned long key;
    unsigned char result;
    unsigned char valid;
};

// STUB: GAME 0x004f2d10
bool RHFastFindGrid::FUN_004f2d10(const RHUnk00613e90 &point, float height, RHUnk00613e90 &result, void *&blocker, unsigned long mask)
{
    float best = 0.0f;
    SBGeoPoint2D position;
    RHObstaclePointerList found((std::allocator<RHUnk005a3450 *>()));

    if (point.z == height)
        return true;
    if (point.z < height)
    {
        result.x = point.x;
        result.y = point.y;
        result.z = height;
        blocker = 0;
        return false;
    }

    position.m_x = point.x;
    position.m_y = point.y;
    short x = (short)position.m_x;
    short y = (short)position.m_y;
    if (x < 0 || x >= m_width * 0x40 || y < 0 || y >= m_height * 0x40)
    {
        result.x = point.x;
        result.y = point.y;
        result.z = 0.0f;
        blocker = 0;
        return false;
    }
    FUN_004ee770(found, (y >> 6) * m_width + (x >> 6), mask);
    unsigned short count = (unsigned short)found.size();
    if (count == 0)
    {
        if (height <= 0.0f)
        {
            result.x = point.x;
            result.y = point.y;
            result.z = 0.0f;
            blocker = 0;
            return false;
        }
        return true;
    }
    unsigned index = 0;
    unsigned remaining = count;
    do
    {
        RHUnk005a3450 *obstacle = found.At(index);
        if (obstacle->m_bounds.FUN_00608400(position)
            && obstacle->m_polygon.FUN_0060c660(position))
        {
            float z = obstacle->FirstPlane().FUN_005df9e0(position.m_x, position.m_y);
            if (best < z && height <= z && z <= point.z)
            {
                best = z;
                blocker = obstacle;
            }
        }
        ++index;
    } while (--remaining != 0);
    if (best == 0.0f)
    {
        if (height <= 0.0f)
        {
            result.x = point.x;
            result.y = point.y;
            result.z = 0.0f;
            blocker = 0;
            return false;
        }
        return true;
    }
    result.x = point.x;
    result.y = point.y;
    result.z = best;
    return false;
}

// STUB: GAME 0x004f3130
bool RHFastFindGrid::FUN_004f3130(const RHUnk00613e90 &point, float height, RHUnk00613e90 &result, void *&blocker, unsigned long mask)
{
    float best = 1.0e15f;
    SBGeoPoint2D position;
    RHObstaclePointerList found;

    if (point.z == height)
        return true;
    if (point.z > height)
    {
        result.x = point.x;
        result.y = point.y;
        result.z = height;
        blocker = 0;
        return false;
    }

    position.m_x = point.x;
    position.m_y = point.y;
    short x = (short)position.m_x;
    short y = (short)position.m_y;
    if (x < 0 || x >= m_width * 0x40 || y < 0 || y >= m_height * 0x40)
    {
        result.x = point.x;
        result.y = point.y;
        result.z = 0.0f;
        blocker = 0;
        return false;
    }
    FUN_004ee770(found, (y >> 6) * m_width + (x >> 6), mask);
    unsigned short count = (unsigned short)found.size();
    if (count == 0)
        return true;
    unsigned index = 0;
    unsigned remaining = count;
    do
    {
        RHUnk005a3450 *obstacle = found.At(index);
        if (obstacle->m_bounds.FUN_00608400(position)
            && obstacle->m_polygon.FUN_0060c660(position))
        {
            float z = obstacle->SecondPlane().FUN_005df9e0(position.m_x, position.m_y);
            if (z < best && z <= height && z >= point.z)
            {
                best = z;
                blocker = obstacle;
            }
        }
        ++index;
    } while (--remaining != 0);
    if (best == 1.0e15f)
    {
        if (height <= 0.0f)
        {
            result.x = point.x;
            result.y = point.y;
            result.z = 0.0f;
            blocker = 0;
            return false;
        }
        return true;
    }
    result.x = point.x;
    result.y = point.y;
    result.z = best;
    return false;
}

struct RHImpactGroup
{
    explicit RHImpactGroup(const SBGeoBoundingBox2D &box) : bounds(box) {}
    SBGeoBoundingBox2D bounds;
    std::list<RHUnk005a3450 *> obstacles;
};

struct RHImpactContact
{
    RHUnk00613e90 point;
    RHUnk005a3450 *obstacle;
    int edge;
};

static inline float PlaneHeight(const RHUnk005df860 &plane, float x, float y)
{
    return x * plane.m_4c + y * plane.m_50 + plane.m_54;
}

static inline void AddImpactContact(std::vector<RHImpactContact> &contacts, const SBGeoPoint2D &point,
    float z, RHUnk005a3450 *obstacle, int edge)
{
    RHImpactContact hit;
    hit.point.Set(point.m_x, point.m_y, z);
    hit.obstacle = obstacle;
    hit.edge = edge;
    contacts.push_back(hit);
}

static bool FindProjectileImpact(RHFastFindGrid &grid, const RHUnk00613e90 &from, const RHUnk00613e90 &to,
    RHImpactContact &hit, unsigned long mask)
{
    SBGeoPoint2D start(from.x, from.y);
    SBGeoPoint2D end(to.x, to.y);
    SBGeoSegment2D ray(start, end);
    SBGeoVector2D delta = end.Unk005fc110(start);
    float slope;
    float intercept;
    bool alongX = grid.FUN_004efe40(from, to, slope, intercept);
    bool forward = (alongX ? delta.m_x : delta.m_y) > 0.0f;
    RHObstaclePointerList candidates;
    grid.FUN_004eef30(candidates, 0, ray, mask);
    unsigned short count = (unsigned short)candidates.size();
    if (!count && from.z >= 0.0f && to.z >= 0.0f)
        return false;

    std::vector<RHImpactGroup> groups;
    RHObstaclePointerList::iterator node = candidates.begin();
    for (unsigned short i = 0; i < count; ++i, ++node)
    {
        RHUnk005a3450 *obstacle = *node;
        SBGeoBoundingBox2D &bounds = obstacle->Bounds();
        if (!bounds.FUN_00608650(ray))
            continue;
        unsigned group = 0;
        while (group < groups.size())
        {
            SBGeoBoundingBox2D &box = groups[group].bounds;
            if (box.m_p1.m_x >= bounds.m_p0.m_x && box.m_p0.m_x <= bounds.m_p1.m_x &&
                box.m_p1.m_y >= bounds.m_p0.m_y && box.m_p0.m_y <= bounds.m_p1.m_y)
                break;
            ++group;
        }
        if (group == groups.size())
            groups.push_back(RHImpactGroup(bounds));
        else
            groups[group].bounds.FUN_00607e90(bounds);
        groups[group].obstacles.push_back(obstacle);
    }

    for (unsigned n = groups.size(); n > 1; --n)
    {
        bool ordered = true;
        for (unsigned i = 1; i < n; ++i)
        {
            const SBGeoBoundingBox2D &first = groups[i - 1].bounds;
            const SBGeoBoundingBox2D &second = groups[i].bounds;
            float firstMinimum = alongX ? first.m_p0.m_x : first.m_p0.m_y;
            float firstMaximum = alongX ? first.m_p1.m_x : first.m_p1.m_y;
            float secondMinimum = alongX ? second.m_p0.m_x : second.m_p0.m_y;
            float secondMaximum = alongX ? second.m_p1.m_x : second.m_p1.m_y;
            if (forward ? secondMinimum < firstMaximum : firstMinimum < secondMaximum)
            {
                std::swap(groups[i - 1], groups[i]);
                ordered = false;
            }
        }
        if (ordered)
            break;
    }

    SBGeoSegment2D edge(start, end);
    RHUnk0060fbf0 intersection;
    std::vector<RHImpactContact> contacts;
    for (unsigned group = 0; group < groups.size(); ++group)
    {
        std::list<RHUnk005a3450 *> &obstacles = groups[group].obstacles;
        for (std::list<RHUnk005a3450 *>::iterator item = obstacles.begin(); item != obstacles.end(); ++item)
        {
            RHUnk005a3450 *obstacle = *item;
            const RHUnk005df860 &upper = obstacle->FirstPlane();
            const RHUnk005df860 &lower = obstacle->SecondPlane();
            float highFrom = from.z - PlaneHeight(upper, from.x, from.y);
            float highTo = to.z - PlaneHeight(upper, to.x, to.y);
            float lowFrom = from.z - PlaneHeight(lower, from.x, from.y);
            float lowTo = to.z - PlaneHeight(lower, to.x, to.y);
            if ((highFrom > 0.0f && highTo > 0.0f) || (lowFrom < 0.0f && lowTo < 0.0f))
                continue;

            unsigned short vertices = (unsigned short)obstacle->m_vertices.size();
            if (vertices)
            {
                const RHFastFindSightVertex &last = obstacle->m_vertices.GetForTraversal(vertices - 1);
                edge.First() = SBGeoPoint2D(last.x, last.y);
            }
            for (unsigned short i = 0; i < vertices; ++i)
            {
                const RHFastFindSightVertex &vertex = obstacle->m_vertices.GetForTraversal(i);
                edge.Second() = SBGeoPoint2D(vertex.x, vertex.y);
                if (edge.IsIntersecting(ray) && edge.Second().Unk005fc110(edge.First()).FUN_005fc680(delta, 1.0f) > 0.0f)
                {
                    intersection.FUN_0060fca0(edge ^ ray);
                    if (intersection.FUN_0063b9a0() == 1)
                    {
                        const SBGeoPoint2D &p = *static_cast<SBGeoPoint2D *>(intersection.FUN_0053bf20());
                        float z = (alongX ? p.m_x : p.m_y) * slope + intercept;
                        if (z <= PlaneHeight(upper, p.m_x, p.m_y) && PlaneHeight(lower, p.m_x, p.m_y) <= z)
                            AddImpactContact(contacts, p, z, obstacle, i);
                    }
                }
                edge.First() = edge.Second();
            }
            if (highFrom > 0.0f && !(highTo > 0.0f))
            {
                SBGeoPoint2D p = start.Unk005fc190(highFrom / (highFrom - highTo) * delta);
                if (obstacle->Bounds().FUN_00608400(p) && obstacle->m_polygon.FUN_0060c660(p))
                    AddImpactContact(contacts, p, PlaneHeight(upper, p.m_x, p.m_y), obstacle, -1);
            }
            if (!obstacle->m_158[0] && lowFrom < 0.0f && !(lowTo < 0.0f))
            {
                SBGeoPoint2D p = start.Unk005fc190(lowFrom / (highFrom - lowTo) * delta);
                if (obstacle->Bounds().FUN_00608400(p) && obstacle->m_polygon.FUN_0060c660(p))
                    AddImpactContact(contacts, p, PlaneHeight(lower, p.m_x, p.m_y), obstacle, -2);
            }
        }
        if (!contacts.empty())
            break;
    }

    if (!count || ((from.z >= 0.0f) != (to.z >= 0.0f)))
    {
        float axis = -(intercept / slope);
        SBGeoPoint2D point(alongX ? axis : from.x + (axis - from.y) * delta.m_x / delta.m_y,
                           alongX ? from.y + (axis - from.x) * delta.m_y / delta.m_x : axis);
        AddImpactContact(contacts, point, 0.0f, 0, 0);
    }
    if (contacts.empty())
        return false;
    unsigned nearest = 0;
    if (contacts.size() > 1)
    {
        float best = 1.0e9f;
        for (unsigned i = 0; i < contacts.size(); ++i)
        {
            const RHUnk00613e90 offset = contacts[i].point.FUN_005df550(from);
            float distance = offset.x * offset.x + offset.y * offset.y + offset.z * offset.z;
            if (distance < best)
            {
                best = distance;
                nearest = i;
            }
        }
    }
    hit = contacts[nearest];
    return true;
}

// STUB: GAME 0x004f0fd0
bool RHFastFindGrid::IsReachableImpact(const RHUnk00613e90 &from, const RHUnk00613e90 &to,
    RHUnk00613e90 &impact, RHUnk005a3450 *&obstacle, unsigned long mask)
{
    if (from.x == to.x && from.y == to.y)
    {
        void *blocker;
        bool reachable = from.z <= to.z ? FUN_004f3130(from, to.z, impact, blocker, mask) :
            FUN_004f2d10(from, to.z, impact, blocker, mask);
        if (!reachable)
            obstacle = static_cast<RHUnk005a3450 *>(blocker);
        return reachable;
    }
    RHImpactContact hit;
    if (!FindProjectileImpact(*this, from, to, hit, mask))
        return true;
    impact = hit.point;
    obstacle = hit.obstacle;
    return false;
}

// STUB: GAME 0x004f3510
bool RHFastFindGrid::IsReachableImpactBounce(const RHUnk00613e90 &from, const RHUnk00613e90 &to,
    RHUnk00613e90 &impact, RHUnk00613e90 &normal, int &impactType, RHUnk005a3450 *&obstacle, unsigned long mask)
{
    if (from.x == to.x && from.y == to.y)
    {
        if (IsReachableImpact(from, to, impact, obstacle, mask))
            return true;
        if (obstacle)
            normal = obstacle->FirstPlane().Normal();
        else
            normal.Set(0.0f, 0.0f, 1.0f);
        impactType = 1;
        return false;
    }
    RHImpactContact hit;
    if (!FindProjectileImpact(*this, from, to, hit, mask))
        return true;
    impact = hit.point;
    obstacle = hit.obstacle;
    if (!obstacle)
        impactType = 1;
    else if (hit.edge == -2)
    {
        normal = obstacle->SecondPlane().Normal();
        impactType = 4;
    }
    else if (hit.edge == -1)
    {
        normal = obstacle->FirstPlane().Normal();
        impactType = 3;
    }
    else
    {
        SBGeoPoint2D first = obstacle->m_polygon.Unk0060cef0(hit.edge == 0 ?
            obstacle->m_polygon.Unk0060ce80() - 1 : hit.edge - 1);
        SBGeoPoint2D second = obstacle->m_polygon.Unk0060cef0(hit.edge);
        SBGeoVector2D delta = second.Unk005fc110(first);
        float length = delta.Unk005fc6a0(1.0f);
        normal.x = delta.m_y / length;
        normal.y = -delta.m_x / length;
        impactType = 2;
    }
    return false;
}

// STUB: GAME 0x004f0230
bool RHFastFindGrid::FUN_004f0230(const RHUnk00613e90 &first, const RHUnk00613e90 &second, RHObstaclePointerList &found, char mode, char bypassCache)
{
    SBGeoPoint2D point;
    SBGeoPoint2D firstPoint;
    SBGeoPoint2D secondPoint;
    SBGeoSegment2D line(SBGeoPoint2D(0.0f, 0.0f), SBGeoPoint2D(0.0f, 0.0f));
    SBGeoSegment2D edge(SBGeoPoint2D(0.0f, 0.0f), SBGeoPoint2D(0.0f, 0.0f));
    RHUnk0060fbf0 intersection;
    float slope;
    float intercept;
    bool slopePending;
    bool slopeValid;

    if (mode != 0
        && ((first.z > 0.0f && second.z < 0.0f) || (first.z < 0.0f && second.z > 0.0f)))
        return false;

    unsigned long key = (unsigned long)(first.x + second.x
        + (second.y + first.y) * (second.y + first.y) * 7.0f
        + (second.z + first.z) * (second.z + first.z) * (second.z + first.z) * 3.0f);
    unsigned long slot = key % 2000;
    RHFastFindVisibilityCacheEntry *cache = (RHFastFindVisibilityCacheEntry *)((char *)this + 4);
    if (bypassCache == 0 && cache[slot].valid && cache[slot].key == key)
    {
        ++g_unk0x006c0ab0;
        return cache[slot].result != 0;
    }
    ++g_unk0x006c0ab4;
    if (bypassCache == 0)
    {
        cache[slot].result = 0;
        cache[slot].valid = true;
        cache[slot].key = key;
    }

    firstPoint.m_x = first.x;
    firstPoint.m_y = first.y;
    line.First() = firstPoint;
    secondPoint.m_x = second.x;
    secondPoint.m_y = second.y;
    line.Second() = secondPoint;
    slopePending = true;

    unsigned long count = found.size();
    for (unsigned index = 0; index < (unsigned short)count; ++index)
    {
        RHUnk005a3450 *obstacle = found.At((unsigned short)index);
        if (!obstacle->m_bounds.FUN_00608650(line))
            continue;

        RHUnk005df860 *upperPlane = &obstacle->FirstPlane();
        if (obstacle->m_158[0])
        {
            float firstHeight = first.z - upperPlane->FUN_005df9e0(first.x, first.y);
            float secondHeight = second.z - upperPlane->FUN_005df9e0(second.x, second.y);
            bool firstAbove = firstHeight > 0.0f;
            bool secondAbove = secondHeight > 0.0f;
            if (firstAbove && secondAbove)
                continue;

            unsigned long vertexCount = obstacle->m_vertices.size();
            RHFastFindSightVertex lastVertex = obstacle->m_vertices.At((unsigned short)vertexCount - 1);
            firstPoint.m_x = lastVertex.x;
            firstPoint.m_y = lastVertex.y;
            if (slopePending && (firstAbove || secondAbove))
            {
                slopePending = false;
                slopeValid = FUN_004efe40(first, second, slope, intercept);
            }
            for (unsigned short vertex = 0; vertex < (unsigned short)vertexCount; ++vertex)
            {
                RHFastFindSightVertex currentVertex = obstacle->m_vertices.At(vertex);
                secondPoint.m_x = currentVertex.x;
                secondPoint.m_y = currentVertex.y;
                edge.First() = firstPoint;
                edge.Second() = secondPoint;
                if (line.IsIntersecting(edge))
                {
                    if (!firstAbove && !secondAbove)
                        return false;
                    intersection.FUN_0060fca0(line ^ edge);
                    if (intersection.FUN_0063b9a0() == 1)
                    {
                        point = *(SBGeoPoint2D *)intersection.FUN_0053bf20();
                        float height = (slopeValid ? point.m_x : point.m_y) * slope + intercept;
                        if (upperPlane->FUN_005df9e0(point.m_x, point.m_y) >= height)
                            return false;
                    }
                }
                firstPoint = secondPoint;
            }
            if (firstAbove != secondAbove)
            {
                firstPoint.m_x = first.x;
                firstPoint.m_y = first.y;
                secondPoint.m_x = second.x;
                secondPoint.m_y = second.y;
                point = firstPoint.Unk005fc190(firstHeight / (firstHeight - secondHeight)
                    * secondPoint.Unk005fc110(firstPoint));
                if (obstacle->m_bounds.FUN_00608400(point) && obstacle->m_polygon.FUN_0060c660(point))
                    return false;
            }
        }
        else
        {
            RHUnk005df860 *lowerPlane = &obstacle->SecondPlane();
            float firstHeight = first.z - upperPlane->FUN_005df9e0(first.x, first.y);
            float secondHeight = second.z - upperPlane->FUN_005df9e0(second.x, second.y);
            float firstLower = first.z - lowerPlane->FUN_005df9e0(first.x, first.y);
            float secondLower = second.z - lowerPlane->FUN_005df9e0(second.x, second.y);
            bool firstAbove = firstHeight > 0.0f;
            bool secondAbove = secondHeight > 0.0f;
            bool firstBelow = firstLower < 0.0f;
            bool secondBelow = secondLower < 0.0f;
            if (firstAbove && secondAbove)
                continue;
            if (firstBelow && secondBelow)
                continue;

            unsigned long vertexCount = obstacle->m_vertices.size();
            RHFastFindSightVertex lastVertex = obstacle->m_vertices.At((unsigned short)vertexCount - 1);
            firstPoint.m_x = lastVertex.x;
            firstPoint.m_y = lastVertex.y;
            if (slopePending && (firstAbove || secondAbove || firstBelow || secondBelow))
            {
                slopePending = false;
                slopeValid = FUN_004efe40(first, second, slope, intercept);
            }
            for (unsigned short vertex = 0; vertex < (unsigned short)vertexCount; ++vertex)
            {
                RHFastFindSightVertex currentVertex = obstacle->m_vertices.At(vertex);
                secondPoint.m_x = currentVertex.x;
                secondPoint.m_y = currentVertex.y;
                edge.First() = firstPoint;
                edge.Second() = secondPoint;
                if (line.IsIntersecting(edge))
                {
                    if (!firstAbove && !secondAbove && !firstBelow && !secondBelow)
                        return false;
                    intersection.FUN_0060fca0(line ^ edge);
                    if (intersection.FUN_0063b9a0() == 1)
                    {
                        point = *(SBGeoPoint2D *)intersection.FUN_0053bf20();
                        float height = (slopeValid ? point.m_x : point.m_y) * slope + intercept;
                        if (upperPlane->FUN_005df9e0(point.m_x, point.m_y) >= height)
                        {
                            if (lowerPlane->FUN_005df9e0(point.m_x, point.m_y) >= height)
                                return false;
                        }
                    }
                }
                firstPoint = secondPoint;
            }
            if (firstAbove != secondAbove)
            {
                firstPoint.m_x = first.x;
                firstPoint.m_y = first.y;
                secondPoint.m_x = second.x;
                secondPoint.m_y = second.y;
                point = firstPoint.Unk005fc190(firstHeight / (firstHeight - secondHeight)
                    * secondPoint.Unk005fc110(firstPoint));
                if (obstacle->m_bounds.FUN_00608400(point) && obstacle->m_polygon.FUN_0060c660(point))
                    return false;
            }
            if (firstBelow != secondBelow)
            {
                firstPoint.m_x = first.x;
                firstPoint.m_y = first.y;
                secondPoint.m_x = second.x;
                secondPoint.m_y = second.y;
                point = firstPoint.Unk005fc190(firstLower / (firstLower - secondLower)
                    * secondPoint.Unk005fc110(firstPoint));
                if (obstacle->m_bounds.FUN_00608400(point) && obstacle->m_polygon.FUN_0060c660(point))
                    return false;
            }
        }
    }
    if (bypassCache == 0)
        cache[slot].result = 1;
    return true;
}

// STUB: GAME 0x004eff80
bool RHFastFindGrid::FUN_004eff80(const RHUnk00613e90 &first, const RHUnk00613e90 &second, unsigned long mask)
{
    if ((first.z > 0.0f && second.z < 0.0f) || (first.z < 0.0f && second.z > 0.0f))
        return false;

    unsigned long key = (unsigned long)(second.x + first.x + (second.y + first.y) * (first.y + second.y) * 7.0f + (second.z + first.z) * (first.z + second.z) * (second.z + first.z) * 3.0f);
    unsigned long slot = key % 2000;
    RHFastFindVisibilityCacheEntry *cache = (RHFastFindVisibilityCacheEntry *)((char *)this + 4);
    if (cache[slot].valid && cache[slot].key == key)
    {
        ++g_unk0x006c0ab0;
        return cache[slot].result != 0;
    }
    ++g_unk0x006c0ab4;
    RHObstaclePointerList found((std::allocator<RHUnk005a3450 *>()));
    SBGeoPoint2D target(second.x, second.y);
    SBGeoPoint2D origin(first.x, first.y);
    SBGeoSegment2D segment(origin, target);
    FUN_004eef30(found, 0, segment, mask);
    bool visible = FUN_004f0230(first, second, found, 0, 0);
    cache[slot].result = visible;
    cache[slot].valid = true;
    cache[slot].key = key;
    return visible;
}

enum RHClearanceCorner { ClearanceTopLeft, ClearanceTopRight, ClearanceBottomLeft, ClearanceBottomRight };

static __forceinline SBGeoPoint2D &SetClearanceCorner(SBGeoPoint2D &point, const SBGeoPoint2D &center,
    const SBGeoVector2D &halfSize, RHClearanceCorner corner)
{
    point = center;
    if (corner == ClearanceTopLeft || corner == ClearanceBottomLeft)
        point.m_x -= halfSize.m_x;
    else
        point.m_x += halfSize.m_x;
    if (corner == ClearanceTopLeft || corner == ClearanceTopRight)
        point.m_y -= halfSize.m_y;
    else
        point.m_y += halfSize.m_y;
    return point;
}

static __forceinline void SetDiagonalPathSides(SBGeoPoint2D &point, const SBGeoPoint2D &first, const SBGeoPoint2D &last,
    const SBGeoVector2D &halfSize, SBGeoSegment2D &sideA, SBGeoSegment2D &sideB, SBGeoBoundingBox2D &bounds, bool increasingY)
{
    RHClearanceCorner bottom = increasingY ? ClearanceBottomLeft : ClearanceBottomRight;
    RHClearanceCorner top = increasingY ? ClearanceTopRight : ClearanceTopLeft;
    sideB.Second() = SetClearanceCorner(point, first, halfSize, bottom);
    bounds.Unk00607dc0(SetClearanceCorner(point, first, halfSize, increasingY ? ClearanceTopLeft : ClearanceBottomLeft));
    sideA.First() = SetClearanceCorner(point, first, halfSize, top);
    sideA.Second() = SetClearanceCorner(point, last, halfSize, top);
    bounds.Unk00607dc0(SetClearanceCorner(point, last, halfSize, increasingY ? ClearanceBottomRight : ClearanceTopRight));
    sideB.First() = SetClearanceCorner(point, last, halfSize, bottom);
}

static __forceinline void SetHorizontalPathSides(SBGeoPoint2D &point, const SBGeoPoint2D &first, const SBGeoPoint2D &last,
    const SBGeoVector2D &halfSize, SBGeoSegment2D &sideA, SBGeoSegment2D &sideB, SBGeoBoundingBox2D &bounds)
{
    point = first;
    point.m_x -= halfSize.m_x + 1.0f;
    point.m_y += halfSize.m_y;
    sideB.Second() = point;
    point = first;
    point.m_x -= halfSize.m_x + 1.0f;
    point.m_y -= halfSize.m_y;
    sideA.First() = point;
    bounds.Unk00607dc0(point);
    point = last;
    point.m_x += halfSize.m_x - 1.0f;
    point.m_y -= halfSize.m_y;
    sideA.Second() = point;
    point = last;
    point.m_x += halfSize.m_x - 1.0f;
    point.m_y += halfSize.m_y;
    sideB.First() = point;
    bounds.Unk00607dc0(point);
}

// STUB: GAME 0x004f6c20
bool RHFastFindGrid::IsReachableThick(const SBGeoPoint2D &origin, const SBGeoPoint2D &destination,
    unsigned short layer, const SBGeoVector2D &extent)
{
    if (origin == destination)
        return true;

    SBGeoPoint2D point;
    SBGeoVector2D direction, alongA, alongB, acrossEnd, acrossStart;
    SBGeoSegment2D center(SBGeoPoint2D(0, 0), SBGeoPoint2D(0, 0));
    SBGeoSegment2D sideA(SBGeoPoint2D(0, 0), SBGeoPoint2D(0, 0));
    SBGeoSegment2D sideB(SBGeoPoint2D(0, 0), SBGeoPoint2D(0, 0));
    SBGeoBoundingBox2D bounds;
    SBGeoVector2D halfSize;
    SBListUnique<RHUnk0051f0f0 *> lines;

    direction = destination.Unk005fc110(origin);
    center.SetEnds(origin, destination);
    halfSize.Set(extent.m_x - 1.0f, extent.m_y - 1.0f);
    if (direction.m_x == 0.0f)
    {
        if (direction.m_y > 0.0f)
        {
            bounds.Unk00607dc0(SetClearanceCorner(point, origin, halfSize, ClearanceTopLeft));
            sideB.Second() = point;
            sideA.First() = SetClearanceCorner(point, origin, halfSize, ClearanceTopRight);
            bounds.Unk00607dc0(SetClearanceCorner(point, destination, halfSize, ClearanceBottomRight));
            sideA.Second() = point;
            sideB.First() = SetClearanceCorner(point, destination, halfSize, ClearanceBottomLeft);
        }
        else if (direction.m_y == 0.0f)
            return true;
        else
        {
            sideA.First() = SetClearanceCorner(point, origin, halfSize, ClearanceBottomLeft);
            bounds.Unk00607dc0(SetClearanceCorner(point, origin, halfSize, ClearanceBottomRight));
            sideB.Second() = point;
            sideB.First() = SetClearanceCorner(point, destination, halfSize, ClearanceTopRight);
            sideA.Second() = SetClearanceCorner(point, destination, halfSize, ClearanceTopLeft);
            bounds.Unk00607dc0(point);
        }
    }
    else if (direction.m_x >= 0.0f)
    {
        if (direction.m_y > 0.0f)
            SetDiagonalPathSides(point, origin, destination, halfSize, sideA, sideB, bounds, true);
        if (direction.m_y < 0.0f)
            SetDiagonalPathSides(point, origin, destination, halfSize, sideA, sideB, bounds, false);
        if (direction.m_y == 0.0f)
            SetHorizontalPathSides(point, origin, destination, halfSize, sideA, sideB, bounds);
    }
    else
    {
        if (direction.m_y < 0.0f)
            SetDiagonalPathSides(point, destination, origin, halfSize, sideA, sideB, bounds, true);
        if (direction.m_y > 0.0f)
            SetDiagonalPathSides(point, destination, origin, halfSize, sideA, sideB, bounds, false);
        if (direction.m_y == 0.0f)
            SetHorizontalPathSides(point, destination, origin, halfSize, sideA, sideB, bounds);
    }

    FUN_004ed070(reinterpret_cast<RHFastFindUniqueList &>(lines), layer, bounds, 2);
    unsigned short count = (unsigned short)lines.size();
    if (!count)
        return true;
    alongA = reinterpret_cast<const RHUnk0042fde0 &>(sideA).FUN_0042fde0();
    alongB = reinterpret_cast<const RHUnk0042fde0 &>(sideB).FUN_0042fde0();
    acrossEnd = sideB.First().Unk005fc110(sideA.Second());
    acrossStart = sideA.First().Unk005fc110(sideB.Second());
    for (unsigned short i = 0; i < count; ++i)
    {
        reinterpret_cast<RHProfileListCursor &>(lines).GoTo(i);
        RHUnk0051f0f0 *line = *lines.m_current;
        if (line->IsIntersecting(sideA) || line->IsIntersecting(sideB))
            return false;
    }
    for (unsigned short j = 0; j < count; ++j)
    {
        reinterpret_cast<RHProfileListCursor &>(lines).GoTo(j);
        point = (*lines.m_current)->First();
        if (alongA.FUN_005fc680(point.Unk005fc110(sideA.First()), 1.0f) > 0.0f &&
            alongB.FUN_005fc680(point.Unk005fc110(sideB.First()), 1.0f) > 0.0f &&
            acrossEnd.FUN_005fc680(point.Unk005fc110(sideA.Second()), 1.0f) > 0.0f &&
            acrossStart.FUN_005fc680(point.Unk005fc110(sideB.Second()), 1.0f) > 0.0f)
            return false;
    }
    return true;
}

// STUB: GAME 0x004f7ec0
bool RHFastFindGrid::FUN_004f7ec0(const SBGeoPoint2D &origin, const SBGeoPoint2D &destination,
    unsigned short layer, const SBGeoVector2D &extent)
{
    if (origin == destination)
        return true;
    SBGeoPoint2D point;
    SBGeoPoint2D clipPoint;
    SBGeoVector2D vector0;
    SBGeoVector2D vector1;
    SBGeoVector2D vector2;
    SBGeoVector2D vector3;
    SBGeoVector2D vector4;
    SBGeoSegment2D segment0(SBGeoPoint2D(0.0f, 0.0f), SBGeoPoint2D(0.0f, 0.0f));
    SBGeoSegment2D segment1(SBGeoPoint2D(0.0f, 0.0f), SBGeoPoint2D(0.0f, 0.0f));
    SBGeoSegment2D segment2(SBGeoPoint2D(0.0f, 0.0f), SBGeoPoint2D(0.0f, 0.0f));
    SBGeoBoundingBox2D box;
    SBGeoVector2D direction;
    char allocator;
    RHFastFindUniqueList list(allocator);
    const float extentX = extent.m_x - 1.0f;
    const float extentY = extent.m_y - 1.0f;
    const float dx = destination.m_x - origin.m_x;
    const float dy = destination.m_y - origin.m_y;
    if (dy == 0.0f)
    {
        if (0.0f < dx)
        {
            point = origin; point.m_x -= extentX; point.m_y -= extentY; box.Unk00607dc0(point);
            point = origin; point.m_x += extentX; point.m_y -= extentY; box.Unk00607dc0(point);
            point = destination; point.m_x += extentX; point.m_y += extentY; box.Unk00607dc0(point);
            point = destination; point.m_x -= extentX; point.m_y += extentY; box.Unk00607dc0(point);
        }
        else if (dx == 0.0f)
            return true;
        else
        {
            point = origin; point.m_x -= extentX; point.m_y += extentY; box.Unk00607dc0(point);
            point = origin; point.m_x += extentX; point.m_y += extentY; box.Unk00607dc0(point);
            point = destination; point.m_x += extentX; point.m_y -= extentY; box.Unk00607dc0(point);
            point = destination; point.m_x -= extentX; point.m_y -= extentY; box.Unk00607dc0(point);
        }
    }
    else if (dy < 0.0f)
    {
        if (dx < 0.0f)
        {
            point = destination; point.m_x -= extentX; point.m_y += extentY; box.Unk00607dc0(point);
            point = destination; point.m_x -= extentX; point.m_y -= extentY; box.Unk00607dc0(point);
            point = origin; point.m_x += extentX; point.m_y -= extentY; box.Unk00607dc0(point);
            point = origin; point.m_x += extentX; point.m_y += extentY; box.Unk00607dc0(point);
        }
        else if (0.0f < dx)
        {
            point = destination; point.m_x += extentX; point.m_y += extentY; box.Unk00607dc0(point);
            point = destination; point.m_x -= extentX; point.m_y += extentY; box.Unk00607dc0(point);
            point = origin; point.m_x -= extentX; point.m_y -= extentY; box.Unk00607dc0(point);
            point = origin; point.m_x += extentX; point.m_y -= extentY; box.Unk00607dc0(point);
        }
        else
        {
            point = destination; point.m_x -= extentX + 1.0f; point.m_y += extentY; box.Unk00607dc0(point);
            point = destination; point.m_x -= extentX + 1.0f; point.m_y -= extentY; box.Unk00607dc0(point);
            point = origin; point.m_x += extentX - 1.0f; point.m_y -= extentY; box.Unk00607dc0(point);
            point = origin; point.m_x += extentX - 1.0f; point.m_y += extentY; box.Unk00607dc0(point);
        }
    }
    else
    {
        if (0.0f < dx)
        {
            point = origin; point.m_x -= extentX; point.m_y += extentY; box.Unk00607dc0(point);
            point = origin; point.m_x -= extentX; point.m_y -= extentY; box.Unk00607dc0(point);
            point = destination; point.m_x += extentX; point.m_y -= extentY; box.Unk00607dc0(point);
            point = destination; point.m_x += extentX; point.m_y += extentY; box.Unk00607dc0(point);
        }
        else if (dx < 0.0f)
        {
            point = origin; point.m_x += extentX; point.m_y += extentY; box.Unk00607dc0(point);
            point = origin; point.m_x += extentX; point.m_y -= extentY; box.Unk00607dc0(point);
            point = destination; point.m_x -= extentX; point.m_y -= extentY; box.Unk00607dc0(point);
            point = destination; point.m_x -= extentX; point.m_y += extentY; box.Unk00607dc0(point);
        }
        else
        {
            point = origin; point.m_x += extentX + 1.0f; point.m_y += extentY; box.Unk00607dc0(point);
            point = origin; point.m_x += extentX + 1.0f; point.m_y -= extentY; box.Unk00607dc0(point);
            point = destination; point.m_x -= extentX - 1.0f; point.m_y -= extentY; box.Unk00607dc0(point);
            point = destination; point.m_x -= extentX - 1.0f; point.m_y += extentY; box.Unk00607dc0(point);
        }
    }
    FUN_004ed070(list, layer, box, 2);
    FUN_004ec700(list, layer, *(const SBGeoSegment2D *)&box, 0x80);
    unsigned short count = (unsigned short)list.GetSize();
    if (count == 0)
        return true;
    SBGeoSegment2D edge0(box.m_p0, SBGeoPoint2D(box.m_p1.m_x, box.m_p0.m_y));
    SBGeoSegment2D edge1(box.m_p1, SBGeoPoint2D(box.m_p0.m_x, box.m_p1.m_y));
    for (unsigned short i = 0; i < count; ++i)
    {
        list.GoTo(i);
        RHUnk0051f0f0 *line = (RHUnk0051f0f0 *)*list.Current();
        if (line->IsIntersecting(edge0) || line->IsIntersecting(edge1))
            return false;
    }
    SBGeoVector2D direction0 = ((RHUnk0042fde0 *)&edge0)->FUN_0042fde0();
    SBGeoVector2D direction1 = ((RHUnk0042fde0 *)&edge1)->FUN_0042fde0();
    for (unsigned short j = 0; j < count; ++j)
    {
        list.GoTo(j);
        RHUnk0051f0f0 *line = (RHUnk0051f0f0 *)*list.Current();
        SBGeoVector2D direction = line->First().Unk005fc110(line->Second());
        if (direction.FUN_005fc680(direction0, 1.0f) > 0.0f
            && direction.FUN_005fc680(direction1, 1.0f) > 0.0f)
            return false;
    }
    return true;
}

static inline void RHTranslateBox(SBGeoBoundingBox2D &box, const SBGeoVector2D &offset)
{
    box.m_p0.FUN_005fc1e0(offset);
    box.m_p1.FUN_005fc1e0(offset);
}

// STUB: GAME 0x004f5e50
bool RHFastFindGrid::FUN_004f5e50(SBGeoBoundingBox2D &box, const SBGeoPoint2D &point, unsigned short layer)
{
    const char allocator = 0;
    RHFastFindUniqueList lines(allocator);
    for (unsigned short attempt = 0; attempt < 50; ++attempt)
    {
        FUN_004ed370(lines, layer, SBGeoSegment2D(box.FUN_00608f40(), point), 2);
        FUN_004ed070(lines, layer, box, 2);
        unsigned short count = (unsigned short)lines.GetSize();
        if (count == 0)
            return true;
        for (unsigned short index = 0; index < count; ++index)
        {
            lines.GoTo(index);
            RHMobileUnk0051fd10 *line = static_cast<RHMobileUnk0051fd10 *>(*lines.Current());
            const SBGeoPoint2D &anchor = line->First();
            const SBGeoVector2D &normal = line->m_34;
            if (normal.FUN_005fc660(point.Unk005fc110(anchor)) > 0.0f)
            {
                float distance = normal.FUN_005fc660(anchor.Unk005fc110(box.m_p0));
                if (distance > -0.1f)
                    box.Translate((distance + 1.0f) * normal);
                distance = normal.FUN_005fc660(anchor.Unk005fc110(box.m_p1));
                if (distance > -0.1f)
                    box.Translate((distance + 1.0f) * normal);
                distance = normal.FUN_005fc660(anchor.Unk005fc110(SBGeoPoint2D(box.m_p1.m_x, box.m_p0.m_y)));
                if (distance > -0.1f)
                    box.Translate((distance + 1.0f) * normal);
                distance = normal.FUN_005fc660(anchor.Unk005fc110(SBGeoPoint2D(box.m_p0.m_x, box.m_p1.m_y)));
                if (distance > -0.1f)
                    box.Translate((distance + 1.0f) * normal);
            }
        }
        lines.Clear();
    }
    return false;
}

// STUB: GAME 0x004f6380
bool RHFastFindGrid::FindAutorizedPositionStraight(SBGeoBoundingBox2D &box, const SBGeoPoint2D &point,
                                                 unsigned short layer)
{
    const char allocator = 0;
    RHFastFindUniqueList lines(allocator);
    for (unsigned short attempt = 0; attempt < 50; ++attempt)
    {
        FUN_004ed370(lines, layer, SBGeoSegment2D(box.FUN_00608f40(), point), 2);
        unsigned count = (unsigned short)lines.GetSize();
        if (count == 0)
            break;
        int index = 0;
        do
        {
            lines.GoTo(index);
            RHMobileUnk0051fd10 *line = static_cast<RHMobileUnk0051fd10 *>(*lines.Current());
            const SBGeoPoint2D &anchor = line->First();
            const SBGeoVector2D &normal = line->m_34;
            if (normal.FUN_005fc660(point.Unk005fc110(anchor)) > 0.0f)
            {
                float distance = normal.FUN_005fc660(anchor.Unk005fc110(box.m_p0));
                if (distance > -0.1f)
                    RHTranslateBox(box, (distance + 1.0f) * normal);
                distance = normal.FUN_005fc660(anchor.Unk005fc110(box.m_p1));
                if (distance > -0.1f)
                    RHTranslateBox(box, (distance + 1.0f) * normal);
                distance = normal.FUN_005fc660(anchor.Unk005fc110(SBGeoPoint2D(box.m_p1.m_x, box.m_p0.m_y)));
                if (distance > -0.1f)
                    RHTranslateBox(box, (distance + 1.0f) * normal);
                distance = normal.FUN_005fc660(anchor.Unk005fc110(SBGeoPoint2D(box.m_p0.m_x, box.m_p1.m_y)));
                if (distance > -0.1f)
                    RHTranslateBox(box, (distance + 1.0f) * normal);
            }
            ++index;
        } while (--count);
        lines.Clear();
    }

    for (attempt = 0; attempt < 50; ++attempt)
    {
        FUN_004ed070(lines, layer, box, 2);
        unsigned count = (unsigned short)lines.GetSize();
        if (count == 0)
            return true;
        int index = 0;
        do
        {
            lines.GoTo(index);
            RHMobileUnk0051fd10 *line = static_cast<RHMobileUnk0051fd10 *>(*lines.Current());
            const SBGeoPoint2D &anchor = line->First();
            const SBGeoVector2D &normal = line->m_34;
            if (normal.FUN_005fc660(point.Unk005fc110(anchor)) > 0.0f)
            {
                float distance = normal.FUN_005fc660(anchor.Unk005fc110(box.m_p0));
                if (distance > -0.1f)
                    RHTranslateBox(box, (distance + 1.0f) * normal);
                distance = normal.FUN_005fc660(anchor.Unk005fc110(box.m_p1));
                if (distance > -0.1f)
                    RHTranslateBox(box, (distance + 1.0f) * normal);
                distance = normal.FUN_005fc660(anchor.Unk005fc110(SBGeoPoint2D(box.m_p1.m_x, box.m_p0.m_y)));
                if (distance > -0.1f)
                    RHTranslateBox(box, (distance + 1.0f) * normal);
                distance = normal.FUN_005fc660(anchor.Unk005fc110(SBGeoPoint2D(box.m_p0.m_x, box.m_p1.m_y)));
                if (distance > -0.1f)
                    RHTranslateBox(box, (distance + 1.0f) * normal);
            }
            ++index;
        } while (--count);
        lines.Clear();
    }
    return false;
}

// FUNCTION: GAME 0x004ef340
void RHFastFindGrid::InitializeSightObstaclesFromProtoStream(SBFile &file)
{
    FUN_005e1d50(file, 0x574f4157, 3);
    RHUnk005a3450 *area = new RHUnk005a3450(4);
    {
        RHUnk00613e90 first(0.0f, 10.0f, 0.0f);
        RHUnk00613e90 second(10.0f, 0.0f, 0.0f);
        RHUnk00613e90 third(0.0f, 0.0f, 0.0f);
        RHUnk005df860 &plane = area->FirstPlane();
        plane.Unk005df860(third, second, first);
        plane.Unk005dfa00();
    }
    {
        RHUnk00613e90 first(0.0f, 10.0f, 0.0f);
        RHUnk00613e90 second(10.0f, 0.0f, 0.0f);
        RHUnk00613e90 third(0.0f, 0.0f, 0.0f);
        RHUnk005df860 &plane = area->SecondPlane();
        plane.Unk005df860(third, second, first);
        plane.Unk005dfa00();
    }
    area->Bounds().Unk00607dc0(SBGeoPoint2D(0.0f, 0.0f));
    area->Bounds().Unk00607dc0(SBGeoPoint2D(2000.0f, 2000.0f));
    area->OtherBounds().FUN_00607da0(area->Bounds());
    area->SetLayer(0);
    area->SetSector(0);
    area->m_flags |= 4;
    area->m_active = false;
    m_projectionAreas.InsertLast(*reinterpret_cast<void **>(&area));
    unsigned short materialCount;
    unsigned short materialIndex;
    file.Access(&materialCount, 2);
    for (unsigned short i = 0; i < materialCount; ++i)
    {
        file.Access(&materialIndex, 2);
        if (materialIndex >= m_materials.size())
            SBAssert(1, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x1406,
                // STRING: GAME 0x006afcdc
                "HALT ! STEHENBLEIBEN ! : Trying to associate non-existing material with default sight obstacle !");
        FUN_004e8bd0(static_cast<RHSector *>(m_materials[materialIndex]), 0, true);
        FUN_004e99e0(m_materials[materialIndex], 0, true);
    }
    unsigned short obstacleCount;
    file.Access(&obstacleCount, 2);
    for (unsigned short j = 0; j < obstacleCount; ++j)
    {
        area = new RHUnk005a3450;
        area->Unk005a3810(file, m_materials);
        if (area->ProjectionFlag() & 1)
        {
            m_projectionAreas.InsertLast(*reinterpret_cast<void **>(&area));
            RHFastFindSightSector *sector = (RHFastFindSightSector *)m_sectors[area->m_sector];
            if ((sector->SectorFlag() & 1) && (sector->BaseFlag() & 1))
            {
                void *value = area;
                RHSeqNode *head = sector->m_head;
                RHSeqNode *previous = head->m_prev;
                RHSeqNode *node = (RHSeqNode *)operator new(0xc);
                node->m_next = head ? head : node;
                node->m_prev = previous ? previous : node;
                head->m_prev = node;
                node->m_prev->m_next = node;
                RHSeqList::CopyData(&node->m_data, (RHSequenceElement *const *)&value);
                ++sector->m_count;
                sector->m_changed = true;
            }
            else
                SBAssert(1, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x1420,
                    // STRING: GAME 0x006afca8
                    "Illegal sight obstacle/motion area association !\n");
            RHSector *motionArea = static_cast<RHSector *>(area->Unk005a5780());
            area->m_motionArea = motionArea;
            FUN_004e8bd0(motionArea, 0, true);
        }
        FUN_004ef8e0(area, 0, true);
        reinterpret_cast<RHFastFindGateArray &>(m_4140).InsertLast(*reinterpret_cast<void **>(&area), false, true);
    }
    FUN_005e20c0(file);
}

// FUNCTION: GAME 0x004ef8e0
void RHFastFindGrid::FUN_004ef8e0(RHFastFindPointerValue<RHUnk005a3450> area, unsigned short, bool mode)
{
    SBGeoPoint2D point;
    SBGeoBoundingBox2D cellBounds;
    if (mode)
        m_layerRecords.First()->InsertObstacle(area);
    short firstX = (short)area->m_bounds.m_p0.m_x >> 6;
    short firstY = (short)area->m_bounds.m_p0.m_y >> 6;
    short lastX = (short)area->m_bounds.m_p1.m_x >> 6;
    short lastY = (short)area->m_bounds.m_p1.m_y >> 6;
    if (firstX < 0) firstX = 0;
    else if (firstX >= m_width) firstX = m_width - 1;
    if (firstY < 0) firstY = 0;
    else if (firstY >= m_height) firstY = m_height - 1;
    if (lastX < 0) lastX = 0;
    else if (lastX >= m_width) lastX = m_width - 1;
    if (lastY < 0) lastY = 0;
    else if (lastY >= m_height) lastY = m_height - 1;
    unsigned cell = firstY * m_width + firstX;
    int skip = m_width - (lastX - firstX) - 1;
    for (unsigned short y = firstY; y <= (unsigned short)lastY; ++y)
    {
        for (unsigned short x = firstX; x <= (unsigned short)lastX; ++cell, ++x)
        {
            point.m_x = (float)(int)(x << 6);
            point.m_y = (float)(int)(y << 6);
            cellBounds.FUN_00609050(point, point.Unk005fc190(*(SBGeoPoint2D *)g_unk0x006c0aa8));
            if (area->m_polygon.FUN_0060c650(cellBounds))
            {
                m_cellRecordArray.First()[cell].m_60.InsertLast(reinterpret_cast<RHUnk005a3450 *const &>(area.Value()));
            }
        }
        cell += skip;
    }
}

// FUNCTION: GAME 0x004efbb0
bool RHFastFindGrid::Unk004efbb0(SBFile &file, RHPatch **value)
{
    short index;
    if (!file.m_bLoading)
    {
        if (*value == 0)
        {
            index = -1;
            file.Access(&index, 2);
            return true;
        }
        index = m_patches.Find(*value);
        if (file.Access(&index, 2) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            // STRING: GAME 0x006afbac
            SBAssert(0, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x1498, "Serialize failed reason is %s", reason);
            return false;
        }
    }
    else
    {
        if (file.Access(&index, 2) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x149f, "Serialize failed reason is %s", reason);
            return false;
        }
        if (index == -1)
        {
            *value = 0;
            return true;
        }
        *value = m_patches[index];
    }
    return true;
}

// parked: best probe 71.97%.
// STUB: GAME 0x004f9490
bool RHFastFindGrid::Serialize(SBFile &file)
{
    RHSerializeName(file,
        // STRING: GAME 0x006afd40
        "RHFastFindGrid");
    if (file.m_bLoading)
    {
        for (unsigned short i = 0; i <= m_layerCount - 1; ++i)
        {
            RHFastFindLayer &layer = m_layers[i];
            RHPatch **paths = layer.m_paths;
            for (short j = layer.m_pathCount - 1; j >= 0; --j)
                paths[j]->FUN_00550220();
        }
    }
    for (unsigned short i = 0; i <= m_layerCount - 1; ++i)
    {
        unsigned short count = m_layers[i].m_pathCount;
        RHPatch **paths = m_layers[i].m_paths;
        for (unsigned short j = 0; j < count; ++j)
            if (!paths[j]->Serialize(file))
                return false;
    }
    unsigned short gateCount = m_gates.size();
    for (unsigned short gateIndex = 0; gateIndex < gateCount; ++gateIndex)
        if (!((RHFastFindSerializableGate *)m_gates[gateIndex])->UnkSlot4(file))
            return false;
    RHFastFindPointerArray &scripts = *(RHFastFindPointerArray *)((char *)this + 0x40e0);
    unsigned short scriptCount = scripts.size();
    for (unsigned short scriptIndex = 0; scriptIndex < scriptCount; ++scriptIndex)
    {
        void *data = scripts[scriptIndex];
        if (*(int *)((char *)data + 4) == 2)
        {
            RHFastFindSerializableSector *sector = data ? (RHFastFindSerializableSector *)((char *)data - 0xb8) : 0;
            if (!sector->UnkSlotc(file))
                return false;
        }
    }
    unsigned short sectorCount = m_sectors.size();
    for (unsigned short sectorIndex = 0; sectorIndex < sectorCount; ++sectorIndex)
    {
        RHFastFindSerializableSector *sector = (RHFastFindSerializableSector *)m_sectors[sectorIndex];
        if (sector)
        {
            if (sector->Flag12() & 1)
            {
                if (!sector->UnkSlotc(file))
                    return false;
            }
            else if (sector->Flag13() & 1)
            {
                if (!sector->UnkSlotc(file))
                    return false;
            }
            else if (sector->Flag9() & 1)
            {
                if (!sector->UnkSlotc(file))
                    return false;
            }
        }
    }
    if (file.m_bLoading && file.m_version < 4)
    {
        bool legacyFlag;
        unsigned short count;
        if (file.Access(&legacyFlag, 1) < 0)
        {
            SBString *error = file.GetError();
            SBAssert(0, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x2307, "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
            return false;
        }
        if (file.Access(&count, 2) < 0)
        {
            SBString *error = file.GetError();
            SBAssert(0, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x2309, "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
            return false;
        }
        for (unsigned short i = 0; i < count; ++i)
        {
            float legacyValue;
            if (file.Access(&legacyValue, 4) < 0)
            {
                SBString *error = file.GetError();
                SBAssert(0, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x230c, "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
                return false;
            }
            if (file.Access(&legacyValue, 4) < 0)
            {
                SBString *error = file.GetError();
                SBAssert(0, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x230d, "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
                return false;
            }
        }
    }
    RHUnk00520ae0 point;
    unsigned int pointCount;
    unsigned short layerIndex;
    if (file.m_bLoading)
    {
        m_repulsivePoints.erase(m_repulsivePoints.begin(), m_repulsivePoints.end());
        m_repulsiveLayers.erase(m_repulsiveLayers.begin(), m_repulsiveLayers.end());
        if (file.Access(&pointCount, 4) < 0)
        {
            SBString *error = file.GetError();
            SBAssert(0, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x234a, "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
            return false;
        }
        for (unsigned int i = 0; i < pointCount; ++i)
        {
            point.Serialize(file);
            if (file.Access(&layerIndex, 2) < 0)
            {
                SBString *error = file.GetError();
                SBAssert(0, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x234e, "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
                return false;
            }
            void (std::vector<RHUnk00520ae0>::*insertPoint)(RHUnk00520ae0 *, unsigned, const RHUnk00520ae0 &) = &std::vector<RHUnk00520ae0>::insert;
            (m_repulsivePoints.*insertPoint)(m_repulsivePoints.end(), 1, point);
            void (std::vector<unsigned short>::*insertLayer)(unsigned short *, unsigned, const unsigned short &) = &std::vector<unsigned short>::insert;
            (m_repulsiveLayers.*insertLayer)(m_repulsiveLayers.end(), 1, layerIndex);
        }
    }
    else
    {
        pointCount = m_repulsivePoints.size();
        if (file.Access(&pointCount, 4) < 0)
        {
            SBString *error = file.GetError();
            SBAssert(0, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x2358, "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
            return false;
        }
        for (unsigned int i = 0; i < pointCount; ++i)
        {
            m_repulsivePoints[i].Serialize(file);
            layerIndex = m_repulsiveLayers[i];
            if (file.Access(&layerIndex, 2) < 0)
            {
                SBString *error = file.GetError();
                SBAssert(0, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x235e, "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
                return false;
            }
        }
    }
    return true;
}

struct RHFastFindPathEdge
{
    class RHFastFindPathGate *first;
    class RHFastFindPathGate *second;
    undefined m_08[4];
    float distance;
};

class RHFastFindPathGate
{
public:
    virtual bool CanPass(bool, RHElementActor *, bool, bool, int);
    undefined m_04[8];
    void *m_firstSector;
    void *m_secondSector;
    undefined m_14[4];
    SBGeoPoint2D m_firstPoint;
    SBGeoPoint2D m_secondPoint;
    float m_penalty;
    RHFastFindUniqueList m_firstEdges;
    RHFastFindUniqueList m_secondEdges;
    float m_cost;
    float m_estimate;
    float m_total;
    bool m_visited;
    bool m_direction;
    undefined m_82[2];
    RHFastFindPathEdge *m_previous;
};

DECOMP_SIZE_ASSERT(RHFastFindPathGate, 0x88)

#include "RHActorGridCalls.h"

#include "RHUnk004b1520List.h"

struct RHArtificialIntelligenceElement;
struct RHArtificialIntelligenceList
{
public:
    RHArtificialIntelligenceElement *&FUN_00423c20(int);
};

// FUNCTION: GAME 0x004f9a80
bool RHActorGridCalls::FUN_004f9a80(void *sectors, RHElementActor *actor, const SBGeoPoint2D &start, void *startArea, unsigned short startLayer, const SBGeoPoint2D &end, void *endArea, unsigned endLayer, int mode)
{
    RHFastFindGrid *grid = (RHFastFindGrid *)this;
    unsigned steps = 0;
    grid->FUN_004fa660();
    unsigned short count = ((RHFastFindUniqueList *)((char *)startArea + 0x5c))->GetSize();
    for (unsigned short i = 0; i < count; ++i) {
        RHFastFindUniqueList *directions = (RHFastFindUniqueList *)((char *)startArea + 0x80);
        ((RHSeqList *)directions)->GoTo(i);
        bool direction = *(bool *)&directions->m_current.node->value;
        RHFastFindUniqueList *gates = (RHFastFindUniqueList *)((char *)startArea + 0x5c);
        ((RHSeqList *)gates)->GoTo(i);
        RHFastFindPathGate *gate = (RHFastFindPathGate *)gates->m_current.node->value;
        if (gate->CanPass(direction, actor, true, false, mode)) {
            gate->m_visited = true;
            gate->m_previous = 0;
            if (direction) {
                gate->m_direction = true;
                gate->m_cost = ((RHUnk005fc3b0 *)&start.Unk005fc110(gate->m_firstPoint))->Unk005fc6a0(1.0f);
                gate->m_estimate = ((RHUnk005fc3b0 *)&end.Unk005fc110(gate->m_secondPoint))->Unk005fc6a0(1.0f);
            } else {
                gate->m_direction = false;
                gate->m_cost = ((RHUnk005fc3b0 *)&start.Unk005fc110(gate->m_secondPoint))->Unk005fc6a0(1.0f);
                gate->m_estimate = ((RHUnk005fc3b0 *)&end.Unk005fc110(gate->m_firstPoint))->Unk005fc6a0(1.0f);
            }
            gate->m_total = gate->m_penalty + gate->m_estimate + gate->m_cost;
            grid->FUN_004fa6f0(gate);
        }
    }
    RHFastFindPathGate *gate = grid->FUN_004f9d60(actor, start, startArea, startLayer, end, endArea, endLayer, 0);
    if (!gate) return false;
    RHFastFindUniqueList &output = *(RHFastFindUniqueList *)sectors;
    output.InsertFirst(gate);
    while (gate->m_previous) {
        if (steps > 100) return false;
        ++steps;
        RHFastFindPathEdge *edge = gate->m_previous;
        gate = gate == edge->first ? edge->second : edge->first;
        output.InsertFirst(gate);
    }
    return true;
}

// Parked: four distance-temporary branches differ in x87 spills, state-store order and expansion register allocation.
// STUB: GAME 0x004f9d60
RHFastFindPathGate *RHFastFindGrid::FUN_004f9d60(RHElementActor *actor, const SBGeoPoint2D &start, void *startArea, unsigned short startLayer, const SBGeoPoint2D &end, void *endArea, unsigned endLayer, int mode)
{
    while (*(int *)((char *)this + 0x4194) > 0) {
        RHFastFindPathGate *gate = (RHFastFindPathGate *)(*(RHFastFindUniqueNode **)((char *)this + 0x4190))->next->value;
        RHFastFindUniqueList &open = *(RHFastFindUniqueList *)((char *)this + 0x418c);
        ((RHUnk0046eb30 *)&open)->erase(((RHUnk0046eb30 *)&open)->FUN_0046eb80());
        open.m_changed = true;
        RHFastFindUniqueList *edges;
        if (gate->m_direction) {
            if (gate->m_secondSector == endArea) return gate;
            edges = &gate->m_firstEdges;
        } else {
            if (gate->m_firstSector == endArea) return gate;
            edges = &gate->m_secondEdges;
        }
        unsigned short count = edges->GetSize();
        for (unsigned short i = 0; i < count; ++i) {
            ((RHSeqList *)edges)->GoTo(i);
            RHFastFindPathEdge *edge = (RHFastFindPathEdge *)edges->m_current.node->value;
            if (edge == gate->m_previous) continue;
            RHFastFindPathGate *next = edge->first;
            void *firstSector = gate->m_direction ? next->m_firstSector : next->m_secondSector;
            void *secondSector = gate->m_direction ? edge->second->m_firstSector : edge->second->m_secondSector;
            if (firstSector == secondSector) continue;
            if (gate == next) next = edge->second;
            float penalty = gate->m_penalty;
            float cost = gate->m_cost + edge->distance + penalty;
            if (!(cost < next->m_cost || !next->m_visited)) continue;
            next->m_previous = edge;
            next->m_cost = cost;
            if (gate->m_direction) {
                if (gate->m_secondSector == next->m_secondSector) {
                    next->m_direction = false;
                    if (!next->m_visited) next->m_estimate = ((RHUnk005fc3b0 *)&next->m_firstPoint.Unk005fc110(end))->Unk005fc6a0(1.0f);
                } else {
                    next->m_direction = true;
                    if (!next->m_visited) next->m_estimate = ((RHUnk005fc3b0 *)&next->m_secondPoint.Unk005fc110(end))->Unk005fc6a0(1.0f);
                }
            } else {
                if (gate->m_firstSector == next->m_secondSector) {
                    next->m_direction = false;
                    if (!next->m_visited) next->m_estimate = ((RHUnk005fc3b0 *)&next->m_firstPoint.Unk005fc110(end))->Unk005fc6a0(1.0f);
                } else {
                    next->m_direction = true;
                    if (!next->m_visited) next->m_estimate = ((RHUnk005fc3b0 *)&next->m_secondPoint.Unk005fc110(end))->Unk005fc6a0(1.0f);
                }
            }
            next->m_visited = true;
            next->m_total = (next->m_penalty + next->m_estimate) + cost;
            if (next->CanPass(next->m_direction, actor, false, false, mode)) FUN_004fa6f0(next);
        }
    }
    return 0;
}

// FUNCTION: GAME 0x004fa080
bool RHFastFindGrid::FUN_004fa080(RHFastFindUniqueList &output, RHElementActor *actor, const SBGeoPoint2D &start, void *startArea, unsigned short startLayer, RHFastFindPathGate *door, int mode)
{
    FUN_004fa660();
    RHFastFindUniqueList *directions = (RHFastFindUniqueList *)((char *)startArea + 0x80);
    RHFastFindUniqueList *gates = (RHFastFindUniqueList *)((char *)startArea + 0x5c);
    unsigned short count = gates->GetSize();
    for (unsigned short i = 0; i < count; ++i) {
        ((RHSeqList *)directions)->GoTo(i);
        bool direction = *(bool *)&directions->m_current.node->value;
        RHFastFindPathGate *gate = (RHFastFindPathGate *)((RHArtificialIntelligenceList *)gates)->FUN_00423c20(i);
        if (gate->CanPass(direction, actor, true, false, mode)) {
            gate->m_visited = true;
            gate->m_previous = 0;
            if (direction) {
                gate->m_direction = true;
                gate->m_cost = ((RHUnk005fc3b0 *)&start.Unk005fc110(gate->m_firstPoint))->Unk005fc6a0(1.0f);
                gate->m_estimate = ((RHUnk005fc3b0 *)&((SBGeoPoint2D *)((char *)door + 0x94))->Unk005fc110(gate->m_secondPoint))->Unk005fc6a0(1.0f);
            } else {
                gate->m_direction = false;
                gate->m_cost = ((RHUnk005fc3b0 *)&start.Unk005fc110(gate->m_secondPoint))->Unk005fc6a0(1.0f);
                gate->m_estimate = ((RHUnk005fc3b0 *)&((SBGeoPoint2D *)((char *)door + 0x94))->Unk005fc110(gate->m_firstPoint))->Unk005fc6a0(1.0f);
            }
            gate->m_total = gate->m_penalty + gate->m_estimate + gate->m_cost;
            FUN_004fa6f0(gate);
        }
    }
    RHFastFindPathGate *gate = FUN_004fa340(actor, start, startArea, startLayer, door, mode);
    if (!gate) return false;
    output.InsertFirst(gate);
    while (gate->m_previous) {
        RHFastFindPathEdge *edge = gate->m_previous;
        gate = gate == edge->first ? edge->second : edge->first;
        output.InsertFirst(gate);
    }
    return true;
}

// Parked: four door-distance branches differ in temporary scheduling, state-store order and expansion registers.
// STUB: GAME 0x004fa340
RHFastFindPathGate *RHFastFindGrid::FUN_004fa340(RHElementActor *actor, const SBGeoPoint2D &start, void *startArea, unsigned short startLayer, RHFastFindPathGate *door, int mode)
{
    while (*(int *)((char *)this + 0x4194) > 0) {
        RHFastFindPathGate *gate = (RHFastFindPathGate *)(*(RHFastFindUniqueNode **)((char *)this + 0x4190))->next->value;
        RHFastFindUniqueList &open = *(RHFastFindUniqueList *)((char *)this + 0x418c);
        ((RHUnk0046eb30 *)&open)->erase(((RHUnk0046eb30 *)&open)->FUN_0046eb80());
        open.m_changed = true;
        if (gate == door) return gate;
        RHFastFindUniqueList *edges = gate->m_direction ? &gate->m_firstEdges : &gate->m_secondEdges;
        unsigned short count = edges->GetSize();
        for (unsigned short i = 0; i < count; ++i) {
            ((RHSeqList *)edges)->GoTo(i);
            RHFastFindPathEdge *edge = (RHFastFindPathEdge *)edges->m_current.node->value;
            if (edge == gate->m_previous) continue;
            RHFastFindPathGate *next = edge->first;
            void *firstSector = gate->m_direction ? next->m_firstSector : next->m_secondSector;
            void *secondSector = gate->m_direction ? edge->second->m_firstSector : edge->second->m_secondSector;
            if (firstSector == secondSector) continue;
            if (gate == next) next = edge->second;
            float cost = gate->m_cost + edge->distance;
            if (!(cost < next->m_cost || !next->m_visited)) continue;
            next->m_previous = edge;
            next->m_cost = cost;
            if (gate->m_direction) {
                if (gate->m_secondSector == next->m_secondSector) {
                    next->m_direction = false;
                    if (!next->m_visited) next->m_estimate = ((RHUnk005fc3b0 *)&next->m_firstPoint.Unk005fc110(*(SBGeoPoint2D *)((char *)door + 0x94)))->Unk005fc6a0(1.0f);
                } else {
                    next->m_direction = true;
                    if (!next->m_visited) next->m_estimate = ((RHUnk005fc3b0 *)&next->m_secondPoint.Unk005fc110(*(SBGeoPoint2D *)((char *)door + 0x94)))->Unk005fc6a0(1.0f);
                }
            } else {
                if (gate->m_firstSector == next->m_secondSector) {
                    next->m_direction = false;
                    if (!next->m_visited) next->m_estimate = ((RHUnk005fc3b0 *)&next->m_firstPoint.Unk005fc110(*(SBGeoPoint2D *)((char *)door + 0x94)))->Unk005fc6a0(1.0f);
                } else {
                    next->m_direction = true;
                    if (!next->m_visited) next->m_estimate = ((RHUnk005fc3b0 *)&next->m_secondPoint.Unk005fc110(*(SBGeoPoint2D *)((char *)door + 0x94)))->Unk005fc6a0(1.0f);
                }
            }
            next->m_visited = true;
            next->m_total = (next->m_penalty + next->m_estimate) + cost;
            if (next->CanPass(next->m_direction, actor, false, false, mode)) FUN_004fa6f0(next);
        }
    }
    return 0;
}

// FUNCTION: GAME 0x004fa660
void RHFastFindGrid::FUN_004fa660()
{
    RHFastFindUniqueList &open = *(RHFastFindUniqueList *)((char *)this + 0x418c);
    RHFastFindUniqueNode *head = open.Head();
    RHFastFindUniqueNode *node = head->next;
    while (node != head) {
        RHFastFindUniqueNode *removed = node;
        node = node->next;
        ((RHUnk0046eb30 *)&open)->erase(RHScriptIter((RHScriptNode *)removed));
    }
    open.m_changed = true;
    *(float *)((char *)this + 0x41b0) = 1.0e15f;
    unsigned short count = m_gates.size();
    for (unsigned short i = 0; i < count; ++i) {
        RHFastFindPathGate *gate = (RHFastFindPathGate *)m_gates[i];
        gate->m_visited = false;
        gate->m_previous = 0;
    }
}

inline void RHFastFindInsertAt(RHFastFindUniqueList &list, int index, void *const &value)
{
    list.GoToSegment(index);
    ((RHUnk004b1520List *)&list)->FUN_00424410(RHScriptIter((RHScriptNode *)list.m_current.node), value);
    list.m_changed = true;
}

// Parked: extra saved ebp, cursor address retained in ebx and inline cursor-seek scheduling differ.
// STUB: GAME 0x004fa6f0
void RHFastFindGrid::FUN_004fa6f0(void *value)
{
    unsigned short count = ((RHFastFindUniqueList *)((char *)this + 0x418c))->GetSize();
    float total = ((RHFastFindPathGate *)value)->m_total;
    if (count == 0) {
        RHFastFindUniqueList &open = *(RHFastFindUniqueList *)((char *)this + 0x418c);
        RHFastFindUniqueNode *position = open.Head()->next;
        RHFastFindUniqueNode *node = (RHFastFindUniqueNode *)((RHUnk0046eb30 *)&open)->Unk0059f720((RHScriptNode *)position, (RHScriptNode *)position->previous);
        position->previous = node;
        node->previous->next = node;
        RHSeqList::CopyData((RHSequenceElement **)&node->value, (RHSequenceElement *const *)&value);
        ++open.count;
        open.m_changed = true;
    }
    else {
        RHFastFindUniqueList &open = *(RHFastFindUniqueList *)((char *)this + 0x418c);
        unsigned short index = 0;
        ((RHSeqList *)&open)->GoTo(0);
        while (total > ((RHFastFindPathGate *)(*(RHFastFindUniqueNode *volatile *)&open.m_current)->value)->m_total) {
            ++index;
            if (index >= count) break;
            ((RHSeqList *)&open)->GoTo(index);
            if ((*(RHFastFindUniqueNode *volatile *)&open.m_current)->value == value) return;
        }
        if (index == open.GetSize()) open.InsertLastAllocator(value);
        else {
            RHFastFindInsertAt(open, index, value);
        }
    }
}

// FUNCTION: GAME 0x004fa8e0
void RHFastFindGrid::InitializeTacticalInfosFromMissionStream(SBFile &file)
{
    FUN_005e1d50(file, 0x4849524e, 2);
    g_unk0x006c06f0.RemoveAll();
    g_unk0x006c0718.RemoveAll();
    unsigned short count;
    file.Access(&count, 2);
    for (unsigned short i = 0; i < count; ++i)
    {
        switch (FUN_005e1d00(file))
        {
        case 0x42555348:
            FUN_004faf40(file);
            break;
        case 0x484f4c45:
            FUN_004fb1d0(file);
            break;
        case 0x4e4c4950:
            FUN_004fb230(file);
            break;
        case 0x504f5720:
            InitializeReinforcementPointsFromMissionStream(file);
            break;
        default:
            char chunk[5];
            *(unsigned long *)chunk = FUN_005e1d00(file);
            chunk[4] = 0;
            FUN_005e2300(file);
            typedef void (*Assert)(int, const char *, int, const char *, ...);
            Assert report = &SBAssert;
            report(0, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x265f,
                // STRING: GAME 0x006afd50
                "ACHTUNG : Unimplemented or unknown chunk %s, skipped", chunk);
            break;
        }
    }
    FUN_005e20c0(file);
}

// STUB: GAME 0x004faaa0
void RHFastFindGrid::InitializeReinforcementPointsFromMissionStream(SBFile &file)
{
    FUN_005e1d50(file, 0x504f5720, 2);
    unsigned short count;
    file.Access(&count, 2);
    for (unsigned short i = 0; i < count; ++i)
    {
        short x;
        short y;
        int directionValue;
        int nextDirection;
        unsigned short layer;
        unsigned short sectorIndex;
        short direction;
        file.Access(&x, 2);
        file.Access(&y, 2);
        file.Access(&directionValue, 4);
        file.Access(&nextDirection, 4);
        file.Access(&layer, 2);
        file.Access(&sectorIndex, 2);
        file.Access(&direction, 2);
        RHSector *sector;
        if (sectorIndex == 0xffff)
            sector = fastfind_defaultSector;
        else
            sector = (RHSector *)m_sectors[sectorIndex];
        if (!(sector->SectorFlag() & 1) || !(sector->BaseFlag() & 1))
            SBAssert(1, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x268e,
                // STRING: GAME 0x006afd88
                "DA LACHEN DIE H\334HNER ! Reinforcemenent point lies in invalid sector !");
        SBGeoPoint2D destination((float)x, (float)y);
        SBGeoPoint2D first;
        SBGeoPoint2D second;
        ComputeBorderPoint(&second, &first, &destination, directionValue);
        RHUnk0051aa00 *gate = new RHUnk0051aa00;
        gate->m_88 = 8;
        gate->m_9c = 6;
        gate->m_a0 = 6;
        gate->m_a4 = 6;
        gate->m_a8 = 6;
        gate->m_patch = 0;
        gate->m_14 = m_layerCount;
        gate->m_0c = fastfind_defaultSector;
        gate->m_18.Set((short)first.m_x, (short)first.m_y);
        gate->m_94.Set((short)second.m_x, (short)second.m_y);
        gate->m_10 = sector;
        gate->m_16 = direction;
        gate->m_20.Set(x, y);
        FUN_004fad80(gate);
    }
    FUN_005e20c0(file);
}

// FUNCTION: GAME 0x004fad80
void RHFastFindGrid::FUN_004fad80(void *gate)
{
    m_4100.InsertLast(gate);
    void *value = gate;
    fastfind_gateObjects.InsertLast(value, true, false, true);
}

// FUNCTION: GAME 0x004faf40
void RHFastFindGrid::FUN_004faf40(SBFile &file)
{
    FUN_005e1d50(file, 0x42555348, 2);
    unsigned short count;
    file.Access(&count, 2);
    for (unsigned short i = 0; i < count; ++i)
    {
        RHUnk00521550 *point = new RHUnk00521550;
        point->FUN_005215f0(file);
        g_unk0x006c0718.InsertLast(point);
    }
    FUN_005e20c0(file);
}

// FUNCTION: GAME 0x004fb1d0
void RHFastFindGrid::FUN_004fb1d0(SBFile &file)
{
    FUN_005e1d50(file, 0x484f4c45, 2);
    unsigned short count;
    file.Access(&count, 2);
    RHUnk005223f0 hole;
    for (unsigned short i = 0; i < count; ++i)
    {
        hole.FUN_005223f0(file);
        FUN_00418390(&hole);
    }
    FUN_005e20c0(file);
}

inline void RHFastFindArcheryArray::RemoveAll()
{
    int count = size();
    for (int i = 0; i < count; ++i)
        if ((*this)[i] != 0)
            delete (*this)[i];
    erase(begin(), end());
    m_changed = true;
}

inline void RHFastFindArcheryArray::InsertLast(RHSectorArchery *value)
{
    typedef std::vector<RHSectorArchery *> Base;
    typedef iterator (Base::*Ucopy)(const_iterator, const_iterator, iterator);
    typedef void (Base::*Ufill)(iterator, unsigned, RHSectorArchery *const &);
    typedef void (Base::*Destroy)(iterator, iterator);
    typedef unsigned (Base::*Size)() const;
    Ucopy copy = &RHFastFindArcheryArray::_Ucopy;
    Ufill fill = &RHFastFindArcheryArray::_Ufill;
    Destroy destroy = &RHFastFindArcheryArray::_Destroy;
    Size getSize = &RHFastFindArcheryArray::size;
    iterator position = end();
    if ((unsigned)(_End - _Last) < 1)
    {
        unsigned grow = size() > 1 ? (this->*getSize)() : 1;
        int count = (this->*getSize)() + grow;
        iterator storage = allocator.allocate(count, (void *)0);
        iterator destination = (this->*copy)(_First, position, storage);
        (this->*fill)(destination, 1, value);
        ++destination;
        (this->*copy)(position, _Last, destination);
        (this->*destroy)(_First, _Last);
        allocator.deallocate(_First, _End - _First);
        _End = storage + count;
        _Last = storage + (this->*getSize)() + 1;
        _First = storage;
    }
    else if ((unsigned)(_Last - position) < 1)
    {
        (this->*copy)(position, _Last, position + 1);
        (this->*fill)(_Last, 1 - (_Last - position), value);
        std::fill(position, _Last, value);
        ++_Last;
    }
    else
    {
        (this->*copy)(_Last - 1, _Last, _Last);
        std::copy_backward(position, _Last - 1, _Last);
        std::fill(position, position + 1, value);
        ++_Last;
    }
    m_changed = true;
}

// FUNCTION: GAME 0x004fb230
void RHFastFindGrid::FUN_004fb230(SBFile &file)
{
    FUN_005e1d50(file, 0x4e4c4950, 2);
    g_unk0x006c06d0.RemoveAll();
    unsigned short count;
    file.Access(&count, 2);
    for (unsigned short i = 0; i < count; ++i)
    {
        RHSectorArchery *sector = new RHSectorArchery;
        sector->InitializeFromMissionStream(file);
        g_unk0x006c06d0.InsertLast(sector);
    }
    FUN_005e20c0(file);
}

// TEMPLATE: GAME 0x004fe420 FOLDED
// ?_Ucopy@?$vector@PAVRHSectorArchery@@V?$allocator@PAVRHSectorArchery@@@std@@@std@@IAEPAPAVRHSectorArchery@@PBQAV3@0PAPAV3@@Z

// TEMPLATE: GAME 0x004fe450 FOLDED
// ?_Ufill@?$vector@PAVRHSectorArchery@@V?$allocator@PAVRHSectorArchery@@@std@@@std@@IAEXPAPAVRHSectorArchery@@IABQAV3@@Z

// TEMPLATE: GAME 0x005008e0 FOLDED
// ?_Destroy@?$vector@PAVRHSectorArchery@@V?$allocator@PAVRHSectorArchery@@@std@@@std@@IAEXPAPAVRHSectorArchery@@0@Z

// LIBRARY: GAME 0x0059fbc0 FOLDED
// ?size@?$vector@PAVRHSectorArchery@@V?$allocator@PAVRHSectorArchery@@@std@@@std@@QBEIXZ

template<> inline void RHJumpSectorNodes::clear()
{
    iterator position = begin();
    iterator last = end();
    while (position != last)
        erase(position++);
}

template<> inline void SBList<RHUnk0051e5e0 *>::GoTo(int index)
{
    ((RHSectorActorList *)this)->Unk005c8e40(index);
}

// TEMPLATE: GAME 0x00424410 FOLDED
// ?insert@?$list@PAVRHUnk0051e5e0@@V?$allocator@PAVRHUnk0051e5e0@@@std@@@std@@QAE?AViterator@12@V312@ABQAVRHUnk0051e5e0@@@Z

// STUB: GAME 0x004fb510
void RHFastFindGrid::InitializeJumpStuffFromProtoStream(SBFile &file)
{
    SBList<RHUnk0051e5e0 *> sectors;
    FUN_005e1d50(file, 0x50505050, 4);
    RHUnk0051e5e0 *sector;
    unsigned short sectorCount;
    file.Access(&sectorCount, 2);
    for (unsigned short i = 0; i < sectorCount; ++i)
    {
        sector = new RHUnk0051e5e0;
        sector->Unk0051e700(file);
        sectors.InsertLast(sector);
    }
    unsigned short jumpCount;
    file.Access(&jumpCount, 2);
    for (unsigned short j = 0; j < jumpCount; ++j)
    {
        RHUnk0051e1e0 *first = new RHUnk0051e1e0;
        first->Unk0051e230(file, sectors);
        RHUnk0051e1e0 *second = new RHUnk0051e1e0;
        second->Unk0051e230(file, sectors);
        first->m_other = second;
        second->m_other = first;
        char mode;
        file.Access(&mode, 1);
        first->m_38 = mode;
        second->m_38 = mode;
        first->m_layer = second->m_sector->m_36;
        first->SetOwner(second->m_sector->m_98);
        ((RHUnk004e5270 *)&((RHUnk0057d490 *)first->Owner())->m_c8)->InsertLast(first);
        second->m_layer = first->m_sector->m_36;
        second->SetOwner(first->m_sector->m_98);
        ((RHUnk004e5270 *)&((RHUnk0057d490 *)second->Owner())->m_c8)->InsertLast(second);
        FUN_004ed690(first, first->m_layer, true);
        FUN_004ed690(second, second->m_layer, true);
        RHUnk0051b6e0 *gate = new RHUnk0051b6e0(first, second);
        m_gates.InsertLast((void *)gate);
        first->m_gate = gate;
        second->m_gate = gate;
    }
    for (unsigned short k = 0; k < sectorCount; ++k)
    {
        sector = sectors.At(k);
        sector->Unk0051e800();
        FUN_004e8bd0(sector, sector->m_36, true);
        if (sector->m_lines.size() == 0)
            SBAssert(1, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x27da,
                // STRING: GAME 0x006afdd0
                "AUF WIEDERSEHEN : Jump-zone (%f,%f) has no jump-line !",
                ((RHUnkSectorPoints *)((char *)sector + 4))->Unk0060cef0(0).m_x,
                ((RHUnkSectorPoints *)((char *)sector + 4))->Unk0060cef0(0).m_y);
    }
    FUN_005e20c0(file);
}

// FUNCTION: GAME 0x004fb8e0
void RHFastFindGrid::InitializeScriptStuffFromMissionStream(SBFile &file)
{
    FUN_005e1d50(file, 0x47554c50, 2);
    unsigned short count;
    file.Access(&count, 2);
    for (unsigned short i = 0; i < count; ++i)
    {
        RHUnk00522470 *point = new RHUnk00522470;
        point->Unk005224d0(file);
        FUN_004ebfe0(point, point->m_layer, true);
        void *value = point ? &point->m_14 : 0;
        m_40e0.InsertLast(value);
    }
    file.Access(&count, 2);
    for (unsigned short j = 0; j < count; ++j)
    {
        RHSectorScript *sector = new RHSectorScript;
        sector->InitializeFromMissionStream(file);
        if (!sector->m_active)
            sector->m_30 &= ~0x80;
        if (((RHUnkSectorPoints *)((char *)sector + 4))->Unk0060ce80() >= 3)
        {
            FUN_004e8bd0(sector, sector->m_36, true);
            FUN_004e99e0(sector, sector->m_36, true);
        }
        else
            SBAssert(0, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x284d,
                // STRING: GAME 0x006afe08
                "ACHTUNG : Script sector with less than 3 points !");
        RHObjectScript *value = sector;
        reinterpret_cast<RHFastFindGateArray &>(m_40e0).InsertLast(value, false);
    }
    FUN_005e20c0(file);
}

// FUNCTION: GAME 0x004fbc30
void RHFastFindGrid::InitializeMaskFromProtoStream(SBFile &file)
{
    FUN_005e1d50(file, 0x46414345, 2);
    unsigned short count;
    file.Access(&count, 2);
    for (unsigned short i = 0; i < count; ++i)
    {
        unsigned short layer;
        file.Access(&layer, 2);
        RHMask *mask = new RHMask;
        mask->InitializeFromProtoStream(file, this);
        FUN_004eda80(mask, layer, true);
        if ((unsigned char)(mask->m_flags >> 1) & 1)
            FUN_004eda80(mask, m_layerCount, false);
    }
    FUN_005e20c0(file);
}

#include "RHUnk00613e90.h"
#include "RHActorAreaCalls.h"

#include "RHUnk00571160Position.h"

struct RHFastFindAreaPlane
{
    undefined m_00[0xf4];
    float m_f4;
    float m_f8;
    float m_fc;
};


// FUNCTION: GAME 0x004fbd30
void RHFastFindGrid::Convert2DTo3D(RHUnk00613e90 &point, const SBGeoPoint2D &position, int type)
{
    float height = (float)(m_height << 6);
    RHUnk00613e90 from(position.X(), height, height - position.Y());
    RHUnk00613e90 to(position.X(), position.Y(), 0.0f);
    RHUnk005a3450 *obstacle;
    if (IsReachableImpact(from, to, point, obstacle, type))
        point = to;
}

// FUNCTION: GAME 0x004fbdd0
RHUnk00613e90 RHFastFindGrid::PositionToPoint3D(RHUnk00571160Position &position)
{
    SBGeoPoint2D point;
    RHUnk00613e90 result;
    point.m_x = position.x;
    point.m_y = position.y;
    RHFastFindAreaPlane *plane = 0;
    if (position.area && (unsigned char)(*(unsigned long *)((char *)position.area + 0x30) >> 1) & 1)
        plane = (RHFastFindAreaPlane *)((RHUnk0057d490 *)position.area)->FUN_0057d800(point);
    float z;
    if (!plane)
        z = 0.0f;
    else
        z = (plane->m_f4 * position.x + position.y * plane->m_f8 + plane->m_fc) / (1.0f - plane->m_f8);
    result.x = position.x;
    result.y = z + position.y;
    result.z = z;
    return result;
}

// FUNCTION: GAME 0x004fbec0
bool RHUnkPathGeometry::Unk004fbec0(SBFile &file, void *&value)
{
    RHFastFindGrid &grid = *(RHFastFindGrid *)this;
    unsigned short index;
    if (!file.m_bLoading)
    {
        if (value == 0)
            index = 0xffff;
        else
        {
            index = *(unsigned short *)((char *)value + 0x38);
            if (index >= (int)grid.m_sectors.size())
            {
                SBAssert(1, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x2928,
                    // STRING: GAME 0x006afe3c
                    "VERBOTEN : Serializing unknown sector.");
            }
        }
        if (file.Access(&index, 2) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x292c, "Serialize failed reason is %s", reason);
            return false;
        }
    }
    else
    {
        if (file.Access(&index, 2) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x2930, "Serialize failed reason is %s", reason);
            return false;
        }
        if (index != 0xffff)
        {
            if (index >= (int)grid.m_sectors.size())
                SBAssert(1, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x2936, "VERBOTEN : Serializing unknown sector.");
            value = grid.m_sectors[index];
            return true;
        }
        value = 0;
    }
    return true;
}

// FUNCTION: GAME 0x004fc030
bool RHUnkPathGeometry::Unk004fc030(SBFile &file, void *&value)
{
    RHFastFindGrid &grid = *(RHFastFindGrid *)this;
    short index;
    if (!file.m_bLoading)
    {
        if (value == 0)
            index = -1;
        else
            index = grid.m_gates.Find(value);
        if (file.Access(&index, 2) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x2953, "Serialize failed reason is %s", reason);
            return false;
        }
    }
    else
    {
        if (file.Access(&index, 2) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x2957, "Serialize failed reason is %s", reason);
            return false;
        }
        if (index == -1)
        {
            value = 0;
            return true;
        }
        value = grid.m_gates[index];
    }
    return true;
}

// FUNCTION: GAME 0x004fc180
bool RHUnkPathGeometry::Unk004fc180(SBFile &file, void *&value)
{
    RHFastFindGrid &grid = *(RHFastFindGrid *)this;
    short index;
    if (!file.m_bLoading)
    {
        if (value == 0)
            index = -1;
        else
            index = grid.m_projectionAreas.Find(value);
        if (file.Access(&index, 2) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x2976, "Serialize failed reason is %s", reason);
            return false;
        }
    }
    else
    {
        if (file.Access(&index, 2) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x297a, "Serialize failed reason is %s", reason);
            return false;
        }
        if (index == -1)
        {
            value = 0;
            return true;
        }
        value = grid.m_projectionAreas[index];
    }
    return true;
}

// FUNCTION: GAME 0x004fc2d0
bool RHUnkPathGeometry::Unk004fc2d0(SBFile &file, void *&value)
{
    RHFastFindGrid &grid = *(RHFastFindGrid *)this;
    short index;
    if (!file.m_bLoading)
    {
        if (value == 0)
            index = -1;
        else
            index = *(short *)((char *)value + 4) - 1;
        if (file.Access(&index, 2) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x2998, "Serialize failed reason is %s", reason);
            return false;
        }
    }
    else
    {
        if (file.Access(&index, 2) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x299c, "Serialize failed reason is %s", reason);
            return false;
        }
        if (index == -1)
        {
            value = 0;
            return true;
        }
        value = grid.m_layers->m_obstacles[index];
    }
    return true;
}

// FUNCTION: GAME 0x004fc3b0
bool RHFastFindGrid::SerializeLinePointer(SBFile &file, void *&value)
{
    unsigned short layerIndex;
    short lineIndex;
    if (!file.m_bLoading)
    {
        if (value == 0)
        {
            lineIndex = -1;
            layerIndex = 0xffff;
        }
        else
        {
            bool found = false;
            for (unsigned short i = 0; i < m_layerCount; ++i)
            {
                unsigned short lineCount = m_layers[i].m_lineCount;
                for (unsigned short j = 0; j < lineCount; ++j)
                {
                    found = m_layers[i].m_lines[j] == value;
                    if (found)
                    {
                        layerIndex = i;
                        lineIndex = j;
                        break;
                    }
                }
                if (found)
                    break;
            }
        }
        if (file.Access(&layerIndex, 2) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x29da, "Serialize failed reason is %s", reason);
            return false;
        }
        if (file.Access(&lineIndex, 2) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x29db, "Serialize failed reason is %s", reason);
            return false;
        }
    }
    else
    {
        if (file.Access(&layerIndex, 2) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x29df, "Serialize failed reason is %s", reason);
            return false;
        }
        if (file.Access(&lineIndex, 2) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, "P:\\Robin Hood\\RHfastfindgrid.cpp", 0x29e0, "Serialize failed reason is %s", reason);
            return false;
        }
        if (lineIndex == -1)
        {
            value = 0;
            return true;
        }
        value = m_layers[layerIndex].m_lines[lineIndex];
    }
    return true;
}

// FUNCTION: GAME 0x004fdb90
inline RHUnk00520ae0 &RHUnk00520ae0::operator=(const RHUnk00520ae0 &other)
{
    *(SBGeoPoint2D *)((char *)this + 4) = *(const SBGeoPoint2D *)(&other ? (const char *)&other + 4 : 0);
    *(int *)((char *)this + 0xc) = *(const int *)((const char *)&other + 0xc);
    *((char *)this + 0x10) = *((const char *)&other + 0x10);
    m_14.FUN_005fc430(other.m_14);
    m_1c.FUN_005fc430(other.m_1c);
    m_24 = other.m_24;
    m_28 = other.m_28;
    m_2c = other.m_2c;
    m_30 = other.m_30;
    m_34 = other.m_34;
    m_35 = other.m_35;
    m_36 = other.m_36;
    m_37 = other.m_37;
    m_38 = other.m_38;
    m_id = other.m_id;
    return *this;
}

// FUNCTION: GAME 0x004fd680
void FUN_004fd680(RHUnk00520ae0 *destination, const RHUnk00520ae0 &other)
{
    new (destination) RHUnk00520ae0(other);
}

class RHUnk004fd070Item
{
public:
    virtual ~RHUnk004fd070Item();
    char m_04[0x3c];
};

class RHUnk004fd070
{
public:
    char m_00[4];
    RHUnk004fd070Item *m_first;
    RHUnk004fd070Item *m_last;
    RHUnk004fd070Item *m_end;
    ~RHUnk004fd070();
};

DECOMP_SIZE_ASSERT(RHUnk004fd070Item, 0x40)

// FUNCTION: GAME 0x004fd070
RHUnk004fd070::~RHUnk004fd070()
{
    RHUnk004fd070Item *last = m_last;
    for (RHUnk004fd070Item *item = m_first; item != last; ++item)
        item->~RHUnk004fd070Item();
    ::operator delete(m_first);
    m_first = 0;
    m_last = 0;
    m_end = 0;
}

// TEMPLATE: GAME 0x004fd0c0
// ?insert@?$vector@VRHUnk00520ae0@@V?$allocator@VRHUnk00520ae0@@@std@@@std@@QAEXPAVRHUnk00520ae0@@IABV3@@Z
template <> void std::vector<RHUnk00520ae0>::insert(RHUnk00520ae0 *position, unsigned count, const RHUnk00520ae0 &value)
{
    if ((unsigned)(_End - _Last) < count)
    {
        unsigned capacity = size() + (count < size() ? size() : count);
        RHUnk00520ae0 *storage = std::allocator<RHUnk00520ae0>().allocate(capacity, 0);
        RHUnk00520ae0 *destination = CopyConstructFastFindRepulsive(_First, position, storage);
        FillConstructFastFindRepulsive(destination, count, value);
        CopyConstructFastFindRepulsive(position, _Last, destination + count);
        RHUnk00520ae0 *last = _Last;
        for (RHUnk00520ae0 *destroyed = _First; destroyed != last; ++destroyed)
            destroyed->~RHUnk00520ae0();
        ::operator delete(_First);
        _End = storage + capacity;
        _Last = storage + size() + count;
        _First = storage;
    }
    else if ((unsigned)(_Last - position) < count)
    {
        CopyConstructFastFindRepulsive(position, _Last, position + count);
        FillConstructFastFindRepulsive(_Last, count - (_Last - position), value);
        std::fill(position, _Last, value);
        _Last += count;
    }
    else if (count > 0)
    {
        CopyConstructFastFindRepulsive(_Last - count, _Last, _Last);
        std::copy_backward(position, _Last - count, _Last);
        std::fill(position, position + count, value);
        _Last += count;
    }
}

#include "RHCampaignArrayOps.h"
#include "RHFastFindRecords.h"
#include "RHUnk0057ee90.h"
#include "RHEngine.h"

DECOMP_STATIC_ASSERT(offsetof(RHUnk004fd7f0, m_points) == 0)
DECOMP_STATIC_ASSERT(offsetof(RHUnk004fd7f0, m_lines) == 0x20)
DECOMP_SIZE_ASSERT(RHFastFindLayerLineVector, 0x10)
DECOMP_SIZE_ASSERT(RHFastFindLayerLines, 0x20)
DECOMP_STATIC_ASSERT(offsetof(RHUnk004fd7f0, m_sectors) == 0x40)
DECOMP_STATIC_ASSERT(offsetof(RHUnk004fd7f0, m_obstacles) == 0x60)
DECOMP_STATIC_ASSERT(offsetof(RHUnk004fd7f0, m_masks) == 0x80)
DECOMP_STATIC_ASSERT(offsetof(RHUnk004fd7f0, m_paths) == 0xa0)
DECOMP_SIZE_ASSERT(RHFastFindCellSectors, 0x20)
DECOMP_SIZE_ASSERT(RHFastFindSlot, 8)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindGrid, m_slots) == 4)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindSlot, m_occupied) == 5)
DECOMP_STATIC_ASSERT(offsetof(RHUnk004fda20, m_40) == 0x40)
DECOMP_STATIC_ASSERT(offsetof(RHUnk004fda20, m_60) == 0x60)
DECOMP_STATIC_ASSERT(offsetof(RHUnk004fda20, m_masks) == 0x80)
DECOMP_SIZE_ASSERT(SBArray<RHUnk0051e1e0 *>, 0x20)
DECOMP_SIZE_ASSERT(RHUnk004fd7f0, 0xc0)
DECOMP_SIZE_ASSERT(RHUnk004fda20, 0xa0)
DECOMP_SIZE_ASSERT(RHUnk004fe200, 0xdc)
DECOMP_SIZE_ASSERT(RHUnk004fe260, 0xbc)
DECOMP_STATIC_ASSERT(offsetof(RHUnk004fe200, m_changed) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHUnk004fe260, m_changed) == 0x14)

DECOMP_STATIC_ASSERT(offsetof(RHFastFindGrid, m_cellRecordArray) == 0x3f7c)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindGrid, m_layerRecords) == 0x3ea0)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindGrid, m_4100) == 0x4100)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindGrid, m_4160) == 0x4160)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindGrid, m_materials) == 0x4120)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindGrid, m_list) == 0x418c)
DECOMP_SIZE_ASSERT(RHFastFindGridList, 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindGridList, m_current) == 0xc)
DECOMP_SIZE_ASSERT(RHFastFindCursorList, 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindCursorList, m_cursor) == 0xc)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindCursorList, m_dirty) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_4ad0) == 0x4ad0)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindLayer, m_points) == 0x04)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindLayer, m_lines) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindLayer, m_sectorCount) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindLayer, m_sectors) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindLayer, m_obstacles) == 0x1c)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindLayer, m_masks) == 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindLayer, m_paths) == 0x2c)
DECOMP_SIZE_ASSERT(RHFastFindCell, 0x28)
DECOMP_SIZE_ASSERT(RHFastFindLayer, 0x30)

template<class Bucket>
inline int FastFindBucketSize(const Bucket &source)
{
    return source.begin() == 0 ? 0 : source.end() - source.begin();
}

template<class T>
inline T &FastFindRecordAt(T *first, unsigned index)
{
    return first[index];
}

template<class T>
inline void ClearFastFindStage(T *top, T *first, T *&end, volatile bool &dirty)
{
    T *start = std::copy(top, end, first);
    T *last = end;
    for (T *i = start; i != last; ++i)
        i->~T();
    end = start;
    dirty = true;
}

#define RH_FINALIZE_BUCKET(Source, Target, Count, Items, Type) \
    { \
        count = FastFindBucketSize(Source); \
        (Target).Count = count; \
        if (!count) \
            (Target).Items = 0; \
        else \
        { \
            (Target).Items = new (operator new(sizeof(Type *) * count)) Type *[count]; \
            for (unsigned short k = 0; k < count; ++k) \
                (Target).Items[k] = (Type *)(Source).begin()[k]; \
        } \
    }

// FUNCTION: GAME 0x004e8070
void RHFastFindGrid::Finalize()
{
    unsigned short count;
    unsigned short layers = m_layerCount + 1;
    unsigned cellCount = (unsigned)m_height * m_width * layers;
    m_cells = new (operator new(sizeof(RHFastFindCell) * cellCount)) RHFastFindCell[cellCount];
    unsigned long cell = 0;
    for (unsigned short level = 0; level < layers; ++level)
        for (unsigned short y = 0; y < m_height; ++y)
            for (unsigned short x = 0; x < m_width; ++x)
            {
                unsigned stagedCell = cell;
                RH_FINALIZE_BUCKET(FastFindRecordAt(m_cellRecordArray.First(), stagedCell).m_00, FastFindRecordAt(m_cells, cell), m_localPointCount, m_localPoints, void)
                RH_FINALIZE_BUCKET(FastFindRecordAt(m_cellRecordArray.First(), stagedCell).m_20, FastFindRecordAt(m_cells, cell), m_lineCount, m_lines, void)
                RH_FINALIZE_BUCKET(FastFindRecordAt(m_cellRecordArray.First(), stagedCell).m_40, FastFindRecordAt(m_cells, cell), m_extraCount, m_extraValues, RHSector)
                RH_FINALIZE_BUCKET(FastFindRecordAt(m_cellRecordArray.First(), stagedCell).m_60, FastFindRecordAt(m_cells, cell), m_obstacleCount, m_obstacles, void)
                RH_FINALIZE_BUCKET(FastFindRecordAt(m_cellRecordArray.First(), stagedCell).m_masks.m_values, FastFindRecordAt(m_cells, cell), m_pointCount, m_points, void)
                ++cell;
            }
    m_layers = new (operator new(sizeof(RHFastFindLayer) * layers)) RHFastFindLayer[layers];
    for (unsigned short levelIndex = 0; levelIndex < layers; ++levelIndex)
    {
        unsigned stagedLayer = levelIndex;
        count = FastFindRecordAt(m_layerRecords.First(), stagedLayer).m_points.size();
        FastFindRecordAt(m_layers, levelIndex).m_pointCount = count;
        RH_FINALIZE_BUCKET(FastFindRecordAt(m_layerRecords.First(), stagedLayer).m_points, FastFindRecordAt(m_layers, levelIndex), m_pointCount, m_points, RHUnk005209d0)
        RH_FINALIZE_BUCKET(FastFindRecordAt(m_layerRecords.First(), stagedLayer).m_lines, FastFindRecordAt(m_layers, levelIndex), m_lineCount, m_lines, RHFastFindLine)
        RH_FINALIZE_BUCKET(FastFindRecordAt(m_layerRecords.First(), stagedLayer).m_sectors, FastFindRecordAt(m_layers, levelIndex), m_sectorCount, m_sectors, RHSector)
        RH_FINALIZE_BUCKET(FastFindRecordAt(m_layerRecords.First(), stagedLayer).m_obstacles, FastFindRecordAt(m_layers, levelIndex), m_obstacleCount, m_obstacles, RHUnk005a3450)
        RH_FINALIZE_BUCKET(FastFindRecordAt(m_layerRecords.First(), stagedLayer).m_masks, FastFindRecordAt(m_layers, levelIndex), m_maskCount, m_masks, RHMask)
        RH_FINALIZE_BUCKET(FastFindRecordAt(m_layerRecords.First(), stagedLayer).m_paths, FastFindRecordAt(m_layers, levelIndex), m_pathCount, m_paths, RHPatch)
    }
    ClearFastFindStage(m_cellRecordArray.Last(), m_cellRecordArray.First(), m_cellRecordArray.Last(), m_cellRecordArray.m_changed);
    ClearFastFindStage(m_layerRecords.Last(), m_layerRecords.First(), m_layerRecords.Last(), m_layerRecords.m_changed);
    unsigned short gates = m_gates.size();
    for (unsigned short first = 0; first < gates; ++first)
    {
        RHUnk0051a5e0 *gate = (RHUnk0051a5e0 *)m_gates.First()[first];
        for (unsigned short second = first + 1; second < gates; ++second)
            gate->Link((RHUnk0051a5e0 *)m_gates[second]);
    }
    if (g_pEngine->m_4ad0 == 4 || g_pEngine->m_4ad0 == 2)
    {
        unsigned short sectors = m_sectors.size();
        for (unsigned short i = 0; i < sectors; ++i)
        {
            RHSector *sector = (RHSector *)m_sectors[i];
            if (sector && (sector->HeightFlag() & 1))
                static_cast<RHUnk0057ee90 *>(sector)->FUN_0057ef70();
        }
    }
    void **next = std::copy(m_materials.end(), m_materials.end(), m_materials.begin());
    for (void **item = next, **end = m_materials.end(); item != end; ++item)
        std::_Destroy(item);
    m_materials.Last() = next;
    m_materials.m_changed = true;
}

#undef RH_FINALIZE_BUCKET

template<bool Nonthrowing>
class RHFastFindClearedWordArray
{
public:
    std::vector<unsigned long> m_values;
    char m_10[0x10];
    ~RHFastFindClearedWordArray();

private:
    void Clear()
    {
        reinterpret_cast<RHCampaignArrayOps *>(this)->FUN_0044ea70();
    }
};

template<>
inline RHFastFindClearedWordArray<false>::~RHFastFindClearedWordArray()
{
    Clear();
}

template<>
inline RHFastFindClearedWordArray<true>::~RHFastFindClearedWordArray() throw()
{
    Clear();
}

class RHFastFindErasedWordArray
{
public:
    std::vector<unsigned long> m_values;
    char m_10[0x10];
    ~RHFastFindErasedWordArray()
    {
        m_values.clear();
    }
};

class RHFastFindCachedRecordC0
{
public:
    RHFastFindClearedWordArray<false> m_00;
    RHFastFindClearedWordArray<false> m_20;
    RHFastFindClearedWordArray<true> m_40;
    RHFastFindClearedWordArray<true> m_60;
    RHFastFindClearedWordArray<false> m_80;
    RHFastFindClearedWordArray<true> m_a0;
};

class RHFastFindCachedRecordA0
{
public:
    RHFastFindErasedWordArray m_00;
    RHFastFindClearedWordArray<false> m_20;
    RHFastFindClearedWordArray<true> m_40;
    RHFastFindClearedWordArray<true> m_60;
    RHFastFindClearedWordArray<false> m_80;
};

class RHUnk004fd3d0
{
public:
    std::vector<RHUnk004fd7f0> m_values;
    char m_10[0xc];
    RHFastFindCachedRecordC0 m_1c;
    ~RHUnk004fd3d0();
};

// STUB: GAME 0x004fd3d0
RHUnk004fd3d0::~RHUnk004fd3d0()
{
    m_values.erase(m_values.begin(), m_values.end());
}

class RHUnk004fd530
{
public:
    std::vector<RHUnk004fda20> m_values;
    char m_10[0xc];
    RHFastFindCachedRecordA0 m_1c;
    ~RHUnk004fd530();
};

DECOMP_SIZE_ASSERT(RHFastFindClearedWordArray<false>, 0x20)
DECOMP_SIZE_ASSERT(RHFastFindClearedWordArray<true>, 0x20)
DECOMP_SIZE_ASSERT(RHFastFindErasedWordArray, 0x20)
DECOMP_SIZE_ASSERT(RHFastFindCachedRecordC0, 0xc0)
DECOMP_SIZE_ASSERT(RHFastFindCachedRecordA0, 0xa0)
DECOMP_SIZE_ASSERT(RHUnk004fd3d0, 0xdc)
DECOMP_SIZE_ASSERT(RHUnk004fd530, 0xbc)

// Parked: the unwind map uses a separate cached-record destructor.
// STUB: GAME 0x004fd530
RHUnk004fd530::~RHUnk004fd530()
{
    m_values.erase(m_values.begin(), m_values.end());
}

// FUNCTION: GAME 0x004fd750
RHUnk004fd7f0::RHUnk004fd7f0()
{
}

// FUNCTION: GAME 0x004fd9a0
RHUnk004fda20::RHUnk004fda20()
{
}

template<> inline RHFastFindCellWords<RHFastFindLine>::~RHFastFindCellWords()
{
    EraseAll();
}

template<> inline RHFastFindCellWords<RHSector>::~RHFastFindCellWords() throw()
{
    EraseAll();
}

// FUNCTION: GAME 0x004fda20
RHUnk004fda20::~RHUnk004fda20()
{
}

// FUNCTION: GAME 0x004fdc20
RHUnk005209d0 &RHUnk005209d0::Unk004fdc20(const RHUnk005209d0 &other)
{
    *(SBGeoPoint2D *)((char *)this + 4) = *(const SBGeoPoint2D *)(&other ? (const char *)&other + 4 : 0);
    *(int *)((char *)this + 0xc) = *(const int *)((const char *)&other + 0xc);
    *((char *)this + 0x10) = *((const char *)&other + 0x10);
    return *this;
}

class RHUnk004fdc90
{
public:
    void FUN_004fdc90();
    int m_0;
    RHUnk004fd7f0 *m_4;
    RHUnk004fd7f0 *m_8;
    RHUnk004fd7f0 *m_c;
};

// FUNCTION: GAME 0x004fdc90
void RHUnk004fdc90::FUN_004fdc90()
{
    RHUnk004fd7f0 *last = m_8;
    RHUnk004fd7f0 *first = m_4;
    for (; first != last; ++first)
        first->~RHUnk004fd7f0();
    operator delete(m_4);
    m_4 = 0;
    m_8 = 0;
    m_c = 0;
}

// LIBRARY: GAME 0x004609a0 FOLDED
// ?erase@?$vector@PAXV?$allocator@PAX@std@@@std@@QAEPAPAXPAPAX0@Z

// LIBRARY: GAME 0x004609a0 FOLDED
// ?erase@?$vector@PAVRHPatch@@V?$allocator@PAVRHPatch@@@std@@@std@@QAEPAPAVRHPatch@@PAPAV3@0@Z

// LIBRARY: GAME 0x004609a0 FOLDED
// ?erase@?$vector@PAVRHMask@@V?$allocator@PAVRHMask@@@std@@@std@@QAEPAPAVRHMask@@PAPAV3@0@Z

// LIBRARY: GAME 0x004609a0 FOLDED
// ?erase@?$vector@PAVRHFastFindLine@@V?$allocator@PAVRHFastFindLine@@@std@@@std@@QAEPAPAVRHFastFindLine@@PAPAV3@0@Z

// LIBRARY: GAME 0x004609a0 FOLDED
// ?erase@?$vector@PAVRHUnk005209d0@@V?$allocator@PAVRHUnk005209d0@@@std@@@std@@QAEPAPAVRHUnk005209d0@@PAPAV3@0@Z

// LIBRARY: GAME 0x004609a0 FOLDED
// ?erase@?$vector@PAVRHSector@@V?$allocator@PAVRHSector@@@std@@@std@@QAEPAPAVRHSector@@PAPAV3@0@Z

// LIBRARY: GAME 0x004609a0 FOLDED
// ?erase@?$vector@PAVRHUnk005a3450@@V?$allocator@PAVRHUnk005a3450@@@std@@@std@@QAEPAPAVRHUnk005a3450@@PAPAV3@0@Z

// LIBRARY: GAME 0x004609a0 FOLDED
// ?erase@?$vector@KV?$allocator@K@std@@@std@@QAEPAKPAK0@Z

// TEMPLATE: GAME 0x004582d0 FOLDED
// ?insert@?$vector@PAVRHPatch@@V?$allocator@PAVRHPatch@@@std@@@std@@QAEXPAPAVRHPatch@@IABQAV3@@Z

// TEMPLATE: GAME 0x004582d0 FOLDED
// ?insert@?$vector@PAVRHMask@@V?$allocator@PAVRHMask@@@std@@@std@@QAEXPAPAVRHMask@@IABQAV3@@Z

// TEMPLATE: GAME 0x004582d0 FOLDED
// ?insert@?$vector@PAVRHFastFindLine@@V?$allocator@PAVRHFastFindLine@@@std@@@std@@QAEXPAPAVRHFastFindLine@@IABQAV3@@Z

// TEMPLATE: GAME 0x004582d0 FOLDED
// ?insert@?$vector@PAVRHUnk005a3450@@V?$allocator@PAVRHUnk005a3450@@@std@@@std@@QAEXPAPAVRHUnk005a3450@@IABQAV3@@Z

// TEMPLATE: GAME 0x004582d0 FOLDED
// ?insert@?$vector@PAVRHUnk005209d0@@V?$allocator@PAVRHUnk005209d0@@@std@@@std@@QAEXPAPAVRHUnk005209d0@@IABQAV3@@Z

// TEMPLATE: GAME 0x004582d0 FOLDED
// ?insert@?$vector@PAVRHSector@@V?$allocator@PAVRHSector@@@std@@@std@@QAEXPAPAVRHSector@@IABQAV3@@Z

// TEMPLATE: GAME 0x005008e0 FOLDED
// ?_Destroy@?$vector@PAVRHPatch@@V?$allocator@PAVRHPatch@@@std@@@std@@IAEXPAPAVRHPatch@@0@Z

// TEMPLATE: GAME 0x005008e0 FOLDED
// ?_Destroy@?$vector@PAVRHMask@@V?$allocator@PAVRHMask@@@std@@@std@@IAEXPAPAVRHMask@@0@Z

// TEMPLATE: GAME 0x0059fb00 FOLDED
// ?_Construct@std@@YAXPAPAXABQAX@Z

// TEMPLATE: GAME 0x0059fb00 FOLDED
// ?_Construct@std@@YAXPAPAVRHUnk005a3450@@ABQAV2@@Z

// TEMPLATE: GAME 0x0059fb00 FOLDED
// ?_Construct@std@@YAXPAPAVRHUnk005209d0@@ABQAV2@@Z

// TEMPLATE: GAME 0x004fe420 FOLDED
// ?_Ucopy@?$vector@PAVRHUnk005a3450@@V?$allocator@PAVRHUnk005a3450@@@std@@@std@@IAEPAPAVRHUnk005a3450@@PBQAV3@0PAPAV3@@Z

// TEMPLATE: GAME 0x004fe420 FOLDED
// ?_Ucopy@?$vector@PAVRHUnk005209d0@@V?$allocator@PAVRHUnk005209d0@@@std@@@std@@IAEPAPAVRHUnk005209d0@@PBQAV3@0PAPAV3@@Z

// TEMPLATE: GAME 0x004fe450 FOLDED
// ?_Ufill@?$vector@PAVRHUnk005a3450@@V?$allocator@PAVRHUnk005a3450@@@std@@@std@@IAEXPAPAVRHUnk005a3450@@IABQAV3@@Z

// TEMPLATE: GAME 0x004fe450 FOLDED
// ?_Ufill@?$vector@PAVRHUnk005209d0@@V?$allocator@PAVRHUnk005209d0@@@std@@@std@@IAEXPAPAVRHUnk005209d0@@IABQAV3@@Z

// TEMPLATE: GAME 0x005008e0 FOLDED
// ?_Destroy@?$vector@PAVRHUnk005a3450@@V?$allocator@PAVRHUnk005a3450@@@std@@@std@@IAEXPAPAVRHUnk005a3450@@0@Z

// TEMPLATE: GAME 0x005008e0 FOLDED
// ?_Destroy@?$vector@PAVRHUnk005209d0@@V?$allocator@PAVRHUnk005209d0@@@std@@@std@@IAEXPAPAVRHUnk005209d0@@0@Z

// TEMPLATE: GAME 0x005008e0 FOLDED
// ?_Destroy@?$vector@PAVRHSector@@V?$allocator@PAVRHSector@@@std@@@std@@IAEXPAPAVRHSector@@0@Z

// LIBRARY: GAME 0x0059fbc0 FOLDED
// ?size@?$vector@PAVRHUnk005a3450@@V?$allocator@PAVRHUnk005a3450@@@std@@@std@@QBEIXZ

// LIBRARY: GAME 0x0059fbc0 FOLDED
// ?size@?$vector@PAVRHUnk005209d0@@V?$allocator@PAVRHUnk005209d0@@@std@@@std@@QBEIXZ

// TEMPLATE: GAME 0x004fe450 FOLDED
// ?_Ufill@?$vector@PAXV?$allocator@PAX@std@@@std@@IAEXPAPAXIABQAX@Z

// LIBRARY: GAME 0x0059fbc0 FOLDED
// ?size@?$vector@PAXV?$allocator@PAX@std@@@std@@QBEIXZ

__forceinline void AssignFastFindIntegers(RHFastFindPointerArray &destination,
    const RHFastFindPointerArray &source)
{
    if (&source != &destination)
    {
        typedef std::vector<void *> Values;
        void **(Values::*erase)(void **, void **) = &Values::erase;
        (destination.*erase)(destination.begin(), destination.end());
        ((SBResourceSurfaceArray *)&destination)->Assign(*(const SBResourceSurfaceArray *)&source, 0);
    }
}

__forceinline void AssignFastFindPointers(RHFastFindPointerArray &destination,
    const RHFastFindPointerArray &source)
{
    if (&source != &destination)
    {
        void **last = FUN_004598e0(destination.end(), destination.end(), destination.begin());
        ((RHScriptFXArray *)&destination)->Unk005008e0(last, destination.end());
        destination.Last() = last;
        ((SBResourceSurfaceArray *)&destination)->Assign(*(const SBResourceSurfaceArray *)&source, 0);
    }
}

__forceinline void AssignFastFindPlain(RHFastFindPointerArray &destination,
    const RHFastFindPointerArray &source)
{
    if (&source != &destination)
    {
        void **last = std::copy(destination.end(), destination.end(), destination.begin());
        ((RHScriptFXArray *)&destination)->Unk005008e0(last, destination.end());
        destination.Last() = last;
        ((SBResourceSurfaceArray *)&destination)->Assign(*(const SBResourceSurfaceArray *)&source, 0);
    }
}

// SIZE 0xc0
typedef RHUnk004fda20 RHFastFindRecordA0;

DECOMP_SIZE_ASSERT(RHFastFindRangeArray, 0x20)
DECOMP_SIZE_ASSERT(RHFastFindPointerValue<RHUnk005a3450>, sizeof(void *))
DECOMP_SIZE_ASSERT(RHFastFindAddress, sizeof(void *))
DECOMP_SIZE_ASSERT(RHFastFindRecordC0, 0xc0)
DECOMP_SIZE_ASSERT(RHFastFindRecordA0, 0xa0)

// TEMPLATE: GAME 0x0051d120 FOLDED
// ??1RHFastFindRangeArray@@QAE@XZ

// TEMPLATE: GAME 0x0051d120 FOLDED
// ??1SBResourceSurfaceArray@@QAE@XZ

// LIBRARY: GAME 0x00570330 FOLDED
// ??1?$vector@KV?$allocator@K@std@@@std@@QAE@XZ

void FUN_004fe9d0(RHUnk004fd7f0 *destination, const RHUnk004fd7f0 &value);

inline RHUnk004fd7f0::RHUnk004fd7f0(const RHUnk004fd7f0 &other)
    : m_points(other.m_points), m_lines(other.m_lines), m_sectors(other.m_sectors),
      m_obstacles(other.m_obstacles), m_masks(other.m_masks), m_paths(other.m_paths, std::allocator<RHPatch *>())
{
}

// FUNCTION: GAME 0x004fe9d0
void FUN_004fe9d0(RHUnk004fd7f0 *destination, const RHUnk004fd7f0 &value)
{
    new (destination) RHUnk004fd7f0(value);
}

// FUNCTION: GAME 0x004feb10
void FUN_004feb10(RHFastFindRecordA0 *destination, const RHFastFindRecordA0 &value)
{
    new (destination) RHFastFindRecordA0(value);
}

inline void RHUnk004fe200::Insert(RHUnk004fd7f0 *position, unsigned count, const RHUnk004fd7f0 &value)
{
    if ((unsigned)(_End - _Last) < count)
    {
        unsigned capacity = FUN_004fe220() + (count < Size() ? Size() : count);
        RHUnk004fd7f0 *storage = std::allocator<RHUnk004fd7f0>().allocate(capacity, 0);
        RHUnk004fd7f0 *destination = Unk004fe340(_First, position, storage);
        Unk004fe380(destination, count, value);
        Unk004fe340(position, _Last, destination + count);
        FUN_004fe250(_First, _Last);
        ::operator delete(_First);
        _End = storage + capacity;
        _Last = storage + FUN_004fe220() + count;
        _First = storage;
    }
    else if ((unsigned)(_Last - position) < count)
    {
        Unk004fe340(position, _Last, position + count);
        Unk004fe380(_Last, count - (_Last - position), value);
        FUN_004fe480(position, _Last, value);
        _Last += count;
    }
    else if (count > 0)
    {
        Unk004fe340(_Last - count, _Last, _Last);
        FUN_004fe5e0(position, _Last - count, _Last);
        FUN_004fe480(position, position + count, value);
        _Last += count;
    }
}

// FUNCTION: GAME 0x004fdcd0
void RHUnk004fe200::Resize(unsigned count, const RHUnk004fd7f0 &value)
{
    if (Size() < count)
        Insert(_Last, count - Size(), value);
    else if (count < Size())
    {
        RHUnk004fd7f0 *destination = std::copy(_Last, _Last, _First + count);
        RHUnk004fd7f0 *last = _Last;
        for (RHUnk004fd7f0 *destroyed = destination; destroyed != last; ++destroyed)
            destroyed->~RHUnk004fd7f0();
        _Last = destination;
    }
}

inline void RHUnk004fe260::Insert(RHUnk004fda20 *position, unsigned count, const RHUnk004fda20 &value)
{
    if ((unsigned)(_End - _Last) < count)
    {
        unsigned capacity = FUN_004fe280() + (count < Size() ? Size() : count);
        RHUnk004fda20 *storage = std::allocator<RHUnk004fda20>().allocate(capacity, 0);
        RHUnk004fda20 *destination = Unk004fe3b0(_First, position, storage);
        Unk004fe3f0(destination, count, value);
        Unk004fe3b0(position, _Last, destination + count);
        FUN_004fe2b0(_First, _Last);
        ::operator delete(_First);
        _End = storage + capacity;
        _Last = storage + FUN_004fe280() + count;
        _First = storage;
    }
    else if ((unsigned)(_Last - position) < count)
    {
        Unk004fe3b0(position, _Last, position + count);
        Unk004fe3f0(_Last, count - (_Last - position), value);
        FUN_004fe750(position, _Last, value);
        _Last += count;
    }
    else if (count > 0)
    {
        Unk004fe3b0(_Last - count, _Last, _Last);
        FUN_004fe880(position, _Last - count, _Last);
        FUN_004fe750(position, position + count, value);
        _Last += count;
    }
}

// FUNCTION: GAME 0x004fdf80
void RHUnk004fe260::Resize(unsigned count, const RHUnk004fda20 &value)
{
    if (Size() < count)
        Insert(_Last, count - Size(), value);
    else if (count < Size())
    {
        RHUnk004fda20 *destination = std::copy(_Last, _Last, _First + count);
        RHUnk004fda20 *last = _Last;
        for (RHUnk004fda20 *destroyed = destination; destroyed != last; ++destroyed)
            destroyed->~RHUnk004fda20();
        _Last = destination;
    }
}

template<class T>
inline void AppendMotionPointer(SBArray<T *> &values, T *const &value)
{
    SBVectorAppend<unsigned long>(reinterpret_cast<std::vector<unsigned long> &>(values),
        reinterpret_cast<const unsigned long &>(value));
    values.m_changed = true;
}

inline void AppendMotionLayer(RHPathMotionLayers &layers, RHPathMotionLayer *layer)
{
    AppendMotionPointer<RHPathMotionLayer>(layers, layer);
}

// STUB: GAME 0x004eb120
void RHFastFindGrid::InitializeMotionObstaclesFromProtoStream(SBFile &file, RHPathFinder *)
{
    SBGeoPoint2D point;
    SBGeoSegment2D segment(SBGeoPoint2D(0.0f, 0.0f), SBGeoPoint2D(0.0f, 0.0f));
    unsigned short layerCount;
    file.Access(&layerCount, 2);
    unsigned layerRecordCount = layerCount + 1;
    m_layerRecords.Resize(layerRecordCount);
    unsigned cellRecordCount = (unsigned)m_height * m_width * (layerCount + 1);
    m_cellRecordArray.Resize(cellRecordCount);
    m_layerCount = layerCount;

    for (unsigned short layer = 0; layer < layerCount; ++layer)
    {
        unsigned short areaCount;
        file.Access(&areaCount, 2);
        RHPathMotionLayer *areas = new RHPathMotionLayer;
        AppendMotionLayer(*g_unk0x006c0da0, areas);
        RHPathMotionLayer *alternatives = new RHPathMotionLayer;
        AppendMotionLayer(*g_unk0x006c0dac, alternatives);

        for (unsigned short index = 0; index < areaCount; ++index)
        {
            RHmotionArea *area = new RHmotionArea;
            AppendMotionPointer<RHmotionArea>(*areas, area);

            unsigned char lift;
            file.Access(&lift, 1);
            if (lift)
                area->m_sector = new RHSectorLift;
            else
                area->m_sector = new RHUnk0057d490;
            file.Access(&area->m_sector->m_54, 4);
            area->m_sector->m_30 |= 0x40;
            area->m_sector->Unk0057cd60(file, false);
            area->m_sector->m_36 = layer;
            FUN_004e8bd0(area->m_sector, layer, true);
            CreateStaticRepulsivePoints(*area->m_sector, layer, true);
            FUN_004e99e0(area->m_sector, layer, true);

            unsigned short segmentCount;
            file.Access(&segmentCount, 2);
            for (unsigned short edge = 0; edge < segmentCount; ++edge)
            {
                short x, y;
                file.Access(&x, 2);
                file.Access(&y, 2);
                point.Set(x, y);
                segment.First() = point;
                file.Access(&x, 2);
                file.Access(&y, 2);
                point.Set(x, y);
                segment.Second() = point;
                area->m_outline.Append(segment);
            }

            unsigned long alternativeFlag;
            file.Access(&alternativeFlag, 4);
            area->m_sector->m_ec = alternativeFlag != 0;
            RHmotionArea *alternative = new RHmotionArea(std::allocator<RHSector *>());
            AppendMotionPointer<RHmotionArea>(*alternatives, alternative);

            unsigned short sectorCount;
            file.Access(&sectorCount, 2);
            for (unsigned short sectorIndex = 0; sectorIndex < sectorCount; ++sectorIndex)
            {
                RHSector *sector = new RHSector(0x42);
                area->m_subsectors.InsertLastWithConstruct(sector);
                file.Access(&sector->m_54, 4);
                sector->Unk0057cd60(file, false);
                sector->m_36 = layer;
                FUN_004e8bd0(sector, layer, true);
                CreateStaticRepulsivePoints(*sector, layer, true);
                FUN_004e99e0(sector, layer, true);
            }
        }
    }

    m_4184 = new RHUnk0057d490;
    m_sectors.InsertLast(m_4184);
}

// FUNCTION: GAME 0x004fe340
RHUnk004fd7f0 *RHUnk004fe200::Unk004fe340(const RHUnk004fd7f0 *first,
    const RHUnk004fd7f0 *last, RHUnk004fd7f0 *destination)
{
    for (; first != last; ++destination, ++first)
        FUN_004fe9d0(destination, *first);
    return destination;
}

// FUNCTION: GAME 0x004fe380
void RHUnk004fe200::Unk004fe380(RHUnk004fd7f0 *destination, unsigned int count,
    const RHUnk004fd7f0 &value)
{
    for (; count > 0; --count, ++destination)
        FUN_004fe9d0(destination, value);
}

// FUNCTION: GAME 0x004fe3b0
RHFastFindRecordA0 *RHUnk004fe260::Unk004fe3b0(const RHFastFindRecordA0 *first,
    const RHFastFindRecordA0 *last, RHFastFindRecordA0 *destination)
{
    for (; first != last; ++destination, ++first)
        FUN_004feb10(destination, *first);
    return destination;
}

// FUNCTION: GAME 0x004fe3f0
void RHUnk004fe260::Unk004fe3f0(RHFastFindRecordA0 *destination, unsigned int count,
    const RHFastFindRecordA0 &value)
{
    for (; count > 0; --count, ++destination)
        FUN_004feb10(destination, value);
}

// TEMPLATE: GAME 0x004fe420 FOLDED
// ?_Ucopy@?$vector@KV?$allocator@K@std@@@std@@IAEPAKPBK0PAK@Z

// TEMPLATE: GAME 0x004fe420 FOLDED
// ?_Ucopy@?$vector@PAVRHPCDescription@@V?$allocator@PAVRHPCDescription@@@std@@@std@@IAEPAPAVRHPCDescription@@PBQAV3@0PAPAV3@@Z

// TEMPLATE: GAME 0x004fe420 FOLDED
// ?_Ucopy@?$vector@PAXV?$allocator@PAX@std@@@std@@IAEPAPAXPBQAX0PAPAX@Z

// TEMPLATE: GAME 0x004fe420 FOLDED
// ?_Ucopy@?$vector@PAVRHReceiverInterface@@V?$allocator@PAVRHReceiverInterface@@@std@@@std@@IAEPAPAVRHReceiverInterface@@PBQAV3@0PAPAV3@@Z

// TEMPLATE: GAME 0x004fe420 FOLDED
// ?_Ucopy@?$vector@PAVRHUnk0051aa00@@V?$allocator@PAVRHUnk0051aa00@@@std@@@std@@IAEPAPAVRHUnk0051aa00@@PBQAV3@0PAPAV3@@Z

// TEMPLATE: GAME 0x004fe420 FOLDED
// ?_Ucopy@?$vector@PAVRHMission@@V?$allocator@PAVRHMission@@@std@@@std@@IAEPAPAVRHMission@@PBQAV3@0PAPAV3@@Z

// TEMPLATE: GAME 0x004fe420 FOLDED
// ?_Ucopy@?$vector@PAVRHSaveGame@@V?$allocator@PAVRHSaveGame@@@std@@@std@@IAEPAPAVRHSaveGame@@PBQAV3@0PAPAV3@@Z

// TEMPLATE: GAME 0x004fe420 FOLDED
// ?_Ucopy@?$vector@HV?$allocator@H@std@@@std@@IAEPAHPBH0PAH@Z

// TEMPLATE: GAME 0x004fe420 FOLDED
// ?Unk004fe420@RHScriptFXArray@@QAEPAPAXPAPAX00@Z
void **RHScriptFXArray::Unk004fe420(void **first, void **last, void **destination)
{
    for (; first != last; ++first, ++destination)
        if (destination)
            *destination = *first;
    return destination;
}

// TEMPLATE: GAME 0x004fe450 FOLDED
// ?_Ufill@?$vector@KV?$allocator@K@std@@@std@@IAEXPAKIABK@Z

// TEMPLATE: GAME 0x004fe450 FOLDED
// ?_Ufill@?$vector@PAVRHPCDescription@@V?$allocator@PAVRHPCDescription@@@std@@@std@@IAEXPAPAVRHPCDescription@@IABQAV3@@Z

// TEMPLATE: GAME 0x004fe450 FOLDED
// ?_Ufill@?$vector@PAVRHReceiverInterface@@V?$allocator@PAVRHReceiverInterface@@@std@@@std@@IAEXPAPAVRHReceiverInterface@@IABQAV3@@Z

// TEMPLATE: GAME 0x004fe450 FOLDED
// ?_Ufill@?$vector@PAVRHUnk0051aa00@@V?$allocator@PAVRHUnk0051aa00@@@std@@@std@@IAEXPAPAVRHUnk0051aa00@@IABQAV3@@Z

// TEMPLATE: GAME 0x004fe450 FOLDED
// ?_Ufill@?$vector@PAVRHSaveGame@@V?$allocator@PAVRHSaveGame@@@std@@@std@@IAEXPAPAVRHSaveGame@@IABQAV3@@Z

// TEMPLATE: GAME 0x004fe450 FOLDED
// ?Unk004fe450@RHScriptFXArray@@QAEXPAPAXIABQAX@Z
void RHScriptFXArray::Unk004fe450(void **destination, unsigned int count, void *const &value)
{
    for (; count > 0; --count, ++destination)
        if (destination)
            *destination = value;
}

__forceinline void AssignFastFindC0(RHUnk004fd7f0 &destination, const RHUnk004fd7f0 &source)
{
    RHFastFindPointerArray *output = (RHFastFindPointerArray *)&destination;
    const RHFastFindPointerArray *input = (const RHFastFindPointerArray *)&source;
    AssignFastFindIntegers(output[0], input[0]);
    AssignFastFindIntegers(output[1], input[1]);
    AssignFastFindIntegers(output[2], input[2]);
    AssignFastFindIntegers(output[3], input[3]);
    AssignFastFindPointers(output[4], input[4]);
    AssignFastFindPointers(output[5], input[5]);
}

__forceinline void AssignFastFindA0(RHFastFindRecordA0 &destination, const RHFastFindRecordA0 &source)
{
    RHFastFindPointerArray *output = (RHFastFindPointerArray *)&destination;
    const RHFastFindPointerArray *input = (const RHFastFindPointerArray *)&source;
    AssignFastFindIntegers(output[0], input[0]);
    AssignFastFindIntegers(output[1], input[1]);
    AssignFastFindIntegers(output[2], input[2]);
    AssignFastFindPointers(output[3], input[3]);
    AssignFastFindPlain(output[4], input[4]);
}

// FUNCTION: GAME 0x004fe480
void RHUnk004fe200::FUN_004fe480(RHUnk004fd7f0 *first, RHUnk004fd7f0 *last,
    const RHUnk004fd7f0 &value)
{
    for (; first != last; ++first)
        AssignFastFindC0(*first, value);
}

// FUNCTION: GAME 0x004fe5e0
RHUnk004fd7f0 *RHUnk004fe200::FUN_004fe5e0(const RHUnk004fd7f0 *first,
    const RHUnk004fd7f0 *last, RHUnk004fd7f0 *destination)
{
    while (first != last)
        AssignFastFindC0(*--destination, *--last);
    return destination;
}

// FUNCTION: GAME 0x004fe750
void RHUnk004fe260::FUN_004fe750(RHFastFindRecordA0 *first, RHFastFindRecordA0 *last,
    const RHFastFindRecordA0 &value)
{
    for (; first != last; ++first)
        AssignFastFindA0(*first, value);
}

// FUNCTION: GAME 0x004fe880
RHFastFindRecordA0 *RHUnk004fe260::FUN_004fe880(const RHFastFindRecordA0 *first,
    const RHFastFindRecordA0 *last, RHFastFindRecordA0 *destination)
{
    while (first != last)
        AssignFastFindA0(*--destination, *--last);
    return destination;
}

// FUNCTION: GAME 0x004fec70
RHFastFindAssignmentC0 &RHFastFindAssignmentC0::FUN_004fec70(const RHFastFindAssignmentC0 &source)
{
    AssignFastFindIntegers(m_arrays[0], source.m_arrays[0]);
    AssignFastFindIntegers(m_arrays[1], source.m_arrays[1]);
    AssignFastFindIntegers(m_arrays[2], source.m_arrays[2]);
    AssignFastFindPointers(m_arrays[3], source.m_arrays[3]);
    AssignFastFindPointers(m_arrays[4], source.m_arrays[4]);
    AssignFastFindPlain(m_arrays[5], source.m_arrays[5]);
    return *this;
}

// FUNCTION: GAME 0x004fedb0
RHFastFindAssignmentA0 &RHFastFindAssignmentA0::FUN_004fedb0(const RHFastFindAssignmentA0 &source)
{
    AssignFastFindIntegers(m_arrays[0], source.m_arrays[0]);
    AssignFastFindIntegers(m_arrays[1], source.m_arrays[1]);
    AssignFastFindPointers(m_arrays[2], source.m_arrays[2]);
    AssignFastFindPointers(m_arrays[3], source.m_arrays[3]);
    if (&source.m_arrays[4] != &m_arrays[4])
    {
        RHFastFindPointerArray &array = m_arrays[4];
        typedef std::vector<void *> Values;
        ((Values *)&array)->erase(array.begin(), array.end());
        ((SBResourceSurfaceArray *)&array)->Assign(*(const SBResourceSurfaceArray *)&source.m_arrays[4], 0);
    }
    return *this;
}

inline void AssignClearedFastFindArray(RHFastFindPointerArray &destination,
    const RHFastFindPointerArray &source)
{
    if (&source != &destination)
    {
        ((RHCampaignArrayOps *)&destination)->FUN_0044ea70();
        ((SBResourceSurfaceArray *)&destination)->Assign((const SBResourceSurfaceArray &)source, 0);
    }
}

template <class T>
inline T *CopyClearedFastFindRecords(T *first, T *last, T *destination)
{
    for (; first != last; ++destination, ++first)
    {
        RHFastFindPointerArray *output = (RHFastFindPointerArray *)destination;
        const RHFastFindPointerArray *input = (const RHFastFindPointerArray *)first;
        AssignClearedFastFindArray(output[0], input[0]);
        AssignClearedFastFindArray(output[1], input[1]);
        AssignClearedFastFindArray(output[2], input[2]);
        output[3].FUN_004ff0a0(input[3]);
        output[4].FUN_004ff0a0(input[4]);
        if (sizeof(T) == 0xc0)
            output[5].FUN_004ff0a0(input[5]);
    }
    return destination;
}

// FUNCTION: GAME 0x004feec0
void RHUnk004fe200::FUN_004feec0()
{
    RHUnk004fd7f0 *destination = CopyClearedFastFindRecords(_Last, _Last, _First);
    RHUnk004fd7f0 *last = _Last;
    for (RHUnk004fd7f0 *destroyed = destination; destroyed != last; ++destroyed)
        destroyed->~RHUnk004fd7f0();
    _Last = destination;
}

// FUNCTION: GAME 0x004fefb0
void RHUnk004fe260::FUN_004fefb0()
{
    RHUnk004fda20 *destination = CopyClearedFastFindRecords(_Last, _Last, _First);
    RHUnk004fda20 *last = _Last;
    for (RHUnk004fda20 *destroyed = destination; destroyed != last; ++destroyed)
        destroyed->~RHUnk004fda20();
    _Last = destination;
}

#include "RHUnk0055b830Values.h"
#include "RHCampaignPointerArray.h"

// FUNCTION: GAME 0x004ff0a0
RHFastFindPointerArray &RHFastFindPointerArray::FUN_004ff0a0(const RHFastFindPointerArray &source)
{
    if (&source != this)
    {
        RHCampaignPointerArray<unsigned long> &values = *(RHCampaignPointerArray<unsigned long> *)this;
        values.erase(values.begin(), values.end());
        if (size() == 0)
        {
            unsigned position = ((RHFastFindGateArray *)this)->FUN_0059fbc0();
            int index = 0;
            int count = ((RHFastFindGateArray *)&source)->FUN_0059fbc0();
            unsigned added = ((RHFastFindGateArray *)&source)->FUN_0059fbc0();
            ((RHUnk0055b830 *)this)->Resize(((RHFastFindGateArray *)this)->FUN_0059fbc0() + added);
            for (; index < count; ++index)
                _First[position + index] = source[index];
            m_changed = true;
            return *this;
        }
        else
        {
            int last = ((RHFastFindGateArray *)this)->FUN_0059fbc0() - 1;
            int shifted = source.size();
            shifted += ((RHFastFindGateArray *)this)->FUN_0059fbc0();
            unsigned total = size() + source.size();
            float zero = 0;
            ((RHUnk004ff7b0 *)this)->FUN_004ff7b0(total, zero);
            m_changed = true;
            for (int destination = shifted - 1; last >= 0; --last, --destination)
                _First[destination] = _First[last];
            int index = 0;
            if (source.First() != 0)
            {
                int count = source.Last() - source.First();
                for (; index < count; ++index)
                    _First[index] = source[index];
            }
        }
        m_changed = true;
    }
    return *this;
}

// Parked: indexed insertion has different size caching and shift-loop register allocation.
// STUB: GAME 0x004ff400
void SBResourceSurfaceArray::Assign(const SBResourceSurfaceArray &other, unsigned position)
{
    if (position == Size())
    {
        typedef std::vector<unsigned long> Values;
        unsigned (Values::*size)() const = &Values::size;
        position = (m_values.*size)();
        int index = 0;
        int count = (other.m_values.*size)();
        unsigned added = (other.m_values.*size)();
        unsigned total = (m_values.*size)() + added;
        {
            float zero = 0;
            ((RHUnk004ff7b0 *)this)->FUN_004ff7b0(total, zero);
        }
        m_changed = true;
        if (count > 0)
        {
            for (; index < count; ++index)
                m_values[position + index] = other.m_values[index];
            m_changed = true;
            return;
        }
    }
    else
    {
        int oldCount = Size();
        int last = oldCount - 1;
        int previous = Size();
        int count = 0;
        if (other.m_values.begin() != 0)
            count = other.m_values.end() - other.m_values.begin();
        unsigned total = Size() + other.Size();
        {
            float zero = 0;
            ((RHUnk004ff7b0 *)this)->FUN_004ff7b0(total, zero);
        }
        m_changed = true;
        for (; last >= (int)position; --last)
            m_values[count - oldCount + previous + last] = m_values[last];
        int index = 0;
        if (other.m_values.begin() != 0)
        {
            int sourceCount = other.m_values.end() - other.m_values.begin();
            for (; index < sourceCount; ++index)
                m_values[position + index] = other.m_values[index];
        }
    }
    m_changed = true;
}

class RHEngine;
extern RHEngine *g_pEngine;

#include "RHElementActor.h"
#include "RHSpriteCore.h"

DECOMP_STATIC_ASSERT(offsetof(RHSprite, m_20) == 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHSprite, m_da) == 0xde)

class RHFastFindScriptSectorList : public RHFastFindUniqueRoot
{
public:
    RHFastFindScriptSectorList(const char &allocator)
        : RHFastFindUniqueRoot(allocator), m_dirty(true) {}
    ~RHFastFindScriptSectorList()
    {
        typedef std::list<RHSector *> Nodes;
        typedef Nodes::iterator Iterator;
        Iterator (Iterator::*advance)(int) = &Iterator::operator++;
        Iterator (Nodes::*erase)(Iterator) = &Nodes::erase;
        Nodes &nodes = Sectors();
        Iterator current = nodes.begin();
        Iterator last = nodes.end();
        while (current != last)
            (nodes.*erase)((current.*advance)(0));
    }

    SBListUnique<RHSector *> &Sectors()
    {
        return reinterpret_cast<SBListUnique<RHSector *> &>(*this);
    }

    std::list<RHSector *>::iterator m_current;
    bool m_dirty;
    int m_index;
    bool m_searching;
    int m_found;
    RHSector *m_value;
};

DECOMP_SIZE_ASSERT(RHFastFindScriptSectorList, 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindScriptSectorList, m_current) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindScriptSectorList, m_dirty) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindScriptSectorList, m_index) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindScriptSectorList, m_searching) == 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindScriptSectorList, m_found) == 0x1c)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindScriptSectorList, m_value) == 0x20)

// Parked: list teardown scheduling and unwind leaf bindings differ.
// STUB: GAME 0x004fc660
void RHFastFindGrid::FUN_004fc660()
{
    std::allocator<RHSector *> allocator;
    RHFastFindScriptSectorList sectorList((const char &)allocator);
    SBListUnique<RHSector *> &sectors = sectorList.Sectors();
    SBGeoPoint2D point;
    unsigned short actorCount = g_pEngine->m_actors.size();
    for (unsigned short actorIndex = 0; actorIndex < actorCount; ++actorIndex)
    {
        RHElementActor *actor = g_pEngine->m_actors[actorIndex];
        point = actor->m_50->m_20;
        if (m_box.FUN_00608400(point))
        {
            unsigned short layer = actor->m_50->Layer();
            FUN_004e89d0(sectors,
                (m_height * layer + (short)((short)point.m_y >> 6)) * m_width
                    + (short)((short)point.m_x >> 6),
                8);
            unsigned short sectorCount = (unsigned short)sectors.size();
            for (unsigned short sectorIndex = 0; sectorIndex < sectorCount; ++sectorIndex)
            {
                RHSectorScript *sector = static_cast<RHSectorScript *>(sectors.At(sectorIndex));
                if (sector->FUN_0057ff00(actor))
                    sector->m_cc.InsertLast(actor);
            }
        }
    }
}

void EmitFastFindRecordAssignments(RHUnk004fd7f0 *large, RHFastFindRecordA0 *small,
    RHFastFindAssignmentC0 *largeAssignment, RHFastFindAssignmentA0 *smallAssignment)
{
    RHUnk004fe200::FUN_004fe480(large, large, *large);
    RHUnk004fe200::FUN_004fe5e0(large, large, large);
    RHUnk004fe260::FUN_004fe750(small, small, *small);
    RHUnk004fe260::FUN_004fe880(small, small, small);
    largeAssignment->FUN_004fec70(*largeAssignment);
    smallAssignment->FUN_004fedb0(*smallAssignment);
}

// FUNCTION: GAME 0x004ff7b0
void RHUnk004ff7b0::FUN_004ff7b0(unsigned int count, const float &value)
{
    std::vector<unsigned long> &values = *(std::vector<unsigned long> *)this;
    if (values.size() < count)
        values.insert(values.end(), count - values.size(), *(const unsigned long *)&value);
    else if (count < values.size())
        values.erase(values.begin() + count, values.end());
}

// FUNCTION: GAME 0x0051aa00
RHUnk0051aa00::RHUnk0051aa00()
{
    *(int *)((char *)this + 4) = 1;
    *((char *)this + 8) = 1;
    m_8c[0] = 0;
    m_8c[1] = 0;
    m_8c[2] = 0;
    m_8c[3] = 0;
    m_patch = 0;
    *(int *)((char *)this + 0xac) = 0;
    m_b4[0] = 0;
    *(short *)((char *)this + 0xb6) = 0;
    *(short *)((char *)this + 0xb8) = 0;
}

// FUNCTION: GAME 0x0051e1e0
RHUnk0051e1e0::RHUnk0051e1e0()
{
    *(unsigned long *)this = 0x006790c0;
    *(int *)((char *)this + 0x14) = 0x400;
    *((char *)this + 0x39) = 0;
}

// FUNCTION: GAME 0x0051e200
void *RHUnk0051e1e0::FUN_0051e200(unsigned flags)
{
    this->RHUnk0051e1e0::~RHUnk0051e1e0();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: GAME 0x0051e220
RHUnk0051e1e0::~RHUnk0051e1e0()
{
    *(unsigned long *)this = 0x006790c0;
}

DECOMP_SIZE_ASSERT(RHUnk0051e1e0, 0x3c)
DECOMP_SIZE_ASSERT(RHUnk0051e5e0, 0xa0)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0051e1e0, m_other) == 0x20)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0051e1e0, m_sector) == 0x28)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0051e1e0, m_30) == 0x30)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0051e1e0, m_34) == 0x34)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0051e1e0, m_mode) == 0x39)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0051e1e0, m_38) == 0x38)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0051e5e0, m_lines) == 0x58)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0051e5e0, m_98) == 0x98)

// TEMPLATE: GAME 0x0046eb80 FOLDED
// ?begin@?$list@PAVRHUnk0051e5e0@@V?$allocator@PAVRHUnk0051e5e0@@@std@@@std@@QAE?AViterator@12@XZ

// TEMPLATE: GAME 0x005c9010 FOLDED
// ?_Advance@std@@YAXAAViterator@?$list@PAVRHUnk0051e5e0@@V?$allocator@PAVRHUnk0051e5e0@@@std@@@1@HUbidirectional_iterator_tag@1@@Z

// TEMPLATE: GAME 0x004fe420 FOLDED
// ?_Ucopy@?$vector@PAVRHUnk0051e1e0@@V?$allocator@PAVRHUnk0051e1e0@@@std@@@std@@IAEPAPAVRHUnk0051e1e0@@PBQAV3@0PAPAV3@@Z

// TEMPLATE: GAME 0x004fe450 FOLDED
// ?_Ufill@?$vector@PAVRHUnk0051e1e0@@V?$allocator@PAVRHUnk0051e1e0@@@std@@@std@@IAEXPAPAVRHUnk0051e1e0@@IABQAV3@@Z

// TEMPLATE: GAME 0x005008e0 FOLDED
// ?_Destroy@?$vector@PAVRHUnk0051e1e0@@V?$allocator@PAVRHUnk0051e1e0@@@std@@@std@@IAEXPAPAVRHUnk0051e1e0@@0@Z

// LIBRARY: GAME 0x0059fbc0 FOLDED
// ?size@?$vector@PAVRHUnk0051e1e0@@V?$allocator@PAVRHUnk0051e1e0@@@std@@@std@@QBEIXZ

template<> __forceinline unsigned SBArray<RHUnk0051e1e0 *>::CapacityForInsert(unsigned count) const
{
    typedef std::vector<RHUnk0051e1e0 *> Lines;
    unsigned (Lines::*length)() const = &Lines::size;
    unsigned growth = count < (this->*length)() ? (this->*length)() : count;
    return (this->*length)() + growth;
}

// FUNCTION: GAME 0x0051e230
int RHUnk0051e1e0::Unk0051e230(SBFile &file, const SBList<RHUnk0051e5e0 *> &sectors)
{
    int start = ((ToolboxPositionFile *)&file)->FUN_005f5440();
    short x;
    short y;
    short height;
    file.Access(&x, 2);
    file.Access(&y, 2);
    First() = SBGeoPoint2D((float)x, (float)y);
    file.Access(&height, 2);
    m_30 = (float)height;
    file.Access(&x, 2);
    file.Access(&y, 2);
    Second() = SBGeoPoint2D((float)x, (float)y);
    file.Access(&height, 2);
    m_34 = (float)height;
    unsigned short index;
    file.Access(&index, 2);
    typedef SBList<RHUnk0051e5e0 *> SectorList;
    SectorList &sectorList = const_cast<SectorList &>(sectors);
    sectorList.Seek(index, SectorList::ExternalBeginOnRewind);
    RHUnk0051e5e0 *sector = *sectorList.m_current;
    m_sector = sector;
    SBArray<RHUnk0051e1e0 *> &lines = sector->m_lines;
    lines.InsertCount(lines.end(), 1, this);
    lines.m_changed = true;
    return ((ToolboxPositionFile *)&file)->FUN_005f5440() - start;
}

void EmitRHUnk0051e1e0(void *storage)
{
    ((RHUnk0051e1e0 *)storage)->RHUnk0051e1e0::~RHUnk0051e1e0();
}

DECOMP_SIZE_ASSERT(RHUnk0051f0f0, 0x20)

// FUNCTION: GAME 0x0051f0f0
RHUnk0051f0f0::RHUnk0051f0f0()
    : SBGeoSegment2D(SBGeoPoint2D(0.0f, 0.0f), SBGeoPoint2D(0.0f, 0.0f))
{
    *(unsigned *)this = 0x6790e0;
    m_14 = 0;
    m_18 = true;
    m_1c = 0;
}

// FUNCTION: GAME 0x0051f190
void *RHUnk0051f0f0::FUN_0051f190(unsigned flags)
{
    this->RHUnk0051f0f0::~RHUnk0051f0f0();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: GAME 0x0051f1b0
RHUnk0051f0f0::~RHUnk0051f0f0()
{
    *(unsigned *)this = 0x6790e0;
}

#include "SBGeoVector2D.h"
#include "SBGeoIntersection2D.h"
#include "SBDrawManagerCore.h"

// FUNCTION: GAME 0x0051f1d0
void RHUnk0051f0f0::Display(SBDrawManager *draw, SBGeoBoundingBox2D box, float scale, unsigned short color)
{
    SBGeoVector2D offset;
    SBGeoPoint2D first;
    SBGeoPoint2D second;
    SBGeoSegment2D segment(SBGeoPoint2D(0, 0), SBGeoPoint2D(0, 0));
    RHUnk0060fbf0 clipped;
    offset = box.Min();
    clipped.FUN_0060fca0(box.FUN_006093f0(((SBGeoSegment2D *)this)->Line()));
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
        draw->FUN_005ecbd0(0, first, second, color);
    }
}

void EmitRHLineDisplay(RHUnk0051f0f0 *line, SBDrawManager *draw, const SBGeoBoundingBox2D &box)
{
    line->RHUnk0051f0f0::Display(draw, box, 1.0f, 0);
}

// FUNCTION: GAME 0x0051f4d0
RHFastFindLine::RHFastFindLine()
{
    *(unsigned *)this = 0x6790e8;
    m_24 = 0;
    m_28 = 0;
    m_20 = 0;
    *(unsigned *)((char *)this + 0x14) = 0xc;
}

// FUNCTION: GAME 0x0051f500
void *RHFastFindLine::FUN_0051f500(unsigned flags)
{
    this->RHFastFindLine::~RHFastFindLine();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: GAME 0x0051f520
RHFastFindLine::~RHFastFindLine()
{
    *(unsigned *)this = 0x6790e8;
}

DECOMP_SIZE_ASSERT(RHFastFindLine, 0x2c)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindLine, m_20) == 0x20)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindLine, m_22) == 0x22)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindLine, m_24) == 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindLine, m_28) == 0x28)

// FUNCTION: GAME 0x0051f530
void RHFastFindLine::Display(SBDrawManager *draw, SBGeoBoundingBox2D box, float scale, unsigned short color)
{
    SBGeoVector2D offset;
    SBGeoPoint2D first;
    SBGeoPoint2D second;
    SBGeoSegment2D segment(SBGeoPoint2D(0, 0), SBGeoPoint2D(0, 0));
    RHUnk0060fbf0 clipped;
    if (m_20 == 0)
    {
        offset = box.Min();
        clipped.FUN_0060fca0(box.FUN_006093f0(((SBGeoSegment2D *)this)->Line()));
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
            draw->FUN_005ecbd0(0, first, second, color);
        }
    }
    else
    {
        --m_20;
        first = First();
        second = Second();
        first.m_y += 1.0f;
        second.m_y += 1.0f;
        segment.First() = first;
        segment.Second() = second;
        offset = box.Min();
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
            draw->FUN_005ecbd0(0, first, second, m_22);
        }
        first = First();
        second = Second();
        first.m_y -= 1.0f;
        second.m_y -= 1.0f;
        segment.First() = first;
        segment.Second() = second;
        offset = box.Min();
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
            draw->FUN_005ecbd0(0, first, second, m_22);
        }
    }
}

void EmitRHFastFindLineDisplay(RHFastFindLine *line, SBDrawManager *draw, const SBGeoBoundingBox2D &box)
{
    line->RHFastFindLine::Display(draw, box, 1.0f, 0);
}

void EmitRHFastFindLine(void *storage)
{
    ((RHFastFindLine *)storage)->RHFastFindLine::~RHFastFindLine();
}

// FUNCTION: GAME 0x0051e5e0
RHUnk0051e5e0::RHUnk0051e5e0()
{
    m_30 = 0x8040;
}

// FUNCTION: GAME 0x0051e700
int RHUnk0051e5e0::Unk0051e700(SBFile &file)
{
    int start = ((ToolboxPositionFile *)&file)->FUN_005f5440();
    ((RHSector *)this)->RHSector::Unk0057cd60(file, false);
    unsigned short sector;
    file.Access(&sector, 2);
    *(void **)((char *)this + 0x98) = RHFastFindLookup(sector);
    file.Access(&m_36, 2);
    file.Access((char *)this + 0x9c, 1);
    return ((ToolboxPositionFile *)&file)->FUN_005f5440() - start;
}

// FUNCTION: GAME 0x0051e790
RHUnk0051e1e0 *RHUnk0051e5e0::FUN_0051e790(RHElementActor *actor,
    const SBGeoPoint2D &first, const SBGeoPoint2D &second, bool mode)
{
    return FUN_0051e8e0(actor, first, second, mode);
}

// Parked: actor and virtual-argument live ranges select different registers and cleanup tails.
// STUB: GAME 0x0051e7b0
bool RHUnk0051e5e0::FUN_0051e7b0(unsigned int index, RHElementActor *actor, bool mode)
{
    RHUnk0051e1e0 *line = (RHUnk0051e1e0 *)m_lines[index];
    if (line->Owner() == *(void **)((char *)*(void **)((char *)actor + 0x50) + 0xe0))
    {
        RHUnk0051b6e0 *gate = (RHUnk0051b6e0 *)line->m_gate;
        if (gate->FUN_0051abe0(line == gate->m_8c, actor, mode, true, false))
            return true;
    }
    return false;
}

// FUNCTION: GAME 0x0051e800
void RHUnk0051e5e0::Unk0051e800()
{
    unsigned int count = m_lines.size();
    float zero = 0;
    {
        RHUnk004ff7b0 &distances = *(RHUnk004ff7b0 *)((char *)this + 0x78);
        distances.FUN_004ff7b0(count, zero);
        *((char *)&distances + 0x14) = 1;
    }
    for (unsigned int i = 0; i < count; ++i)
    {
        RHUnk0051e1e0 *line = (RHUnk0051e1e0 *)m_lines[i];
        float height = *(float *)((char *)line->m_other + 0x30);
        float *destination = m_distances.begin();
        float distance = height - *(float *)((char *)line + 0x30);
        destination[i] = distance;
        if (distance < (-40.0f) && (*((char *)this + 0x9c) || *((char *)line->m_other->m_sector + 0x9c)))
            *((char *)line + 0x39) = 1;
    }
}

// FUNCTION: GAME 0x0051e890
float RHUnk0051e5e0::FUN_0051e890(RHUnk0051e1e0 *line)
{
    unsigned int count = m_lines.size();
    for (unsigned int index = 0; index < count; ++index)
        if (m_lines[index] == line)
            return m_distances[index];
    return 0.0f;
}

// FUNCTION: GAME 0x0051e8e0
RHUnk0051e1e0 *RHUnk0051e5e0::FUN_0051e8e0(RHElementActor *actor,
    const SBGeoPoint2D &first, const SBGeoPoint2D &second, bool mode)
{
    RHUnk0051e1e0 *winner = 0;
    SBGeoPoint2D midpoint;
    float best = FLT_MAX;
    unsigned count = m_lines.size();
    for (unsigned index = 0; index < count; ++index)
    {
        if (FUN_0051e7b0(index, actor, mode))
        {
            RHUnk0051e1e0 *line = (RHUnk0051e1e0 *)m_lines[index];
            RHUnk0051e1e0 *other = line->m_other;
            midpoint.m_x = (other->Second().m_x + other->First().m_x) * 0.5f;
            midpoint.m_y = (other->Second().m_y + other->First().m_y) * 0.5f;
            float distance = midpoint.Unk005fc110(second).Unk005fc6d0(1.0f);
            midpoint.m_x = (line->Second().m_x + line->First().m_x) * 0.5f;
            midpoint.m_y = (line->Second().m_y + line->First().m_y) * 0.5f;
            distance += midpoint.Unk005fc110(first).Unk005fc6d0(1.0f);
            if (distance < best)
            {
                winner = line;
                best = distance;
            }
        }
    }
    return winner;
}

// FUNCTION: GAME 0x0051faf0
int RHFastFindLine::FUN_0051faf0(SBFile &file, RHFastFindPointerArray &sectors)
{
    int start = ((ToolboxPositionFile *)&file)->FUN_005f5440();
    short x;
    short y;
    file.Access(&x, 2);
    file.Access(&y, 2);
    First().m_x = x;
    First().m_y = y;
    file.Access(&x, 2);
    file.Access(&y, 2);
    Second().m_x = x;
    Second().m_y = y;
    unsigned short index;
    file.Access(&index, 2);
    if (index == 0xffff)
        m_24 = 0;
    else
        m_24 = sectors[index];
    file.Access(&index, 2);
    if (index == 0xffff)
        m_28 = 0;
    else
        m_28 = sectors[index];
    return ((ToolboxPositionFile *)&file)->FUN_005f5440() - start;
}

// FUNCTION: GAME 0x00520ae0
RHUnk00520ae0::RHUnk00520ae0() : RHUnk005209d0(6)
{
    m_35 = true;
    m_36 = true;
    m_37 = true;
    m_38 = true;
    m_id = g_unk0x006c0bcc;
    ++g_unk0x006c0bcc;
}

// FUNCTION: GAME 0x00520b60
RHUnk00520ae0::RHUnk00520ae0(const SBGeoPoint2D &point, float first, float second) : RHUnk005209d0(point, 6)
{
    SetForce(first, second);
}

// SYNTHETIC: GAME 0x004fdc50
// RHUnk00520ae0::`scalar deleting destructor'
// SYNTHETIC: GAME 0x004fdc70
// ??_GRHUnk005209d0@@UAEPAXI@Z

// FUNCTION: GAME 0x00520bf0
RHUnk00520ae0::~RHUnk00520ae0()
{
}

// FUNCTION: GAME 0x00520c80
void RHUnk00520ae0::FUN_00520c80(const SBGeoPoint2D &first, const SBGeoPoint2D &second)
{
    m_0c &= ~4;
    m_14.FUN_005fc430(first);
    m_1c.FUN_005fc430(second);
    m_34 = ((const RHUnk005fc3b0 &)first).FUN_005fc680((const RHUnk005fc3b0 &)second, 1.0f) < 0.0f;
}

// FUNCTION: GAME 0x00520ce0
bool RHUnk00520ae0::FUN_00520ce0(const SBGeoPoint2D &point, float &distance)
{
    SBGeoVector2D offset = point.Unk005fc110(*this);
    distance = ((RHUnk005fc3b0 &)offset).Unk005fc6a0(1.0f);
    if (!(distance <= m_24))
        return false;
    if (!HasFlag(2))
    {
        if (!m_34)
        {
            if (!(m_14.FUN_005fc680((const RHUnk005fc3b0 &)offset, 1.0f) >= 0.0f
                && m_1c.FUN_005fc680((const RHUnk005fc3b0 &)offset, 1.0f) < 0.0f))
                return false;
        }
        else if (!(m_14.FUN_005fc680((const RHUnk005fc3b0 &)offset, 1.0f) >= 0.0f
            || m_1c.FUN_005fc680((const RHUnk005fc3b0 &)offset, 1.0f) < 0.0f))
            return false;
    }
    return true;
}

// FUNCTION: GAME 0x005224d0
void RHUnk00522470::Unk005224d0(SBFile &file)
{
    FUN_00520a90(file);
    unsigned short sector;
    file.Access(&sector, 2);
    file.Access(&m_layer, 2);
    void *value;
    if (sector == 0xffff)
        value = g_unk0x6c0a9c->m_4184;
    else
        value = g_unk0x6c0a9c->m_sectors[sector];
    *((char *)this + 0x14) = 0;
    *(void **)((char *)this + 0x24) = value;
}

// LIBRARY: GAME 0x0059fbc0 FOLDED
// ?size@?$vector@HV?$allocator@H@std@@@std@@QBEIXZ

// LIBRARY: GAME 0x0059fbc0 FOLDED
// ?size@?$vector@KV?$allocator@K@std@@@std@@QBEIXZ

// FUNCTION: GAME 0x005df860
void RHUnk005df860::Unk005df860(const RHUnk00613e90 &first, const RHUnk00613e90 &second, const RHUnk00613e90 &third)
{
    m_00 = first;
    m_0c = second;
    m_18 = third;
}

// FUNCTION: GAME 0x005dfa00
void RHUnk005df860::Unk005dfa00()
{
    FUN_005df8b0();
    FUN_005df900();
    FUN_005df9a0();
    FUN_005df9c0();
}

void RHFastFindGrid::Emit(SBFile &file, void *&value)
{
    FUN_004fc660();
    ((RHActorGridCalls *)this)->FUN_004f9a80(value, (RHElementActor *)value, *(SBGeoPoint2D *)value, value, 0, *(SBGeoPoint2D *)value, value, 0, 0);
    FUN_004fa080(*(RHFastFindUniqueList *)value, (RHElementActor *)value, *(SBGeoPoint2D *)value, value, 0, (RHFastFindPathGate *)value, 0);
    FUN_004ec240(*(RHFastFindUniqueList *)value, 0, *(SBGeoBoundingBox2D *)value, 0);
    FUN_004ec450(*(RHFastFindUniqueList *)value, 0, 0);
    FUN_004ec560(*(RHFastFindUniqueList *)value, 0, *(SBGeoBoundingBox2D *)value, 0);
    FUN_004ec700(*(RHFastFindUniqueList *)value, 0, *(SBGeoSegment2D *)value, 0);
    ((RHScriptBatchCalls *)this)->Unk004ec910(value, 0, 0, 0);
    FUN_004ecb50(*(RHFastFindUniqueList *)value, 0, *(SBGeoBoundingBox2D *)value, 0);
    FUN_004ecc60(*(RHFastFindUniqueList *)value, *(RHFastFindUniqueList *)value, *(RHFastFindUniqueList *)value, 0, *(SBGeoBoundingBox2D *)value);
    FUN_004ed070(*(RHFastFindUniqueList *)value, 0, *(SBGeoBoundingBox2D *)value, 0);
    FUN_004ed370(*(RHFastFindUniqueList *)value, 0, *(SBGeoSegment2D *)value, 0);
    FUN_004ed9b0(file);
    FUN_004eda80(static_cast<RHMask *>(value), 0, false);
    FUN_004edcf0(*(RHFastFindUniqueList *)value, 0, 0);
    FUN_004ede00(*(RHFastFindUniqueList *)value, 0, *(SBGeoBoundingBox2D *)value, value);
    FUN_004ee120(*(RHFastFindUniqueList *)value, 0, *(SBGeoBoundingBox2D *)value, value, 0);
    FUN_004ee470(*(RHFastFindUniqueList *)value, 0, *(SBGeoBoundingBox2D *)value);
    FUN_004efd10(static_cast<RHPatch *>(value), 0, false);
    FUN_004efe40(*(RHUnk00613e90 *)value, *(RHUnk00613e90 *)value, *(float *)value, *(float *)value);
    InitializeLiftsFromProtoStream(file);
    InitializeBuildingsFromProtoStream(file);
    InitializeSightObstaclesFromProtoStream(file);
    Serialize(file);
    DeleteStaticRepulsivePoint(0);
    InitializeTacticalInfosFromMissionStream(file);
    InitializeJumpStuffFromProtoStream(file);
    InitializeScriptStuffFromMissionStream(file);
    SerializeLinePointer(file, value);
    RHUnk005df860 plane;
    RHUnk00613e90 point(0, 0, 0);
    plane.Unk005df860(point, point, point);
    plane.Unk005dfa00();
    ((RHUnk0051e5e0 *)value)->FUN_0051e890((RHUnk0051e1e0 *)value);
    ((RHUnk0051e5e0 *)value)->FUN_0051e7b0(0, (RHElementActor *)value, false);
    ((RHUnk0051e5e0 *)value)->FUN_0051e790((RHElementActor *)value,
        *(SBGeoPoint2D *)value, *(SBGeoPoint2D *)value, false);
    m_repulsivePoints.begin()->operator=(*m_repulsivePoints.begin());
    RHUnk00520ae0 repulsive;
}
