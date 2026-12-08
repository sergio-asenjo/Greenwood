#include "SBNullstr.h"
#include "SBGeoBoundingBox2DCore.h"
extern float g_unk0x006774e4;
extern float g_unk0x00677564;
#include "RHArtificialMalignity.h"
#include "RHArtificialIntelligenceActor.h"
#include "RHElementActorNPC.h"
#include "RHElementObject.h"
#include "RHOrderCore.h"
#include "RHElementActorSoldierCore.h"
#include "RHElementActorHumanCore.h"
#include "RHHumanEngineActorArray.h"
#include "RHArtificialIntelligenceActorCalls.h"
#include "RHHumanWeaponCalls.h"
#include "RHUnk0060bd40.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#include "RHSectorBuilding.h"
#include "RHPositionInterfaceCore.h"
#include "RHSpriteCore.h"
#include "RHEngine.h"
#include "RHActorProfiles.h"
#include "RHSword.h"
#include "RHBow.h"
#include <math.h>
#include "RHSequenceManager.h"
#include "RHSequenceElementGeneric.h"
#include "RHSequenceGenericConstruction.h"
#include "RHSequenceConstructionCalls.h"
#include "SBListCursor.h"
#include "RHElementActorCivilianCore.h"
#include "RHUnk0042fde0.h"


class RHUnk6c1040;
extern RHUnk6c1040 *g_unk0x6c1040;

DECOMP_SIZE_ASSERT(SBGeoPoint2D, 0x08)
DECOMP_SIZE_ASSERT(RHUnk005fc3b0, 0x08)
DECOMP_SIZE_ASSERT(RHUnk00613e90, 0x0c)
DECOMP_SIZE_ASSERT(RHMalignityPosition, 0x10)
DECOMP_SIZE_ASSERT(RHMalignityArray, 0x0c)
DECOMP_SIZE_ASSERT(RHMalignityNode, 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHSeekPoint, m_position) == 0x04)
DECOMP_STATIC_ASSERT(offsetof(RHSeekPoint, m_14) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHSeekPoint, m_38) == 0x38)
DECOMP_STATIC_ASSERT(offsetof(RHSeekPoint, m_39) == 0x39)
DECOMP_STATIC_ASSERT(offsetof(RHSeekPoint, m_searchDistance) == 0x3c)
DECOMP_SIZE_ASSERT(RHMalignityList, 0x18)
DECOMP_SIZE_ASSERT(RHSectorActorList, 0x24)
DECOMP_SIZE_ASSERT(SBGeoBoundingBox2D, 0x14)
DECOMP_SIZE_ASSERT(RHSeekPoint, 0x40)
DECOMP_SIZE_ASSERT(RHMalignityMessage, 0x14)
DECOMP_SIZE_ASSERT(RHMalignityMessageNode, 0x1c)
DECOMP_SIZE_ASSERT(RHMobileUnk006100e0, 0x10)
DECOMP_SIZE_ASSERT(RHMalignitySegment, 0x10)
DECOMP_SIZE_ASSERT(RHMalignityQueryList, 0x24)
DECOMP_SIZE_ASSERT(RHArtificialIntelligence, 0x38c)
DECOMP_SIZE_ASSERT(RHMalignityTargetList, 0x24)
DECOMP_SIZE_ASSERT(RHArtificialMalignity, 0x6e4)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorHuman, m_260) == 0x260)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorNPC, m_4dc) == 0x4dc)
DECOMP_STATIC_ASSERT(offsetof(RHHumanList, count) == 0x08)
DECOMP_STATIC_ASSERT(offsetof(RHMalignityList, m_head) == 0x04)
DECOMP_STATIC_ASSERT(offsetof(RHMalignityList, m_count) == 0x08)
DECOMP_STATIC_ASSERT(offsetof(RHMalignityList, m_dirty) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHElement, m_50) == 0x50)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_2c) == 0x2c)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_50) == 0x50)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_54) == 0x54)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_78) == 0x78)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_9c) == 0x9c)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_d0) == 0xd0)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_d0.cursor) == 0xdc)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_d0.dirty) == 0xe0)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_d0.index) == 0xe4)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_f4) == 0xf4)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_f8) == 0xf8)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_seekIndices) == 0x110)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_seekIndices.cursor) == 0x11c)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_seekIndices.dirty) == 0x120)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_194) == 0x194)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_174Position) == 0x174)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_reactionAction) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_reactionFlags) == 0x134)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_selectedPosition) == 0x13c)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_selectedHeading) == 0x14c)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_hasSelectedPosition) == 0x14e)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_protectedArcher) == 0x224)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_shieldBearer) == 0x228)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_formationHeading) == 0x22c)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_soldierProfile) == 0x334)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_soldierProfileIndex) == 0x2dc)
DECOMP_STATIC_ASSERT(offsetof(RHSoldierProfile, m_58) == 0x58)
DECOMP_STATIC_ASSERT(sizeof(SBList<RHElement *>) == 0x24)
DECOMP_STATIC_ASSERT(offsetof(SBList<RHElement *>, m_current) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(SBList<RHElement *>, m_dirty) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(SBList<RHElement *>, m_index) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_1b8) == 0x1b8)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_1dc) == 0x1dc)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_200) == 0x200)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_230) == 0x230)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_254) == 0x254)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_stimulus) == 0x2b0)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_288) == 0x288)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_294) == 0x294)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_2a4) == 0x2a4)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_targets) == 0x2e4)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_30c) == 0x30c)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_forcedBattleDecision) == 0x32c)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_company) == 0x338)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_33c) == 0x33c)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_340) == 0x340)

typedef std::list<void *> RHMalignityPointerStorage;
typedef std::list<unsigned short> RHMalignityIndexStorage;
typedef SBListCursor<RHMalignityPointerStorage> RHMalignityPointerCursor;
typedef SBList<RHSeekPoint *> RHMalignityWaypointCursor;
typedef std::list<RHMalignityPosition> RHMalignityPositionStorage;
typedef SBListCursorStorage<RHMalignityPositionStorage> RHMalignityPositionCursor;

DECOMP_SIZE_ASSERT(RHMalignityPointerCursor, 0x18)
DECOMP_SIZE_ASSERT(RHMalignityWaypointCursor, 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_seekOrigin) == 0xfc)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_currentSeekPoint) == 0x10c)
DECOMP_SIZE_ASSERT(RHMalignityPositionCursor, 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHMalignityPointerCursor, m_current) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHMalignityPointerCursor, m_dirty) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHMalignityPointerCursor, m_index) == 0x14)

// GLOBAL: GAME 0x006c0754
bool g_unk0x006c0754 = false;

// GLOBAL: GAME 0x006c0788
bool g_unk0x006c0788 = false;

// GLOBAL: GAME 0x006c08a4
unsigned *g_unk0x006c08a4 = 0;




#define M(type, offset) RHMalignityField<type>(this, offset)
#define B(type, offset) RHMalignityField<type>(&Base(), offset)

extern unsigned short g_unk0x006c07e2;

// SYNTHETIC: GAME 0x0044ec30
// ?V04@RHArtificialMalignity@@$4PPPPPPPM@A@AEXH@Z

// SYNTHETIC: GAME 0x0044ecb0
// ??_GRHArtificialMalignity@@UAEPAXI@Z

void RHArtificialMalignity::DisplayCharacterAttributes(SBDrawManager *, unsigned short &)
{
}

void RHArtificialMalignity::DisplayBattleInfo(SBDrawManager *, unsigned short &)
{
}

template<> __forceinline void SBList<RHSeekPoint *>::GoTo(int index)
{
    reinterpret_cast<RHProfileListCursor *>(this)->GoTo(index);
}

// GLOBAL: GAME 0x0067754c
// RHArtificialMalignity::`vbtable'

namespace std
{
    template <>
    inline list<unsigned short>::list(const std::allocator<unsigned short> &source) : allocator(source)
    {
        _Head = reinterpret_cast<_Nodeptr>(reinterpret_cast<RHUnk0046eb30 *>(this)->Unk0059f720(0, 0));
        _Size = 0;
    }

    template <>
    inline list<RHMalignityPosition>::list(const std::allocator<RHMalignityPosition> &source) : allocator(source)
    {
        _Head = reinterpret_cast<_Nodeptr>(reinterpret_cast<RHScriptPositionList *>(this)->Unk004242b0(0, 0));
        _Size = 0;
    }
}

RHArtificialMalignity::AmbushStatusStorage::AmbushStatusStorage(const AmbushStatusStorage &source)
    : m_allocator(source.m_allocator), m_first(0), m_last(0), m_end(0)
{
    *this = source;
}

RHArtificialMalignity::AmbushStatusStorage &
RHArtificialMalignity::AmbushStatusStorage::operator=(const AmbushStatusStorage &source)
{
    if (this == &source)
        return *this;
    unsigned count = source.m_first ? source.m_last - source.m_first : 0;
    unsigned capacity = m_first ? m_end - m_first : 0;
    if (count > capacity)
    {
        RHambushPointStatus *storage = m_allocator.allocate(count, 0);
        std::uninitialized_copy(source.m_first, source.m_last, storage);
        m_allocator.deallocate(m_first, capacity);
        m_first = storage;
        m_end = storage + count;
        m_last = m_end;
    }
    else
    {
        const RHambushPointStatus *next = source.m_first;
        RHambushPointStatus *out = m_first;
        while (out != m_last && next != source.m_last)
            *out++ = *next++;
        while (next != source.m_last)
            m_allocator.construct(out++, *next++);
        m_last = out;
    }
    return *this;
}

// FUNCTION: GAME 0x00424540
RHArtificialMalignity::RHArtificialMalignity()
{
    RHArtificialIntelligence::m_0c = 1;
    M(unsigned char, 0x08) = 0;
    M(int, 0x04) = 0;
    M(unsigned char, 0x09) = 0;
    RHArtificialIntelligence::m_20 = 4;
    M(unsigned short, 0x10) = 0;
    M(unsigned short, 0x12) = 0;
    M(unsigned short, 0x14) = 0;
    m_f4 = 0;
    m_f8 = 0;
    M(int, 0x10c) = 0;
    M(unsigned char, 0x50) = 1;
    M(int, 0x20) = 0;
    M(int, 0x104) = 0;
    M(unsigned char, 0xcd) = 0;
    M(unsigned char, 0x330) = 1;
    M(int, 0x32c) = 0;
    M(unsigned short, 0x338) = 0;
    M(unsigned char, 0x18c) = 0;
    m_33c = 0;
    m_340 = 0;
    M(unsigned char, 0x344) = 0;
    M(unsigned char, 0x345) = 0;
    M(unsigned char, 0x346) = 0;
    M(unsigned char, 0x138) = 0;
    M(unsigned short, 0x134) = 0;
    M(int, 0x144) = 0;
    M(int, 0x17c) = 0;
    M(int, 0x348) = 0;
    M(int, 0x34c) = 0;
    M(int, 0x224) = 0;
    M(int, 0x228) = 0;
    M(unsigned char, 0x22e) = 0;
    M(unsigned char, 0x22f) = 0;
    M(int, 0x0c) = 0;
    M(int, 0x334) = 0;
    M(int, 0x278) = 0;
    M(int, 0x27c) = 0;
    M(unsigned char, 0x351) = 0;
    M(unsigned char, 0x285) = 0;
    M(int, 0x29c) = 0;
    M(int, 0x288) = 0;
    M(int, 0x28c) = 0;
    M(int, 0x290) = 0;
    M(unsigned short, 0x2a4) = 0;
    M(int, 0x2a8) = 0;
    M(int, 0x2ac) = 0;
    ++g_unk0x006c07e2;
}

// STUB: GAME 0x004248d0
RHArtificialMalignity::~RHArtificialMalignity()
{
    delete m_f4;
    delete m_f8;
}

// FUNCTION: GAME 0x00424bc0
bool RHArtificialMalignity::V24(RHMalignityStimulus *stimulus)
{
    RHMalignityStimulus unusedStimulus;
    unsigned event = stimulus->m_20;
    Unk00422b70(0, event);
    if (!AcceptStimulus(*stimulus))
    {
        FinishStimulus();
        return true;
    }
    FUN_00438f80(*stimulus);
    bool handled = false;
    switch (event)
    {
    case 0x03: case 0x05: case 0x07: case 0x13: case 0x26: case 0x28: case 0x29: case 0x34:
    case 0x3b: case 0x3c: case 0x3d: case 0x3e: case 0x3f: case 0x40: case 0x44: case 0x45:
        handled = ThinkExpectedEvent(*stimulus);
        break;
    case 0x01: case 0x04: case 0x06: case 0x0b: case 0x0d: case 0x10: case 0x11: case 0x12:
    case 0x14: case 0x18: case 0x19: case 0x1b: case 0x1e: case 0x1f: case 0x21: case 0x22:
    case 0x23: case 0x24: case 0x2a: case 0x2b: case 0x2c: case 0x2d: case 0x30: case 0x38:
    case 0x39: case 0x3a: case 0x41: case 0x42: case 0x43:
        handled = ThinkUnexpectedEvent(*stimulus);
        break;
    case 0x00: case 0x02: case 0x08: case 0x09: case 0x0a: case 0x0c: case 0x0e: case 0x0f:
    case 0x17: case 0x1c: case 0x20: case 0x27: case 0x2e: case 0x2f: case 0x33: case 0x35:
    case 0x36: case 0x37: case 0x46:
        handled = ThinkAlertingEvent(*stimulus);
        break;
    case 0x15:
        V00(0);
        break;
    default:
        break;
    }
    FinishStimulus();
    return handled;
}

struct RHMalignityCursor
{
    RHMalignityNode *node;
    RHMalignityCursor(RHMalignityNode *value) : node(value) {}
};


struct RHMalignityCachedList : public RHMalignityList
{
    RHMalignityCursor Begin() { return RHMalignityCursor(m_head->next); }
    RHMalignityCursor End() { return RHMalignityCursor(m_head); }
    RHMalignityCursor &SetCursor(RHMalignityCursor position)
    {
        *(RHMalignityCursor *)&m_current = position;
        return *(RHMalignityCursor *)&m_current;
    }
    void Seek(int wanted)
    {
        int count = m_count;
        if (m_dirty)
        {
            if (wanted <= (count + 1) / 2)
            {
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)SetCursor(Begin()), wanted, category);
            }
            else
            {
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)SetCursor(End()), wanted - count, category);
            }
            m_dirty = false;
            m_index = wanted;
        }
        else
        {
            int previous = m_index;
            if (wanted != previous)
            {
                if (wanted < previous)
                {
                    if (wanted < (previous + 1) / 2)
                    {
                        std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)(*(RHMalignityCursor *)&m_current = RHMalignityCursor((RHMalignityNode *)((RHUnk0046eb30 *)this)->FUN_0046eb80().node)), wanted, category);
                    }
                    else
                    {
                        std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)m_current, wanted - previous, category);
                    }
                }
                else
                {
                    if (wanted < (previous + count) / 2)
                    {
                        std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)m_current, wanted - previous, category);
                    }
                    else
                    {
                        std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)SetCursor(End()), wanted - count, category);
                    }
                }
                m_index = wanted;
            }
        }
    }
};

// FUNCTION: GAME 0x0048c8e0
unsigned char RHElementActorNPC::FUN_0048c8e0(void *actor, unsigned mode)
{
    RHMalignityCachedList &list = RHMalignityField<RHMalignityCachedList>(this, 0x504 + mode * 0x34);
    unsigned count = list.m_count;
    for (unsigned index = 0; (unsigned short)index < (unsigned short)count; ++index)
    {
        list.Seek((unsigned short)index);
        if (((RHMalignityMessageNode *)list.m_current)->value.actor == actor)
            return 1;
    }
    return 0;
}

inline void RHMalignityList::Clear()
{
    RHMalignityNode *head = m_head;
    RHMalignityNode *it = head->next;
    while (it != head)
    {
        RHMalignityNode *node = it;
        it = it->next;
        FUN_0048f170(node);
        node->previous->next = node->next;
        node->next->previous = node->previous;
        ((RHMalignityNodeValue *)&node->value)->FUN_0040eab0(0);
        delete node;
        --m_count;
    }
    m_dirty = true;
}

// FUNCTION: GAME 0x0040cc20
SBGeoPoint2D RHArtificialIntelligence::FUN_0040cc20(void *actor)
{
    return FUN_0040cbf0(FUN_004165e0(actor, true));
}

inline bool RHMalignityBit(unsigned value, int bit)
{
    return (value >> bit) & 1;
}

inline RHMalignityPosition RHMalignityPositionOf(void *object)
{
    RHMalignityPosition position;
    position.x = RHMalignityField<float>(object, 0x20);
    position.y = RHMalignityField<float>(object, 0x24);
    position.area = RHMalignityField<void *>(object, 0x10);
    position.layer = RHMalignityField<unsigned short>(object, 0x16);
    return position;
}

#include "RHGate.h"

// FUNCTION: GAME 0x00414320
const SBGeoPoint2D &RHUnk0051a5e0::FUN_00414320() const
{
    return m_18;
}

// FUNCTION: GAME 0x00414330
void *RHMalignityUnk00414330::FUN_00414330(void *destination)
{
    *(RHMalignityPosition *)destination = *(RHMalignityPosition *)((char *)this + 4);
    return destination;
}

void EmitRHMalignityUnk00414330(RHMalignityUnk00414330 *a)
{
    a->FUN_00414330(0);
}

// FUNCTION: GAME 0x00414360
RHUnk00613e90 FUN_00414360(const RHMalignityPosition &position, bool mode)
{
    SBGeoPoint2D point;
    RHUnk00613e90 result;
    point.m_x = position.x;
    point.m_y = position.y;
    void *projection = 0;
    void *area = position.area;
    if (area && RHMalignityBit(RHMalignityField<unsigned>(area, 0x30), 1) &&
        (RHMalignityField<unsigned char>(area, 0x30) & 1))
    {
        if (!RHMalignityBit(RHMalignityField<unsigned>(area, 0x30), 13))
            projection = ((RHUnk0057d490 *)area)->FUN_0057d800(point);
        else
        {
            RHMalignityList &list = RHMalignityField<RHMalignityList>(area, 0x5c);
            int count = list.m_count;
            void *found = 0;
            for (unsigned short index = 0; index < (unsigned short)count; ++index)
            {
                ((RHSectorActorList *)&list)->Unk005c8e40(index);
                void *candidate = list.m_current->value;
                RHMalignityPosition location = RHMalignityPositionOf(candidate);
                bool close = FUN_0040ec20(location, position).FUN_005fc700(1.0f) < 20.0f;
                if (close)
                {
                    found = candidate;
                    break;
                }
            }
            if (found)
            {
                RHUnk0057d490 *owner = RHMalignityField<RHUnk0057d490 *>(found, 0x0c);
                projection = owner->FUN_0057d800(RHMalignityField<SBGeoPoint2D>(found, 0x18));
            }
        }
    }
    float height;
    if (!projection)
        height = 0.0f;
    else
        height = (RHMalignityField<float>(projection, 0xf4) * position.x +
                  RHMalignityField<float>(projection, 0xf8) * position.y +
                  RHMalignityField<float>(projection, 0xfc)) /
                 (1.0f - RHMalignityField<float>(projection, 0xf8));
    result.x = position.x;
    result.y = position.y + height;
    result.z = height;
    return result;
}

// FUNCTION: GAME 0x004165e0
RHMalignityPosition RHArtificialIntelligence::FUN_004165e0(void *actor, bool mounted)
{
    RHUnk00571160Position position;
    if (mounted && (RHMalignityField<unsigned char>(actor, 4) & 3) == 0 && (char)((RHElementActor *)actor)->FUN_0046e960())
    {
        void *mount = RHMalignityField<void *>(actor, 0x130);
        if (RHMalignityField<short>(mount, 0x90) != 0)
        {
            RHMalignityPosition seat;
            seat.x = RHMalignityField<float>(RHMalignityField<void *>(mount, 0x7c), 0x20);
            seat.y = RHMalignityField<float>(RHMalignityField<void *>(mount, 0x7c), 0x24);
            seat.layer = RHMalignityField<unsigned short>(RHMalignityField<void *>(mount, 0x7c), 0x16);
            seat.area = RHMalignityField<void *>(RHMalignityField<void *>(mount, 0x7c), 0x10);
            return seat;
        }
        RHMalignityPosition seat;
        seat.x = RHMalignityField<float>(RHMalignityField<void *>(mount, 0x7c), 0x18);
        seat.y = RHMalignityField<float>(RHMalignityField<void *>(mount, 0x7c), 0x1c);
        seat.layer = RHMalignityField<unsigned short>(RHMalignityField<void *>(mount, 0x7c), 0x14);
        seat.area = RHMalignityField<void *>(RHMalignityField<void *>(mount, 0x7c), 0xc);
        return seat;
    }
    if ((RHMalignityField<int>(actor, 4) & 0xf) == 0xc && RHMalignityField<int>(RHMalignityField<void *>(actor, 0x50), 0x8c) == 0x10)
        ((RHPositionInterface *)((char *)RHMalignityField<void *>(RHMalignityField<void *>(actor, 0x254), 0x50) + 4))->GetPosition(position);
    else
        ((RHPositionInterface *)((char *)RHMalignityField<void *>(actor, 0x50) + 4))->GetPosition(position);
    if (position.layer < 0)
        position.layer = 0;
    return *(RHMalignityPosition *)&position;
}

// FUNCTION: GAME 0x00419e10
bool RHArtificialIntelligence::FUN_00419e10(void *actor)
{
    int first = ((RHMalignityActorCalls *)m_actor)->V130();
    int second = ((RHMalignityActorCalls *)actor)->V130();
    return first == second;
}

// FUNCTION: GAME 0x0041a2e0
bool RHArtificialIntelligence::FUN_0041a2e0()
{
    int value = m_14;
    if (value == 0x5a || value == 0x7b)
        return true;
    return false;
}

void EmitRHMalignityUnk0041a2e0(RHArtificialIntelligence *a)
{
    a->FUN_0041a2e0();
}

// FUNCTION: GAME 0x0041a300
void RHArtificialIntelligence::FUN_0041a300(void *actor)
{
    RHMalignityList &list = RHMalignityField<RHMalignityList>(m_actor, 0x5d4);
    list.Clear();
    RHMalignityField<void *>(this, 0x1fc) = actor;
    if (actor)
        m_npcActor->FUN_0048c700(actor, 4);
    else
    {
        RHMalignityField<unsigned short>(this, 0xaa) = 0;
        RHMalignityField<RHMalignityList>(m_actor, 0x5d4).Clear();
    }
}

// FUNCTION: GAME 0x0041ab30
void RHArtificialIntelligence::FUN_0041ab30()
{
    RHMalignityList &first = RHMalignityField<RHMalignityList>(this, 0x2b4);
    ((RHAIUnk0044e8b0 *)&first)->FUN_0044e8b0(RHMalignityIterator(first.m_head->next), RHMalignityIterator(first.m_head));
    first.m_dirty = true;
    RHMalignityList &second = RHMalignityField<RHMalignityList>(this, 0x2d8);
    ((RHAIUnk0044e8b0 *)&second)->FUN_0044e8b0(RHMalignityIterator(second.m_head->next), RHMalignityIterator(second.m_head));
    second.m_dirty = true;
    RHMalignityList &third = RHMalignityField<RHMalignityList>(this, 0x2fc);
    int count = RHMalignityField<RHMalignityList>(this, 0x320).m_count;
    ((RHAIUnk0044e8b0 *)&third)->FUN_0044e8b0(RHMalignityIterator(third.m_head->next), RHMalignityIterator(third.m_head));
    third.m_dirty = true;
    for (unsigned short index = 0; index < (unsigned short)count; ++index)
    {
        RHMalignityList &indices = RHMalignityField<RHMalignityList>(this, 0x320);
        ((RHSectorActorList *)&indices)->Unk005c8e40(index);
        unsigned short actorIndex = *(unsigned short *)&indices.m_current->value;
        void *value = RHMalignityField<void **>(g_pEngine, 0x4d4c)[actorIndex];
        RHMalignityNode *head = third.m_head;
        RHMalignityNode *previous = head->previous;
        RHMalignityNode *node = (RHMalignityNode *)operator new(12);
        node->next = head ? head : node;
        node->previous = previous ? previous : node;
        head->previous = node;
        node->previous->next = node;
        new (&node->value) void *(value);
        ++third.m_count;
        third.m_dirty = true;
    }
}

// Parked: frame is eight bytes too large; push_back still names a placeholder entity.
// STUB: GAME 0x0041ac50
void RHArtificialIntelligence::Unk0041ac50()
{
    RHArtificialIntelligence &base = *(RHArtificialIntelligence *)this;
    SBGeoPoint2D origin;
    SBGeoPoint2D firstPoint;
    SBGeoPoint2D secondPoint;
    unsigned short accepted = 0;
    RHMalignityList &first = RHMalignityField<RHMalignityList>(this, 0x2b4);
    RHAIUnk0044e8b0 &firstCalls = *(RHAIUnk0044e8b0 *)&first;
    firstCalls.FUN_0044e8b0(((RHUnk0046eb30 *)&first)->FUN_0046eb80(), RHScriptIter((RHScriptNode *)first.m_head));
    first.m_dirty = true;
    RHMalignityList &second = RHMalignityField<RHMalignityList>(this, 0x2d8);
    RHAIUnk0044e8b0 &secondCalls = *(RHAIUnk0044e8b0 *)&second;
    secondCalls.FUN_0044e8b0(((RHUnk0046eb30 *)&second)->FUN_0046eb80(), RHScriptIter((RHScriptNode *)second.m_head));
    second.m_dirty = true;
    RHMalignityList &third = RHMalignityField<RHMalignityList>(this, 0x2fc);
    unsigned short count = third.m_count;
    if (count == 0)
        return;
    for (unsigned short index = 0; index < count; ++index)
    {
        ((RHSectorActorList *)&third)->Unk005c8e40(index);
        void *actor = third.m_current->value;
        float score = base.FUN_0041a010(actor);
        RHMalignityField<float>(actor, 0x204) = score;
        void *actorAI = (char *)actor + (*(int **)RHMalignityField<void *>(actor, 0x49c))[1];
        if (base.m_npcActor->FUN_0048a130(actor) &&
            RHMalignityField<int>(actorAI, 0x4a8) == 1 &&
            ((unsigned char)(RHMalignityField<unsigned>(actor, 4) & 31) == 4 ||
             ((RHMalignityActorCalls *)actor)->V11c()))
        {
            unsigned short insert;
            for (insert = 0; insert < accepted; ++insert)
            {
                ((RHSectorActorList *)&first)->Unk005c8e40(insert);
                if (!(score > RHMalignityField<float>(first.m_current->value, 0x204)))
                    break;
            }
            if (insert == first.m_count)
                firstCalls.FUN_0045a440(actor);
            else
            {
                ((RHSectorActorList *)&first)->Unk005c8e40(insert);
                firstCalls.FUN_00424410(RHMalignityIterator(first.m_current), actor);
            }
            first.m_dirty = true;
            ++accepted;
            RHMalignityField<void *>(actorAI, 0x74c) = base.m_actor;
        }
        else if (!((RHMalignityActorCalls *)actor)->V48())
        {
            secondCalls.FUN_00424410(RHMalignityIterator(second.m_head), actor);
            second.m_dirty = true;
        }
    }
    origin = base.FUN_0040cc20(base.m_actor);
    for (int pair = 0; pair < accepted - 1; pair += 2)
    {
        ((RHSectorActorList *)&first)->Unk005c8e40(pair);
        firstPoint = base.FUN_0040cc20(first.m_current->value);
        ((RHSectorActorList *)&first)->Unk005c8e40(pair + 1);
        secondPoint = base.FUN_0040cc20(first.m_current->value);
        bool swap = ((RHUnk005fc3b0 *)&secondPoint.Unk005fc110(origin))->FUN_005fc680(
            *(RHUnk005fc3b0 *)&firstPoint.Unk005fc110(origin), 1.0f) < 0.0f;
        if (swap)
        {
            ((RHSectorActorList *)&first)->Unk005c8e40(pair);
            void **value = &first.m_current->value;
            ((RHSectorActorList *)&first)->Unk005c8e40(pair + 1);
            void *saved = first.m_current->value;
            first.m_current->value = *value;
            int size = first.m_count;
            std::bidirectional_iterator_tag category;
            if (first.m_dirty)
            {
                if (pair <= (size + 1) / 2)
                {
                    first.m_current = first.m_head->next;
                    FUN_005c9010((RHUnk005c9010Iterator &)first.m_current, pair, category);
                }
                else
                {
                    first.m_current = first.m_head;
                    FUN_005c9010((RHUnk005c9010Iterator &)first.m_current, pair - size, category);
                }
                first.m_dirty = false;
            }
            else if (pair != first.m_index)
            {
                int previous = first.m_index;
                if (pair < previous)
                {
                    if (pair < (previous + 1) / 2)
                    {
                        first.m_current = first.m_head->next;
                        FUN_005c9010((RHUnk005c9010Iterator &)first.m_current, pair, category);
                    }
                    else
                        FUN_005c9010((RHUnk005c9010Iterator &)first.m_current, pair - previous, category);
                }
                else if (pair < (previous + size) / 2)
                    FUN_005c9010((RHUnk005c9010Iterator &)first.m_current, pair - previous, category);
                else
                {
                    first.m_current = first.m_head;
                    FUN_005c9010((RHUnk005c9010Iterator &)first.m_current, pair - size, category);
                }
            }
            first.m_index = pair;
            first.m_current->value = saved;
        }
    }
}

extern char g_unk0x6c0691;
extern RHElementActor *g_unk0x6c100c;

// STUB: GAME 0x00434e20
void RHArtificialMalignity::V10(int state, int substate)
{
    bool attentive = M(bool, 0x346);
    Unk00422b70(2, substate);
    m_98 = false;
    if (m_0c == 5 && state != 5)
        FUN_00447030(0);
    if (!M(bool, 0x22f) && m_0a != 0xffff && state != 1)
    {
        M(bool, 0x22f) = true;
        m_npcActor->Intelligence(m_npcActor->AIBaseOffsetsRef()[1])->m_30.Unk00550f60(m_0a);
        m_hasWaypoints = true;
    }

    RHElementActorNPC *actor = m_npcActor;
    if (RHMalignityField<unsigned char>(actor, 0x100) && g_unk0x6c0691 && m_14 != substate)
    {
        RHElementActor *saved = g_unk0x6c100c;
        g_unk0x6c100c = actor;
        switch (state)
        {
        case 0:
            actor = m_npcActor;
            actor->FilterAIEvent(actor, 0x64);
            break;
        case 1:
            actor = m_npcActor;
            actor->FilterAIEvent(actor, 0x65);
            break;
        case 2:
            actor = m_npcActor;
            actor->FilterAIEvent(actor, 0x66);
            break;
        case 3:
            actor = m_npcActor;
            actor->FilterAIEvent(actor, 0x67);
            break;
        case 4:
            m_npcActor->FilterAIEvent(m_80, 0x68);
            break;
        case 5:
            m_npcActor->FilterAIEvent(m_80, 0x69);
            break;
        case 6:
            m_npcActor->FilterAIEvent(m_80, 0x6a);
            break;
        }
        g_unk0x6c100c = saved;
    }
    if (m_0c == 0 && state != 0)
        m_npcActor->FUN_00486f30(1);
    if (M(void *, 0x224) && substate != 0xb7 && (substate < 0xbb || substate > 0xbc))
        FUN_00447420(0);
    if (M(void *, 0x228))
    {
        switch (substate)
        {
        case 0xb0: case 0xb1: case 0xb2: case 0xb3: case 0xb4: case 0xb9: case 0xba:
            break;
        default:
            FUN_00447490(0);
        }
    }
    if (m_33c || m_340)
    {
        switch (substate)
        {
        case 0xa0: case 0xa1: case 0xa2: case 0xac: case 0xad: case 0xec:
        case 0xb7: case 0xbb: case 0xbc:
            break;
        default:
            ((RHMalignityActorCalls *)m_npcActor)->V148(0);
            ((RHMalignityActorCalls *)m_npcActor)->V14c(0);
        }
    }
    if (M(void *, 0x278) || M(void *, 0x27c))
    {
        switch (substate)
        {
        case 0x9e: case 0x9f: case 0xb0: case 0xb1: case 0xb2: case 0xb3: case 0xb4:
        case 0xc6: case 0xc7: case 0xc8: case 0xc9: case 0xca:
            break;
        default:
            FUN_0044b810(0);
            FUN_0044b840(0);
        }
    }
    if (m_0c == 3 && state != 3)
    {
        RHNPCDetectableList &list = m_npcActor->m_detectables[5];
        list.clear();
        list.m_dirty = true;
        M(void *, 0x0c) = 0;
    }
    m_0c = state;
    m_14 = substate;

    RHElementActorSoldier *soldier = static_cast<RHElementActorSoldier *>(m_npcActor);
    int music = state;
    switch (state)
    {
    case 0: case 1:
        soldier->SetAttentiveMode(attentive, false);
        music = 0;
        break;
    case 2:
        switch (substate)
        {
        case 0x1d: case 0x29: case 0x2a: case 0x2b: case 0x2c: case 0x2d:
        case 0x2e: case 0x2f: case 0x30: case 0x31: case 0x32: case 0x33: case 0x34: case 0x43:
            soldier->SetAttentiveMode(true, false);
            music = 1;
            break;
        case 0x3a:
            soldier->SetAttentiveMode(attentive, false);
            music = 0;
            break;
        default:
            soldier->SetAttentiveMode(attentive, false);
            music = 1;
        }
        break;
    case 3: case 6:
        switch (substate)
        {
        case 0x5b: case 0x5c: case 0x5d: case 0x5e: case 0x5f: case 0x6c:
        case 0x85: case 0x86: case 0x87: case 0x88: case 0xf5:
            soldier->SetAttentiveMode(attentive, true);
            break;
        case 0x84: case 0xf8:
            soldier->SetAttentiveMode(attentive, false);
            break;
        case 0xfc:
            break;
        default:
            soldier->SetAttentiveMode(true, false);
        }
        music = 1;
        break;
    case 4:
        if ((substate >= 0xbf && substate <= 0xc0) || substate == 0xc3)
            soldier->SetAttentiveMode(false, false);
        else
            soldier->SetAttentiveMode(true, false);
        music = 2;
        break;
    case 5:
        soldier->SetAttentiveMode(true, false);
        music = 1;
        break;
    }
    SetMusicState(music, 0);
}

// STUB: GAME 0x00435530
void RHArtificialMalignity::V00(int flags)
{
    RHNPCDetectableList &detected = m_npcActor->m_detectables[5];
    detected.clear();
    detected.m_dirty = true;
    M(void *, 0x0c) = 0;
    FUN_0044d6a0();
    m_npcActor->FUN_00487aa0(0);
    m_2a4 = 0;

    if ((m_reactionFlags & 0x10) && m_reactionTarget && !(flags & 2))
    {
        V10(3, 0x5e);
        SetReactionState(0);
        FUN_00412cf0(m_174Position, 0x28, 1);
        if (!m_16c[1])
        {
            Unk00416710(20);
            return;
        }
        m_16c[1] = 0;
    }
    if ((m_reactionFlags & 8) && !(flags & 2))
    {
        m_reactionFlags = 0;
        if (FUN_0043c960(m_seekOrigin, 0))
            return;
    }

    m_171[1] = 0;
    m_reactionFlags = 0;
    m_aa = 0;
    M(bool, 0x22e) = false;
    m_reactionTarget = 0;
    m_reactionAction = M(unsigned short, 0x12);
    if ((unsigned short)m_npcActor->m_detectables[4].size() && m_1fc)
    {
        SBList<void *> &list = reinterpret_cast<SBList<void *> &>(m_2c);
        if (list.FindForward(m_1fc) == -1)
        {
            RHAIUnk0044e8b0 &calls = reinterpret_cast<RHAIUnk0044e8b0 &>(m_2c);
            calls.FUN_00424410(RHMalignityIterator((RHMalignityNode *)m_2c.end()._Mynode()), m_1fc);
            m_2c.dirty = true;
        }
        FUN_0041a300(0);
    }
    if (m_14 >= 0x29 && m_14 <= 0x34 && FUN_00438cb0(7, false) && !(flags & 2))
    {
        if (!m_8c || !FUN_0044b120(FUN_004165e0(m_8c, true)))
        {
            FUN_004459b0();
            if (!m_8c)
                m_8c = FUN_00445d40();
            if (m_8c)
            {
                V10(2, 0x2a);
                FUN_00412cf0(FUN_004165e0(m_8c, true), 20, 0x200);
                Unk00416710(5);
                return;
            }
        }
    }

    if (m_294.area)
    {
        if ((int)m_2b4.size() > 0)
        {
            V10(1, 0xf0);
            Unk00412240(reinterpret_cast<const RHUnk00571160Position &>(m_294), 0, 1.0f);
            m_294.area = 0;
            return;
        }
        m_294.area = 0;
    }

    if ((int)reinterpret_cast<RHMalignityPointerStorage &>(m_1b8).size() > 0 && !(flags & 2))
    {
        SBList<void *> &pending = reinterpret_cast<SBList<void *> &>(m_1b8);
        pending.SeekForRemoval(0, false);
        m_8c = static_cast<RHElement *>(*pending.m_current);
        m_1f8 = static_cast<RHElementObject *>(m_8c);
        pending.pop_front();
        pending.m_dirty = true;
        V10(2, 0x36);
        FUN_00412cf0(FUN_004165e0(m_8c, true), 20, 0x200);
        m_294 = FUN_004165e0(m_npcActor, true);
        Unk00416710(1);
    }
    else
    {
        Unk0041ac50();
        FUN_00411a00(flags);
    }
}

// STUB: GAME 0x00435c80
void RHArtificialMalignity::V14()
{
    SBGeoBoundingBox2D bounds;
    std::string first, second, third;
    RHMalignityActorCalls *actor = (RHMalignityActorCalls *)m_npcActor;
    unsigned posture = actor->Vcc();
    M(unsigned char, 0x2e1) = (unsigned char)posture;
    M(unsigned char, 0x2e0) = (unsigned char)posture;
    if (RHMalignityField<void *>(m_npcActor, 0x258) && ((RHMalignityActorCalls *)m_npcActor)->V130() == 0 &&
        RHMalignityField<unsigned char>(g_pEngine, 0x4aa8) && !((RHMalignityActorCalls *)m_npcActor)->Vf4())
        ((RHMalignityActorCalls *)m_npcActor)->Vec(1, 3);

    M(unsigned short, 0x136) = 50;
    RHMalignityField<unsigned short>(m_npcActor, 0x4d0) = m_npcActor->m_50->m_d4;
    ((RHMalignityActorCalls *)m_npcActor)->FUN_0048ebe0();
    FUN_0041ab30();
    Unk0041ac50();

    unsigned short count = RHMalignityField<RHMalignityArray>(g_pEngine, 0x48d8).size();
    for (unsigned i = 0; i < count; ++i)
    {
        void *other = RHMalignityField<RHMalignityArray>(g_pEngine, 0x48d8).m_first[i];
        unsigned flags = RHMalignityField<unsigned>(other, 4);
        if ((flags & 7) == 4 && !FUN_00419e10(other) &&
            (RHMalignityField<unsigned>(other, 4) & 31) != 4)
            m_npcActor->FUN_0048c700(other, false);
    }

    actor = (RHMalignityActorCalls *)m_npcActor;
    switch (actor->V130())
    {
    case 0:
        g_unk0x006c0754 = true;
        break;
    case 1:
        g_unk0x006c0788 = true;
        if (!((RHMalignityActorCalls *)m_npcActor)->Vf8())
        {
            ((RHMalignityActorCalls *)m_npcActor)->Vd4(
                FUN_00438710(((RHMalignityActorCalls *)m_npcActor)->Vcc(), 0.5f, 1.5f, 10000), false, false);
        }
        break;
    }

    bool activatePath = InitState() && !m_1c4 && !(m_174 > 0);
    const SBGeoBoundingBox2D &moveBox = m_npcActor->m_50->GetMoveBoxMap();
    if ((unsigned char)moveBox.FUN_00608f10(&g_unk0x6c0a9c->m_box))
    {
        {
            SBGeoVector2D offset(m_npcActor->m_50->m_20);
            bounds.FUN_00607da0(m_npcActor->m_50->Box().FUN_006090d0(offset));
        }
        RHSprite &sprite = *m_npcActor->m_50;
        if (g_unk0x6c0a9c->FUN_004f5e50(bounds, sprite.m_20, sprite.Layer()))
        {
            reinterpret_cast<RHPositionInterface &>(m_npcActor->m_50->m_0).SetPoint(bounds.FUN_00608f40());
            reinterpret_cast<RHBonusInfoBase &>(m_npcActor->m_50->m_0).FUN_0055f290();
        }
        else
        {
            ((RHMalignityEngineCalls *)g_pEngine)->FUN_004da8d0(bounds);
            const RHSprite &blocked = *m_npcActor->m_50;
            SBAssert(0, "P:\\Robin Hood\\RHartificialmalignity.cpp", 0x268e,
                     // STRING: GAME 0x006ab60c
                     "NPC at position (%u, %u) stuck in obstacle, unable to find a good position for him.",
                     (unsigned short)blocked.m_20.m_x, (unsigned short)blocked.m_20.m_y);
        }
    }
    m_npcActor->FUN_0048d050();
    m_npcActor->m_30.Unk00550f60(m_08);
    if (m_npcActor->m_30.GetWaypointCount() > 0)
    {
        RHElementActorNPC *pathActor = m_npcActor;
        if (!pathActor->m_30.TestIfPathIsFine(pathActor))
            m_npcActor->m_30.Unk00550f60(0xffff);
    }
    if (m_npcActor->m_30.GetWaypointCount() > 0)
    {
        m_hasWaypoints = true;
        m_1c = m_14;
        if (activatePath)
        {
            V10(1, 13);
            V00(0);
        }
    }
    else
        m_hasWaypoints = false;

    m_308 = true;
    AmbushPointStatuses &array = m_30c;
    array.Destroy();
    array.m_changed = true;
    unsigned tacticalCount = g_unk0x006c0718.size();
    if ((unsigned short)tacticalCount > 0)
    {
        tacticalCount = (unsigned short)tacticalCount;
        do
        {
            const RHambushPointStatus empty = AmbushPointStatusZero;
            array.InsertLast(empty);
        } while (--tacticalCount);
    }
    m_1c8 = *g_unk0x006c08a4;
}

// FUNCTION: GAME 0x00438600
unsigned short RHArtificialMalignity::FUN_00438600()
{
    return FUN_00438710(m_soldierProfile->m_32, 0.5f, 2.0f, 100);
}

// FUNCTION: GAME 0x00438620
void RHArtificialMalignity::FUN_00438620(unsigned short value)
{
    float scale = 1.0f;
    if (((RHMalignityActorCalls *)VirtualBase().m_actor)->V130() == 0 &&
        RHMalignityField<bool>(g_pEngine, 0x4aa8) && !((RHMalignityActorCalls *)VirtualBase().m_actor)->Vf4())
    {
        ((RHArtificialIntelligence *)&VirtualBase())->Unk00416710(3);
        return;
    }
    if (((RHMalignityActorCalls *)VirtualBase().m_actor)->V130() == 1)
    {
        switch (RHMalignityField<int>(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0(), 0x1c))
        {
        case 0:
        case 2:
            scale = 2.0f;
            break;
        }
    }
    ((RHArtificialIntelligence *)&VirtualBase())->Unk00416710(
        (unsigned)(value * ((100 - RHMalignityField<unsigned short>(M(void *, 0x334), 0x32)) * 0.01f) * scale + 1.0f));
}

// FUNCTION: GAME 0x00438710
unsigned short RHArtificialMalignity::FUN_00438710(unsigned short value, float low, float high, unsigned short maximum)
{
    if (((RHMalignityActorCalls *)VirtualBase().m_actor)->V130() == 1)
    {
        switch (RHMalignityField<int>(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0(), 0x1c))
        {
        case 0:
            return (unsigned short)__min(maximum, value * low);
        case 2:
            return (unsigned short)__min(maximum, value * high);
        }
    }
    return value;
}

// FUNCTION: GAME 0x004387e0
void RHArtificialMalignity::V1c()
{
    SBGeoPoint2D position;
    RHUnk00613e90 origin;
    unsigned short busy = 0;
    if (FUN_00438600() <= 30)
        return;
    switch (m_14)
    {
    case 0x49:
    {
        busy = 0;
        unsigned short count = (unsigned short)g_unk0x006c0718.size();
        for (unsigned short index = 0; index < count; ++index)
            if (m_30c[index] == AmbushPointStatusOne)
                ++busy;
    }
    case 0x4c:
    case 0x4d:
    {
    position = RHMalignityField<SBGeoPoint2D>(m_npcActor->m_actorInfo, 0x24);
    RHBonusInfo *info = m_npcActor->m_actorInfo;
    unsigned short layer = RHMalignityField<unsigned short>(info, 0xde);
    void *area = RHMalignityField<void *>(info, 0xe0);
    unsigned short count = (unsigned short)g_unk0x006c0718.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        RHUnk00521550 *point = g_unk0x006c0718[index];
        bool inside = area == point->m_c && layer == point->m_10 && point->m_20.FUN_00608400(position);
        switch (m_30c[index])
        {
        case 0:
            if (inside)
            {
                m_npcActor->FUN_00478c20(origin, 0);
                if (g_unk0x6c0a9c->FUN_004eff80(origin, RHMalignityField<RHUnk00613e90>(point, 0x14), 2))
                    m_30c[index] = AmbushPointStatusTwo;
                else
                    m_30c[index] = AmbushPointStatusOne;
                m_308 = false;
            }
            break;
        case 1:
            if (inside)
            {
                m_npcActor->FUN_00478c20(origin, 0);
                if (g_unk0x6c0a9c->FUN_004eff80(origin, RHMalignityField<RHUnk00613e90>(point, 0x14), 2))
                {
                    CheckAmbushPoint(g_unk0x006c0718[index], busy > 1);
                    m_30c[index] = AmbushPointStatusTwo;
                }
            }
            else
                m_30c[index] = AmbushPointStatusZero;
            break;
        case 2:
            if (!inside)
                m_30c[index] = AmbushPointStatusZero;
            break;
        }
    }
        break;
    }
    default:
        if (!m_308)
        {
            unsigned short count = (unsigned short)g_unk0x006c0718.size();
            for (unsigned short index = 0; index < count; ++index)
                m_30c[index] = AmbushPointStatusZero;
            m_308 = true;
        }
        break;
    }
}

// FUNCTION: GAME 0x00438aa0
void RHArtificialMalignity::CheckAmbushPoint(RHUnk00521550 *point, bool mode)
{
    RHMalignityPosition position = RHMalignityField<RHMalignityPosition>(point, 4);
    bool side = ((RHUnk005fc3b0 &)((RHElementActor *)VirtualBase().m_actor)->FUN_004135b0()).FUN_005fc680(
        (RHUnk005fc3b0 &)FUN_0040ec20(position, VirtualBase().FUN_004165e0(VirtualBase().m_actor, true)), 1.0f) > 0.0f;
    if (side)
    {
        if (RHMalignityField<int>(&VirtualBase(), 0x14) == 0x4c)
        {
            VirtualBase().V10(3, 0x4e);
            VirtualBase().V04(2);
            return;
        }
        if (!mode)
        {
            VirtualBase().V10(3, 0x4e);
            VirtualBase().V04(1);
            return;
        }
        VirtualBase().V10(3, 0x4d);
        VirtualBase().Unk00416710(3);
    }
    else
    {
        if (RHMalignityField<int>(&VirtualBase(), 0x14) == 0x4d)
        {
            VirtualBase().V10(3, 0x4e);
            VirtualBase().V04(2);
            return;
        }
        if (!mode)
        {
            VirtualBase().V10(3, 0x4e);
            VirtualBase().V04(0);
            return;
        }
        VirtualBase().V10(3, 0x4c);
        VirtualBase().Unk00416710(3);
    }
}

// Parked: register allocation and branch scheduling remain non-exact.
// STUB: GAME 0x00439080
void RHArtificialMalignity::V40(unsigned short actor, unsigned short delay, unsigned short waypoint)
{
    SBGeoPoint2D first;
    SBGeoPoint2D second;
    RHUnk005fc3b0 vector;

    if (actor >= (unsigned short)RHMalignityField<RHMalignityArray>(g_pEngine, 0x4d48).size())
    {
        SBAssert(1,
                 // STRING: GAME 0x006ab5e4
                 "P:\\Robin Hood\\RHartificialmalignity.cpp", 11220,
                 // STRING: GAME 0x006ab868
                 "Waypoint command 'CheckFor' at (%u, %u): Illegal ID for guy to check.",
                 (unsigned short)FUN_0040cc20(m_actor).m_x,
                 (unsigned short)FUN_0040cc20(m_actor).m_y);
    }

    void *other = RHMalignityField<RHMalignityArray>(g_pEngine, 0x4d48).m_first[actor];
    if (!other || (unsigned char)(RHMalignityField<unsigned>(other, 4) & 15) != 4)
    {
        SBAssert(1, "P:\\Robin Hood\\RHartificialmalignity.cpp", 11228,
                 // STRING: GAME 0x006ab828
                 "Waypoint command 'CheckFor' at (%u, %u): Can only check NPCs!",
                 (unsigned short)FUN_0040cc20(m_actor).m_x,
                 (unsigned short)FUN_0040cc20(m_actor).m_y);
    }
    FUN_0041a300(other);
    if (m_1fc == m_actor)
    {
        SBAssert(1, "P:\\Robin Hood\\RHartificialmalignity.cpp", 11237,
                 // STRING: GAME 0x006ab7ec
                 "CheckFor at (%u, %u) applied on yourself? Funny idea... ",
                 (unsigned short)FUN_0040cc20(m_actor).m_x,
                 (unsigned short)FUN_0040cc20(m_actor).m_y);
    }

    unsigned short count = (unsigned short)m_2c.size();
    for (unsigned short i = 0; i < count; ++i)
    {
        RHMalignityList &list = (RHMalignityList &)m_2c;
        ((RHSectorActorList *)&list)->Unk005c8e40(i);
        if (m_1fc == list.m_current->value)
        {
            FUN_0041a300(0);
            VirtualBase().V10(1, 15);
            Unk00410010(false);
            return;
        }
    }
    if (M(unsigned, 0x2a8) > 0 && *g_unk0x006c08a4 - M(unsigned, 0x2a8) < 3000)
    {
        FUN_0041a300(0);
        VirtualBase().V10(1, 15);
        Unk00410010(false);
        return;
    }

    if (delay == 0 && waypoint != 0xffff)
    {
        if (waypoint > 500)
            M(unsigned short, 0x52) = (unsigned char)m_npcActor->m_30.m_0 + waypoint - 1000;
        else
            M(unsigned short, 0x52) = waypoint;
        RHArtificialIntelligence::m_200 = m_1fc;
        FUN_0041a300(0);
        RHElementActorNPC *partner = (RHElementActorNPC *)RHArtificialIntelligence::m_200;
        if (partner->RHArtificialIntelligence::m_0c != 1 || ((RHMalignityActorCalls *)partner)->V48())
        {
            VirtualBase().V10(1, 15);
            Unk00410010(false);
            return;
        }

        bool reached = false;
        partner = (RHElementActorNPC *)RHArtificialIntelligence::m_200;
        if (partner->m_7e)
        {
            if (waypoint < 500)
                reached = (unsigned char)partner->m_30.m_0 == M(unsigned short, 0x52);
            else if (partner->m_30.m_2 != m_30.m_2)
                reached = m_30.m_2 != 0;
            else if (m_30.m_2)
                reached = (unsigned char)partner->m_30.m_0 >= M(unsigned short, 0x52);
            else
                reached = (unsigned char)partner->m_30.m_0 <= M(unsigned short, 0x52);
        }
        else if (partner->RHArtificialIntelligence::m_14 == 13)
        {
            if (waypoint < 500)
                reached = (unsigned char)partner->m_30.m_1 == M(unsigned short, 0x52);
            else if (partner->m_30.m_2 != m_30.m_2)
                reached = m_30.m_2 != 0;
            else if (m_30.m_2)
                reached = (unsigned char)partner->m_30.m_1 >= M(unsigned short, 0x52);
            else
                reached = (unsigned char)partner->m_30.m_1 <= M(unsigned short, 0x52);
        }
        if (reached)
        {
            VirtualBase().V10(1, 15);
            Unk00410010(false);
            return;
        }

        RHMalignityList &list = (RHMalignityList &)partner->m_208;
        void *value = m_actor;
        if (((RHSectorActorList *)&list)->Unk004b8f80((RHElementActor *const &)value, true) == -1)
            list.InsertLast(value);
        VirtualBase().V10(1, 22);
        return;
    }

    if (!((RHElementActorNPC *)m_1fc)->m_hasWaypoints)
    {
        RHUnk00613e90 point;
        point = FUN_00414360(RHMalignityField<RHMalignityPosition>(m_1fc, 0x4dc), true);
        if (!((RHMalignityActorCalls *)m_actor)->FUN_0048a260(point))
        {
            point.z += g_unk0x006774e4;
            if (!((RHMalignityActorCalls *)m_actor)->FUN_0048a260(point))
            {
                SBAssert(1, "P:\\Robin Hood\\RHartificialmalignity.cpp", 11387,
                         // STRING: GAME 0x006ab790
                         "Waypoint command 'CheckFor' at (%u, %u): The other guy's post at (%u, %u) is not visible.",
                         (unsigned short)FUN_0040cc20(m_actor).m_x,
                         (unsigned short)FUN_0040cc20(m_actor).m_y,
                         (unsigned short)RHMalignityField<float>(m_1fc, 0x4dc), (unsigned short)RHMalignityField<float>(m_1fc, 0x4e0));
            }
        }
        if (waypoint != 0xffff)
        {
            SBAssert(1, "P:\\Robin Hood\\RHartificialmalignity.cpp", 11393,
                     // STRING: GAME 0x006ab714
                     "Waypoint command 'CheckForSynch' at (%u, %u): Hey, Roman, you cannot synchronize with the path pf someone who has no path!",
                     (unsigned short)FUN_0040cc20(m_actor).m_x,
                     (unsigned short)FUN_0040cc20(m_actor).m_y);
        }
    }
    else
    {
        count = ((RHElementActorNPC *)m_1fc)->m_30.GetWaypointCount();
        unsigned short i;
        for (i = 0; i < count; ++i)
        {
            RHMalignityWaypoint *entry = (RHMalignityWaypoint *)(*((RHElementActorNPC *)m_1fc)->m_30.m_4)[i];
            RHUnk00613e90 point;
            point = FUN_00414360(entry->Position(), true);
            RHUnk00613e90 elevated = point;
            elevated.z = point.z + g_unk0x006774e4;
            if (((RHMalignityActorCalls *)m_actor)->FUN_0048a260(elevated))
                break;
        }
        if (i == count)
        {
            RHMalignityWaypoint *entry = (RHMalignityWaypoint *)(*((RHElementActorNPC *)m_1fc)->m_30.m_4)[0];
            SBAssert(0, "P:\\Robin Hood\\RHartificialmalignity.cpp", 11415,
                     // STRING: GAME 0x006ab6a0
                     "Waypoint command 'CheckFor' at (%u, %u): No waypoint of the other guy's path is visible. Path begins at (%d, %d).",
                     (unsigned short)FUN_0040cc20(m_actor).m_x,
                     (unsigned short)FUN_0040cc20(m_actor).m_y,
                     (int)entry->x, (int)entry->y);
            VirtualBase().V10(1, 15);
            Unk00410010(false);
            return;
        }
    }

    if (waypoint == 0xffff)
    {
        RHArtificialIntelligence::m_200 = 0;
        M(unsigned short, 0x52) = 0xffff;
    }
    else
    {
        RHArtificialIntelligence::m_200 = m_1fc;
        if (waypoint > 500)
            M(unsigned short, 0x52) = (unsigned char)m_npcActor->m_30.m_0 + waypoint - 1000;
        else
            M(unsigned short, 0x52) = waypoint;
    }
    unsigned char &period = (unsigned char &)RHArtificialIntelligence::m_2c[0];
    period = delay / 10 + 1;
    M(unsigned short, 0x2a) = 1000 / period;
    VirtualBase().V10(1, 20);
    VirtualBase().V04(2 | (~rand() & 1));
}

class RHMalignityReactionCalls
{
public:
    virtual void V00() = 0;
    virtual void V04() = 0;
    virtual void V08() = 0;
    virtual void V0c() = 0;
    virtual void V10(int state, int substate) = 0;
    virtual void V14() = 0;
    virtual void V18() = 0;
    virtual void V1c() = 0;
    virtual void V20() = 0;
    virtual void V24(RHMalignityStimulus *stimulus) = 0;
};

// FUNCTION: GAME 0x0041a3e0
void RHArtificialIntelligence::FUN_0041a3e0()
{
    if (m_14 >= 0x13 && m_14 <= 0x14)
        FUN_0041a300(0);
    m_npcActor->FUN_0048d020();
    if (m_14 < 0x13 || (m_14 > 0x14 && m_14 != 0x6c))
        Unk00410600();
}

// Parked: native keeps both 412240 tails and places the 412f40 block last.
// STUB: GAME 0x0041be60
void RHArtificialIntelligence::FUN_0041be60(const RHMalignityPosition &position)
{
    if (!RHMalignityField<void *>(this, 0x2b0))
        return;
    switch (RHMalignityField<int>(this, 0x14))
    {
    case 7: case 8: case 11: case 12: case 13: case 15: case 0xef:
        FUN_0041a3e0();
    case 0x17: case 0x18: case 0xee:
        break;
    default:
        return;
    }
    SBGeoVector2D target = FUN_0040ec20(position, FUN_004165e0(m_actor, true));
    SBGeoVector2D leader = FUN_0040ec20(FUN_004165e0(RHMalignityField<void *>(this, 0x2b0), true), FUN_004165e0(m_actor, true));
    float length = ((RHUnk005fc3b0 &)target).Unk005fc6a0(1.0f);
    float speed = length * 0.033333335f + 0.3f;
    if (length <= 30.0f && leader.m_x * target.m_x + leader.m_y * target.m_y * 3.0396068f < 0.0f)
    {
        Unk00412f40((RHUnk005fc3b0 *)&leader, 0);
        return;
    }
    if (speed <= 2.0f)
    {
        V10(1, 0x17);
        Unk00412240((const RHUnk00571160Position &)position, RHMalignityField<unsigned short>(this, 0x22c) | 0x2400, speed);
    }
    else
    {
        V10(1, 0xee);
        Unk00412240((const RHUnk00571160Position &)position, 0x2401, 1.0f);
    }
}

void EmitRHArtificialIntelligence0041be60(RHArtificialIntelligence *self, const RHMalignityPosition &position)
{
    self->FUN_0041be60(position);
}

// STUB: GAME 0x00438cb0
bool RHArtificialMalignity::FUN_00438cb0(int command, bool mode)
{
    for (;;)
    {
        int *layout = RHMalignityField<int *volatile>(this, 0);
        RHArtificialIntelligence &base = *(RHArtificialIntelligence *)((char *)this + layout[1]);
        if (RHMalignityField<volatile unsigned char>(&base, 0x24) > 1)
        {
            switch (command)
            {
            case 0: case 2: case 3: case 4: case 5: case 10: case 11:
            case 12: case 13: case 14: case 15:
                return false;
            case 1: case 6: case 7: case 8: case 9:
                return true;
            }
        }
        if (!mode && (!RHMalignityField<unsigned char>(base.m_actor, 0x12) ||
            (RHMalignityField<void *>(RHMalignityField<void *>(base.m_actor, 0x50), 0xe0) &&
                ((unsigned char)(RHMalignityField<unsigned>(RHMalignityField<void *>(RHMalignityField<void *>(base.m_actor, 0x50), 0xe0), 0x30) >> 13) & 1))))
        {
            switch (command)
            {
            case 0: case 1: case 6: case 7: case 8: case 9:
                return false;
            case 2: case 3: case 4:
                return true;
            case 5:
                goto queryActor;
            case 15:
                if (M(unsigned short, 0x14) >= M(unsigned short, 0x10))
                    return true;
                if (RHMalignityField<int>(&VirtualBase(), 0x0c) >= 2 &&
                    RHMalignityField<int>(&VirtualBase(), 0x0c) <= 3)
                    return false;
                return M(unsigned short, 0x12) == 0;
            }
        }
        else
        {
            switch (command)
            {
            case 6:
                return RHMalignityField<unsigned short>(M(void *, 0x334), 0x50) > 0;
            case 7:
                return RHMalignityField<unsigned short>(M(void *, 0x334), 0x54) > 0;
            case 9:
                return RHMalignityField<unsigned short>(M(void *, 0x334), 0x54) > 0;
            case 8:
                return RHMalignityField<unsigned short>(M(void *, 0x334), 0x52) > 0;
            case 1:
                return M(unsigned char, 0x350) ||
                    (RHMalignityField<unsigned char>(M(void *, 0x334), 0x5c) & 0x10) ||
                    M(unsigned short, 0x338) == 100;
            case 2:
                return !M(unsigned char, 0x351) && M(unsigned short, 0x338) != 100;
            case 3:
                return !(RHMalignityField<unsigned char>(M(void *, 0x334), 0x5c) & 0x10) &&
                    M(unsigned short, 0x338) != 100;
            case 0: case 4:
                return !(RHMalignityField<unsigned char>(M(void *, 0x334), 0x5c) & 0x10) &&
                    M(unsigned short, 0x338) != 100;
            case 5:
            queryActor:
                return ((RHMalignityActorCalls *)VirtualBase().m_actor)->V12c() > (unsigned short)50;
            case 13:
                return RHMalignityField<unsigned short>(M(void *, 0x334), 0x56) > 0;
            case 14:
                return RHMalignityField<unsigned short>(M(void *, 0x334), 0x56) > 1 &&
                    M(unsigned short, 0x338) != 100;
            case 15:
                if (M(unsigned short, 0x14) >= M(unsigned short, 0x10))
                    return true;
                if (RHMalignityField<int>(&VirtualBase(), 0x0c) >= 2 &&
                    RHMalignityField<int>(&VirtualBase(), 0x0c) <= 3)
                    return false;
                return M(unsigned short, 0x12) == 0;
            case 10:
                return RHMalignityField<unsigned short>(M(void *, 0x334), 0x36) >= 50;
            case 11:
                return RHMalignityField<unsigned short>(M(void *, 0x334), 0x36) >= 50;
            case 12:
                return RHMalignityField<unsigned short>(M(void *, 0x334), 0x36) < 50 ||
                    RHMalignityField<int>(&VirtualBase(), 0x2bc) > 0;
            }
        }
        mode = false;
        command = 1;
    }
}

// FUNCTION: GAME 0x00438f80
void RHArtificialMalignity::FUN_00438f80(const RHMalignityStimulus &stimulus)
{
    switch (stimulus.m_20)
    {
    case 0x27:
        RHMalignityField<unsigned short>(this, 0x14) = 3;
        break;
    case 0x0b:
    case 0x10:
    case 0x12:
        RHMalignityField<unsigned short>(this, 0x14) = 4;
        break;
    case 9:
        RHMalignityField<unsigned short>(this, 0x14) = 6;
        break;
    case 0x0c:
        RHMalignityField<unsigned short>(this, 0x14) = 7;
        break;
    case 0x16:
    case 0x22:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x2b:
        RHMalignityField<unsigned short>(this, 0x14) = 8;
        break;
    case 0:
    case 8:
    case 0x0e:
    case 0x17:
    case 0x19:
    case 0x23:
        RHMalignityField<unsigned short>(this, 0x14) = 10;
        break;
    case 2:
    {
        struct Payload
        {
            unsigned m_00[4];
            unsigned m_10;
            unsigned m_14;
            unsigned m_18;
        };
        Payload payload = *(const Payload *)&stimulus;
        if (payload.m_10 != 13)
        {
            RHMalignityField<unsigned short>(this, 0x14) = 2;
            break;
        }
    }
    case 0x20:
        RHMalignityField<unsigned short>(this, 0x14) = 9;
        break;
    case 10:
        RHMalignityField<unsigned short>(this, 0x14) = 2;
        break;
    }
}

struct RHMalignityAlertPayload
{
    RHMalignityPosition position;
    unsigned short unknown;
    void *actor;
};

static inline void RHBonhomieRecordPosition(RHArtificialBonhomie *owner, const RHMalignityPosition &position, int priority)
{
    RHBonhomieInterface(owner)->m_26c.SetPosition(position, priority);
}

struct RHArtificialIntelligenceStaticArray
{
    int m_grow;
    void **m_first;
    void **m_last;
    unsigned size() { return m_first == 0 ? 0 : m_last - m_first; }
    void *operator[](unsigned index) { return m_first[index]; }
};

struct RHMalignityTeam
{
    undefined m_00[8];
    RHArtificialIntelligenceStaticArray actors;
    undefined m_14[0xc];
};

// Parked: loop scheduling, virtual-base reloads and x87 temporary lifetimes differ.
// STUB: GAME 0x00439cb0
void RHArtificialMalignity::FUN_00439cb0(const RHMalignityPosition &position, unsigned short radius)
{
    RHMalignityStimulus stimulus;
    RHMalignityAlertPayload payload;
    payload.position = position;
    payload.actor = VirtualBase().m_actor;
    stimulus.m_20 = 0x27;
    RHMalignityField<RHMalignityAlertPayload>(&stimulus, 0) = payload;
    stimulus.m_type = 4;
    int team = ((RHMalignityActorCalls *)VirtualBase().m_actor)->V130();
    unsigned short count = RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4d00)[team].actors.size();
    if (count > 0)
    {
    unsigned remaining = count;
    unsigned index = 0;
    do
    {
        void *actor = RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4d00)[team].actors[index];
        if (actor != VirtualBase().m_actor)
        {
            void *base = (char *)actor + RHMalignityField<int *>(actor, 0x49c)[1];
            int state = RHMalignityField<int>(base, 0x4a8);
            if (state > 0 && (state <= 2 || (state == 3 &&
                RHMalignityField<int>(base, 0x4b0) >= 0x52 && RHMalignityField<int>(base, 0x4b0) <= 0x53)))
            {
                const RHUnk00613e90 &own = RHMalignityField<RHUnk00613e90>(RHMalignityField<void *>(VirtualBase().m_actor, 0x50), 0x10);
                const RHUnk00613e90 &difference = RHMalignityField<RHUnk00613e90>(RHMalignityField<void *>(actor, 0x50), 0x10).FUN_005df550(own);
                float z = difference.z;
                float y = difference.y;
                float x = difference.x;
                if (z * z + x * x + y * y < (int)radius * radius)
                    ((RHMalignityReactionCalls *)((char *)actor + RHMalignityField<int *>(actor, 0x49c)[1] + 0x49c))->V24(&stimulus);
            }
        }
        ++index;
    } while (--remaining != 0);
    }
}

#include "RHArtificialBonhomie.h"
#include "RHElementActorCivilianCore.h"

// SIZE 0x1c
struct RHBonhomieStimulusData
{
    undefined m_00[0x1c];
};

inline void RHBonhomieSetPoint(SBGeoPoint2D &point, float x, float y)
{
    point.m_x = x;
    point.m_y = y;
}

// Parked: actor V130 is called before the target team; forcing target first loses the shared constant register.
// STUB: GAME 0x0040d150
bool RHArtificialBonhomie::FUN_0040d150(const RHMalignityStimulus &stimulus)
{
    unsigned type = stimulus.m_20;
    RHBonhomieStimulusData data = *(const RHBonhomieStimulusData *)&stimulus;
    switch (type)
    {
    case 0x00:
        switch (*(int *)(((char *)this + (*(int **)this)[1]) + 0xc))
        {
        case 1:
        case 2:
            FUN_0040d440(*(RHElementActorHuman **)&data);
            return false;
        case 3:
        {
            RHMalignityActorCalls *target = ((RHMalignityActorCalls *)*(void **)&data);
            RHMalignityActorCalls *actor = ((RHMalignityActorCalls *)*(void **)(((char *)this + (*(int **)this)[1]) + 4));
            if (target->V130() != actor->V130())
            {
                RHBonhomieRecordPosition(this,
                    RHBonhomieInterface(this)->FUN_004165e0(*(void **)&data, true), 5);
                return false;
            }
            break;
        }
        case 6:
        {
            RHMalignityActorCalls *actor = ((RHMalignityActorCalls *)*(void **)(((char *)this + (*(int **)this)[1]) + 4));
            int team = ((RHMalignityActorCalls *)*(void **)&data)->V130();
            if (actor->V130() == team && !*(void **)((char *)*(void **)&data + 0x268))
                break;
            if (*(int *)(((char *)this + (*(int **)this)[1]) + 0x14) != 0xde && *(unsigned short *)((char *)this + 0x16) >= 7)
                break;
            ++*(unsigned short *)((char *)this + 0x16);
            ((RHArtificialIntelligence *)((char *)this + (*(int **)this)[1]))->Unk00418c40(0x53, 1);
            ((RHArtificialIntelligence *)((char *)this + (*(int **)this)[1]))->FUN_00413240(((RHArtificialIntelligence *)((char *)this + (*(int **)this)[1]))->FUN_0040cc20(*(void **)&data), 8, 2);
            return false;
        }
        }
        break;
    case 0x09:
    {
        int state = *(int *)(((char *)this + (*(int **)this)[1]) + 0xc);
        if (state > 0 && state <= 2)
        {
            FUN_0040d800(*(void **)&data);
            return false;
        }
        break;
    }
    case 0x02:
    {
        int state = *(int *)(((char *)this + (*(int **)this)[1]) + 0xc);
        if (state >= 0 && state <= 3)
        {
            FUN_0040d690(*(const RHMalignityStimulus *)&data);
            return false;
        }
        break;
    }
    case 0x16:
    {
        RHBonhomieSetPoint(*(SBGeoPoint2D *)(((char *)this + (*(int **)this)[1]) + 0xf4), *(float *)&data, *(float *)((char *)&data + 4));
        ((RHArtificialIntelligence *)((char *)this + (*(int **)this)[1]))->FUN_00413240(*(SBGeoPoint2D *)(((char *)this + (*(int **)this)[1]) + 0xf4), 8, 2);
        return false;
    }
    case 0x46:
        if (*(int *)(((char *)this + (*(int **)this)[1]) + 0xc))
        {
            RHBonhomieInterface(this)->FUN_0041a3e0();
            ((RHMalignityReactionCalls *)((char *)this + (*(int **)this)[1]))->V10(3, 0xfc);
            ((RHArtificialIntelligence *)((char *)this + (*(int **)this)[1]))->Unk00416710(100);
        }
        break;
    }
    return false;
}

struct RHBonhomieActorBase
{
    RHArtificialIntelligence *base;
    void *actor;
};

inline RHBonhomieActorBase RHArtificialBonhomie::ActorBase()
{
    RHBonhomieActorBase result;
    result.base = (RHArtificialIntelligence *)((char *)this + (*(int **)this)[1]);
    result.actor = *(void **)((char *)this + (*(int **)this)[1] + 4);
    return result;
}

// FUNCTION: GAME 0x0040d440
void RHArtificialBonhomie::FUN_0040d440(RHElementActorHuman *target)
{
    if (target->m_260.count)
    {
        ((RHArtificialIntelligence *)((char *)this + (*(int **)this)[1]))->FUN_00413240(((RHArtificialIntelligence *)((char *)this + (*(int **)this)[1]))->FUN_0040cc20(target), 8, 2);
        return;
    }
    if (((RHMalignityActorCalls *)*(void **)(((char *)this + (*(int **)this)[1]) + 4))->V130() == ((RHMalignityActorCalls *)target)->V130())
    {
        int state = *(int *)(((char *)this + (*(int **)this)[1]) + 0xc);
        if (state > 0 && state <= 2)
        {
            ((RHMalignityReactionCalls *)((char *)this + (*(int **)this)[1]))->V10(2, 0x3b);
            if ((RHMalignityField<int>(target, 4) & 0xf) == 0xc && ((RHMalignityActorCalls *)target)->V168())
                ((RHArtificialIntelligence *)((char *)this + (*(int **)this)[1]))->Unk00418c40(0x52, 0);
            RHBonhomieInterface(this)->FUN_0041a3e0();
            RHArtificialIntelligence &base = *(RHArtificialIntelligence *)((char *)this + (*(int **)this)[1]);
            base.FUN_00412d60(base.FUN_004165e0(target, true),
                (int)RHMalignityField<float>(RHMalignityField<void *>(target, 0x50), 0x18), 0);
            ((RHArtificialIntelligence *)((char *)this + (*(int **)this)[1]))->Unk00416710(0x3c);
        }
        return;
    }
    RHBonhomieActorBase owner = ActorBase();
    void *area = RHMalignityField<void *>(RHMalignityField<void *>(owner.actor, 0x50), 0xe0);
    if (RHMalignityBit(RHMalignityField<unsigned>(area, 0x30), 13) && area)
    {
        owner.base->Unk00418c40(0x53, 1);
        ((RHArtificialIntelligence *)((char *)this + (*(int **)this)[1]))->FUN_004132d0(8, 0, 2);
        return;
    }
    RHMalignityField<void *>(owner.base, 0x80) = target;
    *(RHMalignityPosition *)(((char *)this + (*(int **)this)[1]) + 0xd0) = ((RHArtificialIntelligence *)((char *)this + (*(int **)this)[1]))->FUN_004165e0(target, true);
    ((RHMalignityReactionCalls *)((char *)this + (*(int **)this)[1]))->V10(2, 0x3c);
    RHBonhomieInterface(this)->FUN_0041a3e0();
    RHBonhomieInterface(this)->m_26c.SetPosition(RHBonhomieInterface(this)->m_reactionPosition, 5);
    RHBonhomieInterface(this)->FUN_00412d60(RHBonhomieInterface(this)->m_reactionPosition, -1, 0);
    ((RHArtificialIntelligence *)((char *)this + (*(int **)this)[1]))->Unk00416710(0x1e);
}

// FUNCTION: GAME 0x0040d690
void RHArtificialBonhomie::FUN_0040d690(const RHMalignityStimulus &stimulus)
{
    switch (RHMalignityField<int>((void *)&stimulus, 0x10))
    {
    case 10:
        if (((RHElementActorCivilian *)*(void **)(((char *)this + (*(int **)this)[1]) + 4))->FUN_00470cc0())
        {
            RHBonhomieInterface(this)->SetReactionState(2);
            ((RHMalignityReactionCalls *)((char *)this + (*(int **)this)[1]))->V10(2, 0x43);
            *(RHMalignityPosition *)(((char *)this + (*(int **)this)[1]) + 0xd0) = RHMalignityField<RHMalignityPosition>((void *)&stimulus, 0);
            RHBonhomieInterface(this)->FUN_00412d60(RHBonhomieInterface(this)->m_reactionPosition, -1, 0);
            ((RHArtificialIntelligence *)((char *)this + (*(int **)this)[1]))->Unk00416710(0x46);
        }
        break;
    case 7:
        *(RHMalignityPosition *)(((char *)this + (*(int **)this)[1]) + 0xd0) = RHMalignityField<RHMalignityPosition>((void *)&stimulus, 0);
        if (!((RHMalignityActorCalls *)*(void **)(((char *)this + (*(int **)this)[1]) + 4))->V130() || !FUN_0040e290(*(RHMalignityPosition *)(((char *)this + (*(int **)this)[1]) + 0xd0), 0))
            ((RHArtificialIntelligence *)((char *)this + (*(int **)this)[1]))->FUN_00413240(((RHArtificialIntelligence *)((char *)this + (*(int **)this)[1]))->FUN_0040cbf0(*(RHMalignityPosition *)(((char *)this + (*(int **)this)[1]) + 0xd0)), 8, 2);
        break;
    }
}

// FUNCTION: GAME 0x0040d800
void RHArtificialBonhomie::FUN_0040d800(void *actor)
{
    *(RHMalignityPosition *)((char *)this + (*(int **)this)[1] + 0xd0) =
        ((RHArtificialIntelligence *)((char *)this + (*(int **)this)[1]))->FUN_004165e0(actor, true);
    ((RHMalignityReactionCalls *)((char *)this + (*(int **)this)[1]))->V10(2, 0x3d);
    RHBonhomieInterface(this)->FUN_0041a3e0();
    ((RHArtificialIntelligence *)((char *)this + (*(int **)this)[1]))->Unk00418c40(0x4e, 0);
    RHBonhomieRecordPosition(this, RHBonhomieInterface(this)->FUN_004165e0(actor, true), 2);
    RHBonhomieInterface(this)->FUN_00412d60(
        *(RHMalignityPosition *)((char *)this + (*(int **)this)[1] + 0xd0), -1, 0);
    ((RHArtificialIntelligence *)((char *)this + (*(int **)this)[1]))->Unk00416710(0x3c);
}

// FUNCTION: GAME 0x00439e70
void RHArtificialMalignity::FUN_00439e70(void *, const RHMalignityPosition &position)
{
    if (((RHMalignityActorCalls *)VirtualBase().m_actor)->V130() != 0 ||
        !RHMalignityField<bool>(g_pEngine, 0x4aa8) || ((RHMalignityActorCalls *)VirtualBase().m_actor)->Vf4())
        ((RHScriptBatchCalls *)&VirtualBase())->Unk00419fd0(2, 10);
    VirtualBase().FUN_0041a3e0();
    VirtualBase().V10(2, 0x1d);
    RHMalignityField<RHMalignityPosition>(&VirtualBase(), 0xd0) = position;
    ((RHElementActorNPC *)VirtualBase().m_actor)->FUN_00487ad0(position);
    VirtualBase().FUN_00412d60(RHMalignityField<RHMalignityPosition>(&VirtualBase(), 0xd0), -1, 0);
    ((RHArtificialIntelligence *)&VirtualBase())->Unk00416710(100);
}

// FUNCTION: GAME 0x00439f60
void RHArtificialMalignity::FUN_00439f60(const RHMalignityStimulus &stimulus)
{
    const RHMalignityPosition &position = RHMalignityField<RHMalignityPosition>((void *)&stimulus, 0);
    ((RHScriptBatchCalls *)&VirtualBase())->Unk00419fd0(2, 10);
    VirtualBase().m_26c.SetPosition(position, 5);
    if (RHMalignityField<int>(M(void *, 0x334), 0x58) == 2)
        VirtualBase().V10(3, 0x54);
    else
        VirtualBase().V10(2, 0x39);
    RHMalignityField<RHMalignityPosition>(&VirtualBase(), 0xd0) = position;
    ((RHElementActorNPC *)VirtualBase().m_actor)->FUN_00487ad0(RHMalignityField<RHMalignityPosition>(&VirtualBase(), 0xd0));
    void *actor = RHMalignityField<void *>((void *)&stimulus, 0x14);
    RHArtificialIntelligence &base = VirtualBase();
    base.FUN_00412d60(base.FUN_004165e0(actor, true),
        (int)RHMalignityField<float>(RHMalignityField<void *>(actor, 0x50), 0x18), 0);
    ((RHArtificialIntelligence *)&VirtualBase())->Unk00416710(100);
}

// FUNCTION: GAME 0x0043a080
void RHArtificialMalignity::FUN_0043a080(const RHMalignityPosition &position)
{
    RHMalignityField<RHMalignityPosition>(&VirtualBase(), 0xd0) = position;
    VirtualBase().m_26c.SetPosition(position, 5);
    switch (RHMalignityField<int>(M(void *, 0x334), 0x58))
    {
    case 0:
        FUN_0043c960(RHMalignityField<RHMalignityPosition>(&VirtualBase(), 0xd0), 0);
        M(unsigned short, 0x10) = 11;
        break;
    case 1:
        AlertSoldiers(RHMalignityField<RHMalignityPosition>(&VirtualBase(), 0xd0), 0);
        break;
    }
}

// FUNCTION: GAME 0x0043a170
void RHArtificialMalignity::FUN_0043a170(const RHMalignityPosition &position)
{
    ((RHScriptBatchCalls *)&VirtualBase())->Unk00419fd0(2, 10);
    VirtualBase().V10(3, 0x8c);
    RHMalignityField<RHMalignityPosition>(&VirtualBase(), 0xd0) = position;
    ((RHElementActorNPC *)VirtualBase().m_actor)->FUN_00487ad0(position);
    VirtualBase().FUN_00412d60(RHMalignityField<RHMalignityPosition>(&VirtualBase(), 0xd0), -1, 0);
    FUN_00438620(50);
}

// STUB: GAME 0x0043c1a0
bool RHArtificialMalignity::FUN_0043c1a0(RHMalignityPosition position)
{
    RHMalignityStimulus stimulus;
    SBGeoVector2D direction;
    SBList<RHMalignityPosition> positions;
    RHMalignityPosition origin = VirtualBase().FUN_004165e0(VirtualBase().m_actor, true);
    VirtualBase().m_reactionPosition = position;
    m_reactionAction = 8;
    stimulus.m_20 = 0x23;
    stimulus.m_position = VirtualBase().m_reactionPosition;
    stimulus.m_type = 2;

    unsigned short accepted = 0;
    unsigned short count = g_pEngine->m_npcs.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        RHElementActorNPC *actor = g_pEngine->m_npcs[index];
        if (actor->m_kind5 != 0x14)
            continue;
        RHElementActorSoldier *soldier = static_cast<RHElementActorSoldier *>(actor);
        if (soldier->m_soldierProfile->m_58 != 0 || !actor->AvailableForReaction() ||
            !actor->FUN_0048a130(VirtualBase().m_npcActor))
            continue;
        if (!(FUN_0040ec20(VirtualBase().FUN_004165e0(actor, true), origin).FUN_005fc700(1.0f) < g_unk0x00677564))
            continue;
        if (!(FUN_0040ec20(VirtualBase().FUN_004165e0(actor, true), origin).Unk005fc6d0(1.0f) < 250000.0f))
            continue;
        if (actor->Intelligence().V24(&stimulus) != true)
            continue;
        ++accepted;
        direction.FUN_005fc1e0(VirtualBase().FUN_0040cc20(actor)
            .Unk005fc110(VirtualBase().FUN_0040cc20(VirtualBase().m_actor)).GetNormalized(1.0f));
    }
    if (!accepted)
        return false;

    RHSequence *sequence = new RHSequence;
    unsigned short level = 1;
    RHUnk00613e90 offset;
    offset = FUN_00414360(VirtualBase().m_reactionPosition, true).FUN_005df550(VirtualBase().m_actor->m_data->m_c);
    unsigned short heading = SBGeoVector2D(offset.x, offset.y).FUN_005fcc50(0.57357645f);
    VirtualBase().FUN_0041a3e0();
    if (FUN_0040ec20(position, VirtualBase().FUN_004165e0(VirtualBase().m_actor, true)).FUN_005fc700(1.0f) > 150.0f)
    {
        RHUnk005866a0 *turn = new RHUnk005866a0(level++, 0x1a, VirtualBase().m_actor);
        ((RHSequenceElementGeneric *)turn)->FUN_00586e50(0, direction.FUN_005fcc50(0.57357645f));
        turn->AppendToSequence(sequence);
        (new RHUnk00584d60(level++, 0x8c, VirtualBase().m_actor))->AppendToSequence(sequence);
    }
    RHUnk005866a0 *action = new RHUnk005866a0(level, 0x77, VirtualBase().m_actor);
    action->Unk00586e90(0, heading);
    action->AppendToSequence(sequence);
    RHSequenceManager::Instance()->Launch("", 0, sequence);
    ((RHScriptBatchCalls *)&VirtualBase())->Unk00419fd0(3, 20);
    VirtualBase().V10(4, 0xbd);
    VirtualBase().Unk00416710(20);
    return true;
}

// FUNCTION: GAME 0x0043c960
bool RHArtificialMalignity::FUN_0043c960(RHMalignityPosition, int)
{
    VirtualBase().m_npcActor->FUN_00487aa0(0);
    int team = VirtualBase().m_npcActor->DetectionCamp();
    RHElementActorNPC *chosen = 0;
    if ((m_reactionFlags & 0x10U) > 0 && m_reactionTarget)
    {
        switch (VirtualBase().m_reactionTarget->CurrentAIState())
        {
        case 0x69:
            VirtualBase().V10(3, 0x5e);
            VirtualBase().SetReactionState(0);
            FUN_00412cf0(VirtualBase().FUN_004165e0(m_reactionTarget, true), 40, 1);
            VirtualBase().Unk00416710(20);
            m_reactionFlags &= ~0x10;
            return true;
        case 0x58:
            chosen = VirtualBase().m_reactionTarget;
            break;
        }
    }
    if (!chosen)
    {
        unsigned nearest = 1400;
        unsigned short count = g_pEngine->m_teamSoldiers[team].size();
        for (unsigned short i = 0; i < count; ++i)
        {
            RHElementActorSoldier *soldier = g_pEngine->m_teamSoldiers[team][i];
            switch (soldier->m_soldierProfile->m_58)
            {
            case 0:
                switch (soldier->CurrentAIState())
                {
                case 0x5b: case 0x5c: case 0x5d: case 0x5e:
                case 0x5f: case 0x60: case 0x61: case 0x62:
                case 0x6a: case 0x6b: case 0x6c:
                case 0x79: case 0x7a:
                    if (VirtualBase().m_npcActor->FUN_0048a130(soldier))
                        return false;
                    break;
                }
                break;
            case 1:
                if (soldier->AvailableForReaction() &&
                    static_cast<RHElementActorNPC *>(soldier)->RHArtificialIntelligence::m_0c == 1 &&
                    !static_cast<RHElementActorNPC *>(soldier)->RHArtificialIntelligence::m_1c4)
                {
                    unsigned distance = (int)VirtualBase().FUN_0041a0b0(soldier);
                    RHSprite *sprite = soldier->RHElement::m_50;
                    void *area = sprite->m_dc;
                    if (RHMalignityBit(RHMalignityField<unsigned>(area, 0x30), 13) && area)
                        distance += 100 * abs((int)VirtualBase().m_npcActor->m_50->Layer() - (int)sprite->Layer());
                    if (distance < nearest)
                    {
                        nearest = distance;
                        chosen = soldier;
                    }
                }
                break;
            }
        }
        if (!chosen)
        {
            m_reactionFlags = 0;
            return false;
        }
    }
    m_reactionAction = 8;
    VirtualBase().V10(3, 0x79);
    VirtualBase().m_reactionTarget = chosen;
    VirtualBase().m_npcActor->FUN_0048c700(chosen, 3);
    RHMalignityPosition destination;
    unsigned short heading;
    VirtualBase().m_reactionTarget->FUN_00485a40(&destination, heading);
    m_selectedPosition = destination;
    VirtualBase().FUN_00412cf0(destination, 70, 1);
    VirtualBase().Unk00416710(50);
    if (VirtualBase().m_16c[0])
    {
        VirtualBase().m_16c[0] = 0;
        return false;
    }
    return true;
}

// FUNCTION: GAME 0x0043ccc0
void RHArtificialMalignity::FUN_0043ccc0(RHMalignityPosition position, int mode)
{
    VirtualBase().m_26c.SetPosition(position, 4);
    switch (m_soldierProfile->m_58)
    {
    case 0:
        if (FUN_00438cb0(10, false) && !VirtualBase().m_90)
            SeekArea(position, (m_soldierProfile->m_5c[0] & 0x10) ? 150 : 300, 0x29, 0x29a);
        else if (!FUN_0043c960(position, mode))
            SeekArea(position, (m_soldierProfile->m_5c[0] & 0x10) ? 150 : 300, 0x21, 0x29a);
        break;
    case 1:
        VirtualBase().Unk00412f70(RHMalignityHeading(VirtualBase().m_actor) ^ 8, 0);
        if (!AlertSoldiers(VirtualBase().FUN_004165e0(VirtualBase().m_actor, true), 0x20))
            SeekArea(position, (m_soldierProfile->m_5c[0] & 0x10) ? 150 : 300, 0x21, 0x29a);
        break;
    case 2:
        SeekArea(VirtualBase().FUN_004165e0(VirtualBase().m_actor, true),
            (m_soldierProfile->m_5c[0] & 0x10) ? 150 : 300, 0x21, 0x29a);
        break;
    }
}

static inline void RHMalignitySetField2a4(RHArtificialIntelligence &base, void *target)
{
    RHMalignityField<void *>(&base, 0x2a4) = target;
    RHMalignityField<bool>(&base, 0x2a8) = false;
}

// FUNCTION: GAME 0x0043cec0
void RHArtificialMalignity::FUN_0043cec0()
{
    VirtualBase().Unk00418c40(0x16, 0);
    m_reactionPosition = FUN_004165e0(m_actor, true);
    VirtualBase().m_26c.SetPosition(VirtualBase().m_reactionPosition, 3);
    RHMalignitySetField2a4(VirtualBase(), VirtualBase().m_1fc);
    M(unsigned, 0x2a8) = *g_unk0x006c08a4;
    RHMalignityField<bool>(VirtualBase().m_1fc, 0x874) = false;
    switch (m_soldierProfile->m_58)
    {
    case 0:
        if (FUN_0043c960(VirtualBase().FUN_004165e0(VirtualBase().m_actor, true), 0x40))
            return;
        break;
    case 1:
        if (AlertSoldiers(VirtualBase().FUN_004165e0(VirtualBase().m_actor, true), 0x40))
            return;
        break;
    }
    if (!((RHElementActorNPC *)VirtualBase().m_1fc)->m_hasWaypoints)
        SeekArea(VirtualBase().FUN_004165e0(VirtualBase().m_actor, true), 400, 0x42, 0x29a);
    else
        SeekArea(VirtualBase().FUN_004165e0(VirtualBase().m_actor, true), 200, 0x42, 0x29a);
}

#include "RHGate.h"
#include "RHFastFindGridCore.h"

class RHFastFindGrid;
extern RHFastFindGrid *g_unk0x6c0a9c;

DECOMP_SIZE_ASSERT(RHUnk0051aa00, 0xbc)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0051aa00, m_88) == 0x88)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0051aa00, m_14) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0051aa00, m_16) == 0x16)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0051aa00, m_18) == 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0051aa00, m_20) == 0x20)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindGrid, m_gates) == 0x4080)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindPointerArray, m_search) == 0x10)

inline bool RHMalignitySectorFlag(void *sector, unsigned bit)
{
    return (RHMalignityField<unsigned>(sector, 0x30) >> bit) & 1;
}

// STUB: GAME 0x0043afc0
void RHArtificialMalignity::FUN_0043afc0(RHMalignityPosition &position, unsigned short heading)
{
    RHUnk005fc3b0 direction;
    unsigned short nearest = 300;
    RHUnk0051aa00 *selected = 0;
    RHFastFindPointerArray &gates = ((RHFastFindGrid *)g_unk0x6c0a9c)->m_gates;
    unsigned short count = gates.size();
    unsigned index = 0;
    while (count != 0)
    {
        RHUnk0051aa00 *gate = (RHUnk0051aa00 *)gates.First()[index];
        if (RHMalignityField<unsigned>(gate, 4) == 1)
        {
            direction.FUN_005fc430(FUN_0040ec20(*(const RHMalignityPosition *)&gate->m_18, position));
            if (gate->m_88 == 1)
            {
                RHElementActor *actor = (RHElementActor *)VirtualBase().m_actor;
                void *area = RHMalignityField<void *>(RHMalignityField<void *>(actor, 0x50), 0xe0);
                if (!RHMalignitySectorFlag(area, 13))
                    area = 0;
                if (gate->m_10 != area && gate->FUN_0051abe0(true, actor, false, false, false) &&
                    gate->m_0c == position.area)
                {
                    int turn = (direction.FUN_005fcc50(0.57357645f) - heading) & 15;
                    if (turn >= 0 && (turn <= 1 || turn == 15))
                    {
                        unsigned short distance = direction.FUN_005fc700(1.0f);
                        if (distance < nearest)
                        {
                            nearest = distance;
                            selected = gate;
                        }
                    }
                }
            }
        }
        ++index;
        --count;
    }
    if (selected)
    {
        RHMalignityPosition destination;
        destination.x = selected->m_20.m_x;
        destination.y = selected->m_20.m_y;
        destination.area = selected->m_10;
        destination.layer = selected->m_16;
        position = destination;
    }
}

// STUB: GAME 0x0043d530
void RHArtificialMalignity::FUN_0043d530()
{
    for (;;)
    {
        RHSeekPoint *&waypoint = m_currentSeekPoint;
        if (waypoint)
            waypoint->m_39 = false;
        M(unsigned short, 0x10) = 5;
        RHMalignityPointerStorage &waypoints = reinterpret_cast<RHMalignityPointerStorage &>(m_d0);
        RHMalignityPointerStorage::iterator (RHMalignityPointerStorage::*eraseWaypoint)(
            RHMalignityPointerStorage::iterator) = &RHMalignityPointerStorage::erase;
        while (!waypoints.empty())
        {
            reinterpret_cast<RHProfileListCursor *>(&waypoints)->GoTo(0);
            if (m_d0.cursor->value)
                break;
            (waypoints.*eraseWaypoint)(waypoints.begin());
            m_d0.dirty = true;
        }
        RHMalignityPointerCursor &targets = M(RHMalignityPointerCursor, 0x78);
        if (!targets.empty())
        {
            RHMalignityPositionCursor &positions = M(RHMalignityPositionCursor, 0x9c);
            M(void *, 0x0c) = targets.back();
            VirtualBase().m_reactionPosition = positions.back();
            RHMalignityPointerStorage::iterator (RHMalignityPointerStorage::*eraseTarget)(
                RHMalignityPointerStorage::iterator) = &RHMalignityPointerStorage::erase;
            (targets.*eraseTarget)(--targets.end());
            targets.m_dirty = true;
            RHMalignityPositionStorage::iterator (RHMalignityPositionStorage::*erasePosition)(
                RHMalignityPositionStorage::iterator) = &RHMalignityPositionStorage::erase;
            (positions.*erasePosition)(--positions.end());
            positions.m_dirty = true;
            VirtualBase().V10(3, 0x4f);
            VirtualBase().FUN_00412cf0(VirtualBase().m_reactionPosition, 0x32, 1);
            return;
        }
        if (waypoints.empty())
        {
            VirtualBase().V00(0);
            if (RHMalignityField<int>(&VirtualBase(), 0x27c) <= 1 && !(M(unsigned char, 0x134) & 0x18))
                VirtualBase().Unk00418c40(0x2d, 0);
            return;
        }
        reinterpret_cast<RHProfileListCursor *>(&waypoints)->GoTo(0);
        waypoint = m_d0.cursor->value;
        (waypoints.*eraseWaypoint)(waypoints.begin());
        m_d0.dirty = true;
        if (waypoint->m_39)
            continue;
        int chance = waypoint->CalculateInterest();
        if (rand() % 100 < chance)
        {
            waypoint->SubtractInterest(0x32);
            waypoint->m_39 = true;
            VirtualBase().V10(3, 0x49);
            VirtualBase().SetReactionState(2);
            VirtualBase().Unk00412240(RHUnk00571160Position(*(const RHUnk00571160Position *)&waypoint->m_position),
                ((unsigned char)~M(unsigned char, 0x134) >> 2) & 1, 1.0f);
            return;
        }
    }
}

// STUB: GAME 0x0043d0c0
void RHArtificialMalignity::AddToSeekPointList(RHSeekPoint *point)
{
    RHMalignityPosition position = point->Position();
    RHMalignityPointerStorage::iterator (RHMalignityPointerStorage::*insert)(
        RHMalignityPointerStorage::iterator, void *const &) = &RHMalignityPointerStorage::insert;
    unsigned short count = M(RHMalignityPointerStorage, 0xd0).size();
    if (M(RHMalignityPointerStorage, 0xd0).empty())
    {
        (M(RHMalignityPointerStorage, 0xd0).*insert)(M(RHMalignityPointerStorage, 0xd0).end(), point);
        m_d0.dirty = true;
        return;
    }

    RHMalignityPosition last = static_cast<RHSeekPoint *>(M(RHMalignityPointerStorage, 0xd0).back())->Position();
    float bestCost = FUN_0040ec20(position, last).Unk005fc6a0(1.0f);
    if (position.layer != last.layer)
        bestCost += (position.layer - last.layer) * 100;

    float bestIndex = count;
    RHMalignityPosition previous = m_seekOrigin;
    for (int i = 0; i < count; ++i)
    {
        reinterpret_cast<RHProfileListCursor *>(&m_d0)->GoTo(i);
        RHMalignityPosition next = static_cast<RHSeekPoint *>(*M(RHMalignityPointerStorage::iterator, 0xdc))->Position();
        float cost;
        {
            SBGeoVector2D toPoint = FUN_0040ec20(position, previous);
            SBGeoVector2D fromPoint = FUN_0040ec20(next, position);
            SBGeoVector2D direct = FUN_0040ec20(next, previous);
            float secondLeg = fromPoint.Unk005fc6a0(1.0f);
            float detour = toPoint.Unk005fc6a0(1.0f) + secondLeg;
            cost = detour - direct.Unk005fc6a0(1.0f);
        }
        if (position.layer != previous.layer)
            cost += 200.0f;
        if (position.layer != next.layer)
            cost += 200.0f;
        if (cost < bestCost)
        {
            bestCost = cost;
            bestIndex = i;
        }
        previous = next;
    }
    int index = (int)bestIndex;
    if (index == (int)M(RHMalignityPointerStorage, 0xd0).size())
        M(RHMalignityPointerStorage, 0xd0).push_back(point);
    else
    {
        reinterpret_cast<RHMalignityCachedList *>(&m_d0)->Seek(index);
        (M(RHMalignityPointerStorage, 0xd0).*insert)(M(RHMalignityPointerStorage::iterator, 0xdc), point);
    }
    m_d0.dirty = true;
}

// FUNCTION: GAME 0x0043d780
void *RHArtificialMalignity::FUN_0043d780(unsigned short flags)
{
    unsigned short best = 0xff98;
    void *result = 0;
    const unsigned short count = (unsigned short)m_targets.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        RHMalignityTargetList &list = m_targets;
        list.GoTo(index);
        RHElementActor *actor = *list.m_current;
        if ((flags & 4) || FUN_0044afa0(actor))
        {
            if (FUN_0041a0b0(actor) <= best)
            {
                unsigned short value = (unsigned short)FUN_0041a060(actor);
                if (flags & 1)
                    value += RHMalignityField<short>(actor, 0x200) * 100;
                else if (flags & 2)
                    value += RHMalignityField<short>(actor, 0x200) * 10000;
                if (value < best)
                {
                    best = value;
                    result = actor;
                }
            }
        }
    }
    return result;
}

// STUB: GAME 0x0043ea70
RHElementActorHuman *RHArtificialMalignity::FUN_0043ea70(RHElementActorHuman *owner, RHElementActorHuman *actor)
{
    RHMalignityPosition origin;
    origin = VirtualBase().FUN_004165e0(actor, true);
    unsigned short best = 0xff98;
    RHElementActorHuman *result = 0;
    unsigned short count = (unsigned short)owner->m_260.count;
    for (unsigned short index = 0; index < count; ++index)
    {
        RHElementActorHuman *candidate = (RHElementActorHuman *)owner->m_260.GetHuman(index);
        unsigned short distance = (unsigned short)FUN_0040ec20(
            origin, VirtualBase().FUN_004165e0(candidate, true)).FUN_005fc700(1.0f);
        if (distance < best)
        {
            result = candidate;
            best = distance;
        }
    }
    return result;
}

// STUB: GAME 0x0044d750
bool RHArtificialMalignity::FUN_0044d750(const RHMalignityStimulus &stimulus)
{
    RHMalignityStimulus local = stimulus;
    if (stimulus.m_28)
        return false;
    if (stimulus.m_20 == 2 || ((int)stimulus.m_20 > 8 && (int)stimulus.m_20 <= 10))
    {
        if (((RHStimulus *)&m_stimulus)->operator==(*(RHStimulus *)&stimulus))
            return true;
    }
    switch (VirtualBase().m_0c)
    {
    case 1:
        if (VirtualBase().m_14 == 0xee)
            return false;
        break;
    case 2:
        break;
    default:
        return false;
    }
    RHElementActor *leader = VirtualBase().m_2b0;
    if (leader != 0 && (RHMalignityField<int>(leader, 4) & 0x1f) == 0x14 &&
        VirtualBase().m_npcActor->FUN_0048a130(leader))
    {
        return static_cast<RHElementActorSoldier *>(leader)->Malignity().FUN_0044d750(stimulus);
    }
    m_stimulus = stimulus;
    unsigned short count = (unsigned short)RHMalignityField<int>(&VirtualBase(), 0x2bc);
    if (count == 0)
        return false;
    std::list<RHElementActorHuman *> &source = *(std::list<RHElementActorHuman *> *)&VirtualBase().m_2b4;
    RHArtificialIntelligenceCachedList<RHElementActorHuman *> copy;
    copy.insert(copy.end(), source.begin(), source.end());
    VirtualBase().V24(&local);
    for (unsigned short i = 0; i < count; ++i)
    {
        copy.GoTo(i);
        RHElementActor *actor = (RHElementActor *)*copy.Current();
        if ((RHMalignityField<int>(actor, 4) & 0x1f) == 0x14 &&
            VirtualBase().m_npcActor->FUN_0048a130(actor))
        {
            RHArtificialIntelligence *ai = (RHArtificialIntelligence *)((char *)actor + 0x49c +
                ((int *)*(void **)((char *)actor + 0x49c))[1]);
            ai->V24(&local);
        }
    }
    return true;
}

// FUNCTION: GAME 0x0043f340
bool RHArtificialMalignity::FUN_0043f340(void *actor)
{
    RHUnk005fc3b0 own;
    RHUnk005fc3b0 other;
    RHUnk005fc3b0 offset;
    if ((RHMalignityField<int>(actor, 4) & 0xf) != 0xc && RHMalignityField<int>(RHMalignityField<void *>(actor, 0xa1c), 0x58) == 0)
    {
        own.Unk005fcd40(RHMalignityHeading(VirtualBase().m_actor), 1.0f);
        other.Unk005fcd40(RHMalignityHeading(actor), 1.0f);
        if (((SBGeoVector2D &)own).FUN_005fc660(other) >= 0.0f)
        {
            offset.FUN_005fc430(FUN_0040ec20(((RHArtificialIntelligence *)((char *)this + ((int *)*(void **)this)[1]))->FUN_004165e0(actor, true), VirtualBase().FUN_004165e0(VirtualBase().m_actor, true)));
            float y = offset.m_y;
            y *= 1.7434468269348145f;
            offset.m_y = y;
            return own.FUN_005fc680(offset, 1.0f) < 0.0f;
        }
    }
    return false;
}

// FUNCTION: GAME 0x0043f540
bool RHArtificialMalignity::FUN_0043f540(void *actor)
{
    RHUnk005fc3b0 own;
    RHUnk005fc3b0 other;
    RHUnk005fc3b0 offset;
    if ((RHMalignityField<int>(actor, 4) & 0xf) != 0xc && RHMalignityField<int>(RHMalignityField<void *>(actor, 0xa1c), 0x58) == 0)
    {
        own.Unk005fcd40(RHMalignityHeading(VirtualBase().m_actor), 1.0f);
        other.Unk005fcd40(RHMalignityHeading(actor), 1.0f);
        if (((SBGeoVector2D &)own).FUN_005fc660(other) >= 0.0f)
        {
            offset.FUN_005fc430(FUN_0040ec20(((RHArtificialIntelligence *)((char *)this + ((int *)*(void **)this)[1]))->FUN_004165e0(actor, true), VirtualBase().FUN_004165e0(VirtualBase().m_actor, true)));
            float y = offset.m_y;
            y *= 1.7434468269348145f;
            offset.m_y = y;
            return own.FUN_005fc680(offset, 1.0f) > 0.0f;
        }
    }
    return false;
}

// FUNCTION: GAME 0x0043f740
void RHArtificialMalignity::FUN_0043f740(void *&left, void *&right)
{
    unsigned int count = VirtualBase().m_100.size();
    unsigned best;
    void *previous = RHMalignityField<void *>(this, 0x33c);
    if (previous && FUN_0043f340(previous) == true)
        left = RHMalignityField<void *>(this, 0x33c);
    else
    {
        best = 0xffffffff;
        left = 0;
        for (unsigned short index = 0; index < (unsigned short)count; ++index)
        {
            typedef RHManagerListSeek<void *, true, false, false> Allies;
            Allies &allies = reinterpret_cast<Allies &>(VirtualBase().m_100);
            allies.Seek(index);
            void *actor = *allies.cursor;
            if (actor != VirtualBase().m_actor && FUN_0043f340(actor))
            {
                unsigned distance = (unsigned)VirtualBase().FUN_0041a010(actor);
                if (distance < best)
                {
                    best = distance;
                    left = actor;
                }
            }
        }
    }
    previous = RHMalignityField<void *>(this, 0x340);
    if (previous && FUN_0043f540(previous) == true)
    {
        right = RHMalignityField<void *>(this, 0x340);
        return;
    }
    best = 0xffffffff;
    right = 0;
    for (unsigned short index = 0; index < (unsigned short)count; ++index)
    {
        typedef RHManagerListSeek<void *, true, false, false> Allies;
        Allies &allies = reinterpret_cast<Allies &>(VirtualBase().m_100);
        int wanted = index;
        int size = allies.Count();
        if (allies.valid)
        {
            if (wanted <= (size + 1) / 2)
            {
                allies.cursor = allies.InlineBegin();
                std::bidirectional_iterator_tag category;
                RHAdvanceProfileCursor((RHProfilePointerList::iterator &)allies.cursor, wanted, category);
            }
            else
            {
                allies.cursor = allies.InlineEnd();
                std::bidirectional_iterator_tag category;
                RHAdvanceProfileCursor((RHProfilePointerList::iterator &)allies.cursor, wanted - size, category);
            }
            allies.valid = 0;
            allies.index = wanted;
        }
        else
        {
            int previousIndex = allies.index;
            if (wanted != previousIndex)
            {
                if (wanted < previousIndex)
                {
                    if (wanted < (previousIndex + 1) / 2)
                    {
                        Allies::Iterator &current = allies.cursor;
                        typedef Allies::Iterator (RHUnk0046eb30::*Begin)();
                        current = (((RHUnk0046eb30 *)&allies)->*(Begin)&RHUnk0046eb30::FUN_0046eb80)();
                        std::bidirectional_iterator_tag category;
                        RHAdvanceProfileCursor((RHProfilePointerList::iterator &)current, wanted, category);
                    }
                    else
                    {
                        std::bidirectional_iterator_tag category;
                        RHAdvanceProfileCursor((RHProfilePointerList::iterator &)allies.cursor, wanted - previousIndex, category);
                    }
                }
                else if (wanted < (size + previousIndex) / 2)
                {
                    std::bidirectional_iterator_tag category;
                    RHAdvanceProfileCursor((RHProfilePointerList::iterator &)allies.cursor, wanted - previousIndex, category);
                }
                else
                {
                    allies.cursor = allies.InlineEnd();
                    std::bidirectional_iterator_tag category;
                    RHAdvanceProfileCursor((RHProfilePointerList::iterator &)allies.cursor, wanted - size, category);
                }
                allies.index = wanted;
            }
        }
        void *actor = *allies.cursor;
        if (actor != VirtualBase().m_actor && FUN_0043f540(actor))
        {
            unsigned distance = (unsigned)VirtualBase().FUN_0041a010(actor);
            if (distance < best)
            {
                best = distance;
                right = actor;
            }
        }
    }
}

// Parked: VC6 slots the unused third vector after the call temporaries (target: directly above the second vector).
// STUB: GAME 0x0043fa80
void RHArtificialMalignity::FUN_0043fa80(RHMalignityRecordList *list, RHElementActorHuman *actor)
{
    RHUnk005fc3b0 direction;
    RHUnk005fc3b0 offset;
    RHUnk005fc3b0 unused;
    RHMalignityPosition own;
    RHMalignityPosition other;
    own = VirtualBase().FUN_004165e0(VirtualBase().m_actor, true);
    other = VirtualBase().FUN_004165e0(actor, true);
    if (other.area == own.area)
    {
        direction.Unk005fcd40(RHMalignityHeading(actor), 1.0f);
        offset.FUN_005fc430(FUN_005fc580(direction.FUN_005fc8f0(1, 1.0f), 30.0f));
        direction.m_y *= 0.573576450347900390625f;
        offset.m_y *= 0.573576450347900390625f;
        ProposeLinePositionsThere(*list, FUN_0040ed40(other, SBGeoVector2D(offset)), direction, 0, actor);
    }
}

// Parked: VC6 slots the unused third vector after the call temporaries (target: directly above the second vector).
// STUB: GAME 0x0043fc60
void RHArtificialMalignity::FUN_0043fc60(RHMalignityRecordList *list, RHElementActorHuman *actor)
{
    RHUnk005fc3b0 direction;
    RHUnk005fc3b0 offset;
    RHUnk005fc3b0 unused;
    RHMalignityPosition own;
    RHMalignityPosition other;
    own = VirtualBase().FUN_004165e0(VirtualBase().m_actor, true);
    other = VirtualBase().FUN_004165e0(actor, true);
    if (other.area == own.area)
    {
        direction.Unk005fcd40(RHMalignityHeading(actor), 1.0f);
        offset.FUN_005fc430(FUN_005fc580(direction.FUN_005fc8f0(1, 1.0f), 30.0f));
        direction.m_y *= 0.573576450347900390625f;
        offset.m_y *= 0.573576450347900390625f;
        ProposeLinePositionsThere(*list, FUN_0040ece0(other, SBGeoPoint2D(offset)), direction, actor, 0);
    }
}

// Parked 28.57%: instruction sequence matches; VC6 assigns the four callee-saved
// registers in the reverse priority order (list ebp/ebx, index esi/edi, cursor edi/esi, size ebx/ebp).
// STUB: GAME 0x00441020
int RHArtificialMalignity::FUN_00441020(RHUnk00441dd0Record *record, RHMalignityRecordList *list)
{
    int total = FUN_00440cf0(record);
    unsigned short count = (unsigned short)list->size();
    if (count > 0)
    {
        int index = 0;
        unsigned remaining = count;
        std::bidirectional_iterator_tag category;
        do
        {
            int size = list->size();
            if (list->m_dirty)
            {
                if (index <= (size + 1) / 2)
                {
                    list->m_current = list->begin();
                    FUN_005c9010((RHUnk005c9010Iterator &)list->m_current, index, category);
                }
                else
                {
                    list->m_current = list->end();
                    FUN_005c9010((RHUnk005c9010Iterator &)list->m_current, index - size, category);
                }
                list->m_dirty = false;
            }
            else if (index != list->m_index)
            {
                int previous = list->m_index;
                if (index < previous)
                {
                    if (index < (previous + 1) / 2)
                    {
                        list->m_current = list->begin();
                        FUN_005c9010((RHUnk005c9010Iterator &)list->m_current, index, category);
                    }
                    else
                        FUN_005c9010((RHUnk005c9010Iterator &)list->m_current, index - previous, category);
                }
                else if (index < (previous + size) / 2)
                    FUN_005c9010((RHUnk005c9010Iterator &)list->m_current, index - previous, category);
                else
                {
                    list->m_current = list->end();
                    FUN_005c9010((RHUnk005c9010Iterator &)list->m_current, index - size, category);
                }
            }
            list->m_index = index;
            RHUnk00441dd0Record *value = *list->m_current;
            if (value->m_14 == record->m_0)
                total -= FUN_00440cf0(value);
            ++index;
        } while (--remaining != 0);
    }
    return total;
}

// Parked: target keeps three separate position temporaries (frame 0x30) and this in esi; VC6 shares one temporary.
// STUB: GAME 0x00441dd0
RHUnk00441dd0Record *RHArtificialMalignity::FUN_00441dd0()
{
    RHUnk00441dd0Record *record = new RHUnk00441dd0Record;
    record->m_0 = VirtualBase().m_actor;
    RHArtificialIntelligence &base = VirtualBase();
    int state = RHMalignityField<int>(&base, 0x14);
    if (state >= 0xac && state <= 0xad)
    {
        record->m_4 = base.FUN_004165e0(base.m_actor, true);
        void *actor = VirtualBase().m_actor;
        record->m_14 = RHMalignityField<int>(actor, 0x268) ? (*(RHMalignityNode **)RHMalignityField<void *>(actor, 0x264))->value : 0;
        record->m_18 = VirtualBase().FUN_004165e0(record->m_14, true);
        record->m_28 = RHMalignityHeading(record->m_14);
    }
    else
    {
        record->m_4 = RHMalignityField<RHMalignityPosition>(&base, 0xd0);
        record->m_14 = RHMalignityField<void *>(&VirtualBase(), 0x80);
        if (RHMalignityField<void *>(&VirtualBase(), 0x80))
        {
            record->m_18 = VirtualBase().FUN_004165e0(record->m_14, true);
            record->m_28 = RHMalignityHeading(record->m_14);
        }
    }
    return record;
}

// Parked 41.81% (best probed 44.65% with a hoisted local base): the target recomputes the virtual
// base/actor per access and keeps the `first` flag in a callee-saved register; the engine-array
// offset derivation and frame size also differ.
// STUB: GAME 0x00441f20
void RHArtificialMalignity::FUN_00441f20()
{
    int first = ((RHMalignityActorCalls *)VirtualBase().m_actor)->V130() == 0;
    ((RHElementActorNPC *)VirtualBase().m_actor)->FUN_00487aa0(0);
    if (M(unsigned char, 0x351) ||
        (((RHMalignityActorCalls *)VirtualBase().m_actor)->V130() == 0 &&
         RHMalignityField<unsigned char>(g_pEngine, 0x4aa8) &&
         !((RHMalignityActorCalls *)VirtualBase().m_actor)->Vf4()))
        VirtualBase().V00(0);

    RHMalignityTargetList &list = m_targets;
    list.Clear();
    int offset = first << 5;

    void **begin = RHMalignityField<void **>(g_pEngine, 0x4ccc + offset);
    unsigned short count = begin ? (unsigned short)(RHMalignityField<void **>(g_pEngine, 0x4cd0 + offset) - begin) : 0;
    if (count > 0)
    {
        int index = 0;
        unsigned remaining = count;
        do
        {
            void *element = RHMalignityField<void **>(g_pEngine, 0x4ccc + offset)[index];
            if (RHMalignityField<unsigned char>(element, 0x1ce) && RHMalignityField<int>(element, 0x254) == 0 &&
                VirtualBase().m_npcActor->FUN_0048a130(element) && FUN_0044afa0(element))
            {
                if (list.Find(static_cast<RHElementActorHuman *>(element)) == -1)
                    list.InsertLast(static_cast<RHElementActorHuman *>(element));
            }
            ++index;
        } while (--remaining != 0);
    }

    void *result = FUN_0043d780(0);
    B(void *, 0x80) = result;
    if (B(void *, 0x80))
    {
        VirtualBase().V10(4, 0xae);
        VirtualBase().FUN_00412cf0(VirtualBase().FUN_004165e0(B(void *, 0x80), true), 0x14, 1);
    }
    else
        VirtualBase().V00(0);
}


unsigned FUN_004820e0(unsigned command);

// STUB: GAME 0x00442190
void RHArtificialMalignity::FUN_00442190(RHElementActorHuman *opponent)
{
    int command = opponent->FUN_0046bd20();
    if (command != m_288 && command != m_28c && command != m_290)
        return;
    FUN_0044d400(command, true);

    int strike = FUN_004820e0(!opponent->m_134 ? 0x11b : opponent->m_134->m_24);
    unsigned short distance;
    switch (opponent->m_25c->GetStrikeKind(strike))
    {
    case 2: case 4: case 6:
        distance = opponent->m_25c->GetStrikeMaximalDistance(strike);
        break;
    default:
        distance = 0;
        break;
    }

    int response = VirtualBase().m_npcActor->FUN_00485240(true);
    switch (response)
    {
    case 0x34:
    {
        VirtualBase().FUN_0041a3e0();
        RHMalignityPosition destination;
        if (VirtualBase().m_npcActor->GetFightingAbility() >= 50 && distance &&
            FUN_00445210(VirtualBase().FUN_004165e0(opponent, true), distance + 20,
                         distance + 10, &destination, 1.0f) == true)
        {
            VirtualBase().V10(4, 0xec);
            Unk00412240(reinterpret_cast<const RHUnk00571160Position &>(destination),
                VirtualBase().m_npcActor->IsRider() ? 0x800 : 0x801, 1.0f);
            return;
        }
        RHUnk00584d60 *action = new RHUnk00584d60(1, 0x34, VirtualBase().m_npcActor);
        RHSequenceManager::Instance()->Unk0058a940("", 0, action);
        VirtualBase().V10(4, 0xa2);
        int delay = 10 + opponent->RHElement::m_50->FUN_005b84b0(
            !opponent->m_134 ? 0x11b : opponent->m_134->m_24);
        VirtualBase().Unk00416710(delay);
        break;
    }
    case 0x3b: case 0x3c: case 0x3d: case 0x3e: case 0x3f:
    case 0x40: case 0x41: case 0x42: case 0x43:
    {
        VirtualBase().SetReactionState(3);
        VirtualBase().V10(4, 0xa1);
        VirtualBase().FUN_0041a3e0();
        RHUnk00585ea0 *action = new RHUnk00585ea0(1, response, VirtualBase().m_npcActor,
            VirtualBase().m_npcActor->RHElementActorHuman::m_260.count ?
            VirtualBase().m_npcActor->RHElementActorHuman::m_260.head->next->data : 0);
        RHSequenceManager::Instance()->Unk0058a940("", 0, action);
        break;
    }
    }
}

// SIZE 0x3c
struct RHUnk004439a0Record
{
    RHMalignityPosition m_position; // 0x00
    int m_score; // 0x10
    RHSectorActorList m_actors; // 0x14
    void *m_target; // 0x38
};

static inline void RaiseThreat(RHUnk004439a0Record &current, int score, const RHMalignityPosition &position)
{
    if (current.m_score <= score)
    {
        current.m_score = score;
        current.m_position = position;
    }
}

// FUNCTION: GAME 0x00443500
bool RHArtificialMalignity::FUN_00443500()
{
    SBGeoVector2D direction = ((RHUnk005fc3b0 &)((RHElementActor *)VirtualBase().m_actor)->FUN_004135b0()).FUN_005fc8f0(false, 0.57357644f);
    short score = 0;
    unsigned short count = (unsigned short)RHMalignityField<RHMalignityList>(&VirtualBase(), 0x100).size();
    for (unsigned short index = 0; index < count; ++index)
    {
        RHMalignityList &list = RHMalignityField<RHMalignityList>(&VirtualBase(), 0x100);
        list.FUN_005c8e40(index);
        void *actor = list.m_current->value;
        if (actor == VirtualBase().m_actor)
            continue;
        if ((RHMalignityField<unsigned>(actor, 4) & 0x1f) != 0x14)
            continue;
        switch (RHMalignityField<int>((char *)actor + RHMalignityField<int *>(actor, 0x49c)[1], 0x4b0))
        {
        case 0xa7:
        case 0xa8:
        case 0xb0:
        case 0xb1:
        case 0xb2:
        case 0xb3:
        case 0xb4:
        case 0xb7:
        case 0xb8:
        case 0xb9:
        case 0xba:
        case 0xbb:
        case 0xbc:
            short facing = (short)direction.FUN_005fc660(FUN_0040ec20(((RHArtificialIntelligence *)((char *)this + ((int *)*(void **)this)[1]))->FUN_004165e0(actor, true), VirtualBase().FUN_004165e0(VirtualBase().m_actor, true)));
            if (facing > 0)
            {
                if (facing <= 200)
                    score += 200 - facing;
            }
            else if (facing >= -200)
                score += -200 - facing;
            break;
        }
    }
    return score > 0;
}

// SIZE 0x1c
struct RHUnk00443850Record
{
    void *m_actor; // 0x00
    undefined m_04[0x18]; // 0x04
};

// FUNCTION: GAME 0x004436e0
bool RHArtificialMalignity::FUN_004436e0(const RHUnk00443850Record *source, bool mode)
{
    RHUnk00443850Record entry = *source;
    void *actor = entry.m_actor;
    RHUnk004439a0Record *record = &RHMalignityField<RHUnk004439a0Record>((char *)actor + RHMalignityField<int *>(actor, 0x49c)[1], 0x708);
    int score = RHMalignityField<RHUnk004439a0Record>(&VirtualBase(), 0x26c).m_score;
    FUN_004439a0(record, 7);
    ((RHArtificialMalignity *)((char *)actor + 0x6e8))->FUN_004439a0(&RHMalignityField<RHUnk004439a0Record>(&VirtualBase(), 0x26c), 0);
    if (record->m_score <= score || record->m_score <= 2)
        return false;
    if (mode && score != 3)
        return false;
    VirtualBase().V10(3, 0x5a);
    RHMalignityField<void *>(&VirtualBase(), 0x90) = actor;
    void *target = RHMalignityField<void *>(&VirtualBase(), 0x90);
    RHArtificialIntelligence &base = VirtualBase();
    base.FUN_00412d60(base.FUN_004165e0(target, true),
        (int)RHMalignityField<float>(RHMalignityField<void *>(target, 0x50), 0x18), 0);
    RHMalignityField<RHMalignityPosition>(&VirtualBase(), 0xd0) = record->m_position;
    int threat = record->m_score;
    RaiseThreat(RHMalignityField<RHUnk004439a0Record>(&VirtualBase(), 0x26c), threat, RHMalignityField<RHMalignityPosition>(&VirtualBase(), 0xd0));
    ((RHArtificialIntelligence *)&VirtualBase())->Unk00416710(0x1e);
    return true;
}

// FUNCTION: GAME 0x00443850
bool RHArtificialMalignity::FUN_00443850(const RHUnk00443850Record *source)
{
    RHUnk00443850Record entry = *source;
    void *actor = entry.m_actor;
    RHUnk004439a0Record *record = &RHMalignityField<RHUnk004439a0Record>((char *)actor + RHMalignityField<int *>(actor, 0x49c)[1], 0x708);
    int score = RHMalignityField<RHUnk004439a0Record>(&VirtualBase(), 0x26c).m_score;
    FUN_004439a0(record, 7);
    if (record->m_score <= score || record->m_score < 2)
        return false;
    VirtualBase().V10(3, 0x95);
    RHMalignityField<void *>(&VirtualBase(), 0x90) = actor;
    void *target = RHMalignityField<void *>(&VirtualBase(), 0x90);
    RHArtificialIntelligence &base = VirtualBase();
    base.FUN_00412d60(base.FUN_004165e0(target, true),
        (int)RHMalignityField<float>(RHMalignityField<void *>(target, 0x50), 0x18), 0);
    RHMalignityField<RHMalignityPosition>(&VirtualBase(), 0xd0) = record->m_position;
    int threat = record->m_score;
    RaiseThreat(RHMalignityField<RHUnk004439a0Record>(&VirtualBase(), 0x26c), threat, RHMalignityField<RHMalignityPosition>(&VirtualBase(), 0xd0));
    ((RHArtificialIntelligence *)&VirtualBase())->Unk00416710(0x1e);
    return true;
}

// Parked 83%: the actor-cursor, target-notify and threat-copy loads keep swapped scratch registers.
// STUB: GAME 0x004439a0
void RHArtificialMalignity::FUN_004439a0(RHUnk004439a0Record *record, unsigned char flags)
{
    int count = record->m_actors.m_count;
    for (unsigned short index = 0; index < (unsigned short)count; ++index)
    {
        RHSectorActorList &actors = record->m_actors;
        actors.Unk005c8e40(index);
        void *actor = actors.m_cur.m_p->m_data;
        RHUnk004439a0Record &own = RHMalignityField<RHUnk004439a0Record>(&VirtualBase(), 0x26c);
        if (own.m_actors.Unk004b8f80((RHElementActor *)actor, true) == -1)
        {
            if (flags & 1)
            {
                RHSectorActorList &list = RHMalignityField<RHUnk004439a0Record>(&VirtualBase(), 0x26c).m_actors;
                ((RHAIUnk0044e8b0 *)&list)->FUN_00424410(RHMalignityIterator((RHMalignityNode *)list.m_head), (RHElementActor *)actor);
                list.m_valid = true;
            }
            ((RHMalignityActorCalls *)VirtualBase().m_actor)->FUN_0048ca20(actor, 1);
        }
    }
    if ((flags & 2) && record->m_target)
    {
        RHArtificialIntelligence &base = VirtualBase();
        if (!RHMalignityField<void *>(&base, 0x2a4))
        {
            RHMalignityField<void *>(&base, 0x2a4) = record->m_target;
            RHMalignityField<bool>(&base, 0x2a8) = false;
            VirtualBase().m_npcActor->FUN_0048c700(record->m_target, 4);
        }
    }
    if (flags & 4)
    {
        RHMalignityPosition position = record->m_position;
        int score = record->m_score;
        RHUnk004439a0Record &own = RHMalignityField<RHUnk004439a0Record>(&VirtualBase(), 0x26c);
        if (own.m_score <= score)
        {
            own.m_score = score;
            own.m_position = position;
        }
    }
}

// FUNCTION: GAME 0x00443af0
void RHArtificialMalignity::FUN_00443af0(unsigned value)
{
    void *target;
    if (RHMalignityField<RHSectorActorList>(&VirtualBase(), 0x2b4).m_count > 0)
    {
        RHSectorActorList &threats = RHMalignityField<RHSectorActorList>(&VirtualBase(), 0x2b4);
        threats.Unk005c8e40(0);
        target = threats.m_cur.m_p->m_data;
        if ((RHMalignityField<unsigned>(target, 4) & 0x1f) == 0x14 &&
            RHMalignityField<int>(RHMalignityField<void *>(target, 0xa1c), 0x58) == 0 && target)
            goto selected;
    }
    target = FUN_00443e20(((RHMalignityActorCalls *)VirtualBase().m_actor)->V130(), 200, 2, 0);
selected:
    VirtualBase().FUN_0041a140(RHMalignityField<RHMalignityPosition>(&VirtualBase(), 0xd0), value);
    VirtualBase().V10(3, 0x73);
    if (!target)
        ((RHArtificialIntelligence *)&VirtualBase())->Unk00412f70((RHMalignityField<short>(RHMalignityField<void *>(VirtualBase().m_actor, 0x50), 0xd8) + 5) % 16, 0);
    else
    {
        RHArtificialIntelligence &own = VirtualBase();
        own.FUN_00412d60(own.FUN_004165e0(target, true),
            (int)RHMalignityField<float>(RHMalignityField<void *>(target, 0x50), 0x18), 0);
    }
    ((RHArtificialIntelligence *)&VirtualBase())->Unk00416710(0x14);
}

// FUNCTION: GAME 0x00443c40
void *RHArtificialMalignity::FUN_00443c40(void *value)
{
    int team = ((RHMalignityActorCalls *)VirtualBase().m_actor)->V130();
    unsigned short count = (unsigned short)RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4d00)[team].actors.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        RHElementActorNPC *actor = static_cast<RHElementActorNPC *>(RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4d00)[team].actors[index]);
        if (RHMalignityField<int>(RHMalignityField<void *>(actor, 0xa1c), 0x58) == 1 && actor->AvailableForReaction() &&
            VirtualBase().m_npcActor->FUN_0048a130(actor) &&
            !RHMalignityField<bool>((char *)actor + RHMalignityField<int *>(actor, 0x49c)[1], 0x660) &&
            !actor->FUN_0048c8e0(value, 1))
            return actor;
    }
    return 0;
}

bool FUN_0040eda0(const RHMalignityPosition *value, RHMalignityPosition other);

// FUNCTION: GAME 0x00443d10
void *RHArtificialMalignity::FUN_00443d10(const RHMalignityPosition *position)
{
    int team = ((RHMalignityActorCalls *)VirtualBase().m_actor)->V130();
    unsigned short count = (unsigned short)RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4d00)[team].actors.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        RHMalignityActorCalls *actor = (RHMalignityActorCalls *)RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4d00)[team].actors[index];
        if (RHMalignityField<int>(RHMalignityField<void *>(actor, 0xa1c), 0x58) == 1 && actor->V11c() &&
            VirtualBase().m_npcActor->FUN_0048a130(actor) &&
            !RHMalignityField<bool>((char *)actor + RHMalignityField<int *>(actor, 0x49c)[1], 0x660) &&
            FUN_0040eda0(&RHMalignityField<RHMalignityPosition>((char *)actor + RHMalignityField<int *>(actor, 0x49c)[1], 0x56c), *position))
            return actor;
    }
    return 0;
}

// FUNCTION: GAME 0x00443e20
void *RHArtificialMalignity::FUN_00443e20(int team, unsigned short radius, unsigned char flags, int type)
{
    unsigned best = radius * radius;
    void *result = 0;
    unsigned short count = (unsigned short)RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4cc0)[team].actors.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        RHMalignityActorCalls *actor = (RHMalignityActorCalls *)RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4cc0)[team].actors.m_first[index];
        bool eligible = (void *)actor != VirtualBase().m_actor;
        eligible &= !actor->V48();
        eligible &= !RHMalignityField<bool>(actor, 0x1ce) & RHMalignityField<bool>(actor, 0x12);
        if ((type == 3 || ((RHMalignityField<unsigned>(actor, 4) & 0x1f) == 0x14 &&
                           RHMalignityField<int>(RHMalignityField<void *>(actor, 0xa1c), 0x58) == type)) &&
            eligible)
        {
            if ((flags & 1) && ((RHMalignityField<unsigned>(actor, 4) & 0xf) != 4 ||
                                RHMalignityField<int>((char *)actor + RHMalignityField<int *>(actor, 0x49c)[1], 0x4a8) != 1))
                continue;
            if (flags & 2)
            {
                if ((RHMalignityField<unsigned>(actor, 4) & 0xf) != 4)
                    continue;
                switch (RHMalignityField<int>((char *)actor + RHMalignityField<int *>(actor, 0x49c)[1], 0x4a8))
                {
                case 1:
                    break;
                case 3:
                    if (RHMalignityField<int>((char *)actor + RHMalignityField<int *>(actor, 0x49c)[1], 0x4b0) == 0x6d)
                        break;
                default:
                    continue;
                }
            }
            unsigned distance = (unsigned)VirtualBase().FUN_0041a010(actor);
            if (distance <= best)
            {
                best = distance;
                result = actor;
            }
        }
    }
    return result;
}

static inline RHSectorBuilding *FormationBuilding(RHElementActorNPC *actor)
{
    RHSector *sector = static_cast<RHSector *>(actor->m_50->m_dc);
    return RHMalignitySectorFlag(sector, 13) ? static_cast<RHSectorBuilding *>(sector) : 0;
}

// STUB: GAME 0x00443fa0
bool RHArtificialMalignity::CanPutSoldiersInThisDirection(const SBGeoPoint2D &origin, unsigned short heading,
    unsigned short count, SBList<RHMalignityPosition> &positions)
{
    RHUnk005fc3b0 forward, side, rowStep;
    SBGeoPoint2D center, candidate;
    unsigned short width = 3;
    if (count > 1)
        while (count % width == 1)
            ++width;

    forward.Unk005fcd40(heading, 0.57357645f);
    forward.FUN_005fc4d0(50.0f);
    rowStep.Unk005fcd40(heading, 0.57357645f);
    rowStep.FUN_005fc4d0(30.0f);
    side.Unk005fcd40((heading + 4) % 16, 0.57357645f);
    side.FUN_005fc4d0(50.0f);

    unsigned short layer;
    void *area;
    if (FormationBuilding(m_npcActor))
    {
        RHUnk0051aa00 *gate = static_cast<RHUnk0051aa00 *>(m_1d0);
        layer = gate->m_14;
        area = gate->m_0c;
    }
    else
    {
        layer = m_npcActor->m_50->Layer();
        area = m_npcActor->m_50->m_dc;
    }
    center = origin.Unk005fc190(forward);
    positions.RemoveAll();
    for (unsigned short index = 0; index < count; ++index)
    {
        unsigned short row = index / width;
        unsigned short column = index % width;
        short offset = column & 1 ? (column + 1) / 2 : -(column / 2);
        candidate = center.Unk005fc190((float)offset * side).Unk005fc190((float)row * rowStep);
        if (!g_unk0x6c0a9c->Unk004f9170(origin, candidate, layer, &m_npcActor->m_50->Box()))
            return false;
        RHMalignityPosition position = {candidate.m_x, candidate.m_y, area, layer};
        positions.InsertLastInline(position);
    }
    return true;
}

#include "RHElementActorSoldierCore.h"

// FUNCTION: GAME 0x00444440
void RHArtificialMalignity::ForceAttentiveMode(bool attentive)
{
    M(bool, 0x346) = attentive;
    if (attentive)
    {
        ((RHElementActorSoldier *)VirtualBase().m_actor)->SetAttentiveMode(true, false);
        void *actor = m_actor;
        int offset = (*(int **)this)[1];
        RHArtificialIntelligence *base = (RHArtificialIntelligence *)((char *)this + offset);
        if (RHMalignityField<int>(actor, 0x658) == 0 &&
            RHMalignityField<unsigned>(g_pEngine, 0x4a94) > 1)
            base->SetMusicState(1, 0);
    }
}

#include "RHWaypoint.h"
#include "SBListTraversal.h"

struct RHMalignityOwnedList
{
    std::list<RHMalignityPosition *> m_list;
    std::list<RHMalignityPosition *>::iterator m_current;
    void FUN_004e65b0();
};

DECOMP_SIZE_ASSERT(RHMalignityOwnedList, 0x10)

DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_checkpointWaypoint) == 0x52)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_stateBeforeCharly) == 0x184)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_substateBeforeCharly) == 0x188)

static inline RHMalignityPosition CharlyWaypointPosition(const RHPath &path, unsigned short index)
{
    RHUnk00571160Position waypoint = (*path.m_4)[index]->Position();
    RHMalignityPosition position = {waypoint.x, waypoint.y, waypoint.area, (unsigned short)waypoint.layer};
    return position;
}

static inline const RHUnk00571160Position &FirstCharlyPosition(SBListAutoDelete<RHMalignityPosition *> &positions)
{
    positions.Seek(0);
    return reinterpret_cast<const RHUnk00571160Position &>(**positions.m_current);
}

// STUB: GAME 0x004444a0
void RHArtificialMalignity::SearchCharly()
{
    SetReactionState(2);
    if (m_soldierProfile->m_58 == 1)
    {
        FUN_0043cec0();
        return;
    }
    Unk00418c40(0x15, 0);
    reinterpret_cast<RHMalignityOwnedList *>(&m_150)->FUN_004e65b0();
    m_150.m_dirty = true;
    m_7e = false;
    m_reactionAction = 4;
    M(bool, 0xcd) = true;
    RHElementActorNPC *charly = static_cast<RHElementActorNPC *>(m_1fc);
    if (!charly)
    {
        VirtualBase().V00(0);
        return;
    }
    if (!charly->m_hasWaypoints)
    {
        RHMalignityPosition *post = new RHMalignityPosition;
        memcpy(post, &static_cast<RHElementActorNPC *>(m_1fc)->m_4dc, sizeof(*post));
        m_150.insert(m_150.end(), post);
        m_150.m_dirty = true;
    }
    else
    {
        RHPath &path = charly->m_30;
        RHMalignityPosition origin = FUN_004165e0(m_npcActor, true);
        float bestDistance = 65432.0f;
        unsigned short nearest = 0;
        unsigned short count = path.GetWaypointCount();
        for (unsigned short index = 0; index < count; ++index)
        {
            float distance;
            {
                const SBGeoPoint2D &point = FUN_00412160((*path.m_4)[index]);
                RHMalignityPosition sample = {point.m_x, point.m_y};
                distance = FUN_0040ec20(sample, origin).FUN_005fc700(1.0f);
            }
            if (distance < bestDistance)
            {
                nearest = index;
                bestDistance = distance;
            }
        }
        path.Unk005505b0(nearest);
        RHMalignityPosition current = CharlyWaypointPosition(path, nearest);
        unsigned short next = (nearest + 1) % count;
        RHMalignityPosition successor = CharlyWaypointPosition(path, next);
        bool pastCurrent = FUN_0040ec20(current, origin).FUN_005fc660(FUN_0040ec20(successor, current)) < 0.0f;
        int first = pastCurrent ? next : nearest;
        for (int offset = 0; offset < count; ++offset)
        {
            RHMalignityPosition *position = new RHMalignityPosition;
            *position = CharlyWaypointPosition(path, (first + offset) % count);
            m_150.push_back(position);
            m_150.m_dirty = true;
        }
    }
    VirtualBase().V10(3, 0x80);
    SetMusicState(1, 0);
    if ((int)m_150.size() > 1)
        Unk00412240(FirstCharlyPosition(m_150), 0x401, 1.0f);
    else
        Unk00412240(FirstCharlyPosition(m_150), 1, 1.0f);
}

inline float RHMalignityActorHeight(void *actor)
{
    return RHMalignityField<float>(RHMalignityField<void *>(actor, 0x50), 0x18);
}

static inline void FaceStimulusActor(RHArtificialIntelligence &ai, RHElement *target)
{
    ai.FUN_00412d60(ai.FUN_004165e0(target, true), (short)RHMalignityActorHeight(target), 0);
}

// STUB: GAME 0x00444bb0
void RHArtificialMalignity::EventSeesCharlyStandardProcedure(RHElementActorNPC *charly)
{
    if (m_0c == 3)
    {
        switch (m_soldierProfile->m_58)
        {
        case 0:
            if (m_reactionTarget && charly->m_kind5 == 0x14 &&
                static_cast<RHElementActorSoldier *>(charly)->m_soldierProfile->m_58 == 0 &&
                !RHMalignityField<bool>(charly, 0x874))
            {
                m_reactionFlags &= ~0x10;
                int substate = charly->CurrentAIState();
                if ((substate >= 0x85 && substate <= 0x88) || substate == 0xf5)
                {
                    VirtualBase().V00(0);
                    return;
                }
                VirtualBase().V10(3, 0x83);
                FUN_004450a0(charly);
                Unk00418c40(0x17, 0x100);
                VirtualBase().m_84 = reinterpret_cast<unsigned long>(charly);
                FaceStimulusActor(VirtualBase(), reinterpret_cast<RHElementActorNPC *>(VirtualBase().m_84));
                return;
            }
            break;
        case 1:
            if ((m_14 >= 0x89 && m_14 <= 0x8a) || RHMalignityField<bool>(charly, 0x874))
                return;
            FUN_004450a0(charly);
            if (charly->m_kind5 == 0x14 &&
                static_cast<RHElementActorSoldier *>(charly)->m_soldierProfile->m_58 == 0)
            {
                Unk00418c40(0x17, 0);
                reinterpret_cast<RHMalignityAlertCalls &>(static_cast<RHArtificialIntelligence &>(*charly))
                    .FUN_0042c890(0x2a, m_npcActor);
                m_reactionTarget = charly;
                FaceStimulusActor(VirtualBase(), m_reactionTarget);
                VirtualBase().V10(3, 0x89);
                Unk00416710(10);
                return;
            }
            break;
        }
        Unk00418c40(0x17, 0);
    }
    m_aa = 0;
    FUN_0041a300(0);
    if (m_checkpointWaypoint != 0xffff)
    {
        RHElementActorNPC *partner = static_cast<RHElementActorNPC *>(VirtualBase().m_200);
        if (partner && m_7e)
        {
            bool resume = true;
            if (partner->RHArtificialIntelligence::m_0c == 1)
            {
                if (partner->m_7e)
                    resume = (unsigned char)partner->m_30.m_0 == m_checkpointWaypoint;
                else
                    resume = partner->CurrentAIState() == 0xd &&
                             (unsigned char)partner->m_30.m_1 == m_checkpointWaypoint;
            }
            if (resume)
            {
                VirtualBase().V10(1, 0xf);
                Unk00410010(false);
                return;
            }
            SBList<void *> &waiting = reinterpret_cast<SBList<void *> &>(partner->m_208);
            void *actor = m_npcActor;
            if (waiting.Find(actor) == -1)
                waiting.InsertLastInline(actor);
            VirtualBase().V10(1, 0x16);
            Unk00416710(20);
            return;
        }
    }
    m_npcActor->FUN_0048d020();
    SetMusicState(0, 0);
    FaceStimulusActor(VirtualBase(), charly);
    if (m_0c == 1)
        VirtualBase().V10(1, 0x15);
    else
    {
        m_stateBeforeCharly = m_0c;
        m_substateBeforeCharly = m_14;
        FUN_004450a0(charly);
        VirtualBase().V10(3, 0x82);
    }
    Unk00416710(50);
}

// FUNCTION: GAME 0x004450a0
void RHArtificialMalignity::FUN_004450a0(void *target)
{
    RHMalignityActorCalls **first = RHMalignityField<RHMalignityActorCalls **>(g_pEngine, 0x495c);
    unsigned short count;
    if (!first)
        count = 0;
    else
        count = RHMalignityField<RHMalignityActorCalls **>(g_pEngine, 0x4960) - first;
    for (unsigned short index = 0; index < count; ++index)
    {
        RHElementActorNPC *actor = RHMalignityField<RHElementActorNPC **>(g_pEngine, 0x495c)[index];
        if ((RHMalignityField<unsigned>(actor, 4) & 0x1f) == 0x14 && (void *)actor != VirtualBase().m_actor && actor != target &&
            (RHMalignityField<int>(M(void *, 0x334), 0x58) == 1 || actor != RHMalignityField<void *>(&VirtualBase(), 0x90)))
        {
            if (actor->IsDetecting180Degrees(static_cast<RHElementActorHuman *>(target)) ||
                (target != VirtualBase().m_actor && actor->IsDetecting180Degrees(VirtualBase().m_npcActor)))
                ((RHMalignityAlertCalls *)((char *)actor + RHMalignityField<int *>(actor, 0x49c)[1] + 0x49c))->FUN_0042c890(0x2c, target);
        }
    }
}

// FUNCTION: GAME 0x00445180
void RHArtificialMalignity::FUN_00445180(void *value)
{
    VirtualBase().FUN_0041a3e0();
    RHUnk00585ea0 *action = new RHUnk00585ea0(1, 0x23, *(void **)((char *)&VirtualBase() + 4), value);
    RHSequenceManager::Instance()->Unk0058a940("", 0, action);
}

class RHMalignityHeadingPoint : public SBGeoPoint2D
{
public:
    unsigned char FUN_005fcc50(float value) const;
};





// FUNCTION: GAME 0x00445510
bool RHArtificialMalignity::FUN_00445510(RHMalignityPosition position, void *actor)
{
    RHUnk005fc3b0 direction;
    if (M(void *, 0x228))
        return false;
    if (((RHMalignityActorCalls *)VirtualBase().m_actor)->V130() == 0 &&
        RHMalignityField<bool>(g_pEngine, 0x4aa8) && !((RHMalignityActorCalls *)VirtualBase().m_actor)->Vf4())
        return false;
    direction.FUN_005fc430(FUN_0040ec20(position, VirtualBase().FUN_004165e0(actor, true)));
    float distance = direction.Unk005fc6d0(0.57357645f);
    unsigned short heading = RHMalignityHeading(actor);
    float radius;
    unsigned relativeHeading = (direction.FUN_005fcc50(0.57357645f) - heading) & 15;
    switch (relativeHeading)
    {
    case 0:
        switch (RHMalignityField<int>(actor, 0x144))
        {
        case 3:
        case 9:
            radius = 300.0f;
            break;
        case 2:
        case 8:
        case 14:
            radius = 250.0f;
            break;
        default:
            goto radius100;
        }
        break;
    case 1:
    case 15:
        switch (RHMalignityField<int>(actor, 0x144))
        {
        case 2:
        case 8:
        case 14:
            goto radius100;
        case 3:
        case 9:
            radius = 250.0f;
            break;
        default:
            radius = 100.0f;
            break;
        }
        break;
    case 2:
    case 14:
        switch (RHMalignityField<int>(actor, 0x144))
        {
        case 3:
        case 9:
            radius = 180.0f;
            break;
        case 2:
        case 8:
        case 14:
radius100:
            radius = 150.0f;
            break;
        default:
            radius = 100.0f;
            break;
        }
        break;
    case 3:
    case 4:
    case 12:
    case 13:
        radius = 100.0f;
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        radius = 80.0f;
        break;
    default:
        radius = distance;
        break;
    }
    return distance < radius * radius;
}

class RHMalignityRemarkCalls
{
public:
    void Unk00418c40(int remark, unsigned flags);
};

// STUB: GAME 0x004457c0
void RHArtificialMalignity::FUN_004457c0(const RHMalignityPosition &position)
{
    if (!FUN_00438cb0(15, 0))
        return;
    M(unsigned short, 0x10) = M(unsigned short, 0x14);
    RHArtificialIntelligence &ai = VirtualBase();
    RHElementObject *pending = ai.m_1f8;
    if (pending)
    {
        SBList<RHElementObject *> &list = ai.m_1d4;
        int count = list.Count();
        list.m_20 = pending;
        list.m_searching = true;
        list.m_current = list.begin();
        int index = 0;
        for (; index < count; ++index, ++list.m_current)
            if (*list.m_current == list.m_20)
                break;
        if (index < count)
        {
            list.m_found = index;
            list.m_dirty = false;
            list.m_index = index;
        }
        else
        {
            list.m_dirty = true;
            list.m_found = -1;
        }
        if (list.m_found == -1)
        {
            list.insert(list.end(), ai.m_1f8);
            list.m_dirty = true;
        }
        m_1f8 = 0;
    }
    VirtualBase().FUN_0041a3e0();
    VirtualBase().m_reactionPosition = position;
    VirtualBase().V10(2, 0x25);
    VirtualBase().Unk00418c40(((RHMalignityActorCalls *)VirtualBase().m_actor)->Vf8() ? 0x75 : 0x25, 0);
    VirtualBase().FUN_00412d60(VirtualBase().m_reactionPosition, -1, 0);
    VirtualBase().SetReactionState(2);
    ((RHArtificialIntelligence *)&VirtualBase())->Unk00416710(50);
}

template <bool InlineHead>
struct RHMalignityEraseList : public RHMalignityList
{
    RHMalignityNode *At(int wanted)
    {
        FUN_005c8e40(wanted);
        return m_current;
    }
    RHMalignityNode *SeekAt(int wanted)
    {
        SeekErase(wanted);
        return m_current;
    }
    RHMalignityCursor &Cursor() { return *(RHMalignityCursor *)&m_current; }
    RHMalignityCursor Begin() { return RHMalignityCursor(m_head->next); }
    RHMalignityCursor &SetCursor(RHMalignityCursor position)
    {
        Cursor() = position;
        return Cursor();
    }
    void SeekErase(int wanted)
    {
        int count = m_count;
        if (m_dirty)
        {
            if (wanted <= (count + 1) / 2)
            {
                std::bidirectional_iterator_tag category;
                if (InlineHead)
                    FUN_005c9010((RHUnk005c9010Iterator &)SetCursor(Begin()), wanted, category);
                else
                    FUN_005c9010((RHUnk005c9010Iterator &)(Cursor() = RHMalignityCursor((RHMalignityNode *)((RHUnk0046eb30 *)this)->FUN_0046eb80().node)), wanted, category);
            }
            else
            {
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)(Cursor() = RHMalignityCursor(*(RHMalignityNode *volatile *)&m_head)), wanted - count, category);
            }
            m_dirty = false;
            m_index = wanted;
        }
        else
        {
            int previous = m_index;
            if (wanted != previous)
            {
                if (wanted < previous)
                {
                    if (wanted < (previous + 1) / 2)
                    {
                        std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)(Cursor() = RHMalignityCursor(InlineHead ? (*(RHMalignityNode *volatile *)&m_head)->next : (RHMalignityNode *)((RHUnk0046eb30 *)this)->FUN_0046eb80().node)), wanted, category);
                    }
                    else
                    {
                        std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)Cursor(), wanted - previous, category);
                    }
                }
                else
                {
                    if (wanted < (previous + count) / 2)
                    {
                        std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)Cursor(), wanted - previous, category);
                    }
                    else
                    {
                        std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)(Cursor() = RHMalignityCursor(*(RHMalignityNode *volatile *)&m_head)), wanted - count, category);
                    }
                }
                m_index = wanted;
            }
        }
    }
};

// FUNCTION: GAME 0x004459b0
void RHArtificialMalignity::FUN_004459b0()
{
    unsigned count = M(RHMalignityList, 0x194).m_count;
    for (unsigned index = 0; (unsigned short)index < (unsigned short)count; ++index)
    {
        RHMalignityList &list = M(RHMalignityList, 0x194);
        list.FUN_005c8e40((unsigned short)index);
        if (!RHMalignityField<bool>(list.m_current->value, 0x12))
        {
            RHMalignityEraseList<false> &removed = RHMalignityField<RHMalignityEraseList<false> >(this, 0x194);
            removed.SeekErase((unsigned short)index);
            ((RHUnk0046eb30 *)&removed)->erase(*(RHScriptIter *)&removed.m_current);
            removed.m_dirty = true;
            index += 0xffff;
            count += 0xffff;
        }
    }
    void *&target = RHMalignityField<void *>(&VirtualBase(), 0x8c);
    if (target && !RHMalignityField<bool>(target, 0x12))
        target = 0;
}

// Parked: cached-list iterator temporaries and erase argument scheduling differ.
// STUB: GAME 0x00445b40
void RHArtificialMalignity::FUN_00445b40()
{
    unsigned count = RHMalignityField<RHMalignityList>(VirtualBase().m_actor, 0x56c).m_count;
    for (unsigned index = 0; (unsigned short)index < (unsigned short)count; ++index)
    {
        RHMalignityList &list = RHMalignityField<RHMalignityList>(VirtualBase().m_actor, 0x56c);
        list.FUN_005c8e40((unsigned short)index);
        void *&value = list.m_current->value;
        if (FUN_0041a0b0(value) < g_unk0x00677564 && RHMalignityField<int>(value, 0xb0) == 8)
        {
            RHMalignityEraseList<false> &removed = RHMalignityField<RHMalignityEraseList<false> >(VirtualBase().m_actor, 0x56c);
            removed.SeekErase((unsigned short)index);
            ((RHUnk0046eb30 *)&removed)->erase(*(RHScriptIter *)&removed.m_current);
            removed.m_dirty = true;
            index += 0xffff;
            count += 0xffff;
        }
    }
    RHMalignityList &list = M(RHMalignityList, 0x194);
    RHMalignityNode *head = list.m_head;
    RHMalignityNode *current = head->next;
    while (current != head)
    {
        RHMalignityNode *removed = current;
        current = current->next;
        removed->previous->next = removed->next;
        removed->next->previous = removed->previous;
        operator delete(removed);
        --list.m_count;
    }
    list.m_dirty = true;
}

class RHMalignityGuardCalls
{
public:
    void FUN_0049fbb0(void *actor);
};

#include "RHFastFindArcheryArray.h"

class RHMalignityTargetCalls
{
public:
    virtual void V000() = 0;
    virtual void V004() = 0;
    virtual void V008() = 0;
    virtual void V00c() = 0;
    virtual void V010() = 0;
    virtual void V014() = 0;
    virtual void V018() = 0;
    virtual void V01c() = 0;
    virtual void V020() = 0;
    virtual void V024() = 0;
    virtual void V028() = 0;
    virtual void V02c() = 0;
    virtual void V030() = 0;
    virtual void V034() = 0;
    virtual void V038() = 0;
    virtual void V03c() = 0;
    virtual void V040() = 0;
    virtual void V044() = 0;
    virtual bool V048() = 0;
    virtual void V04c() = 0;
    virtual void V050() = 0;
    virtual void V054() = 0;
    virtual void V058() = 0;
    virtual void V05c() = 0;
    virtual void V060() = 0;
    virtual void V064() = 0;
    virtual unsigned V068() = 0;
    virtual void V06c() = 0;
    virtual void V070() = 0;
    virtual void V074() = 0;
    virtual void V078() = 0;
    virtual void V07c() = 0;
    virtual void V080() = 0;
    virtual void V084() = 0;
    virtual void V088() = 0;
    virtual void V08c() = 0;
    virtual void V090() = 0;
    virtual void V094() = 0;
    virtual void V098() = 0;
    virtual void V09c() = 0;
    virtual void V0a0() = 0;
    virtual void V0a4() = 0;
    virtual void V0a8() = 0;
    virtual void V0ac() = 0;
    virtual void V0b0() = 0;
    virtual void V0b4() = 0;
    virtual void V0b8() = 0;
    virtual void V0bc() = 0;
    virtual void V0c0() = 0;
    virtual void V0c4() = 0;
    virtual void V0c8() = 0;
    virtual void V0cc() = 0;
    virtual void V0d0() = 0;
    virtual void V0d4() = 0;
    virtual void V0d8() = 0;
    virtual void V0dc() = 0;
    virtual void V0e0() = 0;
    virtual void V0e4() = 0;
    virtual void V0e8() = 0;
    virtual void V0ec() = 0;
    virtual void V0f0() = 0;
    virtual void V0f4() = 0;
    virtual bool V0f8() = 0;
    virtual void V0fc() = 0;
    virtual void V100() = 0;
    virtual void V104() = 0;
    virtual void V108() = 0;
    virtual void V10c() = 0;
    virtual void V110() = 0;
    virtual void V114() = 0;
    virtual void V118() = 0;
    virtual void V11c() = 0;
    virtual bool V120() = 0;
    virtual void V124() = 0;
    virtual void V128() = 0;
    virtual void V12c() = 0;
    virtual int V130() = 0;
    virtual void V134() = 0;
    virtual void V138() = 0;
    virtual void V13c() = 0;
    virtual void V140() = 0;
    virtual void V144() = 0;
    virtual void V148() = 0;
    virtual void V14c() = 0;
    virtual void V150() = 0;
    virtual void V154() = 0;
    virtual void V158() = 0;
    virtual void V15c() = 0;
    virtual void V160() = 0;
    virtual void V164() = 0;
    virtual bool V168() = 0;
    unsigned m_04;
};

// FUNCTION: GAME 0x004460f0
bool RHArtificialMalignity::FUN_004460f0()
{
    int team = ((RHMalignityActorCalls *)VirtualBase().m_actor)->V130();
    unsigned short count = (unsigned short)RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4d00)[team].actors.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        void *actor = RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4d00)[team].actors[index];
        int state = RHMalignityField<int>((char *)actor + RHMalignityField<int *>(actor, 0x49c)[1], 0x4b0);
        if (state >= 0x29 && state <= 0x34 && state != 0x29 && VirtualBase().m_actor != actor &&
            VirtualBase().m_npcActor->IsDetecting180Degrees(static_cast<RHElementActorHuman *>(actor)))
            return true;
    }
    return false;
}

// FUNCTION: GAME 0x004461a0
void RHArtificialMalignity::FUN_004461a0(void *target, void *actor)
{
    if (!VirtualBase().m_npcActor->IsDetecting180Degrees(static_cast<RHElementActorHuman *>(actor)))
        return;
    if (target != RHMalignityField<void *>(&VirtualBase(), 0x8c))
    {
        RHSectorActorList &targets = M(RHSectorActorList, 0x194);
        targets.FindForward((RHElementActor *)target);
        if (targets.m_searchIndex == -1)
            return;
    }
    if (!FUN_00438cb0(9, false))
        return;
    if (!FUN_004468a0())
    {
        RHMalignityList &list = M(RHMalignityList, 0x1dc);
        ((RHAIUnk0044e8b0 *)&list)->FUN_0044e8b0(RHMalignityIterator(list.m_head->next), RHMalignityIterator(list.m_head));
        list.m_dirty = true;
        FUN_004469e0();
        return;
    }
    switch (RHMalignityField<int>(&VirtualBase(), 0x14))
    {
    case 0x29:
    case 0x2a:
    case 0x2b:
    case 0x2c:
    {
        ((RHArtificialIntelligence *)&VirtualBase())->Unk00410600();
        RHArtificialIntelligence &base = VirtualBase();
        base.FUN_00412d60(base.FUN_004165e0(actor, true),
            (int)RHMalignityField<float>(RHMalignityField<void *>(actor, 0x50), 0x18), 0);
        VirtualBase().SetReactionState(2);
        VirtualBase().V10(2, 0x2d);
        RHSectorActorList &list = M(RHSectorActorList, 0x1dc);
        if (list.Unk004b8f80((RHElementActor *const &)actor, true) == -1)
        {
            ((RHAIUnk0044e8b0 *)&list)->FUN_00424410(RHMalignityIterator((RHMalignityNode *)list.m_head), actor);
            list.m_valid = true;
        }
        FUN_00438620(0x1e);
        RHMalignityField<void *>(&VirtualBase(), 0x84) = actor;
        return;
    }
    case 0x2d:
    case 0x2e:
    case 0x2f:
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    {
        RHSectorActorList &list = M(RHSectorActorList, 0x1dc);
        if (list.Unk004b8f80((RHElementActor *const &)actor, true) == -1)
            ((RHMalignityList *)&list)->InsertLast(actor);
        return;
    }
    }
}

// FUNCTION: GAME 0x00446700
void RHArtificialMalignity::FUN_00446700()
{
    int team = ((RHMalignityActorCalls *)VirtualBase().m_actor)->V130();
    RHSectorActorList &list = M(RHSectorActorList, 0x1dc);
    ((RHAIUnk0044e8b0 *)&list)->FUN_0044e8b0(RHMalignityIterator((RHMalignityNode *)list.m_head->m_next), RHMalignityIterator((RHMalignityNode *)list.m_head));
    list.m_valid = true;
    unsigned short count = RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4d00)[team].actors.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        RHMalignityTargetCalls *actor = (RHMalignityTargetCalls *)RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4d00)[team].actors[index];
        if ((void *)actor == VirtualBase().m_actor || RHMalignityField<bool>(actor, 0x1ce) ||
            ((RHMalignityTargetCalls *)actor)->V048() || !VirtualBase().m_npcActor->FUN_0048a130(actor))
            continue;
        int state = RHMalignityField<int>((char *)actor + RHMalignityField<int *>(actor, 0x49c)[1], 0x4b0);
        if (state < 0x29 || state > 0x34)
            continue;
        void *value = actor;
        list.FindForward((RHElementActor *)value);
        if (list.m_searchIndex == -1)
            ((RHMalignityList *)&list)->InsertLast(value);
    }
}

// FUNCTION: GAME 0x0042ff90
void RHArtificialMalignity::FUN_0042ff90()
{
    if (RHMalignityField<void *>(VirtualBase().m_actor, 0x268))
    {
        RHUnk00584d60 *action = new RHUnk00584d60(1, 0x33, VirtualBase().m_actor);
        RHSequenceManager::Instance()->Unk0058a940("", 0, action);
    }
}

// Parked at 0.7739: extra stack slot and list-search register/scheduling residuals.
// STUB: GAME 0x00430020
void RHArtificialMalignity::FUN_00430020()
{
    RHMalignityTargetList &list = m_targets;
    for (RHMalignityTargetList::iterator node = list.begin(); node != list.end();)
        node = list.erase(node);
    list.m_dirty = true;
    unsigned short count = RHMalignityField<RHMalignityList>(VirtualBase().m_actor, 0x504).size();
    for (unsigned short i = 0; i < count; ++i)
    {
        RHMalignityList &weapons = RHMalignityField<RHMalignityList>(VirtualBase().m_actor, 0x504);
        weapons.FUN_005c8e40(i);
        if (RHMalignityField<bool>(weapons.m_current, 0x12))
        {
            void *value = ((RHMalignityActorCalls *)VirtualBase().m_actor)->FUN_0048ee90(i);
            if (!((RHMalignityTargetCalls *)value)->V048())
            {
                if (list.Find(static_cast<RHElementActorHuman *>(value)) == -1)
                    list.InsertLast(static_cast<RHElementActorHuman *>(value));
            }
        }
    }
}

// GLOBAL: GAME 0x00677564
float g_unk0x00677564 = 500.0f;

// FUNCTION: GAME 0x00430170
bool RHArtificialMalignity::FUN_00430170(RHMalignityList &list, int team)
{
    ((RHAIUnk0044e8b0 *)&list)->FUN_0044e8b0(RHMalignityIterator(list.m_head->next), RHMalignityIterator(list.m_head));
    list.m_dirty = true;
    bool included;
    if (team == ((RHMalignityActorCalls *)VirtualBase().m_actor)->V130())
    {
        void *actor = VirtualBase().m_actor;
        ((RHAIUnk0044e8b0 *)&list)->FUN_00424410(RHMalignityIterator(list.m_head), actor);
        list.m_dirty = true;
        included = true;
    }
    else
        included = false;
    unsigned count = RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4cc0)[team].actors.size();
    for (unsigned short index = 0; index < (unsigned short)count; ++index)
    {
        void *actor = RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4cc0)[team].actors[index];
        if (VirtualBase().FUN_0041a0b0(actor) < g_unk0x00677564 &&
            (!included || RHMalignityField<void *>(actor, 0x268)) &&
            actor != VirtualBase().m_actor && ((RHMalignityActorCalls *)actor)->V11c())
        {
            ((std::list<void *> *)&list)->push_back(actor);
            list.m_dirty = true;
        }
    }
    return list.m_count > 0;
}

void EmitRHMalignityTeamList(RHArtificialMalignity &ai, RHMalignityList &list, int team)
{
    ai.FUN_00430170(list, team);
}

// FUNCTION: GAME 0x0042fe00
void RHArtificialMalignity::FUN_0042fe00()
{
    VirtualBase().FUN_0041a3e0();
    VirtualBase().FUN_004235a0();
    if (RHMalignityField<int>(RHMalignityField<void *>(&VirtualBase(), 0x80), 0x268) == 0)
    {
        int state = RHMalignityField<int>(RHMalignityField<void *>(&VirtualBase(), 0x80), 0x144);
        if (state >= 2 && state <= 3)
            static_cast<RHElementActor *>(VirtualBase().m_80)->FUN_0046bcb0(8);
    }
    RHUnk005866a0 *element = new RHUnk005866a0(1, 0x32, VirtualBase().m_actor);
    element->Unk00586ed0(0x21, (int)RHMalignityField<void *>(&VirtualBase(), 0x80));
    element->Unk00586ed0(0x18, RHMalignityField<int>(this, 0x34c));
    element->Unk00586e00(0x22, false);
    RHSequenceManager::Instance()->Unk0058a940("", 0, element);
    ((RHMalignityActorCalls *)VirtualBase().m_actor)->V148(0);
    ((RHMalignityActorCalls *)VirtualBase().m_actor)->V14c(0);
    ((RHElementActorNPC *)VirtualBase().m_actor)->FUN_00487aa0(0);
    if (((RHMalignityActorCalls *)VirtualBase().m_actor)->Vf8() != 0)
        VirtualBase().Unk00418c40(0x6c, 0);
    else
        VirtualBase().Unk00418c40(5, 0);
    VirtualBase().SetReactionState(0);
    VirtualBase().V10(4, 0xa0);
    VirtualBase().Unk00416710(0x14);
}

// FUNCTION: GAME 0x00430300
void RHArtificialMalignity::FUN_00430300(int mode)
{
    if (mode & 1)
    {
        if (FUN_00430170((RHMalignityList &)m_targets, VirtualBase().m_actor->V130() == 0) == 1)
        {
            int team = VirtualBase().m_actor->V130();
            FUN_00430170((RHMalignityList &)VirtualBase().m_100, team);
            RHElement *element = (RHElement *)FUN_0043d780(0);
            VirtualBase().m_80 = element;
            if (VirtualBase().m_80)
            {
                FUN_00432f80(VirtualBase().m_80);
                return;
            }
        }
    }
    FUN_00430020();
    unsigned short value = M(unsigned short, 0x12);
    M(unsigned short, 0x10) = value;
    VirtualBase().V10(4, 0x9e);
    VirtualBase().FUN_0041a3e0();
    VirtualBase().V04(0);
}

// FUNCTION: GAME 0x00432d30
int RHArtificialMalignity::FUN_00432d30()
{
    if (RHMalignityField<void *>(VirtualBase().m_actor, 0x258) &&
        (VirtualBase().m_actor->Ve4(1) == 0 ||
         RHMalignityField<void *>(VirtualBase().m_actor, 0x268)))
        return 2;
    if (VirtualBase().m_0c == 6)
        return 2;

    unsigned short strength = 0;
    bool hasOfficer = false;
    unsigned count = VirtualBase().m_100.size();
    if ((unsigned short)count > 0)
    {
        unsigned index = 0;
        unsigned remaining = (unsigned short)count;
        do
        {
            RHArtificialIntelligenceCachedList<void *> &allies = VirtualBase().m_100;
            allies.GoTo(index);
            RHArtificialIntelligenceActor *actor = static_cast<RHArtificialIntelligenceActor *>(*allies.Current());
            unsigned short value;
            if ((actor->m_flags & 15) == 12)
                value = 100;
            else
            {
                void *profile = RHMalignityField<void *>(actor, 0xa1c);
                value = RHMalignityField<unsigned short>(profile, 0x38) + 100;
                hasOfficer |= actor != VirtualBase().m_actor &&
                              RHMalignityField<int>(profile, 0x58) == 1;
            }
            strength += value;
            ++index;
        } while (--remaining);
    }

    unsigned opponents = 0;
    count = m_targets.size();
    if ((unsigned short)count > 0)
    {
        unsigned index = 0;
        unsigned remaining = (unsigned short)count;
        opponents = static_cast<unsigned short>(count) * 100;
        do
        {
            m_targets.GoTo(index);
            ++index;
        } while (--remaining);
    }

    unsigned short defense = static_cast<unsigned short>(opponents);
    ++defense;
    unsigned short ratio = strength * 100 / defense;
    short confidence;
    if (ratio >= 100)
    {
        confidence = 50 + (ratio - 100) * 50 / 200;
        if (confidence > 100)
            confidence = 100;
    }
    else
    {
        confidence = (ratio - 20) * 50 / 80;
        if (confidence < 0)
            confidence = 0;
    }

    unsigned short capacity = VirtualBase().m_npcActor->GetMaxLifePoints();
    if (VirtualBase().m_actor->Vcc() < capacity)
        confidence = VirtualBase().m_actor->Vcc() * confidence / capacity;

    void *profile = M(void *, 0x334);
    if (RHMalignityField<int>(profile, 0x58) == 0 && hasOfficer)
        confidence *= 30;
    short courage = RHMalignityField<short>(profile, 0x34);
    int threshold = static_cast<unsigned short>(courage) / 2;
    if (confidence < 50 - threshold)
    {
        int roll = rand();
        if (roll % 100 > static_cast<int>(static_cast<unsigned>(courage) % 65536u))
            return 2;
    }
    return 1;
}

int EmitRHMalignityConfidence(RHArtificialMalignity &ai)
{
    return ai.FUN_00432d30();
}

// FUNCTION: GAME 0x00432f80
void RHArtificialMalignity::FUN_00432f80(void *value)
{
    if (!((RHMalignityActorCalls *)VirtualBase().m_actor)->Vf4() || FUN_0044b940() != 1)
    {
        VirtualBase().m_80 = (RHElement *)value;
        *(RHMalignityPosition *)((char *)this + (*(int **)this)[1] + 0xd0) =
            VirtualBase().FUN_004165e0(value, true);
        VirtualBase().SetReactionState(3);
        FUN_0042ef80(0);
    }
}

class RHMalignityVirtualView : public virtual RHArtificialIntelligence
{
};

class RHMalignityBaseData
{
public:
    virtual void V00(int mode) = 0;
    undefined m_04[0xcc];
    RHMalignityPosition m_d0;
};

class RHMalignityDataView : public virtual RHMalignityBaseData
{
};

// FUNCTION: GAME 0x004468a0
bool RHArtificialMalignity::FUN_004468a0()
{
    int team = ((RHMalignityActorCalls *)VirtualBase().m_actor)->V130();
    if (RHMalignityField<unsigned short>(M(void *, 0x334), 0x54) == 100 || RHMalignityField<unsigned char>(&VirtualBase(), 0x24) > 0)
        return true;
    unsigned short fighters = 1;
    unsigned short helpers = 0;
    unsigned short count = (unsigned short)RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4d00)[team].actors.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        RHMalignityTargetCalls *actor = (RHMalignityTargetCalls *)RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4d00)[team].actors[index];
        if ((void *)actor != VirtualBase().m_actor && !actor->V048() &&
            VirtualBase().m_npcActor->FUN_0048a130(actor))
        {
            int state = RHMalignityField<int>((char *)actor + RHMalignityField<int *>(actor, 0x49c)[1], 0x4b0);
            if (state != 2)
            {
                if (state > 0x28 && state <= 0x34)
                    ++fighters;
            }
            else if (RHMalignityField<bool>((char *)actor + RHMalignityField<int *>(actor, 0x49c)[1], 0x748))
                ++helpers;
        }
    }
    return (unsigned short)(helpers * 100 / (fighters + helpers)) < RHMalignityField<unsigned short>(M(void *, 0x334), 0x54);
}

// FUNCTION: GAME 0x004469e0
void RHArtificialMalignity::FUN_004469e0()
{
    FUN_004459b0();
    void *target = FUN_00445d40();
    RHMalignityField<void *>(&VirtualBase(), 0x8c) = target;
    if (RHMalignityField<void *>(&VirtualBase(), 0x8c))
    {
        VirtualBase().V10(2, 0x2b);
        ((RHMalignityVirtualView *)this)->FUN_00412cf0(VirtualBase().FUN_004165e0(RHMalignityField<void *>(&VirtualBase(), 0x8c), true), 0x14, 0x201);
    }
    else
    {
        VirtualBase().V10(2, 0x32);
        VirtualBase().V04(2);
    }
}

inline void RHMalignityList::Seek(int wanted)
{
    int count = m_count;
    if (m_dirty)
    {
        if (wanted <= (count + 1) / 2)
        {
            std::bidirectional_iterator_tag category;
            FUN_005c9010((RHUnk005c9010Iterator &)(*(RHMalignityCursor *)&m_current = RHMalignityCursor((*(RHMalignityNode *volatile *)&m_head)->next)), wanted, category);
        }
        else
        {
            std::bidirectional_iterator_tag category;
            FUN_005c9010((RHUnk005c9010Iterator &)(*(RHMalignityCursor *)&m_current = RHMalignityCursor(*(RHMalignityNode *volatile *)&m_head)), wanted - count, category);
        }
        m_dirty = false;
        m_index = wanted;
    }
    else
    {
        int previous = m_index;
        if (wanted != previous)
        {
            if (wanted < previous)
            {
                if (wanted < (previous + 1) / 2)
                {
                    std::bidirectional_iterator_tag category;
                    FUN_005c9010((RHUnk005c9010Iterator &)(*(RHMalignityCursor *)&m_current = RHMalignityCursor((RHMalignityNode *)((RHUnk0046eb30 *)this)->FUN_0046eb80().node)), wanted, category);
                }
                else
                {
                    std::bidirectional_iterator_tag category;
                    FUN_005c9010((RHUnk005c9010Iterator &)m_current, wanted - previous, category);
                }
            }
            else
            {
                if (wanted < (previous + count) / 2)
                {
                    std::bidirectional_iterator_tag category;
                    FUN_005c9010((RHUnk005c9010Iterator &)m_current, wanted - previous, category);
                }
                else
                {
                    std::bidirectional_iterator_tag category;
                    FUN_005c9010((RHUnk005c9010Iterator &)(*(RHMalignityCursor *)&m_current = RHMalignityCursor(*(RHMalignityNode *volatile *)&m_head)), wanted - count, category);
                }
            }
            m_index = wanted;
        }
    }
}

// STUB: GAME 0x00446400
RHElementActor *RHArtificialMalignity::FUN_00446400()
{
    SBGeoPoint2D origin;
    unsigned bestDistance = 0xff98;
    RHArtificialIntelligence &base = VirtualBase();
    origin = base.FUN_0040cc20(base.m_actor);
    unsigned short layer = VirtualBase().FUN_004165e0(VirtualBase().m_actor, true).layer;
    RHSectorActorList &candidates = M(RHSectorActorList, 0x1dc);
    unsigned count = candidates.m_count;
    unsigned closest = 0;

    for (unsigned index = 0; (unsigned short)index < (unsigned short)count; ++index)
    {
        candidates.Unk005c8e40(index);
        RHElementActor *candidate = *candidates.m_cur;
        unsigned distance = (unsigned short)VirtualBase().FUN_0040cc20(candidate)
            .Unk005fc110(origin).FUN_005fc700(1.0f);
        if (RHMalignityField<unsigned short>(candidate->m_50, 0xde) != layer)
            distance += 300;
        if ((unsigned short)distance < (unsigned short)bestDistance)
        {
            bestDistance = distance;
            closest = index;
        }
    }

    if (!(unsigned short)count)
        return 0;

    candidates.Unk005c8e40((unsigned short)closest);
    return *candidates.m_cur;
}

template<class List> inline void SeekMalignityEnemy(List &list, int wanted)
{
    int count = list.size();
    if (list.m_dirty)
    {
        if (wanted <= (count + 1) / 2)
        {
            list.m_current = list.begin();
            std::advance(list.m_current, wanted);
        }
        else
        {
            list.m_current = list.end();
            std::advance(list.m_current, wanted - count);
        }
        list.m_dirty = false;
    }
    else if (wanted != list.m_index)
    {
        int previous = list.m_index;
        if (wanted < previous)
        {
            if (wanted < (previous + 1) / 2)
            {
                list.m_current = list.begin();
                std::advance(list.m_current, wanted);
            }
            else
                std::advance(list.m_current, wanted - previous);
        }
        else if (wanted < (previous + count) / 2)
            std::advance(list.m_current, wanted - previous);
        else
        {
            list.m_current = list.end();
            std::advance(list.m_current, wanted - count);
        }
    }
    list.m_index = wanted;
}

// STUB: GAME 0x00445d40
RHElement *RHArtificialMalignity::FUN_00445d40()
{
    SBGeoPoint2D origin;
    FUN_004459b0();
    unsigned short nearest = 0xff98;
    origin = VirtualBase().FUN_0040cc20(VirtualBase().m_npcActor);
    unsigned short layer = VirtualBase().FUN_004165e0(VirtualBase().m_npcActor, true).layer;
    unsigned short selected = 0;
    SBList<RHElement *> &objects = reinterpret_cast<SBList<RHElement *> &>(m_194);
    unsigned short count = (unsigned short)objects.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        RHElement *candidate = objects.At(index);
        unsigned short distance = (unsigned short)(int)VirtualBase().FUN_0040cc20(candidate)
            .Unk005fc110(origin).FUN_005fc700(1.0f);
        if (candidate->m_50->Layer() != layer)
            distance += 300;
        if (distance < nearest)
        {
            nearest = distance;
            selected = index;
        }
    }
    if (!count)
        return 0;
    SeekMalignityEnemy(objects, selected);
    RHElement *result = *objects.m_current;
    SeekMalignityEnemy(objects, selected);
    objects.erase(objects.m_current);
    objects.m_dirty = true;
    return result;
}

// STUB: GAME 0x00446a70
void RHArtificialMalignity::FUN_00446a70()
{
    int team = ((RHMalignityActorCalls *)VirtualBase().m_actor)->V130();
    RHMalignityPointerCursor &list = M(RHMalignityPointerCursor, 0x200);
    typedef RHMalignityPointerStorage Values;
    typedef Values::iterator Iterator;
    {
        Iterator (Values::*begin)() = &Values::begin;
        Iterator (Values::*eraseRange)(Iterator, Iterator) = &Values::erase;
        (list.*eraseRange)((list.*begin)(), list.end());
    }
    list.m_dirty = true;
    unsigned short inserted = 0;
    unsigned short count = (unsigned short)RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4d00)[team].actors.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        RHMalignityTargetCalls *actor = (RHMalignityTargetCalls *)RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4d00)[team].actors[index];
        if (RHMalignityField<bool>(actor, 0x1ce) && !actor->V048() &&
            RHMalignityField<bool>((char *)actor + RHMalignityField<int *>(actor, 0x49c)[1], 0x748))
        {
            unsigned short position;
            {
                float distance = VirtualBase().FUN_0041a010(actor);
                RHMalignityField<float>(actor, 0x204) = distance;
                if (!VirtualBase().m_npcActor->FUN_0048a130(actor))
                    continue;
                for (position = 0; position < inserted; ++position)
                {
                    list.GoTo(position);
                    if (!(RHMalignityField<float>(*list.m_current, 0x204) < distance))
                        break;
                }
            }
            {
                void *value = actor;
                if (position == list.size())
                    list.push_back(value);
                else
                {
                    SeekMalignityEnemy(list, position);
                    Iterator (Values::*insert)(Iterator, void *const &) = &Values::insert;
                    (list.*insert)(list.m_current, value);
                }
            }
            ++inserted;
            list.m_dirty = true;
        }
    }
}

inline void RHMalignityList::RemoveFirst()
{
    RHMalignityNode *node = m_head->next;
    node->previous->next = node->next;
    node->next->previous = node->previous;
    operator delete(node);
    --m_count;
    m_dirty = true;
}

// FUNCTION: GAME 0x00446d20
void RHArtificialMalignity::FUN_00446d20()
{
    if (RHMalignityField<RHMalignityList>(this, 0x200).m_count > 0)
    {
        RHMalignityList &list = RHMalignityField<RHMalignityList>(this, 0x200);
        list.Seek(0);
        RHMalignityField<void *>(&VirtualBase(), 0x88) = list.m_current->value;
        list.RemoveFirst();
        VirtualBase().V10(2, 0xf1);
        ((RHMalignityVirtualView *)this)->FUN_00412cf0(VirtualBase().FUN_004165e0(RHMalignityField<void *>(&VirtualBase(), 0x88), true), 0x14, 0);
    }
    else
        VirtualBase().V00(0);
}

struct RHMalignitySearchListSearch
{
    undefined4 m_allocator; // 0x00
    RHMalignityNode *m_head; // 0x04
    int m_count; // 0x08
    RHMalignityNode *volatile m_current; // 0x0c
    bool m_dirty; // 0x10
    undefined m_11[3]; // 0x11
    int m_index; // 0x14
    bool m_forward; // 0x18
    undefined m_19[3]; // 0x19
    volatile int m_result; // 0x1c
    void *volatile m_value; // 0x20

    int FindForward(void *const &value)
    {
        m_value = value;
        int count = m_count;
        m_forward = true;
        m_current = m_head->next;
        int index;
        for (index = 0; index < count; ++index)
        {
            if (*(void *volatile *)&m_current->value == m_value)
                break;
            m_current = m_current->next;
        }
        if (index < count)
        {
            m_result = index;
            m_dirty = false;
            m_index = index;
            return index;
        }
        m_dirty = true;
        m_result = -1;
        return m_result;
    }

    void SeekFound(int wanted)
    {
        std::bidirectional_iterator_tag category;
        if (m_dirty)
        {
            if (wanted <= (m_count + 1) / 2)
            {
                m_current = (RHMalignityNode *)((RHUnk0046eb30 *)this)->FUN_0046eb80().node;
                FUN_005c9010((RHUnk005c9010Iterator &)m_current, wanted, category);
            }
            else
            {
                m_current = m_head;
                FUN_005c9010((RHUnk005c9010Iterator &)m_current, wanted - m_count, category);
            }
            m_dirty = false;
        }
        else if (wanted != m_index)
        {
            int previous = m_index;
            if (wanted < previous)
            {
                if (wanted < (previous + 1) / 2)
                {
                    m_current = (RHMalignityNode *)((RHUnk0046eb30 *)this)->FUN_0046eb80().node;
                    FUN_005c9010((RHUnk005c9010Iterator &)m_current, wanted, category);
                }
                else
                    FUN_005c9010((RHUnk005c9010Iterator &)m_current, wanted - previous, category);
            }
            else if (wanted < (previous + m_count) / 2)
                FUN_005c9010((RHUnk005c9010Iterator &)m_current, wanted - previous, category);
            else
            {
                m_current = m_head;
                FUN_005c9010((RHUnk005c9010Iterator &)m_current, wanted - m_count, category);
            }
        }
        m_index = wanted;
    }
};

// FUNCTION: GAME 0x00446eb0
void RHArtificialMalignity::FUN_00446eb0(void *actor)
{
    if (!RHMalignityField<RHMalignitySearchListSearch>(this, 0x1dc).m_count)
        return;
    RHSectorActorList &search = RHMalignityField<RHSectorActorList>(this, 0x1dc);
    short found = (short)search.FindForward((RHElementActor *)actor);
    if (found == -1)
        return;
    RHMalignityEraseList<false> &list = RHMalignityField<RHMalignityEraseList<false> >(this, 0x1dc);
    list.SeekErase(found);
    ((RHUnk0046eb30 *)&list)->erase(*(RHScriptIter *)&list.m_current);
    list.m_dirty = true;
}

// FUNCTION: GAME 0x00447030
void RHArtificialMalignity::FUN_00447030(void *guard)
{
    if (M(RHMalignityGuardCalls *, 0x348))
        M(RHMalignityGuardCalls *, 0x348)->FUN_0049fbb0(0);
    M(void *, 0x348) = guard;
    if (guard)
        ((RHMalignityGuardCalls *)guard)->FUN_0049fbb0(VirtualBase().m_actor);
}

inline bool RHMalignityActorCheck(void *actor)
{
    return RHMalignityField<char>(RHMalignityField<void *>(RHMalignityField<void *>(actor, 0x25c), 4), 0x17) &&
        RHMalignityField<unsigned short>(RHMalignityField<void *>(RHMalignityField<RHUnk005b5e00 *>(actor, 0x50)->Unk(), 4), 0x156) != 0xffff;
}

// STUB: GAME 0x00447070
bool RHArtificialMalignity::FUN_00447070(bool flag)
{
    RHArtificialIntelligence &base = VirtualBase();
    switch (RHMalignityField<int>(&base, 0x14))
    {
    case 0xb8:
        if (flag)
            return false;
    case 0x98:
    case 0x99:
    case 0x9a:
    case 0x9b:
    case 0x9c:
    case 0x9d:
    case 0x9e:
    case 0x9f:
    case 0xa4:
    case 0xa5:
    case 0xa6:
    case 0xa7:
    case 0xa8:
    case 0xbf:
    case 0xf9:
    {
        if (!RHMalignityActorCheck(base.m_actor))
            return false;
        RHElementActor *target = (RHElementActor *)FUN_0043d780(4);
        if (!target)
            return false;
        if (!(base.FUN_0041a010(target) >= 10000.0f))
            return false;
        RHElementActorNPC *npc = (RHElementActorNPC *)base.m_actor;
        RHNPCDetectableList &detectables = npc->m_detectables[0];
        unsigned short count = (unsigned short)detectables.size();
        RHElementActor *found = 0;
        for (unsigned short index = 0; index < count; ++index)
        {
            ((RHSectorActorList *)&detectables)->Unk005c8e40(index);
            RHDetectable &value = *detectables.m_cursor;
            if (value.m_08 == 1)
            {
                RHElementActor *candidate = (RHElementActor *)value.m_00;
                if (base.FUN_0041a010(candidate) >= 22500.0f &&
                    RHMalignityField<int>(candidate, 0x144) >= 4 &&
                    RHMalignityField<int>(candidate, 0x144) <= 6)
                    found = candidate;
            }
        }
        if (!found)
        {
            if (FUN_00449170() <= 0)
                return false;
            base.m_80 = (RHElement *)(void *)target;
        }
        else
            base.m_80 = (RHElement *)(void *)found;
        ((RHElementActorNPC *)base.m_actor)->FUN_00487aa0(base.m_80);
        RHMalignityPosition position;
        unsigned short heading;
        void *first = 0;
        void *second = 0;
        if (FUN_004477c0(&position, &heading, &first, &second))
        {
            base.Unk00418c40(0x35, 0);
            base.m_reactionPosition = position;
            RHMalignityField<unsigned short>(this, 0x22c) = heading;
            ((RHMalignityActorCalls *)base.m_actor)->V148((RHElementActorHuman *)first);
            ((RHMalignityActorCalls *)base.m_actor)->V14c((RHElementActorHuman *)second);
            ((RHMalignityReactionCalls *)&base)->V10(4, 0xbc);
            base.Unk00412240(*(const RHUnk00571160Position *)&position, 1, 1.0f);
            return true;
        }
        base.FUN_0041a3e0();
        RHUnk005866a0 *element = new RHUnk005866a0(1, 0x6a, base.m_actor);
        ((RHSequenceElementGeneric *)element)->FUN_00587060(0x1a,
            RHMalignityField<RHUnk00613e90>(
                RHMalignityField<void *>(base.m_80, 0x50), 0x10));
        ((RHSequenceManager *)g_unk0x6c1040)->Unk0058a940(
            (void *)0x6c0560, 0, element);
        if (RHMalignityField<int>(&base, 0x14) == 0xb8 || !found)
            base.SetReactionState(0);
        else
        {
            ((RHScriptBatchCalls *)&base)->Unk00419fd0(3, 0x1e);
            base.Unk00418c40(0x34, 0);
        }
        ((RHMalignityReactionCalls *)&base)->V10(4, 0xb7);
        base.Unk00416710(10);
        return true;
    }
    default:
        return false;
    }
}

// FUNCTION: GAME 0x00447420
void RHArtificialMalignity::FUN_00447420(void *target)
{
    if (!RHMalignityField<char>(RHMalignityField<void *>(RHMalignityField<void *>(VirtualBase().m_actor, 0x25c), 4), 0x17))
        return;
    RHUnk005b5e00 *profile = RHMalignityField<RHUnk005b5e00 *>(VirtualBase().m_actor, 0x50);
    if (RHMalignityField<unsigned short>(RHMalignityField<void *>(profile->Unk(), 4), 0x156) == 0xffff)
        return;
    if (target == M(void *, 0x224))
        return;
    if (M(void *, 0x224))
        RHMalignityField<void *>(M(void *, 0x224), 0x910) = 0;
    M(void *, 0x224) = target;
    if (target)
    {
        void *owner = VirtualBase().m_actor;
        RHMalignityField<void *>(target, 0x910) = owner;
    }
}

// FUNCTION: GAME 0x00447490
void RHArtificialMalignity::FUN_00447490(void *target)
{
    if (!RHMalignityField<void *>(VirtualBase().m_actor, 0x258))
        return;
    if (target == M(void *, 0x228))
        return;
    if (M(void *, 0x228))
        RHMalignityField<void *>(M(void *, 0x228), 0x90c) = 0;
    M(void *, 0x228) = target;
    if (target)
        RHMalignityField<void *>(target, 0x90c) = VirtualBase().m_actor;
}

// Parked: own-actor virtual-base and nested profile checks use different scratch registers.
// STUB: GAME 0x004474e0
void *RHArtificialMalignity::FUN_004474e0()
{
    int team = ((RHMalignityActorCalls *)VirtualBase().m_actor)->V130();
    void *best = 0;
    unsigned short nearest = 500;
    unsigned short count = (unsigned short)RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4d00)[team].actors.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        void *actor = RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4d00)[team].actors[index];
        if (!RHMalignityActorCheck(((RHArtificialMalignity *)((char *)actor + 0x6e8))->VirtualBase().m_actor))
            continue;
        if (!RHMalignityActorCheck(VirtualBase().m_actor) && RHMalignityField<void *>(actor, 0x90c))
            continue;
        int state = RHMalignityField<int>((char *)actor + RHMalignityField<int *>(actor, 0x49c)[1], 0x4b0);
        if (state == 0xb7 || (state > 0xba && state <= 0xbc))
        {
            unsigned short distance = (unsigned short)VirtualBase().FUN_0041a0b0(actor);
            if (distance < nearest)
            {
                nearest = distance;
                best = actor;
            }
        }
    }
    return best;
}

class RHFastFindGrid;
extern RHFastFindGrid *g_unk0x6c0a9c;

#include "RHPathGeometryCalls.h"

#include "RHPositionInterfaceCore.h"

class RHMalignityDirection : public RHUnk005fc3b0
{
};

// FUNCTION: GAME 0x00447640
bool RHArtificialMalignity::FUN_00447640(RHMalignityPosition &target)
{
    RHMalignityDirection direction;
    if (!RHMalignityField<void *>(&VirtualBase(), 0x80))
        return false;
    RHMalignityPosition position;
    unsigned short heading;
    ((RHArtificialMalignity *)((char *)M(void *, 0x228) + 0x6e8))->FUN_00447da0(position, heading);
    direction.Unk005fcd40(heading, 0.57357645f);
    direction.FUN_005fc4d0(30.0f);
    target = FUN_0040ed40(position, direction);
    void *actor = VirtualBase().m_actor;
    RHPositionInterface *bounds = (RHPositionInterface *)((char *)RHMalignityField<void *>(actor, 0x50) + 4);
    void *radius = bounds->Unk0055fa10(bounds->m_88);
    return g_unk0x6c0a9c->Unk004f9170(VirtualBase().FUN_0040cbf0(position),
        VirtualBase().FUN_0040cbf0(target), target.layer, radius);
}

// STUB: GAME 0x004477c0
bool RHArtificialMalignity::FUN_004477c0(RHMalignityPosition *outPosition,
    unsigned short *outHeading, void **outFirst, void **outSecond)
{
    RHArtificialIntelligence &base = VirtualBase();
    RHUnk005fc3b0 direction;
    if (RHMalignityField<bool>(this, 0x22e))
        return false;
    void *head = FUN_004474e0();
    if (!head)
        return false;
    void *last = head;
    while (((RHMalignityActorCalls *)last)->V138() != 0)
        last = ((RHMalignityActorCalls *)last)->V138();
    RHMalignityPosition lastPosition;
    unsigned short lastHeading;
    ((RHElementActorSoldier *)last)->Malignity().FUN_00447da0(lastPosition, lastHeading);
    direction.Unk005fcd40((unsigned char)lastHeading, 1.0f);
    direction.FUN_005fc4d0(25.0f);
    direction.Normal(false, 1.0f);
    direction.m_y *= 0.573576450347900390625f;
    SBGeoPoint2D lastPoint(direction);
    RHMalignityPosition lastOffset = FUN_0040ece0(lastPosition, lastPoint);
    void *selfPositionInterface = RHMalignityField<void *>(base.m_actor, 0x50);
    void *lastBounds = ((RHPositionInterface *)((char *)selfPositionInterface + 4))
        ->Unk0055fa10(RHMalignityField<int>(selfPositionInterface, 0x88));
    unsigned short lastLayer = RHMalignityField<unsigned short>(
        RHMalignityField<void *>(last, 0x50), 0xde);
    SBGeoPoint2D lastOrigin = base.FUN_0040cbf0(lastPosition);
    SBGeoPoint2D lastTarget = base.FUN_0040cbf0(lastOffset);
    bool lastVisible = g_unk0x6c0a9c->Unk004f9170(lastOrigin, lastTarget, lastLayer, lastBounds);
    RHMalignityPosition firstPosition;
    unsigned short firstHeading;
    ((RHElementActorSoldier *)head)->Malignity().FUN_00447da0(firstPosition, firstHeading);
    direction.Unk005fcd40((unsigned char)firstHeading, 1.0f);
    direction.FUN_005fc4d0(25.0f);
    direction.Normal(true, 1.0f);
    direction.m_y *= 0.573576450347900390625f;
    SBGeoPoint2D firstPoint(direction);
    RHMalignityPosition firstOffset = FUN_0040ece0(firstPosition, firstPoint);
    void *firstBounds = ((RHPositionInterface *)((char *)selfPositionInterface + 4))
        ->Unk0055fa10(RHMalignityField<int>(selfPositionInterface, 0x88));
    unsigned short firstLayer = RHMalignityField<unsigned short>(
        RHMalignityField<void *>(head, 0x50), 0xde);
    SBGeoPoint2D firstOrigin = base.FUN_0040cbf0(firstPosition);
    SBGeoPoint2D firstTarget = base.FUN_0040cbf0(firstOffset);
    bool firstVisible = g_unk0x6c0a9c->Unk004f9170(firstOrigin, firstTarget, firstLayer, firstBounds);
    if (!firstVisible)
    {
        if (!lastVisible)
            return false;
        *outPosition = lastOffset;
        *outHeading = lastHeading;
        *outFirst = 0;
        *outSecond = last;
    }
    else if (!lastVisible)
    {
        *outPosition = firstOffset;
        *outHeading = firstHeading;
        *outFirst = head;
        *outSecond = 0;
    }
    else
    {
        RHMalignityPosition ownPosition = base.FUN_004165e0(base.m_actor, true);
        float lastDistance = FUN_0040ec20(ownPosition, lastOffset).Unk005fc6d0(1.0f);
        float firstDistance = FUN_0040ec20(ownPosition, firstOffset).Unk005fc6d0(1.0f);
        if (firstDistance <= lastDistance)
        {
            *outPosition = firstOffset;
            *outHeading = firstHeading;
            *outFirst = head;
            *outSecond = 0;
        }
        else
        {
            *outPosition = lastOffset;
            *outHeading = lastHeading;
            *outFirst = 0;
            *outSecond = last;
        }
    }
    return true;
}

// FUNCTION: GAME 0x00447da0
void RHArtificialMalignity::FUN_00447da0(RHMalignityPosition &position, unsigned short &heading)
{
    switch (RHMalignityField<int>(&VirtualBase(), 0x14))
    {
    case 0xb7:
    case 0xbb:
        position = VirtualBase().FUN_004165e0(VirtualBase().m_actor, true);
        heading = RHMalignityField<unsigned short>(RHMalignityField<void *>(VirtualBase().m_actor, 0x50), 0xd8);
        break;
    case 0xbc:
        position = RHMalignityField<RHMalignityPosition>(&VirtualBase(), 0xd0);
        heading = M(unsigned short, 0x22c);
        break;
    default:
        position = VirtualBase().FUN_004165e0(VirtualBase().m_actor, true);
        heading = RHMalignityField<unsigned short>(RHMalignityField<void *>(VirtualBase().m_actor, 0x50), 0xd8);
        break;
    }
}


// Parked: self comparison and subsequent actor virtual-base loads use different scratch registers.
// STUB: GAME 0x00449170
short RHArtificialMalignity::FUN_00449170()
{
    int team = ((RHMalignityActorCalls *)VirtualBase().m_actor)->V130();
    int result = 0;
    unsigned short count = (unsigned short)RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4d00)[team].actors.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        void *actor = RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4d00)[team].actors[index];
        if (VirtualBase().FUN_0041a010(actor) < 250000.0f)
        {
            int state = RHMalignityField<int>((char *)actor + RHMalignityField<int *>(actor, 0x49c)[1], 0x4a8);
            if (state >= 2 && state <= 4)
            {
                if (RHMalignityField<void *>(((RHArtificialMalignity *)((char *)actor + 0x6e8))->VirtualBase().m_actor, 0x258) &&
                    !RHMalignityField<void *>(actor, 0x910) && !RHMalignityField<bool>(actor, 0xa38))
                    ++result;
                else if (RHMalignityActorCheck(((RHArtificialMalignity *)((char *)actor + 0x6e8))->VirtualBase().m_actor) &&
                    !RHMalignityField<void *>(actor, 0x90c) && actor != VirtualBase().m_actor)
                {
                    int action = RHMalignityField<int>((char *)actor + RHMalignityField<int *>(actor, 0x49c)[1], 0x4b0);
                    switch (action)
                    {
                    case 0xb7:
                    case 0xb8:
                    case 0xbb:
                    case 0xbc:
                        --result;
                        break;
                    }
                }
            }
        }
    }
    return result;
}

#include "SBListFind.h"

static inline void AddCombatActor(SBListUnique<RHElementActorHuman *> &actors, RHElementActorHuman *const &actor)
{
    if (actors.Find(actor, true) == -1)
        actors.InsertLast(actor);
}

// STUB: GAME 0x00449310
void RHArtificialMalignity::PhalanxReinitializeThemList(SBListUnique<RHElementActorHuman *> &enemies, const SBGeoPoint2D &point)
{
    RHSectorActorList &targets = reinterpret_cast<RHSectorActorList &>(m_targets);
    SBGeoPoint2D midpoint;
    unsigned short count = (unsigned short)m_targets.size();
    for (unsigned short targetIndex = 0; targetIndex < count; ++targetIndex)
    {
        m_targets.GoTo(targetIndex);
        RHElementActorHuman *actor = static_cast<RHElementActorHuman *>(*m_targets.m_current);
        if (!actor->IsAbleToFight() || !m_npcActor->FUN_0048a130(actor) || FUN_00419e10(actor))
        {
            m_targets.GoTo(targetIndex);
            targets.erase(targets.m_cur);
            m_targets.m_dirty = true;
            --targetIndex;
            --count;
        }
        else
            AddCombatActor(enemies, actor);
    }
    unsigned short secondCount = (unsigned short)m_npcActor->m_detectables[0].size();
    for (unsigned short secondIndex = 0; secondIndex < secondCount; ++secondIndex)
    {
        RHElementActorHuman *actor = (RHElementActorHuman *)((RHMalignityActorCalls *)m_npcActor)->FUN_0048ee90(secondIndex);
        if (m_npcActor->IsDetecting180Degrees(actor) && !actor->IsDead() && !actor->m_1ce)
            AddCombatActor(enemies, actor);
    }
    if (m_340)
    {
        m_340->PhalanxReinitializeThemList(enemies, point);
    }
    else if (!enemies.empty())
    {
        midpoint = point.Unk005fc190(0.5f * FUN_0040cc20(m_actor).Unk005fc110(point));
        unsigned short listCount = (unsigned short)enemies.size();
        unsigned short best = 0xff98;
        unsigned short bestIndex = 0;
        for (unsigned short nearestIndex = 0; nearestIndex < listCount; ++nearestIndex)
        {
            RHElementActorHuman *actor = enemies.At(nearestIndex);
            unsigned short distance =
                (unsigned short)FUN_0040cc20(actor).Unk005fc110(midpoint).FUN_005fc700(0.57357645f);
            if (distance < best)
            {
                best = distance;
                bestIndex = nearestIndex;
            }
        }
        RHElementActorHuman *&front = enemies.At(0);
        RHElementActorHuman *&nearest = enemies.At(bestIndex);
        RHElementActorHuman *bestActor = nearest;
        nearest = front;
        enemies.At(0) = bestActor;
    }
    if (static_cast<void *>(&enemies) != &targets)
    {
        RHUnk0046eb30 &storage = reinterpret_cast<RHUnk0046eb30 &>(m_targets);
        storage.EraseRange(storage.InlineBegin(), storage.InlineEnd());
        if (targets.m_count == 0)
            storage.Unk0044eab0(reinterpret_cast<RHUnk0046eb30 &>(enemies));
        else
        {
            m_targets.GoTo(0);
            int listCount = enemies.size();
            for (int copyIndex = 0; copyIndex < listCount; ++copyIndex)
                targets.insert(targets.m_cur, enemies.At(copyIndex));
            m_targets.m_dirty = true;
        }
    }
    m_80 = targets.m_count > 0 ? targets.Get(0) : 0;
}

// FUNCTION: GAME 0x00449810
bool RHArtificialMalignity::FUN_00449810(const RHMalignityPosition &position, unsigned short heading)
{
    unsigned short count = (unsigned short)m_targets.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        RHMalignityTargetList &list = m_targets;
        list.GoTo(index);
        RHElementActor *actor = *list.m_current;
        switch ((heading - ((RHUnk005fc3b0 *)&FUN_0040ec20(*(const RHMalignityPosition *)&VirtualBase().FUN_0040cc20(actor), position))->FUN_005fcc50(0.57357645f)) & 0xf)
        {
        case 0:
        case 1:
        case 2:
        case 3:
        case 13:
        case 14:
        case 15:
            break;
        default:
            return true;
        }
    }
    return false;
}

// STUB: GAME 0x00449940
void RHArtificialMalignity::FUN_00449940(bool first, bool second)
{
    if (second)
    {
        RHElementActorSoldier *other = m_33c;
        if (!other)
        {
            SBListUnique<RHElementActorHuman *> enemies;
            PhalanxReinitializeThemList(enemies, FUN_0040cc20(m_npcActor));
        }
        else
            other->Malignity().FUN_00449940(false, true);
    }
    if (first)
    {
        if (m_340)
            m_340->Malignity().FUN_00449940(true, false);
    }
    m_npcActor->UpdateRightCombatNeighbour(0);
    m_npcActor->UpdateLeftCombatNeighbour(0);
    RHMalignityField<bool>(this, 0x22e) = true;
    BattleDecisions();
}

// FUNCTION: GAME 0x00449ac0
bool RHArtificialMalignity::FUN_00449ac0()
{
    RHArtificialMalignity *ai = this;
    while (!RHMalignityField<void *>(ai, 0x224))
    {
        void *next = RHMalignityField<void *>(ai, 0x340);
        if (!next)
            return false;
        ai = (RHArtificialMalignity *)((char *)next + 0x6e8);
    }
    return true;
}

// FUNCTION: GAME 0x00449af0
bool RHArtificialMalignity::FUN_00449af0(RHMalignityPosition position, int mode)
{
    RHFastFindPointerArray &gates = ((RHFastFindGrid *)g_unk0x6c0a9c)->m_gates;
    ((RHElementActorNPC *)VirtualBase().m_actor)->FUN_00487aa0(0);
    float nearest = (unsigned)-1;
    RHUnk0051aa00 *selected = 0;
    unsigned short count = gates.size();
    RHMalignityField<RHMalignityPosition>(&VirtualBase(), 0xd0) = position;
    if (count > 0)
    {
        unsigned offset = 0;
        unsigned remaining = count;
        do
        {
            RHUnk0051aa00 *gate = *(RHUnk0051aa00 **)((char *)gates.begin() + *(volatile unsigned *)&offset);
            if (RHMalignityField<unsigned>(gate, 4) == 1)
            {
                unsigned short members = FUN_00449d40(gate);
                if (members >= 3 && gate->FUN_0051abe0(true, (RHElementActor *)VirtualBase().m_actor, false, false, false))
                {
                    float distance = gate->m_18.Unk005fc110(VirtualBase().FUN_0040cc20(VirtualBase().m_actor)).FUN_005fc700(1.0f);
                    if (gate->m_14 != RHMalignityField<unsigned short>(RHMalignityField<void *>(VirtualBase().m_actor, 0x50), 0xde))
                        distance += 1000.0f;
                    distance /= members;
                    if (distance < nearest)
                    {
                        nearest = distance;
                        selected = gate;
                    }
                }
            }
            offset += sizeof(void *);
        } while (--remaining);
        if (selected)
        {
            RHMalignityField<void *>(&VirtualBase(), 0x1d0) = selected;
            VirtualBase().V10(6, 0xe5);
            RHMalignityPosition destination = RHMalignityPositionOf(selected);
            ((RHArtificialIntelligence *)&VirtualBase())->Unk00412240((const RHUnk00571160Position &)destination, 1, 1.0f);
            return true;
        }
    }
    return false;
}

// FUNCTION: GAME 0x00449d40
unsigned short RHArtificialMalignity::FUN_00449d40(void *group)
{
    int team = ((RHMalignityActorCalls *)VirtualBase().m_actor)->V130();
    if (RHMalignityField<int>(group, 0x88) != 1)
        return 0;
    void *members = RHMalignityField<void *>(group, 0x10);
    int result = 0;
    unsigned short count = (unsigned short)RHMalignityField<RHMalignityList>(members, 0xf4).size();
    for (unsigned short index = 0; index < count; ++index)
    {
        RHMalignityList &list = RHMalignityField<RHMalignityList>(members, 0xf4);
        list.FUN_005c8e40(index);
        RHMalignityTargetCalls *actor = (RHMalignityTargetCalls *)list.m_current->value;
        if ((actor->m_04 & 0x1f) == 0x14 && actor->V130() == team &&
            !RHMalignityField<void *>(RHMalignityField<void *>(actor, 0xa1c), 0x58) && actor->V120())
            ++result;
    }
    return result;
}

// FUNCTION: GAME 0x0044a730
RHMalignityStimulus::RHMalignityStimulus(unsigned value, const RHMalignityAlertPayload &payload)
{
    m_20 = value;
    RHMalignityField<RHMalignityAlertPayload>(this, 0) = payload;
    m_type = 4;
}

// FUNCTION: GAME 0x00433010
unsigned short RHArtificialMalignity::FUN_00433010()
{
    unsigned short limit = 200 - RHMalignityField<unsigned short>(M(void *, 0x334), 0x34) * 2;
    void *actor = VirtualBase().m_actor;
    unsigned short value = (unsigned short)(RHMalignityField<RHSword *>(actor, 0x25c)->GetRange(1) + 10.0f);
    if (limit < value)
        return value;
    return limit;
}

// STUB: GAME 0x00440cf0
short RHArtificialMalignity::FUN_00440cf0(RHUnk00441dd0Record *record)
{
    RHUnk005fc3b0 direction;
    RHUnk005fc3b0 delta;
    if (record->m_2e == 0x1a0a)
    {
        short result = 0;
        if (record->m_14)
        {
            direction.Unk005fcd40((unsigned char)record->m_28, 1.0f);
            delta.FUN_005fc430(FUN_0040ec20(record->m_18, record->m_4));
            delta.m_y *= 1.7434468269348145f;
            float range = delta.Unk005fc6d0(1.0f);
            bool facing = direction.FUN_005fc660(delta) > 0.0f;
            RHHumanWeaponCalls *weapon = (RHHumanWeaponCalls *)RHMalignityField<void *>(record->m_0, 0x25c);
            RHSword *sword = RHMalignityField<RHSword *>(record->m_0, 0x25c);
            unsigned ability = sword->GetRange(2);
            if ((float)(ability * ability) < range)
            {
                record->m_2e = 0;
                return 0;
            }
            int total = 0;
            for (int index = 0; index < 9; ++index)
            {
                unsigned short minimum = weapon->FUN_005c1e80(index);
                unsigned short maximum = sword->GetStrikeMaximalDistance(index);
                unsigned short low = minimum * minimum;
                unsigned short high = maximum * maximum;
                if ((float)low < range && range < (float)high)
                {
                    unsigned short damage = sword->GetStrikeCuttingEffect(index, record->m_0);
                    RHHumanWeaponCalls *actorWeapon =
                        (RHHumanWeaponCalls *)RHMalignityField<void *>(VirtualBase().m_actor, 0x25c);
                    unsigned value = actorWeapon->FUN_005c1d70(index);
                    RHHumanWeaponCalls *targetWeapon =
                        (RHHumanWeaponCalls *)RHMalignityField<void *>(record->m_14, 0x25c);
                    unsigned short chance = targetWeapon->FUN_005c1b70(record->m_14, record->m_0, value);
                    int first = (int)((float)(100 - chance) * damage * 0.01f);
                    total += first +
                             (int)((float)(100 - RHMalignityField<unsigned short>(
                                                    RHMalignityField<void *>(weapon, 4), 0x12)) *
                                       weapon->FUN_005c1db0(index) * 0.01f);
                }
            }
            total = (unsigned short)total / 9;
            if (facing)
            {
                int ownTeam = ((RHMalignityActorCalls *)VirtualBase().m_actor)->V130();
                int targetTeam = ((RHMalignityActorCalls *)record->m_0)->V130();
                if (targetTeam == ownTeam)
                {
                    if (FUN_00438600() > 0x46)
                        total += 5000;
                }
                else if (FUN_00438600() > 0x1e)
                    total += 3000;
            }
            result = (short)total;
        }
        record->m_2e = result;
    }
    return record->m_2e;
}

#include "RHElementActorPC.h"

void __stdcall FUN_0048a970(RHElementActor *actor);

// STUB: GAME 0x00433060
void RHArtificialMalignity::EventViewStandardProcedure(RHElementActorHuman *actor)
{
    if (!FUN_00438cb0(15, false))
        return;
    m_reactionAction = M(unsigned short, 0x14);
    if (!m_npcActor->DetectionCamp() && (actor->m_1ce || actor->m_50->m_88 == 0x12 || actor->m_254))
        return;
    if (actor->m_elementType == 0xc && static_cast<RHElementActorPC *>(actor)->m_5e8)
        return;
    if (!m_npcActor->DetectionCamp() && RHMalignityActorHeight(actor) > RHMalignityActorHeight(m_npcActor) + 100.0f &&
        actor->m_kind5 == 0x14 && !static_cast<RHElementActorSoldier *>(actor)->Malignity().VirtualBase().m_npcActor->m_bow)
        return;

    M(unsigned, 0x2a8) = *g_unk0x006c08a4;
    M(bool, 0x285) = FUN_004334b0(actor);
    if (m_1f8)
    {
        SBList<RHElementObject *> &objects = m_1d4;
        if (objects.FindForwardViaBegin(m_1f8) == -1)
            objects.InsertLast(m_1f8);
        m_1f8 = 0;
    }
    m_26c.SetPosition(FUN_004165e0(actor, true), 5);
    RHSector *sector = static_cast<RHSector *>(m_npcActor->m_50->m_dc);
    if (sector->m_30 & 0x2000)
    {
        EnemyInHouseAlert();
        return;
    }

    FUN_00430020();
    if (M(bool, 0x09) && M(RHElementActorHuman *, 0x04) == actor)
        M(bool, 0x09) = false;
    FUN_00439cb0(FUN_004165e0(actor, true), 100);
    if (m_npcActor->m_144 == 3)
    {
        V10(4, 0x9a);
        m_80 = actor;
        m_npcActor->FUN_00487aa0(m_80);
        FUN_00430020();
        FUN_00412cf0(FUN_004165e0(actor, true), (unsigned short)(FUN_0041a060(actor) / 3.0f), 1);
        Unk00416710(10);
        return;
    }

    FUN_0041a3e0();
    Unk00418c40(3, 0);
    m_80 = actor;
    m_npcActor->FUN_00487aa0(m_80);
    FUN_00430020();
    if (FUN_0041a0b0(m_80) < 50.0f)
    {
        V10(4, 0x99);
        FUN_0048a970(static_cast<RHElementActor *>(m_80));
        BattleDecisions();
    }
    else if (M(bool, 0x285))
    {
        V10(4, 0x99);
        Unk00416710(5);
    }
    else
    {
        V10(4, 0x98);
        FUN_00412d60(FUN_004165e0(actor, true), (short)RHMalignityActorHeight(actor), 1);
        Unk00416710(20);
    }
}

// FUNCTION: GAME 0x004334b0
bool RHArtificialMalignity::FUN_004334b0(void *actor)
{
    SBGeoVector2D delta;
    if (RHMalignityField<int>(RHMalignityField<void *>(VirtualBase().m_actor, 0x50), 0x8c) == 0x13)
        return true;
    delta = ((RHElement *)actor)->FUN_004237d0().Unk005fc110(((RHElement *)VirtualBase().m_actor)->FUN_004237d0());
    delta.m_y *= 1.7434468269348145f;
    float height = RHMalignityActorHeight(actor) - RHMalignityActorHeight(VirtualBase().m_actor);
    if (height >= 0.0f)
        return false;
    if (height < -50.0f)
        return true;
    return delta.Unk005fc6d0(1.0f) <= height * height;
}

// STUB: GAME 0x00433680
bool RHArtificialMalignity::FUN_00433680()
{
    void *destination = ((RHArtificialIntelligence *)&VirtualBase())->FUN_00417ed0(0, true);
    ((RHArtificialIntelligence *)&VirtualBase())->Unk00418c40(0x49, 0);
    if (!destination)
        return false;
    RHMalignityField<RHMalignityPosition>(&VirtualBase(), 0xd0) = RHMalignityField<void *volatile>(&VirtualBase(), 0x80) ?
        VirtualBase().FUN_004165e0(RHMalignityField<void *>(&VirtualBase(), 0x80), true) :
        FUN_004165e0(m_actor, true);
    VirtualBase().V10(6, 0xdf);
    ((RHScriptBatchCalls *)&VirtualBase())->Unk00419fd0(3, 100);
    {
        RHUnk00571160Position position;
        position.y = RHMalignityField<float>(destination, 0x24);
        position.layer = RHMalignityField<unsigned short>(destination, 0x16);
        position.x = RHMalignityField<float>(destination, 0x20);
        position.area = RHMalignityField<void *>(destination, 0x10);
        RHUnk00571160Position next = position;
        ((RHArtificialIntelligence *)&VirtualBase())->Unk00412240(next, 1, 1.0f);
    }
    return true;
}

// FUNCTION: GAME 0x00433790
void RHArtificialMalignity::FUN_00433790(const RHMalignityPosition &position)
{
    RHArtificialIntelligence &base = VirtualBase();
    RHElementActorNPC *actor = base.m_npcActor;
    void *area = *(void **)((char *)*(void *volatile *)((char *)actor + 0x50) + 0xe0);
    if (RHMalignityBit(*(unsigned *)((char *)area + 0x30), 13) && area)
        return;
    if (*(int *)((char *)*(void **)((char *)actor + 0x50) + 0x8c) == 0x13)
        return;
    base.FUN_0041a3e0();
    VirtualBase().V10(1, 0x19);
    VirtualBase().SetMusicState(1, 2);
    VirtualBase().FUN_00412d60(position, -1, 0);
    ((RHArtificialIntelligence *)&VirtualBase())->Unk00416710(10);
}

DECOMP_STATIC_ASSERT(offsetof(RHnoise, m_x) == offsetof(RHMalignityPosition, x))
DECOMP_STATIC_ASSERT(offsetof(RHnoise, m_y) == offsetof(RHMalignityPosition, y))
DECOMP_STATIC_ASSERT(offsetof(RHnoise, m_08) == offsetof(RHMalignityPosition, area))
DECOMP_STATIC_ASSERT(offsetof(RHnoise, m_0c) == offsetof(RHMalignityPosition, layer))
DECOMP_STATIC_ASSERT(offsetof(RHnoise, m_10) == sizeof(RHMalignityPosition))

static __forceinline void CopyNoisePosition(RHMalignityPosition &position, const RHnoise &noise)
{
    memcpy(&position, &noise, sizeof(position));
}

static __forceinline void RecordNoisePosition(RHUnk0056de50 &reaction, const RHnoise &noise)
{
    if (reaction.m_priority <= 1)
    {
        reaction.m_priority = 1;
        CopyNoisePosition(reaction.m_position, noise);
    }
}

// STUB: GAME 0x00433830
void RHArtificialMalignity::EventHearStandardProcedure(RHnoise &noise)
{
    if (!FUN_00438cb0(15, false))
        return;

    m_reactionAction = M(unsigned short, 0x14);
    if (m_1f8)
    {
        SBList<RHElementObject *> &list = m_1d4;
        RHElementObject *const &pending = m_1f8;
        if (list.FindForwardViaBegin(pending) == -1)
            list.InsertLastWithConstruct(pending);
        m_1f8 = 0;
    }

    switch (noise.m_10)
    {
    case 1:
    case 2:
    case 9:
        if (VirtualBase().m_0c != 1)
            return;
        VirtualBase().FUN_0041a3e0();
        if (noise.m_10 == 2)
            VirtualBase().Unk00418c40(0x1c, 0);
        VirtualBase().SetReactionState(2);
        VirtualBase().V10(2, 0x1d);
        CopyNoisePosition(VirtualBase().m_reactionPosition, noise);
        VirtualBase().FUN_00412d60(VirtualBase().m_reactionPosition, -1, 0);
        VirtualBase().Unk00416710(50);
        return;

    case 3:
    case 7:
    case 8:
    case 13:
        if (noise.m_10 == 8 &&
            (VirtualBase().m_npcActor->IsRider() || VirtualBase().m_14 == 0x52))
            return;
        switch (VirtualBase().m_14)
        {
        case 0x29:
        case 0x2a:
        case 0x2b:
        case 0x2c:
        case 0x2d:
        case 0x2e:
        case 0x2f:
        case 0x30:
        case 0x31:
        case 0x32:
        case 0x33:
        case 0x34:
        case 0x47:
        case 0xf8:
            return;
        }

        VirtualBase().FUN_0041a3e0();
        RecordNoisePosition(VirtualBase().m_26c, noise);
        if (VirtualBase().m_0c == 3 && VirtualBase().m_14 != 0xfc && m_soldierProfile->m_58 != 1)
        {
            VirtualBase().V10(3, 0x47);
            if (noise.m_10 != 7)
                VirtualBase().Unk00418c40(0x2f, 0);
            CopyNoisePosition(VirtualBase().m_reactionPosition, noise);
            VirtualBase().FUN_00412d60(VirtualBase().m_reactionPosition, -1, 0);
            VirtualBase().Unk00416710(1);
            return;
        }
        if (noise.m_10 == 7)
        {
            VirtualBase().V10(3, 0xf8);
            VirtualBase().SetReactionState(2);
            CopyNoisePosition(VirtualBase().m_reactionPosition, noise);
            VirtualBase().Unk00416710(1);
            return;
        }
        VirtualBase().Unk00418c40(0x2f, 0);
        VirtualBase().V10(3, 0xf8);
        VirtualBase().SetReactionState(2);
        CopyNoisePosition(VirtualBase().m_reactionPosition, noise);
        if (VirtualBase().m_0c == 1)
            FUN_00438620(60);
        else
            VirtualBase().Unk00416710(1);
        return;

    case 10:
        if (!FUN_00438cb0(13, false))
        {
            VirtualBase().SetReactionState(2);
            VirtualBase().V10(3, 0x52);
            CopyNoisePosition(VirtualBase().m_reactionPosition, noise);
            VirtualBase().FUN_0041a3e0();
            if (VirtualBase().m_0c != 0)
                VirtualBase().FUN_00412d60(VirtualBase().m_reactionPosition, -1, 0);
            VirtualBase().Unk00418c40(0x2f, 0);
            VirtualBase().Unk00416710(60);
            return;
        }
        VirtualBase().FUN_0041a3e0();
        RecordNoisePosition(VirtualBase().m_26c, noise);
        if (VirtualBase().m_0c == 3 && m_soldierProfile->m_58 != 1)
        {
            VirtualBase().V10(3, 0x47);
            CopyNoisePosition(VirtualBase().m_reactionPosition, noise);
            VirtualBase().Unk00418c40(0x2f, 0);
            VirtualBase().FUN_00412d60(VirtualBase().m_reactionPosition, -1, 0);
            VirtualBase().Unk00416710(1);
            return;
        }
        VirtualBase().SetReactionState(2);
        VirtualBase().Unk00418c40(0x2f, 0);
        VirtualBase().V10(2, 0x42);
        CopyNoisePosition(VirtualBase().m_reactionPosition, noise);
        FUN_00438620(50);
        return;

    case 11:
    case 12:
        if (VirtualBase().m_0c != 1)
            return;
        VirtualBase().FUN_0041a3e0();
        VirtualBase().V10(2, 0x1d);
        CopyNoisePosition(VirtualBase().m_reactionPosition, noise);
        VirtualBase().FUN_00412d60(VirtualBase().m_reactionPosition, -1, 0);
        VirtualBase().Unk00416710(rand() % 60 + 70);
        return;
    }
}

// TEMPLATE: GAME 0x0045a440 FOLDED
// ?push_back@?$list@PAVRHElementObject@@V?$allocator@PAVRHElementObject@@@std@@@std@@QAEXABQAVRHElementObject@@@Z
// TEMPLATE: GAME 0x0046eb80 FOLDED
// ?begin@?$list@PAVRHElementObject@@V?$allocator@PAVRHElementObject@@@std@@@std@@QAE?AViterator@12@XZ
// TEMPLATE: GAME 0x0057c9c0 FOLDED
// ??Eiterator@?$list@PAVRHElementObject@@V?$allocator@PAVRHElementObject@@@std@@@std@@QAE?AV012@H@Z

// FUNCTION: GAME 0x00433f90
void RHArtificialMalignity::EventGetArrowStandardProcedure(RHMalignityPosition &position)
{
    m_reactionAction = 10;
    if (m_1f8)
    {
        SBList<RHElementObject *> &list = m_1d4;
        RHElementObject *const &pending = m_1f8;
        if (list.FindForwardViaBegin(pending) == -1)
        {
            typedef std::list<RHElementObject *> List;
            void (List::*append)(RHElementObject *const &) = &List::push_back;
            (list.*append)(pending);
            list.m_dirty = true;
        }
        m_1f8 = 0;
    }

    VirtualBase().FUN_0041a3e0();
    VirtualBase().m_26c.SetPosition(position, 5);
    if (VirtualBase().m_0c == 3 && m_soldierProfile->m_58 != 1)
    {
        VirtualBase().V10(3, 0x7c);
        VirtualBase().m_reactionPosition = position;
        VirtualBase().FUN_004139d0(VirtualBase().m_reactionPosition, 0.3f, 0);
        VirtualBase().FUN_00412d60(VirtualBase().m_reactionPosition, -1, 0);
        VirtualBase().Unk00416710(1);
        return;
    }

    switch (m_soldierProfile->m_58)
    {
    case 1:
        VirtualBase().SetReactionState(2);
        VirtualBase().V10(3, 0x7e);
        VirtualBase().m_reactionPosition = position;
        VirtualBase().FUN_004139d0(VirtualBase().m_reactionPosition, 0.3f, 0);
        VirtualBase().FUN_00412d60(VirtualBase().m_reactionPosition, -1, 0);
        VirtualBase().m_npcActor->FUN_00487aa0(VirtualBase().m_8c);
        FUN_00439cb0(position, 200);
        VirtualBase().Unk00416710(60);
        return;
    case 0:
    case 2:
        VirtualBase().SetReactionState(2);
        VirtualBase().V10(3, 0x7c);
        VirtualBase().m_reactionPosition = position;
        VirtualBase().FUN_004139d0(VirtualBase().m_reactionPosition, 0.3f, 0);
        VirtualBase().FUN_00412d60(VirtualBase().m_reactionPosition, -1, 0);
        VirtualBase().m_npcActor->FUN_00487aa0(VirtualBase().m_8c);
        FUN_00439cb0(position, 200);
        FUN_00438620(100);
        return;
    }
}

// STUB: GAME 0x00434320
void RHArtificialMalignity::FUN_00434320(void *actor)
{
    RHArtificialIntelligence &base = VirtualBase();
    bool wasAttacking = RHMalignityField<int>(&base, 0xc) == 3 &&
        RHMalignityField<int>(&base, 0x27c) == 3 &&
        RHMalignityField<void *>(&base, 0x2a4) == actor;
    RHMalignityField<RHMalignityList>(&base, 0x280).InsertLast(actor);
    RHMalignityPosition position = base.FUN_004165e0(actor, true);
    if (RHMalignityField<int>(&base, 0x27c) <= 2)
    {
        RHMalignityField<RHMalignityPosition>(&base, 0x26c) = position;
        RHMalignityField<int>(&base, 0x27c) = 2;
    }
    if (((RHMalignityActorCalls *)actor)->V48() &&
        (RHMalignityField<unsigned>(actor, 4) & 0xf) == 4)
    {
        RHSectorActorList &list = M(RHSectorActorList, 0x2c);
        if (list.Unk004b8f80((RHElementActor *const &)actor, true) == -1)
        {
            RHElementActorHuman *value = (RHElementActorHuman *)actor;
            ((RHMalignityTargetList *)&list)->InsertLast(value);
        }
    }
    if (!FUN_00438cb0(15, false))
        return;
    M(unsigned short, 0x10) = M(unsigned short, 0x14);
    if (base.m_1f8)
    {
        SBList<RHElementObject *> &list = base.m_1d4;
        if (list.FindForwardViaBegin(base.m_1f8) == -1)
        {
            list.push_back(base.m_1f8);
            list.m_dirty = true;
        }
        base.m_1f8 = 0;
    }
    switch (RHMalignityField<int>(&base, 0x14))
    {
    case 0x49:
    case 0x4c:
    case 0x4d:
    case 0x4e:
    case 0x80:
        if (wasAttacking)
            FUN_004450a0(actor);
        FUN_0044a760(actor);
        return;
    case 0x6d:
    case 0x6e:
    case 0x6f:
    case 0x71:
    case 0x72:
        if (actor != RHMalignityField<void *>(&base, 0x88))
        {
            RHMalignityList &list = M(RHMalignityList, 0x54);
            list.InsertLast(actor);
        }
        return;
    default:
        ((RHArtificialIntelligence *)&base)->Unk00418c40(
            RHMalignityField<unsigned short>(actor, 0x23c) ? 0x1b : 0, 0);
        FUN_00439cb0(base.FUN_004165e0(actor, true), 100);
        M(unsigned char, 0xcc) = 0;
        base.FUN_0041a3e0();
        RHMalignityField<RHMalignityPosition>(&base, 0xd0) = base.FUN_004165e0(actor, true);
        RHMalignityField<void *>(&base, 0x88) = actor;
        ((RHElementActorNPC *)base.m_actor)->FUN_00487aa0(actor);
        base.V10(3, 0x6d);
        base.FUN_00412d60(
            RHMalignityField<RHMalignityPosition>(&base, 0xd0), -1, 0);
        base.SetReactionState(2);
        if (wasAttacking)
            FUN_004450a0(actor);
        FUN_00438620(50);
        return;
    }
}

// FUNCTION: GAME 0x00434710
void RHArtificialMalignity::FUN_00434710(void *actor)
{
    switch (RHMalignityField<int>(actor, 0xb0))
    {
    case 7:
    case 8:
        switch (RHMalignityField<int>(&VirtualBase(), 0x14))
        {
        case 0x29:
        case 0x2a:
        case 0x2b:
        case 0x2c:
        case 0x2d:
        case 0x2e:
        case 0x2f:
        case 0x30:
        case 0x31:
        case 0x32:
        case 0x33:
        case 0x34:
        case 0x41:
        case 0xf1:
        case 0xf2:
        {
            RHMalignityList &list = M(RHMalignityList, 0x194);
            RHMalignityNode *head = list.m_head;
            RHMalignityNode *previous = head->previous;
            RHMalignityNode *node = (RHMalignityNode *)::operator new(sizeof(RHMalignityNode));
            node->next = head ? head : node;
            node->previous = previous ? previous : node;
            head->previous = node;
            node->previous->next = node;
            RHSeqList::CopyData((RHSequenceElement **)&node->value, (RHSequenceElement *const *)&actor);
            ++list.m_count;
            list.m_dirty = true;
            return;
        }
        default:
            VirtualBase().FUN_0041a3e0();
            VirtualBase().Unk00418c40(0x21, 0);
            RHMalignityField<void *>(&VirtualBase(), 0x8c) = actor;
            ((RHArtificialIntelligence *)((char *)this + ((int *)*(void **)this)[1]))->FUN_00412d60(VirtualBase().FUN_004165e0(actor, true), (short)RHMalignityActorHeight(actor), 0);
            VirtualBase().SetReactionState(2);
            VirtualBase().V10(2, 0x29);
            ((RHElementActorNPC *)VirtualBase().m_actor)->FUN_00487aa0(RHMalignityField<void *>(&VirtualBase(), 0x8c));
            if (RHMalignityField<int>(M(void *, 0x334), 0x58) == 1)
                VirtualBase().Unk00416710(60);
            else
                VirtualBase().Unk00416710(30);
            return;
        }
    case 3:
        if (RHMalignityField<int>(&VirtualBase(), 0x14) >= 0x35 && RHMalignityField<int>(&VirtualBase(), 0x14) <= 0x38)
        {
            RHMalignityList &list = M(RHMalignityList, 0x1b8);
            RHMalignityNode *head = list.m_head;
            RHMalignityNode *previous = head->previous;
            RHMalignityNode *node = (RHMalignityNode *)::operator new(sizeof(RHMalignityNode));
            node->next = head ? head : node;
            node->previous = previous ? previous : node;
            head->previous = node;
            node->previous->next = node;
            void **destination = &node->value;
            if (destination)
                new (destination) void *(actor);
            ++list.m_count;
            list.m_dirty = true;
            return;
        }
        VirtualBase().Unk00410600();
        VirtualBase().Unk00418c40(0x21, 0);
        ((RHArtificialIntelligence *)((char *)this + ((int *)*(void **)this)[1]))->FUN_00412d60(VirtualBase().FUN_004165e0(actor, true), (short)RHMalignityActorHeight(actor), 0);
        VirtualBase().SetReactionState(2);
        RHMalignityField<void *>(&VirtualBase(), 0x8c) = actor;
        ((RHElementActorNPC *)VirtualBase().m_actor)->FUN_00487aa0(RHMalignityField<void *>(&VirtualBase(), 0x8c));
        VirtualBase().V10(2, 0x35);
        FUN_00438620(60);
        return;
    }
}

#include "RHOrderCore.h"
#include "RHTitbitsCore.h"

extern RHTitbits *g_unk0x6c10e8;

// STUB: GAME 0x0042e450
bool RHArtificialMalignity::ThinkAlertingEvent(RHMalignityStimulus &stimulus)
{
    RHMalignityStimulus data = stimulus;
    RHElementActorHuman *target = static_cast<RHElementActorHuman *>(data.m_actor);
    RHArtificialIntelligence &base = VirtualBase();
    switch (stimulus.m_20)
    {
    case 0:
        switch (base.m_0c)
        {
        case 1: case 2: case 3:
            if (!FUN_0044d750(stimulus))
                EventViewStandardProcedure(target);
            break;
        case 4:
            switch (base.m_14)
            {
            case 0x98: case 0x99: case 0x9a: case 0x9e: case 0x9f: case 0xc0:
                if (m_targets.Find(target) == -1)
                    m_targets.InsertLast(target);
                break;
            case 0xae: case 0xaf:
                if (!target->m_1ce)
                    EventViewStandardProcedure(target);
                break;
            case 0xc9: case 0xca: case 0xd5:
                FUN_00430020();
                M(bool, 0x285) = FUN_004334b0(target);
                BattleDecisions();
                break;
            case 0xcb: case 0xcc:
                if (static_cast<RHSector *>(base.m_npcActor->m_50->m_dc)->m_30 & 0x2000)
                    base.EnemyInHouseAlert();
                break;
            case 0xcf: case 0xd2: case 0xd3:
                FUN_00430020();
                if (!FUN_0044b940())
                    BattleDecisions();
                break;
            }
            break;
        case 5:
            if (target != M(RHElementActorHuman *, 0x348))
                EventViewStandardProcedure(target);
            break;
        case 6:
            if (base.m_14 != 0xdf && base.m_14 != 0xe8 && (base.m_14 == 0xde || M(unsigned short, 0x2a4) < 20))
            {
                ++M(unsigned short, 0x2a4);
                if (static_cast<RHSector *>(base.m_npcActor->m_50->m_dc)->m_30 & 0x2000)
                    base.EnemyInHouseAlert();
                else
                    base.FUN_00413240(base.FUN_0040cc20(target), 8, 2);
            }
            break;
        }
        break;
    case 2: case 9: case 0xa: case 0x20:
        if (base.m_0c >= 0 && base.m_0c <= 3 && !FUN_0044d750(stimulus))
        {
            switch (data.m_20)
            {
            case 2: EventHearStandardProcedure(*(RHnoise *)data.m_00); break;
            case 9: FUN_00434320(target); break;
            case 0xa: FUN_00434710(data.m_actor); break;
            case 0x20: EventGetArrowStandardProcedure(data.m_position); break;
            }
        }
        break;
    case 0xe:
        if (base.m_npcActor->RHElementActorHuman::m_260.count)
        {
            if (target->DetectionCamp() != base.m_npcActor->DetectionCamp() && !base.m_npcActor->FUN_0047d320(target))
                base.m_npcActor->EnterSwordFight(target, false, 0);
        }
        else if (base.m_14 == 0xd9)
        {
            base.V10(4, 0xf4);
            base.m_80 = target;
            RHUnk005866a0 *action = new RHUnk005866a0(1, 0x32, base.m_npcActor);
            action->Unk00586ed0(0x21, 0);
            action->Unk00586ed0(0x18, 0);
            action->Unk00586e00(0x22, false);
            RHSequenceManager::Instance()->Unk0058a940("", 0, action);
            base.m_npcActor->m_50->SetHeading(FUN_0040ec20(base.FUN_004165e0(base.m_80, true),
                base.FUN_004165e0(base.m_npcActor, true)).FUN_005fcc50(0.57357645f));
        }
        else
        {
            base.FUN_0041a3e0();
            if (stimulus.m_type != 3)
                base.m_80 = 0;
            else
            {
                if (target->m_kind5 == 0x14)
                {
                    int action = static_cast<RHElementActorNPC *>(target)->CurrentAIState();
                    if (action >= 0x2d && action <= 0x34)
                    {
                        base.m_84 = (unsigned long)target;
                        base.V10(2, 0x30);
                        base.SetReactionState(0);
                    }
                }
                else
                {
                    base.m_80 = target;
                    FUN_00432f80(base.m_80);
                }
                base.m_npcActor->FUN_00486f30(5);
            }
        }
        break;
    case 0x17:
        base.m_80 = target;
        M(bool, 0x285) = false;
        ((RHScriptBatchCalls *)&base)->Unk00419fd0(3, 30);
        base.V10(4, 0xa0);
        base.FUN_004235a0();
        base.Unk00416710(20);
        break;
    case 0x1c:
        if (!base.m_npcActor->RHElementActorHuman::m_260.count)
        {
            RHUnk00613e90 point;
            base.FUN_0041a3e0();
            base.m_reactionPosition = data.m_position;
            base.V10(2, 0xed);
            base.m_npcActor->FUN_00478e50(point);
            if (!g_unk0x6c10e8->FUN_005c8340(2, base.m_npcActor))
                g_unk0x6c10e8->AddTitbit(point, base.m_npcActor->m_50->Layer(), (RHtitbitKind)2,
                    base.m_npcActor, 0, 0, false, -1);
            base.m_npcActor->FUN_00486f70();
            base.Unk00416710(60);
        }
        break;
    case 0x27:
        if (!FUN_0044d750(stimulus))
            FUN_00439e70(RHMalignityField<void *>(&data, 0x14), data.m_position);
        break;
    case 0x2e:
        if (base.m_0c >= 1 && base.m_0c <= 2 && !FUN_0044d750(stimulus))
            FUN_00439f60(data);
        break;
    case 0x2f:
        if (base.m_0c >= 1 && base.m_0c <= 2)
            FUN_0043a080(data.m_position);
        break;
    case 0x33:
        base.m_80 = RHMalignityField<RHElement *>(&data, 0x18);
        base.m_reactionPosition = RHMalignityField<RHMalignityPosition>(&data, 4);
        M(unsigned short, 0x14c) = RHMalignityField<unsigned short>(&data, 0x14);
        base.V10(4, 0xcb);
        base.Unk00416710(RHMalignityField<unsigned short>(&data, 0));
        break;
    case 0x35:
        if (base.m_0c == 1 && !FUN_0044d750(stimulus))
            FUN_00433790(data.m_position);
        break;
    case 0x36:
        if (base.m_14 == 0xb7 || base.m_14 == 0xb8 || base.m_14 == 0xbc)
        {
            RHOrder *order = base.m_npcActor->m_134;
            if (base.m_14 == 0xb7 && order && order->m_24 == 0xab)
                break;
            base.m_80 = target;
            base.FUN_0041a3e0();
            RHUnk005866a0 *action = new RHUnk005866a0(1, 0xb0, base.m_npcActor);
            ((RHSequenceElementGeneric *)action)->FUN_00587060(0x1a, base.m_80->m_50->m_c);
            RHSequenceManager::Instance()->Unk0058a940("", 0, action);
            base.m_npcActor->Unk0046bcf0(1, 12);
            base.m_npcActor->UpdateShield();
            base.m_npcActor->FUN_00487aa0(base.m_80);
            base.V10(4, 0xb7);
            base.Unk00416710(15);
        }
        break;
    case 0x37:
        if (base.m_0c >= 0 && base.m_0c <= 2)
            FUN_004457c0(data.m_position);
        break;
    case 0x46:
        if (base.m_0c == 0)
            break;
        if (base.m_0c == 4)
        {
            switch (base.m_14)
            {
            case 0xa0: case 0xa1: case 0xa2: case 0xac: case 0xad: case 0xec:
                return false;
            }
        }
        base.V10(3, 0xfc);
        base.FUN_0041a3e0();
        base.SetReactionState(2);
        base.m_npcActor->FUN_0048e420(0);
        base.Unk00416710(100);
        break;
    }
    return false;
}

extern char g_consoleFrozen;

// Residual: rebuilt keeps a zero register in ebx; native enregisters frame there.
// STUB: GAME 0x00434aa0
void RHArtificialMalignity::V18(unsigned char frame)
{
    if (m_14 == 0x24 && m_npcActor->FUN_0046bd20() != 0x89)
        VirtualBase().DispatchWorldEvent(0x1b);
    if (m_14 == 0xe8 && m_npcActor->FUN_0046bd20() == 0xa1)
        FUN_0044d1d0();
    if (!m_98 && !g_consoleFrozen)
    {
        switch (m_14)
        {
        case 0xa0:
        case 0xa7:
            Unk00416710(10);
            break;
        }
    }
    RHOrder *order = m_npcActor->m_134;
    if (order && order->m_24 == 0 && m_0c == 1 && rand() % 12 == 0)
    {
        if (m_soldierProfile->m_58 == 1)
            Unk00418c40(0x3d, 0);
        else if (m_npcActor->IsVIP())
            Unk00418c40(0x72, 0);
    }
    FUN_00447070(true);
    if (frame & 0x3f)
        return;
    switch (m_14)
    {
    case 0x07: case 0x09: case 0x0d: case 0x17: case 0x2a: case 0x2b: case 0x2e: case 0x33:
    case 0x36: case 0x3f: case 0x48: case 0x49: case 0x4c: case 0x4d: case 0x4f: case 0x5c:
    case 0x5e: case 0x66: case 0x6b: case 0x6e: case 0x6f: case 0x79: case 0x7a: case 0x7d:
    case 0x80: case 0x86: case 0x87: case 0x8d: case 0x9b: case 0x9c: case 0x9d: case 0xa8:
    case 0xac: case 0xad: case 0xae: case 0xb5: case 0xbc: case 0xc1: case 0xc3: case 0xc6:
    case 0xc7: case 0xcc: case 0xcf: case 0xd0: case 0xd1: case 0xd2: case 0xdc: case 0xdd:
    case 0xde: case 0xdf: case 0xe0: case 0xe5: case 0xe6: case 0xe8: case 0xec: case 0xee:
    case 0xef: case 0xf0: case 0xf1: case 0xf6: case 0xfa:
    {
        int action = m_npcActor->FUN_0046bd20();
        if (action >= 0x37 && (action <= 0x3a || action == 0xa1))
        {
            if (!RHSequenceManager::Instance()->FUN_0058bd70(m_npcActor, 0))
            {
                if (m_38a < 3)
                    ++m_38a;
                else if (m_378.area)
                {
                    Unk00412240(m_378, m_388, 1.0f);
                    m_38a = 0;
                }
                else
                {
                    VirtualBase().DispatchWorldEvent(4);
                    m_38a = 0;
                }
            }
            else
                m_38a = 0;
        }
        break;
    }
    default:
        m_38a = 0;
        break;
    }
    if (frame == 0 && m_24 > 0)
    {
        if (!m_18 && m_0c && m_24 > 20)
            Unk00418c40(0x24, 0);
        --m_24;
    }
}

// STUB: GAME 0x00435bd0
bool RHArtificialMalignity::V28()
{
    if (m_14 != 0xb)
        return false;
    if (m_npcActor->m_134 && m_npcActor->m_134->m_24 == 1)
        return false;
    if (m_16f || m_170)
        return false;
    VirtualBase().V10(1, 0xc);
    FUN_0041a3e0();
    V04(rand() & 3);
    return true;
}

// FUNCTION: GAME 0x0044d6a0
void RHArtificialMalignity::FUN_0044d6a0()
{
    m_288 = 0;
    m_28c = 0;
    m_290 = 0;
}

class RHProfileManager;
RHProfileManager *RHUnk00436500GetProfileManager();

// FUNCTION: GAME 0x00436400
int RHArtificialMalignity::V0c(SBFile &file)
{
    file.Access(&m_soldierProfileIndex, 4);
    typedef std::vector<RHSoldierProfile *> SoldierProfiles;
    unsigned count = RHMalignityField<SoldierProfiles>(RHUnk00436500GetProfileManager(), 0x20).size();
    unsigned index = m_soldierProfileIndex;
    if (index < count)
        m_soldierProfile = RHMalignityField<SoldierProfiles>(RHUnk00436500GetProfileManager(), 0x20)[index];
    else
        m_soldierProfile = RHMalignityField<SoldierProfiles>(RHUnk00436500GetProfileManager(), 0x20)[0];
    short unused;
    file.Access(&unused, 2);
    unsigned char mode;
    file.Access(&mode, 1);
    mode &= 0x7f;
    switch (mode)
    {
    case 3:
        m_20 = 4;
        break;
    case 2:
        m_20 = 2;
        break;
    case 1:
        m_20 = 1;
        break;
    }
    file.Access(&m_24, 1);
    return 8;
}

// STUB: GAME 0x00449df0
bool RHArtificialMalignity::FUN_00449df0(RHMalignityPosition *out)
{
    RHArtificialIntelligence &base = VirtualBase();
    void *leader = RHMalignityField<void *>(&base, 0x8c);
    if (!RHMalignityField<bool>(leader, 0x12))
    {
        *out = base.FUN_004165e0(leader, true);
        return false;
    }
    RHMalignityPosition leaderPosition = base.FUN_004165e0(leader, true);
    RHMalignityPosition ownPosition = base.FUN_004165e0(base.m_actor, true);
    float ownDistance = FUN_0040ec20(ownPosition, leaderPosition).Unk005fc6d0(1.0f);
    RHHumanEngineActorArray *actors = (RHHumanEngineActorArray *)g_pEngine;
    unsigned short count = actors->Size();
    for (unsigned short index = 0; index < count; ++index)
    {
        RHMalignityActorCalls *actor = (*actors)[index];
        if (actor == (RHMalignityActorCalls *)base.m_actor)
            continue;
        void *actorBase = (char *)actor + RHMalignityField<int *>(actor, 0x49c)[1];
        int type = RHMalignityField<int>(actorBase, 0x4b0);
        if (type < 0x35)
            continue;
        if (type <= 0x36)
        {
            if (RHMalignityField<void *>(actorBase, 0x528) != leader)
                continue;
            if (!base.m_npcActor->IsDetecting180Degrees(reinterpret_cast<RHElementActorHuman *>(actor)))
                continue;
            RHMalignityPosition actorPosition = base.FUN_004165e0(actor, true);
            float actorDistance = FUN_0040ec20(actorPosition, leaderPosition).Unk005fc6d0(1.0f);
            if (!(actorDistance < ownDistance))
                continue;
            *out = base.FUN_004165e0(actor, true);
            return false;
        }
        if (type != 0x37)
            continue;
        if (RHMalignityField<void *>(actorBase, 0x528) != leader)
            continue;
        if (!base.m_npcActor->IsDetecting180Degrees(reinterpret_cast<RHElementActorHuman *>(actor)))
            continue;
        *out = base.FUN_004165e0(actor, true);
        return false;
    }
    return true;
}

// FUNCTION: GAME 0x0044a090
bool RHArtificialMalignity::FUN_0044a090()
{
    if (RHMalignityField<unsigned short>(M(void *, 0x334), 0x38) == 0)
        return false;
    if (RHMalignityField<unsigned char>(&VirtualBase(), 0x24) > 0)
        return false;
    void *target = FUN_0043d780(2);
    RHMalignityField<void *>(&VirtualBase(), 0x80) = target;
    if (!RHMalignityField<void *>(&VirtualBase(), 0x80))
        return false;
    float distance = VirtualBase().FUN_0041a0b0(RHMalignityField<void *>(&VirtualBase(), 0x80));
    if (!RHMalignityField<void *>(RHMalignityField<void *>(&VirtualBase(), 0x80), 0x268) &&
        !(RHMalignityField<RHSword *>(VirtualBase().m_actor, 0x25c)->GetRange(2) < distance))
        return false;
    switch (RHMalignityField<int>(&VirtualBase(), 0x14))
    {
    case 0x99:
    case 0xbe:
        return true;
    }
    if (RHMalignityField<void *>(RHMalignityField<void *>(&VirtualBase(), 0x80), 0x268))
        return true;
    unsigned short count = (unsigned short)RHMalignityField<RHMalignityList>(&VirtualBase(), 0x100).size();
    for (unsigned short index = 0; index < count; ++index)
    {
        RHMalignityList &list = RHMalignityField<RHMalignityList>(&VirtualBase(), 0x100);
        list.FUN_005c8e40(index);
        RHMalignityTargetCalls *actor = (RHMalignityTargetCalls *)list.m_current->value;
        if ((void *)actor == VirtualBase().m_actor)
            continue;
        if ((actor->m_04 & 0x1f) != 0x14)
            continue;
        if (!((RHMalignityActorCalls *)actor)->V11c())
            continue;
        if (RHMalignityField<unsigned short>(RHMalignityField<void *>(actor, 0xa1c), 0x38) >= RHMalignityField<unsigned short>(M(void *, 0x334), 0x38))
            continue;
        switch (RHMalignityField<int>((char *)actor + RHMalignityField<int *>(actor, 0x49c)[1], 0x4b0))
        {
        case 0x9b:
        case 0x9c:
        case 0x9d:
        case 0xa0:
        case 0xa1:
        case 0xa2:
        case 0xac:
        case 0xad:
        case 0xec:
            if (RHMalignityField<void *>((char *)actor + RHMalignityField<int *>(actor, 0x49c)[1], 0x51c) == RHMalignityField<void *>(&VirtualBase(), 0x80))
                return true;
            break;
        case 0xa6:
        case 0xa7:
        case 0xa8:
            if (reinterpret_cast<RHElementActorNPC *>(actor)->IsDetecting180Degrees(static_cast<RHElementActorHuman *>(VirtualBase().m_80)))
                return true;
            break;
        }
    }
    return false;
}

// STUB: GAME 0x0044a2d0
void RHArtificialMalignity::FUN_0044a2d0(RHMalignityPosition position)
{
    RHArtificialIntelligence &base = VirtualBase();
    RHElementActor *self = (RHElementActor *)base.m_actor;
    RHMalignityList candidates;
    candidates.m_allocator = 0;
    candidates.m_head = (RHMalignityNode *)((RHUnk0046eb30 *)&candidates)->Unk0059f720(0, 0);
    candidates.m_count = 0;
    candidates.m_current = candidates.m_head;
    candidates.m_dirty = true;
    candidates.m_index = 0;
    int team = ((RHMalignityActorCalls *)self)->V130();
    base.m_reactionPosition = position;
    RHMalignityAlertPayload payload;
    payload.position = position;
    payload.unknown = 0;
    payload.actor = self;
    base.Unk00418c40(0x33, 0);
    RHMalignityTeam &teamData = RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4d00)[team];
    unsigned short count = (unsigned short)teamData.actors.size();
    unsigned best = 0xffffffff;
    RHElementActor *closeTarget = 0;
    RHElementActor *farTarget = 0;
    for (unsigned short teamIndex = 0; teamIndex < count; ++teamIndex)
    {
        RHElementActor *actor = (RHElementActor *)teamData.actors[teamIndex];
        unsigned distance = (unsigned)base.FUN_0041a010(actor);
        if (actor == self)
            continue;
        if (!((RHMalignityActorCalls *)actor)->V120())
            continue;
        if (RHMalignityField<char>(actor, 0xa38))
            continue;
        void *positionInterface = RHMalignityField<void *>(actor, 0x50);
        void *flagPointer = RHMalignityField<void *>(positionInterface, 0xe0);
        if (flagPointer != 0 && ((RHMalignityField<unsigned>(flagPointer, 0x30) >> 13) & 1) != 0)
            continue;
        if (distance < 640000)
        {
            RHMalignityStimulus stimulus(0x2e, payload);
            ((RHMalignityReactionCalls *)((char *)actor +
                RHMalignityField<int *>(actor, 0x49c)[1] + 0x49c))->V24(&stimulus);
            int status = RHMalignityField<int>(
                RHMalignityField<void *>(actor, 0xa1c), 0x58);
            if (status == 0)
            {
                if (!closeTarget)
                {
                    ((RHAIUnk0044e8b0 *)&candidates)->FUN_00424410(
                        RHMalignityIterator(candidates.m_head), actor);
                    candidates.m_dirty = true;
                }
            }
            else if (status == 1 && distance < best)
            {
                closeTarget = actor;
                best = distance;
            }
        }
        else
        {
            int status = RHMalignityField<int>(
                RHMalignityField<void *>(actor, 0xa1c), 0x58);
            if (status == 1 && distance < best)
            {
                farTarget = actor;
                best = distance;
            }
        }
    }
    if (closeTarget)
    {
        RHMalignityStimulus stimulus(0x2f, payload);
        ((RHMalignityReactionCalls *)((char *)closeTarget +
            RHMalignityField<int *>(closeTarget, 0x49c)[1] + 0x49c))->V24(&stimulus);
    }
    else if (farTarget && candidates.m_count > 0)
    {
        RHElementActor *nearest = 0;
        unsigned short limit = (unsigned short)candidates.m_count;
        for (unsigned short nearIndex = 0; nearIndex < limit; ++nearIndex)
        {
            RHElementActor *actor = (RHElementActor *)teamData.actors[nearIndex];
            RHUnk00613e90 difference =
                RHMalignityField<RHUnk00613e90>(
                    RHMalignityField<void *>(actor, 0x50), 0x10)
                    .FUN_005df550(RHMalignityField<RHUnk00613e90>(
                        RHMalignityField<void *>(farTarget, 0x50), 0x10));
            difference.y *= 1.7434468269348145f;
            unsigned distance = (unsigned)(difference.x * difference.x +
                difference.y * difference.y + difference.z * difference.z);
            if (distance < best)
            {
                best = distance;
                nearest = actor;
            }
        }
        if (nearest)
        {
            RHMalignityStimulus stimulus(0x2f, payload);
            ((RHMalignityReactionCalls *)((char *)nearest +
                RHMalignityField<int *>(nearest, 0x49c)[1] + 0x49c))->V24(&stimulus);
        }
    }
    while (candidates.m_head->next != candidates.m_head)
    {
        RHMalignityNode *node = candidates.m_head->next;
        ((RHUnk0046eb30 *)&candidates)->erase(RHScriptIter((RHScriptNode *)node));
    }
    while (candidates.m_head->next != candidates.m_head)
    {
        RHMalignityNode *node = candidates.m_head->next;
        ((RHUnk0046eb30 *)&candidates)->erase(RHScriptIter((RHScriptNode *)node));
    }
    operator delete(candidates.m_head);
}

// FUNCTION: GAME 0x0044a760
void RHArtificialMalignity::FUN_0044a760(void *actor)
{
    if (RHMalignityField<unsigned short>(actor, 0x23c) != 0)
    {
        FUN_0044a830(actor);
        return;
    }
    RHMalignityField<void *>(&VirtualBase(), 0x88) = actor;
    ((RHMalignityDataView *)this)->m_d0 = VirtualBase().FUN_004165e0(actor, true);
    VirtualBase().SetReactionState(3);
    VirtualBase().V10(3, 0x6e);
    ((RHElementActorNPC *)VirtualBase().m_actor)->FUN_00487aa0(actor);
    VirtualBase().FUN_00412cf0(RHMalignityField<RHMalignityPosition>(&VirtualBase(), 0xd0), 0x1e, 1);
    ((RHArtificialIntelligence *)&VirtualBase())->Unk00416710(10);
}

struct RHMalignityHumanList : RHHumanListStorage
{
    explicit RHMalignityHumanList(char allocator)
    {
        ((char *)this)[0] = allocator;
        head = Unk0059f720(0, 0);
        count = 0;
        valid = 1;
    }
    ~RHMalignityHumanList()
    {
        RHScriptNode *sentinel = head;
        RHScriptNode *node = sentinel->next;
        while (node != sentinel)
        {
            RHScriptNode *removed = node;
            node = node->next;
            removed->prev->next = removed->next;
            removed->next->prev = removed->prev;
            operator delete(removed);
            --count;
        }
        node = head->next;
        while (node != head)
        {
            RHScriptNode *removed = node;
            node = node->next;
            ((RHUnk0046eb30 *)this)->erase(RHScriptIter(removed));
        }
        ::operator delete(head);
    }
};

// STUB: GAME 0x0044a830
void RHArtificialMalignity::FUN_0044a830(void *actor)
{
    void *nearest = 0;
    char allocator;
    RHMalignityHumanList opponents(allocator);
    ((RHElementActorHuman *)actor)->FUN_004857b0(opponents);
    float nearestDistance = 4294967296.0f;
    for (unsigned index = 0; index < (unsigned short)opponents.count; ++index)
    {
        ((RHMalignityList *)&opponents)->FUN_005c8e40(index);
        void *candidate = opponents.cursor->data;
        float distance = VirtualBase().FUN_0041a0b0(candidate);
        if (distance < nearestDistance)
        {
            nearestDistance = distance;
            nearest = candidate;
        }
    }
    RHMalignityField<void *>(&VirtualBase(), 0x88) = actor;
    RHMalignityField<void *>(&VirtualBase(), 0x8c) = nearest;
    RHPositionInterface *actorBounds =
        (RHPositionInterface *)((char *)RHMalignityField<void *>(actor, 0x50) + 4);
    RHPositionInterface *nearestBounds =
        (RHPositionInterface *)((char *)RHMalignityField<void *>(nearest, 0x50) + 4);
    void *radius = actorBounds->Unk0055fa10(actorBounds->m_88);
    RHMalignityPosition position;
    unsigned heading;
    if (g_unk0x6c0a9c->Unk004f9170(actorBounds->m_20, nearestBounds->m_20, actorBounds->m_da, radius))
    {
        position = VirtualBase().FUN_004165e0(nearest, true);
        heading = ((RHMalignityTargetCalls *)nearest)->V068() + 15;
    }
    else
    {
        position = VirtualBase().FUN_004165e0(actor, true);
        heading = 15;
    }
    VirtualBase().V10(3, 0x6f);
    VirtualBase().FUN_00412cf0(position, heading, 1);
    ((RHArtificialIntelligence *)&VirtualBase())->Unk00416710(10);
}

// FUNCTION: GAME 0x0044afa0
bool RHArtificialMalignity::FUN_0044afa0(void *target)
{
    RHMalignityTargetCalls *actor = (RHMalignityTargetCalls *)target;
    if (((RHMalignityActorCalls *)VirtualBase().m_actor)->Vf8() &&
        ((actor->m_04 & 0xf) == 4 || !actor->V168()))
        return false;
    if ((actor->m_04 & 0xf) == 4 && actor->V0f8())
        return false;
    return true;
}



// STUB: GAME 0x0044aa70
RHElementActor *RHArtificialMalignity::FUN_0044aa70()
{
    RHArtificialIntelligence &base = VirtualBase();
    RHElementActorHuman *self = (RHElementActorHuman *)base.m_actor;
    RHUnk005fc3b0 offset;
    RHUnk005fc3b0 direction;
    SBGeoPoint2D origin;
    direction.Unk005fcd40(RHMalignityHeading(base.m_actor), 1.0f);
    origin = base.FUN_0040cc20(base.m_actor);
    unsigned short targetCount = (unsigned short)m_targets.size();
    for (unsigned short targetIndex = 0; targetIndex < targetCount; ++targetIndex)
    {
        m_targets.GoTo(targetIndex);
        RHElementActor *target = *m_targets.m_current;
        RHMalignityField<unsigned short>(target, 0x200) = 0;
    }
    unsigned short allyCount = (unsigned short)base.m_100.size();
    for (unsigned short allyIndex = 0; allyIndex < allyCount; ++allyIndex)
    {
        base.m_100.GoTo(allyIndex);
        RHElementActor *ally = (RHElementActor *)*base.m_100.Current();
        if (ally == (RHElementActor *)base.m_actor)
            continue;
        {
            SBGeoPoint2D position = base.FUN_0040cc20(ally);
            offset.FUN_005fc430(position.Unk005fc110(origin));
        }
        offset.m_y *= 1.7434468269348145f;
        RHMalignityField<float>(ally, 0x204) = offset.Unk005fc6d0(1.0f);
        RHMalignityField<float>(ally, 0x208) = direction.FUN_005fca90(offset, 1.0f);
        if ((RHMalignityField<unsigned>(ally, 4) & 0x1f) == 0x14)
        {
            void *allyBase = (char *)ally + RHMalignityField<int *>(ally, 0x49c)[1];
            void *source = RHMalignityField<void *>(allyBase, 0x51c);
            int type = RHMalignityField<int>(allyBase, 0x4b0);
            if (source && type >= 0xb0 && type <= 0xb2)
                ++RHMalignityField<unsigned short>(source, 0x200);
        }
    }
    unsigned range = self->m_bow->FUN_004500a0();
    float rangeSquared = (float)range * (float)range;
    float best = 4294967296.0f;
    RHElementActor *bestActor = 0;
    targetCount = (unsigned short)m_targets.size();
    for (unsigned short scoreIndex = 0; scoreIndex < targetCount; ++scoreIndex)
    {
        m_targets.GoTo(scoreIndex);
        RHElementActor *target = *m_targets.m_current;
        {
            SBGeoPoint2D position = base.FUN_0040cc20(target);
            offset.FUN_005fc430(position.Unk005fc110(origin));
        }
        offset.m_y *= 1.7434468269348145f;
        float distance = offset.Unk005fc6d0(1.0f);
        float angle = direction.FUN_005fca90(offset, 1.0f);
        if (!(distance <= rangeSquared))
            continue;
        if (!FUN_0044afa0(target))
            continue;
        if (distance > 10000.0f && ((RHMalignityActorCalls *)base.m_actor)->V130() == 0 &&
            RHMalignityField<unsigned char>(g_pEngine, 0x4aa8) != 0 &&
            !((RHMalignityActorCalls *)base.m_actor)->Vf4())
            distance += (float)(rand() % 10000);
        distance += (float)(RHMalignityField<unsigned short>(target, 0x200) * 10000);
        if (!(distance <= best))
            continue;
        if (!FUN_0044afa0(target))
            continue;
        bool blocked = false;
        unsigned short visibleCount = (unsigned short)base.m_100.size();
        for (unsigned short visibleIndex = 0; visibleIndex < visibleCount && !blocked; ++visibleIndex)
        {
            base.m_100.GoTo(visibleIndex);
            RHElementActor *ally = (RHElementActor *)*base.m_100.Current();
            if (ally == (RHElementActor *)base.m_actor)
                continue;
            if (!(RHMalignityField<float>(ally, 0x204) <= distance))
                continue;
            if (!(((RHMalignityActorCalls *)base.m_actor)->V130() != 0 ||
                  RHMalignityField<unsigned char>(g_pEngine, 0x4aa8) == 0 ||
                  ((RHMalignityActorCalls *)base.m_actor)->Vf4() ||
                  (RHMalignityField<unsigned>(ally, 4) & 0xf) == 0xc))
                continue;
            if (!(RHMalignityField<int>(ally, 0x144) < 0xc ||
                  RHMalignityField<int>(ally, 0x144) > 0xe))
                continue;
            float angleDifference = fabsf(angle - RHMalignityField<float>(ally, 0x208));
            while (6.2831855f < angleDifference)
                angleDifference -= 6.2831855f;
            if (angleDifference < 0.25f)
                blocked = true;
        }
        if (!blocked)
        {
            best = distance;
            bestActor = target;
        }
    }
    return bestActor;
}

// FUNCTION: GAME 0x0044b000
void RHArtificialMalignity::FUN_0044b000()
{
    int team = ((RHMalignityActorCalls *)VirtualBase().m_actor)->V130();
    if (RHMalignityField<int>(M(void *, 0x334), 0x58) != 0)
        return;
    unsigned short count = (unsigned short)RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4d00)[team].actors.size();
    void *actor;
    unsigned short index = 0;
    if (index >= count)
        return;
    for (;;)
    {
        actor = RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4d00)[team].actors[index];
        if (RHMalignityField<int>(RHMalignityField<void *>(actor, 0xa1c), 0x58) == 1)
        {
            char *base = (char *)actor + RHMalignityField<int *>(actor, 0x49c)[1];
            if (RHMalignityField<int>(base, 0x4a8) == 1 || RHMalignityField<int>(base, 0x4b0) == 0x29)
            {
                float distance = VirtualBase().FUN_0041a010(actor);
                if (distance < 40000.0f ||
                    (distance < 122500.0f ? static_cast<RHElementActorNPC *>(actor)->IsDetecting180Degrees(VirtualBase().m_npcActor)
                                          : static_cast<RHElementActorNPC *>(actor)->IsDetecting(VirtualBase().m_npcActor)))
                    break;
            }
        }
        if (++index >= count)
            return;
    }
    ((RHMalignityAlertCalls *)((char *)actor + RHMalignityField<int *>(actor, 0x49c)[1] + 0x49c))->FUN_0042c890(0x21, VirtualBase().m_actor);
}


// FUNCTION: GAME 0x0044b120
bool RHArtificialMalignity::FUN_0044b120(const RHMalignityPosition &position)
{
    int team = ((RHMalignityActorCalls *)VirtualBase().m_actor)->V130();
    unsigned short count = (unsigned short)RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4d00)[team].actors.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        void **actors = RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4d00)[team].actors.m_first;
        void *actor = actors[index];
        int state = RHMalignityField<int>((char *)actor + RHMalignityField<int *>(actor, 0x49c)[1], 0x4b0);
        if (state >= 0x3e && state <= 0x40)
        {
            if (FUN_0040ec20(VirtualBase().FUN_004165e0(actor, true), position).FUN_005fc700(1.0f) < 150.0f)
                return true;
        }
    }
    return false;
}

// STUB: GAME 0x0044b270
void RHArtificialMalignity::FUN_0044b270()
{
    RHArtificialIntelligence &base = VirtualBase();
    int team = ((RHMalignityActorCalls *)base.m_actor)->V130();
    base.m_90 = 0;
    base.m_100.clear();
    base.m_100.dirty = true;
    unsigned short count = (unsigned short)RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4d00)[team].actors.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        void *actor = RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4d00)[team].actors[index];
        void *profile = RHMalignityField<void *>(actor, 0xa1c);
        if (RHMalignityField<int>(profile, 0x58) != 0)
            continue;
        char *ai = (char *)actor + RHMalignityField<int *>(actor, 0x49c)[1];
        int state = RHMalignityField<int>(ai, 0x4b0);
        if (state < 0x29 || state > 0x34)
            continue;
        base.FUN_0041a010(actor);
        if (!base.m_npcActor->FUN_0048a130(actor))
            continue;
        ((RHMalignityAlertCalls *)(ai + 0x49c))->FUN_0042c890(0x30, base.m_actor);
        base.m_100.value = actor;
        int found = -1;
        int position = 0;
        for (RHArtificialIntelligenceCachedList<void *>::iterator it = base.m_100.begin();
             it != base.m_100.end(); ++it, ++position)
        {
            if (*it == actor)
            {
                found = position;
                break;
            }
        }
        if (found == -1)
        {
            base.m_100.push_back(actor);
            base.m_100.dirty = true;
        }
        base.m_100.found = found;
        base.m_100.index = found;
        base.m_100.searching = false;
        if (base.m_90 == 0)
            base.m_90 = (unsigned long)actor;
    }
    void *selected = (void *)base.m_90;
    if (selected)
    {
        int height = (int)RHMalignityField<float>(RHMalignityField<void *>(selected, 0x50), 0x18);
        base.FUN_00412d60(base.FUN_004165e0(selected, true), (short)height, 0);
        base.Unk00418c40(0x3a, 0x100);
    }
}

#include "RHSectorArchery.h"
#include "RHArcheryPoint.h"

DECOMP_SIZE_ASSERT(RHSectorArchery, 0x84)
DECOMP_SIZE_ASSERT(RHUnk00522540, 0x1c)
DECOMP_STATIC_ASSERT(offsetof(RHSectorArchery, m_58) == 0x58)
DECOMP_STATIC_ASSERT(offsetof(RHSectorArchery, m_7c) == 0x7c)
DECOMP_STATIC_ASSERT(offsetof(RHSectorArchery, m_7e) == 0x7e)
DECOMP_STATIC_ASSERT(offsetof(RHSectorArchery, m_80) == 0x80)
DECOMP_STATIC_ASSERT(offsetof(RHSectorArchery, m_82) == 0x82)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00522540, m_c) == 0xc)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00522540, m_10) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00522540, m_14) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00522540, m_18) == 0x18)

// STUB: GAME 0x0044b4e0
bool RHArtificialMalignity::FUN_0044b4e0(const RHUnk00571160Position &position)
{
    bool found = false;
    FUN_0044b810(0);
    unsigned short count = (unsigned short)marrayArcherySectors.size();
    unsigned short sectorIndex = 0;
    RHSectorArchery *sector;
    while (sectorIndex < count && !found)
    {
        sector = marrayArcherySectors[sectorIndex];
        if (sector->m_82 < sector->m_80 && sector->IsInside(position))
            found = true;
        ++sectorIndex;
    }
    --sectorIndex;
    if (!found)
        return false;
    unsigned nearest = 0xffffffff;
    unsigned nearestAvailable = 0xffffffff;
    RHUnk00522540 *selected = 0;
    unsigned short nearestIndex;
    unsigned short availableIndex;
    RHMalignityPosition origin;
    origin = VirtualBase().FUN_004165e0(VirtualBase().m_actor, true);
    unsigned short pointCount = (unsigned short)sector->m_58.size();
    unsigned short index = 0;
    if (pointCount > 0)
    {
        do
        {
            RHUnk00522540 *point = sector->m_58[index];
            RHMalignityPosition target;
            target.x = point->m_x;
            target.y = point->m_y;
            target.layer = point->m_c;
            target.area = point->m_10;
            if (FUN_00445510(target, RHMalignityField<void *>(&VirtualBase(), 0x80)))
                return false;
            RHMalignityPosition destination;
            destination.x = point->m_x;
            destination.y = point->m_y;
            destination.layer = point->m_c;
            destination.area = point->m_10;
            unsigned distance = (unsigned)FUN_0040ec20(origin, destination).Unk005fc6d0(1.0f);
            if (origin.area != point->m_10)
                distance += 10000;
            if (!point->m_14)
            {
                if (nearest > distance)
                {
                    nearest = distance;
                    nearestIndex = index;
                }
            }
            if (point->m_14 && !point->m_18 && nearestAvailable > distance)
            {
                nearestAvailable = distance;
                selected = point;
                availableIndex = index;
            }
            ++index;
        } while (index < pointCount);
    }
    if (!selected)
        return false;
    M(unsigned short, 0x280) = sectorIndex;
    if (nearestIndex < sector->m_7c)
    {
        M(unsigned short, 0x282) = nearestIndex;
        M(char, 0x284) = 1;
    }
    else if (nearestIndex > sector->m_7e)
    {
        M(unsigned short, 0x282) = nearestIndex;
        M(char, 0x284) = -1;
    }
    else
    {
        if (nearestIndex < availableIndex)
        {
            M(char, 0x284) = 1;
            M(unsigned short, 0x282) = availableIndex - 1;
        }
        else
        {
            M(char, 0x284) = -1;
            M(unsigned short, 0x282) = availableIndex + 1;
        }
        FUN_0044b810(selected);
    }
    FUN_0044b840(sector);
    return true;
}

// FUNCTION: GAME 0x0044b7b0
void *RHArtificialMalignity::FUN_0044b7b0()
{
    void *path = g_unk0x006c06d0[M(unsigned short, 0x280)];
    if (M(unsigned short, 0x282) < (unsigned short)RHMalignityField<RHArtificialIntelligenceStaticArray>(path, 0x58).size())
        return RHMalignityField<void **>(path, 0x5c)[M(unsigned short, 0x282)];
    return 0;
}

// FUNCTION: GAME 0x0044b800
void RHArtificialMalignity::FUN_0044b800()
{
    M(unsigned short, 0x282) += M(char, 0x284);
}

// FUNCTION: GAME 0x0044b810
void RHArtificialMalignity::FUN_0044b810(void *point)
{
    if (M(void *, 0x278))
        RHMalignityField<void *>(M(void *, 0x278), 0x18) = 0;
    M(void *, 0x278) = point;
    if (point)
        RHMalignityField<void *>(point, 0x18) = VirtualBase().m_actor;
}

// FUNCTION: GAME 0x0044b840
void RHArtificialMalignity::FUN_0044b840(void *point)
{
    if (M(void *, 0x27c))
        --RHMalignityField<unsigned short>(M(void *, 0x27c), 0x82);
    M(void *, 0x27c) = point;
    if (point)
        ++RHMalignityField<unsigned short>(point, 0x82);
}

// FUNCTION: GAME 0x0044b870
bool RHArtificialMalignity::FUN_0044b870(void *area, unsigned short id)
{
    int team = ((RHMalignityActorCalls *)VirtualBase().m_actor)->V130();
    unsigned short count = (unsigned short)RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4cc0)[team].actors.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        RHMalignityTargetCalls *actor = (RHMalignityTargetCalls *)RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4cc0)[team].actors[index];
        if ((void *)actor != VirtualBase().m_actor &&
            RHMalignityField<unsigned short>(RHMalignityField<void *>(actor, 0x50), 0xde) == id &&
            !actor->V048() && !RHMalignityField<bool>(actor, 0x1ce) &&
            ((RHUnk0060bd40 *)area)->FUN_0060be00(*(const SBGeoPoint2D *)((char *)RHMalignityField<void *>(actor, 0x50) + 0x24)))
            return true;
    }
    return false;
}

#include "RHPathGeometryCalls.h"

// STUB: GAME 0x0044bc70
bool RHArtificialMalignity::GetGoodRiderAttackDestination(RHElementActorHuman *target,
    RHUnk00571160Position &destination, bool &attackNow)
{
    SBGeoPoint2D origin, targetPosition;
    RHUnk005fc3b0 toTarget;
    SBGeoVector2D normal, tangent, projected, overshoot;
    RHUnk005fc3b0 heading;
    SBGeoPoint2D endpoint, corner;
    RHUnk005fc3b0 along;
    SBGeoVector2D across;
    RHUnk0060bd40 polygon;
    RHUnk00571160Position position;

    origin = m_npcActor->m_50->m_20;
    m_npcActor->m_50->GetPosition(position);
    targetPosition = target->m_50->m_20;
    toTarget.FUN_005fc430(targetPosition.Unk005fc110(origin));
    toTarget.m_y *= 1.7434468269348145f;
    heading.Unk005fcd40(m_npcActor->m_50->m_d4, 1.0f);
    if (heading.FUN_005fc660(toTarget) < 0.0f)
        return false;

    float distanceSquared = toTarget.Unk005fc6d0(1.0f);
    float distance = (float)sqrt(distanceSquared);
    if (distance < 40.0f)
        return false;
    float cosine = (float)sqrt(1.0f - 1600.0f / distanceSquared);
    normal = toTarget.FUN_005fc8f0(false, 1.0f);
    normal.FUN_005fc7c0(1.0f);
    normal.FUN_005fc4d0(40.0f / cosine);
    tangent = toTarget.Unk005fc190(normal);
    tangent.FUN_005fc7c0(1.0f);
    tangent.FUN_005fc4d0(cosine * distance);
    projected.Set(tangent.m_x, tangent.m_y * 0.57357645f);
    overshoot = FUN_005fc580(projected.GetNormalized(1.0f), 80.0f);
    endpoint = origin.Unk005fc190(projected).Unk005fc190(overshoot);
    if (!g_unk0x6c0a9c->Unk004f9170(origin, endpoint, position.layer, &m_npcActor->m_50->Box()))
        return false;

    float length = projected.Unk005fc6a0(1.0f);
    float remainder = length;
    while (remainder > 80.0f)
        remainder -= 80.0f;
    along.FUN_005fc430(projected.FUN_005fc5d0(length));
    across = along.FUN_005fc8f0(true, 0.57357645f);
    corner = origin.Unk005fc190(projected).FUN_005fc200(FUN_005fc580(along, remainder));
    polygon.FUN_0060c260(corner);
    polygon.FUN_0060c260(corner.Unk005fc190(FUN_005fc580(along, 80.0f)));
    polygon.FUN_0060c260(corner.Unk005fc190(FUN_005fc580(along, 80.0f)).Unk005fc190(FUN_005fc580(across, 65.0f)));
    polygon.FUN_0060c260(corner.Unk005fc190(FUN_005fc580(across, 65.0f)));
    if (FUN_0044b870(&polygon, position.layer))
        return false;

    destination.x = endpoint.m_x;
    destination.y = endpoint.m_y;
    destination.layer = position.layer;
    destination.area = position.area;
    attackNow = projected.Unk005fc6d0(1.0f) < 6400.0f;
    return true;
}

// FUNCTION: GAME 0x0044c850
bool RHArtificialMalignity::FUN_0044c850(RHMalignityPosition &position)
{
    RHUnk005fc3b0 direction;
    RHMalignityPosition origin;
    origin = VirtualBase().FUN_004165e0(VirtualBase().m_actor, true);
    direction.FUN_005fc430(((RHElementActor *)VirtualBase().m_actor)->FUN_004135b0());
    float length = 500.0f;
    unsigned short heading = RHMalignityField<unsigned short>(RHMalignityField<void *>(VirtualBase().m_actor, 0x50), 0xd8);
    while (length > 10.0f)
    {
        short offset = 0;
        do
        {
            int step = offset;
            direction.Unk005fcd40((heading + step) % 15, 0.57357645f);
            direction.FUN_005fc4d0(length);
            position = FUN_0040ece0(origin, direction);
            void *actor = VirtualBase().m_actor;
            RHPositionInterface *bounds = (RHPositionInterface *)((char *)RHMalignityField<void *>(actor, 0x50) + 4);
            void *radius = bounds->Unk0055fa10(bounds->m_88);
            if (g_unk0x6c0a9c->Unk004f9170(
                    FUN_0040cbf0(origin), FUN_0040cbf0(position), origin.layer,
                    radius))
                goto found;
            if (offset > 0)
                offset = -step;
            else
                offset = 1 - step;
        } while (offset < 2);
        length -= 10.0f;
    }
    return false;
found:
    return true;
}

// FUNCTION: GAME 0x00445210
bool RHArtificialMalignity::FUN_00445210(RHMalignityPosition position, unsigned short maxDistance,
    unsigned short minDistance, RHMalignityPosition *out, float scale)
{
    RHUnk005fc3b0 direction;
    RHMalignityPosition origin;
    origin = VirtualBase().FUN_004165e0(VirtualBase().m_actor, true);
    direction.FUN_005fc430(FUN_0040ec20(origin, position));
    float distance = direction.Unk005fc6a0(scale);
    unsigned short heading = direction.FUN_005fcc50(scale);
    if (distance >= maxDistance)
    {
        *out = origin;
        return true;
    }
    float limit = __max(10.0f, minDistance - distance);
    float step = maxDistance - distance;
    if (step > limit)
    {
        do
        {
            short offset = 0;
            do
            {
                int value = offset;
                direction.Unk005fcd40((heading + value) % 15, scale);
                direction.FUN_005fc4d0(step);
                *out = FUN_0040ece0(origin, direction);
                void *actor = VirtualBase().m_actor;
                RHPositionInterface *bounds =
                    (RHPositionInterface *)((char *)RHMalignityField<void *>(actor, 0x50) + 4);
                void *radius = bounds->Unk0055fa10(bounds->m_88);
                if (g_unk0x6c0a9c->Unk004f9170(
                        FUN_0040cbf0(origin), FUN_0040cbf0(*out), origin.layer, radius))
                    goto found;
                if (offset > 0)
                    offset = -value;
                else
                    offset = 1 - value;
            } while (offset < 4);
            step -= 10.0f;
        } while (step > limit);
    }
    return false;
found:
    return true;
}

// FUNCTION: GAME 0x0044ca90
void RHArtificialMalignity::FUN_0044ca90()
{
    FUN_00430020();
    if (!m_targets.size())
    {
        VirtualBase().V10(4, 0xcf);
        ((RHArtificialIntelligence *)&VirtualBase())->Unk00412240(RHMalignityField<RHUnk00571160Position>(&VirtualBase(), 0xd0), 1, 1.0f);
    }
    else
        BattleDecisions();
}

// FUNCTION: GAME 0x0044cae0
void RHUnk0044cae0::Switch()
{
    RHArtificialMalignity *ai = (RHArtificialMalignity *)this;
    if (RHMalignityField<unsigned short>(&ai->VirtualBase(), 0xa) != 0xffff)
    {
        RHMalignityField<bool>(ai, 0x22f) = true;
        void *actor = ai->VirtualBase().m_actor;
        RHMalignityField<RHPath>((char *)actor + RHMalignityField<int *>(actor, 0x49c)[1], 0x4cc)
            .Unk00550f60(RHMalignityField<unsigned short>(&ai->VirtualBase(), 0xa));
        RHMalignityField<bool>(&ai->VirtualBase(), 0x70) = true;
    }
    if (RHMalignityField<int>(&ai->VirtualBase(), 0xc) == 1)
        ai->VirtualBase().V00(0);
}


// Parked: front-removal iterator temporaries and conditional callee saves differ.
// STUB: GAME 0x0044cf00
bool RHArtificialMalignity::FUN_0044cf00()
{
    while (M(RHMalignityList, 0x54).m_count > 0)
    {
        RHMalignityList &list = M(RHMalignityList, 0x54);
        list.FUN_005c8e40(0);
        if (static_cast<RHElementActorHuman *>(list.m_current->value)->FUN_004860b0())
            break;
        RHSectorActorIter position((RHSectorActorNode *)(*(RHMalignityNode *volatile *)&list.m_head)->next);
        RHMalignityNode *removed = (RHMalignityNode *)(position++).m_p;
        removed->previous->next = removed->next;
        removed->next->previous = removed->previous;
        operator delete(removed);
        --list.m_count;
        list.m_dirty = true;
    }
    if (M(RHMalignityList, 0x54).m_count == 0)
        return false;
    RHMalignityList &list = M(RHMalignityList, 0x54);
    list.FUN_005c8e40(0);
    RHMalignityField<void *>(&VirtualBase(), 0x88) = list.m_current->value;
    RHMalignityEraseList<true> &erase = RHMalignityField<RHMalignityEraseList<true> >(this, 0x54);
    erase.SeekErase(0);
    RHMalignityNode *removed = erase.m_current;
    removed->previous->next = removed->next;
    removed->next->previous = removed->previous;
    operator delete(removed);
    --list.m_count;
    list.m_dirty = true;
    FUN_0044a760(RHMalignityField<void *>(&VirtualBase(), 0x88));
    return true;
}

class RHMalignityStateCalls
{
public:
    virtual void V00(int mode) = 0;
    virtual void V04(int mode) = 0;
    virtual void V08() = 0;
    virtual void V0c() = 0;
    virtual void V10(int state, int substate) = 0;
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
};

// FUNCTION: GAME 0x0044d0b0
void RHArtificialMalignity::FUN_0044d0b0()
{
    if (((RHElementActor *)VirtualBase().m_actor)->FUN_0046d710())
    {
        VirtualBase().NonScriptLockAI(2);
        RHMalignityField<bool>(&VirtualBase(), 0x175) = true;
        VirtualBase().DispatchWorldEvent(4);
        return;
    }
    switch (RHMalignityField<int>(&VirtualBase(), 0xc))
    {
    case 0:
    case 1:
    case 2:
        ((RHMalignityStateCalls *)&VirtualBase())->V00(2);
        return;
    case 3:
        SeekArea(VirtualBase().FUN_004165e0(VirtualBase().m_actor, true), 0x12c, 0, 0x29a);
        return;
    case 4:
        if (RHMalignityField<void *>(VirtualBase().m_actor, 0x268))
        {
            VirtualBase().V10(4, 0xa0);
            ((RHArtificialIntelligence *)&VirtualBase())->Unk00416710(0x14);
        }
        else
            FUN_00430300(0);
        return;
    case 5:
        ((RHMalignityStateCalls *)&VirtualBase())->V00(2);
        return;
    case 6:
        VirtualBase().V00(2);
        break;
    }
}

// FUNCTION: GAME 0x0044d1d0
bool RHArtificialMalignity::FUN_0044d1d0()
{
    unsigned short count = g_unk0x6c0a9c->m_4100.size();
    float nearest = 4294967296.0f;
    RHMalignityPosition origin;
    origin = VirtualBase().FUN_004165e0(VirtualBase().m_actor, true);
    RHMalignityField<void *>(&VirtualBase(), 0x1d0) = 0;
    for (unsigned short index = 0; index < count; ++index)
    {
        void *point = g_unk0x6c0a9c->m_4100[index];
        RHMalignityPosition position;
        position.x = RHMalignityField<float>(point, 0x20);
        position.y = RHMalignityField<float>(point, 0x24);
        position.layer = RHMalignityField<unsigned short>(point, 0x16);
        position.area = RHMalignityField<void *>(point, 0x10);
        float distance = FUN_0040ec20(origin, position).FUN_005fc700(1.0f);
        if (distance < nearest)
        {
            nearest = distance;
            RHMalignityField<void *>(&VirtualBase(), 0x1d0) = point;
        }
    }
    if (!RHMalignityField<void *>(&VirtualBase(), 0x1d0))
        return false;
    VirtualBase().V10(6, 0xe8);
    void *point = RHMalignityField<void *>(&VirtualBase(), 0x1d0);
    RHUnk00571160Position position;
    position.x = RHMalignityField<float>(point, 0x20);
    position.y = RHMalignityField<float>(point, 0x24);
    position.layer = RHMalignityField<unsigned short>(point, 0x16);
    position.area = RHMalignityField<void *>(point, 0x10);
    RHUnk00571160Position destination = position;
    VirtualBase().Unk00412240(destination, 1, 1.0f);
    VirtualBase().Unk00416710(30);
    if (RHMalignityField<char>(&VirtualBase(), 0x16c))
    {
        RHMalignityField<char>(&VirtualBase(), 0x16c) = 0;
        return false;
    }
    return true;
}

namespace VMCoreCustomDependencies
{
    int FUN_0057b150();
}

// FUNCTION: GAME 0x0044d9c0
void RHArtificialMalignity::FUN_0044d9c0()
{
    if (RHMalignityField<char>(RHMalignityField<void *>(RHMalignityField<void *>(VirtualBase().m_actor, 0x25c), 4), 0x17))
    {
        RHUnk005b5e00 *profile = RHMalignityField<RHUnk005b5e00 *>(VirtualBase().m_actor, 0x50);
        if (RHMalignityField<unsigned short>(RHMalignityField<void *>(profile->Unk(), 4), 0x156) != 0xffff)
        {
            ((RHArtificialIntelligence *)&VirtualBase())->Unk00418c40(0x4a, 8);
            return;
        }
    }
    if (RHMalignityField<int>(&VirtualBase(), 0x258) == 0x79)
    {
        int roll = rand() % 3;
        if (!roll)
            ((RHArtificialIntelligence *)&VirtualBase())->Unk00418c40(0x4a, roll);
    }
}

// FUNCTION: GAME 0x0044da40
void RHArtificialMalignity::FUN_0044da40()
{
    if (!M(volatile unsigned char, 0x351))
    {
        switch (RHMalignityField<int>(&VirtualBase(), 0x14))
        {
        case 0xa6:
        case 0xa7:
            if (*g_unk0x006c08a4 - M(unsigned, 0x2a8) >= 100)
                break;
        case 0x98:
        case 0x99:
        {
            SBGeoVector2D radius(50.0f, 30.0f);
            SBGeoPoint2D center(RHMalignityField<SBGeoPoint2D>(RHMalignityField<void *>(VirtualBase().m_actor, 0x50), 0x24));
            SBGeoBoundingBox2D box(center.FUN_005fc200(radius), center.Unk005fc190(radius));
            unsigned count = m_targets.size();
            if ((unsigned short)count > 0)
            {
                unsigned index = 0;
                RHMalignityTargetList &list = m_targets;
                unsigned remaining = (unsigned short)count;
                do
                {
                    list.GoTo(index);
                    if (box.FUN_00608400(RHMalignityField<SBGeoPoint2D>(RHMalignityField<void *>(*list.m_current, 0x50), 0x24)))
                    {
                        list.GoTo(index);
                        RHElementActor *actor = *list.m_current;
                        switch (RHMalignityField<int>(RHMalignityField<void *>(actor, 0x50), 0x8c))
                        {
                        case 1:
                        case 10:
                        case 11:
                        case 14:
                        case 15:
                        {
                            VirtualBase().DispatchActorEvent(actor, 0x43);
                            break;
                        }
                        }
                    }
                    ++index;
                    --remaining;
                } while (remaining);
            }
            break;
        }
        }
    }
}

// FUNCTION: GAME 0x0044d6c0
unsigned short RHArtificialMalignity::FUN_0044d6c0()
{
    switch (VMCoreCustomDependencies::FUN_0057b150())
    {
    case 0:
        return 13 - ((RHMalignityActorCalls *)VirtualBase().m_actor)->V124() / 10;
    case 1:
        return 10 - ((RHMalignityActorCalls *)VirtualBase().m_actor)->V124() / 10;
    case 2:
        return 0;
    }
    return 1;
}

// STUB: GAME 0x0044dc80
bool RHArtificialMalignity::FUN_0044dc80(void *actor)
{
    void *guard = RHMalignityField<void *>((char *)actor + RHMalignityField<int *>(actor, 0x49c)[1], 0x52c);
    void *target = RHMalignityField<void *>((char *)actor + RHMalignityField<int *>(actor, 0x49c)[1], 0x74c);
    if (target && target != VirtualBase().m_actor)
    {
        if (((RHUnk005fc3b0 &)RHMalignityField<SBGeoPoint2D>(RHMalignityField<void *>(actor, 0x50), 0x24)
            .Unk005fc110(RHMalignityField<SBGeoPoint2D>(RHMalignityField<void *>(target, 0x50), 0x24))).FUN_005fc700(1.0f) < 700.0f)
            return false;
    }
    if (guard && guard != VirtualBase().m_actor)
        return false;
    return true;
}

DECOMP_SIZE_ASSERT(RHMalignityPosition, 0x10)
DECOMP_SIZE_ASSERT(RHUnk00441dd0Record, 0x40)
DECOMP_SIZE_ASSERT(RHMalignityStimulus, 0x2c)
DECOMP_STATIC_ASSERT(offsetof(RHMalignityStimulus, m_actor) == 0)
DECOMP_STATIC_ASSERT(offsetof(RHMalignityStimulus, m_type) == 0x1c)
DECOMP_STATIC_ASSERT(offsetof(RHMalignityStimulus, m_20) == 0x20)
DECOMP_STATIC_ASSERT(offsetof(RHMalignityStimulus, m_24) == 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHMalignityStimulus, m_28) == 0x28)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialIntelligence, m_actor) == 4)
DECOMP_SIZE_ASSERT(SBListAutoDelete<RHMalignityPosition *>, 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_150) == 0x150)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_targets) == 0x2e4)

template class SBListAutoDelete<RHUnk00441dd0Record *>;

// TEMPLATE: GAME 0x004e5270 FOLDED
// ??0?$SBListAutoDeleteStorage@PAURHMalignityPosition@@@@IAE@ABV?$allocator@PAURHMalignityPosition@@@std@@@Z

// TEMPLATE: GAME 0x0044e500
// ??1?$SBListAutoDelete@PAURHMalignityPosition@@@@QAE@XZ

// TEMPLATE: GAME 0x0044e690
// ??1?$SBListAutoDelete@PAURHUnk00441dd0Record@@@@QAE@XZ

// TEMPLATE: GAME 0x0046eb30 FOLDED
// ?erase@?$list@PAURHMalignityPosition@@V?$allocator@PAURHMalignityPosition@@@std@@@std@@QAE?AViterator@12@V312@@Z

// TEMPLATE: GAME 0x0046eb30 FOLDED
// ?erase@?$list@PAURHUnk00441dd0Record@@V?$allocator@PAURHUnk00441dd0Record@@@std@@@std@@QAE?AViterator@12@V312@@Z

// TEMPLATE: GAME 0x0057c9c0 FOLDED
// ??Eiterator@?$list@PAURHMalignityPosition@@V?$allocator@PAURHMalignityPosition@@@std@@@std@@QAE?AV012@H@Z

// TEMPLATE: GAME 0x0057c9c0 FOLDED
// ??Eiterator@?$list@PAURHUnk00441dd0Record@@V?$allocator@PAURHUnk00441dd0Record@@@std@@@std@@QAE?AV012@H@Z

// TEMPLATE: GAME 0x004e52a0 FOLDED
// ??1?$list@PAURHMalignityPosition@@V?$allocator@PAURHMalignityPosition@@@std@@@std@@QAE@XZ

// TEMPLATE: GAME 0x004e52a0 FOLDED
// ??1?$list@PAURHUnk00441dd0Record@@V?$allocator@PAURHUnk00441dd0Record@@@std@@@std@@QAE@XZ

// STUB: GAME 0x0048a130
bool RHElementActorNPC::FUN_0048a130(void *object)
{
    RHElement *actor = static_cast<RHElement *>(object);
    RHUnk00613e90 difference;
    RHUnk00613e90 origin;
    RHUnk00613e90 target;
    {
        if (!RHElement::m_12)
            goto rejected;
        void *area = m_50->m_dc;
        if (area && RHMalignityBit(RHMalignityField<unsigned>(area, 0x30), 13))
            goto rejected;
        if (!actor->m_12)
            goto rejected;
        area = actor->m_50->m_dc;
        if (area && RHMalignityBit(RHMalignityField<unsigned>(area, 0x30), 13))
            goto rejected;
        FUN_00478c20(origin, 1);
        actor->FUN_004621d0(target);
        difference = target.FUN_005df550(origin);
        float scaled = difference.y;
        scaled *= 1.7434468269348145f;
        difference.y = scaled;
        float z = difference.z;
        int range = m_654.m_78;
        if (z * z + scaled * scaled + difference.x * difference.x <= range * range)
            return static_cast<RHFastFindGrid *>(RHElement::m_64)->FUN_004eff80(origin, target, 2);
    }
rejected:
    return false;
}

// Parked: x87 retains both y and z in the target; source retains only scaled y.
// STUB: GAME 0x0048a260
bool RHMalignityActorCalls::FUN_0048a260(const RHUnk00613e90 &point)
{
    RHUnk00613e90 difference;
    RHUnk00613e90 origin;
    RHUnk00613e90 unused;
    void *area = RHMalignityField<void *>(RHMalignityField<void *>(this, 0x50), 0xe0);
    if (RHMalignityBit(RHMalignityField<unsigned>(area, 0x30), 13))
        return false;
    ((RHElementActor *)this)->FUN_00478c20(origin, 0);
    difference = point.FUN_005df550(origin);
    float scaled = difference.y;
    scaled *= 1.7434468269348145f;
    difference.y = scaled;
    float z = difference.z;
    int range = RHMalignityField<unsigned short>(this, 0x6cc);
    if (z * z + scaled * scaled + difference.x * difference.x > range * range)
        return false;
    return ((RHMalignityGeometryCalls *)RHMalignityField<void *>(this, 0x64))->FUN_004eff80(origin, point, 2);
}

// Parked: case-zero flag masks and shared rejection branches schedule differently.
// STUB: GAME 0x0048c700
void RHElementActorNPC::FUN_0048c700(void *actor, unsigned mode)
{
    RHElement *element = static_cast<RHElement *>(actor);
    RHDetectable message;
    switch (mode)
    {
    case 0:
        if (DetectionCamp() == 0)
        {
            unsigned char type = m_kind5;
            if (type == 20)
            {
                if (element->m_kind5 != type ||
                    static_cast<RHElementActorHuman *>(element)->DetectionCamp() != 1)
                    return;
                goto accepted;
            }
        }
        else
        {
            unsigned char type = m_kind5;
            if (type == 20)
            {
                if ((element->m_kind5 != type ||
                     static_cast<RHElementActorHuman *>(element)->DetectionCamp() != 0) &&
                    element->m_elementType != 12)
                    return;
                goto accepted;
            }
        }
        if (element->m_elementType != 12)
            return;
accepted:
        message.m_04 = 0;
        message.m_00 = actor;
        break;
    case 3:
        message.m_04 = 3;
        message.m_00 = actor;
        break;
    case 4:
        message.m_04 = 4;
        message.m_00 = actor;
        break;
    case 1:
        if (RHMalignityField<bool>(actor, 0x23f) && FUN_0048c8e0(actor, true) == 1)
            return;
        message.m_04 = 1;
        message.m_00 = actor;
        break;
    case 2:
        message.m_04 = 2;
        message.m_00 = actor;
        break;
    case 5:
        message.m_04 = 5;
        message.m_00 = actor;
        break;
    }
    RHNPCDetectableList &list = m_detectables[mode];
    list.push_back(message);
    list.m_dirty = true;
}

struct RHMalignityMessageEraseList : public RHMalignityList
{
    RHMalignityCursor Begin() { return RHMalignityCursor(m_head->next); }
    RHMalignityCursor End() { return RHMalignityCursor(m_head); }
    RHMalignityCursor &SetCursor(RHMalignityCursor position)
    {
        *(RHMalignityCursor *)&m_current = position;
        return *(RHMalignityCursor *)&m_current;
    }
    void SeekMessage(int wanted)
    {
        int count = m_count;
        if (m_dirty)
        {
            if (wanted <= (count + 1) / 2)
            {
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)SetCursor(Begin()), wanted, category);
            }
            else
            {
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)SetCursor(End()), wanted - count, category);
            }
            m_dirty = false;
            m_index = wanted;
        }
        else
        {
            int previous = m_index;
            if (wanted != previous)
            {
                if (wanted < previous)
                {
                    if (wanted < (previous + 1) / 2)
                    {
                        std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)SetCursor(Begin()), wanted, category);
                    }
                    else
                    {
                        std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)m_current, wanted - previous, category);
                    }
                }
                else
                {
                    if (wanted < (previous + count) / 2)
                    {
                        std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)m_current, wanted - previous, category);
                    }
                    else
                    {
                        RHMalignityCursor &cursor = SetCursor(End());
                        int distance = wanted - count;
                        while (distance > 0) { cursor.node = cursor.node->next; --distance; }
                        while (distance < 0) { cursor.node = cursor.node->previous; ++distance; }
                    }
                }
                m_index = wanted;
            }
        }
    }
};

// FUNCTION: GAME 0x0048ca20
unsigned char RHMalignityActorCalls::FUN_0048ca20(void *actor, unsigned mode)
{
    RHMalignityMessageEraseList &list = RHMalignityField<RHMalignityMessageEraseList>(this, 0x504 + mode * 0x34);
    unsigned count = list.m_count;
    for (unsigned index = 0; (unsigned short)index < (unsigned short)count; ++index)
    {
        list.FUN_005c8e40((unsigned short)index);
        RHMalignityMessageNode *node = (RHMalignityMessageNode *)list.m_current;
        if (node->value.actor == actor)
        {
            list.SeekMessage((unsigned short)index);
            RHMalignityNode *removed = list.m_current;
            removed->previous->next = removed->next;
            removed->next->previous = removed->previous;
            operator delete(removed);
            --list.m_count;
            list.m_dirty = true;
            return true;
        }
    }
    return false;
}

inline unsigned short RHMalignityEngineActorCount()
{
    RHMalignityActorCalls **first = RHMalignityField<RHMalignityActorCalls **>(g_pEngine, 0x495c);
    if (!first)
        return 0;
    return (unsigned short)(RHMalignityField<RHMalignityActorCalls **>(g_pEngine, 0x4960) - first);
}

// FUNCTION: GAME 0x0048cbc0
void RHElementActorNPC::ClearCompletedSequence()
{
    unsigned short count = RHMalignityEngineActorCount();
    for (unsigned short i = 0; i < count; ++i)
        RHMalignityField<RHMalignityActorCalls **>(g_pEngine, 0x495c)[i]->FUN_0048cb90(this);
}

// FUNCTION: GAME 0x0048cb90
void RHMalignityActorCalls::FUN_0048cb90(void *actor)
{
    int *vbase = RHMalignityField<int *>(this, 0x49c);
    void *current = RHMalignityField<void *>(this, vbase[1] + 0x4a0);
    if (actor != current)
        FUN_0048ca20(actor, 1);
}

// FUNCTION: GAME 0x0048cc20
void FUN_0048cc20(void *value, void *)
{
    unsigned type = RHMalignityField<unsigned>(value, 0x10);
    switch (type)
    {
    case 1:
    case 7:
        RHMalignityField<unsigned short>(value, 0x14) = 70;
        return;
    case 2:
        RHMalignityField<unsigned short>(value, 0x14) = 50;
        return;
    case 5:
    case 6:
    case 8:
    case 9:
        RHMalignityField<unsigned short>(value, 0x14) = 200;
        return;
    case 14:
        RHMalignityField<unsigned short>(value, 0x14) = 0;
        return;
    case 10:
    case 11:
        RHMalignityField<unsigned short>(value, 0x14) = 400;
        return;
    case 4:
    case 12:
        RHMalignityField<unsigned short>(value, 0x14) = 500;
        return;
    case 0:
        RHMalignityField<unsigned short>(value, 0x14) = 300;
        return;
    default:
        return;
    }
}

struct RHUnk00611a40Raw
{
    undefined4 m_00;
    undefined4 m_04;
};

// FUNCTION: GAME 0x0048d050
void RHElementActorNPC::FUN_0048d050()
{
    SBGeoPoint2D point;
    RHUnk005fc3b0 &direction = RHMalignityField<RHUnk005fc3b0>(this, 0x4d4);
    unsigned short heading = m_50->m_d4;
    direction.Unk005fcd40(heading, 1.0f);
    point = m_50->m_20;

    m_4dc.x = point.m_x;
    m_4dc.y = point.m_y;
    m_4dc.layer = m_50->m_da;
    void *area = m_50->m_dc;
    m_4dc.area = area;
}

// FUNCTION: GAME 0x0048e420
void RHElementActorNPC::FUN_0048e420(void *actor)
{
    int count = RHMalignityField<RHMalignityList>(this, 0x504).m_count;
    for (unsigned short index = 0; index < (unsigned short)count; ++index)
    {
        if (actor && actor != RHMalignityField<RHMalignityEraseList<false> >(this, 0x504).At(index)->value)
            continue;
        RHMalignityField<bool>(RHMalignityField<RHMalignityEraseList<false> >(this, 0x504).At(index), 0x12) = false;
        RHMalignityField<bool>(RHMalignityField<RHMalignityEraseList<false> >(this, 0x504).SeekAt(index), 0x10) = false;
    }
}

// FUNCTION: GAME 0x0048e630
void RHElementActorNPC::IncreaseAmmoAmount(RHaction operation, unsigned short value)
{
    switch (operation)
    {
    case 1:
        m_arrowCount += value;
        break;
    }
}

// FUNCTION: GAME 0x0048e650
void RHElementActorNPC::SetAmmoAmount(RHaction operation, unsigned short value)
{
    switch (operation)
    {
    case 1:
        RHMalignityField<unsigned short>(this, 0x4ca) = value;
        break;
    }
}

SBGeoVector2D operator*(float factor, const SBGeoVector2D &point);


// Parked: geometry argument scheduling and point-to-vector copy identity differ.
// STUB: GAME 0x0048e670
bool RHMalignityActorCalls::FUN_0048e670(void *actor)
{
    if (RHMalignityField<unsigned char>(this, 0x652))
        return false;
    if (RHMalignityField<int>((char *)this + ((int *)RHMalignityField<void *>(this, 0x49c))[1], 0x4a8) != 1)
        return false;
    if ((RHMalignityField<unsigned>(this, 4) & 31) == 0x14 || RHMalignityField<unsigned>(this, 0x4f0) < 200)
        return false;
    void *profile = RHMalignityField<void *>(this, 0x50);
    if (RHMalignityField<float>(profile, 0x10) == RHMalignityField<float>(profile, 0x2c) &&
        RHMalignityField<float>(profile, 0x14) == RHMalignityField<float>(profile, 0x30) &&
        RHMalignityField<float>(profile, 0x18) == RHMalignityField<float>(profile, 0x34))
        return false;
    if ((RHMalignityField<unsigned>(actor, 4) & 0xf) == 0xc &&
        RHMalignityField<unsigned char>((char *)this + ((int *)RHMalignityField<void *>(this, 0x49c))[1], 0x7e4) == 1)
        return false;
    if (RHMalignityField<void *>(RHMalignityField<void *>(actor, 0x50), 0xe0) != RHMalignityField<void *>(profile, 0xe0))
        return false;
    SBGeoVector2D displacement((const SBGeoVector2D &)RHMalignityField<SBGeoPoint2D>(RHMalignityField<void *>(this, 0x50), 0x24)
        .Unk005fc110(RHMalignityField<SBGeoPoint2D>(RHMalignityField<void *>(actor, 0x50), 0x24))
        .Unk005fc190(20.0f * reinterpret_cast<RHElementActor *>(this)->FUN_004135b0()));
    if (displacement.FUN_005fc700(1.0f) > 70.0f)
        return false;
    short heading = RHMalignityField<short>(RHMalignityField<void *>(actor, 0x50), 0xd8);
    int difference = (((RHUnk005fc3b0 *)&displacement)->FUN_005fcc50(0.57357645f) - heading) & 0xf;
    if (difference < 0)
        return false;
    if (difference <= 1 || difference == 0xf)
        return true;
    return false;
}

#include "RHElementCoin.h"
#include "RHProjectileVector.h"

// STUB: GAME 0x0048e870
void RHMalignityActorCalls::FUN_0048e870(void *actor)
{
    RHElementActorNPC *self = reinterpret_cast<RHElementActorNPC *>(this);
    RHElementActorHuman *target = reinterpret_cast<RHElementActorHuman *>(actor);
    RHUnk00571160Position position;
    SBGeoPoint2D ownPoint;
    SBGeoPoint2D targetPoint;
    RHUnk00613e90 launchPoint;
    RHUnk00613e90 targetPoint3D;
    RHUnk00613e90 scaledOffset;
    RHUnk00613e90 velocityPoint;
    SBGeoVector2D offset;

    self->m_50->GetPosition(position);
    offset = FUN_005fc580(self->FUN_004135b0(), 20.0f);
    ownPoint = self->m_50->m_20;
    targetPoint = target->m_50->m_20;
    target->FUN_00479320(launchPoint);
    launchPoint.x += offset.m_x;
    launchPoint.y += offset.m_y;
    targetPoint3D = target->m_50->m_c;
    SBGeoBoundingBox2D *box =
        ((RHPositionInterface *)((char *)self->m_50 + 4))->Unk0055fa10(self->m_50->m_88);
    if (!g_unk0x6c0a9c->Unk004f9170(ownPoint, targetPoint, self->m_50->m_da, box))
        return;
    RHUnk00613e90 delta = targetPoint3D.FUN_005df550(launchPoint);
    scaledOffset.x = delta.x * 0.027027f;
    scaledOffset.y = delta.y * 0.027027f;
    scaledOffset.z = delta.z * 0.027027f;
    velocityPoint = launchPoint.FUN_005df5a0(scaledOffset);
    RHElementCoin *coin = new RHElementCoin(0);
    coin->Create(true);
    coin->SetQuantity(1);
    RHProjectileVector velocity = coin->ComputeInitialThrowVelocity(
        RHProjectileVector(scaledOffset.FUN_005df550(launchPoint)), 1.0f, 0.1f, 0, 0);
    coin->ComputeTrajectory(launchPoint, velocity);
    coin->FUN_004b9f40();
    memcpy(&coin->impactPosition, &position, sizeof(position));
    g_pEngine->AddElement(coin, false, true);
    coin->m_fc = 1;
    if ((unsigned)self->m_4f0 >= 10)
        self->m_4f0 -= 10;
    self->m_652[0] = 1;
}

// FUNCTION: GAME 0x0048ebe0
void RHMalignityActorCalls::FUN_0048ebe0()
{
    unsigned short value = RHMalignityField<unsigned short>(g_pEngine, 0x4cc0);
    RHMalignityField<unsigned short>(this, 0x6c0) = value;
    RHMalignityField<unsigned short>(this, 0x6c2) = value;
}

#include "RHUnk004e49f0Entry.h"

// Parked: zero-register allocation, segment-return operands, and EH scheduling differ.
// STUB: GAME 0x004da8d0
void RHMalignityEngineCalls::FUN_004da8d0(const SBGeoBoundingBox2D &box)
{
    SBGeoPoint2D first;
    SBGeoPoint2D second;
    SBGeoPoint2D third;
    SBGeoPoint2D fourth;
    first = RHMalignityField<SBGeoPoint2D>((void *)&box, 0);
    float y = RHMalignityField<float>((void *)&box, 0x0c);
    second.m_y = y;
    second.m_x = RHMalignityField<float>((void *)&box, 0);
    third = RHMalignityField<SBGeoPoint2D>((void *)&box, 8);
    float fourthY = RHMalignityField<float>((void *)&box, 4);
    fourth.m_y = fourthY;
    fourth.m_x = RHMalignityField<float>((void *)&box, 8);
    RHUnk004e49f0Entry *rectangle = new RHUnk004e49f0Entry;
    rectangle->m_4c = 0;
    rectangle->Append(SBGeoSegment2D(first, second));
    rectangle->Append(SBGeoSegment2D(second, third));
    rectangle->Append(SBGeoSegment2D(third, fourth));
    rectangle->Append(SBGeoSegment2D(fourth, first));
    unsigned short mask = 0xf000;
    rectangle->m_2c.Append(mask);
    rectangle->m_2c.Append(mask);
    rectangle->m_2c.Append(mask);
    rectangle->m_2c.Append(mask);
    RHMalignityList &list = RHMalignityField<RHMalignityList>(this, 0x4c9c);
    RHMalignityNode *head = list.m_head;
    RHMalignityNode *previous = head->previous;
    RHMalignityNode *node = (RHMalignityNode *)operator new(12);
    node->next = head ? head : node;
    node->previous = previous ? previous : node;
    head->previous = node;
    node->previous->next = node;
    new (&node->value) RHUnk004e49f0Entry *(rectangle);
    ++list.m_count;
    list.m_dirty = true;
}

// LIBRARY: GAME 0x004e60a0
// ?insert@?$vector@GV?$allocator@G@std@@@std@@QAEXPAGIABG@Z

#include <list>

// SIZE 0x10
struct RHMalignityOwnedPointList
{
    std::list<RHMalignityOwnedPoint *> m_list; // 0x00
    std::list<RHMalignityOwnedPoint *>::iterator m_current; // 0x0c
    void FUN_004e6540();
};

DECOMP_SIZE_ASSERT(RHMalignityOwnedPointList, 0x10)

// SIZE 0x10
struct RHMalignityOwnedRecordList
{
    std::list<RHMalignityOwnedRecord *> m_list; // 0x00
    std::list<RHMalignityOwnedRecord *>::iterator m_current; // 0x0c
    void FUN_004e6620();
};

DECOMP_SIZE_ASSERT(RHMalignityOwnedRecordList, 0x10)

// FUNCTION: GAME 0x004e6540
void RHMalignityOwnedPointList::FUN_004e6540()
{
    std::list<RHMalignityOwnedPoint *>::iterator end;
    for (m_current = m_list.begin(); end = m_list.end(), m_current != end; ++m_current)
    {
        if (*m_current)
            delete *m_current;
    }
    m_list.clear();
}

// FUNCTION: GAME 0x004e65b0
void RHMalignityOwnedList::FUN_004e65b0()
{
    std::list<RHMalignityPosition *>::iterator last;
    for (m_current = m_list.begin(); last = m_list.end(), m_current != last; ++m_current)
    {
        if (*m_current)
            delete *m_current;
    }
    m_list.clear();
}

// FUNCTION: GAME 0x004e6620
void RHMalignityOwnedRecordList::FUN_004e6620()
{
    std::list<RHMalignityOwnedRecord *>::iterator end;
    for (m_current = m_list.begin(); end = m_list.end(), m_current != end; ++m_current)
    {
        if (*m_current)
            delete *m_current;
    }
    m_list.clear();
}

template<>
// FUNCTION: GAME 0x004fe2e0
RHScriptIter RHCampaignIndexList<false>::FUN_004fe2e0(RHScriptIter position, const unsigned short &value)
{
    RHScriptNode *head = position.node;
    RHScriptNode *previous = head->prev;
    RHScriptNode *node = (RHScriptNode *)operator new(12);
    node->next = head ? head : node;
    node->prev = previous ? previous : node;
    head->prev = node;
    node->prev->next = node;
    new (&node->data) unsigned short(value);
    ++m_count;
    return RHScriptIter(node);
}

// FUNCTION: GAME 0x00608f10
int SBGeoBoundingBox2D::FUN_00608f10(const void *value) const
{
    return !FUN_006082a0(value);
}

void RHArtificialMalignity::Emit(SBFile &file)
{
    FUN_004334b0(0);
    FUN_00449af0(*(RHMalignityPosition *)this, 0);
    FUN_00434710(0);
    FUN_0043afc0(*(RHMalignityPosition *)this, 0);
    CheckAmbushPoint(0, false);
    FUN_0042ff90();
    FUN_0044d6c0();
    FUN_0044dc80(0);
    FUN_0044d1d0();
    FUN_0044da40();
    FUN_0044b4e0(*(RHUnk00571160Position *)this);
    FUN_0044c850(*(RHMalignityPosition *)this);
    FUN_00438f80(*(RHMalignityStimulus *)this);
    FUN_00445b40();
    FUN_004461a0(0, 0);
    FUN_00446400();
    FUN_00446700();
    FUN_0044cf00();
    FUN_00439cb0(*(RHMalignityPosition *)this, 0);
    FUN_00439e70(0, *(RHMalignityPosition *)this);
    FUN_00439f60(*(RHMalignityStimulus *)this);
    FUN_0043a080(*(RHMalignityPosition *)this);
    FUN_0043a170(*(RHMalignityPosition *)this);
    FUN_0043c1a0(m_selectedPosition);
    FUN_0043d780(0);
    FUN_00441020(0, 0);
    FUN_0043f340(0);
    FUN_0043f540(0);
    FUN_0043fa80(0, 0);
    FUN_0043fc60(0, 0);
    FUN_00441dd0();
    FUN_00441f20();
    FUN_00442190(VirtualBase().m_npcActor);
    SerializeExactlyThisAI(file);
    ((RHMalignityActorCalls *)Base().m_actor)->FUN_0048ebe0();
    ((RHUnk00608f10 *)this)->FUN_00608f10(0);
    ((RHMalignityOwnedPointList *)this)->FUN_004e6540();
    ((RHMalignityOwnedList *)this)->FUN_004e65b0();
    ((RHMalignityOwnedRecordList *)this)->FUN_004e6620();
    ((RHCampaignIndexList<false> *)this)->FUN_004fe2e0(RHScriptIter(0), *(unsigned short *)this);
    ((RHMalignityEngineCalls *)this)->FUN_004da8d0(*(SBGeoBoundingBox2D *)this);
}

// STUB: GAME 0x0044cb40
bool RHArtificialMalignity::FUN_0044cb40()
{
    RHMalignityList candidates;
    candidates.m_head = (RHMalignityNode *)((RHUnk0046eb30 *)&candidates)->Unk0059f720(0, 0);
    candidates.m_count = 0;
    candidates.m_dirty = true;
    void **actors = RHMalignityField<void **>(g_pEngine, 0x495c);
    unsigned short count =
        actors == 0 ? 0 : (unsigned short)(RHMalignityField<void **>(g_pEngine, 0x4960) - actors);
    RHMalignityField<void *>(&VirtualBase(), 0x90) = 0;
    unsigned short best = 0xff98;
    for (unsigned short index = 0; index < count; ++index)
    {
        RHElementActor *actor = (RHElementActor *)RHMalignityField<void **>(g_pEngine, 0x495c)[index];
        if ((RHMalignityField<int>(actor, 4) & 0x1f) != 4)
            continue;
        if (!((RHElementActorCivilian *)actor)->FUN_00470cc0())
            continue;
        if (((RHMalignityTargetCalls *)actor)->V048())
            continue;
        if (RHMalignityField<char>(actor, 0x1ce))
            continue;
        if (RHMalignityField<int>((char *)actor + RHMalignityField<int *>(actor, 0x49c)[1], 0x4a8) != 1)
            continue;
        if (!VirtualBase().m_npcActor->IsDetecting(static_cast<RHElementActorHuman *>(actor)))
            continue;
        ((RHAIUnk0044e8b0 *)&candidates)->FUN_00424410(RHMalignityIterator(candidates.m_head), actor);
        candidates.m_dirty = true;
        unsigned short distance = (unsigned short)VirtualBase().FUN_0041a0b0(actor);
        if (distance < best)
        {
            RHMalignityField<void *>(&VirtualBase(), 0x90) = actor;
            best = distance;
        }
    }
    if ((short)candidates.m_count == 0)
    {
        ((RHAIUnk0044e8b0 *)&candidates)
            ->FUN_0044e8b0(RHMalignityIterator(candidates.m_head->next), RHMalignityIterator(candidates.m_head));
        ((RHAIUnk0044e8b0 *)&candidates)
            ->FUN_0044e8b0(
                RHMalignityIterator((RHMalignityNode *)((RHUnk0046eb30 *)&candidates)->FUN_0046eb80().node),
                RHMalignityIterator(candidates.m_head));
        operator delete(candidates.m_head);
        return false;
    }
    unsigned short remaining = (unsigned short)candidates.m_count;
    for (unsigned short position = 0; position < remaining; ++position)
    {
        candidates.FUN_005c8e40(position);
        RHElementActor *actor = (RHElementActor *)candidates.m_current->value;
        if (actor == RHMalignityField<void *>(&VirtualBase(), 0x90))
        {
            RHMalignityStimulus stimulus;
            stimulus.m_actor = (RHElementActor *)VirtualBase().m_actor;
            stimulus.m_type = 3;
            stimulus.m_20 = 0x31;
            stimulus.m_24 = 0;
            stimulus.m_28 = 0;
            RHArtificialIntelligence *intelligence = (RHArtificialIntelligence *)((char *)actor + 0x49c +
                ((int *)RHMalignityField<void *>(actor, 0x49c))[1]);
            intelligence->V24(&stimulus);
        }
        else
        {
            RHMalignityStimulus stimulus;
            stimulus.m_actor = (RHElementActor *)VirtualBase().m_actor;
            stimulus.m_type = 3;
            stimulus.m_20 = 0x32;
            stimulus.m_24 = 0;
            stimulus.m_28 = 0;
            RHArtificialIntelligence *intelligence = (RHArtificialIntelligence *)((char *)actor + 0x49c +
                ((int *)RHMalignityField<void *>(actor, 0x49c))[1]);
            intelligence->V24(&stimulus);
        }
    }
    RHMalignityField<unsigned char>(&VirtualBase(), 0xfc) =
        (unsigned char)(RHMalignityField<unsigned short>(M(void *, 0x334), 0x52) >> 1);
    VirtualBase().SetReactionState(7);
    VirtualBase().Unk00418c40(0x26, 0x100);
    VirtualBase().V10(2, 0x26);
    VirtualBase().FUN_00412cf0(
        VirtualBase().FUN_004165e0(RHMalignityField<void *>(&VirtualBase(), 0x90), true), 5, 0x401);
    ((RHArtificialIntelligence *)&VirtualBase())->Unk00416710(10);
    ((RHAIUnk0044e8b0 *)&candidates)
        ->FUN_0044e8b0(RHMalignityIterator(candidates.m_head->next), RHMalignityIterator(candidates.m_head));
    ((RHAIUnk0044e8b0 *)&candidates)
        ->FUN_0044e8b0(
            RHMalignityIterator((RHMalignityNode *)((RHUnk0046eb30 *)&candidates)->FUN_0046eb80().node),
            RHMalignityIterator(candidates.m_head));
    operator delete(candidates.m_head);
    return true;
}

// STUB: GAME 0x004406d0
void RHArtificialMalignity::FUN_004406d0(RHMalignityRecordList *list)
{
    RHArtificialIntelligence &base = VirtualBase();
    RHElementActorHuman *actor = (RHElementActorHuman *)base.m_actor;
    void *leader = RHMalignityField<int>(actor, 0x268)
        ? (void *)(*(RHMalignityNode **)RHMalignityField<void *>(actor, 0x264))->value
        : 0;
    if (leader && RHMalignityField<unsigned>(leader, 0x268) > 1)
        leader = 0;
    unsigned short index = 0;
    unsigned short count = (unsigned short)list->size();
    while (index < count)
    {
        if (list->m_dirty)
        {
            if (index > (list->size() + 1) / 2)
            {
                list->m_current = list->end();
                std::advance(list->m_current, index - list->size());
            }
            else
            {
                list->m_current = list->begin();
                std::advance(list->m_current, index);
            }
            list->m_dirty = false;
            list->m_index = index;
        }
        else if (index != list->m_index)
        {
            int previous = list->m_index;
            if (index < previous)
            {
                if (index < (previous + 1) / 2)
                {
                    list->m_current = list->begin();
                    std::advance(list->m_current, index);
                }
                else
                    std::advance(list->m_current, index - previous);
            }
            else if (index < (previous + (int)list->size()) / 2)
                std::advance(list->m_current, index - previous);
            else
            {
                list->m_current = list->end();
                std::advance(list->m_current, index - list->size());
            }
            list->m_index = index;
        }
        bool remove = false;
        RHUnk00441dd0Record *record = *list->m_current;
        record->m_2b = record->m_14 != (void *)base.m_80;
        if (!leader || record->m_14 == leader)
        {
            float distance = FUN_0040ec20(record->m_4, base.FUN_004165e0(actor, true))
                                 .Unk005fc6d0(1.0f);
            if (distance > 40000.0f ||
                (record->m_2b && !FUN_0044afa0(record->m_14)))
            {
                remove = true;
            }
            else
            {
                unsigned short targetCount = (unsigned short)m_targets.size();
                for (unsigned short targetIndex = 0; targetIndex < targetCount; ++targetIndex)
                {
                    m_targets.GoTo(targetIndex);
                    RHElementActor *target = *m_targets.m_current;
                    float targetDistance = FUN_0040ec20(
                        base.FUN_004165e0(target, true), record->m_4).FUN_005fc700(1.0f);
                    unsigned short targetDistanceInt = (unsigned short)targetDistance;
                    if (targetDistanceInt < 0x14)
                    {
                        remove = true;
                        break;
                    }
                    if (target != record->m_14)
                    {
                        m_targets.GoTo(targetIndex);
                        target = *m_targets.m_current;
                        RHHumanWeaponCalls *weapon =
                            (RHHumanWeaponCalls *)RHMalignityField<void *>(target, 0x25c);
                        unsigned short range = weapon->FUN_005c1b50(2);
                        if (targetDistanceInt < range)
                            record->m_2c -= 0x14;
                    }
                }
                if (!remove && record->m_3c == 0)
                {
                    unsigned short allyCount = (unsigned short)base.m_100.size();
                    for (unsigned short allyIndex = 0; allyIndex < allyCount; ++allyIndex)
                    {
                        void *ally = (void *)base.m_100.SeekCursor(allyIndex);
                        if (ally == base.m_actor)
                            continue;
                        float allyDistance = FUN_0040ec20(
                            base.FUN_004165e0(ally, true), record->m_4).FUN_005fc700(1.0f);
                        if (allyDistance < 10.0f)
                        {
                            remove = true;
                            break;
                        }
                    }
                }
            }
        }
        else
            remove = true;
        if (remove)
        {
            if (index == 0)
                record->m_2c -= 1000;
            else
            {
                list->erase(list->m_current);
                --count;
                list->m_dirty = true;
                continue;
            }
        }
        ++index;
    }
}

// FUNCTION: GAME 0x0043d890
void RHArtificialMalignity::V04(int mode)
{
    ((RHElementActorNPC *)VirtualBase().m_actor)->FUN_00487aa0(0);
    RHSequence *sequence = new RHSequence();
    RHUnk00584d60 *element;
    switch (mode)
    {
    case 0:
        element = new RHUnk00584d60(1, 0x87, VirtualBase().m_actor);
        element->AppendToSequence(sequence);
        break;
    case 1:
        element = new RHUnk00584d60(1, 0x88, VirtualBase().m_actor);
        element->AppendToSequence(sequence);
        break;
    case 2:
        element = new RHUnk00584d60(1, 0x87, VirtualBase().m_actor);
        element->AppendToSequence(sequence);
        element = new RHUnk00584d60(2, 0x88, VirtualBase().m_actor);
        element->AppendToSequence(sequence);
        break;
    case 3:
        element = new RHUnk00584d60(1, 0x88, VirtualBase().m_actor);
        element->AppendToSequence(sequence);
        element = new RHUnk00584d60(2, 0x87, VirtualBase().m_actor);
        element->AppendToSequence(sequence);
        break;
    case 4:
        element = new RHUnk00584d60(1, 0x86, VirtualBase().m_actor);
        element->AppendToSequence(sequence);
        break;
    default:
        break;
    }
    ((RHSequenceManager *)g_unk0x6c1040)->Launch((const char *)0x6c0560, 0, sequence);
}

// STUB: GAME 0x0043ec80
void RHArtificialMalignity::FUN_0043ec80(RHMalignityRecordList *list, RHElementActorHuman *actor)
{
    RHArtificialIntelligence &base = VirtualBase();
    RHUnk005fc3b0 direction;
    RHMalignityPosition actorPosition = base.FUN_004165e0(actor, true);
    base.FUN_004165e0(base.m_actor, true);
    unsigned short probe = ((RHHumanWeaponCalls *)base.m_actor)->FUN_005c1b50(0);
    short heading;
    if (!actor->FUN_0047d320(actor))
        heading = 0x29a;
    else
    {
        if ((void *)actor != (void *)base.m_80)
        {
            RHUnk00441dd0Record *record = new RHUnk00441dd0Record;
            record->m_0 = base.m_actor;
            record->m_4 = base.FUN_004165e0(actor, true);
            record->m_14 = actor;
            record->m_18 = base.FUN_004165e0(actor, true);
            record->m_28 = RHMalignityField<unsigned short>(RHMalignityField<void *>(actor, 0x50), 0x36);
            record->m_2a = 0;
            list->InsertLast(record);
            return;
        }
        heading = RHMalignityHeading(base.m_actor);
        if (RHMalignityField<unsigned>(this, 0x34c) != 0)
            return;
    }

    void *leader = ((RHElementActorHuman *)base.m_actor)->FUN_00484870(actor);
    if (leader && RHMalignityField<unsigned>(this, 0x34c) != 0)
    {
        RHUnk0042fde0 *segment = (RHUnk0042fde0 *)((char *)RHMalignityField<void *>(leader, 0x20) + 4);
        SBGeoVector2D path = segment->FUN_0042fde0();
        float ratio = segment->FUN_0060ba80(
            RHMalignityField<SBGeoPoint2D>(RHMalignityField<void *>(base.m_80, 0x50), 0x24));
        float length = ((RHUnk005fc3b0 &)path).Unk005fc6a0(1.0f);
        SBGeoVector2D normal = segment->FUN_0042fde0().GetNormalized(1.0f);
        SBGeoVector2D offset = operator*(length * ratio, normal);
        SBGeoPoint2D center =
            ((SBGeoPoint2D *)((char *)leader + 0xc))->FUN_005fc200((const SBGeoPoint2D &)offset);
        RHUnk00441dd0Record *record = new RHUnk00441dd0Record;
        record->m_0 = base.m_actor;
        record->m_4.x = center.m_x;
        record->m_4.y = center.m_y;
        record->m_4.area = RHMalignityField<void *>(leader, 0x1c);
        record->m_4.layer = RHMalignityField<unsigned short>(leader, 0x2c);
        record->m_14 = actor;
        record->m_18 = base.FUN_004165e0(actor, true);
        record->m_28 = RHMalignityHeading(actor);
        record->m_2a = 1;
        record->m_3c = (int)leader;
        list->InsertLast(record);
        return;
    }

    for (int step = 0; step < 16; ++step)
    {
        if ((short)step == heading)
            continue;
        direction.Unk005fcd40((unsigned char)step, 1.0f);
        direction.FUN_005fc4d0((float)(unsigned short)probe);
        direction.m_y *= 0.573576450347900390625f;
        SBGeoVector2D offset = direction;
        RHMalignityPosition candidate = FUN_0040ed40(actorPosition, offset);
        void *actorBase = RHMalignityField<void *>(base.m_actor, 0x50);
        void *bounds = ((RHPositionInterface *)((char *)actorBase + 4))
                           ->Unk0055fa10(RHMalignityField<int>(actorBase, 0x88));
        SBGeoPoint2D target = base.FUN_0040cbf0(candidate);
        SBGeoPoint2D origin = base.FUN_0040cbf0(actorPosition);
        if (!g_unk0x6c0a9c->Unk004f9170(origin, target, actorPosition.layer, bounds))
            continue;
        RHUnk00441dd0Record *record = new RHUnk00441dd0Record;
        record->m_0 = base.m_actor;
        record->m_4 = candidate;
        record->m_14 = actor;
        record->m_18 = base.FUN_004165e0(actor, true);
        record->m_28 = RHMalignityHeading(actor);
        record->m_2a = 1;
        list->InsertLast(record);
    }
}

// FUNCTION: GAME 0x0043fe40
void RHArtificialMalignity::FUN_0043fe40(
    RHMalignityRecordList *list, RHElementActorHuman *left, RHElementActorHuman *right)
{
    RHUnk005fc3b0 facing;
    RHMalignityPosition leftPosition;
    RHMalignityPosition rightPosition;
    RHMalignityPosition ownPosition;
    leftPosition = VirtualBase().FUN_004165e0(left, true);
    rightPosition = VirtualBase().FUN_004165e0(right, true);
    ownPosition = VirtualBase().FUN_004165e0(VirtualBase().m_actor, true);
    if (leftPosition.area == ownPosition.area && rightPosition.area == ownPosition.area) {
        facing.FUN_005fc430(FUN_0040ec20(rightPosition, leftPosition));
        RHMalignityPosition position;
        position = FUN_0040ece0(leftPosition, SBGeoPoint2D(0.5f * facing));
        ProposeLinePositionsThere(*list, position, facing.FUN_005fc8f0(false, 1.0f), left, right);
    }
}

// STUB: GAME 0x00440470
void RHArtificialMalignity::FUN_00440470(RHMalignityRecordList *list)
{
    if (m_136[2])
        return;
    RHArtificialIntelligence &base = VirtualBase();
    if (base.m_24)
        return;

    bool proposeForTargets = true;
    if (m_soldierProfile->m_58 == 0 && base.m_100.size() > 2 && m_soldierProfile->m_3a[0] == 1)
    {
        void *left;
        void *right;
        FUN_0043f740(left, right);
        if (left || right)
        {
            if (left && right)
                FUN_0043fe40(list, static_cast<RHElementActorHuman *>(left), static_cast<RHElementActorHuman *>(right));
            else if (left)
                FUN_0043fc60(list, static_cast<RHElementActorHuman *>(left));
            else
                FUN_0043fa80(list, static_cast<RHElementActorHuman *>(right));
            proposeForTargets = false;
        }
    }

    unsigned short count = (unsigned short)m_targets.size();
    for (int index = 0; index < count; ++index)
    {
        m_targets.SeekForTraversal(index);
        if (proposeForTargets)
            FUN_0043ec80(list, *m_targets.m_current);
    }
    FUN_004406d0(list);
}

// STUB: GAME 0x004411a0
int RHArtificialMalignity::FUN_004411a0(
    RHUnk00441dd0Record *record, RHMalignityRecordList *first, RHMalignityRecordList *second)
{
    RHArtificialIntelligence &base = VirtualBase();
    unsigned short secondCount = (unsigned short)second->size();
    unsigned short firstCount = (unsigned short)first->size();
    RHUnk005fc3b0 direction = (RHUnk005fc3b0 &)FUN_0040ec20(record->m_18, record->m_4);
    direction.FUN_005fcc50(0.57357645f);
    for (RHMalignityRecordList::iterator it = second->begin(); it != second->end(); ++it)
    {
        RHUnk00441dd0Record *other = *it;
        if (other->m_14 == record->m_0 && record->m_14 == other->m_0)
        {
            RHUnk005fc3b0 reverse = (RHUnk005fc3b0 &)FUN_0040ec20(record->m_4, record->m_18);
            record->m_28 = reverse.FUN_005fcc50(0.57357645f);
        }
    }
    float score = 0.0f;
    if (record->m_2a)
    {
        RHMalignityPosition own = base.FUN_004165e0(base.m_actor, true);
        RHUnk005fc3b0 offset = (RHUnk005fc3b0 &)FUN_0040ec20(own, record->m_4);
        score = offset.FUN_005fc700(1.0f);
    }
    FUN_00441020(record, second);
    for (RHMalignityRecordList::iterator firstIt = first->begin(); firstIt != first->end(); ++firstIt)
    {
        RHUnk00441dd0Record *other = *firstIt;
        if (other->m_0 == base.m_actor)
            continue;
        for (RHMalignityRecordList::iterator partnerIt = second->begin(); partnerIt != second->end(); ++partnerIt)
        {
            RHUnk00441dd0Record *partner = *partnerIt;
            if (other->m_14 == record->m_0 && other->m_0 == partner->m_0)
            {
                RHUnk005fc3b0 reverse = (RHUnk005fc3b0 &)FUN_0040ec20(other->m_4, record->m_18);
                other->m_28 = reverse.FUN_005fcc50(0.57357645f);
            }
        }
        FUN_00441020(other, second);
    }
    for (unsigned short iAdvance = 0; iAdvance < secondCount; ++iAdvance)
        m_targets.GoTo(iAdvance);
    return (int)score;
}

// STUB: GAME 0x00441650
RHUnk00441dd0Record *RHArtificialMalignity::FUN_00441650(RHUnk00441dd0Record *out)
{
    RHMalignityRecordList first;
    RHMalignityRecordList second;
    RHMalignityRecordList third;
    VirtualBase().m_80 = (RHElement *)(RHMalignityField<int>(VirtualBase().m_actor, 0x268)
        ? (void *)(*(RHMalignityNode **)RHMalignityField<void *>(VirtualBase().m_actor, 0x264))->value
        : 0);
    RHUnk00441dd0Record *record = new RHUnk00441dd0Record;
    record->m_0 = VirtualBase().m_actor;
    record->m_4 = VirtualBase().FUN_004165e0(VirtualBase().m_actor, true);
    record->m_14 = VirtualBase().m_80;
    record->m_18 = VirtualBase().FUN_004165e0(record->m_14, true);
    record->m_28 = RHMalignityHeading(record->m_14);
    record->m_2c = 0;
    third.InsertLast(record);
    FUN_00440470(&third);
    unsigned short targetCount = (unsigned short)m_targets.size();
    for (unsigned short iTarget = 0; iTarget < targetCount; ++iTarget)
    {
        m_targets.GoTo(iTarget);
        RHElementActor *target = *m_targets.m_current;
        RHMalignityField<unsigned short>(target, 0x200) = 0;
        record = new RHUnk00441dd0Record;
        record->m_0 = target;
        record->m_4 = VirtualBase().FUN_004165e0(target, true);
        record->m_14 = RHMalignityField<int>(target, 0x268)
            ? (void *)(*(RHMalignityNode **)RHMalignityField<void *>(target, 0x264))->value
            : 0;
        if (record->m_14)
        {
            record->m_18 = VirtualBase().FUN_004165e0(record->m_14, true);
            record->m_28 = RHMalignityHeading(record->m_14);
        }
        second.InsertLast(record);
    }
    unsigned short allyCount = (unsigned short)VirtualBase().m_100.size();
    for (unsigned short iAlly = 0; iAlly < allyCount; ++iAlly)
    {
        VirtualBase().m_100.GoTo(iAlly);
        RHElementActor *target = (RHElementActor *)*VirtualBase().m_100.Current();
        if (target == (RHElementActor *)VirtualBase().m_actor)
            continue;
        if ((RHMalignityField<unsigned>(target, 4) & 0x1f) == 0x14)
            record = static_cast<RHElementActorSoldier *>(target)->Malignity().FUN_00441dd0();
        else
        {
            record = new RHUnk00441dd0Record;
            record->m_0 = target;
            record->m_4 = VirtualBase().FUN_004165e0(target, true);
            record->m_14 = RHMalignityField<int>(target, 0x268)
                ? (void *)(*(RHMalignityNode **)RHMalignityField<void *>(target, 0x264))->value
                : 0;
            if (record->m_14)
            {
                record->m_18 = VirtualBase().FUN_004165e0(record->m_14, true);
                record->m_28 = RHMalignityHeading(record->m_14);
            }
        }
        if (record->m_14)
            ++RHMalignityField<unsigned short>(record->m_14, 0x200);
        first.InsertLast(record);
    }
    RHUnk00441dd0Record *best = 0;
    int bestScore = 0x80000001;
    for (RHMalignityRecordList::iterator it = third.begin(); it != third.end(); ++it)
    {
        RHUnk00441dd0Record *candidate = *it;
        int score = FUN_004411a0(candidate, &first, &second);
        if (bestScore < score)
        {
            best = candidate;
            bestScore = score;
        }
    }
    if (best->m_3c == 0)
        best->m_3c = (int)((RHElementActorHuman *)VirtualBase().m_actor)
                         ->FUN_00484870((RHElementActorHuman *)best->m_14);
    ((RHMalignityActorCalls *)VirtualBase().m_actor)->V148(best->left);
    ((RHMalignityActorCalls *)VirtualBase().m_actor)->V14c(best->right);
    *out = *best;
    return out;
}

#include "RHFastFindSeekArray.h"

short FUN_00416800(int distribution, short minimum, short maximum);

// STUB: GAME 0x0043a220
void RHArtificialMalignity::SeekArea(RHMalignityPosition position, unsigned short radius,
                                    unsigned short flags, unsigned short heading)
{
    VirtualBase().FUN_0041a3e0();
    VirtualBase().m_npcActor->FUN_00487aa0(0);
    if (!VirtualBase().m_npcActor->DetectionCamp() || M(unsigned short, 0x338) == 100)
    {
        VirtualBase().V00(0);
        return;
    }
    if (!(flags & 0x40))
        VirtualBase().FUN_0041a300(0);
    m_reactionAction = 5;
    if (FUN_0044cf00())
        return;

    if (FUN_00438600() >= 30 && !M(bool, 0x351))
    {
        RHNPCDetectableList &known = VirtualBase().m_npcActor->m_detectables[5];
        known.erase(known.begin(), known.end());
        known.m_dirty = true;
        M(void *, 0x0c) = 0;
        unsigned short count = g_pEngine->m_actors.size();
        for (int i = 0; i < count; ++i)
        {
            RHElementActor *actor = g_pEngine->m_actors[i];
            if ((actor->RHElement::m_04 & 7) == 4 && static_cast<RHElementActorHuman *>(actor)->IsTrueOrFalseBeggar())
                VirtualBase().m_npcActor->FUN_0048c700(actor, 5);
        }
    }
    m_reactionFlags = flags;
    m_seekOrigin = position;
    reinterpret_cast<RHMalignityPointerStorage &>(m_d0).erase(reinterpret_cast<RHMalignityPointerStorage &>(m_d0).begin(),
        reinterpret_cast<RHMalignityPointerStorage &>(m_d0).end());
    m_d0.dirty = true;
    m_reactionFlags |= flags & 0x18;

    if (radius && !M(bool, 0x351))
    {
        RHUnk005fc3b0 direction;
        RHMalignityWaypointCursor nearest;
        RHMalignityWaypointCursor selected;
        RHSeekPoint *ahead = 0;
        RHSeekPoint *beside = 0;
        float bestAhead = 65432.0f;
        float bestBeside = 65432.0f;
        unsigned short inRange = 1;
        unsigned short count = marraySeekPoints.size();
        float radiusSquared = (int)((unsigned)radius * radius);
        for (int i = 0; i < count; ++i)
        {
            RHSeekPoint *point = marraySeekPoints[i];
            direction.FUN_005fc430(FUN_0040ec20(point->Position(), m_seekOrigin));
            point->m_searchDistance = direction.Unk005fc6d0(1.0f);
            if (point->Position().layer != m_seekOrigin.layer)
                point->m_searchDistance += 100 * abs(point->Position().layer - m_seekOrigin.layer);
            if (point->m_searchDistance < radiusSquared)
                ++inRange;
            if (heading != 0x29a)
            {
                switch ((direction.FUN_005fcc50(0.57357645f) - heading + 16) % 15)
                {
                case 0: case 1:
                    if (point->m_searchDistance < bestAhead && point->Position().layer == m_seekOrigin.layer)
                    {
                        ahead = point;
                        bestAhead = point->m_searchDistance;
                    }
                    break;
                case 2: case 14:
                    if (point->m_searchDistance < bestBeside && point->Position().layer == m_seekOrigin.layer)
                    {
                        beside = point;
                        bestBeside = point->m_searchDistance;
                    }
                    break;
                }
            }
        }
        if (!ahead)
            ahead = beside;
        for (int n = 0; n < count; ++n)
        {
            RHSeekPoint *point = marraySeekPoints[n];
            float distance = point->m_searchDistance;
            if (distance < 1000000.0f)
            {
                int insertAt = nearest.size();
                while (insertAt > 0)
                {
                    if (!(distance < nearest.At(insertAt - 1)->m_searchDistance))
                        break;
                    --insertAt;
                }
                if (insertAt == nearest.size())
                    nearest.push_back(point);
                else
                {
                    nearest.GoTo(insertAt);
                    nearest.insert(nearest.m_current, point);
                }
                nearest.m_dirty = true;
            }
        }
        if (!nearest.empty())
        {
            if (nearest.At(0)->CalculateInterest() < 90)
                m_reactionFlags &= ~8;
        }
        float scale = 1.0f;
        unsigned short npcCount = g_pEngine->m_npcs.size();
        for (int nNpc = 0; nNpc < npcCount; ++nNpc)
        {
            RHElementActorNPC *npc = g_pEngine->m_npcs[nNpc];
            if (npc != VirtualBase().m_npcActor && (npc->RHElement::m_04 & 0x1f) == 0x14 &&
                RHMalignityField<int>(npc->RHArtificialIntelligence::m_npcActor, 0x658) > 0)
            {
                if (FUN_0040ec20(VirtualBase().FUN_004165e0(VirtualBase().m_actor, true),
                                 VirtualBase().FUN_004165e0(npc, true)).Unk005fc6d0(1.0f) < 250000.0f)
                {
                    scale *= 1.2f;
                    int state = npc->CurrentAIState();
                    if (state >= 0x49 && state <= 0x51 && (static_cast<RHElementActorSoldier *>(npc)->m_reactionFlags & 8))
                        m_reactionFlags &= ~8;
                }
            }
        }
        unsigned short wanted = (int)(inRange * scale);
        if (m_reactionFlags & 8)
        {
            Consider(20, 1);
            wanted = FUN_00416800(0, (short)(wanted * 0.1f), wanted);
        }
        float weight = 0.0f;
        while (weight < wanted && !nearest.empty())
        {
            RHSeekPoint *point = nearest.At(0);
            nearest.pop_front();
            nearest.m_dirty = true;
            int interest = point->CalculateInterest();
            if (rand() % 100 < interest)
            {
                int at = rand() % (int)(unsigned short)(selected.size() + 1);
                if (at == selected.size())
                    selected.insert(selected.end(), point);
                else
                {
                    selected.GoTo(at);
                    selected.insert(selected.m_current, point);
                }
                selected.m_dirty = true;
                weight += point->m_38 * 0.01;
            }
        }
        while (!selected.empty())
        {
            AddToSeekPointList(selected.At(0));
            selected.pop_front();
            selected.m_dirty = true;
        }
        if (ahead)
        {
            reinterpret_cast<RHMalignityPointerStorage &>(m_d0).push_front(ahead);
            m_d0.dirty = true;
        }
    }

    if (flags & 2)
    {
        delete m_f4;
        if (flags & 0x100)
            FUN_0043afc0(m_seekOrigin, heading);
        if (heading == 0x29a)
            m_f4 = new RHSeekPoint(&m_seekOrigin);
        else
        {
            RHSeekPointDirectionView oriented;
            oriented.position = m_seekOrigin;
            oriented.value = heading;
            m_f4 = new RHSeekPoint(&oriented);
        }
        m_f4->m_3a = 0x457;
        reinterpret_cast<RHMalignityPointerStorage &>(m_d0).push_front(m_f4);
        m_d0.dirty = true;
    }
    if ((flags & 1) || reinterpret_cast<RHMalignityPointerStorage &>(m_d0).empty())
    {
        delete m_f8;
        m_f8 = new RHSeekPoint(&m_seekOrigin);
        m_f8->m_3a = 0x8ae;
        reinterpret_cast<RHMalignityPointerStorage &>(m_d0).push_back(m_f8);
        m_d0.dirty = true;
    }
    m_currentSeekPoint = 0;
    void *sector = RHMalignityField<void *>(VirtualBase().m_npcActor->m_50, 0xe0);
    if (sector && RHMalignitySectorFlag(sector, 13))
    {
        reinterpret_cast<std::list<unsigned short> &>(m_seekIndices).clear();
        m_seekIndices.dirty = true;
        VirtualBase().V10(3, 0x4b);
        VirtualBase().Unk00416710(3);
    }
    else
        FUN_0043d530();
}

// GLOBAL: GAME 0x006ab660
extern const char g_unk0x006ab660[] = "P:\\Robin Hood\\RHartificialmalignity.cpp";

#define MALIGNITY_ACCESS(address, size, line) \
    if (file.Access(address, size) < 0) \
    { \
        SBString *error = file.GetError(); \
        SBAssert(0, "P:\\Robin Hood\\RHartificialmalignity.cpp", line, "Serialize failed reason is %s", \
                 error->m_chars ? error->m_chars : ""); \
        return false; \
    }

#define MALIGNITY_FIELD(offset, size, line) MALIGNITY_ACCESS((char *)this + offset, size, line)

#define MALIGNITY_CHECK(expression, line) \
    if (!(expression)) \
    { \
        SBAssert(1, g_unk0x006ab660, line, "Serialization failed"); \
        return false; \
    }

// STUB: GAME 0x00436570
bool RHArtificialMalignity::SerializeExactlyThisAI(SBFile &file)
{
    // STRING: GAME 0x006ab688
    RHSerializeName(file, "RHArtificialMalignity");
    if (file.m_version >= 0x26)
        reinterpret_cast<RHStimulus &>(m_stimulus).Serialize(file);
    if (file.m_version >= 0x1a)
    {
        MALIGNITY_FIELD(0x2ac, 4, 0x2751)
    }
    if (file.m_version >= 0x16)
    {
        MALIGNITY_CHECK(SerializeListOfPointersToObjects(reinterpret_cast<SBList<RHElementObject *> &>(m_254), file), 0x2756)
    }
    if (file.m_version >= 0x14)
    {
        MALIGNITY_FIELD(0x2a8, 4, 0x275b)
    }
    if (file.m_version >= 0x12)
    {
        MALIGNITY_ACCESS(&m_2a4, 2, 0x2760)
    }
    if (file.m_version >= 11)
    {
        MALIGNITY_CHECK(SerializeListOfPointersToObjects(reinterpret_cast<SBList<RHElementObject *> &>(m_1b8), file), 0x2765)
    }
    MALIGNITY_FIELD(0x0a, 2, 0x2768)
    MALIGNITY_CHECK(SerializePosition(M(RHArtificialIntelligencePosition, 0x18), file), 0x276a)
    MALIGNITY_CHECK(FUN_00416b30(M(void *, 4), file), 0x276b)
    MALIGNITY_FIELD(8, 1, 0x276c)
    MALIGNITY_CHECK(FUN_00416b30(M(void *, 0x0c), file), 0x276e)
    MALIGNITY_FIELD(9, 1, 0x2770)

    unsigned count;
    unsigned i;
    if (file.m_bLoading)
    {
        MALIGNITY_ACCESS(&count, 4, 0x2775)
        reinterpret_cast<RHMalignityOwnedList *>(&m_150)->FUN_004e65b0();
        m_150.m_dirty = true;
        for (i = 0; i < count; ++i)
        {
            RHMalignityPosition *position = new RHMalignityPosition;
            if (!SerializePosition(reinterpret_cast<RHArtificialIntelligencePosition &>(*position), file))
            {
                delete position;
                SBAssert(1, g_unk0x006ab660, 0x277c, "Serialization failed");
                return false;
            }
            m_150.push_back(position);
            m_150.m_dirty = true;
        }
    }
    else
    {
        count = m_150.size();
        MALIGNITY_ACCESS(&count, 4, 0x2784)
        for (i = 0; i < count; ++i)
        {
            reinterpret_cast<RHProfileListCursor *>(&m_150)->GoTo(i);
            MALIGNITY_CHECK(SerializePosition(reinterpret_cast<RHArtificialIntelligencePosition &>(**m_150.m_current), file), 0x2789)
        }
    }

    MALIGNITY_ACCESS(&m_reactionAction, 2, 0x278d)
    MALIGNITY_FIELD(0x12, 2, 0x278e)
    MALIGNITY_FIELD(0x14, 2, 0x278f)
    MALIGNITY_FIELD(0x28, 1, 0x2792)
    MALIGNITY_FIELD(0x2a, 2, 0x2793)
    MALIGNITY_CHECK(SerializeListOfPointersToActorsNPC(M(RHArtificialIntelligenceList, 0x2c), file), 0x2794)
    MALIGNITY_CHECK(SerializeListOfPointersToHumans(M(RHArtificialIntelligenceList, 0x54), file), 0x2795)
    MALIGNITY_CHECK(SerializeListOfPointersToHumans(M(RHArtificialIntelligenceList, 0x78), file), 0x2796)
    MALIGNITY_FIELD(0x50, 1, 0x2798)
    MALIGNITY_FIELD(0x2e0, 1, 0x279a)
    MALIGNITY_FIELD(0x2e1, 1, 0x279b)
    MALIGNITY_CHECK(SerializeListOfPointersToHumans(reinterpret_cast<RHArtificialIntelligenceList &>(m_targets), file), 0x279f)
    MALIGNITY_FIELD(0x136, 2, 0x27a0)
    MALIGNITY_FIELD(0x138, 1, 0x27a2)
    MALIGNITY_ACCESS(&m_308, 1, 0x27a5)

    unsigned waypoint;
    unsigned short index;
    bool present;
    RHMalignityWaypointCursor &waypoints = reinterpret_cast<RHMalignityWaypointCursor &>(m_d0);
    if (file.m_bLoading)
    {
        g_unk0x006c0718.RemoveAll();
        MALIGNITY_ACCESS(&count, 4, 0x27ae)
        for (i = 0; i < count; ++i)
        {
            RHambushPointStatus status;
            MALIGNITY_ACCESS(&status, 4, 0x27b1)
            m_30c.InsertLast(status);
        }
        bool hasFirst = false;
        bool hasLast = false;
        MALIGNITY_ACCESS(&count, 4, 0x27be)
        waypoints.RemoveAll();
        for (i = 0; i < count; ++i)
        {
            MALIGNITY_ACCESS(&waypoint, 4, 0x27c4)
            if (waypoint == 0x457)
                hasFirst = true;
            else if (waypoint == 0x8ae)
                hasLast = true;
            else if (waypoint < g_unk0x006c06f0.size())
            {
                waypoints.InsertLast(g_unk0x006c06f0[waypoint]);
            }
        }
        unsigned current;
        MALIGNITY_ACCESS(&current, 4, 0x27d9)
        MALIGNITY_ACCESS(&count, 4, 0x27df)
        M(RHMalignityIndexStorage, 0x110).erase(M(RHMalignityIndexStorage, 0x110).begin(), M(RHMalignityIndexStorage, 0x110).end());
        m_seekIndices.dirty = true;
        for (i = 0; i < count; ++i)
        {
            MALIGNITY_ACCESS(&index, 2, 0x27e5)
            M(RHMalignityIndexStorage, 0x110).insert(M(RHMalignityIndexStorage, 0x110).end(), index);
            m_seekIndices.dirty = true;
        }
        delete m_f4;
        m_f4 = 0;
        MALIGNITY_ACCESS(&present, 1, 0x27ee)
        if (present)
        {
            m_f4 = new RHSeekPoint;
            MALIGNITY_CHECK(m_f4->SerializeAllData(file), 0x27f2)
            m_f4->m_3a = 0x457;
        }
        delete m_f8;
        m_f8 = 0;
        MALIGNITY_ACCESS(&present, 1, 0x2800)
        if (present)
        {
            m_f8 = new RHSeekPoint;
            MALIGNITY_CHECK(m_f8->SerializeAllData(file), 0x2805)
            m_f8->m_3a = 0x8ae;
        }
        if (hasFirst)
        {
            waypoints.push_front(m_f4);
            waypoints.m_dirty = true;
        }
        if (hasLast)
        {
            waypoints.InsertLast(m_f8);
        }
        switch (current)
        {
        case 0x1a0a: m_currentSeekPoint = 0; break;
        case 0x457: m_currentSeekPoint = m_f4; break;
        case 0x8ae: m_currentSeekPoint = m_f8; break;
        default: m_currentSeekPoint = g_unk0x006c06f0[current]; break;
        }
    }
    else
    {
        count = g_unk0x006c0718.size();
        MALIGNITY_ACCESS(&count, 4, 0x2830)
        for (i = 0; i < count; ++i)
        {
            MALIGNITY_ACCESS(&m_30c[i], 4, 0x2834)
        }
        for (i = 0; i < waypoints.size(); ++i)
        {
            if (!waypoints.At(i))
            {
                waypoints.erase(waypoints.m_current);
                waypoints.m_dirty = true;
                --i;
            }
        }
        count = waypoints.size();
        MALIGNITY_ACCESS(&count, 4, 0x2844)
        for (i = 0; i < count; ++i)
        {
            waypoint = waypoints.At(i)->m_3a;
            MALIGNITY_ACCESS(&waypoint, 4, 0x284f)
        }
        waypoint = m_currentSeekPoint ? m_currentSeekPoint->m_3a : 0x1a0a;
        MALIGNITY_ACCESS(&waypoint, 4, 0x285a)
        count = M(RHMalignityIndexStorage, 0x110).size();
        MALIGNITY_ACCESS(&count, 4, 0x285f)
        for (i = 0; i < count; ++i)
        {
            reinterpret_cast<RHProfileListCursor *>(&m_seekIndices)->GoTo(i);
            index = *reinterpret_cast<std::list<unsigned short>::iterator &>(m_seekIndices.cursor);
            MALIGNITY_ACCESS(&index, 2, 0x2865)
        }
        present = m_f4 != 0;
        if (present)
        {
            MALIGNITY_ACCESS(&present, 1, 0x2871)
            MALIGNITY_CHECK(m_f4->SerializeAllData(file), 0x2872)
        }
        else
        {
            MALIGNITY_ACCESS(&present, 1, 0x286c)
        }
        present = m_f8 != 0;
        if (present)
        {
            MALIGNITY_ACCESS(&present, 1, 0x287d)
            MALIGNITY_CHECK(m_f8->SerializeAllData(file), 0x287e)
        }
        else
        {
            MALIGNITY_ACCESS(&present, 1, 0x2878)
        }
    }
    MALIGNITY_CHECK(SerializePosition(reinterpret_cast<RHArtificialIntelligencePosition &>(m_seekOrigin), file), 0x2882)
    if (file.m_bLoading)
    {
        MALIGNITY_ACCESS(&count, 4, 0x2888)
        M(RHMalignityIndexStorage, 0x110).clear();
        m_seekIndices.dirty = true;
        for (i = 0; i < count; ++i)
        {
            MALIGNITY_ACCESS(&index, 2, 0x288e)
            M(RHMalignityIndexStorage, 0x110).push_back(index);
            m_seekIndices.dirty = true;
        }
    }
    else
    {
        count = M(RHMalignityIndexStorage, 0x110).size();
        MALIGNITY_ACCESS(&count, 4, 0x2896)
        for (i = 0; i < count; ++i)
        {
            reinterpret_cast<RHProfileListCursor *>(&m_seekIndices)->GoTo(i);
            index = *reinterpret_cast<std::list<unsigned short>::iterator &>(m_seekIndices.cursor);
            MALIGNITY_ACCESS(&index, 2, 0x289c)
        }
    }
    if (file.m_bLoading)
    {
        MALIGNITY_ACCESS(&count, 4, 0x28a6)
        M(RHMalignityPositionStorage, 0x9c).clear();
        m_9c.dirty = true;
        for (i = 0; i < count; ++i)
        {
            RHMalignityPosition position;
            MALIGNITY_CHECK(SerializePosition(reinterpret_cast<RHArtificialIntelligencePosition &>(position), file), 0x28ac)
            M(RHMalignityPositionStorage, 0x9c).push_back(position);
            m_9c.dirty = true;
        }
    }
    else
    {
        count = reinterpret_cast<RHMalignityPositionStorage &>(m_9c).size();
        MALIGNITY_ACCESS(&count, 4, 0x28b4)
        for (i = 0; i < count; ++i)
        {
            reinterpret_cast<RHProfileListCursor *>(&m_9c)->GoTo(i);
            MALIGNITY_CHECK(SerializePosition(reinterpret_cast<RHArtificialIntelligencePosition &>(
                *reinterpret_cast<RHMalignityPositionStorage::iterator &>(m_9c.cursor)), file), 0x28b9)
        }
    }

    MALIGNITY_ACCESS(&m_reactionFlags, 2, 0x28be)
    MALIGNITY_FIELD(0x32c, 4, 0x28bf)
    MALIGNITY_FIELD(0x330, 1, 0x28c0)
    MALIGNITY_FIELD(0x52, 2, 0x28c1)
    MALIGNITY_FIELD(0xcc, 1, 0x28c3)
    MALIGNITY_FIELD(0xcd, 1, 0x28c4)
    MALIGNITY_ACCESS(&this->RHArtificialIntelligence::m_254, 4, 0x28c6)
    MALIGNITY_ACCESS(&m_reactionFlags, 2, 0x28c7)
    MALIGNITY_FIELD(0x338, 2, 0x28c9)
    MALIGNITY_CHECK(FUN_00416b30(reinterpret_cast<void *&>(m_33c), file), 0x28cb)
    MALIGNITY_CHECK(FUN_00416b30(reinterpret_cast<void *&>(m_340), file), 0x28cc)
    MALIGNITY_FIELD(0x344, 1, 0x28ce)
    MALIGNITY_FIELD(0x345, 1, 0x28cf)
    MALIGNITY_FIELD(0x346, 1, 0x28d0)
    MALIGNITY_CHECK(FUN_00416b30(M(void *, 0x348), file), 0x28d1)
    MALIGNITY_FIELD(0x350, 1, 0x28d2)
    MALIGNITY_FIELD(0x351, 1, 0x28d3)
    MALIGNITY_CHECK(SerializePosition(reinterpret_cast<RHArtificialIntelligencePosition &>(m_selectedPosition), file), 0x28d6)
    MALIGNITY_FIELD(0x14c, 2, 0x28d7)
    MALIGNITY_FIELD(0x14e, 1, 0x28d8)
    MALIGNITY_CHECK(SerializePosition(reinterpret_cast<RHArtificialIntelligencePosition &>(m_174Position), file), 0x28d9)
    MALIGNITY_FIELD(0x184, 4, 0x28db)
    MALIGNITY_FIELD(0x188, 4, 0x28dc)
    MALIGNITY_FIELD(0x18c, 1, 0x28de)
    MALIGNITY_FIELD(0x18e, 2, 0x28df)
    MALIGNITY_FIELD(0x190, 2, 0x28e0)
    MALIGNITY_CHECK(SerializeListOfPointersToObjects(reinterpret_cast<SBList<RHElementObject *> &>(m_194), file), 0x28e1)
    MALIGNITY_CHECK(SerializeListOfPointersToActorsNPC(M(RHArtificialIntelligenceList, 0x1dc), file), 0x28e2)
    MALIGNITY_CHECK(SerializeListOfPointersToActorsNPC(M(RHArtificialIntelligenceList, 0x200), file), 0x28e3)
    MALIGNITY_CHECK(FUN_00416b30(M(void *, 0x224), file), 0x28e5)
    MALIGNITY_CHECK(FUN_00416b30(M(void *, 0x228), file), 0x28e6)
    MALIGNITY_CHECK(SerializeListOfPointersToHumans(M(RHArtificialIntelligenceList, 0x230), file), 0x28e8)
    MALIGNITY_CHECK(g_unk0x6c0a9c->SerializeLinePointer(file, M(void *, 0x34c)), 0x28ea)
    MALIGNITY_FIELD(0x22c, 2, 0x28ec)
    MALIGNITY_FIELD(0x22e, 1, 0x28ed)
    MALIGNITY_FIELD(0x22f, 1, 0x28ee)

    RHUnk00522540 *&point = M(RHUnk00522540 *, 0x278);
    RHSectorArchery *&sector = M(RHSectorArchery *, 0x27c);
    unsigned short sectorIndex;
    unsigned short pointIndex;
    if (file.m_bLoading)
    {
        MALIGNITY_ACCESS(&sectorIndex, 2, 0x28f7)
        if (sectorIndex == 0x29a)
            point = 0;
        else
        {
            MALIGNITY_ACCESS(&pointIndex, 2, 0x28ff)
            point = g_unk0x006c06d0[sectorIndex]->m_58[pointIndex];
        }
    }
    else if (point)
    {
        bool found = false;
        unsigned short sectors = g_unk0x006c06d0.size();
        for (sectorIndex = 0; sectorIndex < sectors && !found; ++sectorIndex)
        {
            RHSectorArray<RHUnk00522540 *> &points = g_unk0x006c06d0[sectorIndex]->m_58;
            unsigned short pointsInSector = points.size();
            for (pointIndex = 0; pointIndex < pointsInSector && !found; ++pointIndex)
            {
                if (points[pointIndex] == point)
                {
                    MALIGNITY_ACCESS(&sectorIndex, 2, 0x2920)
                    MALIGNITY_ACCESS(&pointIndex, 2, 0x2921)
                    found = true;
                }
            }
        }
        if (!found)
            return false;
    }
    else
    {
        sectorIndex = 0x29a;
        MALIGNITY_ACCESS(&sectorIndex, 2, 0x2911)
    }
    if (file.m_bLoading)
    {
        MALIGNITY_ACCESS(&sectorIndex, 2, 0x2934)
        sector = sectorIndex == 0x29a ? 0 : g_unk0x006c06d0[sectorIndex];
    }
    else if (sector)
    {
        unsigned short sectors = g_unk0x006c06d0.size();
        for (sectorIndex = 0; sectorIndex < sectors && g_unk0x006c06d0[sectorIndex] != sector; ++sectorIndex)
        {
        }
        if (sectorIndex == sectors)
            return false;
        MALIGNITY_ACCESS(&sectorIndex, 2, 0x2955)
    }
    else
    {
        sectorIndex = 0x29a;
        MALIGNITY_ACCESS(&sectorIndex, 2, 0x294a)
    }
    MALIGNITY_FIELD(0x280, 2, 0x2962)
    MALIGNITY_FIELD(0x282, 2, 0x2963)
    MALIGNITY_FIELD(0x284, 1, 0x2964)
    MALIGNITY_FIELD(0x285, 1, 0x2965)
    MALIGNITY_FIELD(0x286, 2, 0x2966)
    if (file.m_version >= 5)
    {
        MALIGNITY_ACCESS(&m_288, 4, 0x296d)
        MALIGNITY_ACCESS(&m_28c, 4, 0x296e)
        MALIGNITY_ACCESS(&m_290, 4, 0x296f)
    }
    return true;
}

#undef MALIGNITY_CHECK
#undef MALIGNITY_FIELD
#undef MALIGNITY_ACCESS

union RHMalignityEventData
{
    unsigned char bytes[0x1c];
    unsigned short value;
    RHElementActorHuman *actors[2];
    RHMalignityPosition position;
};

DECOMP_SIZE_ASSERT(RHMalignityEventData, 0x1c)

// STUB: GAME 0x0042c9c0
bool RHArtificialMalignity::ThinkUnexpectedEvent(RHMalignityStimulus &stimulus)
{
    unsigned event = stimulus.m_20;
    RHMalignityEventData data;
    memcpy(&data, stimulus.m_00, sizeof(data));
    RHArtificialIntelligence &ai = VirtualBase();
    RHElementActorHuman *target = data.actors[0];
    switch (event)
    {
    case 1:
        if (ai.m_0c != 4)
            break;
        switch (ai.m_14)
        {
        case 0xb0: case 0xb1: case 0xb2: case 0xb3: case 0xb4:
            if (M(bool, 0x285))
            {
                FUN_00430020();
                return true;
            }
        case 0x9b: case 0x9c: case 0x9d: case 0xa0: case 0xa1:
        case 0xa2: case 0xac: case 0xad: case 0xec:
            if (target == ai.m_80 && ai.m_npcActor->FUN_0048a130(target))
                return false;
        case 0x9a: case 0xa6: case 0xb8:
        {
            RHUnk005fc3b0 facing;
            SBGeoVector2D delta;
            delta = ai.m_npcActor->m_654.m_60.Unk005fc110(ai.m_npcActor->FUN_004237d0());
            delta.m_x *= 0.57357645f;
            facing.Unk005fcd40(RHMalignityHeading(ai.m_actor), 1.0f);
            if (facing.FUN_005fc660(delta) < 0.0f)
                return false;
        }
        case 0x99: case 0xa3: case 0xa4: case 0xa7: case 0xa8: case 0xab:
        case 0xb7: case 0xbb: case 0xbf: case 0xc3: case 0xf9:
            target->FUN_00485a40(&ai.m_reactionPosition, M(unsigned short, 0xa));
            M(RHElementActorHuman *, 4) = target;
            M(bool, 9) = true;
            FUN_00430020();
            if (!m_targets.empty())
                return false;
            if (ai.m_npcActor->RHElementActorHuman::m_260.count)
                FUN_0042ff90();
            ai.m_npcActor->FUN_00487aa0(0);
            if (M(RHElementActorHuman *, 4)->m_elementType == 0xc && FUN_00438cb0(2, false))
            {
                ai.Unk00418c40(4, 0);
                SeekArea(ai.m_reactionPosition, 300, 0x102, M(unsigned short, 0xa));
                return false;
            }
            ai.m_npcActor->m_50->SetHeadingInstantly(FUN_0040ec20(ai.FUN_004165e0(M(RHElementActorHuman *, 4), true),
                ai.FUN_004165e0(ai.m_actor, true)).FUN_005fcc50(0.57357645f) & 15);
            break;
        case 0xc1: case 0xc2: case 0xd4:
            return false;
        case 0xfb:
            FUN_00430020();
            if (m_targets.empty())
            {
                SeekArea(ai.FUN_004165e0(ai.m_actor, true), 300, 0, 0x29a);
                return false;
            }
            break;
        default:
            FUN_00430020();
            return false;
        }
        FUN_00430300(0);
        break;
    case 4:
        switch (ai.m_14)
        {
        case 0x49: FUN_0043d530(); break;
        case 0x6e:
            if (!FUN_0044cf00())
                SeekArea(ai.FUN_004165e0(ai.m_actor, true), 300, 0, 0x29a);
            break;
        case 0xa7: break;
        case 0xe0: ai.HandleWaypointStimulus(stimulus); break;
        default: FUN_0044d0b0(); break;
        }
        break;
    case 6:
        if (ai.m_14 == 0xaf)
            FUN_00430300(0);
        else
        {
            RHMalignityStimulus next;
            next.m_20 = 5;
            RHMalignityField<unsigned short>(&next, 0) = 0;
            ai.V24(&next);
        }
        break;
    case 0xb:
        if (ai.m_0c != 1 && !(ai.m_0c == 3 && ai.m_14 >= 0x73 && ai.m_14 <= 0x79))
            break;
        if (m_soldierProfile->m_58 == 1)
        {
            ai.m_reactionTarget = static_cast<RHElementActorNPC *>(target);
            if (!FUN_0044dc80(target))
                break;
            FaceStimulusActor(ai, ai.m_reactionTarget);
            ai.V10(3, 0x55);
            RHMalignityField<RHMalignityList>(ai.m_npcActor, 0x5a0).Clear();
        }
        else if (m_soldierProfile->m_58 == 0)
        {
            ai.m_reactionTarget = static_cast<RHElementActorNPC *>(target);
            RHMalignityStimulus reply;
            reply.m_type = 3;
            reply.m_20 = 0x22;
            reply.m_actor = ai.m_npcActor;
            if (!ai.m_reactionTarget->Intelligence().V24(&reply))
            {
                ai.V00(0);
                break;
            }
            ai.V10(3, 0x7a);
            ai.Unk00418c40(0xc, 0x1000);
            RHMalignityPosition destination;
            unsigned short heading;
            ai.m_reactionTarget->FUN_00485a40(&destination, heading);
            ai.FUN_00412cf0(destination, 70, 1);
            ai.Unk00416710(20);
        }
        break;
    case 0xd:
        if (ai.m_14 == 2)
        {
            ai.FUN_0041a490();
            ai.m_npcActor->ClearCompletedSequence();
            if (ai.m_2ac)
            {
                ai.m_2ac = false;
                ai.V00(0);
            }
            else
            {
                ai.V10(0, 4);
                ai.Unk00416710(100);
                ai.m_npcActor->FUN_00486f30(1);
            }
        }
        break;
    case 0x11:
        if (RHMalignityField<int>(target, 0xb0) == 7 || RHMalignityField<int>(target, 0xb0) == 8)
            FUN_004461a0(target, data.actors[1]);
        else
            ai.V00(0);
        break;
    case 0x12:
        if (ai.m_0c == 3 || ai.m_14 == 0x13 || ai.m_14 == 0x14)
            EventSeesCharlyStandardProcedure(static_cast<RHElementActorNPC *>(target));
        break;
    case 0x14:
        while (!ai.m_178.empty())
        {
            if (ai.m_174 || ai.m_1c4)
                return false;
            reinterpret_cast<RHProfileListCursor *>(&ai.m_178)->GoTo(0);
            memcpy(&stimulus, &ai.m_178.front(), sizeof(stimulus));
            ai.m_178.pop_front();
            ai.m_178.dirty = true;
            if (stimulus.m_20 != 0x14)
                ai.V24(&stimulus);
        }
        if (ai.m_0c == 1)
        {
            RHPath &path = ai.m_npcActor->ActorPath();
            if (path.m_4)
            {
                path.Unk005505c0();
                ai.V10(1, 0xd);
                ai.Unk00412c80((*path.m_4)[(unsigned char)path.m_0], ai.m_22c);
            }
            else
                ai.V00(0);
        }
        break;
    case 0x18: case 0x38: case 0x39:
        switch (ai.m_14)
        {
        case 0xa0: case 0xa1: case 0xa2: case 0xac: case 0xad: case 0xec:
            if (event == 0x18)
            {
                if (!ai.m_npcActor->DetectionCamp() && g_pEngine->m_4aa8 &&
                    !ai.m_npcActor->IsRider() && FUN_0044d1d0())
                    break;
                ai.V10(4, 0xa3);
                ((RHMalignityActorCalls *)ai.m_actor)->V148(0);
                ((RHMalignityActorCalls *)ai.m_actor)->V14c(0);
                ai.Unk00416710(3);
            }
            else if (event == 0x38)
                ReconsiderSwordfight(true);
            else
            {
                ai.FUN_0041a3e0();
                ReconsiderSwordfight(false);
                if (ai.m_14 == 0xa0)
                    ai.Unk00418c40(8, 0);
            }
        }
        break;
    case 0x19:
        if (ai.m_14 == 0xa0 || ai.m_14 == 0xa1 || ai.m_14 == 0xac || ai.m_14 == 0xad)
            FUN_00442190(target);
        break;
    case 0x1b: case 0x1e:
        if (event == 0x1b)
        {
            if (ai.m_14 != 0x24)
                break;
            ai.m_npcActor->FUN_00486f70();
        }
        else
            ai.m_npcActor->FUN_00486f30(1);
        ai.SetReactionState(2);
        ai.m_npcActor->FUN_0048e420(0);
        ai.V10(2, 0x1e);
        ai.Unk00416710(30);
        break;
    case 0x1f:
        if (ai.m_14 >= 0x49 && ai.m_14 <= 0x51)
        {
            if (target != M(RHElementActorHuman *, 0xc))
            {
                m_78.InsertLast(target);
                m_9c.InsertLast(ai.FUN_004165e0(target, true));
            }
            RHElementActorNPC::FUN_0048c6a0(target, 5);
        }
        break;
    case 0x21:
        if (ai.m_0c == 1)
        {
            ai.FUN_0041a3e0();
            ai.Unk00418c40(0x39, 0);
            ai.m_84 = (unsigned long)target;
            FaceStimulusActor(ai, target);
            ai.SetReactionState(2);
            ai.V10(2, ai.m_24 ? 0x2d : 0x3e);
            ai.Unk00416710(30);
        }
        break;
    case 0x22:
        ai.m_reactionTarget = static_cast<RHElementActorNPC *>(target);
        if (target->m_kind5 == 4)
        {
            if (ai.m_0c != 1)
                break;
            ai.m_npcActor->FUN_0048d020();
            FaceStimulusActor(ai, ai.m_reactionTarget);
            ai.V10(3, 0x93);
        }
        else if (m_soldierProfile->m_58 == 0)
        {
            if (!(ai.m_0c == 1 || ai.m_0c == 2 || (ai.m_0c == 3 && ai.m_14 >= 0x5f && ai.m_14 <= 0x62))
                || !FUN_00438cb0(15, false))
                break;
            ai.m_npcActor->FUN_0048d020();
            m_reactionAction = M(unsigned short, 0x14);
            M(bool, 0x14e) = false;
            RHMalignityField<bool>(&ai, 0x172) = true;
            m_174Position = ai.FUN_004165e0(ai.m_reactionTarget, true);
            ai.FUN_00412d60(m_174Position, -1, 0);
            ai.V10(3, 0x6a);
        }
        else if (m_soldierProfile->m_58 == 1 &&
            (ai.m_0c == 1 || (ai.m_0c == 3 && (ai.m_14 == 0x58 || ai.m_14 == 0x69))))
        {
            ai.m_npcActor->FUN_0048d020();
            RHMalignityField<bool>(&ai, 0x172) = true;
            FaceStimulusActor(ai, ai.m_reactionTarget);
            ai.V10(3, 0x7b);
        }
        else
            break;
        ai.Unk00416710(20);
        ((RHScriptBatchCalls *)&ai)->Unk00419fd0(2, 20);
        return true;
    case 0x23:
        if (!m_soldierProfile->m_58 && ai.m_0c >= 1 && ai.m_0c <= 4)
        {
            if (ai.m_0c != 4)
                FUN_0043a170(data.position);
            return true;
        }
        break;
    case 0x24:
        ai.m_reactionTarget = static_cast<RHElementActorNPC *>(target);
        if (target->m_kind5 == 4 || ai.m_0c < 1 || ai.m_0c > 3)
            break;
        if (ai.m_0c == 3 && ai.m_14 != 0x47 && ai.m_14 != 0x6d && ai.m_14 != 0x79 && ai.m_14 != 0x7a)
            break;
        if (m_soldierProfile->m_58 || !FUN_00438cb0(15, false))
            break;
        m_reactionAction = M(unsigned short, 0x14);
        ai.FUN_0041a3e0();
        FaceStimulusActor(ai, ai.m_reactionTarget);
        ai.V10(3, 0x5b);
        ai.Unk00416710(20);
        ((RHScriptBatchCalls *)&ai)->Unk00419fd0(2, 20);
        return true;
    case 0x2a:
        if (ai.m_0c == 1 || ai.m_14 == 4)
        {
            ai.m_reactionTarget = static_cast<RHElementActorNPC *>(target);
            ai.V10(3, 0x85);
            ai.SetReactionState(0);
            ai.Unk00416710(30);
            M(bool, 0x18c) = true;
            return true;
        }
        break;
    case 0x2b:
        ai.m_reactionTarget = static_cast<RHElementActorNPC *>(target);
        if (ai.m_0c == 1 || (ai.m_0c == 3 && (ai.m_14 == 0x58 || ai.m_14 == 0x69)))
        {
            ai.m_npcActor->FUN_0048d020();
            FaceStimulusActor(ai, ai.m_reactionTarget);
            ai.V10(3, 0x89);
            ai.Unk00418c40(0x17, 0);
            ai.Unk00416710(20);
            ((RHScriptBatchCalls *)&ai)->Unk00419fd0(3, 20);
            return true;
        }
        return ai.m_0c == 3 && ai.m_14 == 0x89;
    case 0x2c:
        switch (ai.m_14)
        {
        case 0x49: case 0x4a: case 0x4b: case 0x4c: case 0x4d: case 0x4e:
        case 0x4f: case 0x50: case 0x51: case 0x5e: case 0x5f:
        case 0x6c: case 0x6d: case 0x6e: case 0x6f:
            if (target == RHMalignityField<RHElementActorHuman *>(&ai, 0x2a4))
            {
                ai.FUN_0041a300(0);
                FaceStimulusActor(ai, target);
                ai.SetReactionState(0);
                m_reactionFlags &= ~0x10;
                ai.V10(3, 0x84);
                ai.Unk00416710(((RHMalignityActorCalls *)target)->V48() || target->m_1ce ? 200 : 20);
            }
            break;
        default: ai.FUN_0041a300(0); break;
        }
        break;
    case 0x2d:
        ai.FUN_0041be60(data.position);
        break;
    case 0x30:
        if (ai.m_14 >= 0x29 && ai.m_14 <= 0x34)
        {
            ai.FUN_0041a3e0();
            FaceStimulusActor(ai, target);
            ai.SetReactionState(0);
            ai.m_reactionTarget = static_cast<RHElementActorNPC *>(target);
            FUN_00445b40();
            ai.V10(2, 0x41);
            ai.Unk00416710(300 + rand() % 32);
        }
        break;
    case 0x3a:
        if (ai.m_14 == 0x41)
        {
            FUN_00446a70();
            FUN_00446d20();
        }
        break;
    case 0x41: case 0x42:
        if (ai.m_14 == 0xa1)
        {
            bool alternate = ((RHMalignityActorCalls *)ai.m_actor)->Vf8();
            int remark = event == 0x41 ? (alternate ? 0x6f : 7) : (alternate ? 0x71 : 10);
            ai.Unk00418c40(remark, 0);
        }
        break;
    case 0x43:
        if (ai.m_14 == 0x98 || ai.m_14 == 0x99 || ai.m_14 == 0xa6 || ai.m_14 == 0xa7)
        {
            ai.m_80 = target;
            FUN_0042fe00();
        }
        break;
    }
    return false;
}

static inline RHElementActorHuman *FirstSwordOpponent(RHElementActorHuman *actor)
{
    return actor->m_260.count ? static_cast<RHElementActorHuman *>(actor->m_260.head->next->data) : 0;
}

extern char g_unk0x006c07de;

// STUB: GAME 0x0043db20
void RHArtificialMalignity::ReconsiderSwordfight(bool checkRange)
{
    RHUnk00441dd0Record choice;
    if (m_14 == 0xa0)
        Unk00416710(20);
    if (RHSequenceManager::Instance()->FUN_0058bd70(m_npcActor, 0x32))
        return;
    RHSequenceElement *current = m_npcActor->m_130;
    if (current && current->m_50 && current->m_50->m_10 == 0x32)
        return;
    if (!m_npcActor->RHElementActorHuman::m_260.count)
    {
        RHMalignityStimulus stimulus;
        reinterpret_cast<RHStimulus &>(stimulus).Unk004188d0(0x18);
        VirtualBase().V24(&stimulus);
        return;
    }
    if (FUN_00419e10(m_80))
    {
        FUN_0042ff90();
        ((RHMalignityActorCalls *)m_actor)->V148(0);
        ((RHMalignityActorCalls *)m_actor)->V14c(0);
        VirtualBase().V10(4, 0xa3);
        Unk00416710(3);
        return;
    }
    m_80 = FirstSwordOpponent(m_npcActor);
    if (!m_npcActor->FUN_0048a130(m_80))
    {
        static_cast<RHElementActorHuman *>(m_80)->FUN_00485a40(&m_reactionPosition, M(unsigned short, 0xa));
        M(RHElement *, 4) = m_80;
        M(bool, 9) = true;
        FUN_0042ff90();
        m_npcActor->FUN_00487aa0(0);
        if (M(RHElement *, 4)->m_elementType == 0xc && FUN_00438cb0(2, false))
        {
            Unk00418c40(4, 0);
            SeekArea(m_reactionPosition, 300, 0x102, M(unsigned short, 0xa));
        }
        else
        {
            m_npcActor->m_50->SetHeadingInstantly(FUN_0040ec20(FUN_004165e0(M(RHElement *, 4), true),
                FUN_004165e0(m_actor, true)).FUN_005fcc50(0.57357645f) & 15);
            FUN_00430300(0);
        }
        return;
    }
    short heading = RHMalignityHeading(m_actor);
    int bearing = m_80->FUN_004237d0().Unk005fc110(m_npcActor->FUN_004237d0()).FUN_005fcc50(0.57357645f);
    int turn = (heading - bearing + 16) % 16;
    if (turn < 0 || (turn > 1 && turn != 15))
        return;

    unsigned short nearest = 0xff98;
    RHElementActorHuman *ally = 0;
    int team = m_npcActor->DetectionCamp();
    int enemyTeam = m_npcActor->DetectionCamp() == 0;
    m_100.erase(m_100.begin(), m_100.end());
    m_100.dirty = true;
    RHElementActor *self = m_npcActor;
    if (reinterpret_cast<RHSectorActorList &>(m_100).Unk004b8f80(self, true) == -1)
    {
        m_100.insert(m_100.end(), self);
        m_100.dirty = true;
    }
    unsigned short count = g_pEngine->m_teamHumans[team].size();
    for (unsigned short i = 0; i < count; ++i)
    {
        RHElementActorHuman *actor = g_pEngine->m_teamHumans[team][i];
        if (!actor->m_260.count || actor == m_npcActor)
            continue;
        unsigned short distance = (unsigned short)FUN_0041a0b0(actor);
        if (distance < 500)
        {
            if (reinterpret_cast<RHSectorActorList &>(m_100).Unk004b8f80(actor, true) == -1)
            {
                m_100.insert(m_100.end(), actor);
                m_100.dirty = true;
            }
            if (actor->m_260.count > 1 && distance < nearest)
            {
                nearest = distance;
                ally = actor;
            }
        }
    }
    unsigned short allyCount = m_100.size();
    m_targets.Clear();
    unsigned short engaged = 0;
    count = g_pEngine->m_teamHumans[enemyTeam].size();
    for (unsigned short j = 0; j < count; ++j)
    {
        RHElementActorHuman *actor = g_pEngine->m_teamHumans[enemyTeam][j];
        if (actor->IsAbleToFight() && m_npcActor->FUN_0048a130(actor))
        {
            if (reinterpret_cast<RHSectorActorList &>(m_targets).Unk004b8f80(actor, true) == -1)
                m_targets.InsertLastWithConstruct(actor);
            if (actor->m_260.count)
                ++engaged;
        }
    }
    RHArtificialIntelligence &ai = VirtualBase();
    if (!ai.m_npcActor->DetectionCamp() && g_pEngine->m_4aa8 && !ai.m_npcActor->IsRider() &&
        ai.m_npcActor->m_bow && FUN_0044d1d0())
        return;
    if (ai.m_npcActor->RHElementActorHuman::m_260.count)
    {
        if (FirstSwordOpponent(ai.m_npcActor)->m_260.count > 1 && ally)
        {
            RHElementActorHuman *other = FUN_0043ea70(ally, ai.m_npcActor);
            if (FUN_0043ea70(FirstSwordOpponent(ai.m_npcActor), other) == ai.m_npcActor)
            {
                if (ai.m_npcActor->EnterSwordFight(other, false, 0))
                    ai.m_80 = other;
                return;
            }
        }
        ai.m_80 = FirstSwordOpponent(ai.m_npcActor);
    }
    if (g_unk0x006c07de || rand() % 100 <= ai.m_24 || rand() % 100 <= ai.m_24)
        return;
    if (checkRange && !m_soldierProfile->m_58 && ai.m_npcActor->RHElementActorHuman::m_260.count)
    {
        float distance = ai.FUN_0041a060(ai.m_80);
        if (distance > ai.m_npcActor->RHElementActorHuman::m_25c->GetRange(2) && ai.m_npcActor->GetFightingAbility() >= 60)
        {
            ai.V10(4, 0xad);
            ai.FUN_00412cf0(ai.FUN_004165e0(FirstSwordOpponent(ai.m_npcActor), true),
                ai.m_npcActor->RHElementActorHuman::m_25c->GetRange(1), 0x801);
            return;
        }
    }
    if (!M(bool, 0x351) && (allyCount != 1 || engaged != 1) && rand() % 3 == 0)
    {
        RHUnk00441dd0Record result;
        choice = *FUN_00441650(&result);
        ai.m_reactionPosition = choice.m_4;
        M(int, 0x34c) = choice.m_3c;
        if (choice.m_2b == 1)
        {
            ai.m_80 = static_cast<RHElement *>(choice.m_14);
            if (choice.m_2a == 1)
            {
                ai.V10(4, 0xac);
                if (choice.m_3c)
                    ai.FUN_00412cf0(choice.m_4, 30, 0x800);
                else
                    ai.Unk00412240(reinterpret_cast<const RHUnk00571160Position &>(choice.m_4), 0x800, 1.0f);
            }
            else
            {
                ai.V10(4, 0xa0);
                ai.m_npcActor->FUN_0047d920(static_cast<RHElementActorHuman *>(ai.m_80));
                ai.Unk00416710(20);
            }
            return;
        }
        if (choice.m_2a == 1)
        {
            ai.V10(4, 0xad);
            ai.Unk00412240(reinterpret_cast<const RHUnk00571160Position &>(choice.m_4), 0x800, 1.0f);
            return;
        }
    }
    unsigned short separation = (unsigned short)FUN_0040ec20(ai.FUN_004165e0(ai.m_80, true),
        ai.FUN_004165e0(ai.m_actor, true)).Unk005fc6a0(1.0f);
    if (separation > ai.m_npcActor->RHElementActorHuman::m_25c->GetRange(2) &&
        separation > static_cast<RHElementActorHuman *>(ai.m_80)->m_25c->GetRange(2) && !M(int, 0x34c) && !M(bool, 0x351))
    {
        ai.V10(4, 0xad);
        ai.FUN_00412cf0(ai.FUN_004165e0(FirstSwordOpponent(ai.m_npcActor), true),
            ai.m_npcActor->RHElementActorHuman::m_25c->GetRange(1), 0x800);
        return;
    }
    if (M(bool, 0x351))
    {
        RHMalignityPosition &position = RHMalignityField<RHMalignityPosition>(ai.m_npcActor, 0x4dc);
        if (FUN_0040ec20(position, ai.FUN_004165e0(ai.m_actor, true)).FUN_005fc700(1.0f) > 20.0f)
        {
            ai.V10(4, 0xad);
            ai.Unk00412240(reinterpret_cast<const RHUnk00571160Position &>(position), 0x800, 1.0f);
            return;
        }
    }
    RHElementActorHuman *target = static_cast<RHElementActorHuman *>(ai.m_80);
    if (target->m_134)
    {
        int command = target->m_134->m_24;
        if (command == 0x66 || (command >= 0x68 && command <= 0x6e))
            return;
    }
    if (target->m_144 < 7 || target->m_144 > 11)
        return;
    int response = ai.m_npcActor->FUN_00485240(false);
    if (!response)
        return;
    RHSequence *sequence = new RHSequence;
    unsigned short delay = 0;
    if (ai.m_80->m_elementType == 0xc)
    {
        ai.m_npcActor->FUN_00485940(3, 2, true, 1.0f);
        delay = FUN_0044d6c0();
    }
    ai.V10(4, 0xa1);
    ai.FUN_0041a3e0();
    if (response == 0x3d || (response >= 0x40 && response <= 0x43))
        ai.Unk00418c40(ai.m_npcActor->IsVIP() ? 0x70 : 9, 0);
    RHUnk005866a0 *pause = new RHUnk005866a0(1, 0xa0, ai.m_npcActor);
    pause->Unk00586e90(2, delay);
    pause->AppendToSequence(sequence);
    (new RHUnk00585ea0(2, response, ai.m_npcActor, FirstSwordOpponent(ai.m_npcActor)))->AppendToSequence(sequence);
    RHSequenceManager::Instance()->Launch("", 0, sequence);
}

static inline bool HasClearMovement(RHArtificialMalignity &ai, const RHMalignityPosition &from,
    const RHMalignityPosition &to, unsigned short layer)
{
    return g_unk0x6c0a9c->Unk004f9170(ai.FUN_0040cbf0(from), ai.FUN_0040cbf0(to),
        layer, &ai.m_npcActor->m_50->Box());
}

static inline void FaceCombatTarget(RHArtificialMalignity &ai)
{
    ai.m_npcActor->m_50->SetHeading(FUN_0040ec20(ai.FUN_004165e0(ai.m_80, true),
        ai.FUN_004165e0(ai.m_npcActor, true)).FUN_005fcc50(0.57357645f));
}

// STUB: GAME 0x00442470
void RHArtificialMalignity::ReconsiderSwordfightObservation()
{
    RHUnk005fc3b0 step;
    if (FUN_00447070(false))
        return;

    int team = m_npcActor->DetectionCamp();
    int enemyTeam = m_npcActor->DetectionCamp() == 0;
    SBListUnique<RHElementActorHuman *> &enemies = reinterpret_cast<SBListUnique<RHElementActorHuman *> &>(m_targets);
    enemies.RemoveAll();
    unsigned short count = g_pEngine->m_teamHumans[enemyTeam].size();
    for (unsigned short i = 0; i < count; ++i)
    {
        RHElementActorHuman *enemy = g_pEngine->m_teamHumans[enemyTeam][i];
        if (enemy->IsAbleToFight() && FUN_0041a0b0(enemy) < 500.0f &&
            m_npcActor->IsDetecting180Degrees(enemy))
        {
            AddCombatActor(enemies, enemy);
            RHMalignityField<unsigned short>(enemy, 0x200) = 0;
        }
    }

    SBListUnique<RHElementActorHuman *> &allies = reinterpret_cast<SBListUnique<RHElementActorHuman *> &>(m_100);
    allies.RemoveAll();
    AddCombatActor(allies, m_npcActor);
    count = g_pEngine->m_teamHumans[team].size();
    for (unsigned short j = 0; j < count; ++j)
    {
        RHElementActorHuman *ally = g_pEngine->m_teamHumans[team][j];
        if (!ally->IsAbleToFight() || ally == m_npcActor || (unsigned short)FUN_0041a0b0(ally) >= 500)
            continue;
        AddCombatActor(allies, ally);
        if (ally->m_kind5 != 0x14)
            continue;
        RHArtificialIntelligence &other = *static_cast<RHElementActorNPC *>(ally);
        if (other.m_0c == 4 && other.m_80)
        {
            switch (other.m_14)
            {
            case 0x9b: case 0x9c: case 0x9d: case 0xa0: case 0xa1:
            case 0xa2: case 0xac: case 0xad: case 0xec:
                ++RHMalignityField<unsigned short>(other.m_80, 0x200);
            }
        }
    }

    m_80 = static_cast<RHElement *>(FUN_0043d780(2));
    m_npcActor->FUN_00487aa0(m_80);
    if (!m_80)
    {
        FUN_00430300(0);
        return;
    }
    if (!M(bool, 0x351))
    {
        if (FUN_00432d30() == 2)
        {
            RHMalignityPosition retreat;
            m_reactionPosition = FUN_004165e0(m_80, true);
            if (FUN_00445210(m_reactionPosition, 250, 50, &retreat, 0.57357645f))
            {
                VirtualBase().V10(6, 0xe6);
                Unk00412240(reinterpret_cast<const RHUnk00571160Position &>(retreat), 1, 1.0f);
            }
            else
                FUN_00413240(FUN_0040cbf0(m_reactionPosition), 8, 2);
        }

        RHMalignityPosition origin = FUN_004165e0(m_npcActor, true);
        RHMalignityPosition observed = FUN_004165e0(m_80, true);
        unsigned short distance = (unsigned short)FUN_0040ec20(origin, observed).Unk005fc6a0(0.57357645f);
        RHElementActorHuman *target = static_cast<RHElementActorHuman *>(m_80);
        if (target->FUN_004135b0().FUN_005fc660(FUN_0040ec20(observed, origin)) > 0.0f ||
            !target->m_260.count || FirstSwordOpponent(target)->m_260.count >= 3 || distance < 30)
        {
            bool canAttack = true;
            count = (unsigned short)allies.size();
            for (unsigned short k = 0; k < count && canAttack; ++k)
            {
                RHElementActorHuman *ally = allies.At(k);
                if (ally->m_kind5 == 0x14 && ally != m_npcActor)
                {
                    RHArtificialIntelligence &other = *static_cast<RHElementActorNPC *>(ally);
                    if (other.m_80 == m_80 && other.m_14 >= 0x9b && other.m_14 <= 0x9d)
                        canAttack = false;
                }
            }
            if (canAttack)
            {
                FUN_00432f80(m_80);
                return;
            }
        }

        unsigned short radius = ValueBetween(200, 100, m_soldierProfile->m_34);
        distance = (unsigned short)FUN_0040ec20(origin, observed).Unk005fc6a0(0.57357645f);
        RHElementActorHuman *opponent = FirstSwordOpponent(target);
        if (opponent && opponent != m_npcActor)
        {
            RHMalignityPosition position = FUN_004165e0(opponent, true);
            unsigned short toOpponent = (unsigned short)FUN_0040ec20(origin, position).Unk005fc6a0(0.57357645f);
            if (toOpponent < distance)
            {
                observed = position;
                distance = toOpponent;
            }
        }

        RHMalignityPosition destination;
        bool canMove = false;
        if (distance < radius - 50)
        {
            step.FUN_005fc430(FUN_0040ec20(origin, observed));
            step.FUN_005fc7c0(0.57357645f);
            step.FUN_005fc4d0((float)(radius - distance));
            destination = FUN_0040ece0(origin, step);
            canMove = HasClearMovement(*this, origin, destination, origin.layer);
        }
        else if (distance > radius + 50)
        {
            step.FUN_005fc430(FUN_0040ec20(observed, origin));
            step.FUN_005fc7c0(0.57357645f);
            step.FUN_005fc4d0((float)(distance - radius));
            destination = FUN_0040ece0(origin, step);
            canMove = HasClearMovement(*this, origin, destination, origin.layer);
        }
        if (!canMove && rand() % 2 == 0)
        {
            bool side = FUN_00443500();
            for (unsigned short attempt = 0; attempt < 2 && !canMove; ++attempt)
            {
                {
                    const SBGeoVector2D &toTarget = FUN_0040ec20(observed, origin);
                    step.FUN_005fc430(reinterpret_cast<const RHUnk005fc3b0 &>(toTarget).FUN_005fc8f0(side, 0.57357645f));
                }
                step.FUN_005fc7c0(0.57357645f);
                step.FUN_005fc4d0(50.0f);
                destination = FUN_0040ece0(origin, step);
                canMove = HasClearMovement(*this, origin, destination, origin.layer);
                if (canMove && HasClearMovement(*this, origin, observed, origin.layer))
                    canMove = HasClearMovement(*this, destination, observed, origin.layer);
                side = !side;
            }
        }
        if (canMove)
        {
            VirtualBase().V10(4, 0xa8);
            m_npcActor->FUN_00487aa0(m_80);
            Unk00412240(reinterpret_cast<const RHUnk00571160Position &>(destination), 0x800, 1.0f);
            return;
        }
    }
    FaceCombatTarget(*this);
    m_npcActor->FUN_00487aa0(m_80);
    FUN_0041a3e0();
    VirtualBase().V10(4, 0xa7);
    Unk00416710(20);
}

// STUB: GAME 0x00447e50
bool RHArtificialMalignity::ReconsiderPhalanx()
{
    SBList<RHElementActorSoldier *> members;
    RHUnk005fc3b0 spacing;
    SBListUnique<RHElementActorHuman *> enemies;
    SetReactionState(0);
    RHElement *nearest = static_cast<RHElement *>(FUN_0043d780(0));
    if (nearest && FUN_0041a010(nearest) < 10000.0f)
    {
        FUN_00449940(true, true);
        return true;
    }
    if (m_33c)
        return false;
    PhalanxReinitializeThemList(enemies, FUN_0040cc20(m_npcActor));
    if (m_targets.empty())
    {
        FUN_00430300(0);
        return true;
    }
    m_npcActor->UpdateShield();
    unsigned short count = 0;
    RHElementActorSoldier *member = static_cast<RHElementActorSoldier *>(m_npcActor);
    do
    {
        members.InsertLast(member);
        ++count;
        RHArtificialIntelligence &other = *static_cast<RHElementActorNPC *>(member);
        other.m_80 = m_80;
        if (other.m_14 != 0xbb)
            return false;
        member = static_cast<RHElementActorSoldier *>(member->GetRightCombatNeighbour());
    } while (member);
    if (count == 1)
        return false;

    int middle = count / 2;
    RHMalignityPosition center = FUN_004165e0(members.At(middle), true);
    unsigned short heading = FUN_0040ec20(FUN_004165e0(m_80, true), center).FUN_005fcc50(0.57357645f);
    int lineHeading = (FUN_0040ec20(FUN_004165e0(m_npcActor, true),
        FUN_004165e0(members.back(), true)).FUN_005fcc50(0.57357645f) + 4) & 15;
    unsigned short turn = (heading - lineHeading) & 15;
    RHMalignityPosition firstDestination;
    if (turn == 0 || turn == 1 || turn == 15)
    {
        if (FUN_00449810(center, heading))
        {
            FUN_00449940(true, true);
            return true;
        }
        if (FUN_00449ac0() || rand() % 3 != 0)
            return false;

        RHUnk005fc3b0 advance;
        RHMalignityPosition first = FUN_004165e0(m_npcActor, true);
        RHMalignityPosition last = FUN_004165e0(members.back(), true);
        advance.FUN_005fc430(FUN_0040ec20(FUN_004165e0(m_80, true), center));
        advance.FUN_005fc7c0(0.57357645f);
        advance.FUN_005fc4d0(70.0f);
        spacing.FUN_005fc430(advance.FUN_005fc8f0(true, 0.57357645f));
        spacing.FUN_005fc7c0(0.57357645f);
        spacing.FUN_005fc4d0(25.0f);
        RHMalignityPosition newCenter = FUN_0040ece0(center, advance);
        firstDestination = FUN_0040ed40(newCenter, (float)middle * spacing);
        RHMalignityPosition lastDestination = FUN_0040ece0(newCenter, (float)(count - middle - 1) * spacing);
        if (!HasClearMovement(*this, firstDestination, lastDestination, center.layer) ||
            (!HasClearMovement(*this, first, firstDestination, center.layer) &&
             !HasClearMovement(*this, last, lastDestination, center.layer) &&
             !HasClearMovement(*this, center, newCenter, center.layer)))
            return false;
    }
    else
    {
        spacing.Unk005fcd40((heading + 4) & 15, 0.57357645f);
        spacing.FUN_005fc4d0(25.0f);
        bool clear = false;
        for (short i = 0; i < count && !clear; ++i)
        {
            unsigned short anchor = turn <= 8 ? count - i - 1 : i;
            firstDestination = FUN_0040ed40(FUN_004165e0(members.At(anchor), true), (float)anchor * spacing);
            RHMalignityPosition lastDestination = FUN_0040ece0(firstDestination, (float)(count - 1) * spacing);
            clear = HasClearMovement(*this, firstDestination, lastDestination, lastDestination.layer);
        }
        if (!clear)
        {
            FUN_00449940(true, true);
            return true;
        }
    }

    for (short index = 0; index < count; ++index)
    {
        member = members.At(index);
        if (member->CurrentAIState() == 0xbb)
        {
            member->m_selectedPosition = FUN_0040ece0(firstDestination, (float)index * spacing);
            member->m_selectedHeading = heading;
            member->m_hasSelectedPosition = true;
            RHMalignityStimulus stimulus;
            reinterpret_cast<RHStimulus &>(stimulus).Unk004188d0(0x26);
            static_cast<RHArtificialMalignity *>(member)->VirtualBase().V24(&stimulus);
        }
    }
    return true;
}

#include "RHSequenceMovementConstruction.h"

extern unsigned short g_unk0x006c07e0;

static inline void StartPhalanxAction(RHArtificialIntelligence &ai)
{
    RHUnk005866a0 *action = new RHUnk005866a0(1, 0x6a, ai.m_npcActor);
    reinterpret_cast<RHSequenceElementGeneric *>(action)->FUN_00587060(0x1a, ai.m_80->m_50->m_c);
    RHSequenceManager::Instance()->Unk0058a940("", 0, action);
}

static inline void StartPatrolWait(RHArtificialMalignity &guard)
{
    if (!RHMalignityField<bool>(&guard, 0x22f) && guard.m_0a != 0xffff)
    {
        RHMalignityField<bool>(&guard, 0x22f) = true;
        guard.m_npcActor->m_30.Unk00550f60(guard.m_0a);
        guard.m_hasWaypoints = true;
    }
    guard.SetReactionState(2);
    guard.VirtualBase().V10(2, 0x1e);
    guard.Unk00416710(30);
}

static void HandleSoldierRecruitmentEvent(RHArtificialMalignity &guard, int substate, RHMalignityStimulus &stimulus)
{
    RHArtificialIntelligence &ai = guard.VirtualBase();
    unsigned event = stimulus.m_20;
    switch (substate)
    {
    case 0x58:
    {
        unsigned short &missedSightChecks = RHMalignityField<unsigned short>(&guard, 0x18e);
        if (event == 0x29 && !guard.FUN_004436e0(reinterpret_cast<const RHUnk00443850Record *>(&stimulus), false))
        {
            ai.V10(3, 0x59);
            FaceStimulusActor(ai, ai.m_reactionTarget);
            ai.Unk00416710(100);
        }
        else if (event == 0x3e)
            ai.Unk00418c40(0x3e, 0);
        if (event != 7)
            return;
        if (ai.m_npcActor->IsDetecting180Degrees(ai.m_reactionTarget) && !ai.m_reactionTarget->IsDead() &&
            !ai.m_reactionTarget->m_1ce)
        {
            if (ai.m_reactionTarget->RHArtificialIntelligence::m_0c == 3)
            {
                missedSightChecks = 0;
                ai.Unk00416710(30);
            }
            else
                ai.V00(0);
            return;
        }
        if (++missedSightChecks <= 100)
            return;
        break;
    }
    case 0x5a:
        if (event == 7 && !guard.AlertSoldiers(ai.m_reactionPosition, 0))
            ai.V00(0);
        else if (event == 0x3b)
            ai.m_reactionTarget->Intelligence().DispatchWorldEvent(0x3e);
        else if (event == 0x3e)
            ai.Unk00418c40(0x3f, 0x102);
        return;
    case 0x6e:
    {
        if (event == 7)
        {
            RHElementActorHuman *target = reinterpret_cast<RHElementActorHuman *>(ai.m_88);
            if (target->IsDead() || target->m_1ce || !ai.m_npcActor->IsDetecting(target))
                ai.Unk00416710(10);
            else
                ai.V00(0);
        }
        if (event != 3)
            return;
        ai.SetReactionState(3);
        RHElementActorHuman *target = reinterpret_cast<RHElementActorHuman *>(ai.m_88);
        if (target->m_50->m_c.FUN_005df550(ai.m_npcActor->m_50->m_c).FUN_005df680() <= 60.0f)
        {
            if (ai.m_npcActor->IsRider() || target->IsDead())
            {
                ai.V10(3, 0x71);
                guard.m_230.InsertLast(target);
                ai.Unk00416710(50);
                ai.SetReactionState(3);
            }
            else if (target->m_50->m_88 == 0x12 || static_cast<RHElementActorNPC *>(target)->CurrentAIState() == 2)
            {
                ai.Unk00418c40(1, 0);
                ai.V10(3, 0x72);
                ai.FUN_0041a3e0();
                RHSequenceManager::Instance()->Unk0058a940("", 0,
                    new RHUnk00585ea0(1, 0x4b, ai.m_npcActor, reinterpret_cast<void *>(ai.m_88)));
                ai.Unk00416710(50);
                ai.SetReactionState(0);
            }
            else
                ai.V00(0);
            return;
        }
        if (guard.FUN_0044cf00())
            return;
        target = reinterpret_cast<RHElementActorHuman *>(ai.m_88);
        if (target->m_1ce || target->IsDead())
            ai.m_npcActor->FUN_0048c700(reinterpret_cast<void *>(ai.m_88), 1);
        ai.SetReactionState(2);
        switch (guard.m_soldierProfile->m_58)
        {
        case 0: case 2:
            guard.SeekArea(ai.FUN_004165e0(ai.m_actor, true), 300, guard.m_reactionFlags | 2, 0x29a);
            return;
        case 1:
            break;
        default:
            return;
        }
        break;
    }
    }
    if (!guard.AlertSoldiers(ai.FUN_004165e0(ai.m_actor, true), 0))
        guard.SeekArea(ai.FUN_004165e0(ai.m_actor, true), 300, guard.m_reactionFlags | 2, 0x29a);
}

// STUB: GAME 0x00424d50
bool RHArtificialMalignity::ThinkExpectedEvent(RHMalignityStimulus &stimulus)
{
    unsigned event = stimulus.m_20;
    RHMalignityEventData data;
    memcpy(&data, stimulus.m_00, sizeof(data));
    RHArtificialIntelligence &ai = VirtualBase();
    int substate = ai.m_14;
    switch (substate)
    {
    case 4:
        if (event == 5 || event == 7)
            StartPatrolWait(*this);
        break;
    case 7: case 8: case 9: case 0xa: case 0xb: case 0xd: case 0xf: case 0x10:
        return ai.HandleWaypointStimulus(stimulus);
    case 0xc:
        if (event == 5)
        {
            ai.V10(1, 0xb);
            Unk00416710(Unk0041a420());
        }
        break;
    case 0x12: case 0x1d: case 0x28: case 0x39: case 0x84: case 0x94:
    case 0xc9: case 0xca: case 0xd5:
        if (event == 7)
            ai.V00(0);
        break;
    case 0x17: case 0xee:
        if (event == 3)
        {
            if (ai.m_346 != (short)RHMalignityHeading(ai.m_actor))
                ai.Unk00412f70(ai.m_346, 0);
            VirtualBase().V10(1, 0x18);
            Unk00416710(200);
        }
        break;
    case 0x18:
        if (event == 7)
        {
            int state = static_cast<RHElementActorNPC *>(ai.m_2b0)->RHArtificialIntelligence::m_0c;
            if (state > 0 && state < 3)
                ai.Unk00416710(200);
            else
                ai.V00(0);
        }
        break;
    case 0xef:
        if (event == 3)
        {
            if (ai.m_2b0)
            {
                FaceStimulusActor(ai, ai.m_2b0);
                VirtualBase().V10(1, 0x18);
                Unk00416710(200);
            }
            else
                ai.V00(0);
        }
        break;
    case 0x13:
        if (event == 7)
        {
            SBGeoPoint2D point;
            if ((unsigned short)(rand() % 5000) < m_aa + 10)
            {
                VirtualBase().V10(1, 0x14);
                VirtualBase().V04((~rand() & 1) | 2);
            }
            m_aa += M(unsigned short, 0x2a);
            if (m_aa > 1000)
            {
                m_aa = 0;
                SearchCharly();
            }
            Unk00416710(10);
        }
        break;
    case 0x14:
        if (event == 5)
        {
            ai.V10(1, 0x13);
            Unk00416710(10);
        }
        break;
    case 0x15:
        if (event == 7)
        {
            if (ai.m_7e)
            {
                ai.V10(1, 0xf);
                Unk00410010(false);
            }
            else
                ai.V00(0);
        }
        break;
    case 0x16:
        if (event == 7)
        {
            RHElementActorNPC *actor = static_cast<RHElementActorNPC *>(ai.m_200);
            if (actor->RHArtificialIntelligence::m_0c == 1 && !((RHMalignityActorCalls *)actor)->V48())
                Unk00416710(20);
            else
                VirtualBase().V00(0);
        }
        else if (event == 0x13 && data.value == M(unsigned short, 0x52))
        {
            ai.V10(1, 0xf);
            Unk00410010(false);
        }
        break;
    case 0x19:
        if (event == 7)
        {
            if (ai.m_npcActor->m_peakVisibility)
                ai.Unk00416710(10);
            else
                ai.V00(0);
        }
        break;
    case 0x1e: case 0x20: case 0x22: case 0x52: case 0x73: case 0x75: case 0x77:
        if (event == 7)
        {
            ai.V10(substate <= 0x22 ? 2 : 3, substate + 1);
            ai.V04(2 + (rand() & 1));
        }
        break;
    case 0x1f: case 0x21: case 0x74: case 0x76:
        if (event == 5)
        {
            ai.V10(substate <= 0x21 ? 2 : 3, substate + 1);
            ai.Unk00412f70(((short)RHMalignityHeading(ai.m_actor) + 5) % 16, 0);
            ai.Unk00416710(substate <= 0x21 ? 30 + (rand() & 7) : 30);
        }
        break;
    case 0x23: case 0x78:
        if (event == 5)
            ai.V00(0);
        break;
    case 0x25:
        if (event == 7 && (!FUN_00438cb0(8, false) || !FUN_0044cb40()))
            ai.V00(0);
        break;
    case 0x26:
        if (event == 3)
        {
            ai.V10(2, 0x27);
            ai.Unk00416710(10);
        }
        else if (event == 7)
        {
            if (!ai.m_fc)
            {
                ai.V10(2, 0x28);
                FaceStimulusActor(ai, ai.m_reactionTarget);
                ai.Unk00416710(30);
            }
            else
            {
                --ai.m_fc;
                ai.FUN_00412cf0(ai.FUN_004165e0(ai.m_reactionTarget, true), 5, 0x401);
                ai.Unk00416710(10);
            }
        }
        else if (event == 0x3b)
            ai.m_reactionTarget->Intelligence().DispatchWorldEvent(0x3e);
        break;
    case 0x27:
        if (event == 7)
        {
            ai.V10(2, 0x26);
            ai.Unk00416710(1);
        }
        break;
    case 0x2c:
        ai.m_8c = FUN_00445d40();
        if (ai.m_8c)
        {
            ai.V10(2, 0x29);
            ai.Unk00416710(1);
        }
        else
        {
            ai.V10(2, 0x32);
            ai.V04(2);
        }
        break;
    case 0x3e:
        if (event == 7)
        {
            ai.V10(2, 0x3f);
            ai.SetReactionState(0);
            ai.FUN_00412cf0(ai.FUN_004165e0((void *)ai.m_84, true), 100, 0);
        }
        break;
    case 0x3f:
        if (event == 3 && ai.m_258 != 0x79)
            ai.Unk00416710(50);
        else if (event == 3 || event == 7)
        {
            ai.V10(2, 0x40);
            FUN_0044b270();
            ai.SetReactionState(7);
            ai.Unk00416710(200);
        }
        break;
    case 0x41:
        if (event == 7)
        {
            FUN_00445b40();
            ai.V00(0);
        }
        else if (event >= 0x3b && event <= 0x3d)
        {
            ai.SetReactionState(0);
            if (ai.m_reactionTarget)
                ai.m_reactionTarget->Intelligence().DispatchWorldEvent(event + 3);
        }
        else if (event >= 0x3e && event <= 0x40)
        {
            if (event == 0x3e)
                g_unk0x006c07e0 = rand() % 3;
            ai.SetReactionState(3);
            ai.Unk00418c40(0x32, 0x800 | (0x100 << (event - 0x3e)));
            return true;
        }
        break;
    case 0x42: case 0x95: case 0xfa:
        if (event == (substate == 0xfa ? 3 : 7))
        {
            ai.FUN_00412d60(ai.m_reactionPosition, -1, 0);
            if (substate == 0x42)
            {
                ai.V10(2, 0x43);
                ai.Unk00416710(60);
            }
            else if (substate == 0x95)
            {
                ai.V10(3, 0xfd);
                ai.Unk00416710(30);
            }
            else
            {
                ai.V10(4, 0xfb);
                ai.Unk00416710(100);
            }
        }
        break;
    case 0x47:
        if (event == 7)
        {
            if (!m_soldierProfile->m_58 && FUN_00443d10(&ai.m_reactionPosition))
            {
                ai.V10(1, 0x12);
                ai.Unk00416710(100);
            }
            else
            {
                ai.V10(3, 0x48);
                ai.Unk00412240(reinterpret_cast<const RHUnk00571160Position &>(ai.m_reactionPosition), 0, 1.0f);
                ai.Unk00416710(200);
            }
        }
        break;
    case 0x48: case 0x7d:
        if (event == 3 || event == 7)
            SeekArea(ai.FUN_004165e0(ai.m_actor, true), 0, substate == 0x7d && !m_soldierProfile->m_58 ? 14 : 6, 0x29a);
        break;
    case 0x4a:
        if (event == 7)
        {
            ai.V10(3, 0x4b);
            ai.V04((rand() & 1) ? 2 : 3);
        }
        break;
    case 0x4c: case 0x4d:
        if (event == 3)
        {
            ai.V10(3, 0x49);
            ai.DispatchWorldEvent(3);
        }
        else if (event == 7)
        {
            ai.FUN_0041a3e0();
            ai.V10(3, 0x4e);
            ai.V04(substate == 0x4d);
        }
        break;
    case 0x4e:
        if (event == 5)
        {
            ai.V10(3, 0x49);
            RHMalignityPosition position = m_currentSeekPoint->Position();
            ai.Unk00412240(reinterpret_cast<const RHUnk00571160Position &>(position), !(m_reactionFlags & 4), 1.0f);
        }
        break;
    case 0x53:
        if (event == 5)
        {
            if (m_soldierProfile->m_58 == 1)
                FUN_00443af0(1);
            else if (!m_soldierProfile->m_58)
                ai.V00(0);
        }
        break;
    case 0x54:
        if (event == 7)
            SeekArea(ai.m_reactionPosition, 300, 2, 0x29a);
        break;
    case 0x5b:
        if (event == 7)
        {
            ai.FUN_00412cf0(ai.FUN_004165e0(ai.m_reactionTarget, true), 40, 0);
            ai.V10(3, 0x5c);
            ai.Unk00416710(20);
        }
        break;
    case 0x5c:
        if (event == 3 || event == 7)
        {
            if (ai.m_reactionTarget->CurrentAIState() != 0x56)
                ai.V00(0);
            else if (event == 7)
                ai.Unk00416710(20);
            else
            {
                ai.m_reactionTarget->Intelligence().DispatchActorEvent(ai.m_npcActor, 0x28);
                ai.V10(3, 0x5d);
                ai.Unk00416710(20);
                ai.Unk00418c40(0x12, 0x100);
            }
        }
        break;
    case 0x62:
        if (event == 7)
        {
            m_reactionFlags = 0;
            ai.V00(0);
        }
        break;
    case 0x63:
        if (event == 7 && !AlertSoldiers(ai.m_reactionPosition, m_reactionFlags))
            ai.V00(0);
        break;
    case 0x65:
        if (event == 7)
        {
            ai.V10(3, 0x66);
            ai.Unk00412240(reinterpret_cast<const RHUnk00571160Position &>(m_selectedPosition), 0, 1.0f);
        }
        break;
    case 0x66:
        if (event == 3)
            ai.Unk00412f70(M(unsigned short, 0x14c), 0);
        else if (event == 5)
        {
            ai.V10(3, 0x64);
            ai.Unk00416710(1);
        }
        break;
    case 0x67:
        if (event == 7)
        {
            ai.V10(3, 0x68);
            ai.Unk00418c40(RHMalignityField<int>(&ai, 0x27c) == 3 ? 0x45 : 0x44, 0);
            ai.FUN_004130b0(ai.m_reactionPosition);
        }
        break;
    case 0x7c:
        if (event == 7)
        {
            ai.Unk00418c40(0x1c, 0);
            ai.V10(3, 0x7d);
            ai.Unk00412240(reinterpret_cast<const RHUnk00571160Position &>(ai.m_reactionPosition), 1, 1.0f);
            FUN_00439cb0(ai.m_reactionPosition, 100);
            ai.Unk00416710(200);
        }
        break;
    case 0x7e:
        if (event == 7)
            ai.Unk00418c40(0x1c, 0x100);
        else if (event == 0x3b && !AlertSoldiers(ai.m_reactionPosition, 0x12))
            ai.V00(0);
        break;
    case 0x85:
        if (event == 7)
        {
            ai.V10(3, 0x86);
            ai.FUN_00412cf0(ai.FUN_004165e0(ai.m_reactionTarget, true), 40, 0);
            FUN_004450a0(ai.m_npcActor);
            ai.Unk00416710(10);
        }
        break;
    case 0x86:
        if (event == 3)
            ai.V00(0);
        else if (event == 7)
        {
            if (!ai.m_npcActor->IsDetecting(ai.m_reactionTarget))
            {
                FUN_004450a0(ai.m_npcActor);
                ai.Unk00416710(10);
                break;
            }
            RHMalignityStimulus request;
            request.m_type = 3;
            request.m_20 = 0x2b;
            request.m_actor = ai.m_npcActor;
            if (ai.m_reactionTarget->Intelligence().V24(&request))
            {
                ai.V10(3, 0x87);
                ai.Unk00416710(10);
            }
            else
                ai.V00(0);
        }
        break;
    case 0x87:
        if (event == 3)
        {
            ai.m_reactionTarget->Intelligence().DispatchActorEvent(ai.m_npcActor, 0x28);
            ai.V10(3, 0x88);
        }
        else if (event == 7)
        {
            if (ai.m_reactionTarget->CurrentAIState() == 0x89)
            {
                FUN_004450a0(ai.m_npcActor);
                ai.Unk00416710(20);
            }
            else
                ai.V00(0);
        }
        break;
    case 0x88:
        if (event == 0x3e)
        {
            ai.Unk00418c40(0x14, 0x100);
            ai.V10(3, 0xf5);
        }
        break;
    case 0x89:
        if (event == 0x28 && ai.m_reactionTarget == data.actors[0])
        {
            FaceStimulusActor(ai, ai.m_reactionTarget);
            ai.Unk00418c40(0x46, 0x100);
            ai.V10(3, 0x8a);
        }
        else if (event == 7)
        {
            int state = ai.m_reactionTarget->CurrentAIState();
            if (state >= 0x85 && state <= 0x87)
            {
                FaceStimulusActor(ai, ai.m_reactionTarget);
                ai.SetReactionState(0);
                ai.Unk00416710(20);
            }
            else
                ai.V00(0);
        }
        break;
    case 0x8c:
        if (event == 7)
        {
            ai.V10(3, 0x8d);
            ai.FUN_00412cf0(ai.m_reactionPosition, 50, 1);
        }
        break;
    case 0x8d:
        if (event == 3)
            SeekArea(ai.m_reactionPosition, 300, 0, 0x29a);
        break;
    case 0x98:
        if (event == 5 || event == 7)
        {
            ai.V10(4, 0x99);
            RHOrder *order = static_cast<RHElementActor *>(ai.m_80)->m_134;
            if (!order || order->m_24 != 10)
            {
                bool outsideCombat = ai.m_0c < 3 || ai.m_0c > 4;
                if (ai.FUN_0041a060(ai.m_80) < 30.0f)
                {
                    ai.Unk00416710(1);
                    break;
                }
                if (outsideCombat)
                {
                    FUN_00438620(30);
                    break;
                }
            }
            ai.Unk00416710(10);
        }
        break;
    case 0x99: case 0x9a:
        if (event == 7 || (substate == 0x9a && event == 3))
        {
            if (substate == 0x9a)
                ai.FUN_0041a3e0();
            else if (ai.m_npcActor->m_50->m_88 == 0x13 && ai.m_npcActor->m_bow)
            {
                FUN_00430020();
                ai.V10(4, 0xd4);
                RHSequenceManager::Instance()->Unk0058a940("", 0, new RHUnk00584d60(1, 0x1f, ai.m_npcActor));
                break;
            }
            reinterpret_cast<RHUnk0048a970 *>(this)->Unk((int)ai.m_80);
            BattleDecisions();
        }
        break;
    case 0x9b: case 0x9c: case 0x9d:
        if (event == 3 || event == 7)
            FUN_0042ef80(event == 3);
        break;
    case 0x9e:
        if (event == 5)
        {
            ai.V10(4, 0x9f);
            ai.V04(1);
        }
        break;
    case 0x9f:
        if (event == 5)
            ai.Unk00416710(10);
        else if (event == 7)
            BattleDecisions();
        break;
    case 0xa0:
        if (event == 3 || event == 5 || event == 7)
        {
            ai.SetReactionState(0);
            ReconsiderSwordfight(false);
            if (ai.m_14 == 0xa0)
                ai.Unk00418c40(8, 0);
        }
        break;
    case 0xa1: case 0xa2:
        if (event == 7 || (event == 5 && substate == 0xa1))
        {
            if (substate == 0xa2 && ai.m_npcActor->m_144 == 10)
                RHSequenceManager::Instance()->Unk0058a940("", 0, new RHUnk00584d60(1, 0x36, ai.m_npcActor));
            ai.V10(4, 0xa0);
            ai.Unk00416710(20);
        }
        break;
    case 0xa3: case 0xad:
        if (event == 3 && substate == 0xad)
        {
            ai.V10(4, 0xa0);
            ai.Unk00416710(20);
            ReconsiderSwordfight(false);
        }
        else if (event == 7)
        {
            if (ai.m_npcActor->m_144 >= 7 && ai.m_npcActor->m_144 <= 11)
            {
                if (ai.m_npcActor->FUN_0046bd20() != 0x33)
                    FUN_0042ff90();
                ai.Unk00416710(3);
            }
            else
                FUN_00430300(0);
        }
        break;
    case 0xa4:
        if (event == 7 || event == 0x28)
        {
            if (event == 7)
            {
                unsigned short count = ai.m_100.size();
                for (unsigned short i = 0; i < count; ++i)
                {
                    ai.m_100.GoTo(i);
                    RHElementActorNPC *actor = static_cast<RHElementActorNPC *>(*ai.m_100.Current());
                    if (actor->m_kind5 == 0x14 && actor != ai.m_npcActor && actor->CurrentAIState() == 0xa4)
                        actor->Intelligence().DispatchActorEvent(ai.m_npcActor, 0x28);
                }
            }
            FUN_00430020();
            ai.SetReactionState(0);
            ai.V10(4, 0xa5);
            ai.Unk00416710(20);
        }
        break;
    case 0xa5: case 0xf9:
        if (event == 7)
            BattleDecisions();
        break;
    case 0xa6:
        if (event == 7)
        {
            ai.m_npcActor->m_50->SetHeading(FUN_0040ec20(ai.FUN_004165e0(ai.m_80, true),
                ai.FUN_004165e0(ai.m_actor, true)).FUN_005fcc50(0.57357645f));
            ai.FUN_0041a3e0();
            RHUnk005866a0 *action = new RHUnk005866a0(1, 0x32, ai.m_npcActor);
            action->Unk00586ed0(0x21, 0);
            action->Unk00586ed0(0x18, 0);
            action->Unk00586e00(0x22, false);
            RHSequenceManager::Instance()->Unk0058a940("", 0, action);
            ai.V10(4, 0xa7);
            ai.SetReactionState(0);
            ai.Unk00416710(50);
        }
        break;
    case 0xa7:
        if (event == 7)
            ReconsiderSwordfightObservation();
        break;
    case 0xa8:
        if (event == 3)
            ReconsiderSwordfightObservation();
        break;
    case 0xac:
        if (event == 3)
        {
            unsigned short range = ai.m_npcActor->RHElementActorHuman::m_25c->GetRange(1);
            if (ai.FUN_0041a010(ai.m_80) >= (unsigned)(range + 10) * (range + 10))
            {
                ai.FUN_00412cf0(ai.FUN_004165e0(ai.m_80, true), range, 1);
                if (!ai.m_16c[1])
                    break;
                ai.m_16c[1] = 0;
            }
            ai.V10(4, 0xa0);
            ai.Unk00416710(20);
            ai.m_npcActor->FUN_0047d920(static_cast<RHElementActorHuman *>(ai.m_80));
        }
        break;
    case 0xaf:
        if (event == 5)
        {
            ai.Unk00418c40(10, 0);
            FUN_00430300(0);
        }
        break;
    case 0xb0:
        if (event == 5)
            FUN_00430020();
        else if (event == 0x28)
            ai.FUN_0041a3e0();
        else
            break;
        BattleDecisions();
        break;
    case 0xb1:
        if (event == 5)
        {
            ai.V10(4, 0xb2);
            ai.Unk00416710((110 - ai.m_npcActor->GetShootingAbility()) / 2);
        }
        break;
    case 0xb2:
        if (event == 7)
        {
            ai.SetReactionState(0);
            if (!M(bool, 0x350) && FUN_00445510(ai.FUN_004165e0(ai.m_actor, true), ai.m_80))
            {
                M(bool, 0x285) = false;
                BattleDecisions();
            }
            else
            {
                ai.V10(4, 0xb0);
                FUN_00445180(ai.m_80);
            }
        }
        break;
    case 0xb3:
        if (event == 7)
        {
            if (ai.m_npcActor->m_50->m_88 == 0x13)
                FUN_00430020();
            else
                ai.FUN_0041a3e0();
            BattleDecisions();
        }
        break;
    case 0xb4:
        if (event == 5)
        {
            ai.V10(4, 0xb3);
            ai.Unk00416710(50);
        }
        break;
    case 0xb5:
        if (event == 3)
        {
            ai.V10(4, 0xb6);
            if (ai.m_80)
                ai.FUN_00412d60(ai.FUN_004165e0(ai.m_80, true), (short)RHMalignityActorHeight(ai.m_80), 1);
            else
                ai.FUN_00412d60(ai.m_reactionPosition, 1, 0);
        }
        break;
    case 0xb6:
        if (event == 5)
        {
            if (ai.m_80 && ai.m_npcActor->IsDetecting180Degrees(static_cast<RHElementActorHuman *>(ai.m_80)))
            {
                RHElementActorHuman *target = static_cast<RHElementActorHuman *>(ai.m_80);
                if (m_targets.Find(target) == -1)
                    m_targets.InsertLast(target);
                BattleDecisions();
            }
            else
                FUN_00430300(0);
        }
        break;
    case 0xb7:
        if (event == 7)
        {
            if (ai.m_npcActor->m_144 != 12 && ai.m_npcActor->m_144 != 13)
            {
                StartPhalanxAction(ai);
                ai.Unk00416710(20);
            }
            else if (m_33c || m_340)
            {
                ai.V10(4, 0xbb);
                ai.m_npcActor->FUN_00487aa0(ai.m_80);
                ai.Unk00416710(5);
            }
            else if (m_protectedArcher)
            {
                FaceCombatTarget(*this);
                ai.m_npcActor->UpdateShield();
                ai.Unk00416710(30);
            }
            else
            {
                if (!ai.m_80)
                    ai.m_80 = static_cast<RHElement *>(FUN_0043d780(4));
                if (!ai.m_80 || static_cast<RHElementActorHuman *>(ai.m_80)->m_144 < 4 ||
                    static_cast<RHElementActorHuman *>(ai.m_80)->m_144 > 6)
                    FUN_00430300(0);
                else if (rand() & 3)
                    ai.Unk00416710(10);
                else
                {
                    ai.V10(4, 0xb8);
                    RHSequenceManager::Instance()->Unk0058a940("", 0, new RHUnk00584d60(1, 0x6b, ai.m_npcActor));
                }
            }
        }
        break;
    case 0xb8:
        if (event == 5)
        {
            ai.FUN_00412cf0(ai.FUN_004165e0(ai.m_80, true), 75, 1);
            ai.Unk00416710(10);
        }
        else if (event == 7 && !FUN_00447070(false))
            FUN_00430300(1);
        break;
    case 0xb9:
        if (event == 3)
            FaceStimulusActor(ai, ai.m_80);
        else if (event == 5)
        {
            ai.Unk00416710(5);
            ai.m_npcActor->FUN_00487aa0(ai.m_80);
        }
        else if (event == 7)
        {
            FUN_00430020();
            BattleDecisions();
        }
        break;
    case 0xbb:
        if (event == 0x26)
        {
            m_formationHeading = m_selectedHeading;
            ai.m_reactionPosition = m_selectedPosition;
            ai.V10(4, 0xbc);
            ai.Unk00412240(reinterpret_cast<const RHUnk00571160Position &>(ai.m_reactionPosition), 1, 1.0f);
            if (m_protectedArcher && m_protectedArcher->CurrentAIState() >= 0xb0 && m_protectedArcher->CurrentAIState() <= 0xb2)
                m_protectedArcher->VirtualBase().DispatchWorldEvent(0x28);
        }
        else if (event == 7)
        {
            if (ai.m_npcActor->m_144 != 12 && ai.m_npcActor->m_144 != 13 && ai.m_80)
            {
                StartPhalanxAction(ai);
                ai.Unk00416710(20);
            }
            else if (!ReconsiderPhalanx())
            {
                if (!ai.m_80)
                    FUN_00430300(0);
                else
                {
                    FaceCombatTarget(*this);
                    ai.m_npcActor->UpdateShield();
                    ai.Unk00416710(20);
                }
            }
        }
        break;
    case 0xbc:
        if (event == 3)
            ai.Unk00412f70(m_formationHeading, 0);
        else if (event == 5)
        {
            if (m_33c && m_33c->m_kind5 == 0x14)
                ai.m_80 = static_cast<RHElementActorNPC *>(m_33c)->RHArtificialIntelligence::m_80;
            else if (m_340 && m_340->m_kind5 == 0x14)
                ai.m_80 = static_cast<RHElementActorNPC *>(m_340)->RHArtificialIntelligence::m_80;
            else
                ai.m_80 = static_cast<RHElement *>(FUN_0043d780(0));
            if (ai.m_80)
            {
                ai.V10(4, 0xbb);
                StartPhalanxAction(ai);
                ai.m_npcActor->FUN_00487aa0(ai.m_80);
                ai.Unk00416710(20);
            }
            else
                BattleDecisions();
        }
        break;
    case 0xbd:
        if (event == 5)
        {
            ai.V10(4, 0xbe);
            RHMalignityField<bool>(&ai, 0x172) = true;
            ai.Unk00416710(20);
        }
        break;
    case 0xbe:
        if (event == 7)
        {
            FUN_00430020();
            if (!m_targets.empty())
                BattleDecisions();
            else
                SeekArea(ai.m_reactionPosition, 300, 2, 0x29a);
        }
        break;
    case 0xbf:
        if (event == 7)
        {
            FUN_00430020();
            ai.SetReactionState(0);
            ai.V10(4, 0xc0);
            if (rand() & 15)
                ai.Unk00416710(20);
            else
                ai.V04(2);
        }
        break;
    case 0xc0:
        if (event == 5)
        {
            ai.m_npcActor->FUN_00487aa0(ai.m_80);
            ai.Unk00416710(5);
        }
        else if (event == 7)
        {
            BattleDecisions();
            switch (ai.m_14)
            {
            case 0x9b: case 0x9c: case 0x9d: case 0xa0: case 0xa1:
            case 0xa2: case 0xac: case 0xad: case 0xec:
                ai.Unk00418c40(ai.m_npcActor->IsVIP() ? 0x6b : 0x38, 0);
            }
        }
        break;
    case 0xc1:
        if (event == 3)
        {
            ai.V10(4, 0xc2);
            ai.FUN_00412d60(ai.m_reactionPosition, -1, 0);
        }
        break;
    case 0xc2: case 0xc3: case 0xe7:
        if (event == (substate == 0xc3 ? 3 : 5))
        {
            if ((substate != 0xe7 || ai.m_80) && ai.m_npcActor->IsDetecting180Degrees(static_cast<RHElementActorHuman *>(ai.m_80)))
                BattleDecisions();
            else
                FUN_00430300(0);
        }
        break;
    case 0xc4:
        if (event == 5)
        {
            FUN_0044a2d0(ai.m_reactionPosition);
            BattleDecisions();
        }
        break;
    case 0xc5: case 0xce:
        if (event == 7)
            FUN_00430300(0);
        break;
    case 0xc7:
        if (event == 3)
        {
            ai.V10(4, 0xc8);
            ai.Unk00412f70(RHMalignityField<unsigned short>(M(void *, 0x278), 0x16), 0);
        }
        break;
    case 0xc8:
        if (event == 5)
        {
            if (RHMalignityActorHeight(ai.m_actor) >= M(unsigned short, 0x286) + 50)
            {
                M(bool, 0x285) = true;
                BattleDecisions();
            }
            else
                FUN_00430300(0);
        }
        break;
    case 0xcb:
        if (event == 7)
        {
            ai.V10(4, 0xcc);
            ai.Unk00412240(reinterpret_cast<const RHUnk00571160Position &>(ai.m_reactionPosition), 1, 1.0f);
        }
        break;
    case 0xcc:
        if (event == 3)
        {
            ai.V10(4, 0xcd);
            ai.Unk00412f70(M(unsigned short, 0x14c), 0);
        }
        break;
    case 0xcd:
        if (event == 5)
        {
            if (ai.m_80)
                FUN_0042fe00();
            else
            {
                ai.V10(4, 0xce);
                ai.Unk00416710(150);
            }
        }
        break;
    case 0xcf:
        if (event == 3)
        {
            ai.V10(2, 0x1e);
            ai.Unk00416710(30);
        }
        break;
    case 0xd0:
        if (event == 3)
            FUN_00430300(0);
        else if (event == 0x34 && !FUN_0044b940())
        {
            ai.V10(4, 0x9b);
            FUN_0042ef80(1);
        }
        break;
    case 0xd1:
        if (event == 3)
        {
            ai.V10(4, 0xd2);
            RHMalignityPosition position;
            if (FUN_0044c850(position))
                ai.Unk00412240(reinterpret_cast<const RHUnk00571160Position &>(position), 1, 1.0f);
            else
                ai.DispatchWorldEvent(3);
        }
        break;
    case 0xd2:
        if (event == 3)
        {
            ai.FUN_00412d60(ai.m_reactionPosition, -1, 0);
            ai.V10(4, 0xd3);
        }
        break;
    case 0xd3:
        if (event == 5)
            FUN_0044ca90();
        break;
    case 0xd4:
        if (event == 5)
        {
            reinterpret_cast<RHUnk0048a970 *>(this)->Unk((int)ai.m_80);
            BattleDecisions();
        }
        break;
    case 0xd6:
        if (event == 5)
            ai.Unk00412f70((RHMalignityHeading(ai.m_actor) + 3) & 15, 0);
        break;
    case 0xdc: case 0xdd: case 0xde: case 0xe0:
        if (substate == 0xe0 && (event == 3 || event == 4) && !ai.m_fc)
            m_2a4 = 0;
        ai.HandleWaypointStimulus(stimulus);
        break;
    case 0xdf:
        if (event == 3)
        {
            ((RHMalignityActorCalls *)ai.m_actor)->Vec(1, 20);
            SeekArea(ai.m_reactionPosition, 300, 2, 0x29a);
        }
        break;
    case 0xe5:
        if (event == 3 && !AlertSoldiers(ai.m_reactionPosition, m_reactionFlags))
        {
            ai.V10(6, 0xdd);
            ai.DispatchWorldEvent(3);
        }
        break;
    case 0xe6:
        if (event == 3)
        {
            ai.V10(6, 0xe7);
            ai.FUN_00412d60(ai.m_reactionPosition, 1, 0);
        }
        break;
    case 0xe8:
        if (event == 3)
        {
            const RHMalignityPosition &destination = reinterpret_cast<const RHMalignityPosition &>(ai.m_378);
            if (FUN_0040ec20(ai.FUN_004165e0(ai.m_actor, true), destination).FUN_005fc700(1.0f) < 10.0f)
            {
                ai.V10(6, 0xe9);
                RHSequenceElementMovement *move = new RHSequenceElementMovement(1, 0x14, ai.m_npcActor, 10,
                    RHMalignityField<SBGeoPoint2D>(ai.m_1d0, 0x18), 0, 0.0f, 2UL);
                RHSequenceManager::Instance()->Unk0058a940("", 0, move);
                break;
            }
        }
        else if (event == 7)
        {
            if (ai.m_npcActor->m_144 == 3 || !ai.m_378.area)
            {
                ai.Unk00416710(30);
                break;
            }
            ai.FUN_0041a3e0();
        }
        else
            break;
        ai.Unk00412240(ai.m_378, 1, 1.0f);
        ai.Unk00416710(30);
        break;
    case 0xe9:
        if (event == 3)
        {
            ai.NonScriptLockAI(4);
            ai.m_npcActor->RHElement::m_12 = 0;
        }
        break;
    case 0xec:
        if (event == 3)
        {
            ai.V10(4, 0xa0);
            ai.Unk00416710(20);
        }
        break;
    case 0xed:
        if (event == 7)
        {
            g_unk0x6c10e8->RemoveUnconsciousStarsIf(ai.m_npcActor);
            FUN_004457c0(ai.m_reactionPosition);
        }
        break;
    case 0xf0:
        if (event == 3)
            ai.V00(0);
        break;
    case 0xf1:
        if (event == 3)
        {
            ai.V10(2, 0xf2);
            ai.FUN_0041a3e0();
            RHSequenceManager::Instance()->Unk0058a940("", 0, new RHUnk00585ea0(1, 0x4b, ai.m_npcActor, (void *)ai.m_88));
        }
        break;
    case 0xf2:
        if (event == 5)
            FUN_00446d20();
        break;
    case 0xf3:
        if (event == 7)
        {
            int other = ai.m_reactionTarget->CurrentAIState();
            if (other == 0xf1 || other == 0xf2)
                ai.Unk00416710(10);
            else
                ai.V00(0);
        }
        break;
    case 0xf4:
        if (event == 5)
            FUN_0042fe00();
        break;
    case 0xf5:
        if (event == 0x3b)
            ai.m_reactionTarget->Intelligence().DispatchWorldEvent(0x3e);
        else if (event == 0x3f)
            ai.V00(0);
        break;
    case 0xf6:
        if (event == 3)
        {
            FaceStimulusActor(ai, ai.m_80);
            ai.m_npcActor->FUN_00487aa0(ai.m_80);
            ai.V10(4, 0xf7);
            ai.Unk00416710(1);
        }
        else if (event == 7)
            FUN_0042ef80(0);
        break;
    case 0xf7:
        if (event == 7)
        {
            RHSector *sector = static_cast<RHSector *>(ai.m_80->m_50->m_dc);
            if (sector->m_30 & 0x200)
            {
                FaceStimulusActor(ai, ai.m_80);
                ai.m_npcActor->FUN_00487aa0(ai.m_80);
                ai.Unk00416710(20);
            }
            else
                FUN_0042ef80(0);
        }
        break;
    case 0xfb:
        if (event == 7)
        {
            if (ai.m_npcActor->IsDetecting180Degrees(static_cast<RHElementActorHuman *>(ai.m_80)))
            {
                ai.FUN_00412d60(ai.FUN_004165e0(ai.m_80, true), -1, 0);
                ai.Unk00416710(30);
            }
            else
                SeekArea(ai.FUN_004165e0(ai.m_actor, true), 300, 0, 0x29a);
        }
        break;
    case 0xfc:
        if (event == 7)
            StartPatrolWait(*this);
        break;
    case 0xfd:
        if (event == 7)
        {
            switch (m_soldierProfile->m_58)
            {
            case 0:
                if (FUN_00438cb0(10, false))
                    SeekArea(ai.m_reactionPosition, 300, 10, 0x29a);
                else if (!FUN_0043c960(ai.m_reactionPosition, 0))
                    SeekArea(ai.m_reactionPosition, 300, 2, 0x29a);
                break;
            case 1:
                if (FUN_00438cb0(11, false))
                    SeekArea(ai.m_reactionPosition, 0, 10, 0x29a);
                else if (!AlertSoldiers(ai.m_reactionPosition, 0))
                    ai.V00(0);
                break;
            case 2:
                SeekArea(ai.m_reactionPosition, 300, 2, 0x29a);
                break;
            }
        }
        break;
    case 0x58: case 0x5a: case 0x6e:
        HandleSoldierRecruitmentEvent(*this, substate, stimulus);
        break;
    }
    return false;
}

template<> __forceinline void SBList<RHMalignityPosition>::GoTo(int index)
{
    reinterpret_cast<RHProfileListCursor *>(this)->GoTo(index);
}

static inline void SetDoorwayFormationStep(const RHUnk0051aa00 &gate, RHUnk005fc3b0 &direction, RHUnk005fc3b0 &step)
{
    step.FUN_005fc430(direction.FUN_005fc430(gate.m_18.Unk005fc110(gate.m_94)));
    step.FUN_005fc7c0(0.57357645f);
    step.FUN_005fc4d0(30.0f);
}

// STUB: GAME 0x0043b1b0
bool RHArtificialMalignity::AlertSoldiers(RHMalignityPosition position, unsigned short flags)
{
    SBGeoPoint2D leaderPoint;
    RHMalignityStimulus stimulus;
    RHUnk005fc3b0 direction, step;
    SBList<RHMalignityPosition> positions;
    int team = m_npcActor->DetectionCamp();
    RHMalignityPosition origin = FUN_004165e0(m_actor, true);
    m_reactionPosition = position;
    m_reactionFlags = flags;
    if (flags & 0x80)
    {
        VirtualBase().V10(3, 0x63);
        SetReactionState(3);
        Unk00416710(30);
        return true;
    }

    m_npcActor->FUN_00487aa0(0);
    m_reactionAction = 8;
    RHArtificialIntelligenceCachedList<void *> &recruits = m_124;
    recruits.clear();
    recruits.dirty = true;
    m_148.clear();
    m_148.dirty = true;
    m_100.clear();
    m_100.dirty = true;
    stimulus.m_actor = m_npcActor;
    stimulus.m_type = 3;
    stimulus.m_20 = 0x22;
    unsigned short accepted = 0;
    unsigned short count = g_pEngine->m_teamSoldiers[team].size();
    for (unsigned short i = 0; i < count; ++i)
    {
        RHElementActorSoldier *soldier = g_pEngine->m_teamSoldiers[team][i];
        if (soldier->m_soldierProfile->m_58 != 0 || !soldier->IsAbleToHelp())
            continue;
        RHArtificialIntelligence &other = *static_cast<RHElementActorNPC *>(soldier);
        if (soldier->FUN_00438cb0(1, false) && other.m_2b0 != m_npcActor)
            continue;
        if (!FUN_0044dc80(soldier) ||
            !(FUN_0040ec20(FUN_004165e0(soldier, true), origin).FUN_005fc700(1.0f) < g_unk0x00677564) ||
            !(FUN_0040ec20(FUN_004165e0(soldier, true), origin).Unk005fc6d0(1.0f) < 250000.0f) ||
            recruits.size() >= 20)
            continue;

        other.m_cc = reinterpret_cast<unsigned long>(m_npcActor);
        other.m_ca[0] = m_npcActor == other.m_npcActor;
        if (!other.V24(&stimulus))
            continue;
        float distance = FUN_0041a010(soldier);
        RHMalignityField<float>(soldier, 0x204) = distance;
        unsigned short rank = 0;
        for (; rank < accepted; ++rank)
        {
            recruits.GoTo(rank);
            if (RHMalignityField<float>(*recruits.Current(), 0x204) <= distance)
                break;
        }
        if (reinterpret_cast<RHSectorActorList &>(recruits).FindValue(soldier) == -1)
        {
            if (rank == recruits.size())
                recruits.push_back(soldier);
            else
            {
                recruits.GoTo(rank);
                recruits.insert(recruits.Current(), soldier);
            }
            recruits.dirty = true;
        }
        ++accepted;
        soldier->FUN_004439a0(reinterpret_cast<RHUnk004439a0Record *>(&m_26c), 6);
        if (!FormationBuilding(m_npcActor))
            direction.FUN_005fc1e0(FUN_0040cc20(soldier).Unk005fc110(FUN_0040cc20(m_actor)).GetNormalized(1.0f));
    }

    if (FormationBuilding(m_npcActor))
    {
        RHUnk0051aa00 *gate = static_cast<RHUnk0051aa00 *>(m_1d0);
        if (!gate)
            return false;
        SetDoorwayFormationStep(*gate, direction, step);
    }
    unsigned short heading;
    bool placed = false;
    RHMalignityPosition leaderPosition;
    if (!FormationBuilding(m_npcActor))
    {
        unsigned short first = direction.FUN_005fcc50(0.57357645f);
        count = (unsigned short)recruits.size();
        for (heading = first; heading < first + 16 && !placed; ++heading)
            placed = CanPutSoldiersInThisDirection(FUN_0040cbf0(origin), heading & 15, count, positions);
    }
    else
    {
        RHUnk0051aa00 *gate = static_cast<RHUnk0051aa00 *>(m_1d0);
        SetDoorwayFormationStep(*gate, direction, step);
        unsigned short first = direction.FUN_005fcc50(0.57357645f);
        leaderPoint = gate->m_18;
        count = (unsigned short)recruits.size();
        for (unsigned short advance = 0; advance < 10 && !placed; ++advance)
        {
            if (advance && !g_unk0x6c0a9c->Unk004f9170(gate->m_18, leaderPoint, gate->m_14, &m_npcActor->m_50->Box()))
                break;
            for (heading = first; heading < first + 16 && !placed; ++heading)
                placed = CanPutSoldiersInThisDirection(leaderPoint, heading & 15, count, positions);
            leaderPoint.FUN_005fc1e0(step);
        }
        leaderPosition.x = leaderPoint.m_x;
        leaderPosition.y = leaderPoint.m_y;
        leaderPosition.area = gate->m_0c;
        leaderPosition.layer = gate->m_14;
    }
    if (placed)
    {
        heading = (heading - 1) ^ 8;
        for (unsigned short j = 0; j < count; ++j)
        {
            recruits.GoTo(j);
            RHElementActorSoldier *soldier = static_cast<RHElementActorSoldier *>(*recruits.Current());
            unsigned short nearest = 0;
            if (!FormationBuilding(m_npcActor))
            {
                float best = 4294967296.0f;
                for (unsigned short k = 0; k < count - j; ++k)
                {
                    float distance = FUN_0040ec20(FUN_004165e0(soldier, true), positions.At(k)).Unk005fc6d0(0.57357645f);
                    if (distance < best)
                    {
                        best = distance;
                        nearest = k;
                    }
                }
            }
            soldier->m_selectedPosition = positions.At(nearest);
            soldier->m_selectedHeading = heading;
            soldier->m_hasSelectedPosition = true;
            positions.GoTo(nearest);
            positions.erase(positions.m_current);
            positions.m_dirty = true;
        }
    }
    if (recruits.empty())
        return false;
    if (!FormationBuilding(m_npcActor))
    {
        RHSequence *sequence = new RHSequence;
        FUN_0041a3e0();
        RHUnk005866a0 *turn = new RHUnk005866a0(1, 0x1a, m_actor);
        turn->Unk00586ed0(0, heading ^ 8);
        turn->AppendToSequence(sequence);
        (new RHUnk00584d60(2, 0x8c, m_actor))->AppendToSequence(sequence);
        RHSequenceManager::Instance()->Launch("", 0, sequence);
        Unk00418c40(0x43, 0);
        reinterpret_cast<RHScriptBatchCalls *>(&VirtualBase())->Unk00419fd0(3, 20);
    }
    else if (placed)
    {
        m_selectedPosition = leaderPosition;
        m_selectedHeading = heading ^ 8;
        VirtualBase().V10(3, 0x65);
        Unk00416710(50);
        return true;
    }
    VirtualBase().V10(3, 0x64);
    Unk00416710(20);
    return true;
}

static inline void SelectBattleTarget(RHArtificialMalignity &ai, unsigned short flags)
{
    ai.m_80 = static_cast<RHElement *>(ai.FUN_0043d780(flags));
}

// STUB: GAME 0x004303e0
void RHArtificialMalignity::BattleDecisions()
{
    enum
    {
        Retreat = 3, Fight = 4, Observe = 5, Reserve = 6, AlertNearbySoldiers = 7,
        RunAndAlert = 8, Menace = 9, Shoot = 10, ArcherStepBack = 11, LookForHelp = 12,
        CoverBehindShieldBearer = 14, TooProudToAttack = 15, TowerGuardAlert = 16,
        TowerGuardObserve = 17, ArcherObserve = 18, RunToArcheryPoint = 19,
        RunForNewArrows = 20, LastReserve = 21
    };
    SBList<RHElementActorHuman *> unconscious;
    int previousState = m_14;
    m_npcActor->FUN_00487aa0(0);
    int team = m_npcActor->DetectionCamp();
    m_npcActor->DetectionCamp();
    unsigned short originalCount = (unsigned short)m_targets.size();
    for (unsigned short i = 0; i < originalCount; ++i)
    {
        m_targets.GoTo(i);
        RHMalignityField<unsigned short>(*m_targets.m_current, 0x200) = 0;
    }
    SelectBattleTarget(*this, 0);
    unsigned ownDistance = 0;
    if (m_80)
        ownDistance = (unsigned)FUN_0041a010(m_80);

    SBListUnique<RHElementActorHuman *> &allies = reinterpret_cast<SBListUnique<RHElementActorHuman *> &>(m_100);
    allies.RemoveAll();
    AddCombatActor(allies, m_npcActor);
    unsigned short lowerCompanyCount = 0;
    unsigned short engagedCount = 0;
    bool hasLowerSkill = false;
    bool hasSoldier = false;
    bool seekingOfficer = false;
    unsigned short teamCount = g_pEngine->m_teamHumans[team].size();
    for (unsigned short j = 0; j < teamCount; ++j)
    {
        RHElementActorHuman *ally = g_pEngine->m_teamHumans[team][j];
        if (ally == m_npcActor || !ally->IsAbleToFight() || !m_npcActor->FUN_0048a130(ally))
            continue;
        if (ally->m_elementType == 0xc)
        {
            AddCombatActor(allies, ally);
            if (m_company != 0)
                ++lowerCompanyCount;
            continue;
        }
        RHElementActorSoldier *soldier = static_cast<RHElementActorSoldier *>(ally);
        RHArtificialIntelligence &other = *static_cast<RHElementActorNPC *>(soldier);
        if (other.m_0c < 1 || other.m_0c > 4)
            continue;
        AddCombatActor(allies, ally);
        if (soldier->Company() < m_company && (m_14 == 0x99 || other.m_0c == 4))
            ++lowerCompanyCount;
        if (!hasLowerSkill && (unsigned short)soldier->m_soldierProfile->m_38 < (unsigned short)m_soldierProfile->m_38)
            hasLowerSkill = true;
        if (!soldier->m_soldierProfile->m_58)
            hasSoldier = true;
        if (other.m_14 == 0x79)
            seekingOfficer = true;
        if (other.m_0c != 4 || !other.m_80)
            continue;
        RHElementActorHuman *opponent = static_cast<RHElementActorHuman *>(other.m_80);
        if (reinterpret_cast<RHSectorActorList &>(m_targets).FindValue(opponent) == -1)
            m_targets.InsertLast(opponent);
        switch (other.m_14)
        {
        case 0x9b: case 0x9c: case 0x9d: case 0xa0: case 0xa1:
        case 0xa2: case 0xac: case 0xad: case 0xec:
            ++RHMalignityField<unsigned short>(opponent, 0x200);
            ++engagedCount;
            break;
        default:
            if (m_80 && FUN_0040ec20(FUN_004165e0(soldier, true), FUN_004165e0(m_80, true)).Unk005fc6d0(1.0f) < ownDistance)
                ++engagedCount;
        }
    }

    unsigned nearest = 0xffffffff;
    bool hasPlayerTarget = false;
    unsigned short targetCount = (unsigned short)m_targets.size();
    for (unsigned short k = 0; k < targetCount; ++k)
    {
        m_targets.GoTo(k);
        RHElementActorHuman *target = static_cast<RHElementActorHuman *>(*m_targets.m_current);
        bool friendly = FUN_00419e10(target);
        if (!friendly && target->IsAbleToFight())
        {
            unsigned distance = (unsigned)FUN_0041a010(target);
            if (distance < nearest)
                nearest = distance;
            if (target->m_260.count && !RHMalignityField<unsigned short>(target, 0x200))
                RHMalignityField<unsigned short>(target, 0x200) = 1;
            if (target->m_elementType == 0xc)
                hasPlayerTarget = true;
            continue;
        }
        if (!friendly && k < originalCount)
            --originalCount;
        m_targets.GoTo(k);
        m_targets.erase(m_targets.m_current);
        m_targets.m_dirty = true;
        --targetCount;
        --k;
        if (!friendly && !target->IsDead() && target->m_1ce && !target->m_254)
            unconscious.InsertLast(target);
    }

    if (!originalCount)
    {
        if (M(bool, 0x351))
            VirtualBase().V00(0);
        else if (M(void *, 0x278))
        {
            bool high = RHMalignityActorHeight(m_npcActor) >= M(unsigned short, 0x286) + 50;
            RHSequenceManager::Instance()->Unk0058a940("", 0, new RHUnk00584d60(1, high ? 0x1f : 0x1d, m_actor));
            VirtualBase().V10(4, high ? 0xca : 0xc9);
            Unk00416710(1000);
        }
        else if (M(bool, 0x285) && m_npcActor->m_bow && m_npcActor->m_50->m_88 == 0x13)
        {
            VirtualBase().V10(4, 0xd5);
            Unk00416710(500);
        }
        else if (targetCount)
        {
            m_targets.GoTo(0);
            m_reactionPosition = FUN_004165e0(*m_targets.m_current, true);
            SeekArea(m_reactionPosition, 300, 2, 0x29a);
        }
        else if (M(bool, 9) && M(RHElement *, 4)->m_elementType == 0xc && FUN_00438cb0(2, false))
        {
            Unk00418c40(4, 0);
            RHElementActorHuman *last = M(RHElementActorHuman *, 4);
            if (last && last->ElementTypeBits() == 4)
                last->FUN_00485a40(&m_reactionPosition, M(unsigned short, 0xa));
            SeekArea(m_reactionPosition, 300, 0x102, M(unsigned short, 0xa));
        }
        else if (unconscious.empty() || (!m_npcActor->DetectionCamp() && g_pEngine->m_4aa8 && !m_npcActor->IsRider()))
            FUN_00441f20();
        else
        {
            int count = unconscious.size();
            for (int u = 0; u < count; ++u)
            {
                RHElementActorHuman *target = unconscious.At(u);
                if (m_targets.Find(target) == -1)
                    m_targets.InsertLast(target);
            }
            m_targets.m_dirty = true;
            SelectBattleTarget(*this, 0);
            if (m_80)
            {
                VirtualBase().V10(4, 0xae);
                FUN_00412cf0(FUN_004165e0(m_80, true), 20, 1);
            }
            else
                VirtualBase().V00(0);
        }
        return;
    }

    RHElementActorSoldier *guard = 0;
    int decision = m_forcedBattleDecision;
    if (decision)
    {
        switch (decision)
        {
        case Retreat: case Fight: case Observe: case Reserve: case Menace: case Shoot:
        case ArcherStepBack: case LookForHelp: case TooProudToAttack:
        case TowerGuardAlert: case TowerGuardObserve: case ArcherObserve:
            break;
        default:
            return;
        }
    }
    else
    {
        decision = FUN_00432d30();
        if (M(bool, 0x351))
            decision = Observe;
        else if (decision != 1)
        {
            if (m_npcActor->m_bow && !m_npcActor->GetAmmoAmount((RHaction)1))
                decision = RunForNewArrows;
            else
            {
                bool canAlert = !m_171[1] && hasPlayerTarget && !m_24;
                switch (m_soldierProfile->m_58)
                {
                case 0: decision = canAlert ? LookForHelp : Retreat; break;
                case 1: decision = canAlert ? RunAndAlert : Retreat; break;
                case 2: decision = Retreat; break;
                }
            }
        }
        else if (m_npcActor->m_bow && !m_24)
        {
            if (M(bool, 0x350))
                decision = m_171[1] ? Shoot : TowerGuardAlert;
            else if (FUN_00445510(FUN_004165e0(m_actor, true), m_80))
                decision = ArcherStepBack;
            else if (m_shieldBearer && !m_24)
            {
                RHUnk005fc3b0 spacing, delta;
                RHMalignityPosition position;
                unsigned short heading;
                m_shieldBearer->FUN_00447da0(position, heading);
                spacing.Unk005fcd40(heading, 0.57357645f);
                spacing.FUN_005fc4d0(30.0f);
                delta.FUN_005fc430(FUN_0040ec20(position, FUN_004165e0(m_actor, true)));
                bool inCover = SBGeoPoint2D(delta).Unk005fc110(SBGeoPoint2D(spacing)).FUN_005fc700(1.0f) < 25.0f;
                if (inCover)
                    decision = Shoot;
                else
                {
                    guard = m_shieldBearer;
                    decision = CoverBehindShieldBearer;
                }
            }
            else if (M(void *, 0x278))
                decision = Shoot;
            else
            {
                RHMalignityPosition position = FUN_004165e0(m_80, true);
                if (FUN_0044b4e0(reinterpret_cast<const RHUnk00571160Position &>(position)))
                    decision = RunToArcheryPoint;
                else
                {
                    guard = static_cast<RHElementActorSoldier *>(FUN_004474e0());
                    decision = guard ? CoverBehindShieldBearer : Shoot;
                }
            }
        }
        else if (M(bool, 0x350))
        {
            if (!m_171[1])
                decision = TowerGuardAlert;
            else
                decision = nearest < 22500 ? Fight : TowerGuardObserve;
        }
        else if (m_soldierProfile->m_58 == 1 && hasSoldier && !m_171[1] && !m_24)
            decision = AlertNearbySoldiers;
        else if (lowerCompanyCount >= targetCount && nearest > 22500)
            decision = Reserve;
        else if (m_company == 100 && nearest > 22500)
            decision = LastReserve;
        else if (hasLowerSkill && FUN_0044a090())
            decision = TooProudToAttack;
        else if (m_npcActor->DetectionCamp() == 1 && !hasLowerSkill &&
                 engagedCount >= ((unsigned short)m_soldierProfile->m_34 * 0.045f + 1.0f) * originalCount)
            decision = Observe;
        else
            decision = Fight;
    }

    RHMalignityPosition destination;
    for (;;)
    {
        switch (decision)
        {
        case Retreat:
            if (!m_npcActor->DetectionCamp() && g_pEngine->m_4aa8 && !m_npcActor->IsRider() && FUN_0044d1d0())
                break;
            Unk00418c40((rand() & 1) ? 0xb : 0x2e, 0);
            SelectBattleTarget(*this, 4);
            FUN_00413240(FUN_0040cc20(m_80), 8, 2);
            break;
        case Fight:
            SelectBattleTarget(*this, 1);
            if (m_80)
            {
                FUN_00432f80(m_80);
                if (m_16c[0] != 1)
                    break;
                m_16c[0] = 0;
            }
            decision = Observe;
            continue;
        case Observe:
            SelectBattleTarget(*this, 5);
            m_npcActor->FUN_00487aa0(m_80);
            if (M(bool, 0x351))
            {
                SetReactionState(3);
                VirtualBase().V10(4, 0xa6);
                Unk00416710(1);
                break;
            }
            FUN_00412cf0(FUN_004165e0(m_80, true), ValueBetween(200, 100, m_soldierProfile->m_34), 0);
            SetReactionState(3);
            VirtualBase().V10(4, 0xa6);
            Unk00416710(50);
            if (m_16c[0] && GetAvengerOnTheRoofWaitPosition(static_cast<RHElementActorHuman *>(m_80), destination))
            {
                m_16c[0] = 0;
                VirtualBase().V10(4, 0xfa);
                FUN_00412cf0(destination, 50, 1);
                m_reactionPosition = FUN_004165e0(m_80, true);
                return;
            }
            break;
        case Reserve:
            SelectBattleTarget(*this, 5);
            m_npcActor->FUN_00487aa0(m_80);
            VirtualBase().V10(4, 0xa4);
            Unk00416710(50);
            break;
        case AlertNearbySoldiers:
            SelectBattleTarget(*this, 4);
            m_171[1] = 1;
            if (!FUN_0043c1a0(FUN_004165e0(m_80, true)))
            {
                decision = Reserve;
                continue;
            }
            Unk00418c40(0x48, 0);
            break;
        case RunAndAlert:
            SelectBattleTarget(*this, 4);
            m_171[1] = 1;
            if (!FUN_00449af0(FUN_004165e0(m_80, true), 0))
            {
                decision = Retreat;
                continue;
            }
            Unk00418c40((rand() & 1) ? 0xb : 0x2e, 0);
            break;
        case Shoot:
            if (!m_npcActor->GetAmmoAmount((RHaction)1))
            {
                decision = RunForNewArrows;
                continue;
            }
            m_80 = FUN_0044aa70();
            if (!m_80)
            {
                decision = ArcherObserve;
                continue;
            }
            m_npcActor->FUN_00487aa0(m_80);
            if (m_npcActor->m_144 < 4 || m_npcActor->m_144 > 6)
            {
                FUN_0041a3e0();
                VirtualBase().V10(4, 0xb1);
                RHSequenceManager::Instance()->Unk0058a940("", 0, new RHUnk00584d60(1, M(bool, 0x285) ? 0x1f : 0x1d, m_actor));
            }
            else if (m_14 == 0xb2)
            {
                VirtualBase().V10(4, 0xb0);
                FUN_00445180(m_80);
            }
            else
            {
                VirtualBase().V10(4, 0xb2);
                Unk00416710((110 - m_npcActor->GetShootingAbility()) / 2);
            }
            break;
        case ArcherStepBack:
            SelectBattleTarget(*this, 4);
            m_reactionPosition = FUN_004165e0(m_80, true);
            if (!FUN_00445210(m_reactionPosition, 250, 50, &destination, 0.57357645f))
            {
                decision = Shoot;
                continue;
            }
            VirtualBase().V10(4, 0xb5);
            Unk00412240(reinterpret_cast<const RHUnk00571160Position &>(destination), 1, 1.0f);
            break;
        case LookForHelp:
            SelectBattleTarget(*this, 4);
            m_171[1] = 1;
            if (seekingOfficer || !FUN_0043c960(FUN_004165e0(m_80, true), 0))
            {
                decision = Retreat;
                continue;
            }
            Unk00418c40((rand() & 1) ? 0xb : 0x2e, 0);
            break;
        case CoverBehindShieldBearer:
        {
            FUN_00447490(guard);
            m_80 = static_cast<RHElementActorNPC *>(guard)->RHArtificialIntelligence::m_80;
            bool withinRange = false;
            if (FUN_00447640(m_reactionPosition))
            {
                const SBGeoVector2D &separation = FUN_0040ec20(FUN_004165e0(m_80, true), m_reactionPosition);
                unsigned range = g_pEngine->m_discoveryRange;
                withinRange = separation.Unk005fc6d0(1.0f) < range * range;
            }
            if (!withinRange)
            {
                FUN_00447490(0);
                decision = Shoot;
                continue;
            }
            VirtualBase().V10(4, 0xb9);
            Unk00412240(reinterpret_cast<const RHUnk00571160Position &>(m_reactionPosition), 1, 1.0f);
            if (m_16c[1] && m_npcActor->m_50->m_d4 ==
                FUN_0040ec20(FUN_004165e0(m_80, true), FUN_004165e0(m_actor, true)).FUN_005fcc50(0.57357645f))
            {
                m_16c[1] = 0;
                decision = Shoot;
                continue;
            }
            static_cast<RHElementActorNPC *>(guard)->Unk00418c40(0x36, 0);
            break;
        }
        case TooProudToAttack:
        {
            SelectBattleTarget(*this, 4);
            float distance = FUN_0040cc20(m_80).Unk005fc110(FUN_0040cc20(m_actor)).Unk005fc6a0(0.57357645f);
            if (distance < 100.0f)
            {
                if (!FUN_00445210(FUN_004165e0(m_80, true), 150, 100, &destination, 0.57357645f))
                {
                    decision = Fight;
                    continue;
                }
                VirtualBase().V10(4, 0xc1);
                Unk00412240(reinterpret_cast<const RHUnk00571160Position &>(destination), 0, 1.0f);
            }
            else if (distance > 200.0f)
            {
                VirtualBase().V10(4, 0xc3);
                FUN_00412cf0(FUN_004165e0(m_80, true), 150, 0);
                if (m_16c[1])
                {
                    m_16c[1] = 0;
                    FaceStimulusActor(*this, m_80);
                    VirtualBase().V10(4, 0xbf);
                    Unk00416710(20);
                }
            }
            else
            {
                FaceStimulusActor(*this, m_80);
                m_npcActor->FUN_00487aa0(m_80);
                VirtualBase().V10(4, 0xbf);
                Unk00416710(20);
            }
            if (previousState == 0x99 || previousState == 0x9a)
                Unk00418c40(m_npcActor->IsVIP() ? 0x6a : 0x37, 0);
            break;
        }
        case TowerGuardAlert:
        case TowerGuardObserve:
            SelectBattleTarget(*this, 4);
            m_171[1] = 1;
            m_reactionPosition = FUN_004165e0(m_80, true);
            if (decision == TowerGuardAlert)
            {
                VirtualBase().V10(4, 0xc4);
                FUN_004130b0(m_reactionPosition);
            }
            else
            {
                VirtualBase().V10(4, 0xc5);
                FaceStimulusActor(*this, m_80);
                Unk00416710(100);
            }
            break;
        case ArcherObserve:
            SelectBattleTarget(*this, 5);
            m_npcActor->FUN_00487aa0(m_80);
            if (m_npcActor->m_144 >= 4 && m_npcActor->m_144 <= 6)
            {
                VirtualBase().V10(4, 0xb3);
                Unk00416710(50);
            }
            else
            {
                FUN_0041a3e0();
                RHSequenceManager::Instance()->Unk0058a940("", 0, new RHUnk00584d60(1, M(bool, 0x285) ? 0x1f : 0x1d, m_actor));
                VirtualBase().V10(4, 0xb4);
            }
            break;
        case RunToArcheryPoint:
        {
            RHUnk00522540 *point = static_cast<RHUnk00522540 *>(FUN_0044b7b0());
            if (!point || point->m_18)
            {
                decision = Shoot;
                continue;
            }
            M(unsigned short, 0x286) = m_80 ? (unsigned short)RHMalignityActorHeight(m_80) : 0;
            bool reserve = point->m_14 != 0;
            VirtualBase().V10(4, reserve ? 0xc7 : 0xc6);
            if (reserve)
                FUN_0044b810(point);
            RHUnk00571160Position position = {point->m_x, point->m_y, point->m_10, (short)point->m_c};
            Unk00412240(position, reserve ? 1 : 0x401, 1.0f);
            break;
        }
        case RunForNewArrows:
            if (!FUN_00433680())
            {
                decision = Retreat;
                continue;
            }
            break;
        case LastReserve:
            SelectBattleTarget(*this, 5);
            if (m_npcActor->m_144 < 7 || m_npcActor->m_144 > 11)
            {
                RHUnk005866a0 *order = new RHUnk005866a0(1, 0x32, m_actor);
                order->Unk00586ed0(0x21, 0);
                order->Unk00586ed0(0x18, 0);
                order->Unk00586e00(0x22, false);
                RHSequenceManager::Instance()->Unk0058a940("", 0, order);
            }
            else if (!(rand() & 3))
                RHSequenceManager::Instance()->Unk0058a940("", 0, new RHUnk00584d60(1, 0x46, m_actor));
            else if (m_80)
                m_npcActor->m_50->SetHeadingInstantly(FUN_0040ec20(FUN_004165e0(m_80, true),
                    FUN_004165e0(m_actor, true)).FUN_005fcc50(0.57357645f) & 15);
            m_npcActor->FUN_00487aa0(m_80);
            VirtualBase().V10(4, 0xf9);
            Unk00416710(50);
            break;
        }
        Unk00422b70(3, decision);
        return;
    }
}
