#include "SBNullstr.h"
#include "SBGeoBoundingBox2DCore.h"
extern float g_unk0x006774e4;
extern float g_unk0x00677564;
#include "RHArtificialMalignity.h"
#include "RHArtificialIntelligenceActor.h"
#include "RHElementActorNPC.h"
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
#include "RHUnk005222e0.h"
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
DECOMP_STATIC_ASSERT(offsetof(RHUnk005222e0, m_04) == 0x04)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005222e0, m_14) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005222e0, m_38) == 0x38)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005222e0, m_39) == 0x39)
DECOMP_SIZE_ASSERT(RHMalignityList, 0x18)
DECOMP_SIZE_ASSERT(RHSectorActorList, 0x24)
DECOMP_SIZE_ASSERT(SBGeoBoundingBox2D, 0x14)
DECOMP_SIZE_ASSERT(RHSeekPoint, 0x40)
DECOMP_SIZE_ASSERT(RHMalignityMessage, 0x14)
DECOMP_SIZE_ASSERT(RHMalignityMessageNode, 0x1c)
DECOMP_SIZE_ASSERT(RHMobileUnk006100e0, 0x10)
DECOMP_SIZE_ASSERT(RHMalignitySegment, 0x10)
DECOMP_SIZE_ASSERT(RHMalignityRectangle, 0x50)
DECOMP_SIZE_ASSERT(RHMalignityQueryList, 0x24)
DECOMP_SIZE_ASSERT(RHArtificialIntelligence, 0x38c)
DECOMP_SIZE_ASSERT(RHMalignityTargetList, 0x24)
DECOMP_SIZE_ASSERT(RHArtificialMalignity, 0x6e4)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorHuman, m_260) == 0x260)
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
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_f4) == 0xf4)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_f8) == 0xf8)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_110) == 0x110)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_194) == 0x194)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_reactionAction) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_reactionFlags) == 0x134)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_selectedPosition) == 0x13c)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_soldierProfile) == 0x334)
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
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_targets) == 0x2e4)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_30c) == 0x30c)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_32c) == 0x32c)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_33c) == 0x33c)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialMalignity, m_340) == 0x340)

typedef std::list<void *> RHMalignityPointerStorage;
typedef SBListCursor<RHMalignityPointerStorage> RHMalignityPointerCursor;
typedef std::list<RHUnk005222e0 *> RHMalignityWaypointStorage;
typedef SBListCursor<RHMalignityWaypointStorage> RHMalignityWaypointCursor;
typedef std::list<RHMalignityPosition> RHMalignityPositionStorage;
typedef SBListCursorStorage<RHMalignityPositionStorage> RHMalignityPositionCursor;

DECOMP_SIZE_ASSERT(RHMalignityPointerCursor, 0x18)
DECOMP_SIZE_ASSERT(RHMalignityWaypointCursor, 0x18)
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
#define A(type, offset) RHMalignityField<type>(Base().m_actor, offset)
#define F(type, offset) RHMalignityField<type>(B(void *, 0x1fc), offset)
#define S(type, offset) RHMalignityField<type>(B(void *, 0x200), offset)
#define FA(type, offset) RHMalignityField<type>((char *)B(void *, 0x1fc) + ((int *)F(void *, 0x49c))[1], offset)
#define SA(type, offset) RHMalignityField<type>((char *)B(void *, 0x200) + ((int *)S(void *, 0x49c))[1], offset)
#define AA(type, offset) RHMalignityField<type>((char *)Base().m_actor + ((int *)A(void *, 0x49c))[1], offset)
#define RESET() ((RHArtificialIntelligence *)&Base())->Unk00410010(false)

extern unsigned short g_unk0x006c07e2;

// SYNTHETIC: GAME 0x0044ec30
// ?V04@RHArtificialMalignity@@$4PPPPPPPM@A@AEXH@Z

// SYNTHETIC: GAME 0x0044ecb0
// ??_GRHArtificialMalignity@@UAEPAXI@Z

// STUB: GAME 0x00424540
RHArtificialMalignity::RHArtificialMalignity()
    : m_64(true), m_88(true), m_ac(true), m_e0(true), m_120(true), m_1c8(true),
      m_210(true), m_240(true)
{
    VirtualBase().m_0c = 1;
    M(unsigned char, 0x08) = 0;
    M(int, 0x04) = 0;
    M(unsigned char, 0x09) = 0;
    VirtualBase().m_20 = 4;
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

struct RHMalignityCachedList : public RHMalignityList
{
    void Seek(int wanted)
    {
        int count = m_count;
        if (m_dirty)
        {
            if (wanted <= (count + 1) / 2)
            {
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)(m_current = ((RHMalignityNode *volatile &)m_head)->next), wanted, category);
            }
            else
            {
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)(m_current = (RHMalignityNode *volatile &)m_head), wanted - count, category);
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
                    std::bidirectional_iterator_tag category;
                    FUN_005c9010((RHUnk005c9010Iterator &)(m_current = (RHMalignityNode *)((RHUnk0046eb30 *)this)->FUN_0046eb80().node), wanted, category);
                }
                else
                {
                    std::bidirectional_iterator_tag category;
                    FUN_005c9010((RHUnk005c9010Iterator &)m_current, wanted - previous, category);
                }
            }
            else if (wanted < (previous + count) / 2)
            {
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)m_current, wanted - previous, category);
            }
            else
            {
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)(m_current = (RHMalignityNode *volatile &)m_head), wanted - count, category);
            }
        }
        m_index = wanted;
    }
};

// Parked: cached-cursor branch layout and iterator-call scheduling remain unmatched.
// STUB: GAME 0x0048c8e0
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

class RHMalignityUnk00414330
{
public:
    void *FUN_00414330(void *destination);
};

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

class RHMalignityUnk0041a2e0
{
public:
    bool FUN_0041a2e0();
};

// FUNCTION: GAME 0x0041a2e0
bool RHMalignityUnk0041a2e0::FUN_0041a2e0()
{
    int value = *(int *)((char *)this + 0x14);
    if (value == 0x5a || value == 0x7b)
        return true;
    return false;
}

void EmitRHMalignityUnk0041a2e0(RHMalignityUnk0041a2e0 *a)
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

// Parked: obstacle repair and original geometry/EH frame remain incomplete.
// STUB: GAME 0x00435c80
void RHArtificialMalignity::InitOneAI()
{
    RHMalignityActorCalls *actor = (RHMalignityActorCalls *)Base().m_actor;
    unsigned posture = actor->Vcc();
    M(unsigned char, -0x77) = (unsigned char)posture;
    M(unsigned char, -0x78) = (unsigned char)posture;
    if (A(void *, 0x258) && actor->V130() == 0 &&
        RHMalignityField<unsigned char>(g_pEngine, 0x4aa8) && !actor->Vf4())
        actor->Vec(1, 3);

    M(unsigned short, -0x222) = 50;
    A(unsigned short, 0x4d0) = RHMalignityField<unsigned short>(A(void *, 0x50), 0xd8);
    ((RHMalignityActorCalls *)Base().m_actor)->FUN_0048ebe0();
    Base().FUN_0041ab30();
    Base().Unk0041ac50();

    unsigned count = RHMalignityField<RHMalignityArray>(g_pEngine, 0x48d8).size();
    for (unsigned i = 0; i < count; ++i)
    {
        void *other = RHMalignityField<RHMalignityArray>(g_pEngine, 0x48d8).m_first[i];
        unsigned flags = RHMalignityField<unsigned>(other, 4);
        if ((flags & 7) == 4 && !Base().FUN_00419e10(other) &&
            (RHMalignityField<unsigned>(other, 4) & 31) != 4)
            Base().m_npcActor->FUN_0048c700(other, false);
    }

    actor = (RHMalignityActorCalls *)Base().m_actor;
    switch (actor->V130())
    {
    case 0:
        g_unk0x006c0754 = true;
        break;
    case 1:
        g_unk0x006c0788 = true;
        if (!actor->Vf8())
        {
            unsigned short value = ((RHArtificialMalignity *)((char *)this - 0x358))->FUN_00438710(actor->Vcc(), 0.5f, 1.5f, 10000);
            ((RHMalignityActorCalls *)Base().m_actor)->Vd4(value, false, false);
        }
        break;
    }

    bool activatePath = ((RHArtificialIntelligence *)&Base())->InitState() &&
        !B(unsigned char, 0x1c4) && B(unsigned char, 0x174) == 0;
    Base().m_npcActor->FUN_0048d050();
    RHPath *path = (RHPath *)&AA(char, 0x4cc);
    path->Unk00550f60(B(unsigned short, 8));
    RHMalignityArray *waypoints = RHMalignityField<RHMalignityArray *>(path, 4);
    if (waypoints && waypoints->size() &&
        !((RHPath *)path)->TestIfPathIsFine((RHElementActor *)Base().m_actor))
        path->Unk00550f60(0xffff);
    waypoints = RHMalignityField<RHMalignityArray *>(path, 4);
    if (waypoints && waypoints->size())
    {
        B(unsigned char, 0x70) = 1;
        B(unsigned, 0x1c) = B(unsigned, 0x14);
        if (activatePath)
        {
            Base().V10(1, 13);
            Base().V00(0);
        }
    }
    else
        B(unsigned char, 0x70) = 0;

    M(unsigned char, -0x50) = 1;
    typedef SBArray<RHambushPointStatus> StatusArray;
    StatusArray &array = M(StatusArray, -0x4c);
    array.Last() = array.First();
    array.m_changed = true;
    unsigned tacticalCount = (unsigned short)g_unk0x006c0718.size();
    RHambushPointStatus empty = AmbushPointStatusZero;
    while (tacticalCount != 0)
    {
        array.InsertLast(empty);
        --tacticalCount;
    }
    B(unsigned, 0x1c8) = *g_unk0x006c08a4;
}

// Parked: large versioned serializer omitted from the source-file inventory.
// STUB: GAME 0x00436570
bool RHArtificialMalignity::SerializeExactlyThisAI(SBFile &file)
{
    return false;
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
void RHArtificialMalignity::InitializeFriendCheck(unsigned short actor, unsigned short delay, unsigned short waypoint)
{
    SBGeoPoint2D first;
    SBGeoPoint2D second;
    RHUnk005fc3b0 vector;

    if (actor >= RHMalignityField<RHMalignityArray>(g_pEngine, 0x4d48).size())
    {
        SBAssert(1,
                 // STRING: GAME 0x006ab5e4
                 "P:\\Robin Hood\\RHartificialmalignity.cpp", 11220,
                 // STRING: GAME 0x006ab868
                 "Waypoint command 'CheckFor' at (%u, %u): Illegal ID for guy to check.",
                 (unsigned short)Base().FUN_0040cc20(Base().m_actor).m_x,
                 (unsigned short)Base().FUN_0040cc20(Base().m_actor).m_y);
    }

    void *other = RHMalignityField<RHMalignityArray>(g_pEngine, 0x4d48).m_first[actor];
    if (!other || (unsigned char)(RHMalignityField<unsigned>(other, 4) & 15) != 4)
    {
        SBAssert(1, "P:\\Robin Hood\\RHartificialmalignity.cpp", 11228,
                 // STRING: GAME 0x006ab828
                 "Waypoint command 'CheckFor' at (%u, %u): Can only check NPCs!",
                 (unsigned short)Base().FUN_0040cc20(Base().m_actor).m_x,
                 (unsigned short)Base().FUN_0040cc20(Base().m_actor).m_y);
    }
    Base().FUN_0041a300(other);
    if (B(void *, 0x1fc) == Base().m_actor)
    {
        SBAssert(1, "P:\\Robin Hood\\RHartificialmalignity.cpp", 11237,
                 // STRING: GAME 0x006ab7ec
                 "CheckFor at (%u, %u) applied on yourself? Funny idea... ",
                 (unsigned short)Base().FUN_0040cc20(Base().m_actor).m_x,
                 (unsigned short)Base().FUN_0040cc20(Base().m_actor).m_y);
    }

    unsigned short count = M(RHMalignityList, -0x32c).m_count;
    for (unsigned short i = 0; i < count; ++i)
    {
        RHMalignityList &list = M(RHMalignityList, -0x32c);
        ((RHSectorActorList *)&list)->Unk005c8e40(i);
        if (B(void *, 0x1fc) == list.m_current->value)
        {
            Base().FUN_0041a300(0);
            Base().V10(1, 15);
            RESET();
            return;
        }
    }
    if (M(unsigned, -0xb0) > 0 && *g_unk0x006c08a4 - M(unsigned, -0xb0) < 3000)
    {
        Base().FUN_0041a300(0);
        Base().V10(1, 15);
        RESET();
        return;
    }

    if (delay == 0 && waypoint != 0xffff)
    {
        if (waypoint > 500)
            M(unsigned short, -0x306) = AA(unsigned char, 0x4cc) + waypoint - 1000;
        else
            M(unsigned short, -0x306) = waypoint;
        B(void *, 0x200) = B(void *, 0x1fc);
        Base().FUN_0041a300(0);
        if (SA(int, 0x4a8) != 1 || ((RHMalignityActorCalls *)B(void *, 0x200))->V48())
        {
            Base().V10(1, 15);
            RESET();
            return;
        }

        bool reached = false;
        if (SA(unsigned char, 0x51a))
        {
            if (waypoint < 500)
                reached = SA(unsigned char, 0x4cc) == M(unsigned short, -0x306);
            else if (SA(bool, 0x4ce) != B(bool, 0x32))
                reached = B(bool, 0x32);
            else if (B(bool, 0x32))
                reached = SA(unsigned char, 0x4cc) >= M(unsigned short, -0x306);
            else
                reached = SA(unsigned char, 0x4cc) <= M(unsigned short, -0x306);
        }
        else if (SA(int, 0x4b0) == 13)
        {
            if (waypoint < 500)
                reached = SA(unsigned char, 0x4cd) == M(unsigned short, -0x306);
            else if (SA(bool, 0x4ce) != B(bool, 0x32))
                reached = B(bool, 0x32);
            else if (B(bool, 0x32))
                reached = SA(unsigned char, 0x4cd) >= M(unsigned short, -0x306);
            else
                reached = SA(unsigned char, 0x4cd) <= M(unsigned short, -0x306);
        }
        if (reached)
        {
            Base().V10(1, 15);
            RESET();
            return;
        }

        RHMalignityList &list = SA(RHMalignityList, 0x6a4);
        void *value = Base().m_actor;
        if (((RHSectorActorList *)&list)->Unk004b8f80((RHElementActor *const &)value, true) == -1)
            list.InsertLast(value);
        Base().V10(1, 22);
        return;
    }

    if (!FA(unsigned char, 0x50c))
    {
        RHUnk00613e90 point;
        point = FUN_00414360(F(RHMalignityPosition, 0x4dc), true);
        if (!((RHMalignityActorCalls *)Base().m_actor)->FUN_0048a260(point))
        {
            point.z += g_unk0x006774e4;
            if (!((RHMalignityActorCalls *)Base().m_actor)->FUN_0048a260(point))
            {
                SBAssert(1, "P:\\Robin Hood\\RHartificialmalignity.cpp", 11387,
                         // STRING: GAME 0x006ab790
                         "Waypoint command 'CheckFor' at (%u, %u): The other guy's post at (%u, %u) is not visible.",
                         (unsigned short)Base().FUN_0040cc20(Base().m_actor).m_x,
                         (unsigned short)Base().FUN_0040cc20(Base().m_actor).m_y,
                         (unsigned short)F(float, 0x4dc), (unsigned short)F(float, 0x4e0));
            }
        }
        if (waypoint != 0xffff)
        {
            SBAssert(1, "P:\\Robin Hood\\RHartificialmalignity.cpp", 11393,
                     // STRING: GAME 0x006ab714
                     "Waypoint command 'CheckForSynch' at (%u, %u): Hey, Roman, you cannot synchronize with the path pf someone who has no path!",
                     (unsigned short)Base().FUN_0040cc20(Base().m_actor).m_x,
                     (unsigned short)Base().FUN_0040cc20(Base().m_actor).m_y);
        }
    }
    else
    {
        RHMalignityArray *path = FA(RHMalignityArray *, 0x4d0);
        count = path ? path->size() : 0;
        unsigned short i;
        for (i = 0; i < count; ++i)
        {
            RHMalignityWaypoint *entry = (RHMalignityWaypoint *)FA(RHMalignityArray *, 0x4d0)->m_first[i];
            RHUnk00613e90 point;
            point = FUN_00414360(entry->Position(), true);
            RHUnk00613e90 elevated = point;
            elevated.z = point.z + g_unk0x006774e4;
            if (((RHMalignityActorCalls *)Base().m_actor)->FUN_0048a260(elevated))
                break;
        }
        if (i == count)
        {
            RHMalignityWaypoint *entry = (RHMalignityWaypoint *)FA(RHMalignityArray *, 0x4d0)->m_first[0];
            SBAssert(0, "P:\\Robin Hood\\RHartificialmalignity.cpp", 11415,
                     // STRING: GAME 0x006ab6a0
                     "Waypoint command 'CheckFor' at (%u, %u): No waypoint of the other guy's path is visible. Path begins at (%d, %d).",
                     (unsigned short)Base().FUN_0040cc20(Base().m_actor).m_x,
                     (unsigned short)Base().FUN_0040cc20(Base().m_actor).m_y,
                     (int)entry->x, (int)entry->y);
            Base().V10(1, 15);
            RESET();
            return;
        }
    }

    if (waypoint == 0xffff)
    {
        B(void *, 0x200) = 0;
        M(unsigned short, -0x306) = 0xffff;
    }
    else
    {
        B(void *, 0x200) = B(void *, 0x1fc);
        if (waypoint > 500)
            M(unsigned short, -0x306) = AA(unsigned char, 0x4cc) + waypoint - 1000;
        else
            M(unsigned short, -0x306) = waypoint;
    }
    B(unsigned char, 0x2c) = delay / 10 + 1;
    M(unsigned short, -0x32e) = 1000 / B(unsigned char, 0x2c);
    Base().V10(1, 20);
    Base().V04(2 | (~rand() & 1));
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
        FUN_0043b1b0(RHMalignityField<RHMalignityPosition>(&VirtualBase(), 0xd0), 0);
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
            FUN_0043a220(position, (m_soldierProfile->m_5c[0] & 0x10) ? 150 : 300, 0x29, 0x29a);
        else if (!FUN_0043c960(position, mode))
            FUN_0043a220(position, (m_soldierProfile->m_5c[0] & 0x10) ? 150 : 300, 0x21, 0x29a);
        break;
    case 1:
        VirtualBase().Unk00412f70(RHMalignityHeading(VirtualBase().m_actor) ^ 8, 0);
        if (!FUN_0043b1b0(VirtualBase().FUN_004165e0(VirtualBase().m_actor, true), 0x20))
            FUN_0043a220(position, (m_soldierProfile->m_5c[0] & 0x10) ? 150 : 300, 0x21, 0x29a);
        break;
    case 2:
        FUN_0043a220(VirtualBase().FUN_004165e0(VirtualBase().m_actor, true),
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
        if (FUN_0043b1b0(VirtualBase().FUN_004165e0(VirtualBase().m_actor, true), 0x40))
            return;
        break;
    }
    if (!((RHElementActorNPC *)VirtualBase().m_1fc)->m_hasWaypoints)
        FUN_0043a220(VirtualBase().FUN_004165e0(VirtualBase().m_actor, true), 400, 0x42, 0x29a);
    else
        FUN_0043a220(VirtualBase().FUN_004165e0(VirtualBase().m_actor, true), 200, 0x42, 0x29a);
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
        RHUnk005222e0 *&waypoint = M(RHUnk005222e0 *, 0x10c);
        if (waypoint)
            waypoint->m_39 = false;
        M(unsigned short, 0x10) = 5;
        RHMalignityWaypointCursor &waypoints = M(RHMalignityWaypointCursor, 0xd0);
        RHMalignityWaypointStorage::iterator (RHMalignityWaypointStorage::*eraseWaypoint)(
            RHMalignityWaypointStorage::iterator) = &RHMalignityWaypointStorage::erase;
        while (!waypoints.empty())
        {
            waypoints.GoTo(0);
            if (*waypoints.m_current)
                break;
            (waypoints.*eraseWaypoint)(waypoints.begin());
            waypoints.m_dirty = true;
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
        waypoints.GoTo(0);
        waypoint = *waypoints.m_current;
        (waypoints.*eraseWaypoint)(waypoints.begin());
        waypoints.m_dirty = true;
        if (waypoint->m_39)
            continue;
        int chance = waypoint->FUN_005222e0();
        if (rand() % 100 < chance)
        {
            waypoint->FUN_00522330(0x32);
            waypoint->m_39 = true;
            VirtualBase().V10(3, 0x49);
            VirtualBase().SetReactionState(2);
            VirtualBase().Unk00412240(RHUnk00571160Position(waypoint->m_04),
                ((unsigned char)~M(unsigned char, 0x134) >> 2) & 1, 1.0f);
            return;
        }
    }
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
    RHMalignityPosition target;
    for (unsigned short index = 0; index < count; ++index)
    {
        RHElementActorHuman *candidate = (RHElementActorHuman *)owner->m_260.GetHuman(index);
        target = VirtualBase().FUN_004165e0(candidate, true);
        unsigned short distance = (unsigned short)FUN_0040ec20(origin, target).FUN_005fc700(1.0f);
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

// STUB: GAME 0x0043f740
void RHArtificialMalignity::FUN_0043f740(void *&left, void *&right)
{
    unsigned short count = (unsigned short)VirtualBase().m_100.size();
    unsigned best;
    void *previous = RHMalignityField<void *>(this, 0x33c);
    if (previous && FUN_0043f340(previous) == true)
        left = RHMalignityField<void *>(this, 0x33c);
    else
    {
        best = 0xffffffff;
        left = 0;
        if (count > 0)
        {
            unsigned index = 0;
            unsigned remaining = count;
            do
            {
                RHArtificialIntelligenceCachedList<void *> &allies = VirtualBase().m_100;
                void *actor = allies.SeekCursor(index);
                if (actor != VirtualBase().m_actor && FUN_0043f340(actor))
                {
                    unsigned distance = (unsigned)VirtualBase().FUN_0041a010(actor);
                    if (distance < best)
                    {
                        best = distance;
                        left = actor;
                    }
                }
                ++index;
            } while (--remaining);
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
    if (count > 0)
    {
        unsigned index = 0;
        unsigned remaining = count;
        do
        {
            RHArtificialIntelligenceCachedList<void *> &allies = VirtualBase().m_100;
            void *actor = allies.SeekCursor(index);
            if (actor != VirtualBase().m_actor && FUN_0043f540(actor))
            {
                unsigned distance = (unsigned)VirtualBase().FUN_0041a010(actor);
                if (distance < best)
                {
                    best = distance;
                    right = actor;
                }
            }
            ++index;
        } while (--remaining);
    }
}

// Parked: VC6 slots the unused third vector after the call temporaries (target: directly above the second vector).
// STUB: GAME 0x0043fa80
void RHArtificialMalignity::FUN_0043fa80(void *target, void *actor)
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
        float y = direction.m_y;
        y *= 0.573576450347900390625f;
        direction.m_y = y;
        y = offset.m_y;
        y *= 0.573576450347900390625f;
        offset.m_y = y;
        FUN_00440040(target, FUN_0040ed40(other, SBGeoVector2D(offset)), &direction, 0, actor);
    }
}

// Parked: VC6 slots the unused third vector after the call temporaries (target: directly above the second vector).
// STUB: GAME 0x0043fc60
void RHArtificialMalignity::FUN_0043fc60(void *target, void *actor)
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
        float y = direction.m_y;
        y *= 0.573576450347900390625f;
        direction.m_y = y;
        y = offset.m_y;
        y *= 0.573576450347900390625f;
        offset.m_y = y;
        FUN_00440040(target, FUN_0040ece0(other, SBGeoPoint2D(offset)), &direction, 0, actor);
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
                if (list.Find((RHElementActor *)element) == -1)
                    list.InsertLast((RHElementActor *)element);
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

// Parked: route generation builds nested geometry/list temporaries and requires unresolved helper ABIs.
// STUB: GAME 0x00443fa0
unsigned RHArtificialMalignity::FUN_00443fa0(unsigned, unsigned, unsigned, unsigned)
{
    return 0;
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

// Parked: AI state transition allocates exception-cleaned path and sector-list objects.
// STUB: GAME 0x004444a0
void RHArtificialMalignity::FUN_004444a0()
{
}

// Parked: the waypoint rebuild uses geometry construction, dynamic allocation and list-node insertion.
// STUB: GAME 0x00444bb0
void RHArtificialMalignity::FUN_00444bb0(void *)
{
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
        RHMalignityActorCalls *actor = RHMalignityField<RHMalignityActorCalls **>(g_pEngine, 0x495c)[index];
        if ((RHMalignityField<unsigned>(actor, 4) & 0x1f) == 0x14 && (void *)actor != VirtualBase().m_actor && actor != target &&
            (RHMalignityField<int>(M(void *, 0x334), 0x58) == 1 || actor != RHMalignityField<void *>(&VirtualBase(), 0x90)))
        {
            if (actor->FUN_0048a350(target) || (target != VirtualBase().m_actor && actor->FUN_0048a350(VirtualBase().m_actor)))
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
    void SeekErase(int wanted)
    {
        int count = m_count;
        if (m_dirty)
        {
            if (wanted <= (count + 1) / 2)
            {
                m_current = InlineHead ? m_head->next : (RHMalignityNode *)((RHUnk0046eb30 *)this)->FUN_0046eb80().node;
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)m_current, wanted, category);
            }
            else
            {
                m_current = m_head;
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)m_current, wanted - count, category);
            }
            m_dirty = false;
            m_index = wanted;
        }
        else if (wanted != m_index)
        {
            int previous = m_index;
            if (wanted < previous)
            {
                if (wanted < (previous + 1) / 2)
                {
                    m_current = InlineHead ? m_head->next : (RHMalignityNode *)((RHUnk0046eb30 *)this)->FUN_0046eb80().node;
                    std::bidirectional_iterator_tag category;
                    FUN_005c9010((RHUnk005c9010Iterator &)m_current, wanted, category);
                }
                else
                {
                    std::bidirectional_iterator_tag category;
                    FUN_005c9010((RHUnk005c9010Iterator &)m_current, wanted - previous, category);
                }
            }
            else if (wanted < (previous + count) / 2)
            {
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)m_current, wanted - previous, category);
            }
            else
            {
                m_current = m_head;
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)m_current, wanted - count, category);
            }
            m_index = wanted;
        }
    }
};

// Parked: cached-list erase frame and iterator-assignment scheduling differ.
// STUB: GAME 0x004459b0
void RHArtificialMalignity::FUN_004459b0()
{
    unsigned count = M(RHMalignityList, 0x194).m_count;
    for (unsigned index = 0; (unsigned short)index < (unsigned short)count; ++index)
    {
        RHMalignityEraseList<false> &list = RHMalignityField<RHMalignityEraseList<false> >(this, 0x194);
        list.FUN_005c8e40((unsigned short)index);
        if (!RHMalignityField<bool>(list.m_current->value, 0x12))
        {
            list.SeekErase((unsigned short)index);
            ((RHUnk0046eb30 *)&list)->erase(RHScriptIter((RHScriptNode *)list.m_current));
            index += 0xffff;
            count += 0xffff;
            list.m_dirty = true;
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
        if (VirtualBase().FUN_0041a0b0(value) < g_unk0x00677564 && RHMalignityField<int>(value, 0xb0) == 8)
        {
            RHMalignityEraseList<false> &removed = RHMalignityField<RHMalignityEraseList<false> >(VirtualBase().m_actor, 0x56c);
            removed.SeekErase((unsigned short)index);
            ((RHUnk0046eb30 *)&removed)->erase(RHScriptIter((RHScriptNode *)removed.m_current));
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
            ((RHMalignityActorCalls *)VirtualBase().m_actor)->FUN_0048a350(actor))
            return true;
    }
    return false;
}

struct RHMalignityFindList : public RHSectorActorList
{
    void FindForward(void *const &value)
    {
        RHSectorActorNode *head = *(RHSectorActorNode *volatile *)&m_head;
        int count = m_count;
        m_searchValue = (RHElementActor *)value;
        m_searchValid = true;
        m_cur.m_p = head->m_next;
        int index;
        for (index = 0; index < count; ++index, m_cur.m_p = m_cur.m_p->m_next)
        {
            RHSectorActorNode *node = m_cur.m_p;
            RHElementActor *wanted = m_searchValue;
            if (*(void *volatile *)&node->m_data == wanted)
                break;
        }
        if (index < count)
        {
            m_searchIndex = index;
            m_valid = false;
            m_index = index;
            return;
        }
        m_valid = true;
        m_searchIndex = -1;
    }
};

// Parked: inline search argument registers, payload loads, and cursor-update order differ.
// STUB: GAME 0x004461a0
void RHArtificialMalignity::FUN_004461a0(void *target, void *actor)
{
    if (!((RHMalignityActorCalls *)VirtualBase().m_actor)->FUN_0048a350(actor))
        return;
    if (target != RHMalignityField<void *>(&VirtualBase(), 0x8c))
    {
        M(RHMalignityFindList, 0x194).FindForward(target);
        if (M(RHMalignityFindList, 0x194).m_searchIndex == -1)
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

// Parked: actor-loop zero-test and inline unique-list payload scheduling differ.
// STUB: GAME 0x00446700
void RHArtificialMalignity::FUN_00446700()
{
    int team = ((RHMalignityActorCalls *)VirtualBase().m_actor)->V130();
    RHSectorActorList &list = M(RHSectorActorList, 0x1dc);
    ((RHAIUnk0044e8b0 *)&list)->FUN_0044e8b0(RHMalignityIterator((RHMalignityNode *)list.m_head->m_next), RHMalignityIterator((RHMalignityNode *)list.m_head));
    list.m_valid = true;
    unsigned remaining = (unsigned short)RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4d00)[team].actors.size();
    for (unsigned offset = 0; remaining != 0; offset += 4, --remaining)
    {
        RHMalignityTargetCalls *actor = *(RHMalignityTargetCalls **)((char *)RHMalignityField<RHMalignityTeam[1]>(g_pEngine, 0x4d00)[team].actors.m_first + offset);
        if ((void *)actor == VirtualBase().m_actor || RHMalignityField<bool>(actor, 0x1ce) ||
            ((RHMalignityTargetCalls *)actor)->V048() || !VirtualBase().m_npcActor->FUN_0048a130(actor))
            continue;
        int state = RHMalignityField<int>((char *)actor + RHMalignityField<int *>(actor, 0x49c)[1], 0x4b0);
        if (state < 0x29 || state > 0x34)
            continue;
        void *value = actor;
        ((RHMalignityFindList *)&list)->FindForward(value);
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
                if (list.Find((RHElementActor *)value) == -1)
                    list.InsertLast((RHElementActor *)value);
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

    unsigned short capacity = VirtualBase().m_actor->Vd0();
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
    std::bidirectional_iterator_tag category;
    if (m_dirty)
    {
        if (wanted <= (m_count + 1) / 2)
        {
            m_current = m_head->next;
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
    unsigned short count = (unsigned short)m_194.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        RHElement *candidate = m_194.At(index);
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
    SeekMalignityEnemy(m_194, selected);
    RHElement *result = *m_194.m_current;
    SeekMalignityEnemy(m_194, selected);
    m_194.erase(m_194.m_current);
    m_194.m_dirty = true;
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

// Parked: cached-list count loads, iterator assignment, and advance scheduling differ.
// STUB: GAME 0x00446d20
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

// Parked: inlined search retains a zero register and adds unconditional callee-save pushes.
// STUB: GAME 0x00446eb0
void RHArtificialMalignity::FUN_00446eb0(void *actor)
{
    if (!RHMalignityField<RHMalignitySearchListSearch>(this, 0x1dc).m_count)
        return;
    RHMalignityFindList &search = RHMalignityField<RHMalignityFindList>(this, 0x1dc);
    search.FindForward(actor);
    short found = (short)search.m_searchIndex;
    if (found == -1)
        return;
    RHMalignityEraseList<false> &list = RHMalignityField<RHMalignityEraseList<false> >(this, 0x1dc);
    list.SeekErase(found);
    ((RHUnk0046eb30 *)&list)->erase(RHScriptIter((RHScriptNode *)list.m_current));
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
            if (FUN_00449170() < 1)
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
            ((RHMalignityActorCalls *)base.m_actor)->V148((int)first);
            ((RHMalignityActorCalls *)base.m_actor)->V14c((int)second);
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
unsigned short RHArtificialMalignity::FUN_00449170()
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

// STUB: GAME 0x00449310
void RHArtificialMalignity::FUN_00449310(RHMalignityList *list, SBGeoPoint2D *point)
{
    RHArtificialIntelligence &base = VirtualBase();
    RHElementActorNPC *selfNPC = base.m_npcActor;
    RHMalignityActorCalls *self = (RHMalignityActorCalls *)selfNPC;
    SBGeoPoint2D midpoint;
    unsigned short count = (unsigned short)m_targets.size();
    for (unsigned short targetIndex = 0; targetIndex < count; ++targetIndex)
    {
        m_targets.GoTo(targetIndex);
        RHElementActor *actor = *m_targets.m_current;
        if (!((RHMalignityActorCalls *)actor)->V11c() || !selfNPC->FUN_0048a130(actor) ||
            base.FUN_00419e10(actor))
        {
            m_targets.GoTo(targetIndex);
            m_targets.erase(m_targets.m_current);
            m_targets.m_dirty = true;
            --targetIndex;
            --count;
        }
        else if (((RHSectorActorList *)list)->Unk004b8f80((RHElementActor *const &)actor, true) == -1)
        {
            ((RHAIUnk0044e8b0 *)list)->FUN_00424410(RHMalignityIterator(list->m_head), actor);
            list->m_dirty = true;
        }
    }
    unsigned short secondCount = RHMalignityField<unsigned short>(
        RHMalignityField<void *>(base.m_actor, 0x50), 0x50c);
    for (unsigned short secondIndex = 0; secondIndex < secondCount; ++secondIndex)
    {
        RHElementActor *actor = (RHElementActor *)self->FUN_0048ee90(secondIndex);
        if (!self->FUN_0048a350(actor))
            continue;
        if (((RHMalignityActorCalls *)actor)->V48())
            continue;
        if (RHMalignityField<char>(actor, 0x1ce))
            continue;
        if (((RHSectorActorList *)list)->Unk004b8f80((RHElementActor *const &)actor, true) != -1)
            continue;
        ((RHAIUnk0044e8b0 *)list)->FUN_00424410(RHMalignityIterator(list->m_head), actor);
        list->m_dirty = true;
    }
    if (m_340)
    {
        m_340->Malignity().FUN_00449310(list, point);
    }
    else if (list->m_count > 0)
    {
        SBGeoPoint2D ownPoint = base.FUN_0040cc20(base.m_actor);
        SBGeoVector2D offset = ownPoint.Unk005fc110(*point);
        midpoint = point->Unk005fc190(0.5f * offset);
        unsigned short listCount = (unsigned short)list->m_count;
        unsigned short best = 0xff98;
        unsigned short bestIndex = 0;
        for (unsigned short nearestIndex = 0; nearestIndex < listCount; ++nearestIndex)
        {
            list->FUN_005c8e40(nearestIndex);
            RHElementActor *actor = (RHElementActor *)list->m_current->value;
            SBGeoPoint2D actorPoint = base.FUN_0040cc20(actor);
            unsigned short distance =
                (unsigned short)actorPoint.Unk005fc110(midpoint).FUN_005fc700(0.57357645f);
            if (distance < best)
            {
                best = distance;
                bestIndex = nearestIndex;
            }
        }
        list->FUN_005c8e40(0);
        void *frontValue = list->m_current->value;
        list->FUN_005c8e40(bestIndex);
        void *bestValue = list->m_current->value;
        list->m_current->value = frontValue;
        list->FUN_005c8e40(0);
        list->m_current->value = bestValue;
    }
    if (list != (RHMalignityList *)&m_targets)
    {
        m_targets.erase(m_targets.begin(), m_targets.end());
        m_targets.m_dirty = true;
        if (m_targets.size() == 0)
        {
            ((RHUnk0046eb30 *)&m_targets)->Unk0044eab0(*(RHUnk0046eb30 *)list);
            m_targets.m_dirty = true;
        }
        else
        {
            m_targets.GoTo(0);
            int listCount = list->m_count;
            for (int copyIndex = 0; copyIndex < listCount; ++copyIndex)
            {
                list->FUN_005c8e40((unsigned short)copyIndex);
                void *value = list->m_current->value;
                m_targets.insert(m_targets.m_current, (RHElementActor *)value);
                m_targets.m_dirty = true;
            }
        }
    }
    if (m_targets.size() > 0)
    {
        m_targets.GoTo(0);
        base.m_80 = (RHElement *)*m_targets.m_current;
    }
    else
        base.m_80 = 0;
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
            RHMalignityList list;
            list.m_allocator = 0;
            list.m_head = new RHMalignityNode;
            list.m_head->next = list.m_head;
            list.m_head->previous = list.m_head;
            list.m_count = 0;
            list.m_current = list.m_head;
            list.m_dirty = true;
            list.m_index = 0;
            SBGeoPoint2D point = VirtualBase().FUN_0040cc20(VirtualBase().m_actor);
            FUN_00449310(&list, &point);
            while (list.m_head->next != list.m_head)
            {
                RHMalignityNode *node = list.m_head->next;
                ((RHUnk0046eb30 *)&list)->erase(RHScriptIter((RHScriptNode *)node));
            }
            operator delete(list.m_head);
            list.m_head = 0;
            list.m_count = 0;
        }
        else
            other->Malignity().FUN_00449940(false, true);
    }
    if (first)
    {
        if (m_340)
            m_340->Malignity().FUN_00449940(true, false);
    }
    ((RHMalignityActorCalls *)VirtualBase().m_actor)->V14c(0);
    ((RHMalignityActorCalls *)VirtualBase().m_actor)->V148(0);
    RHMalignityField<bool>(this, 0x22e) = true;
    FUN_004303e0();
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

inline float RHMalignityActorHeight(void *actor)
{
    return RHMalignityField<float>(RHMalignityField<void *>(actor, 0x50), 0x18);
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
            (VirtualBase().m_npcActor->Vf4() || VirtualBase().m_14 == 0x52))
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
            RHElementActor *value = (RHElementActor *)actor;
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
        else if (m_npcActor->Vf8())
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

// Residual: the state comparison and virtual-base receiver reload across rand differ.
// STUB: GAME 0x00435bd0
bool RHArtificialMalignity::FUN_00435bd0()
{
    char *base = (char *)this + (*(int **)((char *)this - 0x358))[1];
    if (*(int *)(base - 0x344) == 0xb)
    {
        void *order = *(void **)((char *)*(void **)(base - 0x354) + 0x134);
        if (!(order && RHMalignityField<int>(order, 0x24) == 1) &&
            !*(bool *)(base - 0x1e9) && !*(bool *)(base - 0x1e8))
        {
            ((RHArtificialIntelligence *)(base - 0x358))->V10(1, 0xc);
            Base().FUN_0041a3e0();
            Base().V04(rand() & 3);
            return true;
        }
    }
    return false;
}

class RHProfileManager;
RHProfileManager *RHUnk00436500GetProfileManager();

int RHArtificialMalignity::V0c(SBFile &file)
{
    return FUN_00436400(file);
}

// FUNCTION: GAME 0x00436400
int RHArtificialMalignity::FUN_00436400(SBFile &file)
{
    file.Access((char *)this - 0x7c, 4);
    unsigned count = RHMalignityField<std::vector<void *> >(RHUnk00436500GetProfileManager(), 0x20).size();
    unsigned index = *(unsigned *)((char *)this - 0x7c);
    if (index < count)
        *(void **)((char *)this - 0x24) = RHMalignityField<std::vector<void *> >(RHUnk00436500GetProfileManager(), 0x20)[index];
    else
        *(void **)((char *)this - 0x24) = RHMalignityField<std::vector<void *> >(RHUnk00436500GetProfileManager(), 0x20)[0];
    short unused;
    file.Access(&unused, 2);
    unsigned char mode;
    file.Access(&mode, 1);
    mode &= 0x7f;
    switch (mode)
    {
    case 3:
        RHMalignityField<int>(&Base(), 0x20) = 4;
        break;
    case 2:
        RHMalignityField<int>(&Base(), 0x20) = 2;
        break;
    case 1:
        RHMalignityField<int>(&Base(), 0x20) = 1;
        break;
    }
    file.Access((char *)&Base() + 0x24, 1);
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
            if (!((RHMalignityActorCalls *)base.m_actor)->FUN_0048a350(actor))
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
        if (!((RHMalignityActorCalls *)base.m_actor)->FUN_0048a350(actor))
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
            if (((RHMalignityActorCalls *)actor)->FUN_0048a350(RHMalignityField<void *>(&VirtualBase(), 0x80)))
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
                    (distance < 122500.0f ? ((RHMalignityActorCalls *)actor)->FUN_0048a350(VirtualBase().m_actor)
                                                : ((RHScriptBatchCalls *)actor)->Unk00489e80(VirtualBase().m_actor)))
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
        FUN_004303e0();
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
        RHSectorActorIter position((RHSectorActorNode *)list.m_head->next);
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
    list.Seek(0);
    RHMalignityNode *removed = list.m_current;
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
    virtual void V3c(int mode) = 0;
};

// Parked: switch case ordering and virtual-call argument scratch registers differ.
// STUB: GAME 0x0044d0b0
void RHArtificialMalignity::FUN_0044d0b0()
{
    if (((RHElementActor *)VirtualBase().m_actor)->FUN_0046d710())
    {
        ((RHMalignityStateCalls *)&VirtualBase())->V3c(2);
        RHMalignityField<bool>(&VirtualBase(), 0x175) = true;
        VirtualBase().DispatchWorldEvent(4);
        return;
    }
    switch (RHMalignityField<int>(&VirtualBase(), 0xc))
    {
    case 0:
        ((RHMalignityStateCalls *)&VirtualBase())->V00(2);
        return;
    case 1:
        ((RHMalignityStateCalls *)&VirtualBase())->V00(2);
        return;
    case 2:
        ((RHMalignityStateCalls *)&VirtualBase())->V00(2);
        return;
    case 5:
        ((RHMalignityStateCalls *)&VirtualBase())->V00(2);
        return;
    case 3:
    {
        void *actor = VirtualBase().m_actor;
        FUN_0043a220(VirtualBase().FUN_004165e0(actor, true), 0x12c, 0, 0x29a);
        return;
    }
    case 4:
        if (RHMalignityField<void *>(VirtualBase().m_actor, 0x268))
        {
            VirtualBase().V10(4, 0xa0);
            ((RHArtificialIntelligence *)&VirtualBase())->Unk00416710(0x14);
        }
        else
            FUN_00430300(0);
        return;
    case 6:
        VirtualBase().V00(2);
        break;
    }
}

// STUB: GAME 0x0044d1d0
bool RHArtificialMalignity::FUN_0044d1d0()
{
    void **first = RHMalignityField<void **>(g_unk0x6c0a9c, 0x4104);
    unsigned count;
    if (!first)
        count = 0;
    else
        count = RHMalignityField<void **>(g_unk0x6c0a9c, 0x4108) - first;
    float nearest = 4294967296.0f;
    RHMalignityPosition origin;
    origin = VirtualBase().FUN_004165e0(VirtualBase().m_actor, true);
    RHMalignityField<void *>(&VirtualBase(), 0x1d0) = 0;
    if ((unsigned short)count > 0)
    {
        unsigned offset = 0;
        unsigned remaining = (unsigned short)count;
        do
        {
            void *point = *(void **)((char *)RHMalignityField<void **>(g_unk0x6c0a9c, 0x4104) + offset);
            RHMalignityPosition position;
            position.y = RHMalignityField<float>(point, 0x24);
            position.x = RHMalignityField<float>(point, 0x20);
            position.layer = RHMalignityField<unsigned short>(point, 0x16);
            position.area = RHMalignityField<void *>(point, 0x10);
            float distance = FUN_0040ec20(origin, position).FUN_005fc700(1.0f);
            if (distance < nearest)
            {
                nearest = distance;
                RHMalignityField<void *>(&VirtualBase(), 0x1d0) = point;
            }
            offset += 4;
            --remaining;
        } while (remaining);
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

template class SBListAutoDelete<RHMalignityPosition *>;
template class SBListAutoDelete<RHUnk00441dd0Record *>;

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
        if (z * z + scaled * scaled + difference.x * difference.x > range * range)
            goto rejected;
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
    void SeekMessage(int wanted)
    {
        int count = m_count;
        if (m_dirty)
        {
            if (wanted <= (count + 1) / 2)
            {
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)(m_current = m_head->next), wanted, category);
            }
            else
            {
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)(m_current = m_head), wanted - count, category);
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
                    std::bidirectional_iterator_tag category;
                    FUN_005c9010((RHUnk005c9010Iterator &)(m_current = m_head->next), wanted, category);
                }
                else
                {
                    std::bidirectional_iterator_tag category;
                    FUN_005c9010((RHUnk005c9010Iterator &)m_current, wanted - previous, category);
                }
            }
            else if (wanted < (previous + count) / 2)
            {
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)m_current, wanted - previous, category);
            }
            else
            {
                m_current = m_head;
                int distance = wanted - count;
                while (distance > 0) { m_current = m_current->next; --distance; }
                while (distance < 0) { m_current = m_current->previous; ++distance; }
            }
        }
        m_index = wanted;
    }
};

// Parked: cached-cursor erase and return-register scheduling still differ.
// STUB: GAME 0x0048ca20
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
            RHMalignityNode *next = removed->next;
            removed->previous->next = next;
            next->previous = removed->previous;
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

// Parked: WORD argument registers, point-assignment receiver, and EH scheduling differ.
// STUB: GAME 0x0048d050
void RHElementActorNPC::FUN_0048d050()
{
    SBGeoPoint2D point;
    void *profile = RHMalignityField<void *>(this, 0x50);
    RHUnk005fc3b0 &direction = RHMalignityField<RHUnk005fc3b0>(this, 0x4d4);
    unsigned short heading = RHMalignityField<unsigned short>(profile, 0xd8);
    direction.Unk005fcd40(heading, 1.0f);
    const SBGeoPoint2D &position = RHMalignityField<SBGeoPoint2D>(RHMalignityField<void *>(this, 0x50), 0x24);
    point = position;
    RHMalignityField<float>(this, 0x4e0) = point.m_y;
    RHMalignityField<float>(this, 0x4dc) = point.m_x;
    profile = RHMalignityField<void *>(this, 0x50);
    RHMalignityField<unsigned short>(this, 0x4e8) = RHMalignityField<unsigned short>(profile, 0xde);
    RHMalignityField<void *>(this, 0x4e4) = RHMalignityField<void *>(profile, 0xe0);
}

// Reconstructed the radius calculation and area comparison; polygon probing and hazard attenuation remain incomplete.
// STUB: GAME 0x0048db80
float RHMalignityActorCalls::FUN_0048db80(void *position, void *actor)
{
    if (!actor)
        return 0.0f;
    void *profile = RHMalignityField<void *>(this, 0x50);
    RHMalignityPosition origin = RHMalignityPositionOf(profile);
    RHMalignityPosition target = RHMalignityPositionOf(RHMalignityField<void *>(actor, 0x50));
    if (origin.area != target.area)
        return 0.0f;
    SBGeoPoint2D displacement = FUN_0040ec20(origin, target);
    float range = displacement.FUN_005fc700(1.0f);
    float radius = RHMalignityField<unsigned short>(this, 0x6cc);
    float remainder = radius * radius - range * range;
    if (remainder <= 0.0f)
        return 0.0f;
    if (position && RHMalignityField<void *>(position, 0x08) != origin.area)
        return 0.0f;
    return remainder;
}

// Parked: the inlined GoTo branches swap ecx/edx for the head and tag loads, changing the tail-merge point.
// STUB: GAME 0x0048e420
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

// FUNCTION: GAME 0x0048e610
unsigned short RHMalignityActorCalls::FUN_0048e610()
{
    return RHMalignityField<unsigned short>(this, 0x4c8);
}

// FUNCTION: GAME 0x0048e620
void RHMalignityActorCalls::FUN_0048e620(unsigned short value)
{
    RHMalignityField<unsigned short>(this, 0x4c8) = value;
}

// FUNCTION: GAME 0x0048e630
void RHMalignityActorCalls::FUN_0048e630(unsigned operation, unsigned short value)
{
    switch (operation)
    {
    case 1:
        RHMalignityField<unsigned short>(this, 0x4ca) += value;
        break;
    }
}

// FUNCTION: GAME 0x0048e650
void RHMalignityActorCalls::FUN_0048e650(unsigned operation, unsigned short value)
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

// Reconstructed point projection and action setup; the target's selection and cleanup paths remain incomplete.
// STUB: GAME 0x0048e870
void RHMalignityActorCalls::FUN_0048e870(void *actor)
{
    void *profile = RHMalignityField<void *>(this, 0x50);
    void *otherProfile = RHMalignityField<void *>(actor, 0x50);
    RHMalignityPosition own = RHMalignityPositionOf(profile);
    RHMalignityPosition other = RHMalignityPositionOf(otherProfile);
    if (own.area != other.area)
        return;
    SBGeoPoint2D delta = FUN_0040ec20(own, other);
    if (delta.FUN_005fc700(1.0f) >= 0.0f)
        return;
    RHMalignityField<unsigned char>(this, 0x652) = 1;
    RHMalignityField<unsigned>(this, 0x4f0) -= RHMalignityField<unsigned>(this, 0x4f0) >= 10 ? 10 : 0;
}

// FUNCTION: GAME 0x0048ebe0
void RHMalignityActorCalls::FUN_0048ebe0()
{
    unsigned short value = RHMalignityField<unsigned short>(g_pEngine, 0x4cc0);
    RHMalignityField<unsigned short>(this, 0x6c0) = value;
    RHMalignityField<unsigned short>(this, 0x6c2) = value;
}

class RHMalignitySegmentTemporary
{
public:
    RHMalignitySegmentTemporary(const SBGeoPoint2D &first, const SBGeoPoint2D &second)
    {
        ((SBGeoSegment2D *)this)->SBGeoSegment2D::SBGeoSegment2D(first, second);
    }
    ~RHMalignitySegmentTemporary()
    {
        ((RHMobileUnk006100e0 *)this)->~RHMobileUnk006100e0();
    }
    const RHMalignitySegment &Value() const { return *(const RHMalignitySegment *)this; }
    undefined m_00[0x10];
};

DECOMP_SIZE_ASSERT(RHMalignitySegmentTemporary, 0x10)
DECOMP_SIZE_ASSERT(RHUnk004dab90Rectangle, 0x50)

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
    RHMalignityRectangle *rectangle = new RHUnk004dab90Rectangle;
    RHMalignityArrayCalls &indices = *(RHMalignityArrayCalls *)((char *)rectangle + 0x2c);
    RHMalignityField<unsigned>(rectangle, 0x4c) = 0;
    RHMalignityArrayCalls &edges = *(RHMalignityArrayCalls *)rectangle;
    edges.FUN_004e62b0(RHMalignityField<void *>(rectangle, 8), 1, RHMalignitySegmentTemporary(first, second).Value());
    RHMalignityField<bool>(rectangle, 0x14) = true;
    edges.FUN_004e62b0(RHMalignityField<void *>(rectangle, 8), 1, RHMalignitySegmentTemporary(second, third).Value());
    RHMalignityField<bool>(rectangle, 0x14) = true;
    edges.FUN_004e62b0(RHMalignityField<void *>(rectangle, 8), 1, RHMalignitySegmentTemporary(third, fourth).Value());
    RHMalignityField<bool>(rectangle, 0x14) = true;
    edges.FUN_004e62b0(RHMalignityField<void *>(rectangle, 8), 1, RHMalignitySegmentTemporary(fourth, first).Value());
    RHMalignityField<bool>(rectangle, 0x14) = true;
    unsigned mask = 0xf000;
    indices.FUN_004e60a0(RHMalignityField<void *>(&indices, 8), 1, mask);
    RHMalignityField<bool>(&indices, 0x14) = true;
    indices.FUN_004e60a0(RHMalignityField<void *>(&indices, 8), 1, mask);
    RHMalignityField<bool>(&indices, 0x14) = true;
    indices.FUN_004e60a0(RHMalignityField<void *>(&indices, 8), 1, mask);
    RHMalignityField<bool>(&indices, 0x14) = true;
    indices.FUN_004e60a0(RHMalignityField<void *>(&indices, 8), 1, mask);
    RHMalignityField<bool>(&indices, 0x14) = true;
    RHMalignityList &list = RHMalignityField<RHMalignityList>(this, 0x4c9c);
    RHMalignityNode *head = list.m_head;
    RHMalignityNode *previous = head->previous;
    RHMalignityNode *node = (RHMalignityNode *)operator new(12);
    node->next = head ? head : node;
    node->previous = previous ? previous : node;
    head->previous = node;
    node->previous->next = node;
    new (&node->value) RHMalignityRectangle *(rectangle);
    ++list.m_count;
    list.m_dirty = true;
}

// LIBRARY: GAME 0x004e60a0
// ?insert@?$vector@GV?$allocator@G@std@@@std@@QAEXPAGIABG@Z

#include <list>

struct RHMalignityOwnedValue
{
    undefined4 m_00; // 0x00
};

// SIZE 0x10
struct RHMalignityOwnedList
{
    std::list<RHMalignityOwnedValue *> m_list; // 0x00
    std::list<RHMalignityOwnedValue *>::iterator m_current; // 0x0c
    void FUN_004e65b0();
};

DECOMP_SIZE_ASSERT(RHMalignityOwnedList, 0x10)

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
    std::list<RHMalignityOwnedValue *>::iterator end;
    for (m_current = m_list.begin(); end = m_list.end(), m_current != end; ++m_current)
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
    InitOneAI();
    FUN_00439cb0(*(RHMalignityPosition *)this, 0);
    FUN_00439e70(0, *(RHMalignityPosition *)this);
    FUN_00439f60(*(RHMalignityStimulus *)this);
    FUN_0043a080(*(RHMalignityPosition *)this);
    FUN_0043a170(*(RHMalignityPosition *)this);
    FUN_0043d780(0);
    FUN_00441020(0, 0);
    FUN_0043f340(0);
    FUN_0043f540(0);
    FUN_0043fa80(0, 0);
    FUN_0043fc60(0, 0);
    FUN_00441dd0();
    FUN_00441f20();
    SerializeExactlyThisAI(file);
    InitializeFriendCheck(0, 0, 0);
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
        if (!((RHScriptBatchCalls *)VirtualBase().m_actor)->Unk00489e80(actor))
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

// STUB: GAME 0x0043fe40
void RHArtificialMalignity::FUN_0043fe40(
    RHMalignityRecordList *list, RHElementActorHuman *left, RHElementActorHuman *right)
{
    RHUnk005fc3b0 facing;
    RHMalignityPosition leftPosition = VirtualBase().FUN_004165e0(left, true);
    RHMalignityPosition rightPosition = VirtualBase().FUN_004165e0(right, true);
    RHMalignityPosition ownPosition = VirtualBase().FUN_004165e0(VirtualBase().m_actor, true);
    if (leftPosition.area != ownPosition.area || rightPosition.area != ownPosition.area)
        return;

    facing.FUN_005fc430((const SBGeoPoint2D &)FUN_0040ec20(rightPosition, leftPosition));
    RHMalignityPosition position = FUN_0040ece0(
        leftPosition, (const SBGeoPoint2D &)operator*(0.5f, (const SBGeoVector2D &)ownPosition));
    SBGeoVector2D forward = facing.FUN_005fc8f0(0, 1.0f);
    FUN_00440040(list, position, (RHUnk005fc3b0 *)&forward, 0, right);
}

// STUB: GAME 0x00440470
void RHArtificialMalignity::FUN_00440470(RHMalignityRecordList *list)
{
    if (RHMalignityField<char>(this, 0x138))
        return;
    RHArtificialIntelligence &base = VirtualBase();
    if (base.m_24)
        return;

    unsigned short count = (unsigned short)m_targets.size();
    for (unsigned short i = 0; i < count; ++i)
    {
        m_targets.GoTo(i);
        RHElementActor *target = *m_targets.m_current;
        if (target == (RHElementActor *)base.m_80)
            continue;
        RHUnk00441dd0Record *record = new RHUnk00441dd0Record;
        record->m_0 = target;
        record->m_4 = base.FUN_004165e0(target, true);
        record->m_14 = RHMalignityField<int>(target, 0x268)
            ? (void *)(*(RHMalignityNode **)RHMalignityField<void *>(target, 0x264))->value
            : 0;
        if (record->m_14)
        {
            record->m_18 = base.FUN_004165e0(record->m_14, true);
            record->m_28 = RHMalignityHeading(record->m_14);
        }
        list->InsertLast(record);
    }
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
    ((RHMalignityActorCalls *)VirtualBase().m_actor)->V148(best->m_34);
    ((RHMalignityActorCalls *)VirtualBase().m_actor)->V14c(best->m_38);
    *out = *best;
    return out;
}
