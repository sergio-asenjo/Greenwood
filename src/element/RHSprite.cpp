#include "SBNullstr.h"
#include "RHSprite.h"
#include <stdlib.h>
#include <stddef.h>
#include "RHSpriteRow.h"
#include "SBDrawViewport.h"
#include "SBDrawManagerCore.h"
#include "RHMask.h"
#include "RHFastFindUniqueList.h"
#include "RHFrameHolder.h"
#include "RHMobileUnk00607da0.h"
#include "RHFastFindGridCore.h"
#include "RHUnk005a3450.h"
#include "RHSectorCore.h"
#include "RHUnk004a96a0.h"
#include "RHspriteRenderingInfoCore.h"
#include "RHPlayerProfileAccess.h"
#include "RHPlayerProfileManagerStorage.h"

DECOMP_SIZE_ASSERT(RHSpriteListNode, 0x0c)
DECOMP_SIZE_ASSERT(RHSpriteListIterator, 0x04)
DECOMP_SIZE_ASSERT(RHSpriteList, 0x18)
DECOMP_SIZE_ASSERT(RHSprite, 0x22c)
DECOMP_SIZE_ASSERT(RHSpriteText, 0x10)
DECOMP_SIZE_ASSERT(std::string, 0x10)
DECOMP_SIZE_ASSERT(RHUnkSpriteRow, 0x64)
DECOMP_STATIC_ASSERT(offsetof(RHUnkSpriteRow, m_resources) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHUnkSpriteRow, m_frames) == 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHUnkSpriteRow, m_rates) == 0x34)
DECOMP_STATIC_ASSERT(offsetof(RHUnkSpriteRow, m_positions) == 0x44)
DECOMP_STATIC_ASSERT(offsetof(RHUnkSpriteRow, m_flags) == 0x54)
DECOMP_SIZE_ASSERT(std::vector<int>, 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHSprite, m_144) == 0x144)
DECOMP_STATIC_ASSERT(offsetof(RHSprite, m_154) == 0x154)
DECOMP_STATIC_ASSERT(offsetof(RHSprite, m_164) == 0x164)
DECOMP_STATIC_ASSERT(offsetof(RHPositionInterface, m_c) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHPositionInterface, m_28) == 0x28)
DECOMP_STATIC_ASSERT(offsetof(RHSprite, m_184) == 0x184)
DECOMP_STATIC_ASSERT(offsetof(RHSprite, m_186) == 0x186)
DECOMP_STATIC_ASSERT(offsetof(RHSprite, m_174) == 0x174)
DECOMP_STATIC_ASSERT(offsetof(RHSprite, m_1a0) == 0x1a0)
DECOMP_STATIC_ASSERT(offsetof(RHSprite, m_1b4) == 0x1b4)
DECOMP_STATIC_ASSERT(offsetof(RHSprite, m_1bc) == 0x1bc)
DECOMP_STATIC_ASSERT(offsetof(RHSprite, m_1be) == 0x1be)
DECOMP_STATIC_ASSERT(offsetof(RHSprite, m_1e0) == 0x1e0)
DECOMP_STATIC_ASSERT(offsetof(RHSprite, m_204) == 0x204)
DECOMP_STATIC_ASSERT(offsetof(RHSprite, m_228) == 0x228)
DECOMP_SIZE_ASSERT(RHOrder, 0x3c)
DECOMP_SIZE_ASSERT(SBGeoPoint2D, 0x08)
DECOMP_SIZE_ASSERT(SBGeoVector2D, 0x08)
DECOMP_SIZE_ASSERT(SBGeoBoundingBox2D, 0x14)
DECOMP_SIZE_ASSERT(RHUnk005df4f0, 0x0c)
DECOMP_SIZE_ASSERT(RHUnk00613e90, 0x0c)
DECOMP_SIZE_ASSERT(SBDrawViewport, 0x18)
DECOMP_STATIC_ASSERT(offsetof(SBDrawViewport, m_width) == 4)
DECOMP_STATIC_ASSERT(offsetof(SBDrawViewport, m_height) == 6)
DECOMP_STATIC_ASSERT(offsetof(SBDrawViewport, m_pitch) == 8)
DECOMP_STATIC_ASSERT(offsetof(SBDrawViewport, m_depth) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(SBDrawViewport, m_colorKey) == 0x0e)
DECOMP_STATIC_ASSERT(offsetof(SBDrawViewport, m_pixels) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(SBDrawViewport, m_locked) == 0x14)
DECOMP_SIZE_ASSERT(RHMask, 0x90)
DECOMP_SIZE_ASSERT(RHFastFindUniqueRoot, 0x0c)
DECOMP_SIZE_ASSERT(RHFastFindUniqueList, 0x24)
DECOMP_SIZE_ASSERT(RHspriteRenderingInfo, 0x1c)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindUniqueList, m_current) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindUniqueList, m_changed) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindUniqueList, m_index) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindGrid, m_layerCount) == 0x3e9c)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindGrid, m_layerRecords) == 0x3ea0)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindGrid, m_layers) == 0x4038)
DECOMP_STATIC_ASSERT(offsetof(RHMask, m_box) == 0x08)
DECOMP_STATIC_ASSERT(offsetof(RHMask, m_data) == 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHMask, m_points28) == 0x28)
DECOMP_STATIC_ASSERT(offsetof(RHMask, m_points4c) == 0x4c)
DECOMP_STATIC_ASSERT(offsetof(RHMask, m_obstacles) == 0x70)

struct RHSpriteGraphEntry
{
    undefined m_00[8];
};

struct RHSpriteFrameSpan
{
    int m_0;
    unsigned short *m_4;
    unsigned short *m_8;
};

#include "RHPathFinderCore.h"
#define g_unk0x006c0cd4 (*(RHSpriteGraphEntry **)((char *)&RHPathFinder::mListHalfDiagonals + 4))
#define g_unk0x006c0cd8 (*(RHSpriteGraphEntry **)((char *)&RHPathFinder::mListHalfDiagonals + 8))

// STRING: GAME 0x006b8748
#define g_spriteFile "P:\\Robin Hood\\RHsprite.cpp"


// FUNCTION: GAME 0x0049b2c0
int RHSprite::FUN_0049b2c0()
{
    unsigned short result = FUN_005bdcd0(m_184);
    return m_186 < result;
}

// FUNCTION: GAME 0x004d9090
unsigned RHSpriteEngineCalls::FUN_004d9090()
{
    if (!g_unk0x006c0cd4)
        return 0;
    return g_unk0x006c0cd8 - g_unk0x006c0cd4;
}

extern int g_unk0x6c0c6c;

// FUNCTION: GAME 0x0054e510
RHOrder::RHOrder() : m_34(g_unk0x6c0c6c)
{
    ++g_unk0x6c0c6c;
    m_24 = 0x123;
    m_28 = 0;
    m_2a = 1;
    m_2b = 0;
    m_2c = 0;
    m_29 = 0;
    m_2e = 0;
    m_38 = 0;
    m_30 = 0;
    SBGeoPoint2D &point = m_14;
    point.m_x = 0.0f;
    point.m_y = 0.0f;
    RHUnk00613e90 &vector = m_08;
    vector.m_0 = 0.0f;
    vector.m_4 = 0.0f;
    vector.m_8 = 0.0f;
    m_2d = 0;
    m_4 = 0;
}

// FUNCTION: GAME 0x0054e5e0
RHOrder::RHOrder(RHOrder &other)
{
    m_4 = other.m_4;
    m_08 = other.m_08;
    m_14 = other.m_14;
    ((RHUnk005fc3b0 *)&m_1c)->FUN_005fc430(other.m_1c);
    m_24 = other.m_24;
    m_28 = other.m_28;
    m_29 = other.m_29;
    m_2a = other.m_2a;
    m_2b = other.m_2b;
    m_2c = other.m_2c;
    m_2d = other.m_2d;
    m_30 = other.m_30;
    extern int g_unk0x6c0c6c;
    m_34 = g_unk0x6c0c6c;
    ++g_unk0x6c0c6c;
    m_38 = other.m_38;
}

// FUNCTION: GAME 0x00563e90
bool RHSpritePositionCalls::FUN_00563e90()
{
    return RHSpriteField<unsigned short>(this, 0x100) > 50;
}

// FUNCTION: GAME 0x00563ea0
void RHSpritePositionCalls::FUN_00563ea0()
{
    RHSpriteField<SBGeoBoundingBox2D>(this, 0x104).FUN_00607d90();
    undefined4 value = RHSpriteField<undefined4>(this, 0x11c);
    RHSpriteField<unsigned short>(this, 0x100) = 0;
    RHSpriteField<undefined4>(this, 0x118) = value;
}

#include "RHSequenceGenericCalls.h"

static __forceinline void SeekSequenceOrderForInsertion(RHSequenceOrderList &orders, int wanted, int count)
{
    typedef RHSequenceOrderList::iterator Iterator;
    void (__cdecl *advance)(Iterator &, int, std::bidirectional_iterator_tag) = &std::_Advance;
    std::bidirectional_iterator_tag category;
    if (orders.m_dirty)
    {
        if (wanted <= (count + 1) / 2)
        {
            orders.m_cursor = orders.InlineBegin();
            advance(orders.m_cursor, wanted, category);
        }
        else
        {
            orders.m_cursor = orders.end();
            advance(orders.m_cursor, wanted - count, category);
        }
        orders.m_dirty = false;
        orders.m_index = wanted;
    }
    else
    {
        int index = orders.m_index;
        if (wanted != index)
        {
            if (wanted < index)
            {
                if (wanted < (index + 1) / 2)
                {
                    orders.m_cursor = orders.InlineBegin();
                    advance(orders.m_cursor, wanted, category);
                }
                else
                    advance(orders.m_cursor, wanted - index, category);
            }
            else if (wanted < (index + count) / 2)
                advance(orders.m_cursor, wanted - index, category);
            else
            {
                orders.m_cursor = orders.end();
                advance(orders.m_cursor, wanted - count, category);
            }
            orders.m_index = wanted;
        }
    }
}

// STUB: GAME 0x005859e0
void RHUnk00584d60::InsertOrder(RHOrder *order, unsigned short wanted)
{
    if (order->m_24 == 0x123)
    {
        if (order)
            delete order;
        return;
    }
    int count = m_orders.size();
    int index = wanted;
    if (index == count)
        m_orders.push_back(order);
    else
    {
        SeekSequenceOrderForInsertion(m_orders, index, count);
        m_orders.insert(m_orders.m_cursor, order);
    }
    m_orders.m_dirty = true;
    order->m_38 = this;
}

class RHFrameHolder;
class SBDrawManager;
extern RHFrameHolder *g_unk0x006c0b1c;
extern SBDrawManager *g_unk0x6c11d0;

#include "SBNarrowStringConstructor.h"

// FUNCTION: GAME 0x005b5890
RHSprite::RHSprite(unsigned long owner) : RHPositionInterface(owner), m_174(0, '\0')
{
    m_192 = 0;
    m_193 = 0;
    m_194 = 0;
    m_150 = 0xffff;
    m_1d0 = g_unk0x006c0b1c;
    m_1d4 = g_unk0x6c0a9c;
    m_1d8 = g_unk0x6c11d0;
    m_1dc = 0x11b;
    m_184 = 0;
    m_186 = 0;
    m_188 = 0xffff;
    m_19c = 0;
    m_19a = 0;
    m_18a = 0;
    m_1b4 = 0;
    m_1c0 = false;
    m_1b8 = -1;
    m_1a0.FUN_00609050(SBGeoPoint2D(0.0f, 0.0f), SBGeoPoint2D(1.0f, 1.0f));
    m_18c = 0xffff;
    m_18e = 0xffff;
    m_1c4 = 0;
    m_1c8 = 0;
    m_228 = 0;
    m_158 = 0;
    m_154 = 0;
    m_15c = 0;
    m_160 = 0;
    m_195 = true;
}

// SYNTHETIC: GAME 0x005b5a90
// RHSprite::`scalar deleting destructor'

// STUB: GAME 0x005b5bf0
RHSprite::~RHSprite()
{
    if (m_1b4)
        operator delete(m_1b4);
    if (m_195)
    {
        delete m_154;
        delete m_158;
    }
}

// FUNCTION: GAME 0x005b5e00
void *RHUnk005b5e00::Unk()
{
    if (RHSpriteField<char>(this, 0x194))
        return RHSpriteField<void *>(this, 0x160);
    return RHSpriteField<void *>(this, 0x15c);
}

// FUNCTION: GAME 0x005b5e20
void RHSprite::FUN_005b5e20()
{
    m_144 = m_184;
    m_146 = m_186;
    m_148 = m_188;
    m_14c = m_1dc;
}

// FUNCTION: GAME 0x005b5e60
void RHSprite::FUN_005b5e60()
{
    m_184 = m_144;
    m_186 = m_146;
    m_188 = m_148;
    m_1dc = m_14c;
}

// FUNCTION: GAME 0x005b5ea0
void RHSprite::FUN_005b5ea0(SBFile &file, int kind)
{
    Unk005bc920(file, kind);
    LoadPositionInfoFromFile(file, kind);
}

// Parked: frame is 8 bytes larger (extra spilled locals); jump offsets shift throughout.
// STUB: GAME 0x005b5ed0
bool RHSprite::FUN_005b5ed0(SBFile &file)
{
#define sprite (*this)
    char previous = sprite.m_194;
    int unused;
    RHSerializeName(file,
        // STRING: GAME 0x006b8764
        "RHSprite");
#define ACCESS(member, size, line) \
    if (file.Access(&(member), size) < 0) { \
        SBString *error = file.GetError(); \
        SBAssert(0, g_spriteFile, line, "Serialize failed reason is %s", error->m_chars ? error->m_chars : ""); \
        return false; \
    }
    ACCESS(sprite.m_184, 2, 0xf2);
    ACCESS(sprite.m_186, 2, 0xf3);
    ACCESS(sprite.m_188, 2, 0xf4);
    ACCESS(sprite.m_19c, 2, 0xf5);
    ACCESS(sprite.m_19a, 2, 0xf6);
    ACCESS(sprite.m_1dc, 4, 0xf7);
    ACCESS(sprite.m_192, 1, 0xf8);
    ACCESS(sprite.m_194, 1, 0xf9);
    ACCESS(sprite.m_193, 1, 0xfa);
    ACCESS(sprite.m_1c4, 4, 0xfd);
    ACCESS(unused, 4, 0xfe);
    ACCESS(sprite.m_1cc, 1, 0xff);
    g_pEngine->SerializeElementPointer(file, sprite.m_1c8);
    ACCESS(sprite.m_18c, 2, 0x102);
    ACCESS(sprite.m_18e, 2, 0x103);
    ACCESS(sprite.m_190, 2, 0x104);
    ACCESS(sprite.m_18a, 2, 0x105);
    ACCESS(sprite.m_150, 4, 0x107);
    sprite.m_1a0.Serialize(file);
    unsigned count;
    int first;
    int second;
    if (file.m_bLoading)
    {
        RHSpriteList &animations = sprite.m_1e0;
        animations.Clear();
        sprite.m_204.Clear();
        ACCESS(count, 4, 0x112);
        for (unsigned i = 0; i < count; ++i)
        {
            ACCESS(first, 4, 0x117);
            ACCESS(second, 4, 0x118);
            animations.Append(first);
            sprite.m_204.Append(second);
        }
        if (sprite.m_194 != previous)
        {
            sprite.m_194 = previous;
            sprite.FUN_005bd8b0();
            return RHPositionInterface::Serialize(file);
        }
    }
    else
    {
        count = sprite.m_1e0.count;
        ACCESS(count, 4, 0x12a);
        for (int i = 0; (unsigned)i < count; ++i)
        {
            sprite.m_1e0.GoTo(i);
            first = sprite.m_1e0.current.node->value;
            sprite.m_204.GoTo(i);
            second = sprite.m_204.current.node->value;
            ACCESS(first, 4, 0x131);
            ACCESS(second, 4, 0x132);
        }
    }
#undef ACCESS
    return RHPositionInterface::Serialize(file);
#undef sprite
}

// Parked: local/EH layout and control-flow reconstruction do not match.
// STUB: GAME 0x005b6790
void RHSprite::LoadPositionInfoFromFile(SBFile &file, int kind)
{
    SBGeoPoint2D point;
    SBGeoBoundingBox2D box;
    short x;
    short y;
    unsigned short value;
    unsigned char index;
    unsigned short x0, y0, x1, y1;
    void *area;
    unsigned char material;
    unsigned char initialHeading;
    bool positioned;
    short heading;
    switch (kind)
    {
    case 2:
        {
            file.Access(&x, 2);
            file.Access(&y, 2);
            file.Access(&value, 2);
            float height = (float)value;
            float mapY = y + m_80.m_y + value;
            float mapX = x + m_80.m_x;
            RHUnk00613e90 source(mapX, mapY, height);
            Set3DPosition(source);
            ((RHBonusInfoBase *)&m_0)->FUN_0055f290();
            ((RHBonusInfo *)this)->FUN_005bd560(0, true);
        }
        break;
    case 0:
    case 1:
        {
            file.Access(&index, 1);
            SetPathFinderIndex(index);
            file.Access(&x0, 2);
            file.Access(&y0, 2);
            file.Access(&x1, 2);
            file.Access(&y1, 2);
            if ((unsigned short)((RHSpriteEngineCalls *)g_pEngine)->FUN_004d9090() <= index)
                SBAssert(1, g_spriteFile, 0x17b,
                    // STRING: GAME 0x006b8924
                    "VERBOTEN : Pathfinder graph does not contain the index %d corresponding to box ((%d,%d),(%d,%d)) !",
                    index, x0, y0, x1, y1);
            float centerX = (x0 + x1) * 0.5f;
            float centerY = (y0 + y1) * 0.5f;
            box.SetMin(SBGeoPoint2D(x0 - centerX, y0 - centerY));
            box.SetMax(SBGeoPoint2D(x1 - centerX, y1 - centerY));
            AssignBox(box);
            file.Access(&index, 1);
            SetAlternatePathFinderIndex(index);
            file.Access(&x0, 2);
            file.Access(&y0, 2);
            file.Access(&x1, 2);
            file.Access(&y1, 2);
            if ((unsigned short)((RHSpriteEngineCalls *)g_pEngine)->FUN_004d9090() <= index)
                SBAssert(1, g_spriteFile, 0x18f,
                    // STRING: GAME 0x006b88b4
                    "VERBOTEN : Pathfinder graph does not contain the (alternate) index %d corresponding to box ((%d,%d),(%d,%d)) !",
                    index, x0, y0, x1, y1);
            centerX = (x0 + x1) * 0.5f;
            centerY = (y0 + y1) * 0.5f;
            AssignOffset(SBGeoVector2D(centerX, centerY));
            box.SetMin(SBGeoPoint2D(x0 - centerX, y0 - centerY));
            box.SetMax(SBGeoPoint2D(x1 - centerX, y1 - centerY));
            ((RHMobileUnk00607da0 *)&m_a8)->FUN_00607da0((const RHMobileUnk00607da0 &)box);
            file.Access(&x, 2);
            file.Access(&y, 2);
            SetSpritePosition(SBGeoPoint2D((float)x, (float)y));
            ComputePositionMap();
            file.Access(&value, 2);
            SetLayer(value);
            ((RHUnkPathGeometry *)m_1d4)->Unk004fbec0(file, area);
            SetArea(area);
            RHSector *sector = static_cast<RHSector *>(area);
            if (!(sector->SectorFlag() & 1) || !(sector->BaseFlag() & 1))
                SBAssert(1, g_spriteFile, 0x1ad,
                    // STRING: GAME 0x006b887c
                    "VERBOTEN : Character not lying on motion area (%f,%f) !",
                    m_20.m_x, m_20.m_y);
            file.Access(&value, 2);
            if (value)
            {
                RHUnk005a3450 *view = (RHUnk005a3450 *)((RHFastFindGrid *)m_1d4)->m_projectionAreas[value];
                if (!(view->Flags() & 1))
                    SBAssert(1, g_spriteFile, 0x1b9,
                        // STRING: GAME 0x006b8844
                        "VERBOTEN : Character not lying on view area (%f,%f) !",
                        m_20.m_x, m_20.m_y);
                SetProjection(view);
                if (!view->Inside(m_18.Unk005fc190(m_80)))
                    SBAssert(1, g_spriteFile, 0x1c1,
                        // STRING: GAME 0x006b880c
                        "VERBOTEN : Character lying on wrong view area (%f,%f) !",
                        m_20.m_x, m_20.m_y);
            }
            else
                SetProjection(0);
            file.Access(&material, 1);
            SetMaterial(material);
            ((RHBonusInfoBase *)&m_0)->FUN_0055f290();
            ((RHBonusInfo *)this)->FUN_005bd560(0, true);
            StorePrevious3DPosition(m_c);
            StorePreviousMapPosition(m_20);
            file.Access(&initialHeading, 1);
            unsigned short initialRow = initialHeading;
            SetInitialHeading(initialRow);
            m_184 = initialRow;
            m_186 = 0;
        }
        break;
    case 3:
        {
            file.Access(&positioned, 1);
            positioned = !positioned;
            m_196 = positioned;
            file.Access(&m_198, 2);
            SetSpritePosition(SBGeoPoint2D(0.0f, 0.0f));
            if (positioned == true)
            {
                file.Access(&x, 2);
                file.Access(&y, 2);
                SetSpritePosition(SBGeoPoint2D((float)x, (float)y));
                file.Access(&value, 2);
                SetLayer(value);
                ((RHUnkPathGeometry *)m_1d4)->Unk004fbec0(file, area);
                SetArea(area);
                file.Access(&value, 2);
                if (value)
                {
                    RHUnk005a3450 *view = (RHUnk005a3450 *)((RHFastFindGrid *)m_1d4)->m_projectionAreas[value];
                    if (!(view->Flags() & 1))
                        SBAssert(1, g_spriteFile, 0x205,
                            // STRING: GAME 0x006b87d8
                            "VERBOTEN : Object not lying on view area (%f,%f) !",
                            m_20.m_x, m_20.m_y);
                    SetProjection(view);
                    ((RHBonusInfoBase *)&m_0)->FUN_0055f290();
                    if (!view->Inside(m_18.Unk005fc190(m_80)))
                        SBAssert(1, g_spriteFile, 0x210,
                            // STRING: GAME 0x006b87a0
                            "VERBOTEN : Object lying on wrong view area (%f,%f) !",
                            m_20.m_x, m_20.m_y);
                }
                file.Access(&heading, 2);
                SetInitialHeading(heading);
                file.Access(&value, 2);
                if (((RHSpriteFrameTable *)((RHUnk005b5e00 *)this)->Unk())->Frame(value) != 0xffff)
                    FUN_005b76e0(value, 0);
                else
                    SBAssert(1, g_spriteFile, 0x220,
                        // STRING: GAME 0x006b8770
                        "VERBOTEN : Initial animation does not exist !");
            }
            AssignBox(SBGeoBoundingBox2D(SBGeoVector2D(-2.0f, -2.0f), SBGeoVector2D(2.0f, 2.0f)));
            ((RHBonusInfoBase *)&m_0)->FUN_0055f290();
            ((RHBonusInfo *)this)->FUN_005bd560(0, true);
        }
        break;
    }
}

// FUNCTION: GAME 0x005b7300
bool RHSprite::FUN_005b7300(int animation, int progression)
{
    if (animation == m_1dc)
        return false;
    m_1dc = animation;
    switch (progression)
    {
    case 0: goto resetFrame;
    case 1: goto resetFrame;
    case 2: goto resetFrame;
    case 3: goto resetFrame;
    case 4: goto resetFrame;
    case 5: goto resetFrame;
    case 7: goto resetFrame;
    case 8: goto resetFrame;
    case 9: goto resetFrame;
    case 11: goto resetFrame;
    case 6:
    {
        m_188 = 0xffff;
        const RHSpriteFrameTable *table = (const RHSpriteFrameTable *)((RHUnk005b5e00 *)this)->Unk();
        const unsigned short *frames = table->m_04;
        m_186 = FUN_005bdcd0(frames[animation]);
        break;
    }
    case 12: goto lastFrame;
    case 13: goto lastFrame;
    lastFrame:
    {
        unsigned short frame = FUN_005bdcf0(m_184) - 1;
        m_188 = 0xffff;
        m_186 = frame;
        break;
    }
    case 10:
        m_188 = 0;
        goto clearFrame;
    default:
        break;
    }
    goto clearMovement;
resetFrame:
    m_188 = 0xffff;
clearFrame:
    m_186 = 0;
clearMovement:
    RHSpriteField<int>(this, 0x138) = 0;
    RHSpriteField<int>(this, 0x13c) = 0;
    RHSpriteField<int>(this, 0x140) = 0;
    return true;
}

// FUNCTION: GAME 0x005b73f0
bool RHSprite::FUN_005b73f0(unsigned short count)
{
    m_154 = new std::vector<RHUnkSpriteRow>;
    m_154->resize(count);
    m_19a = 0;
    m_19c = 0;
    return true;
}

// FUNCTION: GAME 0x005b76e0
bool RHSprite::FUN_005b76e0(unsigned animation, unsigned short direction)
{
    unsigned short frame = RHSpriteField<unsigned short *>(((RHUnk005b5e00 *)this)->Unk(), 4)[animation] + direction;
    RHSpriteField<int>(this, 0x1dc) = animation;
    RHSpriteField<unsigned short>(this, 0x184) = frame;
    RHSpriteField<unsigned short>(this, 0x186) = 0;
    RHSpriteField<unsigned short>(this, 0x188) = 0;
    return true;
}

// SYNTHETIC: GAME 0x005b7600
// ??1RHUnkSpriteRow@@QAE@XZ

// TEMPLATE: GAME 0x005be610
// ??4RHUnkSpriteRow@@QAEAAU0@ABU0@@Z

// FUNCTION: GAME 0x005b7720
void RHSprite::FUN_005b7720(int animation)
{
    unsigned short frame = RHSpriteField<unsigned short *>(((RHUnk005b5e00 *)this)->Unk(), 4)[animation];
    m_18c = FUN_005bdcd0(frame);
    m_18e = 0;
    if (FUN_005bdcf0(frame) == 1 && FUN_005bdbf0(frame, 0) <= 1)
    {
        m_18c = 0x2f9;
        m_18e = 0x7c0;
        return;
    }
    if (*(volatile unsigned short *)&m_18c == 0)
    {
        if (FUN_005bdbf0(frame, 0) == 0)
            m_18c = 1;
        else
            m_18e = 1;
        return;
    }
    unsigned short previous = m_18c;
    if (previous >= FUN_005bdcf0(frame) - 1)
    {
        if (previous > 1)
        {
            m_18c = FUN_005bdcf0(frame) - 2;
            m_18e = FUN_005bdbf0(frame, m_18c);
        }
        else
            m_18c = 0xffff;
    }
}

// Parked: switch sharing and progression registers differ.
// STUB: GAME 0x005b7820
bool RHSprite::FUN_005b7820(int progression)
{
    if (RHSpriteField<char>(g_pEngine, 0x4d84))
        goto stationary;
    unsigned short frame;
    unsigned short row;
    int last;
    switch (progression)
    {
    case 0: goto forward;
    case 6: goto forward;
    forward:
        frame = m_186;
        row = m_184;
        ++m_188;
        if (m_188 > FUN_005bdbf0(row, frame))
        {
            ++m_186;
            m_188 = 0;
        }
        if (m_186 >= FUN_005bdcf0(m_184))
            m_186 = 0;
        frame = m_186;
        if (frame != FUN_005bdcf0(m_184) - 1)
            goto stationary;
        if (m_188 == FUN_005bdbf0(m_184, frame))
            goto done;
        goto checkInstant;
    case 1:
        frame = m_186;
        row = m_184;
        ++m_188;
        if (m_188 > FUN_005bdbf0(row, frame))
        {
            ++m_186;
            m_188 = 0;
        }
        if (m_186 < FUN_005bdcf0(m_184))
            goto stationary;
        m_186 = 0;
        return false;
    case 4:
        if (m_188 + m_186 <= 0 && rand() >= 0x83)
            goto stationary;
        frame = m_186;
        row = m_184;
        ++m_188;
        if (m_188 > FUN_005bdbf0(row, frame))
        {
            ++m_186;
            m_188 = 0;
        }
    wrap:
        if (m_186 < FUN_005bdcf0(m_184))
            goto stationary;
    case 11:
        m_186 = 0;
    stationary:
        return false;
    case 5:
        if (m_188 + m_186 <= 0 && rand() >= 0x147)
            goto stationary;
        frame = m_186;
        row = m_184;
        ++m_188;
        if (m_188 > FUN_005bdbf0(row, frame))
        {
            ++m_186;
            m_188 = 0;
        }
        goto wrap;
    case 2:
        row = m_184;
        ++m_186;
        m_188 = 0;
        if (m_186 > FUN_005bdcf0(row))
            m_186 = 0;
        if (m_186 == FUN_005bdcf0(m_184))
            return true;
        goto stationary;
    case 3:
        frame = m_186;
        row = m_184;
        ++m_188;
        if (m_188 > FUN_005bdbf0(row, frame))
        {
            m_186 += 2;
            m_188 = 0;
        }
        if (m_186 == FUN_005bdcf0(m_184))
            m_186 = 0;
        frame = m_186;
        if (frame == FUN_005bdcf0(m_184) - 2 && m_188 == FUN_005bdbf0(m_184, frame))
            return true;
        goto stationary;
    case 8:
        frame = m_186;
        last = FUN_005bdcf0(m_184) - 1;
        goto advance;
    case 14:
        frame = m_186;
        if (frame >= FUN_005bdcf0(m_184) - 2)
            goto stationary;
        row = m_184;
        ++m_188;
        if (m_188 <= FUN_005bdbf0(row, frame))
            goto stationary;
        m_186 += 2;
        m_188 = 0;
        return false;
    case 9:
        frame = m_186;
        last = FUN_005bdcf0(m_184) - 2;
    advance:
        if (frame >= last)
            goto stationary;
        row = m_184;
        ++m_188;
        if (m_188 <= FUN_005bdbf0(row, frame))
            goto stationary;
        ++m_186;
        m_188 = 0;
        return false;
    case 12:
        m_186 = FUN_005bdcf0(m_184) - 1;
        return false;
    case 7:
        frame = m_186;
        if (frame != FUN_005bdcd0(m_184))
        {
            row = m_184;
            ++m_188;
            if (m_188 > FUN_005bdbf0(row, frame))
            {
                ++m_186;
                m_188 = 0;
            }
            if (m_186 >= FUN_005bdcf0(m_184))
                m_186 = 0;
            frame = m_186;
            if (frame == FUN_005bdcf0(m_184) - 1 && m_188 == FUN_005bdbf0(m_184, frame))
                return true;
            goto stationary;
        }
        ++m_188;
        if (m_188 <= 8)
        {
            short direction = m_d4 - 2;
            if (direction < 0)
                direction += 16;
            unsigned short heading = direction & 15;
            m_d4 = heading;
            RHSpriteField<unsigned short>(this, 0xda) = heading;
            return false;
        }
        m_188 = 0;
        m_186 = frame + 1;
        return false;
    case 13:
        frame = m_186;
        row = m_184;
        ++m_188;
        if (m_188 > FUN_005bdbf0(row, frame))
        {
            --m_186;
            m_188 = 0;
        }
        if ((short)m_186 < 0)
            m_186 = FUN_005bdcf0(m_184) - 1;
        if (m_186 != 0)
            goto stationary;
        if (m_188 == FUN_005bdbf0(m_184, 0))
            goto done;
    checkInstant:
        if (FUN_005bdbf0(m_184, m_186) != 0)
            goto stationary;
    done:
        return true;
    default:
        goto stationary;
    }
}

#include "RHEngineWidenedCalls.h"

// FUNCTION: GAME 0x005b7f60
int RHEngineWidenedCalls::FUN_005b7f60(unsigned long progression)
{
    RHSprite *sprite = (RHSprite *)this;
    if (RHSpriteField<char>(g_pEngine, 0x4d84))
        return 2;
    int result = 2;
    bool finished = sprite->FUN_005b7820(progression);
    if (sprite->m_188 == 0 && sprite->m_186 == sprite->FUN_005bdcd0(sprite->m_184))
        result = 0;
    if (finished == true)
        result = 3;
    return result;
}

// FUNCTION: GAME 0x005b7e40
bool RHSprite::FUN_005b7e40(float modulation, int progression)
{
    if (!RHSpriteField<char>(g_pEngine, 0x4d84) && (progression == 0 || progression == 6)) {
        ++m_188;
        if (m_188 > (unsigned short)(FUN_005bdbf0(m_184, m_186) * modulation)) {
            ++m_186;
            m_188 = 0;
        }
        if (m_186 >= FUN_005bdcf0(m_184))
            m_186 = 0;
        unsigned short frame = m_186;
        if (frame == FUN_005bdcf0(m_184) - 1 &&
            (m_188 == (unsigned short)(FUN_005bdbf0(m_184, frame) * modulation) || FUN_005bdbf0(m_184, m_186) == 0))
            return true;
    }
    return false;
}

// FUNCTION: GAME 0x005b7fd0
int RHSprite::FUN_005b7fd0(float modulation, int progression)
{
    if (RHSpriteField<char>(g_pEngine, 0x4d84))
        return 2;
    int result = 2;
    bool finished = FUN_005b7e40(modulation, progression);
    if (m_188 == 0 && m_186 == FUN_005bdcd0(m_184))
        result = 0;
    if (finished == true)
    {
        FUN_005bd450();
        result = 3;
    }
    return result;
}

// FUNCTION: GAME 0x005b8050
int RHSprite::PerformAction(RHOrder *order, int animation, int progression, bool reset)
{
    if (*((char *)g_pEngine + 0x4d84))
        return 2;
    int size = *(volatile int *)&m_1e0.count;
    int result = 2;
    if (size > 0)
    {
        m_200 = animation;
        RHSpriteListNode *sentinel = m_1e0.head;
        int searchSize = m_1e0.count;
        m_1f8 = true;
        m_1e0.Find(m_200, m_1fc, sentinel, searchSize);
        int selected = *(volatile int *)&m_1fc;
        if ((unsigned short)selected != 0xffff)
            animation = m_204.Value((unsigned short)selected);
    }
    if (((RHSpriteFrameTable *)((RHUnk005b5e00 *)this)->Unk())->Frame(animation) == 0xffff)
    {
        SBAssert(1, g_spriteFile, 0x479,
            // STRING: GAME 0x006b8988
            "Trying to play non-existing animation %i of sprite %s",
            (unsigned short)animation, RHSpriteField<char *>(this, 0x168) ? RHSpriteField<char *>(this, 0x168) : "");
        return 4;
    }
    unsigned short *entries = ((RHSpriteFrameTable *)((RHUnk005b5e00 *)this)->Unk())->m_04;
    m_184 = entries[animation] + m_d4;
    bool finished;
    if (order && m_150 != *(int *)((char *)order + 0x34))
    {
        m_150 = *(int *)((char *)order + 0x34);
        result = 1;
        FUN_005b7720(animation);
        if (reset)
            ((RHUnk005bd5b0 *)this)->Unk(false);
        else
            FUN_005b7300(animation, progression);
        finished = false;
    }
    else
    {
        FUN_005b7300(animation, progression);
        finished = FUN_005b7820(progression);
    }
    if (m_186 == m_18c && m_188 == m_18e)
        result = 0;
    if (finished == true)
    {
        FUN_005bd450();
        result = 3;
    }
    return result;
}

// Parked: inlined seek swaps the count/index registers and lacks the target's extra iterator slot.
// STUB: GAME 0x005b8240
bool RHSprite::IsActionDone(RHOrder *order, int animation)
{
    if (*(volatile int *)&m_1e0.count > 0)
    {
        m_200 = animation;
        RHSpriteListNode *sentinel = m_1e0.head;
        int searchSize = m_1e0.count;
        m_1f8 = true;
        m_1e0.Find(m_200, m_1fc, sentinel, searchSize);
        int selected = *(volatile int *)&m_1fc;
        if ((unsigned short)selected != 0xffff)
            m_204.Seek((unsigned short)selected);
    }
    if (!order || m_150 == *(int *)((char *)order + 0x34))
    {
        if (m_186 == m_18c && m_188 == m_18e)
            return true;
    }
    return false;
}

// FUNCTION: GAME 0x005b8420
unsigned short RHSprite::FUN_005b8420()
{
    if (m_186 >= m_18c)
    {
        if (m_186 > m_18c || m_188 > m_18e)
            return 0xffff;
        return m_18e - m_188;
    }
    unsigned short total = FUN_005bdbf0(m_184, m_186) - m_188;
    for (unsigned short frame = m_186 + 1; frame < m_18c; ++frame)
        total += FUN_005bdbf0(m_184, frame);
    total += m_18e;
    return total;
}

// FUNCTION: GAME 0x005b84b0
unsigned short RHSprite::FUN_005b84b0(int animation)
{
    unsigned short row = ((RHSpriteFrameTable *)((RHUnk005b5e00 *)this)->Unk())->m_04[animation];
    unsigned short action = FUN_005bdcd0(row);
    unsigned short count = FUN_005bdcf0(row);
    unsigned short total = 0;
    for (unsigned short frame = 0; frame <= action; ++frame)
    {
        if (frame >= count)
            break;
        total += FUN_005bdbf0(row, frame);
    }
    return total;
}

inline void RHSpriteSetIncrement3D(RHPositionInterface &position, const RHUnk00613e90 &increment)
{
    position.m_8 = 2;
    RHUnk00613e90 &target = position.m_60;
    target = increment;
}

inline void RHSpriteApplyIncrement3D(RHPositionInterface &position)
{
    position.m_8 |= 2;
    const RHUnk00613e90 &increment = position.m_60;
    RHUnk00613e90 &value = position.m_c;
    value.x = increment.x + value.x;
    value.y = increment.y + value.y;
    value.z = increment.z + value.z;
    position.m_4 = 1;
}

inline void RHSpriteSetPosition3D(RHPositionInterface &position, const RHUnk00613e90 &value)
{
    position.m_c = value;
    position.m_4 = 1;
}

// FUNCTION: GAME 0x005b8510
int RHSprite::PerformFlight(RHOrder *order, int animation, int progression, int style, bool reset)
{
    int result = PerformAction(order, animation, progression, reset);
    if (m_188 == 0 && m_186 + 1 == FUN_005bdcf0(m_184))
    {
        RHSpriteSetIncrement3D(*(RHPositionInterface *)((char *)this + 4), RHUnk00613e90(0.0f, 0.0f, 0.0f));
    }
    RHSpriteApplyIncrement3D(*(RHPositionInterface *)((char *)this + 4));
    RHPositionInterface *position = (RHPositionInterface *)((char *)this + 4);
    ((RHBonusInfoBase *)position)->FUN_0055f290();
    ((RHBonusInfo *)this)->FUN_005bd560(0, true);
    switch (style)
    {
    case 1:
        if (--RHSpriteField<short>(this, 0x190) <= 0)
            result = 3;
        break;
    }
    switch (result)
    {
    case 1:
        position->m_fd = 0;
        position->m_fe = 0;
        position->m_fc = 0;
        break;
    case 3:
        FUN_005bd450();
        RHSpriteField<char>(this, 0x101) = 1;
        RHSpriteField<unsigned short>(this, 0xde) = RHSpriteField<unsigned short>(this, 0xe4);
        RHSpriteField<void *>(this, 0xe0) = RHSpriteField<void *>(this, 0xe8);
        RHSpriteSetPosition3D(*(RHPositionInterface *)((char *)this + 4), RHSpriteField<RHUnk00613e90>(this, 0x58));
        RHSpriteSetIncrement3D(*(RHPositionInterface *)((char *)this + 4), RHUnk00613e90(0.0f, 0.0f, 0.0f));
        ((RHBonusInfoBase *)position)->FUN_0055f290();
        ((RHBonusInfo *)this)->FUN_005bd560(0, true);
        break;
    }
    return result;
}

// Parked: local coloring, register allocation and control flow do not match.
// STUB: GAME 0x005b86b0
int RHSprite::PerformMotion(RHOrder *order, RHOrder *following, int animation, int method, float speed, int progression, bool reset)
{
#define S(type, offset) RHSpriteField<type>(this, offset)
#define O(type, offset) RHSpriteField<type>(order, offset)
    bool moved = false;
    SBGeoPoint2D first;
    SBGeoPoint2D second;
    if (*((char *)g_pEngine + 0x4d84))
        return 2;
    if (m_1e0.count > 0)
    {
        RHSpriteListNode *sentinel = m_1e0.head;
        int count = m_1e0.count;
        m_200 = animation;
        m_1f8 = true;
        m_1e0.current = RHSpriteListIterator(sentinel->next);
        int i;
        for (i = 0; i < count; ++i, m_1e0.current++)
            if (*m_1e0.current == m_200)
                break;
        if (i < count)
        {
            m_1fc = i;
            m_1e0.dirty = false;
            m_1e0.index = i;
        }
        else
        {
            m_1e0.dirty = true;
            m_1fc = -1;
        }
        int selected = *(volatile int *)&m_1fc;
        if ((unsigned short)selected != 0xffff)
            animation = m_204.Value((unsigned short)selected);
    }
    if (((RHSpriteFrameTable *)((RHUnk005b5e00 *)this)->Unk())->Frame(animation) == 0xffff)
    {
        SBAssert(1, g_spriteFile, 0x594,
            // STRING: GAME 0x006b89f4
            "Trying to play non-existing animation %u of sprite %s",
            (unsigned short)animation, RHSpriteField<char *>(this, 0x168) ? RHSpriteField<char *>(this, 0x168) : "");
        return 4;
    }
    RHPositionInterface *position = (RHPositionInterface *)((char *)this + 4);
    RHSpritePositionCalls *calls = (RHSpritePositionCalls *)position;
    int result;
    if (m_150 != O(int, 0x34))
    {
        FUN_005b7720(animation);
        if (reset)
            ((RHUnk005bd5b0 *)this)->Unk(false);
        if (method != 5 && O(SBGeoPoint2D, 0x14) == S(SBGeoPoint2D, 0x24))
        {
            m_184 = ((RHSpriteFrameTable *)((RHUnk005b5e00 *)this)->Unk())->Frame(animation) + m_d4;
            FUN_005b7300(animation, progression);
            FUN_005bd450();
            return 3;
        }
        m_150 = O(int, 0x34);
        result = 1;
        S(SBGeoPoint2D, 0x48) = O(SBGeoPoint2D, 0x14);
        S(int, 0xc) = 0;
        S(bool, 0x78) = O(bool, 0x29);
        void *sequence = O(void *, 0x38);
        S(int, 0x7c) = O(int, 4);
        S(bool, 0x80) = RHSpriteField<unsigned char>(sequence, 4) == 4
            ? ((RHSpriteField<unsigned>(sequence, 0x88) >> 16) & 1) != 0 : false;
        ((RHMobilePosition *)position)->FUN_0055fc20(O(bool, 0x2a));
        S(int, 0x124) = O(int, 0x30);
        calls->FUN_00563ea0();
        if (following && RHSpriteField<int>(following, 0x24) == O(int, 0x24))
        {
            S(SBGeoPoint2D, 0x50) = RHSpriteField<SBGeoPoint2D>(following, 0x14);
            S(bool, 0x100) = true;
        }
        else
            S(bool, 0x100) = false;
    }
    else
        result = 2;
    m_184 = m_d4 + ((RHSpriteFrameTable *)((RHUnk005b5e00 *)this)->Unk())->Frame(animation);
    FUN_005b7300(animation, progression);
    bool finished = FUN_005b7820(progression);
    float distance = m_188 == 0 ? (float)FUN_005bdc20(m_184, m_186) : 0.0f;
    if (method == 3)
    {
        distance *= 2;
        finished |= FUN_005b7820(progression);
        if (m_188 == 0)
            distance = (distance + FUN_005bdc20(m_184, m_186)) * 2;
    }
    distance *= speed;
    if (distance != 0.0f)
    {
        moved = true;
        if (m_d4 != S(unsigned short, 0xda))
        {
            if (method == 6)
            {
                distance *= 2;
                FUN_005b7820(progression);
            }
            else
                distance *= 0.6f;
            if (distance < 0.7f)
                distance = 0.7f;
        }
        RHElementActor *actor = RHSpriteField<RHElementActor *>(O(void *, 0x38), 0x48);
        if (S(bool, 0x101) && RHSpriteField<bool>(actor, 0x12) && method != 7 && method != 8)
        {
            bool blockedByMobile;
            position->UpdatePositionAntiCollision(actor, distance, blockedByMobile, O(bool, 0x29));
            if (calls->FUN_00563e90())
            {
                ((RHBonusInfoBase *)position)->FUN_0055f290();
                SBAssert(0, g_spriteFile, 0x695,
                    // STRING: GAME 0x006b89c0
                    "CARAMBA ! Anticollision error : Blocked (%f,%f) !",
                    S(SBGeoPoint2D, 0x24).m_x, S(SBGeoPoint2D, 0x24).m_y);
                return 4;
            }
        }
        else
        {
            S(SBGeoPoint2D, 0x24).FUN_005fc1e0(distance * S(SBGeoVector2D, 0x70));
            ((RHMobileUnk00607da0 *)&S(SBGeoBoundingBox2D, 0xc4))->FUN_00607da0((const RHMobileUnk00607da0 &)((SBGeoBoundingBox2D *)((RHPositionInterface *)position)->Unk0055fa10(S(int, 0x8c)))->FUN_006090d0(SBGeoVector2D(S(SBGeoPoint2D, 0x24))));
            S(int, 8) = 2;
        }
        ((RHBonusInfoBase *)position)->FUN_0055f290();
        ((RHBonusInfo *)this)->FUN_005bd560(0, true);
        calls->FUN_00560780(distance, FUN_005bdbf0(m_184, m_186) + 1);
        if (S(int, 0xfc) == 5 && distance > 2.0f)
        {
            if (m_228 >= 2)
            {
                ((RHTitbits *)g_unk0x6c10e8)->AddTitbit(*(const RHUnk00613e90 *)&S(RHUnk005df4f0, 0x10), S(unsigned short, 0xde),
                    (RHtitbitKind)7, 0, 0, 0, false, -1);
                m_228 = 0;
            }
            else
                ++m_228;
        }
    }
    if (m_186 == m_18c && m_188 == m_18e && result != 1)
        result = 0;
    if (method == 5)
    {
        bool ready = calls->FUN_00560460();
        if (ready && distance != 0.0f
            && (S(SBGeoPoint2D, 0x70).m_x != 0.0f || S(SBGeoPoint2D, 0x70).m_y != 0.0f))
        {
            S(int, 0xc) = 1;
            ((RHUnk005fc3b0 *)&S(SBGeoPoint2D, 0x70))->FUN_005fc430(SBGeoVector2D(0.0f, 0.0f));
            S(int, 0xc) = 2;
            S(RHUnk005df4f0, 0x64) = RHUnk005df4f0(0.0f, 0.0f, 0.0f);
            S(int, 0xc) = 7;
            if (!S(bool, 0x102) && S(float, 0x7c) != 0.0f)
            {
                S(SBGeoPoint2D, 0x24) = S(SBGeoPoint2D, 0x48);
                ((RHMobileUnk00607da0 *)&S(SBGeoBoundingBox2D, 0xc4))->FUN_00607da0((const RHMobileUnk00607da0 &)((SBGeoBoundingBox2D *)((RHPositionInterface *)position)->Unk0055fa10(S(int, 0x8c)))->FUN_006090d0(SBGeoVector2D(S(SBGeoPoint2D, 0x48))));
                S(int, 8) = 2;
                ((RHBonusInfoBase *)position)->FUN_0055f290();
                ((RHBonusInfo *)this)->FUN_005bd560(0, true);
            }
            if (following && RHSpriteField<int>(following, 0x24) == O(int, 0x24))
                return 3;
        }
        if (finished)
        {
            if (ready)
                return 3;
            RHUnk00584d60 *sequence = O(RHUnk00584d60 *, 0x38);
            RHSpriteOrderList &orders = RHSpriteField<RHSpriteOrderList>(sequence, 0x18);
            unsigned count = orders.count;
            unsigned selected = 1;
            int replacement = 0x11b;
            for (; selected < count; ++selected)
            {
                RHOrder *candidate = orders.Value((unsigned short)selected);
                if (RHSpriteField<int>(candidate, 0x24) != O(int, 0x24)
                    && (RHSpriteField<SBGeoPoint2D>(candidate, 0x14).m_x != 0.0f
                        || RHSpriteField<SBGeoPoint2D>(candidate, 0x14).m_y != 0.0f))
                {
                    replacement = RHSpriteField<int>(candidate, 0x24);
                    break;
                }
                if (selected == 1
                    && (RHSpriteField<RHUnk005df4f0>(candidate, 8).m_0 != 0.0f
                        || RHSpriteField<RHUnk005df4f0>(candidate, 8).m_4 != 0.0f
                        || RHSpriteField<RHUnk005df4f0>(candidate, 8).m_8 != 0.0f))
                    return 3;
            }
            if (selected >= count || replacement == 0x11b)
            {
                if (count > 1)
                {
                    --count;
                    while (count != 0)
                    {
                        orders.RemoveFirst();
                        --count;
                    }
                }
                return 3;
            }
            for (unsigned i = 1; i < count; ++i)
            {
                RHOrder *candidate = orders.Value((unsigned short)i);
                if (RHSpriteField<int>(candidate, 0x24) == O(int, 0x24))
                {
                    if (i == selected)
                    {
                        sequence->InsertOrder(new RHOrder(*order), (unsigned short)selected);
                        ++i;
                    }
                    else if (i > selected)
                        RHSpriteField<int>(candidate, 0x24) = replacement;
                }
                else
                {
                    RHOrder *copy = new RHOrder(*order);
                    sequence->InsertOrder(copy, (unsigned short)selected);
                    RHSpriteField<int>(copy, 0x24) = replacement;
                    return 3;
                }
            }
            return 3;
        }
    }
    else if (moved && calls->FUN_00560460() == true)
    {
        if (!S(bool, 0x102) && S(float, 0x7c) != 0.0f)
        {
            S(SBGeoPoint2D, 0x24) = S(SBGeoPoint2D, 0x48);
            ((RHMobileUnk00607da0 *)&S(SBGeoBoundingBox2D, 0xc4))->FUN_00607da0((const RHMobileUnk00607da0 &)((SBGeoBoundingBox2D *)((RHPositionInterface *)position)->Unk0055fa10(S(int, 0x8c)))->FUN_006090d0(SBGeoVector2D(S(SBGeoPoint2D, 0x48))));
            S(int, 8) = 2;
            ((RHBonusInfoBase *)position)->FUN_0055f290();
            ((RHBonusInfo *)this)->FUN_005bd560(0, true);
        }
        return 3;
    }
    else
        ((RHBonusInfoBase *)position)->FUN_0055f290();
    return result;
#undef O
#undef S
}

#include "RHUnk00571160Position.h"
#include "RHSectorBuilding.h"
#include "RHBonusProjection.h"

extern float g_actorStepScale;

DECOMP_STATIC_ASSERT(offsetof(RHBonusProjection, m_firstPlane) == 0xa8)

// STUB: GAME 0x005b94d0
void RHSprite::ReadyForTakeOff(int animation, const RHUnk00571160Position &destination,
                               const SBGeoVector2D *displacement, const SBGeoBoundingBox2D &bounds, int style)
{
    SBGeoPoint2D start;
    SBGeoPoint2D accepted;
    SBGeoPoint2D probe;
    SBGeoPoint2D longer;
    RHUnk00613e90 landing;
    SBGeoPoint2D map;
    RHUnk00613e90 origin;
    RHUnk00564020 route;
    RHUnk00571160Position position;
    GetPosition(position);
    map.m_x = position.x;
    map.m_y = position.y;
    origin = m_c;
    start.m_x = destination.x;
    start.m_y = destination.y;
    unsigned short frame = (*(m_194 ? m_160 : m_15c))[animation];
    RHUnk00571160Position target = destination;
    RHUnk0057d490 *area = static_cast<RHUnk0057d490 *>(destination.area);
    if (displacement)
    {
        probe = start.Unk005fc190(*displacement);
        RHFastFindGrid *grid = g_unk0x6c0a9c;
        if (grid->Unk004f9170(start, probe, destination.layer, &bounds))
        {
            accepted = probe;
        }
        else
        {
            probe = start.Unk005fc190(0.5f * *displacement);
            if (grid->Unk004f9170(start, probe, destination.layer, &bounds))
            {
                longer = start.Unk005fc190(0.75f * *displacement);
                if (grid->Unk004f9170(start, longer, destination.layer, &bounds))
                    accepted = longer;
                else
                    accepted = probe;
            }
            else
            {
                probe = start.Unk005fc190(0.25f * *displacement);
                if (grid->Unk004f9170(start, probe, destination.layer, &bounds))
                    accepted = probe;
                else
                    accepted = start;
            }
        }
        if (area->FUN_0060c660(accepted))
        {
            target.x = accepted.m_x;
            target.y = accepted.m_y;
        }
    }
    RHBonusProjection *projection = area->FUN_0057d800(SBGeoPoint2D(target.x, target.y));
    landing.x = target.x;
    if (projection)
    {
        const RHUnk005df860 &plane = projection->FirstPlane();
        landing.z = (target.x * plane.m_4c + target.y * plane.m_50 + plane.m_54) /
                    (1.0f - plane.m_50);
        landing.y = target.y + landing.z;
    }
    else
    {
        landing.y = target.y;
        landing.z = 0.0f;
    }
    SetProjection(projection);
    unsigned short duration;
    switch (style)
    {
    case 0:
    {
        duration = 1;
        for (unsigned i = 0, frames = FUN_005bdcf0(frame) - 1; i < frames; ++i)
            duration += FUN_005bdbf0(frame, i) + 1;
        break;
    }
    case 1:
        duration = (unsigned short)(int)((origin.z - landing.z) * g_actorStepScale);
        m_190 = duration;
        break;
    default:
        duration = frame;
        break;
    }
    if (!duration)
        duration = 1;
    const RHUnk00613e90 &delta = landing.FUN_005df550(origin);
    float step = 1.0f / duration;
    m_8 = 2;
    m_60 = RHPositionInterface::Scaled(step, delta);
    m_54 = landing;
    m_8 = 0;
    m_e0 = target.layer;
    m_e4 = target.area;
}

#include "RHUnk00608f10.h"

// FUNCTION: GAME 0x005b9b60
unsigned char RHSprite::FUN_005b9b60(const SBGeoBoundingBox2D &view, float scale)
{
    SBGeoVector2D size;
    void *holder = ((RHUnk005b5e00 *)this)->FUN_005b5de0();
    float height = (float)FUN_005bdd70();
    size.m_x = (float)FUN_005bdd50();
    size.m_y = height;
    if (!((RHPositionInterface *)((char *)this + 4))->IsSpriteValid())
        ((RHPositionInterface *)((char *)this + 4))->ComputePositionSprite();
    SBGeoPoint2D &position = RHSpriteField<SBGeoPoint2D>(this, 0x1c);
#define FRAMEPOINT() (*(std::vector<RHUnkSpriteRow> *)holder)[m_184].m_positions[m_186]
    m_1a0.FUN_00609050(position.Unk005fc190(FRAMEPOINT()), position.Unk005fc190(FRAMEPOINT()).Unk005fc190(size));
#undef FRAMEPOINT
    return ((RHUnk00608f10 *)&view)->FUN_00608f10(&m_1a0);
}

// FUNCTION: GAME 0x005b9ce0
void RHSprite::FUN_005b9ce0()
{
    void *holder = ((RHUnk005b5e00 *)this)->FUN_005b5de0();
#define FRAMEPOINT() (*(std::vector<RHUnkSpriteRow> *)holder)[m_184].m_positions[m_186]
    m_1a0.FUN_00609050(RHSpriteField<SBGeoPoint2D>(this, 0x1c).Unk005fc190(FRAMEPOINT()), RHSpriteField<SBGeoPoint2D>(this, 0x1c).Unk005fc190(FRAMEPOINT()).Unk005fc190(SBGeoVector2D((float)FUN_005bdd50(), (float)FUN_005bdd70())));
#undef FRAMEPOINT
}

// FUNCTION: GAME 0x005b9e30
bool RHSprite::FUN_005b9e30(void *point, void *surface, bool includeKey)
{
    SBGeoBoundingBox2D bounds;
    SBGeoVector2D size;
    SBGeoPoint2D pixel;
    SBDrawViewport viewport;
    float height = (float)(FUN_005bdd70() - 1);
    size.m_x = (float)(FUN_005bdd50() - 1);
    size.m_y = height;
    SBGeoPoint2D &position = RHSpriteField<SBGeoPoint2D>(this, 0x1c);
    bounds.FUN_00609050(position.Unk005fc190(*FUN_005bdd90()),
        position.Unk005fc190(*FUN_005bdd90()).Unk005fc190(size));
    if (bounds.FUN_00608400(*(SBGeoPoint2D *)point) == true)
    {
        if (!((SBDrawManager *)m_1d8)->FUN_005e5a00((unsigned long)surface, viewport, 0))
            return false;
        if (m_193 == 1)
            ((RHFrameHolder *)m_1d0)->FUN_00504cd0(viewport, FUN_005bdbc0(m_184, m_186), 0);
        pixel = ((SBGeoPoint2D *)point)->Unk005fc110(bounds.m_p0);
        unsigned short color = *viewport[pixel];
        ((SBDrawManager *)m_1d8)->FUN_005e5ea0(viewport);
        if ((unsigned)color != (viewport.m_depth == 16 ? 0x7c0u : 0x3e0u))
            if (color != g_pEngine->FUN_004d2340(15) || includeKey)
                return true;
    }
    return false;
}

static __forceinline void RHSpriteSetVector(SBGeoVector2D &value, float x, float y)
{
    value.m_x = x;
    value.m_y = y;
}

// FUNCTION: GAME 0x005ba130
bool RHSprite::FUN_005ba130(const SBGeoBoundingBox2D &view, float scale, SBGeoBoundingBox2D &source, SBGeoBoundingBox2D &destination)
{
    SBGeoVector2D size;
    SBGeoVector2D offset;
    SBGeoPoint2D origin;
    SBGeoPoint2D previous;
    SBGeoPoint2D position;
    ((RHUnk005b5e00 *)this)->FUN_005b5de0();
    unsigned row = m_184;
    position = RHSpriteField<SBGeoPoint2D>(this, 0x1c).Unk005fc190(
        (*(std::vector<RHUnkSpriteRow> *)((RHUnk005b5e00 *)this)->FUN_005b5de0())[row].m_positions[m_186]);
    RHSpriteSetVector(size, (float)m_19a, (float)m_19c);
    origin = view.m_p0;
    destination.FUN_00609050(position, position.Unk005fc190(size));
    previous = destination.m_p0;
    ((RHMobileUnk00607da0 *)&destination)->FUN_00607da0((const RHMobileUnk00607da0 &)view.FUN_006092c0(destination));
    if (!destination.Unk00608f30())
        return false;
    offset = destination.m_p0.Unk005fc110(previous);
    if (scale == 0.5f)
    {
        int left = (int)(destination.m_p0.m_x - origin.m_x);
        int top = (int)(destination.m_p0.m_y - origin.m_y);
        int right = (int)(destination.m_p1.m_x - origin.m_x);
        int bottom = (int)(destination.m_p1.m_y - origin.m_y);
        int x = (int)floor(offset.m_x);
        int y = (int)floor(offset.m_y);
        if (left & 1)
        {
            ++left;
            ++x;
        }
        if (top & 1)
        {
            ++top;
            ++y;
        }
        if (!(right & 1))
            --right;
        if (!(bottom & 1))
            --bottom;
        destination.FUN_00609050(SBGeoPoint2D((float)(left >> 1), (float)(top >> 1)), SBGeoPoint2D((float)(right >> 1), (float)(bottom >> 1)));
        RHSpriteSetVector(offset, (float)x, (float)y);
        source.FUN_00609050(offset, SBGeoPoint2D((destination.m_p1.m_x - destination.m_p0.m_x) * 2.0f, (destination.m_p1.m_y - destination.m_p0.m_y) * 2.0f).Unk005fc190(offset));
    }
    else
    {
        source.FUN_00609050(offset, SBGeoPoint2D(destination.m_p1.m_x - destination.m_p0.m_x, destination.m_p1.m_y - destination.m_p0.m_y).Unk005fc190(offset));
        if (scale == 2.0f)
            destination.FUN_00609050(SBGeoPoint2D((destination.m_p0.GetX() - origin.m_x) * 2.0f, (destination.m_p0.GetY() - origin.m_y) * 2.0f), SBGeoPoint2D((destination.m_p1.GetX() - origin.m_x) * 2.0f, (destination.m_p1.GetY() - origin.m_y) * 2.0f));
        else
            destination.FUN_00609050(destination.m_p0.Unk005fc110(origin), destination.m_p1.Unk005fc110(origin));
    }
    return destination.FUN_006090a0() && source.FUN_006090a0();
}

static __forceinline void RHSpriteAddVectorCopy(SBGeoPoint2D &destination, const SBGeoVector2D &value)
{
    SBGeoVector2D expansion(value);
    destination.FUN_005fc1e0(expansion);
}

// FUNCTION: GAME 0x005ba6c0
bool RHSprite::FUN_005ba6c0(const SBGeoBoundingBox2D &view, float scale, SBGeoBoundingBox2D &source, SBGeoBoundingBox2D &destination, SBGeoVector2D &shift)
{
    SBGeoVector2D size;
    SBGeoVector2D offset;
    SBGeoPoint2D origin;
    SBGeoPoint2D previous;
    SBGeoPoint2D position;
    unsigned row = m_184;
    SBGeoVector2D *positions = (*(std::vector<RHUnkSpriteRow> *)((RHUnk005b5e00 *)this)->FUN_005b5de0())[row].m_positions.begin();
    position = RHSpriteField<SBGeoPoint2D>(this, 0x1c).FUN_005fc200(shift).Unk005fc190(positions[m_186]);
    RHSpriteSetVector(size, (float)m_19a, (float)m_19c);
    RHSpriteAddVectorCopy(size, (const SBGeoVector2D &)shift.Unk005fc190(SBGeoVector2D(3.0f, 0.0f)));
    origin = view.m_p0;
    destination.FUN_00609050(position, position.Unk005fc190(size));
    previous = destination.m_p0;
    ((RHMobileUnk00607da0 *)&destination)->FUN_00607da0((const RHMobileUnk00607da0 &)view.FUN_006092c0(destination));
    if (!destination.Unk00608f30())
        return false;
    offset = destination.m_p0.Unk005fc110(previous);
    if (scale == 0.5f)
    {
        int left = (int)(destination.m_p0.m_x - origin.m_x);
        int top = (int)(destination.m_p0.m_y - origin.m_y);
        int right = (int)(destination.m_p1.m_x - origin.m_x);
        int bottom = (int)(destination.m_p1.m_y - origin.m_y);
        int x = (int)floor(offset.m_x);
        int y = (int)floor(offset.m_y);
        if (left & 1)
        {
            ++left;
            ++x;
        }
        if (top & 1)
        {
            ++top;
            ++y;
        }
        if (!(right & 1))
            --right;
        if (!(bottom & 1))
            --bottom;
        destination.FUN_00609050(SBGeoPoint2D((float)(left >> 1), (float)(top >> 1)), SBGeoPoint2D((float)(right >> 1), (float)(bottom >> 1)));
        RHSpriteSetVector(offset, (float)x, (float)y);
        source.FUN_00609050(offset, SBGeoPoint2D((destination.m_p1.m_x - destination.m_p0.m_x) * 2.0f, (destination.m_p1.m_y - destination.m_p0.m_y) * 2.0f).Unk005fc190(offset));
    }
    else
    {
        source.FUN_00609050(offset, SBGeoPoint2D(destination.m_p1.m_x - destination.m_p0.m_x, destination.m_p1.m_y - destination.m_p0.m_y).Unk005fc190(offset));
        if (scale == 2.0f)
            destination.FUN_00609050(SBGeoPoint2D((destination.m_p0.GetX() - origin.m_x) * 2.0f, (destination.m_p0.GetY() - origin.m_y) * 2.0f), SBGeoPoint2D((destination.m_p1.GetX() - origin.m_x) * 2.0f, (destination.m_p1.GetY() - origin.m_y) * 2.0f));
        else
            destination.FUN_00609050(destination.m_p0.Unk005fc110(origin), destination.m_p1.Unk005fc110(origin));
    }
    return source.FUN_006090a0() && destination.FUN_006090a0();
}

template<class T>
static __forceinline void RHSpriteResize(std::vector<T> &values, unsigned count, const T &value)
{
    unsigned (std::vector<T>::*size)() const = &std::vector<T>::size;
    void (std::vector<T>::*insert)(T *, unsigned, const T &) = &std::vector<T>::insert;
    T *(std::vector<T>::*erase)(T *, T *) = &std::vector<T>::erase;
    if ((values.*size)() < count)
        (values.*insert)(values.end(), count - (values.*size)(), value);
    else if (count < (values.*size)())
        (values.*erase)(values.begin() + count, values.end());
}

template<class T>
static __forceinline void RHSpriteResizeDefault(std::vector<T> &values, unsigned short count)
{
    T value = T();
    unsigned (std::vector<T>::*size)() const = &std::vector<T>::size;
    void (std::vector<T>::*insert)(T *, unsigned, const T &) = &std::vector<T>::insert;
    T *(std::vector<T>::*erase)(T *, T *) = &std::vector<T>::erase;
    if ((values.*size)() < count)
        (values.*insert)(values.end(), count - (values.*size)(), value);
    else if (count < (values.*size)())
        (values.*erase)(values.begin() + count, values.end());
}

// FUNCTION: GAME 0x005bad10
bool RHSprite::FUN_005bad10(unsigned long first, unsigned short count, unsigned short rate, unsigned short sound, const void *offsets)
{
    m_154 = new std::vector<RHUnkSpriteRow>;
    m_19c = 0;
    m_19a = 0;
#define ROWS() (*m_154)
    RHSpriteResize(ROWS(), 1, RHUnkSpriteRow());
    RHSpriteResizeDefault(ROWS()[0].m_frames, count);
    RHSpriteResizeDefault(ROWS()[0].m_rates, count);
    RHSpriteResizeDefault(ROWS()[0].m_resources, count);
    RHSpriteResize(ROWS()[0].m_positions, count, SBGeoVector2D());
    RHSpriteResizeDefault(ROWS()[0].m_flags, count);
    ROWS()[0].m_00 = 0;
    SBGeoPoint2D &position = ROWS()[0].m_position;
    position.m_x = 0.0f;
    position.m_y = 0.0f;
    for (unsigned short i = 0; i < count; ++i)
    {
        if (RHSpriteField<RHFrameHolder *>(this, 0x1d0)->FUN_005046a0(first + i) > m_19a)
            m_19a = RHSpriteField<RHFrameHolder *>(this, 0x1d0)->FUN_005046a0(first + i);
        if (RHSpriteField<RHFrameHolder *>(this, 0x1d0)->FUN_005046c0(first + i) > m_19c)
            m_19c = RHSpriteField<RHFrameHolder *>(this, 0x1d0)->FUN_005046c0(first + i);
        ROWS()[0].m_frames[i] = rate;
        ROWS()[0].m_rates[i] = sound;
        ROWS()[0].m_resources[i] = first + i;
        ROWS()[0].m_positions[i] = (*(const std::vector<SBGeoVector2D> *)offsets)[i];
        ROWS()[0].m_flags[i] = 0;
    }
#undef ROWS
    return true;
}

// FUNCTION: GAME 0x005bb180
bool RHSprite::FUN_005bb180(unsigned short row, unsigned long first, unsigned short count, unsigned short rate, unsigned short sound, void *offsets)
{
#define ROWS() (*m_154)
    RHSpriteResize(ROWS()[row].m_frames, count, (unsigned short)0);
    RHSpriteResizeDefault(ROWS()[row].m_rates, count);
    RHSpriteResizeDefault(ROWS()[row].m_resources, count);
    RHSpriteResize(ROWS()[row].m_positions, count, SBGeoVector2D());
    RHSpriteResizeDefault(ROWS()[row].m_flags, count);
    ROWS()[row].m_00 = 0;
    SBGeoPoint2D &position = ROWS()[row].m_position;
    position.m_x = 0.0f;
    position.m_y = 0.0f;
    for (unsigned short i = 0; i < count; ++i)
    {
        if (RHSpriteField<RHFrameHolder *>(this, 0x1d0)->FUN_005046a0(first + i) > m_19a)
            m_19a = RHSpriteField<RHFrameHolder *>(this, 0x1d0)->FUN_005046a0(first + i);
        if (RHSpriteField<RHFrameHolder *>(this, 0x1d0)->FUN_005046c0(first + i) > m_19c)
            m_19c = RHSpriteField<RHFrameHolder *>(this, 0x1d0)->FUN_005046c0(first + i);
        ROWS()[row].m_frames.begin()[i] = rate;
        ROWS()[row].m_rates.begin()[i] = sound;
        ROWS()[row].m_resources.begin()[i] = first + i;
        ROWS()[row].m_positions.begin()[i] = ((const std::vector<SBGeoVector2D> *)offsets)->begin()[i];
        ROWS()[row].m_flags.begin()[i] = 0;
    }
#undef ROWS
    return true;
}

#include "RHUnk005bb520.h"

// FUNCTION: GAME 0x005bb520
SBGeoPoint2D RHUnk005bb520::FUN_005bb520()
{
    SBGeoPoint2D result;
    {
        const SBGeoVector2D &offset = SBGeoVector2D(*(SBGeoVector2D *)((RHUnk005b5e00 *)this)->Unk005bdd30(RHSpriteField<unsigned short>(this, 0x184)));
        result = RHSpriteField<SBGeoPoint2D>(this, 0x1c).Unk005fc190(offset);
    }
    return result;
}

// SIZE 0x64
struct RHSpriteFrameEntry
{
    undefined m_00[0x18]; // 0x00
    unsigned *first; // 0x18
    unsigned *last; // 0x1c
    undefined m_20[4]; // 0x20
    std::vector<unsigned short> durations; // 0x24
    undefined m_34[0x30]; // 0x34
};
DECOMP_SIZE_ASSERT(RHSpriteFrameEntry, 0x64)
DECOMP_STATIC_ASSERT(offsetof(RHSpriteFrameEntry, durations) == 0x24)
DECOMP_SIZE_ASSERT(std::vector<unsigned short>, 0x10)

// FUNCTION: GAME 0x005bb640
void RHSprite::FUN_005bb640(const SBDrawViewport &viewport, const SBGeoVector2D &size)
{
    unsigned key = g_pEngine->FUN_004d2340(15);
    unsigned short *row = viewport.m_pixels;
    unsigned long pitch = viewport.m_pitch / 2;
    unsigned short transparent = viewport.m_colorKey;
    m_1bc = (unsigned short)size.m_x;
    m_1be = 0;
    m_1b4[0] = (unsigned short)size.m_y;
    unsigned index = 2;
    unsigned short y = 0;
    if (size.m_y > 0.0f)
    {
        do
        {
            unsigned rowOffset = index++;
            unsigned first = index;
            bool state = false;
            unsigned short x = 0;
            if (size.m_x > 0.0f)
            {
                do
                {
                    unsigned short pixel = row[x];
                    if (state == false)
                    {
                        if (pixel != transparent && pixel != (unsigned short)key)
                        {
                            state = true;
                            if (index > first && m_1b4[index - 1] == (unsigned)x - 2)
                                --index;
                            else
                            {
                                m_1b4[index++] = x;
                                if (x < m_1bc)
                                    m_1bc = x;
                            }
                            goto active;
                        }
                    }
                    else if (state == true)
                    {
                    active:
                        if (pixel == transparent || pixel == (unsigned short)key)
                        {
                            state = false;
                            if (index > first && m_1b4[index - 1] == (unsigned)x - 1)
                                --index;
                            else
                            {
                                m_1b4[index++] = x - 1;
                                if ((int)((unsigned)x - 1) > (int)m_1be)
                                    m_1be = x - 1;
                            }
                        }
                    }
                } while ((float)++x < size.GetX());
            }
            if (state == 1)
                m_1b4[index++] = x;
            m_1b4[rowOffset] = index - rowOffset - 1;
            row += pitch;
        } while ((float)++y < size.GetY());
    }
    m_1b4[1] = index;
    m_1c0 = true;
}

void EmitRHSpriteEdgeMap(RHSprite &sprite, const SBDrawViewport &viewport, const SBGeoVector2D &size)
{
    sprite.FUN_005bb640(viewport, size);
}

// FUNCTION: GAME 0x005bb850
void RHSprite::FUN_005bb850(unsigned long surface, unsigned short color, unsigned long width,
    SBGeoVector2D &offset, unsigned long flags)
{
    SBDrawViewport viewport;
    m_1c0 = false;
    if (!((SBDrawManager *)m_1d8)->FUN_005e5a00(surface, viewport, 0))
        return;
    unsigned long pitch = viewport.m_pitch / 2;
    unsigned short *row = viewport.m_pixels;
    unsigned short height = m_1b4[0];
    unsigned index = 2;
    if (flags & 1)
    {
        unsigned long shift = 0;
        if (width > m_1bc)
        {
            offset.m_y = 0.0f;
            offset.m_x = (float)width;
            shift = width;
        }
        if (height > 0)
        {
            unsigned short pixelColor = color;
            unsigned rows = height;
            do
            {
                unsigned short count = m_1b4[index++];
                bool active = false;
                if (count > 0)
                {
                    unsigned spans = count;
                    do
                    {
                        unsigned short x = m_1b4[index++];
                        if (!active)
                        {
                            switch (width)
                            {
                            case 2:
                                row[(unsigned)x + (unsigned short)shift - 2] = pixelColor;
                                row[(unsigned)x + (unsigned short)shift - 1] = pixelColor;
                            }
                            active = true;
                        }
                        else
                        {
                            switch (width)
                            {
                            case 2:
                                row[(unsigned)x + (unsigned short)shift + 2] = pixelColor;
                                row[(unsigned)x + (unsigned short)shift + 1] = pixelColor;
                            }
                            active = false;
                        }
                    } while (--spans != 0);
                }
                row += pitch;
            } while (--rows != 0);
        }
    }
    ((SBDrawManager *)m_1d8)->FUN_005e5ea0(viewport);
}

void EmitRHSpriteEdgeDraw(RHSprite &sprite, SBGeoVector2D &offset)
{
    sprite.FUN_005bb850(0, 0, 2, offset, 1);
}

#include "RHEngineSpriteCalls.h"

// GLOBAL: GAME 0x00677f94
extern const float RHSpriteMaskByteScale = 0.125f;

// Parked: frame, temporary-result pointers and cached-list scheduling differ.
// STUB: GAME 0x005bba00
bool RHSprite::CreateTargetSprite(const RHspriteRenderingInfo &info)
{
    SBDrawViewport view;
    SBGeoBoundingBox2D bounds;
    if (!((SBDrawManager *)m_1d8)->FUN_005e5a00(info.m_surface, view, 0))
        return false;
    unsigned frame = FUN_005bdbc0(m_184, m_186 + (info.m_flags & 1));
    m_19a = ((RHFrameHolder *)m_1d0)->FUN_005046a0(frame);
    m_19c = ((RHFrameHolder *)m_1d0)->FUN_005046c0(frame);
    if (info.m_flags & 2)
        ((RHFrameHolder *)m_1d0)->FUN_00504eb0(view, frame, info.m_18);
    else if (info.m_flags & 8)
        ((RHFrameHolder *)m_1d0)->FUN_00504f70(view, frame, info.m_14, info.m_18);
    else
        ((RHFrameHolder *)m_1d0)->FUN_00504cd0(view, frame, info.m_18);
    m_192 = 1;
    m_193 = 0;
    if ((info.m_flags & 4) && frame != m_1b8)
    {
        if (!m_1b4)
            m_1b4 = (unsigned short *)operator new(view.m_height * 16);
        FUN_005bb640(view, SBGeoVector2D((float)m_19a, (float)m_19c));
        m_1b8 = frame;
    }
    if (info.m_masks == 1)
    {
        char allocator;
        RHFastFindUniqueList *masks = new RHFastFindUniqueList(allocator);
        switch (info.m_kind)
        {
        case 0:
            ((RHMobileUnk00607da0 *)&bounds)->FUN_00607da0((const RHMobileUnk00607da0 &)m_1a0);
            ((RHFastFindGrid *)m_1d4)->FUN_004ede00(*masks, RHSpriteField<unsigned short>(this, 0xde), bounds, &RHSpriteField<SBGeoPoint2D>(this, 0x24));
            break;
        case 1:
        case 2:
            ((RHMobileUnk00607da0 *)&bounds)->FUN_00607da0((const RHMobileUnk00607da0 &)m_1a0);
            ((RHFastFindGrid *)m_1d4)->FUN_004ee120(*masks, ((RHFastFindGrid *)m_1d4)->m_layerCount, bounds, &RHSpriteField<RHUnk00613e90>(this, 0x10), info.m_kind == 2);
            break;
        }
        unsigned short count = (unsigned short)masks->GetSize();
        if (count)
            m_193 = 1;
        if (info.m_05 == 1)
        {
            for (unsigned short index = 0; index < count; ++index)
            {
                const SBGeoPoint2D &offset = RHSpriteField<SBGeoPoint2D>(this, 0x1c).Unk005fc190(*FUN_005bdd90());
                ((RHSectorActorList *)masks)->Unk005c8e40(index);
                DrawMaskOverSprite(*(RHMask *)masks->m_current.node->value, view, offset, info.m_color);
            }
        }
        else
        {
            for (unsigned short index = 0; index < count; ++index)
            {
                const SBGeoPoint2D &offset = RHSpriteField<SBGeoPoint2D>(this, 0x1c).Unk005fc190(*FUN_005bdd90());
                masks->GoToSegment(index);
                DrawMaskOverSpriteHidden(*(RHMask *)masks->m_current.node->value, view, offset);
            }
        }
        delete masks;
    }
    ((SBDrawManager *)m_1d8)->FUN_005e5ea0(view);
    return true;
}

// FUNCTION: GAME 0x005bbf20
void RHSprite::DrawMaskOverSpriteHidden(RHMask &mask, SBDrawViewport &viewport, const SBGeoPoint2D &origin)
{
    short x = (short)(mask.m_box.m_p0.m_x - origin.m_x);
    short y = (short)(mask.m_box.m_p0.m_y - origin.m_y);
    unsigned short width = (unsigned short)(mask.m_box.m_p1.m_x - mask.m_box.m_p0.m_x);
    unsigned short height = (unsigned short)(mask.m_box.m_p1.m_y - mask.m_box.m_p0.m_y);
    unsigned short depth = viewport.m_depth;
    short skipX;
    short skipY;
    if (x <= 0)
    {
        skipX = -x;
        x = 0;
        if (skipX > width)
            return;
        if (width - skipX > m_19a)
            width = m_19a;
        else
            width -= skipX;
    }
    else
    {
        skipX = 0;
        if (x > m_19a)
            return;
        if (width > m_19a - x)
            width = m_19a - x;
    }
    if (y <= 0)
    {
        skipY = -y;
        y = 0;
        if (skipY >= height)
            return;
        if (height - skipY > m_19c)
            height = m_19c;
        else
            height -= skipY;
    }
    else
    {
        skipY = 0;
        if (y >= m_19c)
            return;
        if (height > m_19c - y)
            height = m_19c - y;
    }
    unsigned short pitch = viewport.m_pitch >> 1;
    unsigned short *line = (unsigned short *)viewport.m_pixels + pitch * y;
    unsigned short rowOffset = 0;
    unsigned short index = 0;
    for (; index < skipY; ++index)
        rowOffset += (unsigned short)mask.FUN_00524800(rowOffset) + 1;
    for (unsigned short row = y; row < y + height; ++row)
    {
        unsigned short position = 1;
        unsigned short blocks = 0;
        bool exhausted = false;
        bool stopped = false;
        unsigned char pixels;
        unsigned char remaining;
        char bit;
        bool repeated;
        do
        {
            pixels = mask.FUN_00524800(rowOffset + position);
            if (blocks > (mask.m_box.m_p1.m_x - mask.m_box.m_p0.m_x) * RHSpriteMaskByteScale)
            {
                exhausted = true;
                stopped = true;
            }
            if ((blocks + (pixels & 0x7f)) * 8 > skipX)
            {
                ++position;
                remaining = (pixels & 0x7f) - skipX / 8 + blocks;
                bit = 8 - skipX % 8;
                switch (pixels & 0x80)
                {
                case 0:
                    repeated = false;
                    position += skipX / 8 - blocks;
                    break;
                case 0x80:
                    repeated = true;
                    break;
                }
                break;
            }
            blocks += (unsigned char)(pixels & 0x7f);
            switch (pixels & 0x80)
            {
            case 0:
                position += (pixels + 1) & 0x7f;
                break;
            case 0x80:
                position += 2;
                break;
            }
        } while (!exhausted);
        pixels = mask.FUN_00524800(rowOffset + position);
        for (unsigned short column = x; column < x + width; ++column)
        {
            if (column + skipX > (mask.m_box.m_p1.m_x - mask.m_box.m_p0.m_x) + x)
                stopped = true;
            else if (!stopped)
            {
                --bit;
                if (pixels & (1 << (bit % 8)))
                {
                    switch (depth)
                    {
                    case 15:
                        line[column] = 0x3e0;
                        break;
                    case 16:
                        line[column] = 0x7c0;
                        break;
                    }
                }
                if (bit == 0)
                {
                    bit = 8;
                    --remaining;
                    if (remaining != 0)
                    {
                        if (!repeated)
                        {
                            ++position;
                            pixels = mask.FUN_00524800(rowOffset + position);
                        }
                    }
                    else
                    {
                        ++position;
                        pixels = mask.FUN_00524800(rowOffset + position);
                        remaining = pixels & 0x7f;
                        ++position;
                        switch (pixels & 0x80)
                        {
                        case 0:
                            repeated = false;
                            pixels = mask.FUN_00524800(rowOffset + position);
                            break;
                        case 0x80:
                            repeated = true;
                            pixels = mask.FUN_00524800(rowOffset + position);
                            break;
                        }
                    }
                }
            }
        }
        rowOffset += (unsigned short)mask.FUN_00524800(rowOffset) + 1;
        line += pitch;
    }
}

// FUNCTION: GAME 0x005bc3c0
void RHSprite::DrawMaskOverSprite(RHMask &mask, SBDrawViewport &viewport, const SBGeoPoint2D &origin, unsigned short color)
{
    unsigned short transparent = g_pEngine->FUN_004d2340(15);
    short x = (short)(mask.m_box.m_p0.m_x - origin.m_x);
    short y = (short)(mask.m_box.m_p0.m_y - origin.m_y);
    unsigned short width = (unsigned short)(mask.m_box.m_p1.m_x - mask.m_box.m_p0.m_x);
    unsigned short height = (unsigned short)(mask.m_box.m_p1.m_y - mask.m_box.m_p0.m_y);
    unsigned short depth = viewport.m_depth;
    short skipX;
    short skipY;
    if (x <= 0)
    {
        skipX = -x;
        x = 0;
        if (skipX > width)
            return;
        if (width - skipX > m_19a)
            width = m_19a;
        else
            width -= skipX;
    }
    else
    {
        skipX = 0;
        if (x > m_19a)
            return;
        if (width > m_19a - x)
            width = m_19a - x;
    }
    if (y <= 0)
    {
        skipY = -y;
        y = 0;
        if (skipY >= height)
            return;
        if (height - skipY > m_19c)
            height = m_19c;
        else
            height -= skipY;
    }
    else
    {
        skipY = 0;
        if (y >= m_19c)
            return;
        if (height > m_19c - y)
            height = m_19c - y;
    }
    unsigned short pitch = viewport.m_pitch >> 1;
    unsigned short *line = (unsigned short *)viewport.m_pixels + pitch * y;
    const unsigned short *readLine = line;
    unsigned short rowOffset = 0;
    unsigned short index = 0;
    for (; index < skipY; ++index)
        rowOffset += (unsigned short)mask.FUN_00524800(rowOffset) + 1;
    for (unsigned short row = y; row < y + height; ++row)
    {
        unsigned short position = 1;
        unsigned short blocks = 0;
        bool exhausted = false;
        bool stopped = false;
        unsigned char pixels;
        unsigned char remaining;
        char bit;
        bool repeated;
        do
        {
            pixels = mask.FUN_00524800(rowOffset + position);
            if (blocks > (mask.m_box.m_p1.m_x - mask.m_box.m_p0.m_x) * RHSpriteMaskByteScale)
            {
                exhausted = true;
                stopped = true;
            }
            if ((blocks + (pixels & 0x7f)) * 8 > skipX)
            {
                ++position;
                remaining = (pixels & 0x7f) - skipX / 8 + blocks;
                bit = 8 - skipX % 8;
                switch (pixels & 0x80)
                {
                case 0:
                    repeated = false;
                    position += skipX / 8 - blocks;
                    break;
                case 0x80:
                    repeated = true;
                    break;
                }
                break;
            }
            blocks += (unsigned char)(pixels & 0x7f);
            switch (pixels & 0x80)
            {
            case 0:
                position += (pixels + 1) & 0x7f;
                break;
            case 0x80:
                position += 2;
                break;
            }
        } while (!exhausted);
        pixels = mask.FUN_00524800(rowOffset + position);
        for (unsigned short column = x; column < x + width; ++column)
        {
            if (column + skipX > (mask.m_box.m_p1.m_x - mask.m_box.m_p0.m_x) + x)
                stopped = true;
            else if (!stopped)
            {
                --bit;
                if (pixels & (1 << (bit % 8)))
                {
                    switch (depth)
                    {
                    case 15:
                        {
                            unsigned short current = readLine[column];
                            unsigned short next = readLine[column + 1];
                            if (current == transparent)
                                current = 0x3e0;
                            if (next == transparent)
                                next = 0x3e0;
                            if (column < x + width - 1 && current != next && (next == 0x3e0 || current == 0x3e0))
                                line[column] = color;
                            else
                                line[column] = 0x3e0;
                        }
                        break;
                    case 16:
                        {
                            unsigned short current = readLine[column];
                            unsigned short next = readLine[column + 1];
                            if (current == transparent)
                                current = 0x7c0;
                            if (next == transparent)
                                next = 0x7c0;
                            if (column < x + width - 1 && current != next && (next == 0x7c0 || current == 0x7c0))
                                line[column] = color;
                            else
                                line[column] = 0x7c0;
                        }
                        break;
                    }
                }
                if (bit == 0)
                {
                    bit = 8;
                    --remaining;
                    if (remaining != 0)
                    {
                        if (!repeated)
                        {
                            ++position;
                            pixels = mask.FUN_00524800(rowOffset + position);
                        }
                    }
                    else
                    {
                        ++position;
                        pixels = mask.FUN_00524800(rowOffset + position);
                        remaining = pixels & 0x7f;
                        ++position;
                        switch (pixels & 0x80)
                        {
                        case 0:
                            repeated = false;
                            pixels = mask.FUN_00524800(rowOffset + position);
                            break;
                        case 0x80:
                            repeated = true;
                            pixels = mask.FUN_00524800(rowOffset + position);
                            break;
                        }
                    }
                }
            }
        }
        rowOffset += (unsigned short)mask.FUN_00524800(rowOffset) + 1;
        line += pitch;
        readLine += pitch;
    }
}

#include "RHSpriteScriptor.h"
#include <string.h>

static inline void RHSpriteAssignText(std::string &text, const std::string &value)
{
    typedef std::string &(std::string::*AssignText)(const std::string &, unsigned, unsigned);
    AssignText assign = &std::string::assign;
    (text.*assign)(value, 0, std::string::npos);
}

// FUNCTION: GAME 0x005bc920
void RHSprite::Unk005bc920(SBFile &file, int kind)
{
    SBGeoVector2D unused;
    RHUnkSpriteScriptInfo info;
    unsigned short length;
    char name[64];
    char profile[64];
    char alternateName[64];
    char alternateProfile[64];
    bool alternate;
    file.Access(&length, 2);
    file.Access(name, length);
    name[length] = 0;
    m_164.Assign(std::string(name));
    file.Access(&length, 2);
    file.Access(profile, length);
    profile[length] = 0;
    switch (kind)
    {
    case 0:
    case 3:
        file.Access(&alternate, 1);
        if (alternate == true)
        {
            file.Access(&length, 2);
            file.Access(alternateName, length);
            alternateName[length] = 0;
            RHSpriteAssignText(m_174, std::string(alternateName));
            file.Access(&length, 2);
            file.Access(alternateProfile, length);
            alternateProfile[length] = 0;
        }
        break;
    case 1:
        file.Access(&alternate, 1);
        alternate = true;
        strcpy(alternateName,
            // STRING: GAME 0x006b8a3c
            "blip00");
        strcat(alternateName, ".rhs");
        strcpy(alternateProfile,
            // STRING: GAME 0x006b8a2c
            "Blip 01");
        RHSpriteAssignText(m_174, std::string(alternateName));
        break;
    case 2:
        alternate = false;
        break;
    }
    info = RHSpriteScriptor::GetInstance()->LoadSpriteScript(
        (RHSpriteScriptor::RHframeKind)kind, std::string(name), std::string(profile));
    m_195 = false;
    m_19a = (int)info.m_position.GetX();
    m_19c = (int)info.m_position.GetY();
    m_154 = info.m_rows;
    m_15c = info.m_indices;
    m_80 = info.m_size;
    if (alternate == true)
    {
        info = RHSpriteScriptor::GetInstance()->LoadSpriteScript(
            (RHSpriteScriptor::RHframeKind)kind, std::string(alternateName), std::string(alternateProfile));
        if (m_19a < info.m_position.GetX())
            m_19a = (int)info.m_position.GetX();
        if (m_19a < info.m_position.GetY())
            m_19c = (int)info.m_position.GetY();
        m_154 = info.m_rows;
        m_15c = info.m_indices;
    }
    if (kind == 1)
        FUN_005bd8b0();
}

// FUNCTION: GAME 0x005bd050
void RHSprite::LoadFrameInfo(int kind, const std::string &name, const std::string &profile, bool alternate)
{
    SBGeoVector2D unused;
    RHUnk005f4fc0 file;
    RHUnkSpriteScriptInfo info;
    info = RHSpriteScriptor::GetInstance()->LoadSpriteScript(
        (RHSpriteScriptor::RHframeKind)kind, name, profile);
    m_195 = false;
    if (!alternate)
    {
        static_cast<std::string &>(m_164) = profile;
        m_154 = info.m_rows;
        m_15c = info.m_indices;
        m_80 = info.m_size;
    }
    else
    {
        m_174 = profile;
        m_158 = info.m_rows;
        m_160 = info.m_indices;
    }
    if (m_19a < info.m_position.GetX())
        m_19a = (int)info.m_position.GetX();
    if (m_19c < info.m_position.GetY())
        m_19c = (int)info.m_position.GetY();
    if (kind == 1)
    {
        LoadFrameInfo(0, "blip00",
            // STRING: GAME 0x006b8a44
            "Blip 00", true);
        FUN_005bd8b0();
    }
}

// FUNCTION: GAME 0x005bd3a0
bool RHSprite::FUN_005bd3a0(RHSprite &other)
{
    RHSpriteField<int>(this, 0x154) = RHSpriteField<int>(&other, 0x154);
    RHSpriteField<int>(this, 0x158) = RHSpriteField<int>(&other, 0x158);
    RHSpriteField<int>(this, 0x15c) = RHSpriteField<int>(&other, 0x15c);
    RHSpriteField<int>(this, 0x160) = RHSpriteField<int>(&other, 0x160);
    RHSpriteField<std::string>(this, 0x164) = RHSpriteField<std::string>(&other, 0x164);
    m_19a = other.m_19a;
    m_19c = other.m_19c;
    RHSpriteField<SBGeoVector2D>(this, 0x84) = RHSpriteField<SBGeoVector2D>(&other, 0x84);
    ((RHMobileUnk00607da0 *)&RHSpriteField<SBGeoBoundingBox2D>(this, 0x98))->FUN_00607da0(
        *(const RHMobileUnk00607da0 *)((RHPositionInterface *)((char *)&other + 4))->Unk0055fa10(RHSpriteField<int>(&other, 0x8c)));
    RHSpriteField<char>(this, 0x195) = 0;
    return true;
}

// SIZE 0x10
struct RHSpriteFrameVector
{
    undefined m_00[4]; // 0x00
    RHSpriteFrameEntry *first; // 0x04
    RHSpriteFrameEntry *last; // 0x08
    RHSpriteFrameEntry *end; // 0x0c
    unsigned size() const { return first == 0 ? 0 : last - first; }
};

// FUNCTION: GAME 0x005bd450
bool RHSprite::FUN_005bd450()
{
    RHSpriteFrameVector *frames = (RHSpriteFrameVector *)((RHUnk005b5e00 *)this)->FUN_005b5de0();
    if (RHSpriteField<void *>(this, 0x154) && frames->size() != 0)
    {
        for (unsigned *current = frames->first[((RHSprite *)this)->m_184].first;
             current != frames->first[((RHSprite *)this)->m_184].last; ++current)
            RHSpriteField<RHSpriteFrameCalls *>(this, 0x1d0)->FUN_00505940(*current);
    }
    return true;
}

// FUNCTION: GAME 0x005bd4e0
void RHEngineSpriteCalls::FUN_005bd4e0()
{
    RHSpriteFrameVector *frames = (RHSpriteFrameVector *)((RHUnk005b5e00 *)this)->FUN_005b5de0();
    if (frames->size() != 0)
    {
        for (unsigned *current = frames->first[((RHSprite *)this)->m_184].first;
             current != frames->first[((RHSprite *)this)->m_184].last; ++current)
            RHSpriteField<RHFrameHolder *>(this, 0x1d0)->FUN_005058a0(*current);
    }
}

// FUNCTION: GAME 0x005bd5b0
bool RHUnk005bd5b0::Unk(bool last)
{
    if (last)
    {
        unsigned short frame = ((RHSprite *)this)->FUN_005bdcf0(RHSpriteField<unsigned short>(this, 0x184)) - 1;
        RHSpriteField<unsigned short>(this, 0x188) = 0xffff;
        RHSpriteField<unsigned short>(this, 0x186) = frame;
        return true;
    }
    RHSpriteField<unsigned short>(this, 0x186) = 0;
    RHSpriteField<unsigned short>(this, 0x188) = 0xffff;
    return true;
}

// FUNCTION: GAME 0x005bd8b0
void RHSprite::FUN_005bd8b0()
{
    m_194 = !m_194;
    if (m_1dc != 0x11b)
    {
        void *holder = ((RHUnk005b5e00 *)this)->FUN_005b5de0();
        int animation = m_1dc;
        m_184 = ((RHSpriteFrameTable *)((RHUnk005b5e00 *)this)->Unk())->Frame(animation) + m_d4;
        RHSpriteFrameEntry &entry = (*(std::vector<RHSpriteFrameEntry> *)holder)[m_184];
        unsigned count = entry.durations.size();
        if (m_186 >= count)
            m_186 = 0;
    }
}

// FUNCTION: GAME 0x005bd940
int RHSprite::FUN_005bd940()
{
    return FUN_005bdd50() == 1 && FUN_005bdd70() == 1;
}

// FUNCTION: GAME 0x005bd970
SBGeoBoundingBox2D RHSprite::GetGlobalBoundingBox()
{
    SBGeoBoundingBox2D box;
    SBGeoPoint2D point;
    SBGeoVector2D size;
    unsigned count = ((RHSpriteFrameVector *)((RHUnk005b5e00 *)this)->FUN_005b5de0())->size();
    for (unsigned animation = 0; animation < count; ++animation)
    {
        unsigned frames = FUN_005bdcf0(animation);
        for (unsigned frame = 0; frame < frames; ++frame)
        {
            point = *FUN_005bdc80(animation, frame);
            box.Unk00607dc0(point);
            box.Unk00607dc0(point.Unk005fc190(SBGeoVector2D((float)FUN_005bdb40(animation, frame), (float)FUN_005bdb80(animation, frame))));
        }
    }
    return box;
}

// FUNCTION: GAME 0x005bdb40
unsigned short RHSprite::FUN_005bdb40(unsigned short animation, unsigned short frame)
{
    void *holder = ((RHUnk005b5e00 *)this)->FUN_005b5de0();
    undefined *entries = RHSpriteField<undefined *>(holder, 4);
    unsigned *table = RHSpriteField<unsigned *>(entries + animation * 0x64, 0x18);
    return ((RHFrameHolder *)RHSpriteField<RHFrameHolder *>(this, 0x1d0))->FUN_005046a0(table[frame]);
}

// FUNCTION: GAME 0x005bdb80
unsigned short RHSprite::FUN_005bdb80(unsigned short animation, unsigned short frame)
{
    void *holder = ((RHUnk005b5e00 *)this)->FUN_005b5de0();
    undefined *entries = RHSpriteField<undefined *>(holder, 4);
    unsigned *table = RHSpriteField<unsigned *>(entries + animation * 0x64, 0x18);
    return ((RHFrameHolder *)RHSpriteField<RHFrameHolder *>(this, 0x1d0))->FUN_005046c0(table[frame]);
}

// FUNCTION: GAME 0x005bdbc0
unsigned RHSprite::FUN_005bdbc0(unsigned short animation, unsigned short frame)
{
    void *holder = ((RHUnk005b5e00 *)this)->FUN_005b5de0();
    undefined *entries = RHSpriteField<undefined *>(holder, 4);
    return RHSpriteField<unsigned *>(entries + animation * 0x64, 0x18)[frame];
}

// FUNCTION: GAME 0x005bdbf0
unsigned short RHSprite::FUN_005bdbf0(unsigned short animation, unsigned short frame)
{
    void *holder = ((RHUnk005b5e00 *)this)->FUN_005b5de0();
    undefined *entries = RHSpriteField<undefined *>(holder, 4);
    return RHSpriteField<unsigned short *>(entries + animation * 0x64, 0x28)[frame];
}

// FUNCTION: GAME 0x005bdc20
short RHSprite::FUN_005bdc20(unsigned short animation, unsigned short frame)
{
    void *holder = ((RHUnk005b5e00 *)this)->FUN_005b5de0();
    undefined *entries = RHSpriteField<undefined *>(holder, 4);
    return RHSpriteField<short *>(entries + animation * 0x64, 0x38)[frame];
}

// FUNCTION: GAME 0x005bdc50
unsigned short RHSprite::FUN_005bdc50(unsigned short animation, unsigned short frame)
{
    void *holder = ((RHUnk005b5e00 *)this)->FUN_005b5de0();
    undefined *entries = RHSpriteField<undefined *>(holder, 4);
    return RHSpriteField<unsigned short *>(entries + animation * 0x64, 0x58)[frame];
}

// FUNCTION: GAME 0x005bdc80
const SBGeoPoint2D *RHSprite::FUN_005bdc80(unsigned short animation, unsigned short frame)
{
    void *holder = ((RHUnk005b5e00 *)this)->FUN_005b5de0();
    undefined *entries = RHSpriteField<undefined *>(holder, 4);
    return RHSpriteField<SBGeoPoint2D *>(entries + animation * 0x64, 0x48) + frame;
}

// FUNCTION: GAME 0x005bdcb0
float RHSprite::FUN_005bdcb0()
{
    void *holder = ((RHUnk005b5e00 *)this)->FUN_005b5de0();
    undefined *entries = RHSpriteField<undefined *>(holder, 4);
    return RHSpriteField<float>(entries + m_184 * 0x64, 0x4);
}

// FUNCTION: GAME 0x005bdcd0
unsigned short RHSprite::FUN_005bdcd0(unsigned short animation)
{
    void *holder = ((RHUnk005b5e00 *)this)->FUN_005b5de0();
    undefined *entries = RHSpriteField<undefined *>(holder, 4);
    return RHSpriteField<unsigned short>(entries + animation * 0x64, 0);
}

// FUNCTION: GAME 0x005bdcf0
unsigned short RHSprite::FUN_005bdcf0(unsigned short animation)
{
    void *holder = ((RHUnk005b5e00 *)this)->FUN_005b5de0();
    undefined *entries = RHSpriteField<undefined *>(holder, 4);
    RHSpriteFrameSpan &span = RHSpriteField<RHSpriteFrameSpan>(entries + animation * 0x64, 0x24);
    return span.m_4 == 0 ? 0 : span.m_8 - span.m_4;
}

// FUNCTION: GAME 0x005bdd50
unsigned short RHSprite::FUN_005bdd50()
{
    return FUN_005bdb40(m_184, m_186);
}

// FUNCTION: GAME 0x005bdd70
unsigned short RHSprite::FUN_005bdd70()
{
    return FUN_005bdb80(m_184, m_186);
}

// FUNCTION: GAME 0x005bdd90
const SBGeoPoint2D *RHSprite::FUN_005bdd90()
{
    return FUN_005bdc80(m_184, m_186);
}

// FUNCTION: GAME 0x005bddb0
unsigned short RHSprite::FUN_005bddb0(unsigned index)
{
    void *holder = ((RHUnk005b5e00 *)this)->FUN_005b5de0();
    unsigned short *table = RHSpriteField<unsigned short *>(((RHUnk005b5e00 *)this)->Unk(), 4);
    unsigned short animation = table[index];
    return *(unsigned short *)((char *)RHSpriteField<void *>(holder, 4) + animation * 0x64 + 0x10);
}

// FUNCTION: GAME 0x005bddf0
unsigned short RHSprite::FUN_005bddf0()
{
    void *holder = ((RHUnk005b5e00 *)this)->FUN_005b5de0();
    undefined *entries = RHSpriteField<undefined *>(holder, 4);
    undefined *span = entries + m_184 * 0x64 + 0x44;
    SBGeoPoint2D *first = RHSpriteField<SBGeoPoint2D *>(span, 4);
    unsigned short count = first == 0 ? 0 : RHSpriteField<SBGeoPoint2D *>(span, 8) - first;
    unsigned short maximum = 0;
    for (int index = 0; index < count; ++index)
    {
        if (FUN_005bdb40(m_184, index) > maximum)
            maximum = FUN_005bdb40(m_184, index);
    }
    return maximum;
}

// FUNCTION: GAME 0x005bde70
unsigned short RHSprite::FUN_005bde70()
{
    void *holder = ((RHUnk005b5e00 *)this)->FUN_005b5de0();
    undefined *entries = RHSpriteField<undefined *>(holder, 4);
    undefined *span = entries + m_184 * 0x64 + 0x44;
    SBGeoPoint2D *first = RHSpriteField<SBGeoPoint2D *>(span, 4);
    unsigned short count = first == 0 ? 0 : RHSpriteField<SBGeoPoint2D *>(span, 8) - first;
    unsigned short maximum = 0;
    for (int index = 0; index < count; ++index)
    {
        if (FUN_005bdb80(m_184, index) > maximum)
            maximum = FUN_005bdb80(m_184, index);
    }
    return maximum;
}

// FUNCTION: GAME 0x005bdf30
RHUnk005069a0 *RHSprite::FUN_005bdf30()
{
    void *holder = ((RHUnk005b5e00 *)this)->FUN_005b5de0();
    undefined *entries = RHSpriteField<undefined *>(holder, 4);
    unsigned *table = RHSpriteField<unsigned *>(entries + m_184 * 0x64, 0x18);
    return ((RHFrameHolder *)RHSpriteField<RHFrameHolder *>(this, 0x1d0))->FUN_00505170(
        table[m_186]);
}

// Duplicate of the annotated RHUnk00613e90 (float, float, float) constructor (0x005df4f0).
RHUnk005df4f0::RHUnk005df4f0(float x, float y, float z)
{
    m_0 = x;
    m_4 = y;
    m_8 = z;
}

// FUNCTION: GAME 0x005fc3c0
SBGeoVector2D::SBGeoVector2D(float x, float y) : SBGeoPoint2D(x, y)
{
}

void RHSprite::Emit(SBFile &file)
{
    ((RHEngineWidenedCalls *)this)->FUN_005b7f60(0);
    FUN_005b7fd0(1.0f, 0);
    FUN_005b8420();
    FUN_005b84b0(0);
    ((RHUnk005bb520 *)this)->FUN_005bb520();
    FUN_005bddf0();
    FUN_005bde70();
    FUN_0049b2c0();
    FUN_005b5e20();
    FUN_005b5e60();
    FUN_005b5ea0(file, 0);
    LoadFrameInfo(0, std::string(), std::string(), false);
    FUN_005b5ed0(file);
    LoadPositionInfoFromFile(file, 0);
    PerformAction(0, 0, 0, false);
    IsActionDone(0, 0);
    PerformFlight(0, 0, 0, 0, false);
    PerformMotion(0, 0, 0, 0, 0.0f, 0, false);
    ((RHSpriteEngineCalls *)g_pEngine)->FUN_004d9090();
    ((RHSpritePositionCalls *)this)->FUN_00563e90();
    ((RHSpritePositionCalls *)this)->FUN_00563ea0();
    FUN_005b9b60(m_1a0, 0.0f);
    FUN_005b9ce0();
    FUN_005b9e30(0, 0, false);
    FUN_005b73f0(0);
    FUN_005ba130(m_1a0, 0.0f, m_1a0, m_1a0);
    FUN_005ba6c0(m_1a0, 0.0f, m_1a0, m_1a0, *(SBGeoVector2D *)&m_1a0.m_p0);
    FUN_005bad10(0, 0, 0, 0, 0);
    FUN_005bb180(0, 0, 0, 0, 0, 0);
}

// STUB: GAME 0x004a96a0
void RHUnk004a96a0::FUN_004a96a0(void *surface, float scale, void *box, bool flag)
{
    RHspriteRenderingInfo info;
    SBGeoBoundingBox2D sourceBox;
    SBGeoBoundingBox2D targetBox;

    if (!RHSpriteField<char>(this, 0x12))
        return;

    if (RHSpriteField<int>(this, 0xac) == 0 &&
        RHSpriteField<float>(RHSpriteField<RHSprite *>(this, 0x50), 0x18) == 0.0f &&
        !((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0()[0x50])
        return;

    if (RHSpriteField<char>(this, 0xc8) && RHSpriteField<int>(this, 0xcc) != -1 &&
        (char)RHSpriteField<RHSprite *>(this, 0x50)->FUN_005bd940())
    {
        SBGeoVector2D origin(*(SBGeoVector2D *)((char *)RHSpriteField<RHSprite *>(this, 0x50) + 0x1c));
        SBGeoBoundingBox2D destBox = ((SBGeoBoundingBox2D *)((char *)this + 0xb4))->FUN_006090d0(origin);
        RHSpriteField<SBDrawManager *>(this, 0x60)->FUN_005e6440(
            RHSpriteField<unsigned long>(this, 0xcc),
            (const SBGeoBoundingBox2D *)((char *)this + 0xb4),
            (unsigned long)RHSpriteField<unsigned long>(g_pEngine, 0x48c4),
            &destBox, 0);
        RHSpriteField<char>(this, 0xc8) = 0;
        return;
    }
    else if (RHSpriteField<RHSprite *>(this, 0x50)->FUN_005b9b60(*(const SBGeoBoundingBox2D *)box, scale))
    {
        info.m_surface = RHSpriteField<unsigned long>(this, 0x54);
        RHSpriteField<char>(&info, 0x09) = 1;
        RHSpriteField<RHSprite *>(this, 0x50)->CreateTargetSprite(info);
        if (RHSpriteField<RHSprite *>(this, 0x50)->FUN_005ba130(*(const SBGeoBoundingBox2D *)box, 1.0f, sourceBox, targetBox))
        {
            targetBox.Translate(*(const SBGeoVector2D *)box);
            RHSpriteField<char>(this, 0xc8) = 1;
            if (RHSpriteField<int>(this, 0xa8) == 1 && RHSpriteField<char>(this, 0x8e) == 1)
            {
                RHSpriteField<SBDrawManager *>(this, 0x60)->BlitAlphaKeying(
                    RHSpriteField<unsigned long>(this, 0x54), &sourceBox, (unsigned long)surface, &targetBox,
                    RHSpriteField<unsigned short>(this, 0x90),
                    *(unsigned short *)((char *)RHSpriteField<void *>(this, 0x68) + 0x48), 1);
            }
            else
            {
                RHSpriteField<SBDrawManager *>(this, 0x60)->FUN_005e6440(
                    RHSpriteField<unsigned long>(this, 0x54), &sourceBox, (unsigned long)surface, &targetBox, 1);
            }
        }
    }
}
