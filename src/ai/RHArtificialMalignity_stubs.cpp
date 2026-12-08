#include "SBNullstr.h"
#include "RHArtificialMalignity.h"
#include "RHElementActor.h"
#include "RHElementActorNPC.h"
#include "RHSpriteCore.h"
#include "RHGate.h"
#include "RHActorGridCalls.h"
#include "RHSword.h"
#include "RHHtHWeaponProfile.h"
#include <math.h>
#include <stddef.h>


// FUNCTION: GAME 0x004135b0
SBGeoVector2D RHElement::FUN_004135b0() const
{
    RHUnk005fc3b0 direction;
    direction.Unk005fcd40(RHMalignityHeading(const_cast<RHElement *>(this)), 0.57357645f);
    return direction;
}




class RHMalignityRemarkCalls
{
public:
    void Unk00418c40(int remark, unsigned flags);
};

void RHMalignityRemarkCalls::Unk00418c40(int, unsigned) {}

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

SBGeoVector2D FUN_0040ec60(const RHMalignityPosition &first, SBGeoPoint2D second);

// FUNCTION: GAME 0x00412d60
void RHArtificialIntelligence::FUN_00412d60(RHMalignityPosition position, short heading, int mode)
{
    RHUnk00613e90 delta;
    SBGeoVector2D direction;
    if (heading == -1)
    {
        delta = FUN_00414360(position, true).FUN_005df550(*(RHUnk00613e90 *)((char *)RHMalignityField<void *>(*(void **)((char *)this + 4), 0x50) + 0x10));
        float x = delta.x;
        direction.m_x = x;
        float y = delta.y;
        direction.m_y = y;
    }
    else
    {
        direction = FUN_0040ec60(position, FUN_0040cc20(m_actor));
        float height = RHMalignityField<float>(RHMalignityField<void *>(*(void **)((char *)this + 4), 0x50), 0x18);
        direction.m_y += heading - height;
    }
    Unk00412f40((RHUnk005fc3b0 *)&direction, mode);
}
void RHArtificialMalignity::Consider(signed char, unsigned char) {}

static inline RHUnk00613e90 &RHMalignityScaleHeight(RHUnk00613e90 &vector)
{
    float scaled = vector.y;
    scaled *= 1.7434468269348145f;
    vector.y = scaled;
    return vector;
}

static inline float RHMalignityScaledSquare(RHUnk00613e90 &vector)
{
    RHMalignityScaleHeight(vector);
    return vector.x * vector.x + vector.z * vector.z + vector.y * vector.y;
}

// FUNCTION: GAME 0x0041a010
float RHArtificialIntelligence::FUN_0041a010(void *actor)
{
    return RHMalignityScaledSquare(RHMalignityField<RHUnk00613e90>(RHMalignityField<void *>(actor, 0x50), 0x10).FUN_005df550(RHMalignityField<RHUnk00613e90>(RHMalignityField<void *>(m_actor, 0x50), 0x10)));
}

// FUNCTION: GAME 0x0041a060
float RHArtificialIntelligence::FUN_0041a060(void *actor)
{
    return (float)sqrt(RHMalignityScaledSquare(RHMalignityField<RHUnk00613e90>(RHMalignityField<void *>(actor, 0x50), 0x10).FUN_005df550(RHMalignityField<RHUnk00613e90>(RHMalignityField<void *>(m_actor, 0x50), 0x10))));
}

// FUNCTION: GAME 0x0041a0b0
float RHArtificialIntelligence::FUN_0041a0b0(void *actor)
{
    return RHMalignityScaleHeight(RHMalignityField<RHUnk00613e90>(RHMalignityField<void *>(actor, 0x50), 0x10).FUN_005df550(RHMalignityField<RHUnk00613e90>(RHMalignityField<void *>(m_actor, 0x50), 0x10))).FUN_005df680();
}

extern unsigned char g_unk0x006c06ca;

// FUNCTION: GAME 0x00412cf0
void RHArtificialIntelligence::FUN_00412cf0(const RHMalignityPosition &position, unsigned short heading, int mode)
{
    *(bool *)((char *)this + 0x72) = true;
    *(bool *)((char *)this + 0x73) = ~((unsigned char)mode >> 6) & 1;
    if (g_unk0x006c06ca < 10)
        *(unsigned short *)((char *)this + 0x74) = heading;
    else
        *(unsigned short *)((char *)this + 0x74) = (100 - g_unk0x006c06ca) * heading / 100;
    ((RHArtificialIntelligence *)this)->Unk00412240((const RHUnk00571160Position &)position, mode | 0x80, 1.0f);
}

// STUB: GAME 0x00440040
void RHArtificialMalignity::ProposeLinePositionsThere(RHMalignityRecordList &list, RHMalignityPosition position,
    const SBGeoVector2D &direction, RHElementActorHuman *left, RHElementActorHuman *right)
{
    SBGeoVector2D delta;
    RHMalignityPosition own;
    own = FUN_004165e0(m_npcActor, true);
    RHPositionInterface *sprite = m_npcActor->m_50;
    SBGeoBoundingBox2D *bounds = sprite->Unk0055fa10(sprite->m_88);
    if (!g_unk0x6c0a9c->Unk004f9170(FUN_0040cbf0(own), FUN_0040cbf0(position), position.layer, bounds))
        return;

    unsigned int count = m_targets.size();
    unsigned short range = m_npcActor->RHElementActorHuman::m_25c->GetRange(3);
    float maximumDistance = range;
    for (unsigned short index = 0; index < (unsigned short)count; ++index)
    {
        RHMalignityTargetList &targets = m_targets;
        targets.GoTo(index);
        RHElementActor *target = *targets.m_current;
        delta = FUN_0040ec20(FUN_004165e0(target, true), position);
        if (delta.FUN_005fc700(1.0f) < maximumDistance && delta.Unk005fc6d0(1.0f) < (int)((unsigned)range * range)
            && delta.FUN_005fc660(direction) > 0.0f)
        {
            RHUnk00441dd0Record *record = new RHUnk00441dd0Record;
            record->m_0 = m_npcActor;
            record->m_4 = position;
            record->m_14 = target;
            record->m_18 = FUN_004165e0(target, true);
            record->m_28 = RHMalignityHeading(target);
            record->m_2a = FUN_0040ec20(position, FUN_004165e0(m_npcActor, true)).FUN_005fc700(1.0f) > 3.0f;
            record->m_30 = 1;
            record->left = left;
            record->right = right;
            record->m_2c = 500;
            list.InsertLastInline(record);
        }
    }
}

DECOMP_STATIC_ASSERT(offsetof(RHUnk0051a5e0, m_pathDirection) == 0x81)

// STUB: GAME 0x0044dd70
bool RHArtificialMalignity::GetAvengerOnTheRoofWaitPosition(RHElementActorHuman *actor, RHMalignityPosition &position)
{
    SBList<RHUnk0051a5e0 *> gates;
    RHMalignityPosition own, other;
    own = FUN_004165e0(m_npcActor, true);
    other = FUN_004165e0(actor, true);
    bool found = ((RHActorGridCalls *)g_unk0x6c0a9c)->FUN_004f9a80(&gates, actor, FUN_0040cbf0(other), other.area,
        other.layer, FUN_0040cbf0(own), own.area, own.layer, 0);
    unsigned short remaining = (unsigned short)gates.size();
    if (!found)
        return false;

    while (remaining)
    {
        SBList<RHUnk0051a5e0 *>::iterator last = --gates.end();
        RHUnk0051a5e0 *gate = *last;
        gates.erase(last);
        gates.m_dirty = true;
        --remaining;
        if (!gate->FUN_0051abe0(!gate->m_pathDirection, m_npcActor, false, false, false))
        {
            if (gate->m_pathDirection)
            {
                RHMalignityPosition endpoint = {gate->m_20.m_x, gate->m_20.m_y, gate->m_10, (unsigned short)gate->m_16};
                position = endpoint;
            }
            else
            {
                RHMalignityPosition endpoint = {gate->m_18.m_x, gate->m_18.m_y, gate->m_0c, gate->m_14};
                position = endpoint;
            }
            return true;
        }
    }
    position = other;
    return true;
}

// FUNCTION: GAME 0x0040ec60
SBGeoVector2D FUN_0040ec60(const RHMalignityPosition &first, SBGeoPoint2D second)
{
    return SBGeoVector2D(first.x - second.m_x, first.y - second.m_y);
}

// FUNCTION: GAME 0x0040ed40
RHMalignityPosition FUN_0040ed40(const RHMalignityPosition &position, SBGeoVector2D vector)
{
    RHMalignityPosition result = position;
    result.x -= vector.m_x;
    result.y -= vector.m_y;
    return result;
}

// FUNCTION: GAME 0x0040ece0
RHMalignityPosition FUN_0040ece0(const RHMalignityPosition &position, SBGeoPoint2D point)
{
    RHMalignityPosition result = position;
    result.x += point.m_x;
    result.y += point.m_y;
    return result;
}


// FUNCTION: GAME 0x0040cbf0
SBGeoPoint2D RHArtificialIntelligence::FUN_0040cbf0(const RHMalignityPosition &position)
{
    return SBGeoPoint2D(position.x, position.y);
}

// TEMPLATE: GAME 0x0040eab0 FOLDED
// ?FUN_0040eab0@RHMalignityNodeValue@@QAEPAXH@Z
void *RHMalignityNodeValue::FUN_0040eab0(int mode)
{
    if (mode & 1)
        operator delete(this);
    return this;
}

// TEMPLATE: GAME 0x0044e8b0 FOLDED
// ?FUN_0044e8b0@RHAIUnk0044e8b0@@QAE?AURHMalignityIterator@@U2@0@Z
RHMalignityIterator RHAIUnk0044e8b0::FUN_0044e8b0(RHMalignityIterator first, RHMalignityIterator last)
{
    RHMalignityNode *node = first.node;
    while (node != last.node)
    {
        RHMalignityNode *erased = node;
        node = node->next;
        erased->previous->next = erased->next;
        erased->next->previous = erased->previous;
        operator delete(erased);
        --*(unsigned *)((char *)this + 8);
    }
    return RHMalignityIterator(node);
}

RHScriptIter RHAIUnk0044e8b0::FUN_0044e8b0(RHScriptIter, RHScriptIter last) { return last; }
RHMalignityIterator RHAIUnk0044e8b0::FUN_0046eb80() { return RHMalignityIterator(0); }

// TEMPLATE: GAME 0x00424410 FOLDED
// ?FUN_00424410@RHAIUnk0044e8b0@@QAE?AURHMalignityIterator@@U2@ABQAX@Z
RHMalignityIterator RHAIUnk0044e8b0::FUN_00424410(RHMalignityIterator position, void *const &value)
{
    RHMalignityNode *next = position.node;
    RHMalignityNode *previous = next->previous;
    RHMalignityNode *node = (RHMalignityNode *)operator new(sizeof(RHMalignityNode));
    node->next = next ? next : node;
    node->previous = previous ? previous : node;
    next->previous = node;
    node->previous->next = node;
    new (&node->value) void *(value);
    ++*(unsigned *)((char *)this + 8);
    return RHMalignityIterator(node);
}

void RHAIUnk0044e8b0::FUN_0045a440(void *const &) {}

RHUnk00613e90 RHMalignityVectorCalls::FUN_005df550(const RHUnk00613e90 &) { return RHUnk00613e90(); }

// FUNCTION: GAME 0x0040ec20
SBGeoVector2D FUN_0040ec20(const RHMalignityPosition &first, RHMalignityPosition second)
{
    return SBGeoVector2D(first.x - second.x, first.y - second.y);
}

RHMalignitySegment::RHMalignitySegment(const SBGeoPoint2D &, const SBGeoPoint2D &) {}
RHMalignitySegment::~RHMalignitySegment() {}
void RHMalignityGridCalls::FUN_004ed370(RHMalignityQueryList &, unsigned short, const RHMalignitySegment &, unsigned) {}
void RHMalignityGridCalls::FUN_004ed070(RHMalignityQueryList &, unsigned short, const SBGeoBoundingBox2D &, unsigned) {}

class RHMalignityGuardCalls
{
public:
    void FUN_0049fbb0(void *actor);
};

// FUNCTION: GAME 0x0049fbb0
void RHMalignityGuardCalls::FUN_0049fbb0(void *actor)
{
    *(void **)((char *)this + 0x5e8) = actor;
}

// STUB: GAME 0x0044b940
char RHArtificialMalignity::FUN_0044b940()
{
    RHUnk00571160Position destination;
    bool attackNow;
    bool found = false;
    if (VirtualBase().m_80 && !VirtualBase().m_80->IsDead() &&
        !static_cast<RHElementActorHuman *>(VirtualBase().m_80)->IsUnconscious() &&
        VirtualBase().m_80->m_50->m_88 != 0x12)
        found = GetGoodRiderAttackDestination(static_cast<RHElementActorHuman *>(VirtualBase().m_80), destination, attackNow);
    if (!found)
    {
        unsigned short count = (unsigned short)m_targets.size();
        for (unsigned short index = 0; !found && index < count; ++index)
        {
            m_targets.SeekForTraversal(index);
            RHElementActorHuman *target = static_cast<RHElementActorHuman *>(*m_targets.m_current);
            if (target != VirtualBase().m_80 && GetGoodRiderAttackDestination(target, destination, attackNow))
            {
                found = true;
                VirtualBase().m_80 = target;
            }
        }
        if (!found)
            return 0;
    }
    VirtualBase().m_reactionPosition = VirtualBase().FUN_004165e0(VirtualBase().m_80, true);
    VirtualBase().m_npcActor->FUN_00487aa0(VirtualBase().m_80);
    unsigned short flags;
    if (!attackNow)
    {
        VirtualBase().V10(4, 0xd0);
        flags = 0x4001;
    }
    else
    {
        VirtualBase().m_npcActor->FUN_00487aa0(0);
        VirtualBase().Unk00418c40(9, 0);
        VirtualBase().V10(4, 0xd1);
        flags = 0xc001;
    }
    VirtualBase().Unk00412240(destination, flags, 1.0f);
    return 1;
}

// STUB: GAME 0x0042ef80
void RHArtificialMalignity::FUN_0042ef80(char mode)
{
    if (RHMalignityField<void *>(VirtualBase().m_actor, 0x268) != 0)
    {
        VirtualBase().V10(4, 0xa0);
        VirtualBase().Unk00416710(0x1e);
        return;
    }
    VirtualBase().V10(4, 0x9b);
    VirtualBase().Unk00416710(10);
}



class RHMalignityDirection : public RHUnk005fc3b0
{
};


class RHMalignityHeadingPoint : public SBGeoPoint2D
{
public:
    unsigned char FUN_005fcc50(float value) const;
};

unsigned char RHMalignityHeadingPoint::FUN_005fcc50(float) const { return 0; }


// FUNCTION: GAME 0x005c1b50
unsigned short RHSword::GetRange(int index) const
{
    return m_profile->m_ranges[index];
}

// FUNCTION: GAME 0x005c2130
int RHSword::FUN_005c2130(float value, int first, int second)
{
    if (GetRange(first) < value)
    {
        if (GetRange(second) >= value)
            return 1;
    }
    return 0;
}

void EmitRHMalignityAbilityCalls(RHSword *self)
{
    int (RHSword::*f)(float, int, int) = &RHSword::FUN_005c2130;
    (self->*f)(0.0f, 0, 0);
}

RHMalignityOwnedPoint::~RHMalignityOwnedPoint() {}

// FUNCTION: GAME 0x004e6ab0
RHMalignityOwnedRecord::~RHMalignityOwnedRecord()
{
    m_values.clear();
}

DECOMP_SIZE_ASSERT(SBGeoSegmentArray, 0x2c)
DECOMP_SIZE_ASSERT(RHMalignityOwnedRecord, 0x3c)
DECOMP_STATIC_ASSERT(offsetof(SBGeoSegmentArray, m_current) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(SBGeoSegmentArray, m_dirty) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(SBGeoSegmentArray, m_value) == 0x1c)
DECOMP_STATIC_ASSERT(offsetof(RHMalignityOwnedRecord, m_values) == 0x2c)
