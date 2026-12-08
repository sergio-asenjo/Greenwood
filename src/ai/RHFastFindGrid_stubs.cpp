#include "SBNullstr.h"
#include "RHFastFindGrid.h"
#include "RHArtificialIntelligenceCore.h"
#include "RHSectorObstacle.h"
#include "RHMobileUnk00607da0.h"
#include <stddef.h>

typedef std::vector<void *> RHFastFindPointerVector;

template<class T>
SBArrayVector<T>::SBArrayVector(const std::allocator<T> &allocator)
    : std::vector<T>(allocator)
{
}

// TEMPLATE: GAME 0x0059fba0 FOLDED
// ??0?$SBArrayVector@PAX@@QAE@ABV?$allocator@PAX@std@@@Z
template class SBArrayVector<void *>;

// TEMPLATE: GAME 0x0059fba0 FOLDED
// ??0?$SBArrayVector@PAVRHSector@@@@QAE@ABV?$allocator@PAVRHSector@@@std@@@Z
template class SBArrayVector<RHSector *>;

// TEMPLATE: GAME 0x0059fba0 FOLDED
// ??0?$SBArrayVector@PAVRHPatch@@@@QAE@ABV?$allocator@PAVRHPatch@@@std@@@Z
template class SBArrayVector<RHPatch *>;

// TEMPLATE: GAME 0x0059fba0 FOLDED
// ??0?$SBArrayVector@VRHUnk00520ae0@@@@QAE@ABV?$allocator@VRHUnk00520ae0@@@std@@@Z
template class SBArrayVector<RHUnk00520ae0>;

// TEMPLATE: GAME 0x0059fba0 FOLDED
// ??0?$SBArrayVector@G@@QAE@ABV?$allocator@G@std@@@Z
template class SBArrayVector<unsigned short>;

template class SBArrayVector<SBGeoVector2D>;

RHFastFindOpenGateNodes::RHFastFindOpenGateNodes(const std::allocator<void *> &source)
    : std::list<void *>(source)
{
}

// TEMPLATE: GAME 0x004e5270 FOLDED
// ??0RHJumpSectorListRoot@@QAE@ABV?$allocator@PAVRHUnk0051e5e0@@@std@@@Z
RHJumpSectorListRoot::RHJumpSectorListRoot(const std::allocator<RHUnk0051e5e0 *> &allocator)
    : RHJumpSectorNodes(allocator) {}

// SYNTHETIC: GAME 0x0051e630
// ??_GRHUnk0051e5e0@@UAEPAXI@Z

// FUNCTION: GAME 0x0051e650
RHUnk0051e5e0::~RHUnk0051e5e0()
{
}



// FUNCTION: GAME 0x0051f450
float RHFastFindLine::FUN_0051f450() { return First().m_x > Second().m_x ? First().m_x : Second().m_x; }
// FUNCTION: GAME 0x0051f470
float RHFastFindLine::FUN_0051f470() { return First().m_x > Second().m_x ? Second().m_x : First().m_x; }
// FUNCTION: GAME 0x0051f490
float RHFastFindLine::FUN_0051f490() { return First().m_y > Second().m_y ? Second().m_y : First().m_y; }
// FUNCTION: GAME 0x0051f4b0
float RHFastFindLine::FUN_0051f4b0() { return First().m_y > Second().m_y ? First().m_y : Second().m_y; }

DECOMP_SIZE_ASSERT(RHUnk0051a5e0, 0x88)
DECOMP_SIZE_ASSERT(RHUnk0051aa00, 0xbc)
DECOMP_SIZE_ASSERT(RHUnk0051b6e0, 0x90)
DECOMP_SIZE_ASSERT(RHUnk005209d0, 0x14)
DECOMP_SIZE_ASSERT(RHUnk00520ae0, 0x40)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00520ae0, m_14) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00520ae0, m_id) == 0x3c)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindGrid, m_repulsivePoints) == 0x41b4)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindGrid, m_repulsiveLayers) == 0x41c4)

// FUNCTION: GAME 0x0060ad50
bool SBGeoSegment2D::FUN_0060ad50(const SBGeoBoundingBox2D &box) const
{
    return box.FUN_00608650(*this);
}


void RHFastFindSector::UnkSlot0() {}
void RHFastFindSector::UnkSlot4() {}
void RHFastFindSector::UnkSlot8() {}
void RHFastFindSector::UnkSlotc() {}
void RHFastFindSector::UnkSlot10(SBFile &, RHFastFindGrid *) {}

// FUNCTION: GAME 0x00520a90
void RHUnk00522470::FUN_00520a90(SBFile &file)
{
    short x;
    short y;
    file.Access(&x, 2);
    file.Access(&y, 2);
    this->x = x;
    this->y = y;
}
RHUnk0051b6e0::~RHUnk0051b6e0() {}
// GLOBAL: GAME 0x006c1064
unsigned long g_unk0x006c1064;

DECOMP_SIZE_ASSERT(RHFastFindSightList, 0x30)

// TEMPLATE: GAME 0x0046eb80 FOLDED
// ?begin@?$list@URHFastFindSightVertex@@V?$allocator@URHFastFindSightVertex@@@std@@@std@@QAE?AViterator@12@XZ

// TEMPLATE: GAME 0x0044e8b0 FOLDED
// ?erase@?$list@URHFastFindSightVertex@@V?$allocator@URHFastFindSightVertex@@@std@@@std@@QAE?AViterator@12@V312@0@Z

// TEMPLATE: GAME 0x005c9010 FOLDED
// ?_Advance@std@@YAXAAViterator@?$list@URHFastFindSightVertex@@V?$allocator@URHFastFindSightVertex@@@std@@@1@HUbidirectional_iterator_tag@1@@Z
DECOMP_SIZE_ASSERT(SBList<RHUnk0057ee40 *>, 0x24)
DECOMP_SIZE_ASSERT(RHFastFindSightVertex, 0x10)
DECOMP_SIZE_ASSERT(RHUnk0057d3a0, 0x5c)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0057d3a0, m_58) == 0x58)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindSightList, m_current) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindSightList, m_dirty) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindSightList, m_index) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindSightVertex, upper) == 0x08)
DECOMP_SIZE_ASSERT(RHUnk005a3450, 0x1a8)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005a3450, m_box) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005a3450, m_bounds) == 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005a3450, m_otherBounds) == 0x38)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005a3450, m_vertices) == 0x4c)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005a3450, m_polygon) == 0x7c)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005a3450, m_firstPlane) == 0xa8)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005a3450, m_secondPlane) == 0x100)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005a3450, m_materials) == 0x170)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005a3450, m_motionArea) == 0x194)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005a3450, m_active) == 0x1a6)

// FUNCTION: GAME 0x005a3450
RHUnk005a3450::RHUnk005a3450()
{
    m_158[0] = true;
    m_active = false;
    m_enabled = true;
    m_flags = 3;
    m_id = g_unk0x006c1064++;
    m_164 = 1.0f;
    m_160 = 1.0f;
}

// FUNCTION: GAME 0x005a3560
RHUnk005a3450::RHUnk005a3450(int type)
{
    m_158[0] = true;
    m_active = false;
    m_enabled = true;
    m_flags = type;
    m_id = g_unk0x006c1064++;
    m_164 = 1.0f;
    m_160 = 1.0f;
}

// STUB: GAME 0x005a3670
RHUnk005a3450::~RHUnk005a3450() {}
// FUNCTION: GAME 0x005223f0
void RHUnk005223f0::FUN_005223f0(SBFile &file)
{
    short x;
    short y;
    file.Access(&x, 2);
    file.Access(&y, 2);
    *(float *)this = (float)x;
    *(float *)((char *)this + 4) = (float)y;
    ((RHUnkPathGeometry *)g_unk0x6c0a9c)->Unk004fbec0(file, *(void **)((char *)this + 8));
    file.Access((char *)this + 0xc, 2);
    file.Access((char *)this + 0x10, 2);
}
// FUNCTION: GAME 0x00418390
void FUN_00418390(RHUnk005223f0 *hole)
{
    for (short index = g_unk0x006c06f0.size() - 1; index >= 0; --index)
    {
        if (g_unk0x006c06f0[index]->FUN_00522070((const RHSeekPointDirectionView *)hole))
            return;
    }
    RHSeekPoint *point = new RHSeekPoint((const RHSeekPointDirectionView *)hole);
    point->m_3a = (unsigned short)g_unk0x006c06f0.size();
    g_unk0x006c06f0.InsertLast(point);
}
// FUNCTION: GAME 0x005209b0
RHUnk005209d0::RHUnk005209d0()
{
    m_0c = 0;
    m_10 = 1;
}

// FUNCTION: GAME 0x005209d0
RHUnk005209d0::RHUnk005209d0(int type)
{
    m_0c = type;
    m_10 = 1;
}

// FUNCTION: GAME 0x00520a00
RHUnk005209d0::RHUnk005209d0(SBGeoPoint2D point, int type) : SBGeoPoint2D(point)
{
    m_0c = type;
    m_10 = 1;
}

// FUNCTION: GAME 0x00520a70
RHUnk005209d0::~RHUnk005209d0()
{
}
// FUNCTION: GAME 0x0051a5e0
RHUnk0051a5e0::RHUnk0051a5e0()
{
    m_kind = 0;
}
RHUnk0051aa00::~RHUnk0051aa00() {}

// FUNCTION: GAME 0x0051a680
bool RHUnk0051a5e0::FUN_0051abe0(bool, RHElementActor *, bool, bool, bool) { return false; }
// TEMPLATE: GAME 0x0057cd50 FOLDED
// ?Serialize@RHUnk0051a5e0@@UAE_NAAVSBFile@@@Z
bool RHUnk0051a5e0::Serialize(SBFile &) { return true; }

#include "RHElementActorPC.h"

// FUNCTION: GAME 0x0051b870
bool RHUnk0051b6e0::FUN_0051abe0(bool first, RHElementActor *actor, bool second, bool third, bool)
{
    if ((*(unsigned *)((char *)actor + 0x4) & 0xf) != 0xc ||
        !static_cast<RHElementActorPC *>(actor)->HasContextualAction(0x16))
        return false;
    if (first)
    {
        if (*(char *)(*(char **)((char *)this + 0x88) + 0x39))
            goto check;
    }
    else if (*(char *)(*(char **)((char *)this + 0x8c) + 0x39))
        goto check;
    return true;
check:
    if (second)
        return *(int *)(*(char **)((char *)actor + 0x50) + 0x8c) == 0x10;
    return third;
}
