#include "RHElementActor_calls.h"
#include "RHElementActor.h"
#include "RHElementActorHumanCore.h"
#include "RHElementGrid.h"
#include "RHSectorActorList.h"
#include "VMCore.h"
#include "RHPathFinderCore.h"
#include "RHSectorBuilding.h"
#include "RHUnk005fc3b0.h"
#include "RHScriptCore.h"
#include "SBSimpleVirtualMachineCore.h"
#include "RHSpriteCore.h"
#include "RHSequenceElementCalls.h"
#include "RHGate.h"
#include "RHSequenceMovementConstruction.h"
#include "SBGeoIntersection2D.h"
#include "SBGeoSegment2D.h"
#include "RHUnk0042fde0.h"
#include "RHHumanFloatList.h"
#include "RHUnk0051f0f0.h"

class RHActorActionCalls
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
    virtual void V48() = 0;
    virtual void V4c() = 0;
    virtual void V50() = 0;
    virtual void V54() = 0;
    virtual void V58() = 0;
    virtual void V5c() = 0;
    virtual void V60() = 0;
    virtual void V64() = 0;
    virtual void V68() = 0;
    virtual void V6c() = 0;
    virtual void V70() = 0;
    virtual void V74() = 0;
    virtual void V78(void *sequence, int command) = 0;
    virtual void V7c(RHSequenceElement *, unsigned &, unsigned &, unsigned &) = 0;
    virtual bool V80(unsigned, RHSequenceElement *) = 0;
    virtual bool V84(unsigned, RHSequenceElement *) = 0;
    virtual bool V88(unsigned, RHSequenceElement *) = 0;
    virtual void V8c() = 0;
    virtual void V90(RHActorTranslationSequenceCalls *) = 0;
    virtual int V94(RHSequenceElementCalls *element) = 0;
    virtual void V98(RHSequenceElement *) = 0;
    virtual void V9c() = 0;
    virtual void Va0() = 0;
    virtual void Va4() = 0;
    virtual void Va8() = 0;
    virtual void Vac() = 0;
    virtual void Vb0() = 0;
    virtual void Vb4() = 0;
    virtual void Vb8() = 0;
    virtual void Vbc() = 0;
    virtual void Vc0() = 0;
    virtual void Vc4() = 0;
    virtual void Vc8() = 0;
    virtual short Vcc() = 0;
};

class RHActorSequenceStateCalls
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
};

// LIBRARY: GAME 0x00402a70
// ?erase@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@II@Z

class RHSeqList
{
public:
    RHSeqList(const char &allocator);
    __forceinline void GoTo(int index) { ((RHSectorActorList *)this)->Unk005c8e40(index); }
    char m_00[4];
    RHScriptNode *m_head;
    int m_count;
    RHScriptNode *m_current;
    bool m_valid;
    char m_11[3];
    int m_index;
};

#include "RHUnk004b1520List.h"

class RHActorValueList
{
public:
    int allocator;
    RHScriptNode *head;
    int count;
    RHScriptIter cursor;
    bool dirty;
    int index;
    bool searched;
    int found;
    int value;
    int Find(int wanted, bool inlineIterator)
    {
        std::list<int> &nodes = (std::list<int> &)*this;
        int size = count;
        value = wanted;
        searched = true;
        if (inlineIterator)
            (std::list<int>::iterator &)cursor = nodes.begin();
        else
            cursor = ((RHUnk0046eb30 *)this)->FUN_0046eb80();
        int i = 0;
        for (; i < size; ++i, Advance(inlineIterator))
        {
            if (*(std::list<int>::iterator &)cursor == value)
                break;
        }
        if (i < size)
        {
            found = i;
            dirty = false;
            index = i;
        }
        else
        {
            dirty = true;
            found = -1;
        }
        return found;
    }
    void Advance(bool inlineIterator)
    {
        if (inlineIterator)
            ++((std::list<int>::iterator &)cursor);
        else
        {
            typedef std::list<void *>::iterator Iterator;
            Iterator (Iterator::*advance)(int) = &Iterator::operator++;
            (((Iterator &)cursor).*advance)(0);
        }
    }
    void Erase(RHScriptIter position)
    {
        RHScriptNode *node = position.node;
        node->prev->next = node->next;
        node->next->prev = node->prev;
        operator delete(node);
        --count;
        dirty = true;
    }
};

DECOMP_SIZE_ASSERT(RHHumanMapNode, 0x14)
DECOMP_SIZE_ASSERT(RHActorValueList, 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHActorValueList, cursor) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHActorValueList, dirty) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHActorValueList, found) == 0x1c)
DECOMP_STATIC_ASSERT(offsetof(RHActorValueList, value) == 0x20)
DECOMP_SIZE_ASSERT(RHHumanMapIterator, 0x04)
DECOMP_SIZE_ASSERT(RHHumanMap, 0x10)
DECOMP_SIZE_ASSERT(RHActorSequencePointCalls, 0x74)
DECOMP_SIZE_ASSERT(RHMobileUnk00607da0, 0x14)
DECOMP_SIZE_ASSERT(RHUnk0053bf20, 0x0c)
DECOMP_SIZE_ASSERT(RHUnk00560410, 0x92)
DECOMP_SIZE_ASSERT(RHUnk0060fbf0, 0x0c)
DECOMP_SIZE_ASSERT(RHUnk004e52a0, 0x0c)
DECOMP_SIZE_ASSERT(RHActorTransientList, 0x24)
DECOMP_SIZE_ASSERT(RHActorTransientList::Node, 0x0c)
DECOMP_SIZE_ASSERT(RHUnk004679c0, 0x58c)
DECOMP_SIZE_ASSERT(RHElementActor, 0x1b8)
DECOMP_STATIC_ASSERT(offsetof(RHElementActor, m_160) == 0x160)
DECOMP_STATIC_ASSERT(offsetof(RHElementActor, m_168) == 0x168)
DECOMP_STATIC_ASSERT(offsetof(RHElementActor, m_16c) == 0x16c)
DECOMP_SIZE_ASSERT(RHOrder, 0x3c)
DECOMP_SIZE_ASSERT(SBGeoPoint2D, 0x08)
DECOMP_SIZE_ASSERT(SBGeoVector2D, 0x08)
DECOMP_SIZE_ASSERT(SBGeoBoundingBox2D, 0x14)

// FUNCTION: GAME 0x004030a0
int RHActorScriptContext::FUN_004030a0()
{
    // STRING: GAME 0x006a6ba0
    ((VMCore *)m_0)->FUN_00639300(&std::string("Initialize"));
    int value;
    ((VMCore *)m_0)->FUN_00639360(value);
    return value;
}

// FUNCTION: GAME 0x00403190
int RHActorScriptContext::ActionChange(int action, int previous)
{
    ((VMCore *)m_0)->FUN_006392e0(&action, 4);
    ((VMCore *)m_0)->FUN_006392e0(&previous, 4);
    // STRING: GAME 0x006a6bac
    ((VMCore *)m_0)->FUN_00639300(&std::string("ActionChange"));
    int value;
    ((VMCore *)m_0)->FUN_00639360(value);
    return value;
}

// FUNCTION: GAME 0x004032a0
int RHActorScriptContext::FilterAIEvent(void *event, int argument)
{
    ((VMCore *)m_0)->FUN_006392e0(&event, 4);
    ((VMCore *)m_0)->FUN_006392e0(&argument, 4);
    // STRING: GAME 0x006a6bbc
    ((VMCore *)m_0)->FUN_00639300(&std::string("FilterAIEvent"));
    int value;
    ((VMCore *)m_0)->FUN_00639360(value);
    return value;
}

// FUNCTION: GAME 0x004033b0
void RHActorScriptContext::FUN_004033b0(int message, int argument1, int argument2)
{
    ((VMCore *)m_0)->FUN_006392e0(&message, 4);
    ((VMCore *)m_0)->FUN_006392e0(&argument1, 4);
    ((VMCore *)m_0)->FUN_006392e0(&argument2, 4);
    // STRING: GAME 0x006a6bcc
    ((VMCore *)m_0)->FUN_00639300(&std::string("ProcessMessage"));
}

// FUNCTION: GAME 0x004626e0
unsigned short RHElementActor::FUN_004626e0() const
{
    void *area = RHActorField<void *>(Info(), 0xe0);
    if (!area)
        return 0xffff;
    return RHActorField<unsigned short>(area, 0x38);
}

// FUNCTION: GAME 0x00462700
void RHElementActor::FUN_00462700(unsigned short value)
{
    void **areas = RHActorField<void **>(Grid(), 0x4064);
    RHActorField<void *>(Info(), 0xe0) = areas[value];
}

static inline RHBonusInfoBase *RHBorrowMapPosition(RHSprite *sprite)
{
    return &RHActorField<RHBonusInfoBase>(sprite, 4);
}

// Parked: actor/receiver registers, point-temporary lifetime and copy scheduling differ.
// STUB: GAME 0x00462730
void RHElement::CopyPositionMapEtc(const RHElement *source, bool value)
{
    m_50->SetProjection(static_cast<RHUnk005a3450 *>(source->m_50->m_e8));
    RHActorField<unsigned short>(RHBorrowMapPosition(m_50), 0xda) = RHActorField<unsigned short>(source->m_50, 0xde);
    RHActorField<void *>(RHBorrowMapPosition(m_50), 0xdc) = RHActorField<void *>(source->m_50, 0xe0);
    unsigned short direction = RHActorField<unsigned short>(source->m_50, 0xd8) & 15;
    RHActorField<unsigned short>(RHBorrowMapPosition(m_50), 0xd4) = direction;
    RHActorField<unsigned short>(RHBorrowMapPosition(m_50), 0xd6) = direction;
    if (value)
    {
        const SBGeoPoint2D &point = source->FUN_00462920();
        RHBonusInfoBase *position = RHBorrowMapPosition(m_50);
        RHActorField<SBGeoPoint2D>(position, 0x20) = point;
        {
            SBGeoVector2D displacement(point);
            SBGeoBoundingBox2D *bounds = (SBGeoBoundingBox2D *)
                ((RHPositionInterface *)position)->Unk0055fa10(RHActorField<int>(position, 0x88));
            ((RHMobileUnk00607da0 *)((char *)position + 0xc0))->FUN_00607da0(
                *(RHMobileUnk00607da0 *)&bounds->FUN_006090d0(displacement));
        }
        RHActorField<int>(position, 4) = 2;
    }
    else
    {
        RHBonusInfoBase *position = RHBorrowMapPosition(m_50);
        SBGeoPoint2D &point = RHActorField<SBGeoPoint2D>(source->m_50, 0x24);
        RHActorField<SBGeoPoint2D>(position, 0x20) = point;
        {
            SBGeoVector2D displacement(point);
            SBGeoBoundingBox2D *bounds = (SBGeoBoundingBox2D *)
                ((RHPositionInterface *)position)->Unk0055fa10(RHActorField<int>(position, 0x88));
            ((RHMobileUnk00607da0 *)((char *)position + 0xc0))->FUN_00607da0(
                *(RHMobileUnk00607da0 *)&bounds->FUN_006090d0(displacement));
        }
        RHActorField<int>(position, 4) = 2;
    }
    RHBorrowMapPosition(m_50)->FUN_0055f290();
}

void *FUN_0048f170(void *value);

#include "RHUnk005bb520.h"

// FUNCTION: GAME 0x00462920
SBGeoPoint2D RHElement::FUN_00462920() const
{
    return ((RHUnk005bb520 *)m_50)->FUN_005bb520();
}

// FUNCTION: GAME 0x00462970
void RHPositionInterface::FUN_00462970(int action)
{
    int previous = RHActorField<int>(this, 0x88);
    RHActorField<int>(this, 0x88) = action;
    RHActorField<int>(this, 0x8c) = previous;
    RHActorField<unsigned char>(this, 0xbc) = 0;
    SBGeoVector2D offset(RHActorField<SBGeoVector2D>(this, 0x20));
    SBGeoBoundingBox2D *box = (SBGeoBoundingBox2D *)Unk0055fa10(RHActorField<int>(this, 0x88));
    ((RHMobileUnk00607da0 *)&RHActorField<SBGeoBoundingBox2D>(this, 0xc0))->FUN_00607da0((const RHMobileUnk00607da0 &)box->FUN_006090d0(offset));
}

static inline float RHActorSortKey(void *info)
{
    return RHActorField<float>(info, 0x1c4);
}

// FUNCTION: GAME 0x00462a30
int RHElementActor::FUN_00462a30(RHElementActor *other)
{
    void *mine = Info();
    void *theirs = other->Info();
    if (RHActorSortKey(mine) == RHActorSortKey(theirs))
        return RHActorField<unsigned>(this, 0xc) < RHActorField<unsigned>(other, 0xc);
    if (RHActorSortKey(mine) < RHActorSortKey(theirs))
        return 1;
    return 0;
}

#define RH_ACTOR_ACCESS(value, size, line) \
    if (file.Access(&(value), size) < 0) \
    { \
        SBString *error = file.GetError(); \
        const char *reason = error->m_chars ? error->m_chars : ""; \
        SBAssert(0, "P:\\Robin Hood\\RHelementactor.cpp", line, "Serialize failed reason is %s", reason); \
        return false; \
    }

// Cached-list scheduling, cleanup, and named-call operands remain unmatched.
// STUB: GAME 0x00463430
bool RHElementActor::Serialize(SBFile &file)
{
    SBGeoPoint2D point;
    // STRING: GAME 0x006ae220
    RHSerializeName(file, "RHElementActor");
    RH_ACTOR_ACCESS(m_114, 4, 132);
    RH_ACTOR_ACCESS(m_10c, 4, 135);
    RH_ACTOR_ACCESS(m_144, 4, 136);
    RH_ACTOR_ACCESS(m_149, 1, 137);
    RH_ACTOR_ACCESS(m_118, 1, 138);
    RH_ACTOR_ACCESS(m_110, 1, 139);
    RH_ACTOR_ACCESS(m_119, 1, 140);
    RH_ACTOR_ACCESS(m_124, 4, 141);
    RH_ACTOR_ACCESS(m_148, 1, 143);
    RH_ACTOR_ACCESS(m_124, 4, 144);
    RH_ACTOR_ACCESS(m_140, 4, 145);
    RH_ACTOR_ACCESS(m_14c, 4, 146);
    RH_ACTOR_ACCESS(m_16c, 2, 147);
    RH_ACTOR_ACCESS(m_16e, 1, 149);
    RH_ACTOR_ACCESS(m_16f, 1, 150);
    RH_ACTOR_ACCESS(m_160, 4, 152);
    RH_ACTOR_ACCESS(m_165, 1, 153);
    RH_ACTOR_ACCESS(m_164, 1, 154);
    RH_ACTOR_ACCESS(m_1a4, 1, 156);
    m_174.Serialize(file);
    m_154.Serialize(file);
    m_128.Serialize(file);
    RHEngine *engine = g_pEngine;
    ((RHReconnaissanceEngine *)engine)->Unk004c3cb0(file, m_11c);
    engine->SerializeElementPointer(file, m_150);
    engine->SerializeElementPointer(file, *(RHElement **)(&m_170));
    ((RHUnkPathGeometry *)g_unk0x6c0a9c)->Unk004fbec0(file, m_120);
    ((RHUnkPathGeometry *)g_unk0x6c0a9c)->Unk004fbec0(file, reinterpret_cast<void *&>(m_168));
    (*(RHSequenceManager **)((char *)this + 0x5c))->PreSerializePointer(file, &m_130, true);
    (*(RHSequenceManager **)((char *)this + 0x5c))->PreSerializePointer(file, &m_138, true);
    (*(RHSequenceManager **)((char *)this + 0x5c))->PreSerializePointer(file, &m_134);
    if (file.m_version >= 36)
    {
        RH_ACTOR_ACCESS(m_13c, 1, 180);
    }
    else
        m_13c = 0;
    bool present;
    int count;
    if (!file.m_bLoading)
    {
        present = m_15c != 0;
        RH_ACTOR_ACCESS(present, 1, 192);
        if (present)
            m_15c->Serialize(file, false);
        count = m_17c.size();
        RH_ACTOR_ACCESS(count, 2, 199);
        for (unsigned short i = 0; i < (unsigned short)count; ++i)
        {
            point = m_17c.Get(i);
            point.Serialize(file);
        }
    }
    else
    {
        if (m_15c)
            FUN_0046c8e0(0);
        RH_ACTOR_ACCESS(present, 1, 213);
        if (present)
        {
            m_15c = new RHSequence;
            m_15c->Serialize(file, false);
        }
        RH_ACTOR_ACCESS(count, 2, 220);
        for (unsigned short i = 0; i < (unsigned short)count; ++i)
        {
            point.Serialize(file);
            m_17c.InsertPoint(m_17c.end(), point);
        }
    }
    FUN_005e0c90(file, (std::string &)m_1a8);
    if (file.m_bLoading && !m_1a5 && !m_1a8.empty() && g_unk0x6c0691 == 1)
    {
        m_1a5 = 1;
        RHUnkSectorScript *script = (RHUnkSectorScript *)((char *)this + 0xa8);
        if (!script->Unk00639a30((std::string &)m_1a8))
            SBAssert(1, "P:\\Robin Hood\\RHelementactor.cpp", 239,
                     "ICH GLAUB' DEIN SCHWEIN PFEIFT : Structural error in RHM, an Actor has got a script reference that does not exist !");
        RHActorScriptContext::m_0 = (SBSimpleVirtualMachine *)this;
    }
    if (((char *)this)[0xa8 + 0x58])
        ((VMCore *)((char *)this + 0xa8))->SerializeMemberVariable(file);
    RHSerializeName(file, "RHElementActor");
    return RHElement::Serialize(file);
}

// TEMPLATE: GAME 0x0059fcc0 FOLDED
// ?_Buynode@?$list@VSBGeoPoint2D@@V?$allocator@VSBGeoPoint2D@@@std@@@std@@IAEPAU_Node@12@PAU312@0@Z

// FUNCTION: GAME 0x00462f90
RHElementActor::RHElementActor(unsigned long type, bool flag) : RHElement((int)type, flag)
{
    m_6c = g_pEngine->m_pathFinder;
    m_144 = 0;
    m_119 = 0;
    m_118 = 0;
    m_110 = 0;
    m_114 = -1;
    m_12 = 1;
    m_128.Set(19841984.0f, 19841984.0f);
    m_148 = 1;
    m_130 = 0;
    m_138 = 0;
    m_13c = 0;
    m_120 = 0;
    m_11c = 0;
    m_150 = 0;
    m_15c = 0;
    m_168 = 0;
    m_16c = 0;
    m_164 = 0;
    m_16e = 0;
    m_170 = 0;
    m_134 = 0;
    m_149 = 0;
    m_10c = 0x123;
    m_1a5 = 0;
}

// FUNCTION: GAME 0x00463200
bool RHElementActor::IsIgnored() { return false; }

// FUNCTION: GAME 0x00463210
SBGeoVector2D RHElementActor::GetMotionDirection()
{
    return SBGeoVector2D(RHActorField<float>(Info(), 0x138), RHActorField<float>(Info(), 0x13c));
}

// TEMPLATE: GAME 0x00463250 FOLDED
// ?FUN_00463250@RHElementActor@@QAEXI@Z
void RHElementActor::FUN_00463250(unsigned value) {}

class RHShadowPointListBase
{
public:
    RHScriptIter FUN_0044e850(RHScriptIter, RHScriptIter);
};

inline void RHClearActorPoints(RHActorPointList &points)
{
    ((RHShadowPointListBase *)&points)->FUN_0044e850(((RHUnk0046eb30 *)&points)->FUN_0046eb80(),
                                                     RHScriptIter((RHScriptNode *)points.end()._Mynode()));
    points.dirty = 1;
}

// FUNCTION: GAME 0x00463260
void RHElementActor::ShowDetectionPolygon(SBGeoBoundingBox2D &, float, unsigned long, bool) {}

// SYNTHETIC: GAME 0x00463270
// ??_GRHElementActor@@UAEPAXI@Z

// SYNTHETIC: GAME 0x0046ebc0
// ??_ERHElementActor@@WBAE@AEPAXI@Z

// STUB: GAME 0x00463290
RHElementActor::~RHElementActor()
{
}

// TEMPLATE: GAME 0x00463d80 FOLDED
// ?FUN_004b26a0@RHElementActor@@UAE_NPBVSBGeoPoint2D@@GPAVRHElementActorPC@@@Z
bool RHElementActor::FUN_004b26a0(const SBGeoPoint2D *, unsigned short, RHElementActorPC *)
{
    return false;
}

// TEMPLATE: GAME 0x00463d90 FOLDED
// ?ConvertQuickActionWidgetToUICode@RHGame@@QAEHPAVSBWidget@@@Z

// TEMPLATE: GAME 0x00463d90 FOLDED
// ?MouseFocus@RHElementFX@@UAEPAVRHUnk0045aaf0@@PAVRHElementActorPC@@@Z

// TEMPLATE: GAME 0x00463d90 FOLDED
// ?MouseFocus@RHElementActor@@UAEPAVRHUnk0045aaf0@@PAVRHElementActorPC@@@Z
RHUnk0045aaf0 *RHElementActor::MouseFocus(RHElementActorPC *) { return 0; }

#include "RHElementActorNPC.h"
#include "RHElementActorPC.h"
#include "RHSequenceTimedCalls.h"

extern float g_unk0x006774e4;

inline RHSector *RHElement::GetSector() const
{
    return static_cast<RHSector *>(m_50->m_dc);
}

// FUNCTION: GAME 0x00463da0
void RHElementActor::ApplyDominoEffect(RHElement *target)
{
    SBGeoPoint2D position;
    SBGeoVector2D offset;
    RHUnk00613e90 motion;
    SBGeoVector2D direction;
    motion = m_50->m_60;
    direction.Set(motion.x, motion.y);
    if (direction.m_x == 0.0f && direction.m_y == 0.0f)
        return;
    position = FUN_004237d0();
    unsigned short npcs = g_pEngine->m_npcs.size();
    unsigned short count = npcs + (unsigned char)g_pEngine->m_pcs.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        RHElement *human;
        if (index < npcs)
            human = g_pEngine->m_npcs[index];
        else
            human = g_pEngine->m_pcs[(unsigned char)(index - npcs)];
        if (human == target || human->m_50->m_88 != 1)
            continue;
        RHSector *area = human->GetSector();
        if (area != GetSector() || !human->m_12)
            continue;
        if (area && ((unsigned char)((unsigned)area->m_30 >> 13) & 1))
            continue;
        offset = human->FUN_004237d0().Unk005fc110(position);
        if (offset.FUN_005fc700(1.0f) < g_unk0x006774e4 && offset.Unk005fc6d0(1.0f) < 225.0f &&
            direction.FUN_005fc660(offset) > 0.0f)
            static_cast<RHSequenceManager *>(m_5c)->Unk0058a940("", 0, new RHUnk005861c0(1, 0x2a, human, target, 3, 2));
    }
}

// FUNCTION: GAME 0x004640c0
bool RHElementActor::IsInMotion()
{
    void *info = Info();
    if (RHActorField<SBGeoPoint2D>(info, 0x48).FUN_005fc0e0(RHActorField<SBGeoPoint2D>(info, 0x24)) &&
        RHActorField<SBGeoPoint2D>(Info(), 0x48).FUN_005fc0e0(SBGeoPoint2D(0, 0)))
        return true;
    return false;
}


// Parked: point-copy scheduling and distance-receiver addition differ.
// STUB: GAME 0x00464150
float RHElementActor::FUN_00464150()
{
    SBGeoPoint2D point;
    if (!m_120)
        return 0.0f;
    point = RHActorField<SBGeoPoint2D>(Info(), 0x24);
    if (point.FUN_005fc0e0(m_128))
    {
        m_128 = point;
        RHUnkSectorPoints *distance = (RHUnkSectorPoints *)((char *)m_120 + 4);
        RHActorField<float>(this, 0x124) = distance->FUN_0060cab0(point, 1.7434468f);
    }
    float result = RHActorField<float>(this, 0x124);
    return result;
}

// FUNCTION: GAME 0x00464530
void RHActorPositionCalls::FUN_00464530(const SBGeoPoint2D &point)
{
    RHActorField<SBGeoPoint2D>(this, 0x20) = point;
    {
        SBGeoVector2D displacement(static_cast<const SBGeoVector2D &>(point));
        SBGeoBoundingBox2D *box = (SBGeoBoundingBox2D *)
            ((RHPositionInterface *)this)->Unk0055fa10(RHActorField<int>(this, 0x88));
        ((RHMobileUnk00607da0 *)&RHActorField<SBGeoBoundingBox2D>(this, 0xc0))->FUN_00607da0((const RHMobileUnk00607da0 &)box->FUN_006090d0(displacement));
    }
    RHActorField<int>(this, 4) = 2;
}

// FUNCTION: GAME 0x004645f0
void RHElementActor::FUN_004645f0()
{
    if (m_130)
    {
        m_148 = 1;
        m_134 = ((RHActorSequenceCursor *)m_130)->FUN_005855a0();
        if (m_134)
            m_140 = 2;
        else
            ((RHActorSequenceCursor *)m_130)->V0c(0, 1);
    }
}

#include "RHSequenceGenericCalls.h"

// FUNCTION: GAME 0x00464630
void RHScriptBatchCalls::Unk00464630()
{
    RHSequenceElement *element = new RHSequenceElement(1, 0xa1, this);
    RHActorField<RHUnk00584d60 *>(this, 0x138) = element;
    RHActorField<int>(element, 0x5c) = 9;
    RHActorField<RHSequenceManager *>(this, 0x5c)->Unk0058a940(
        "", 0, RHActorField<RHUnk00584d60 *>(this, 0x138));
}

// GLOBAL: GAME 0x006775b4
float g_actorStepScale = 0.25f;

class RHActorSequenceList
{
public:
    int allocator;
    RHScriptNode *head;
    int count;
    RHScriptNode *cursor;
    bool dirty;
    int index;
    RHScriptIter InlineBegin() { return RHScriptIter(head->next); }
    RHScriptIter InlineEnd() { return RHScriptIter(head); }
    RHScriptNode *&SetCurrent(RHScriptIter value)
    {
        cursor = value.node;
        return cursor;
    }
    void *&Get(int wanted);
    void *&GetForward(int wanted);
};

class RHActorSequenceAccessors
{
public:
    void *FUN_00466ff0();
    void *FUN_00467180() const;
    void *FUN_00467190() const;
    int FUN_004671a0() const;
    unsigned FUN_004671c0() const;
    char m_00[0x18];
    RHActorSequenceList values;
};

DECOMP_SIZE_ASSERT(RHActorSequenceList, 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHActorSequenceAccessors, values) == 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHActorSequenceList, head) == 4)
DECOMP_STATIC_ASSERT(offsetof(RHActorSequenceList, count) == 8)
DECOMP_STATIC_ASSERT(offsetof(RHActorSequenceList, cursor) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHActorSequenceList, dirty) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHActorSequenceList, index) == 0x14)

class RHUnk6c1040;
extern RHUnk6c1040 *g_unk0x6c1040;

// FUNCTION: GAME 0x00466fe0
RHUnk6c1040 *FUN_00466fe0()
{
    return g_unk0x6c1040;
}

#include "RHProfilePointerList.h"

inline void *&RHActorSequenceList::Get(int wanted)
{
    bool invalid = dirty;
    int size = count;
    if (invalid)
    {
        if (wanted <= (size + 1) / 2)
        {
            SetCurrent(InlineBegin());
            std::bidirectional_iterator_tag category;
            RHAdvanceProfileCursor((RHProfilePointerList::iterator &)cursor, wanted, category);
        }
        else
        {
            SetCurrent(InlineEnd());
            std::bidirectional_iterator_tag category;
            RHAdvanceProfileCursor((RHProfilePointerList::iterator &)cursor, wanted - size, category);
        }
        dirty = false;
        index = wanted;
    }
    else
    {
        int previous = index;
        if (previous != wanted)
        {
            if (wanted < previous)
            {
                if (wanted < (previous + 1) / 2)
                {
                    SetCurrent(InlineBegin());
                    std::bidirectional_iterator_tag category;
                    RHAdvanceProfileCursor((RHProfilePointerList::iterator &)cursor, wanted, category);
                }
                else
                {
                    std::bidirectional_iterator_tag category;
                    RHAdvanceProfileCursor((RHProfilePointerList::iterator &)cursor, wanted - previous, category);
                }
            }
            else
            {
                if (wanted < (previous + size) / 2)
                    std::advance((std::list<void *>::iterator &)cursor, wanted - previous);
                else
                {
                    SetCurrent(InlineEnd());
                    std::advance((std::list<void *>::iterator &)cursor, wanted - size);
                }
            }
            index = wanted;
        }
    }
    return cursor->data;
}

inline void *&RHActorSequenceList::GetForward(int wanted)
{
    bool invalid = dirty;
    int size = count;
    if (invalid)
    {
        if (wanted <= (size + 1) / 2)
        {
            SetCurrent(InlineBegin());
            std::bidirectional_iterator_tag category;
            RHAdvanceProfileCursor((RHProfilePointerList::iterator &)cursor, wanted, category);
        }
        else
        {
            SetCurrent(InlineEnd());
            std::bidirectional_iterator_tag category;
            RHAdvanceProfileCursor((RHProfilePointerList::iterator &)cursor, wanted - size, category);
        }
        dirty = false;
        index = wanted;
    }
    else
    {
        int previous = index;
        if (previous != wanted)
        {
            if (wanted < previous)
            {
                if (wanted < (previous + 1) / 2)
                {
                    SetCurrent(InlineBegin());
                    std::advance((std::list<void *>::iterator &)cursor, wanted);
                }
                else
                    std::advance((std::list<void *>::iterator &)cursor, wanted - previous);
            }
            else
            {
                if (wanted < (previous + size) / 2)
                    std::advance((std::list<void *>::iterator &)cursor, wanted - previous);
                else
                {
                    SetCurrent(InlineEnd());
                    std::advance((std::list<void *>::iterator &)cursor, wanted - size);
                }
            }
            index = wanted;
        }
    }
    return cursor->data;
}

// FUNCTION: GAME 0x004646e0
char RHElementActor::Instruct(RHSequenceElementCalls *element)
{
    m_149 = 0;
    if (!element->m_10)
    {
        element->Slot0c(0, 1);
        return true;
    }
    element->m_3c = RHActorField<int>(m_50, 0x8c);
    element->m_40 = m_144;
    RHSequenceElementCalls *active = (RHSequenceElementCalls *)m_130;
    RHActorActionCalls *actor = (RHActorActionCalls *)this;
    if (active && active->m_5c == 0)
    {
        if (element->m_5c == 0xb)
            element->m_5c = DeterminePriority(reinterpret_cast<RHSequenceElement *>(element));
        if (m_13c && m_130->m_10 == 0x13 && element->m_10 == 0x14)
            element->Slot0c(5, 1);
        else
            element->FUN_005857c0((RHSequenceElementCalls *)m_130);
        return true;
    }
    if (!FUN_0046b210((RHSequenceElement *)element) || element->m_58 == 5)
    {
        element->Slot0c(5, 1);
        if (element->m_50)
            ((RHSequenceManager *)m_5c)->FUN_0058bb80((RHSequenceElement *)element->m_50);
        return false;
    }
    if (!element->m_58 || element->m_58 == 6)
        return false;
    if (element->m_5c == 0xb)
        element->m_5c = DeterminePriority(reinterpret_cast<RHSequenceElement *>(element));
    if (m_130)
    {
        switch (FUN_0046ad00(m_130, element))
        {
        case 0:
            ((RHSequenceElementCalls *)m_130)->FUN_00585940(element);
            element->Slot0c(5, 1);
            return false;
        case 1:
            element->FUN_005857c0((RHSequenceElementCalls *)m_130);
            return true;
        case 2:
            if (((RHSequenceElementCalls *)m_130)->FUN_005d51b0())
            {
                active = (RHSequenceElementCalls *)m_130;
                m_130 = (RHSequenceElement *)element;
                active->FUN_005857c0(element);
            }
            else
            {
                active = (RHSequenceElementCalls *)m_130;
                ((RHSequence *)active->m_54)->Unk005849e0(m_130, (RHSequenceElement *)element);
            }
            break;
        case 3:
            if (((RHSequenceElementCalls *)m_130)->FUN_005d51b0())
            {
                active = (RHSequenceElementCalls *)m_130;
                m_130 = (RHSequenceElement *)element;
                element->FUN_00585940(active);
                active->Slot0c(6, 1);
            }
            else
            {
                RHActorSequenceCursor *orders = (RHActorSequenceCursor *)m_130;
                while ((int)orders->m_list.size() > 0)
                {
                    delete orders->m_list.back();
                    RHActorSequenceList &list = *(RHActorSequenceList *)&orders->m_list;
                    RHScriptNode *node = list.head->prev;
                    node->prev->next = node->next;
                    node->next->prev = node->prev;
                    operator delete(node);
                    list.dirty = true;
                    --list.count;
                }
                element->FUN_005857c0((RHSequenceElementCalls *)m_130);
            }
            break;
        }
    }
    else
        m_130 = (RHSequenceElement *)element;
    if (m_130 != (RHSequenceElement *)element)
        return false;
    actor->V78(m_130, 0);
    if (m_130 != (RHSequenceElement *)element)
        return true;
    m_140 = 2;
    ((RHSequenceElementCalls *)m_130)->Slot0c(2, 1);
    m_13c = 1;
    RHActorSequenceAccessors *sequence = (RHActorSequenceAccessors *)m_130;
    m_134 = sequence->values.count > 0 ? (RHOrder *)sequence->values.GetForward(0) : 0;
    if (!m_134)
    {
        m_130 = 0;
        element->Slot0c(0, 1);
        return true;
    }
    m_148 = 1;
    return true;
}

#include "RHActorOrderMotion.h"
#include "RHActorMessage.h"
#include "RHMessenger.h"
#include "RHSequenceGenericConstruction.h"
#include "RHSectorLift.h"

RHMessenger *RHUnk00546050();
extern unsigned short g_unk0x6c0fa4;

static __forceinline int ExecutePostureMotion(RHElementActor *actor, RHOrder *order, int animation,
                                              int posture, int state)
{
    int result;
    if ((animation == 8 || animation == 0xc || animation == 0x11) && RHActorMovement(actor)->m_04 != 4)
        result = actor->m_50->PerformAction(order, animation, 0, false);
    else
        result = RHActorOrderMotion(actor, order, animation, 5);
    if (result == 0 || result == 3)
    {
        actor->Unk0046bcf0(posture, state);
        if (animation >= 0x51 && actor->m_elementType == 12)
            RHUnk00546050()->RHUnk005460c0(RHUnk5490f0(0x22));
    }
    return result;
}

// STUB: GAME 0x00464b20
int RHElementActor::Execute(RHOrder *order)
{
    if (m_149)
        return 2;
    if (!order)
        return 3;

    int command = order->m_24;
    int result;
    switch (command)
    {
    case 0:
        result = m_50->PerformAction(order, 0, 0, false);
        if (result == 1)
        {
            Unk0046bcf0(1, 1);
            return 1;
        }
        if (result == 3 && m_130->m_10 != 0xa0 && rand() % 10 == 0)
        {
            m_134->m_24 = 1;
            m_134->FUN_0054e730();
        }
        return 2;
    case 1:
        result = m_50->PerformAction(order, 1, 0, false);
        if (result == 1)
            Unk0046bcf0(1, 1);
        else if (result == 3)
        {
            m_134->m_24 = 0;
            m_134->FUN_0054e730();
        }
        if (m_kind5 == 0x14 && RHActorField<int>(RHActorField<void *>(this, 0xa1c), 0x58) == 1)
        {
            if (result == 0)
                static_cast<RHElementActorNPC *>(this)->FUN_00486f30(1);
            else if (result == 1)
                static_cast<RHElementActorNPC *>(this)->FUN_00486f30(3);
        }
        return 2;
    case 2:
    case 3:
    case 4:
        result = m_50->PerformAction(order, command, 0, false);
        if (command == 3 ? result == 1 : result == 0 || result == 3)
            Unk0046bcf0(1, command == 4 ? 1 : 0);
        return result;
    case 5:
        return ExecutePostureMotion(this, order, 5, 1, 0);
    case 8:
        return ExecutePostureMotion(this, order, 8, 1, 0);
    case 9:
        return ExecutePostureMotion(this, order, 9, 1, 3);
    case 0xb:
        return ExecutePostureMotion(this, order, 0xb, 1, 2);
    case 0xc:
        return ExecutePostureMotion(this, order, 0xc, 1, 0);
    case 0xf:
        return ExecutePostureMotion(this, order, 0xf, 10, 2);
    case 0x11:
        return ExecutePostureMotion(this, order, 0x11, 10, 0);
    case 0x33:
        return ExecutePostureMotion(this, order, 0x33, 1, 3);
    case 0x51:
        return ExecutePostureMotion(this, order, 0x51, 10, 2);
    case 0x52:
        return ExecutePostureMotion(this, order, 0x52, 1, 2);
    case 0x53:
        return ExecutePostureMotion(this, order, 0x53, 10, 2);
    case 0x54:
        return ExecutePostureMotion(this, order, 0x54, 1, 3);
    case 6:
    {
        bool seek = (RHActorMovement(this)->m_88 & 4) != 0;
        if (!seek)
            m_50->Turn();
        RHActorSequenceAccessors *element = reinterpret_cast<RHActorSequenceAccessors *>(m_130);
        RHOrder *following = element->values.count > 1 ? static_cast<RHOrder *>(element->values.Get(1)) : 0;
        if (seek)
            result = PerformSeek(order, following, 6, 1);
        else
            result = m_50->PerformMotion(order, following, 6, 1, RHActorMovement(this)->GetSpeedFactor(), 0, false);
        if (result == 1)
            Unk0046bcf0(1, 2);
        return result;
    }
    case 7:
    {
        RHActorSequenceAccessors *element = reinterpret_cast<RHActorSequenceAccessors *>(m_130);
        if (element->FUN_004671c0() & 4)
            result = PerformSeek(order, static_cast<RHOrder *>(element->FUN_00466ff0()), 7, 1);
        else
        {
            FUN_00467210();
            float speed = RHActorMovement(this)->GetSpeedFactor();
            RHOrder *following = static_cast<RHOrder *>(reinterpret_cast<RHActorSequenceAccessors *>(m_130)->FUN_00466ff0());
            result = m_50->PerformMotion(order, following, 7, 1, speed, 0, false);
        }
        if (result == 1)
            Unk0046bcf0(1, 2);
        return result;
    }
    case 10:
    {
        if (RHActorMovement(this)->m_88 & 4)
        {
            RHActorSequenceAccessors *element = reinterpret_cast<RHActorSequenceAccessors *>(m_130);
            RHOrder *following = element->values.count > 1 ? static_cast<RHOrder *>(element->values.Get(1)) : 0;
            result = PerformSeek(order, following, 10, 2);
        }
        else
        {
            FUN_00467210();
            float speed = RHActorMovement(this)->GetSpeedFactor();
            RHOrder *following = static_cast<RHOrder *>(reinterpret_cast<RHActorSequenceAccessors *>(m_130)->FUN_00466ff0());
            result = m_50->PerformMotion(order, following, 10, 2, speed, 0, false);
        }
        Unk0046bcf0(1, 3);
        if (result == 1)
            Unk0046bcf0(1, 3);
        return result;
    }
    case 0xd:
    case 0x12:
        m_50->Turn();
        result = m_50->PerformAction(order, command, 0, false);
        if (result == 0 || result == 3)
        {
            Unk0046bcf0(command == 0xd ? 10 : 1, 0);
            if (m_elementType == 12)
                RHUnk00546050()->RHUnk005460c0(RHUnk5490f0(0x22));
        }
        else if (command == 0xd && result == 1 && m_elementType == 12 && RHActorField<char>(m_50->m_dc, 0xec))
            RHUnk00546050()->RHUnk005460c0(RHUnk00549250(0x20, this));
        return result;
    case 0x14: case 0x15:
    case 0x23: case 0x26:
    case 0xe4: case 0xe7:
    case 0x128: case 0x129: case 0x12a: case 0x12b:
    {
        if (m_148)
        {
            m_50->SetHeading(RHActorField<unsigned char>(m_50->m_dc, 0xfa));
            order->m_2a = 0;
        }
        static const int doubleStepAnimations[] = {0x23, 0x26, 0x14, 0x15};
        bool doubleStep = command >= 0x128;
        int animation = doubleStep ? doubleStepAnimations[command - 0x128] : command;
        for (int i = 0; i < (doubleStep ? 2 : 1); ++i)
        {
            m_50->Turn();
            RHOrder *following = RHActorMovement(this)->FollowingOrder();
            result = m_50->PerformMotion(order, following, animation, doubleStep ? 2 : 1,
                RHActorMovement(this)->GetSpeedFactor(), 0, false);
            if (result == 3)
                break;
        }
        if ((command == 0x14 || command == 0x15) && result == 1)
            Unk0046bcf0(5, 2);
        return result;
    }
    case 0x13: case 0x16: case 0x17: case 0x18:
    case 0x22: case 0x24: case 0x25: case 0x27:
    case 0xe3: case 0xe5: case 0xe6: case 0xe8:
    case 0xff: case 0x100:
    {
        if (m_148)
        {
            unsigned short heading = RHActorField<unsigned short>(RHActorField<void *>(m_50->m_f0, 0x10), 0xfa);
            m_50->SetHeading(command == 0x100 ? heading - 8 : heading);
            if (command == 0xff || command == 0x100)
                FUN_00462940(9);
        }
        m_50->Turn();
        result = m_50->PerformMotion(order, RHActorMovement(this)->FollowingOrder(), command, 5, 1.0f, 0, false);
        switch (command)
        {
        case 0x13:
            if (result == 0 || result == 3)
                Unk0046bcf0(5, 2);
            if (result == 3)
            {
                m_50->SetPoint(RHActorField<SBGeoPoint2D>(m_50->m_f0, 0x94));
                Position()->FUN_0055f290();
            }
            break;
        case 0x16:
            if (!result)
            {
                m_50->SetPoint(RHActorField<SBGeoPoint2D>(m_50->m_f0, 0x94));
                Position()->FUN_0055f290();
                Unk0046bcf0(m_elementType == 12 ? 10 : 1, 0);
            }
            break;
        case 0x18:
            if (!result)
            {
                Unk0046bcf0(5, 2);
                m_50->SetPoint(RHActorField<SBGeoPoint2D>(m_50->m_f0, 0x20));
                Position()->FUN_0055f290();
            }
            break;
        case 0x17: case 0x27: case 0xe8:
            if (!result || result == 3)
                Unk0046bcf0(1, 0);
            break;
        case 0x22: case 0xe3:
        case 0x25: case 0xe6:
            if (result == 3 || (!result && (command == 0x22 || command == 0xe3)))
                Unk0046bcf0(4, 2);
            if (result == 3)
            {
                int offset = command == 0x22 || command == 0xe3 ? 0x94 : 0x20;
                reinterpret_cast<RHActorPositionCalls *>(Position())->FUN_00464530(RHActorField<SBGeoPoint2D>(m_50->m_f0, offset));
                Position()->FUN_0055f290();
            }
            break;
        case 0x24: case 0xe5:
            if (result == 0)
                Unk0046bcf0(m_elementType == 12 ? 10 : 1, 0);
            else if (result == 1)
            {
                reinterpret_cast<RHActorPositionCalls *>(Position())->FUN_00464530(RHActorField<SBGeoPoint2D>(m_50->m_f0, 0x94));
                Position()->FUN_0055f290();
            }
            break;
        case 0xff:
            if (result == 3)
                Unk0046bcf0(m_elementType == 12 ? 10 : 1, 0);
            else if (!result)
            {
                m_50->SetPoint(RHActorField<SBGeoPoint2D>(m_50->m_f0, 0x94));
                RHUnk0057d490 *area = RHActorField<RHUnk0057d490 *>(m_50->m_f0, 0xc);
                m_50->SetObstacleAndMaterial(area->FUN_0057d800(RHActorField<SBGeoPoint2D>(m_50->m_f0, 0x18)));
                m_50->m_3c = RHActorField<SBGeoPoint2D>(m_50->m_f0, 0x18);
                m_50->ResetTarget(RHActorField<SBGeoPoint2D>(m_50->m_f0, 0x18));
                Position()->FUN_0055f290();
                reinterpret_cast<RHMobilePosition *>(Position())->FUN_0055fc20(true);
            }
            break;
        case 0x100:
            if (!result)
            {
                Unk0046bcf0(5, 2);
                RHUnk0057d490 *area = RHActorField<RHUnk0057d490 *>(m_50->m_f0, 0x10);
                m_50->SetHeadingInstantly(RHActorField<unsigned short>(area, 0xfa) & 15);
                m_50->SetObstacleAndMaterial(area->FUN_0057d800(RHActorField<SBGeoPoint2D>(m_50->m_f0, 0x20)));
                m_50->SetPoint(RHActorField<SBGeoPoint2D>(m_50->m_f0, 0x20));
                m_50->m_28 = m_50->m_c;
                m_50->m_3c = m_50->m_20;
                Position()->FUN_0055f290();
                reinterpret_cast<RHMobilePosition *>(Position())->FUN_0055fc20(false);
            }
            break;
        }
        return result;
    }
    case 0x32:
    {
        bool turning = m_130->m_10 == 0x1c ? m_50->TurnFast() : m_50->Turn();
        m_50->PerformAction(order, command, 0, false);
        return turning ? 2 : 3;
    }
    case 0x11c:
    case 0x11d:
    case 0x11e:
    case 0x11f:
    {
        int animation = m_130->Unk00587160(0x15);
        int mode = command == 0x11d ? 1 : command == 0x11f ? 12 : 0;
        result = m_50->PerformAction(order, animation, mode, false);
        if (command == 0x11e && result == 3)
        {
            RHUnk005866a0 *element = new RHUnk005866a0(g_unk0x6c0fa4, 0xa7, this);
            element->Unk00586ed0(0x15, animation);
            reinterpret_cast<RHSequenceManager *>(FUN_00466fe0())->Unk0058a940("", 0, element);
        }
        return command == 0x11f ? 2 : result;
    }
    case 0x124:
        return 2;
    case 0x125:
    {
        RHActorSequenceAccessors *element = reinterpret_cast<RHActorSequenceAccessors *>(m_130);
        RHUnk0051aa00 *door = static_cast<RHUnk0051aa00 *>(element->FUN_00467180());
        RHSectorLift *lift = static_cast<RHSectorLift *>(element->FUN_00467190());
        if (FUN_00467200() != door->SecondSector())
            return 5;
        if (door->m_88 == 4)
        {
            if (!lift->FUN_0057dec0())
                return 2;
            reinterpret_cast<RHActorAreaCalls *>(lift)->FUN_0057df20(this, true);
        }
        else
        {
            if (!lift->FUN_0057def0())
                return 2;
            reinterpret_cast<RHActorAreaCalls *>(lift)->FUN_0057dfc0(this, true);
        }
        return 3;
    }
    case 0x126:
        if (reinterpret_cast<RHActorSequenceAccessors *>(m_130)->FUN_004671c0() & 4)
        {
            for (int i = 0; i < 2; ++i)
            {
                RHOrder *following = static_cast<RHOrder *>(reinterpret_cast<RHActorSequenceAccessors *>(m_130)->FUN_00466ff0());
                result = PerformSeek(order, following, command, 2);
            }
        }
        else
        {
            for (int i = 0; i < 2; ++i)
            {
                FUN_00467210();
                float speed = RHActorMovement(this)->GetSpeedFactor();
                RHOrder *following = static_cast<RHOrder *>(reinterpret_cast<RHActorSequenceAccessors *>(m_130)->FUN_00466ff0());
                result = m_50->PerformMotion(order, following, 7, 2, speed, 0, false);
            }
        }
        if (result == 1)
            Unk0046bcf0(1, 2);
        return result;
    case 0x127:
        if (FUN_00467220())
            FUN_0046d5f0(FUN_00467220(), Position()->FUN_004671d0() != 0);
        else
            Position()->FUN_004671e0(1);
        RHUnk00546050()->RHUnk005460c0(RHUnk5490f0(0x21));
        return 3;
    case 0x148:
        if (m_165)
            return 3;
        RefreshSeek(m_150, reinterpret_cast<RHActorSequenceAccessors *>(m_130)->FUN_004671a0());
        return 2;
    default:
        return 4;
    }
}

// FUNCTION: GAME 0x00466ff0
void *RHActorSequenceAccessors::FUN_00466ff0()
{
    if (values.count > 1)
        return values.Get(1);
    return 0;
}

void EmitRHActorSequenceSecond(RHActorSequenceAccessors *sequence)
{
    sequence->FUN_00466ff0();
}

// FUNCTION: GAME 0x00467180
void *RHActorSequenceAccessors::FUN_00467180() const
{
    return *(void *const *)((const char *)this + 0x7c);
}

// FUNCTION: GAME 0x00467190
void *RHActorSequenceAccessors::FUN_00467190() const
{
    return *(void *const *)((const char *)this + 0x78);
}

// FUNCTION: GAME 0x004671a0
int RHActorSequenceAccessors::FUN_004671a0() const
{
    return *(const int *)((const char *)this + 0x94);
}

// FUNCTION: GAME 0x004671b0
int RHElement::FUN_004671b0() const
{
    return *(const int *)((const char *)this + 0xc);
}

// FUNCTION: GAME 0x004671c0
unsigned RHActorSequenceAccessors::FUN_004671c0() const
{
    return *(const unsigned *)((const char *)this + 0x88);
}

// FUNCTION: GAME 0x004671d0
char RHBonusInfoBase::FUN_004671d0() const
{
    return *((const char *)this + 0xf4);
}

// FUNCTION: GAME 0x004671e0
void RHBonusInfoBase::FUN_004671e0(char value)
{
    *((char *)this + 0xfd) = value;
    if (!value) {
        *((char *)this + 0xfe) = 0;
        *((char *)this + 0xfc) = 0;
    }
}

// FUNCTION: GAME 0x00467200
RHSector *RHElementActor::FUN_00467200() const
{
    return static_cast<RHSector *>(m_50->m_dc);
}

// FUNCTION: GAME 0x00467210
bool RHElementActor::FUN_00467210()
{
    return ((RHPositionInterface *)((char *)Info() + 4))->Turn();
}

// FUNCTION: GAME 0x00467220
void *RHElementActor::FUN_00467220() const
{
    return *(void *const *)((const char *)Info() + 0xf4);
}

extern float g_unk0x006777c4;

// Local placement, register scheduling, and cleanup remain unmatched.
// STUB: GAME 0x00467230
void RHElementActor::ExecuteImmediately(RHSequenceElement *element)
{
    switch (element->m_10)
    {
    case 24:
    {
        RHUnk00613e90 unused;
        RHActorTransientList areas;
        SBGeoPoint2D point;
        RHUnk00613e90 origin;
        RHUnk00613e90 destination;
        RHUnk00613e90 step;
        FUN_0046bcb0(8);
        ((RHActorEngineFlags *)g_pEngine)->m_4d98 |= 1;
        point = static_cast<RHSequenceElementMovement *>(element)->m_6c;
        bool same = point == *(SBGeoPoint2D *)((char *)Info() + 0x24);
        bool draw;
        int effect;
        if (Type() == 12 && !same)
        {
            draw = !((RHUnk004679c0 *)this)->FUN_004679c0(FUN_004679b0(), 20);
            if (draw)
            {
                FUN_00478c20(destination, false);
                FUN_00478ae0(origin);
                RHUnk00613e90 delta = destination.FUN_005df550(origin);
                RHUnk00613e90 scaled;
                scaled.FUN_00467990(delta.m_0 * g_actorStepScale, delta.m_4 * g_actorStepScale, delta.m_8 * g_actorStepScale);
                origin.m_0 -= g_unk0x006777c4;
                origin.m_4 -= g_unk0x006777c4;
                step = scaled;
                for (unsigned i = 0; i < 5; ++i)
                {
                    switch (i)
                    {
                    case 0:
                    case 4: effect = 4; break;
                    case 1:
                    case 3: effect = 12; break;
                    case 2: effect = 20; break;
                    }
                    unsigned short layer = *(unsigned short *)((char *)Info() + 0xde);
                    ((RHTitbits *)g_unk0x6c10e8)->AddTitbit(*(const RHUnk00613e90 *)&origin, layer, (RHtitbitKind)1, 0, effect, 0, false, -1);
                    origin.m_0 += step.m_0;
                    origin.m_4 += step.m_4;
                    origin.m_8 += step.m_8;
                }
            }
        }
        void *area;
        int layer = 100;
        unsigned short cell = Grid()->FUN_004e9800(point, area, layer);
        if (cell != 0xffff)
        {
            SBGeoBoundingBox2D box = ((SBGeoBoundingBox2D *)((RHPositionInterface *)Position())->Unk0055fa10(*(int *)((char *)Position() + 0x88)))->FUN_006090d0(SBGeoVector2D(point));
            if (Grid()->FUN_004f5e50(box.m_p1, point, layer))
                point = box.FUN_00608f40();
            else
                cell = 0xffff;
        }
        if (cell != 0xffff)
        {
            void *projection = ((RHUnk0057d490 *)area)->FUN_0057d800(point);
            ((RHActorPositionCalls *)Position())->FUN_00464530(point);
            *(unsigned short *)((char *)Position() + 0xda) = (unsigned short)layer;
            FUN_00462700(cell);
            m_50->SetObstacleAndMaterial(static_cast<RHUnk005a3450 *>(projection));
            Position()->FUN_0055f290();
            Info()->FUN_005bd560(0, true);
            void *current = *(void **)((char *)Info() + 0xe0);
            if ((char)(*(unsigned *)((char *)current + 0x30) >> 9) & 1)
            {
                switch (*(int *)((char *)current + 0xf0))
                {
                case 2: Unk0046bcf0(4, 0); break;
                case 3: Unk0046bcf0(5, 0); break;
                }
            }
            if (Type() == 12)
            {
                RHElementActor *related = *(RHElementActor **)((char *)this + 0x5cc);
                if (related)
                    related->CopyPositionMapEtc(this, false);
                related = *(RHElementActor **)((char *)this + 0x254);
                if (related)
                    related->CopyPositionMapEtc(this, false);
            }
        }
        if (Type() == 12 && !same && draw)
        {
            FUN_00478c20(destination, false);
            FUN_00478ae0(origin);
            RHUnk00613e90 delta = destination.FUN_005df550(origin);
            RHUnk00613e90 scaled;
            scaled.m_8 = delta.m_8 * g_actorStepScale;
            scaled.m_4 = delta.m_4 * g_actorStepScale;
            scaled.m_0 = delta.m_0 * g_actorStepScale;
            step = scaled;
            origin.m_0 -= g_unk0x006777c4;
            origin.m_4 -= g_unk0x006777c4;
            for (unsigned i = 0; i < 5; ++i)
            {
                switch (i)
                {
                case 0:
                case 4: effect = 4; break;
                case 1:
                case 3: effect = 12; break;
                case 2: effect = 20; break;
                }
                unsigned short layer = *(unsigned short *)((char *)Info() + 0xde);
                ((RHTitbits *)g_unk0x6c10e8)->AddTitbit(*(const RHUnk00613e90 *)&origin, layer, (RHtitbitKind)1, 0, effect, 0, false, -1);
                origin.m_0 += step.m_0;
                origin.m_4 += step.m_4;
                origin.m_8 += step.m_8;
            }
        }
        ((RHScriptBatchCalls *)this)->Unk00464630();
        break;
    }
    case 170:
        Info()->FUN_005bd650(element->Unk00587160(37), element->Unk00587160(38));
        element->SetState(0, true);
        break;
    case 171:
        Info()->FUN_005bd7b0(element->Unk00587160(37));
        element->SetState(0, true);
        break;
    case 15:
        if (((char *)this)[0xa8 + 0x58])
        {
            RHElementActor *saved = g_unk0x6c100c;
            g_unk0x6c100c = this;
            FUN_004033b0(element->Unk00587160(3), element->Unk00587160(4), element->Unk00587160(5));
            g_unk0x6c100c = saved;
        }
        else
            SBAssert(0, "P:\\Robin Hood\\RHelementactor.cpp", 2948,
                     // STRING: GAME 0x006ae230
                     "Can't process a send message command on a npc without a script class");
        element->SetState(0, true);
        break;
    }
}

// FUNCTION: GAME 0x00467990
void RHUnk00613e90::FUN_00467990(float x, float y, float z)
{
    m_0 = x;
    m_4 = y;
    m_8 = z;
}

// FUNCTION: GAME 0x004679b0
const SBGeoPoint2D &RHElementActor::FUN_004679b0() const
{
    return *(SBGeoPoint2D *)((char *)Info() + 0x24);
}

// FUNCTION: GAME 0x004679c0
bool RHUnk004679c0::FUN_004679c0(SBGeoPoint2D point, unsigned short value)
{
    bool result = m_580 > 0;
    if (!(m_584 == *(SBGeoPoint2D *)(m_info + 0x24)))
    {
        m_584 = point;
        m_580 = value;
        m_582 = value;
    }
    return result;
}

// Parked: movement/interaction branches and original EH scheduling remain incomplete.
// STUB: GAME 0x00467a50
void RHElementActor::Translate(RHSequenceElement *element, RHcommand command)
{
    int selected = command ? command : element->m_10;
    RHActorTranslationSequenceCalls *sequence = (RHActorTranslationSequenceCalls *)element;
    switch (selected)
    {
    case 2:
    {
        RHSequenceElementMovement *movement = reinterpret_cast<RHSequenceElementMovement *>(element);
        RHElement *other = static_cast<RHElement *>(movement->m_84);
        if (!movement->m_78)
        {
            if (other->m_50->m_20.Unk005fc110(movement->m_6c).FUN_005fc700(1.0f) < movement->m_8c + 5.0f)
                movement->SetState(0, true);
            else
                movement->SetState(6, true);
        }
        else if (other->GetSector() == movement->m_78)
            movement->SetState(0, true);
        else
            movement->SetState(6, true);
        break;
    }
    case 0xb1:
        RefreshSeek(m_150, reinterpret_cast<RHSequenceElementMovement *>(element)->m_94);
        break;
    case 0x15:
    case 0x14:
    {
        RHSequenceElementMovement *movement = reinterpret_cast<RHSequenceElementMovement *>(element);
        if (selected == 0x15 && movement->m_84 == this)
        {
            movement->SetState(0, true);
            if (m_15c)
            {
                static_cast<RHSequenceManager *>(m_5c)->Launch("", 0, m_15c);
                m_15c = 0;
            }
            else if (movement->m_68)
            {
                static_cast<RHSequenceManager *>(m_5c)->Launch("", 0, movement->m_68);
                movement->m_68 = 0;
            }
            break;
        }
        if (!m_64->FUN_004f5750(const_cast<SBGeoBoundingBox2D &>(m_50->GetMoveBoxMap()), m_50->Layer()))
        {
            SBGeoBoundingBox2D bounds(m_50->GetMoveBoxMap());
            bounds.SetValue0(bounds.Value0() - 0.5f);
            bounds.SetValue4(bounds.Value4() - 0.5f);
            bounds.SetValue8(bounds.Value8() + 0.5f);
            bounds.SetValueC(bounds.ValueC() + 0.5f);
            if (m_64->FUN_004f5890(bounds, m_50->Layer()))
            {
                reinterpret_cast<RHActorPositionCalls *>(Position())->FUN_00464530(bounds.FUN_00608f40());
                Position()->FUN_0055f290();
            }
        }
        if (movement->m_84 == this)
        {
            movement->SetState(0, true);
            break;
        }
        if (m_50->m_88 == 0x17 && m_elementType == 12)
        {
            static_cast<RHElementActorPC *>(this)->HeroSpeaking(14, 0, 255);
            movement->SetState(5, true);
            break;
        }
        if (IsDead())
        {
            SBAssert(0, "P:\\Robin Hood\\RHelementactor.cpp", 3106,
                     // STRING: GAME 0x006ae278
                     "VERBOTEN: Dead man walking !");
            break;
        }
        if (selected != 0x15)
            DetermineMovementAnimation(movement);
        unsigned flags = movement->m_88;
        if (flags & 2)
        {
            m_50->m_fd = 0;
            m_50->m_fe = 0;
            m_50->m_fc = 0;
        }
        if (selected == 0x14)
        {
            if (RHActorField<unsigned>(GetSector(), 0x30) & 0x2000)
            {
                if (!(flags & 4) || movement->m_4c)
                {
                    reinterpret_cast<RHActorPositionCalls *>(Position())->FUN_00464530(movement->m_6c);
                    Position()->FUN_0055f290();
                    movement->SetState(0, true);
                }
                else if (m_15c && !movement->m_84)
                    static_cast<RHSequenceManager *>(m_5c)->Launch("", 0, m_15c);
                else
                {
                    RHOrder *order = new RHOrder;
                    order->m_24 = 0x148;
                    movement->FUN_00585970(order);
                }
            }
            else if (flags & 3)
            {
                RHOrder *order = new RHOrder;
                order->m_24 = movement->m_94;
                order->m_14 = movement->m_6c;
                order->m_float04 = movement->m_8c;
                if (!(flags & 4) || !(flags & 0x400))
                    order->m_30 = static_cast<RHElement *>(movement->m_84);
                order->m_29 = (flags >> 4) & 1;
                movement->FUN_00585970(order);
                movement->m_10 = 0x16;
                PostProcessPath(movement);
            }
            break;
        }
        if (movement->m_68)
        {
            FUN_0046c8e0(movement->m_68);
            movement->m_68 = 0;
        }
        m_160 = movement->m_8c;
        if (movement->m_84)
        {
            m_165 = false;
            if (m_160 < g_unk0x006777c4)
                m_160 = 4.0f;
            m_14c = 25;
            RefreshSeek(static_cast<RHElement *>(movement->m_84), movement->m_94);
        }
        else
        {
            m_165 = true;
            m_16c = movement->m_74;
            m_168 = static_cast<RHSector *>(movement->m_78);
            FUN_0046c6b0(movement->m_6c, movement->m_94);
        }
        movement->m_10 = 0x14;
        movement->m_88 = flags | 4;
        break;
    }
    case 18:
    {
        RHOrder *order = new RHOrder;
        order->m_24 = 0x124;
        sequence->FUN_00585970(order);
        break;
    }
    case 0x13:
    {
        RHSequenceElementMovement *movement = (RHSequenceElementMovement *)element;
        RHUnk0051aa00 *door = (RHUnk0051aa00 *)movement->m_7c;
        RHSector *firstSector = door->m_10;
        Position()->FUN_004671e0(0);
        int kind = door->m_88;
        if ((unsigned)kind > 8)
            break;
        bool passage = kind == 0 || kind == 3 || kind == 7 || kind == 8;
        bool special = false;
        if (passage)
        {
            DetermineMovementAnimation(movement);
            special = movement->m_94 == 0xc9;
        }
        bool reverse = RHActorField<RHSector *>(Info(), 0xe0) != firstSector;
        if (!door->FUN_0051abe0(reverse, this, true, false, passage && (movement->m_88 & 2)))
        {
            sequence->SetState(5, true);
            break;
        }
        if (kind == 1 || kind == 2)
            DetermineMovementAnimation(movement);
        RHActorField<RHUnk0051aa00 *>(Info(), 0xf4) = door;
        RHActorField<bool>(Info(), 0xf8) = reverse;
        if (passage)
        {
            RHOrder *order = new RHOrder;
            order->m_14 = door->m_94;
            order->m_24 = movement->m_94;
            order->m_29 = special;
            sequence->FUN_00585970(order);
            order = new RHOrder;
            order->m_24 = 0x127;
            sequence->FUN_00585970(order);
            RHSector *destination = reverse ? door->m_10 : door->m_0c;
            if (Type() == 12 && RHActorField<bool>(destination, 0xec) && RHActorField<int>(element, 0x3c) != 10)
            {
                movement->SetActionRecursive(16);
                order = new RHOrder;
                order->m_24 = 13;
                sequence->FUN_00585970(order);
                order = new RHOrder;
                order->m_14 = reverse ? door->m_20 : door->m_18;
                order->m_24 = 16;
            }
            else
            {
                order = new RHOrder;
                order->m_14 = reverse ? door->m_20 : door->m_18;
                order->m_24 = movement->m_94;
                order->m_29 = special;
            }
            sequence->FUN_00585970(order);
            order = new RHOrder;
            order->m_24 = 0x127;
            sequence->FUN_00585970(order);
        }
        else if (kind == 1 || kind == 2)
            FUN_00469300(movement, reverse);
        else
        {
            switch (RHActorField<int>(firstSector, 0xf0))
            {
            case 1: FUN_0046a900(sequence, kind != 5, reverse); break;
            case 2: FUN_00469770(movement, kind != 5, reverse); break;
            case 3: TranslatePassDoorWall(movement, kind != 5, reverse); break;
            }
        }
        break;
    }
    case 160:
    case 161:
    case 169:
    {
        if (selected == 160)
            m_14c = element->Unk00587160(2);
        RHOrder *order = new RHOrder;
        int posture = RHActorField<int>(element, 0x3c);
        int action = RHActorField<int>(element, 0x40);
        switch (posture)
        {
        case 1: order->m_24 = 0; break;
        case 3: order->m_24 = 0x30; break;
        case 4:
        case 5: order->m_24 = 0x124; break;
        case 8: order->m_24 = 0x9f; break;
        case 10: order->m_24 = 0x0e; break;
        case 12:
            order->m_24 = action >= 4 && action <= 6 ? 0x71 :
                action >= 7 && action <= 11 ? 0x6a : 0x2f;
            break;
        case 13:
            order->m_24 = action >= 4 && action <= 6 ? 0x74 :
                ((action >= 7 && action <= 11) || action == 15) ? 0x6d : 0x2d;
            break;
        }
        sequence->FUN_00585970(order);
        break;
    }
    case 164:
    case 165:
    case 166:
    case 167:
    {
        RHOrder *order = new RHOrder;
        order->m_24 = 0x11c + selected - 164;
        order->m_2a = 0;
        sequence->FUN_00585970(order);
        break;
    }
    }
}

// FUNCTION: GAME 0x00468ee0
SBGeoVector2D RHElementActor::FUN_00468ee0(int value) const
{
    return Position()->FUN_00468f10(value);
}

// GLOBAL: GAME 0x006777c8
float g_unk0x006777c8 = 0.03f;

#include "RHSectorLift.h"

// STUB: GAME 0x00468f40
void RHElementActor::DetermineMovementAnimation(RHSequenceElementMovement *value)
{
    unsigned flags = RHActorField<unsigned>(value, 0x88);
    int animation = RHActorField<int>(value, 0x94);
    RHSectorLift *sector = RHActorField<RHSectorLift *>(Info(), 0xe0);
    bool fast = (flags >> 15) & 1;
    switch (RHActorField<int>(value, 0x3c))
    {
    case 1:
        if (sector->LiftFlag() & 1)
            animation = sector->FUN_0057dcf0(animation);
        else
        {
            switch (m_144)
            {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 16:
            case 17:
                switch (animation)
                {
                case 7:
                    animation = 6;
                    break;
                case 303:
                    if ((RHActorField<unsigned>(this, 4) & 0xf) == 0xc)
                        animation = 6;
                    break;
                case 304:
                    if ((RHActorField<unsigned>(this, 4) & 0xf) == 0xc)
                        animation = 10;
                    break;
                case 16:
                case 20:
                case 21:
                case 35:
                case 38:
                case 201:
                case 296:
                case 297:
                case 298:
                case 299:
                    if (fast)
                        animation = 10;
                    else
                        animation = 6;
                    break;
                }
                break;
            case 12:
            case 13:
            case 14:
                animation = 0x131;
                break;
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 15:
                if (fast)
                    animation = 0x130;
                else
                    animation = 0x12f;
                break;
            }
        }
        if (animation == 187)
            animation = 6;
        break;
    case 11:
        animation = 187;
        break;
    case 10:
        animation = 16;
        break;
    case 15:
        RHActorField<unsigned>(value, 0x88) = flags | 0x10;
        animation = 0xc9;
        break;
    case 4:
    case 5:
    {
        SBGeoPoint2D from;
        SBGeoPoint2D to;
        SBGeoVector2D liftDirection;
        SBGeoVector2D moveDirection;
        from = sector->m_104->m_20;
        to = sector->m_100->m_20;
        liftDirection = to.Unk005fc110(from);
        moveDirection = RHActorField<SBGeoPoint2D>(value, 0x6c).Unk005fc110(RHActorField<SBGeoPoint2D>(Info(), 0x24));
        if (liftDirection.FUN_005fc660(moveDirection) >= 0.0f)
            animation = sector->FUN_0057dd90(animation);
        else
            animation = sector->FUN_0057dcf0(animation);
        break;
    }
    case 14:
    case 20:
        break;
    default:
        if (sector->LiftFlag() & 1)
            animation = sector->FUN_0057dcf0(animation);
        break;
    }
    RHActorField<int>(value, 0x94) = animation;
}

// STUB: GAME 0x00469300
void RHElementActor::FUN_00469300(RHUnk00588530 *sequence, bool reverse)
{
    RHUnk0051aa00 *door = (RHUnk0051aa00 *)sequence->m_7c;
    m_1a4 = reverse;
    if (reverse)
    {
        unsigned type = RHActorField<unsigned>(this, 4) & 15;
        if ((char)type == 12)
            ((RHUnk005fc3b0 &)door->m_20.Unk005fc110(door->m_94)).Unk005fc6a0(1.0f);
        RHOrder *approach = new RHOrder;
        approach->m_14 = door->m_94;
        approach->m_24 = sequence->m_94;
        ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(approach);
        type = RHActorField<unsigned>(this, 4) & 15;
        if ((char)type == 12)
        {
            RHOrder *duration = new RHOrder;
            duration->m_24 = 0x132;
            duration->m_2a = 1;
            duration->m_float04 = ((RHUnk005fc3b0 &)door->m_94.Unk005fc110(door->m_18)).Unk005fc6a0(1.0f) * g_unk0x006777c8;
            ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(duration);
        }
        RHOrder *enter = new RHOrder;
        enter->m_24 = 0x127;
        ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(enter);
        RHOrder *cross = new RHOrder;
        cross->m_14 = door->m_20;
        cross->m_24 = sequence->m_94;
        cross->m_2a = 0;
        ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(cross);
        if (door->m_88 == 2)
        {
            RHOrder *finish = new RHOrder;
            finish->m_14 = door->m_20;
            finish->m_24 = 0x26;
            finish->m_29 = 1;
            ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(finish);
        }
        RHOrder *leave = new RHOrder;
        leave->m_24 = 0x127;
        ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(leave);
    }
    else
    {
        unsigned type = RHActorField<unsigned>(this, 4) & 15;
        if ((char)type == 12)
            ((RHUnk005fc3b0 &)door->m_20.Unk005fc110(door->m_94)).Unk005fc6a0(1.0f);
        RHOrder *approach = new RHOrder;
        approach->m_14 = door->m_94;
        approach->m_24 = sequence->m_94;
        approach->m_2a = 0;
        ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(approach);
        type = RHActorField<unsigned>(this, 4) & 15;
        if ((char)type == 12)
        {
            RHOrder *duration = new RHOrder;
            duration->m_24 = 0x132;
            duration->m_2a = 1;
            duration->m_float04 = ((RHUnk005fc3b0 &)door->m_94.Unk005fc110(door->m_20)).Unk005fc6a0(1.0f) * g_unk0x006777c8;
            ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(duration);
        }
        RHOrder *enter = new RHOrder;
        enter->m_24 = 0x127;
        ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(enter);
        RHOrder *cross = new RHOrder;
        cross->m_14 = door->m_18;
        cross->m_24 = sequence->m_94;
        ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(cross);
        RHOrder *leave = new RHOrder;
        leave->m_24 = 0x127;
        ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(leave);
    }
}

// STUB: GAME 0x00469770
void RHElementActor::FUN_00469770(RHUnk00588530 *sequence, bool first, bool reverse)
{
    RHUnk0051aa00 *door = (RHUnk0051aa00 *)sequence->m_7c;
    m_1a4 = reverse;
    RHOrder *order;
    if (first)
    {
        if (reverse)
        {
            order = new RHOrder;
            order->m_14 = door->m_94;
            order->m_24 = 6;
            unsigned type = RHActorField<unsigned>(this, 4) & 31;
            if ((char)type == 20)
            {
                if (RHActorField<bool>(this, 0xa2c))
                    order->m_float04 = (float)abs((int)(short)((RHSprite *)Info())->FUN_005bddb0(230));
                else
                    order->m_float04 = (float)abs((int)(short)((RHSprite *)Info())->FUN_005bddb0(37));
            }
            else
            {
                int duration = (short)((RHSprite *)Info())->FUN_005bddb0(37);
                duration += (short)((RHSprite *)Info())->FUN_005bddb0(13);
                order->m_float04 = (float)abs(duration);
            }
            order->m_29 = 1;
            ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(order);
            order = new RHOrder;
            order->m_24 = 50;
            order->m_29 = 1;
            ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(order);
            type = RHActorField<unsigned>(this, 4) & 15;
            if ((char)type == 12)
            {
                order = new RHOrder;
                order->m_24 = 13;
                order->m_29 = 1;
                ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(order);
            }
            order = new RHOrder;
            order->m_14 = door->m_94;
            type = RHActorField<unsigned>(this, 4) & 31;
            order->m_24 = (char)type == 20 && RHActorField<bool>(this, 0xa2c) ? 230 : 37;
            order->m_29 = 1;
            order->m_2a = 0;
            ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(order);
            order = new RHOrder;
            order->m_24 = 0x127;
            ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(order);
            order = new RHOrder;
            order->m_14 = door->m_20;
            order->m_24 = 38;
            order->m_29 = 1;
            order->m_2a = 0;
            ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(order);
        }
        else
        {
            order = new RHOrder;
            order->m_14 = door->m_94;
            order->m_24 = 35;
            order->m_2a = 0;
            order->m_float04 = 45.0f;
            ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(order);
            order = new RHOrder;
            order->m_14 = door->m_94;
            unsigned type = RHActorField<unsigned>(this, 4) & 31;
            order->m_24 = (char)type == 20 && RHActorField<bool>(this, 0xa2c) ? 229 : 36;
            order->m_2a = 0;
            ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(order);
            type = RHActorField<unsigned>(this, 4) & 15;
            if ((char)type == 12)
            {
                if (!RHActorField<bool>(door->m_0c, 0xec))
                {
                    order = new RHOrder;
                    order->m_24 = 18;
                    ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(order);
                }
                else
                    sequence->SetActionRecursive(16);
            }
            order = new RHOrder;
            order->m_24 = 0x127;
            ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(order);
            type = RHActorField<unsigned>(this, 4) & 15;
            if ((char)type == 12 && RHActorField<bool>(door->m_0c, 0xec))
            {
                order = new RHOrder;
                order->m_14 = door->m_18;
                order->m_24 = 16;
            }
            else
            {
                order = new RHOrder;
                order->m_14 = door->m_18;
                order->m_24 = 6;
            }
            ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(order);
            order = new RHOrder;
            order->m_24 = 0x127;
            ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(order);
        }
    }
    else
    {
        if (reverse)
        {
            order = new RHOrder;
            order->m_14 = door->m_94;
            order->m_24 = 6;
            order->m_float04 = (float)(short)((RHSprite *)Info())->FUN_005bddb0(34);
            ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(order);
            order = new RHOrder;
            order->m_14 = door->m_94;
            unsigned type = RHActorField<unsigned>(this, 4) & 31;
            order->m_24 = (char)type == 20 && RHActorField<bool>(this, 0xa2c) ? 227 : 34;
            order->m_2a = 0;
            ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(order);
            order = new RHOrder;
            order->m_24 = 0x127;
            ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(order);
            order = new RHOrder;
            order->m_14 = door->m_20;
            order->m_24 = 35;
            order->m_2a = 0;
            ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(order);
            order = new RHOrder;
            order->m_24 = 0x127;
            ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(order);
        }
        else
        {
            order = new RHOrder;
            order->m_14 = door->m_94;
            order->m_24 = 38;
            order->m_2a = 0;
            ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(order);
            order = new RHOrder;
            order->m_14 = door->m_94;
            unsigned type = RHActorField<unsigned>(this, 4) & 31;
            order->m_24 = (char)type == 20 && RHActorField<bool>(this, 0xa2c) ? 232 : 39;
            order->m_2a = 0;
            ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(order);
            order = new RHOrder;
            order->m_24 = 0x127;
            ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(order);
            type = RHActorField<unsigned>(this, 4) & 15;
            if ((char)type == 12 && RHActorField<bool>(door->m_0c, 0xec))
            {
                sequence->SetActionRecursive(16);
                order = new RHOrder;
                order->m_24 = 13;
                ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(order);
                order = new RHOrder;
                order->m_14 = door->m_18;
                order->m_24 = 16;
            }
            else
            {
                order = new RHOrder;
                order->m_14 = door->m_18;
                order->m_24 = 6;
            }
            ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(order);
            order = new RHOrder;
            order->m_24 = 0x127;
            ((RHActorTranslationSequenceCalls *)sequence)->FUN_00585970(order);
        }
    }
}

// STUB: GAME 0x0046a000
void RHElementActor::TranslatePassDoorWall(RHSequenceElementMovement *sequence, bool first, bool reverse)
{
    RHUnk0051aa00 *door = (RHUnk0051aa00 *)sequence->m_7c;
    m_1a4 = reverse;
    RHOrder *order;
    if (first)
    {
        if (reverse)
        {
            if (door->m_88 != 6)
            {
                order = new RHOrder;
                order->m_14 = door->m_94;
                order->m_24 = 6;
                int duration = (short)m_50->FUN_005bddb0(0x18);
                duration += (short)m_50->FUN_005bddb0(0xd);
                order->m_float04 = (float)abs(duration);
                order->m_29 = 1;
                sequence->FUN_00585970(order);
                order = new RHOrder;
                order->m_24 = 0x32;
                order->m_29 = 1;
                sequence->FUN_00585970(order);
                if (Type() == 12)
                {
                    order = new RHOrder;
                    order->m_24 = 0xd;
                    order->m_29 = 1;
                    sequence->FUN_00585970(order);
                }
                order = new RHOrder;
                order->m_14 = door->m_94;
                order->m_24 = 0x18;
                order->m_29 = 1;
                order->m_2a = 0;
                sequence->FUN_00585970(order);
            }
            else
            {
                order = new RHOrder;
                order->m_14 = door->m_94;
                order->m_24 = 6;
                order->m_float04 = (float)abs((int)(short)m_50->FUN_005bddb0(0x100));
                sequence->FUN_00585970(order);
                order = new RHOrder;
                order->m_14 = door->m_94;
                order->m_24 = 0x100;
                order->m_2a = 0;
                sequence->FUN_00585970(order);
            }
            order = new RHOrder;
            order->m_24 = 0x127;
            sequence->FUN_00585970(order);
            order = new RHOrder;
            order->m_14 = door->m_20;
            order->m_24 = 0x15;
            order->m_29 = 1;
            order->m_2a = 0;
            sequence->FUN_00585970(order);
            order = new RHOrder;
        }
        else
        {
            order = new RHOrder;
            order->m_14 = door->m_94;
            order->m_24 = 0x14;
            order->m_2a = 0;
            order->m_float04 = 60.0f;
            sequence->FUN_00585970(order);
            if (door->m_88 == 6)
            {
                order = new RHOrder;
                order->m_14 = door->m_18;
                order->m_24 = 0xff;
                order->m_2a = 0;
                sequence->FUN_00585970(order);
            }
            else
            {
                order = new RHOrder;
                order->m_14 = door->m_94;
                order->m_24 = 0x16;
                order->m_2a = 0;
                sequence->FUN_00585970(order);
            }
            order = new RHOrder;
            order->m_24 = 0x127;
            sequence->FUN_00585970(order);
            if (Type() == 12 && !((RHUnk0057d490 *)door->m_0c)->m_ec)
            {
                order = new RHOrder;
                order->m_24 = 0x12;
                sequence->FUN_00585970(order);
            }
            if (Type() != 12 || !((RHUnk0057d490 *)door->m_0c)->m_ec)
            {
                order = new RHOrder;
                order->m_14 = door->m_18;
                order->m_24 = 6;
            }
            else
            {
                sequence->SetActionRecursive(16);
                order = new RHOrder;
                order->m_14 = door->m_18;
                order->m_24 = 0x10;
            }
            sequence->FUN_00585970(order);
            order = new RHOrder;
        }
    }
    else if (reverse)
    {
        order = new RHOrder;
        order->m_14 = door->m_94;
        order->m_24 = 6;
        order->m_float04 = (float)(short)m_50->FUN_005bddb0(0x13);
        sequence->FUN_00585970(order);
        order = new RHOrder;
        order->m_14 = door->m_94;
        order->m_24 = 0x13;
        order->m_2a = 0;
        sequence->FUN_00585970(order);
        order = new RHOrder;
        order->m_24 = 0x127;
        sequence->FUN_00585970(order);
        order = new RHOrder;
        order->m_14 = door->m_20;
        order->m_24 = 0x14;
        order->m_2a = 0;
        sequence->FUN_00585970(order);
        order = new RHOrder;
    }
    else
    {
        order = new RHOrder;
        order->m_14 = door->m_94;
        order->m_24 = 0x15;
        order->m_2a = 0;
        sequence->FUN_00585970(order);
        order = new RHOrder;
        order->m_14 = door->m_94;
        order->m_24 = 0x17;
        order->m_2a = 0;
        sequence->FUN_00585970(order);
        order = new RHOrder;
        order->m_24 = 0x127;
        sequence->FUN_00585970(order);
        if (Type() == 12 && ((RHUnk0057d490 *)door->m_0c)->m_ec)
        {
            sequence->SetActionRecursive(16);
            order = new RHOrder;
            order->m_24 = 0xd;
            sequence->FUN_00585970(order);
            order = new RHOrder;
            order->m_14 = door->m_18;
            order->m_24 = 0x10;
        }
        else
        {
            order = new RHOrder;
            order->m_14 = door->m_18;
            order->m_24 = 6;
        }
        sequence->FUN_00585970(order);
        order = new RHOrder;
    }
    order->m_24 = 0x127;
    sequence->FUN_00585970(order);
}

static __forceinline void RHActorApplyCrossingFlags(RHElementActor *actor, RHElevationLine *line)
{
    SBGeoPoint2D &point = RHActorField<SBGeoPoint2D>(actor->Info(), 0x24);
    if ((line->m_14 & 0x40) && actor->Type() == 12)
    {
        RHPatch *patch = RHActorField<RHPatch *>(line, 0x20);
        if (RHActorField<unsigned char>(patch, 2))
        {
            void *area = RHActorField<void *>(patch, 0x148);
            RHElementAreaShape *shape = area ? (RHElementAreaShape *)((char *)area + 4) : 0;
            if (shape->FUN_0060c660(point))
            {
                patch->Enter(actor);
                if (!RHActorField<unsigned char>(patch, 0))
                    patch->FUN_00550150();
            }
            else
            {
                patch->Leave(actor);
                if (RHActorField<unsigned char>(patch, 0))
                {
                    RHScriptNode *head = RHActorField<RHScriptNode *>(patch, 0x17c);
                    if (!RHActorField<unsigned>(patch, 0x180) || !head->next->data)
                        patch->FUN_00550150();
                }
            }
        }
    }
    if (line->m_14 & 0x10)
    {
        RHSectorScript *script = RHActorField<RHSectorScript *>(line, 0x30);
        if (script)
        {
            RHElementAreaShape *shape = (RHElementAreaShape *)((char *)script + 4);
            if (shape->FUN_0060c660(RHActorField<SBGeoPoint2D>(actor->Info(), 0x24)))
                script->Enter(actor);
            else
                script->Leave(actor);
        }
        else
            FUN_0048a970(actor);
    }
    if (line->m_14 & 0x20)
    {
        void *area = RHActorField<void *>(line, 0x1c);
        void *value = RHActorField<void *>(area, 0x60);
        RHElementAreaShape *shape = area ? (RHElementAreaShape *)((char *)area + 4) : 0;
        void *position = actor->Info();
        if (shape->FUN_0060c660(RHActorField<SBGeoPoint2D>(position, 0x24)))
            RHActorField<void *>(position, 0xfc) = value;
        else
        {
            void *owner = RHActorField<void *>(position, 0xec);
            RHActorField<void *>(position, 0xfc) = owner ? RHActorField<void *>(owner, 0x168) :
                RHActorField<void *>(actor->Grid(), 0x4188);
        }
    }
}

// Parked: narrow flag load omits the target's full DWORD load and byte-extension mask.
// FUNCTION: GAME 0x0046a900
void RHElementActor::FUN_0046a900(RHActorTranslationSequenceCalls *sequence, bool first, bool reverse)
{
    void *door = RHActorField<void *>(sequence, 0x7c);
    m_1a4 = reverse;
    DetermineMovementAnimation(reinterpret_cast<RHSequenceElementMovement *>(sequence));
    int animation = RHActorField<int>(sequence, 0x94);
    int firstCommand;
    int secondCommand;
    bool special = animation == 0xc9;
    switch (animation)
    {
    case 6:
        firstCommand = 6;
        secondCommand = 7;
        break;
    case 10:
        firstCommand = 10;
        secondCommand = 0x126;
        break;
    case 0xbb:
        firstCommand = secondCommand = 0xbb;
        break;
    case 0x12f:
        firstCommand = secondCommand = 0x12f;
        break;
    case 0x131:
        firstCommand = secondCommand = 0x131;
        break;
    default:
        firstCommand = animation;
        secondCommand = animation;
        break;
    }
    RHOrder *order;
    if (reverse)
    {
        order = new RHOrder;
        RHActorField<SBGeoPoint2D>(order, 0x14) = RHActorField<SBGeoPoint2D>(door, 0x94);
        order->m_24 = firstCommand;
        order->m_29 = special;
        sequence->FUN_00585970(order);
        order = new RHOrder;
        order->m_24 = 0x127;
        sequence->FUN_00585970(order);
        order = new RHOrder;
        RHActorField<SBGeoPoint2D>(order, 0x14) = RHActorField<SBGeoPoint2D>(door, 0x20);
        order->m_24 = secondCommand;
        order->m_29 = special;
        sequence->FUN_00585970(order);
        order = new RHOrder;
        order->m_24 = 0x127;
        sequence->FUN_00585970(order);
    }
    else
    {
        order = new RHOrder;
        RHActorField<SBGeoPoint2D>(order, 0x14) = RHActorField<SBGeoPoint2D>(door, 0x94);
        order->m_24 = secondCommand;
        order->m_29 = special;
        sequence->FUN_00585970(order);
        order = new RHOrder;
        order->m_24 = 0x127;
        sequence->FUN_00585970(order);
        order = new RHOrder;
        RHActorField<SBGeoPoint2D>(order, 0x14) = RHActorField<SBGeoPoint2D>(door, 0x18);
        order->m_24 = firstCommand;
        order->m_29 = special;
        sequence->FUN_00585970(order);
        order = new RHOrder;
        order->m_24 = 0x127;
        sequence->FUN_00585970(order);
    }
}

// FUNCTION: GAME 0x0046abd0
int RHElementActor::DeterminePriority(RHSequenceElement *element)
{
    switch (*(int *)((char *)element + 0x10))
    {
    case 0xad:
    case 0xae:
        return 7;
    case 0x13:
        return 0;
    case 1:
    case 2:
    case 0xa:
    case 0x15:
    case 0x19:
    case 0x1a:
    case 0x1b:
    case 0x1c:
    case 0x47:
    case 0xa0:
    case 0xa4:
    case 0xa5:
    case 0xa6:
    case 0xa7:
    case 0xa9:
        return 8;
    case 0x14:
    {
        int value = (unsigned char)~*(volatile unsigned *)((char *)element + 0x88);
        value &= 2;
        return value << 2;
    }
    case 0xac:
        return 5;
    case 0x12:
    case 0xa1:
        return 10;
    default:
        return 10;
    }
}

class RHUnk0046ae90
{
public:
    bool FUN_0046ae90(int value);
};

// FUNCTION: GAME 0x0046ad00
int RHElementActor::FUN_0046ad00(void *first, void *second)
{
    if (RHActorField<int>(first, 0x10) == RHActorField<int>(second, 0x10) &&
        ((RHUnk0046ae90 *)this)->FUN_0046ae90(RHActorField<int>(first, 0x10)))
        return 0;
    switch (RHActorField<int>(first, 0x5c))
    {
    case 0: return 1;
    case 1:
        switch (RHActorField<int>(second, 0x5c))
        {
        case 2: return 3;
        case 3: case 4: case 5: return 2;
        default: return 1;
        }
    case 2:
        switch (RHActorField<int>(second, 0x5c))
        {
        case 2: return 0;
        case 3: case 4: case 5: return 2;
        default: return 1;
        }
    case 3:
        switch (RHActorField<int>(second, 0x5c))
        {
        case 1: return 1;
        case 2: return 3;
        default: return 0;
        }
    case 4:
        switch (RHActorField<int>(second, 0x5c))
        {
        case 1: return 1;
        case 2: return 3;
        case 3: return 3;
        default: return 0;
        }
    case 5:
        switch (RHActorField<int>(second, 0x5c))
        {
        case 2: case 5: return 3;
        default: return 1;
        }
    case 6:
        switch (RHActorField<int>(second, 0x5c))
        {
        case 1: goto postponeExisting;
        case 2: return 3;
        case 3: return 3;
        case 4: return 3;
        case 5: goto postponeExisting;
        default: return 1;
        }
    case 7:
        switch (RHActorField<int>(second, 0x5c))
        {
        case 0: return 3;
        case 1:
        postponeExisting:
            return 2;
        case 2: return 3;
        case 3: return 3;
        case 4: return 3;
        case 5: return 2;
        case 6: return 3;
        case 7: return 3;
        case 8: return 3;
        case 9: return 0;
        case 10: return 0;
        default: return 3;
        }
    case 8:
        switch (RHActorField<int>(second, 0x5c))
        {
        case 0: case 1: case 5: case 7: return 2;
        case 9: case 10: return 0;
        default: return 3;
        }
    case 9: return RHActorField<int>(second, 0x5c) == 10 ? 0 : 3;
    case 10: return 3;
    default: return 3;
    }
}

// FUNCTION: GAME 0x0046ae90
bool RHUnk0046ae90::FUN_0046ae90(int value)
{
    return false;
}

void EmitRHUnk0046ae90(RHUnk0046ae90 *a)
{
    a->FUN_0046ae90(0);
}

// FUNCTION: GAME 0x0046aea0
void RHElementActor::GetTransitionFlags(RHSequenceElement *element, unsigned long &first, unsigned long &second, unsigned long &third)
{
    switch (RHActorField<int>(element, 0x10))
    {
    case 0xa0:
    case 0xa1:
        first = 1;
        third = 4;
        break;
    case 0x14:
    case 0x15:
        switch (RHActorField<int>(element, 0x94))
        {
        case 6:
        case 7:
            first = 0x2a3;
            second = 0x31c1;
            break;
        case 10:
            first = 0xa5;
            second = 0x3181;
            break;
        case 16:
            first = 0x85;
            second = 0x182;
            break;
        case 0x23:
        case 0x26:
            first = 7;
            second = 0x81;
            break;
        case 0x12f:
            first = 0xa3;
            second = 0x181;
            break;
        case 0x130:
            first = 0xa5;
            second = 0x181;
            break;
        case 0x131:
            first = 0x283;
            second = 1;
            break;
        case 0x122:
            first = 0xa5;
            second = 0x181;
            break;
        case 0x14:
        case 0x15:
        case 0x12a:
        case 0x12b:
            first = 7;
            second = 0x101;
            break;
        }
        break;
    case 0x1a:
    case 0x1b:
    case 0x1c:
        first = 0xa1;
        second = 0x401;
        break;
    case 0x4d:
        first = 7;
        second = 1;
        break;
    case 0x4e:
        first = 7;
        second = 2;
        break;
    case 0x13:
    {
        void *action = RHActorField<void *>(element, 0x7c);
        switch (RHActorField<unsigned>(action, 0x88))
        {
        case 1:
        case 2:
        case 3:
        case 7:
            second = 0x1041;
            first = 0x2a7;
            break;
        case 4:
        case 5:
        {
            void *actor = RHActorField<void *>(action, 0x0c);
            int type;
            if (RHActorField<void *>(*(void **)((char *)this + 0x50), 0xe0) == actor)
            {
                void *other = RHActorField<void *>(action, 0x10);
                unsigned char flags = RHActorField<unsigned>(other, 0x30) >> 9;
                if (!(flags & 1))
                    break;
                type = RHActorField<int>(other, 0xf0);
            }
            else
            {
                unsigned char flags = RHActorField<unsigned>(actor, 0x30) >> 9;
                if (!(flags & 1))
                    break;
                type = RHActorField<int>(actor, 0xf0);
            }
            switch (type)
            {
            case 1:
                goto actionZero;
            case 2:
            case 3:
                second = 1;
                break;
            }
            break;
        }
        case 0:
        actionZero:
            second = 0x3041;
            first = 0x2a7;
            break;
        }
        break;
    }
    }
}

// FUNCTION: GAME 0x0046b210
bool RHElementActor::FUN_0046b210(RHSequenceElement *element)
{
    unsigned first = 0;
    unsigned second = 0;
    unsigned third = 0;
    ((RHActorActionCalls *)this)->V7c(element, first, second, third);
    if (!((RHActorActionCalls *)this)->V80(first, element))
        return false;
    if (!((RHActorActionCalls *)this)->V84(second, element))
        return false;
    if (!((RHActorActionCalls *)this)->V88(third, element))
        return false;
    RHActorField<unsigned>(element, 0x44) = RHActorField<unsigned>(element, 0x20);
    return true;
}

// FUNCTION: GAME 0x0046b9e0
void RHScriptBatchCalls::Unk0046b9e0()
{
    RHElementActor *actor = (RHElementActor *)this;
    if (actor->m_130)
    {
        ((RHActorSequenceStateCalls *)actor->m_130)->V20();
        if (*(unsigned char *)((char *)actor->m_130 + 4) == 4)
        {
            if (actor->m_130->m_10 == 0x17)
                RHActorField<RHPathFinder *>(actor, 0x6c)->FUN_005539a0(
                    RHActorField<RHElementActor *>(actor->m_130, 0x48));
            else
                actor->PostProcessPath(RHActorMovement(actor));
            return;
        }
    }
    RHUnk00584d60 *element = new RHUnk00584d60(1, 0x4d, actor);
    RHActorField<RHSequenceManager *>(actor, 0x5c)->Unk0058a940("", 0, element);
}

// FUNCTION: GAME 0x0046bab0
void RHElementActor::FUN_0046bab0()
{
    if (m_130)
    {
        ((RHActorSequenceStateCalls *)m_130)->V1c();
        if (*(unsigned char *)((char *)m_130 + 4) == 4)
        {
            if (m_130->m_10 == 0x17)
                RHActorField<RHPathFinder *>(this, 0x6c)->FUN_00553850(
                    RHActorField<RHElementActor *>(m_130, 0x48));
            else
                PostProcessPath(RHActorMovement(this));
            return;
        }
    }
    RHUnk00584d60 *element = new RHUnk00584d60(1, 0x4e, this);
    RHActorField<RHSequenceManager *>(this, 0x5c)->Unk0058a940("", 0, element);
}

// FUNCTION: GAME 0x0046bb80
void RHElementActor::FUN_0046bb80()
{
    void *info = Info();
    int kind = RHActorField<int>(info, 0x8c);
    if (kind == 0xb || kind == 0xf || RHActorField<char>(RHActorField<void *>(info, 0xe0), 0xec) || !m_130)
        return;
    ((RHActorActionCalls *)m_130)->V18();
    if (RHActorField<char>(m_130, 4) == 4)
    {
        if (m_130->m_10 == 0x17)
            RHActorField<RHPathFinder *>(this, 0x6c)->FUN_00553760(RHActorField<RHElementActor *>(m_130, 0x48));
        else
            PostProcessPath(RHActorMovement(this));
    }
}

inline void *RHFirstSequenceOrder(RHSequenceElement *element)
{
    if (RHActorField<int>(element, 0x20) > 0)
    {
        RHSectorActorList &orders = RHActorField<RHSectorActorList>(element, 0x18);
        orders.Unk005c8e40(0);
        return orders.CurrentValue();
    }
    return 0;
}

// FUNCTION: GAME 0x0046bcf0
void RHElementActor::Unk0046bcf0(int posture, int value)
{
    FUN_00462940(posture);
    m_144 = value;
}

// FUNCTION: GAME 0x0046bd20
int RHElementActor::FUN_0046bd20()
{
    if (!m_130)
        return 0xa1;
    return m_130->m_10;
}

// FUNCTION: GAME 0x0046bd40
void RHElementActor::SendCondolationCard(RHSequenceElement *element)
{
    if (!m_130 || !RHFirstSequenceOrder(m_130) || RHActorField<int>(RHFirstSequenceOrder(m_130), 0x24) != 0x12e)
    {
        RHClearActorPoints(m_17c);
        m_170 = 0;
    }
    if (RHActorField<unsigned char>(element, 4) == 4 && (RHActorField<unsigned char>(element, 0x88) & 2))
    {
        if (((SBGeoBoundingBox2D *)((char *)g_unk0x6c0a9c + 0x3e84))->FUN_00608400(m_50->m_20))
        {
            m_50->SetFlagFd();
            RHActorField<char>(this, 0x12) = 1;
            RHActorField<char>(this, 0x88) = 0;
        }
        else
        {
            RHActorField<char>(this, 0x12) = 0;
            RHActorField<char>(this, 0x88) = 1;
        }
    }
    if (m_130 == element)
    {
        m_50->ResetTarget(SBGeoPoint2D(0.0f, 0.0f));
        m_130 = 0;
        m_134 = 0;
    }
    if (m_138 == element)
        m_138 = 0;
}

inline bool RHActorSectorFlag(void *sector, unsigned bit)
{
    return (RHActorField<unsigned>(sector, 0x30) >> bit) & 1;
}

// Posture dispatch, geometry temporary placement and route-failure cleanup differ.
// STUB: GAME 0x0046bea0
void RHElementActor::RefreshSeek(RHElement *target, int animation)
{
    RHSequenceElementMovement *movement = reinterpret_cast<RHSequenceElementMovement *>(m_130);
    unsigned long flags = movement->m_88;
    if (!(target->m_04 & 3) && GetSector() == target->GetSector())
    {
        if (RHActorSectorFlag(GetSector(), 13))
        {
            if ((flags & 0x80000) && m_15c)
            {
                reinterpret_cast<RHActorPositionCalls *>(Position())->FUN_00464530(target->m_50->m_20);
                Position()->FUN_0055f290();
                FUN_0046e270();
            }
            return;
        }
        RHSequenceElement *targetSequence = static_cast<RHElementActor *>(target)->m_130;
        if (targetSequence && targetSequence->m_10 == 0x13)
            return;
    }

    unsigned short level = 1;
    m_14c = 25;
    m_150 = target;
    RHSequence *route = new RHSequence;
    if (flags & 0x400)
    {
        SBGeoPoint2D destination;
        SBGeoBoundingBox2D bounds = m_50->Box().FUN_006090d0(SBGeoVector2D(target->FUN_00462920()));
        if (!m_64->FUN_004f5e50(bounds, target->m_50->m_20, target->m_50->m_da))
        {
            delete route;
            movement->SetState(5, true);
            return;
        }
        destination = bounds.FUN_00608f40();
        if (!route->FUN_00582640(level, this, animation, m_50->m_20, m_50->m_dc, m_50->m_da,
                destination, target->m_50->m_dc, target->m_50->m_da, target, m_160, flags | 4, 1.0f))
        {
            delete route;
            movement->SetState(5, true);
            return;
        }
    }
    else
    {
        SBGeoPoint2D destination;
        SBGeoBoundingBox2D bounds(m_50->Box());
        int seekPosture = 0;
        bool keepSpeed = false;
        if (!(target->m_04 & 3))
        {
            switch (static_cast<RHElementActor *>(target)->m_144)
            {
            case 2:
                if (m_144 >= 2 && m_144 <= 3)
                    seekPosture = 2;
                break;
            case 3:
                switch (m_144)
                {
                case 2:
                    seekPosture = 2;
                    keepSpeed = true;
                    break;
                case 3:
                    seekPosture = 3;
                    break;
                }
                break;
            }
        }
        float distance;
        float speed;
        float notifyDistanceSquared;
        switch (seekPosture)
        {
        case 2:
            distance = m_160 * 0.5f;
            speed = keepSpeed ? 1.0f : 1.2f;
            notifyDistanceSquared = m_160 * m_160 * g_unk0x006777c4;
            break;
        case 3:
            distance = 1.0f;
            speed = 1.2f;
            notifyDistanceSquared = m_160 * m_160 * 9.0f;
            break;
        default:
            distance = m_160;
            speed = 1.0f;
            notifyDistanceSquared = -1.0f;
            break;
        }
        if ((flags & 0x40000) && seekPosture && target->m_elementType == 4 && notifyDistanceSquared > 0.0f)
        {
            const RHUnk00613e90 &delta = target->m_50->m_c.FUN_005df550(m_50->m_c);
            if (delta.x * delta.x + delta.y * delta.y + delta.z * delta.z < notifyDistanceSquared)
            {
                RHArtificialIntelligence &intelligence = *static_cast<RHElementActorNPC *>(m_150);
                RHMalignityStimulus stimulus;
                *reinterpret_cast<unsigned short *>(stimulus.m_00) = 0;
                stimulus.m_20 = 0x46;
                intelligence.V24(&stimulus);
            }
        }
        if (m_elementType == 12 && (flags & 0x20000))
        {
            RHUnk00613e90 point = RHActorField<RHUnk00613e90>(this, 0x5d4);
            RHSprite *sprite = RHActorField<RHElement *>(this, 0x5e0)->m_50;
            float height = sprite->m_c.z;
            SBGeoPoint2D origin(sprite->m_20);
            SBGeoVector2D direction;
            direction = SBGeoPoint2D(point.x, point.y - height).Unk005fc110(origin);
            direction.FUN_005fc7c0(1.0f);
            direction.FUN_005fc4d0(50.0f);
            destination = origin.Unk005fc190(direction);
        }
        else
            destination = target->m_50->m_20;
        bounds.Translate(SBGeoVector2D(destination));
        if (!m_64->FUN_004f5e50(bounds, target->m_50->m_20, target->m_50->m_da))
        {
            delete route;
            movement->SetState(5, true);
            return;
        }
        destination = bounds.FUN_00608f40();
        if (!route->FUN_00582640(level, this, animation, m_50->m_20, m_50->m_dc, m_50->m_da,
                destination, target->m_50->m_dc, target->m_50->m_da, target, distance, flags | 4, speed))
        {
            delete route;
            movement->SetState(5, true);
            return;
        }
    }
    if (movement)
        movement->SetState(6, true);
    m_154 = target->m_50->m_20;
    static_cast<RHSequenceManager *>(m_5c)->Launch("", 0, route);
}

// STUB: GAME 0x0046c6b0
void RHElementActor::FUN_0046c6b0(const SBGeoPoint2D &destination, int style)
{
    unsigned short level = 1;
    RHActorTranslationSequenceCalls *current = (RHActorTranslationSequenceCalls *)m_130;
    unsigned long flags = RHActorField<unsigned long>(current, 0x88);
    RHSequence *sequence = new RHSequence;
    if (RHActorSectorFlag(RHActorField<void *>(current, 0x78), 12))
    {
        SBGeoPoint2D point;
        flags |= 4;
        if (!sequence->FUN_00582640(level, this, style,
                ((RHSprite *)Info())->m_20, ((RHSprite *)Info())->m_dc,
                ((RHSprite *)Info())->m_da, point, m_168,
                RHActorField<unsigned short>(this, 0x16c), 0, m_160, flags, 1.0f))
        {
            if (sequence)
                delete sequence;
            current->SetState(5, true);
            return;
        }
    }
    else if (flags & 0x80)
    {
        flags |= 4;
        if (!sequence->FUN_00583630(level, this, style,
                ((RHSprite *)Info())->m_20, ((RHSprite *)Info())->m_dc,
                ((RHSprite *)Info())->m_da, m_168,
                RHActorField<unsigned short>(this, 0x16c), 0,
                RHActorField<RHUnk0051f0f0 *>(current, 0x80), m_160, flags))
        {
            if (sequence)
                delete sequence;
            current->SetState(5, true);
            return;
        }
    }
    else
    {
        flags |= 4;
        if (!sequence->FUN_00582640(level, this, style,
                ((RHSprite *)Info())->m_20, ((RHSprite *)Info())->m_dc,
                ((RHSprite *)Info())->m_da, destination, m_168,
                RHActorField<unsigned short>(this, 0x16c), 0, m_160, flags, 1.0f))
        {
            if (sequence)
                delete sequence;
            current->SetState(5, true);
            return;
        }
    }
    if (current)
        current->SetState(6, true);
    static_cast<RHSequenceManager *>(m_5c)->Launch("", 0, sequence);
}

// FUNCTION: GAME 0x0046c8e0
void RHElementActor::FUN_0046c8e0(RHSequence *sequence)
{
    m_15c = sequence;
}

static bool g_actorAssertDoubleBond = false;

class RHActorCrossingLines : public RHActorTransientList
{
public:
    ~RHActorCrossingLines()
    {
        Node *head = Head();
        Node *next = head->_Next;
        while (next != head)
        {
            Node *node = next;
            next = node->_Next;
            FUN_0048f170(node);
            node->_Prev->_Next = node->_Next;
            node->_Next->_Prev = node->_Prev;
            operator delete(node);
            --Count();
        }
    }
};

DECOMP_SIZE_ASSERT(RHActorCrossingLines, 0x24)

static __forceinline void *&RHActorCrossingLineAt(RHActorTransientList &lines, int index)
{
    lines.GoTo(index);
    return lines.cursor->_Value;
}

static __forceinline void RHActorRemoveCrossingLine(RHActorTransientList &lines, int index)
{
    lines.GoTo(index);
    ((RHUnk0046eb30 *)&lines)->erase(RHScriptIter((RHScriptNode *)lines.cursor));
    lines.dirty = true;
}

DECOMP_STATIC_ASSERT(offsetof(RHHumanFloatList, m_current) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHHumanFloatList, m_dirty) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHHumanFloatList, m_index) == 0x14)

static __forceinline float &RHActorCrossingDistanceAt(RHHumanFloatList &distances, int index)
{
    reinterpret_cast<RHProfileListCursor &>(distances).GoTo(index);
    return *distances.Current();
}

// Parked: native list cleanup, sort bounds and EH scheduling still differ.
// STUB: GAME 0x0046c8f0
void RHElementActor::CheckForLineCrossing()
{
    RHActorCrossingLines lines;
    if (!m_50->m_20.FUN_005fc0e0(m_50->m_3c) || m_50->m_88 == 9)
        return;
    if ((RHActorField<unsigned>(this, 4) & 7) == 4 && RHActorField<RHElementActor *>(this, 0x254))
        return;
    if (!m_64->m_box.FUN_00608400(m_50->m_20))
        return;
    m_64->FUN_004ed370(reinterpret_cast<RHFastFindUniqueList &>(lines), m_50->Layer(),
        SBGeoSegment2D(m_50->m_3c, m_50->m_20), 8);

    unsigned short count = (unsigned short)lines.Count();
    if (count == 0)
        return;
    for (unsigned short bondIndex = 0; bondIndex < count; ++bondIndex)
    {
        RHElevationLine *line = (RHElevationLine *)RHActorCrossingLineAt(lines, bondIndex);
        unsigned flags = line->m_14;
        if (flags & 4)
        {
            SBGeoPoint2D first(line->m_04);
            SBGeoPoint2D second(line->m_0c);
            for (unsigned short other = bondIndex + 1; other < count; ++other)
            {
                RHElevationLine *candidate = (RHElevationLine *)RHActorCrossingLineAt(lines, other);
                if (candidate->m_14 == flags &&
                    ((first == candidate->m_04 && second == candidate->m_0c) ||
                     (second == candidate->m_04 && first == candidate->m_0c)))
                {
                    if (!g_actorAssertDoubleBond)
                        g_actorAssertDoubleBond = true;
                    SBAssert(0, "P:\\Robin Hood\\RHelementactor.cpp", 6579,
                        "Double bond : (%f,%f) - (%f,%f) !\n",
                        candidate->m_04.m_x, candidate->m_04.m_y,
                        candidate->m_0c.m_x, candidate->m_0c.m_y);
                    RHActorRemoveCrossingLine(lines, other);
                    --other;
                    --count;
                }
            }
        }
    }

    for (unsigned short filterIndex = 0; filterIndex < count; ++filterIndex)
    {
        RHUnk005fc3b0 offset;
        RHElevationLine *line = (RHElevationLine *)RHActorCrossingLineAt(lines, filterIndex);
        offset.FUN_005fc430(m_50->m_3c.Unk005fc110(line->m_04));
        if (((const RHUnk0042fde0 *)&line->m_04)->FUN_0042fde0().FUN_005fc680(offset, 1.0f) == 0.0f)
        {
            RHActorRemoveCrossingLine(lines, filterIndex);
            --filterIndex;
            --count;
        }
    }

    if (count == 1)
    {
        RHElevationLine *line = (RHElevationLine *)lines.Head()->_Next->_Value;
        if (line->m_14 & 4)
        {
            CrossElevationLine(line);
            if ((RHActorField<unsigned>(this, 4) & 7) == 4)
                static_cast<RHElementActorHuman *>(this)->UpdateRoll();
            if (m_134)
                ((RHMobilePosition *)Position())->FUN_0055fc20(m_134->m_2a != 0);
        }
        RHActorApplyCrossingFlags(this, line);
        return;
    }

    void *area = m_50->m_e8;
    unsigned short elevationCount = 0;
    for (unsigned short partitionIndex = 0; partitionIndex < count; ++partitionIndex)
    {
        void *value = RHActorCrossingLineAt(lines, partitionIndex);
        if (((RHElevationLine *)value)->m_14 & 4)
        {
            RHActorRemoveCrossingLine(lines, partitionIndex);
            if (lines.Find(value) == -1)
            {
                ((RHUnk004b1520List *)&lines)->FUN_00424410(
                    RHScriptIter((RHScriptNode *)lines.Head()->_Next), value);
                lines.dirty = true;
            }
            ++elevationCount;
        }
    }
    for (unsigned short pathIndex = 0; pathIndex < (int)elevationCount - 1; ++pathIndex)
    {
        for (unsigned short candidate = pathIndex; candidate < elevationCount; ++candidate)
        {
            RHElevationLine *line = (RHElevationLine *)RHActorCrossingLineAt(lines, candidate);
            if (line->m_28 == area)
                area = line->m_24;
            else if (line->m_24 == area)
                area = line->m_28;
            else
                continue;
            void *&destination = RHActorCrossingLineAt(lines, pathIndex);
            void *&source = RHActorCrossingLineAt(lines, candidate);
            void *saved = source;
            source = destination;
            RHActorCrossingLineAt(lines, pathIndex) = saved;
            break;
        }
    }
    for (unsigned short elevationIndex = 0; elevationIndex < elevationCount; ++elevationIndex)
        CrossElevationLine((RHElevationLine *)RHActorCrossingLineAt(lines, elevationIndex));
    if ((RHActorField<unsigned>(this, 4) & 7) == 4)
        static_cast<RHElementActorHuman *>(this)->UpdateRoll();
    if (m_134)
        ((RHMobilePosition *)Position())->FUN_0055fc20(m_134->m_2a != 0);

    if (elevationCount < (int)count - 1)
    {
        SBGeoSegment2D movement(m_50->m_3c, m_50->m_20);
        SBGeoPoint2D origin(m_50->m_3c);
        RHUnk0060fbf0 intersection;
        std::allocator<float> allocator;
        RHHumanFloatList distances(allocator);
        for (unsigned short intersectionIndex = elevationCount; intersectionIndex < count; ++intersectionIndex)
        {
            const SBGeoSegment2D *boundary =
                static_cast<const RHUnk0051f0f0 *>(RHActorCrossingLineAt(lines, intersectionIndex));
            intersection.FUN_0060fca0(movement ^ *boundary);
            if (intersection.FUN_0063b9a0() == 1)
            {
                const SBGeoPoint2D &point = *static_cast<const SBGeoPoint2D *>(intersection.FUN_0053bf20());
                const SBGeoVector2D &displacement = point.Unk005fc110(origin);
                float distance = displacement.Unk005fc6d0(1.0f);
                distances.Append(distance);
            }
            else
                distances.Append(0.0f);
        }
        for (unsigned short last = count - 1; last > elevationCount; --last)
        {
            bool sorted = true;
            for (unsigned short index = elevationCount; index < last; ++index)
            {
                int distanceIndex = index - elevationCount;
                float first = RHActorCrossingDistanceAt(distances, distanceIndex);
                if (first > RHActorCrossingDistanceAt(distances, distanceIndex + 1))
                {
                    void *&left = RHActorCrossingLineAt(lines, index);
                    void *&right = RHActorCrossingLineAt(lines, index + 1);
                    void *saved = right;
                    right = left;
                    RHActorCrossingLineAt(lines, index) = saved;
                    float &previous = RHActorCrossingDistanceAt(distances, distanceIndex);
                    float &next = RHActorCrossingDistanceAt(distances, distanceIndex + 1);
                    float distance = next;
                    next = previous;
                    RHActorCrossingDistanceAt(distances, distanceIndex) = distance;
                    sorted = false;
                }
            }
            if (sorted)
                break;
        }
    }
    for (unsigned short callbackIndex = elevationCount; callbackIndex < count; ++callbackIndex)
        RHActorApplyCrossingFlags(this, (RHElevationLine *)RHActorCrossingLineAt(lines, callbackIndex));
}

class RHUnk0048a970
{
public:
    void Unk(int mode);
};

#include "RHMessenger.h"

RHMessenger *RHUnk00546050();

// FUNCTION: GAME 0x0046b2b0
bool RHElementActor::MakePostureTransition(unsigned long flags, RHSequenceElement *element)
{
    RHActorTranslationSequenceCalls *sequence = reinterpret_cast<RHActorTranslationSequenceCalls *>(element);
    if (flags & 1)
    {
        switch (RHActorField<int>(sequence, 0x3c))
        {
        case 10:
            if (!(flags & 0x40))
            {
                if (RHActorField<int>(sequence, 0x10) == 0x4d)
                {
                    RHUnk00546050()->RHUnk005460c0(RHUnk5490f0(0x22));
                    return false;
                }
                ((RHActorActionCalls *)this)->V78(sequence, 0x4e);
                RHActorField<int>(sequence, 0x3c) = 1;
            }
            return true;
        case 3:
            if (!(flags & 0x800))
            {
                ((RHActorActionCalls *)this)->V78(sequence, 0x47);
                RHActorField<int>(sequence, 0x3c) = 1;
            }
            return true;
        case 14:
            if (!(flags & 0x400))
            {
                ((RHActorActionCalls *)this)->V78(sequence, 0x5e);
                RHActorField<int>(sequence, 0x3c) = 1;
            }
            return true;
        case 20:
            if (!(flags & 0x10000))
            {
                ((RHActorActionCalls *)this)->V78(sequence, 0x62);
                RHActorField<int>(sequence, 0x3c) = 1;
            }
            return true;
        case 1:
            return true;
        case 4:
            return (flags >> 7) & 1;
        case 5:
            return (flags >> 8) & 1;
        case 9:
        case 12:
        case 13:
            return false;
        default:
            return false;
        }
    }
    if (flags & 2)
    {
        switch (RHActorField<int>(sequence, 0x3c))
        {
        case 1:
            if (RHActorField<int>(sequence, 0x10) == 0x4e)
            {
                RHUnk00546050()->RHUnk005460c0(RHUnk5490f0(0x22));
                return false;
            }
            ((RHActorActionCalls *)this)->V78(sequence, 0x4d);
            RHActorField<int>(sequence, 0x3c) = 10;
            return true;
        case 4:
            return (flags >> 7) & 1;
        case 5:
            return (flags >> 8) & 1;
        case 10:
            return true;
        default:
            return false;
        }
    }
    return true;
}

#include "RHSequenceInteractionCalls.h"

// STUB: GAME 0x0046b4b0
bool RHElementActor::MakeActionTransition(unsigned long flags, RHSequenceElement *transition)
{
    RHActorTranslationSequenceCalls *element = reinterpret_cast<RHActorTranslationSequenceCalls *>(transition);
    int weapon;
    if ((flags & 1) && (weapon = RHActorField<int>(this, 0x144)) != 0)
    {
        RHOrder *order;
        int action = RHActorField<int>(RHActorField<void *>(this, 0x50), 0x8c);
        switch (action)
        {
        case 1:
        {
            switch (weapon)
            {
            case 1:
                if (flags & 0x100)
                    return true;
                order = new RHOrder;
                order->m_24 = 2;
                break;
            case 2:
                if ((flags & 2) || (unsigned char)((RHSequenceInteractionCalls *)element)->FUN_00585f70())
                    return true;
                order = new RHOrder;
                order->m_24 = 8;
                break;
            case 3:
                if ((flags & 4) || (unsigned char)((RHSequenceInteractionCalls *)element)->FUN_00585f70())
                    return true;
                order = new RHOrder;
                order->m_24 = 12;
                break;
            case 12:
                if (flags & 0x200)
                    return true;
                if (RHActorField<int>(element, 0x10) == 0x6a)
                {
                    element->SetState(0, true);
                    return false;
                }
                order = new RHOrder;
                order->m_24 = 0xad;
                break;
            case 17:
                if (flags & 0x4000)
                    return true;
                order = new RHOrder;
                order->m_24 = 0xfd;
                break;
            default:
                return false;
            }
            break;
        }
        case 10:
        {
            if (weapon != 2 || (flags & 2) ||
                (unsigned char)((RHSequenceInteractionCalls *)element)->FUN_00585f70())
                return true;
            order = new RHOrder;
            order->m_24 = 0x11;
            break;
        }
        default:
            return true;
        }
        ((RHActorTranslationSequenceCalls *)element)->FUN_00585970(order);
        RHActorField<int>(element, 0x40) = 0;
    }
    return true;
}

// FUNCTION: GAME 0x0046b760
bool RHElementActor::MakeFinalActionTransition(unsigned long flags, RHSequenceElement *element)
{
    RHActorTranslationSequenceCalls *sequence = (RHActorTranslationSequenceCalls *)element;
    RHOrder *order;
    if (flags & 4)
    {
        if (RHActorField<volatile int>(sequence, 0x3c) == 1)
        {
            switch (RHActorField<int>(sequence, 0x40))
            {
            case 0:
                order = new RHOrder;
                order->m_24 = 3;
                sequence->FUN_00585970(order);
                order = new RHOrder;
                order->m_24 = 4;
                sequence->FUN_00585970(order);
                RHActorField<int>(sequence, 0x40) = 1;
                break;
            }
        }
    }
    else if (flags & 1)
    {
        switch (RHActorField<int>(sequence, 0x3c))
        {
        case 1:
            switch (RHActorField<int>(sequence, 0x40))
            {
            case 0:
                order = new RHOrder;
                order->m_24 = 5;
                sequence->FUN_00585970(order);
                break;
            case 3:
                order = new RHOrder;
                order->m_24 = 11;
                sequence->FUN_00585970(order);
                break;
            }
            break;
        }
        RHActorField<int>(sequence, 0x40) = 2;
    }
    else if (flags & 2)
    {
        switch (RHActorField<int>(sequence, 0x3c))
        {
        case 1:
            switch (RHActorField<int>(sequence, 0x40))
            {
            case 0:
                order = new RHOrder;
                order->m_24 = 5;
                sequence->FUN_00585970(order);
                order = new RHOrder;
                order->m_24 = 9;
                sequence->FUN_00585970(order);
                break;
            case 3:
                order = new RHOrder;
                order->m_24 = 9;
                sequence->FUN_00585970(order);
                break;
            }
            break;
        }
        RHActorField<int>(sequence, 0x40) = 3;
    }
    else if (flags & 8)
    {
        ((RHActorActionCalls *)this)->V78(sequence, 0x1d);
        RHActorField<int>(sequence, 0x40) = 4;
    }
    return true;
}

struct RHActorTransitionType
{
    unsigned kind : 5;
    unsigned remaining : 27;
};

class RHActorTransitionPosition
{
public:
    RHActorTransitionPosition &Set(void *value)
    {
        RHActorField<void *>(this, 0xf0) = value;
        return *this;
    }
};

// Parked: 85.13%; final position receiver arithmetic and area/type register scheduling differ.
// STUB: GAME 0x0046d5f0
void RHElementActor::FUN_0046d5f0(void *door, bool reverse)
{
    RHSector *area = RHActorField<RHSector *>(Info(), 0xe0);
    bool building;
    unsigned flags = RHActorField<unsigned>(area, 0x30);
    if ((unsigned char)(flags >> 13) & 1)
    {
        building = true;
        if (RHActorField<RHActorTransitionType>(this, 4).kind == 20)
            ((RHUnk0048a970 *)((char *)this + 0x6e8))->Unk(0);
        ((RHSectorBuilding *)area)->Leave(this);
    }
    else
    {
        building = false;
        if ((((unsigned char)(flags >> 9) & 1) && RHActorField<int>(area, 0xf0) == 2) ||
            RHActorField<int>(area, 0xf0) == 3)
        {
            if (RHActorField<int>(door, 0x88) == 4)
                ((RHActorAreaCalls *)area)->FUN_0057dfc0(this, false);
            else
                ((RHActorAreaCalls *)area)->FUN_0057df20(this, false);
        }
    }
    if (reverse == true)
    {
        area = RHActorField<RHSector *>(door, 0x10);
        ChangeLayerAndSector(RHActorField<unsigned short>(door, 0x16), area);
    }
    else
    {
        area = RHActorField<RHSector *>(door, 0x0c);
        ChangeLayerAndSector(RHActorField<unsigned short>(door, 0x14), area);
        if (building)
        {
            void *projection = ((RHUnk0057d490 *)area)->FUN_0057d800(RHActorField<SBGeoPoint2D>(door, 0x18));
            m_50->SetObstacleAndMaterial(static_cast<RHUnk005a3450 *>(projection));
        }
        Position()->FUN_0055f290();
    }
    ((RHActorTransitionPosition *)Position())->Set(0);
    if ((unsigned char)(RHActorField<unsigned>(area, 0x30) >> 13) & 1)
    {
        if (RHActorField<RHActorTransitionType>(this, 4).kind == 20)
            ((RHUnk0048a970 *)((char *)this + 0x6e8))->Unk(1);
        ((RHSectorBuilding *)area)->Enter(this);
    }
    if (RHActorField<RHPatch *>(door, 0xb0))
        RHActorField<RHPatch *>(door, 0xb0)->FUN_00550150();
}

// FUNCTION: GAME 0x0046d710
bool RHElementActor::FUN_0046d710()
{
    int state = *(int *)((char *)Info() + 0x8c);
    if (state >= 4 && (state <= 5 || state == 9))
        return true;
    if (m_130)
    {
        int command = m_130->m_10;
        if (command == 0x13 || command == 0x2d)
            return true;
    }
    return false;
}

struct RHActorSeekPosition
{
    float x;
    float y;
    void *area;
    unsigned layer;
};

#include "RHArtificialIntelligenceCore.h"
#define g_unk0x006c06f0 RHArtificialIntelligence::marraySeekPoints

class RHActorSeekList : public RHSeqList
{
public:
    RHActorSeekList(const char &allocator) : RHSeqList(allocator) { m_valid = true; }
    ~RHActorSeekList()
    {
        Clear();
        Clear();
        operator delete(m_head);
        m_head = 0;
        m_count = 0;
    }
    void Clear()
    {
        RHSectorActorIter current((RHSectorActorNode *)m_head->next);
        while (current.m_p != (RHSectorActorNode *)m_head)
        {
            RHSectorActorIter removed = current++;
            ((RHUnk0046eb30 *)this)->erase(RHScriptIter((RHScriptNode *)removed.m_p));
        }
    }
};

// Parked: 35.08%; seek-position copies, list cleanup temporaries and stack/register allocation differ.
// STUB: GAME 0x0046d750
void *RHElementActor::FUN_0046d750(const SBGeoPoint2D &origin, unsigned short radius)
{
    SBGeoPoint2D point;
    char allocator;
    RHActorSeekList sectors(allocator);
    RHActorGridCalls *grid = (RHActorGridCalls *)g_unk0x6c0a9c;
    void *result = 0;
    float farthest = 10.0f;
    void **first = RHActorField<void **>(&g_unk0x006c06f0, 4);
    unsigned short count = first ? RHActorField<void **>(&g_unk0x006c06f0, 8) - first : 0;
    for (unsigned short index = 0; index < count; ++index)
    {
        void *seek = RHActorField<void **>(&g_unk0x006c06f0, 4)[index];
        RHActorSeekPosition position = RHActorField<RHActorSeekPosition>(seek, 4);
        RHActorSeekPosition copy = RHActorField<RHActorSeekPosition>(seek, 4);
        float x = copy.x;
        float y = position.y;
        point.m_x = x;
        point.m_y = y;
        float distance = origin.Unk005fc110(point).FUN_005fc700(1.0f);
        if (distance > farthest && distance <= radius)
        {
            RHActorSeekPosition destination = RHActorField<RHActorSeekPosition>(seek, 4);
            void *info = Info();
            if (RHActorField<void *>(info, 0xe0) == destination.area ||
                grid->FUN_004f9a80(&sectors, this, RHActorField<SBGeoPoint2D>(info, 0x24),
                    RHActorField<void *>(info, 0xe0), RHActorField<unsigned short>(info, 0xde), point,
                    destination.area, destination.layer, 0))
            {
                farthest = distance;
                result = seek;
            }
        }
    }
    if (!result && radius < 10000)
        result = FUN_0046d750(origin, 10000);
    return result;
}

// Next-order registers, vector temporaries and the shared replan exits differ.
// STUB: GAME 0x0046dae0
int RHElementActor::PerformSeek(RHOrder *order, RHOrder *following, int animation, int method)
{
    if (m_165)
    {
        m_50->Turn();
        following = reinterpret_cast<RHUnk00584d60 *>(m_130)->FollowingOrder();
        int result = m_50->PerformMotion(order, following, animation, method,
            reinterpret_cast<RHSequenceElementMovement *>(m_130)->GetSpeedFactor(), 0, false);
        if (result == 3 && m_168 == GetSector() &&
            !reinterpret_cast<RHUnk00584d60 *>(m_130)->FollowingOrder() && FUN_0046e270())
            return 3;
        return result;
    }
    if (!m_150)
        return 3;

    unsigned long flags = reinterpret_cast<RHSequenceElementMovement *>(m_130)->m_88;
    bool useSeekPoint = (flags >> 10) & 1;
    if (useSeekPoint && m_150->FUN_00462920() == m_150->m_50->m_20)
        useSeekPoint = false;

    SBGeoVector2D delta;
    float distanceSquared;
    if (m_elementType == 12 && (flags & 0x20000))
    {
        if (m_14c <= 0 && m_154.Unk005fc110(m_150->m_50->m_20).FUN_005fc700(1.0f) > 10.0f)
        {
            RefreshSeek(m_150, reinterpret_cast<RHSequenceElementMovement *>(m_130)->m_94);
            return 2;
        }
        distanceSquared = static_cast<RHSequenceElementMovement *>(m_130)->m_6c.Unk005fc110(m_50->m_20).Unk005fc6d0(1.0f);
    }
    else
    {
        delta = useSeekPoint ? m_150->FUN_00462920().Unk005fc110(m_50->m_20)
                             : m_150->m_50->m_20.Unk005fc110(m_50->m_20);
        if (flags & 0x10000)
            delta.m_y *= 1.7434468f;
        distanceSquared = delta.Unk005fc6d0(1.0f);
    }

    if (!(m_150->m_04 & 3) && m_144 == 14)
        reinterpret_cast<RHSequenceElementMovement *>(m_130)->m_98 =
            distanceSquared < 25.0f ? 1.0f : (distanceSquared < 100.0f ? 1.5f : 2.0f);
    if (m_150->GetSector() == GetSector() && distanceSquared < m_160 * m_160 * 1.1025f)
    {
        if (FUN_0046e270())
            return 3;
        m_50->PerformAction(order, animation, 10, false);
        order->FUN_0054e730();
        --m_14c;
        return 2;
    }
    if (m_14c > 0 || !(m_154.Unk005fc110(m_150->m_50->m_20).FUN_005fc700(1.0f) > 10.0f))
    {
        --m_14c;
        m_50->Turn();
        following = reinterpret_cast<RHUnk00584d60 *>(m_130)->FollowingOrder();
        if (m_50->PerformMotion(order, following, animation, method,
                reinterpret_cast<RHSequenceElementMovement *>(m_130)->GetSpeedFactor(), 0, false) != 3)
            return 2;
        if (!reinterpret_cast<RHUnk00584d60 *>(m_130)->FollowingOrder())
        {
            if (reinterpret_cast<RHUnk00584d60 *>(m_130)->m_4c)
                return 3;
            if (m_150->GetSector() == GetSector() && (m_154 == m_150->m_50->m_20 ||
                    distanceSquared < m_160 * m_160 * 1.1025f))
            {
                if (FUN_0046e270())
                    return 3;
                m_14c = 0;
                return 2;
            }
        }
        else
        {
            if (!m_154.FUN_005fc0e0(m_150->m_50->m_20))
                return 3;
            int nextAnimation = reinterpret_cast<RHUnk00584d60 *>(m_130)->FollowingOrder()->m_24;
            if (nextAnimation != 8 && nextAnimation != 12 && nextAnimation != 17)
                return 3;
            delta = useSeekPoint ? m_150->FUN_00462920().Unk005fc110(m_50->m_20)
                                 : m_150->m_50->m_20.Unk005fc110(m_50->m_20);
            if (flags & 0x10000)
                delta.m_y *= 1.7434468f;
            distanceSquared = delta.Unk005fc6d0(1.0f);
            float reach = (static_cast<short>(m_50->FUN_005bddb0(nextAnimation)) + m_160) * 1.05f;
            if (!(distanceSquared > reach * reach))
                return 3;
        }
    }
    FUN_0046e980(false, false);
    RefreshSeek(m_150, reinterpret_cast<RHSequenceElementMovement *>(m_130)->m_94);
    return 2;
}

// FUNCTION: GAME 0x0046e270
bool RHElementActor::FUN_0046e270()
{
    if (m_15c)
    {
        if (m_150 && (*(unsigned *)((char *)m_150 + 4) & 15) == 12)
            static_cast<RHElementActor *>(m_150)->FUN_0046bcb0(8);
        m_150 = 0;
        m_130->SetState(0, true);
        static_cast<RHSequenceManager *>(m_5c)->Launch("", 0, static_cast<RHSequence *>(m_15c));
        FUN_0046c8e0(0);
        return true;
    }
    return false;
}

// FUNCTION: GAME 0x0046e7c0
void RHElementActor::ChangeLayerAndSector(unsigned short layer, RHSector *sector)
{
    RHActorField<unsigned short>(Info(), 0xde) = layer;
    RHActorField<RHSector *>(Info(), 0xe0) = sector;
}

#define SB_NARROW_STRING_OUTLINE_TIDY
#include "SBNarrowStringAssignment.h"
#undef SB_NARROW_STRING_OUTLINE_TIDY

// FUNCTION: GAME 0x0046e7e0
void RHElementActor::InitializeScript(std::string &name)
{
    if (g_unk0x6c0691 == 1)
    {
        m_1a5 = 1;
        ((std::string &)m_1a8).assign(name);
        RHUnkSectorScript *script = (RHUnkSectorScript *)((char *)this + 0xa8);
        if (!script->Unk00639a30(name))
            SBAssert(1,
                     // STRING: GAME 0x006ae188
                     "P:\\Robin Hood\\RHelementactor.cpp", 7964,
                     // STRING: GAME 0x006ae1ac
                     "ICH GLAUB' DEIN SCHWEIN PFEIFT : Structural error in RHM, an Actor has got a script reference that does not exist !");
        RHActorScriptContext::m_0 = (SBSimpleVirtualMachine *)this;
    }
    FUN_004030a0();
}

// FUNCTION: GAME 0x0046e960
int RHElementActor::FUN_0046e960()
{
    if (m_130 && m_130->m_10 == 0x13)
        return 1;
    return 0;
}

// FUNCTION: GAME 0x0046e980
void RHElementActor::FUN_0046e980(bool first, bool second)
{
    switch (RHActorField<int>(this, 0x144))
    {
    case 0:
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
    case 16:
    case 17:
        if (second)
            ((RHScriptBatchCalls *)this)->Unk0046bd10(3);
        else
            ((RHScriptBatchCalls *)this)->Unk0046bd10(2);
        break;
    case 3:
        if (first)
            ((RHScriptBatchCalls *)this)->Unk0046bd10(2);
        else
            ((RHScriptBatchCalls *)this)->Unk0046bd10(3);
        break;
    case 7:
    case 8:
    case 10:
    case 11:
    case 15:
        if (second)
            ((RHScriptBatchCalls *)this)->Unk0046bd10(9);
        else
            ((RHScriptBatchCalls *)this)->Unk0046bd10(8);
        break;
    case 9:
        if (first)
            ((RHScriptBatchCalls *)this)->Unk0046bd10(8);
        else
            ((RHScriptBatchCalls *)this)->Unk0046bd10(9);
        break;
    case 12:
    case 13:
    case 14:
        ((RHScriptBatchCalls *)this)->Unk0046bd10(14);
        break;
    }
}

// FUNCTION: GAME 0x004846d0
void RHElementActorHuman::UpdateRoll()
{
    RHOrder *order = RHActorField<RHOrder *>(this, 0x134);
    if (order && order->m_24 == 0x7f &&
        RHActorField<RHSequenceElement *>(this, 0x130)->m_10 != 0x4c)
    {
        RHSightObstacle *area = RHActorField<RHSightObstacle *>(RHActorField<void *>(this, 0x50), 0xec);
        SBGeoPoint2D point;
        if (IsRollNeeded(area) && FindRollPoint(point, area, true))
        {
            RHActorField<SBGeoPoint2D>(RHActorField<RHOrder *>(this, 0x134), 0x14) = point;
            RHActorField<RHOrder *>(this, 0x134)->FUN_0054e730();
            void *position = (char *)RHActorField<void *>(this, 0x50) + 4;
            RHActorField<SBGeoPoint2D>(position, 0x44) = point;
            RHActorField<int>(position, 8) = 0;
        }
        else
        {
            void *position = RHActorField<void *>(this, 0x50);
            SBGeoPoint2D *source = (SBGeoPoint2D *)((char *)position + 0x24);
            SBGeoPoint2D *destination = (SBGeoPoint2D *)((char *)position + 0x48);
            *destination = *source;
            RHActorField<int>(position, 0xc) = 0;
        }
    }
}

// TEMPLATE: GAME 0x004e52a0 FOLDED
// ?FUN_004e52a0@RHUnk004e52a0@@QAEXXZ
void RHUnk004e52a0::FUN_004e52a0()
{
    RHScriptNode *head = m_head;
    RHScriptNode *current = head->next;
    while (current != head)
    {
        RHScriptNode *node = current;
        current = current->next;
        node->prev->next = node->next;
        node->next->prev = node->prev;
        ::operator delete(node);
        --m_count;
    }
    ::operator delete(m_head);
    m_head = 0;
    m_count = 0;
}

// Parked: receiver/layer registers and sector-flag shift/test lowering differ.
// STUB: GAME 0x004e9800
unsigned short RHActorGridCalls::FUN_004e9800(const SBGeoPoint2D &point, void *&area, int &layer)
{
    for (short index = RHActorField<unsigned short>(this, 0x3e9c) - 1; index >= 0; --index)
    {
        short result = ((RHElementGrid *)this)->FUN_004e8fc0(point, SBGeoPoint2D(), index, area);
        if (result >= 0)
        {
            if (((RHActorField<unsigned>(area, 0x30) >> 1) & 1) &&
                (RHActorField<unsigned>(area, 0x30) & 1))
            {
                *(unsigned short *)&layer = index;
                return RHActorField<unsigned short>(area, 0x38);
            }
            if (result > 0)
            {
                if ((RHActorField<unsigned>(area, 0x30) >> 10) & 1)
                {
                    area = RHActorField<void *>(area, 0x58);
                    if ((RHActorField<unsigned>(area, 0x30) >> 9) & 1)
                    {
                        *(unsigned short *)&layer = RHActorField<unsigned short>(this, 0x3e9c);
                        return RHActorField<unsigned short>(area, 0x38);
                    }
                }
                else if ((RHActorField<unsigned>(area, 0x30) & 0x8000) == 0x8000)
                {
                    *(unsigned short *)&layer = RHActorField<unsigned short>(area, 0x36);
                    area = RHActorField<void *>(area, 0x98);
                    return RHActorField<unsigned short>(area, 0x38);
                }
            }
        }
    }
    return 0xffff;
}

// TEMPLATE: GAME 0x0053bf20 FOLDED
// ?FUN_0053bf20@RHUnk0053bf20@@QBEPAXXZ
void *RHUnk0053bf20::FUN_0053bf20() const
{
    return m_8;
}

// TEMPLATE: GAME 0x0053bf20 FOLDED
// ?FUN_0053bf20@RHUnk0060fbf0@@QBEPAXXZ
void *RHUnk0060fbf0::FUN_0053bf20() const
{
    return m_8;
}

// TEMPLATE: GAME 0x0063b9a0 FOLDED
// ?FUN_0063b9a0@RHUnk0060fbf0@@QBEEXZ
unsigned char RHUnk0060fbf0::FUN_0063b9a0() const
{
    return m_0;
}

// FUNCTION: GAME 0x00560410
unsigned short RHUnk00560410::FUN_00560410(int value) const
{
    return m_90;
}

// FUNCTION: GAME 0x00585970
void RHUnk00584d60::FUN_00585970(RHOrder *order)
{
    if (order->m_24 == 0x123)
        delete order;
    else
    {
        RHScriptNode *head = RHActorField<RHScriptNode *>(this, 0x1c);
        RHScriptNode *previous = head->prev;
        RHScriptNode *node = (RHScriptNode *)::operator new(sizeof(RHScriptNode));
        node->next = head ? head : node;
        node->prev = previous ? previous : node;
        head->prev = node;
        node->prev->next = node;
        new (&node->data) RHOrder *(order);
        unsigned count = RHActorField<unsigned>(this, 0x20);
        RHActorField<undefined>(this, 0x28) = 1;
        RHActorField<unsigned>(this, 0x20) = count + 1;
        order->m_38 = (RHSequenceElement *)this;
    }
}

// FUNCTION: GAME 0x00587160
int RHSequenceElement::Unk00587160(int argument)
{
    return ((RHHumanMap *)((char *)this + 0x64))->find(argument)->m_value;
}

// FUNCTION: GAME 0x005871b0
SBGeoPoint2D RHActorSequencePointCalls::FUN_005871b0(int key)
{
    SBGeoPoint2D point;
    RHHumanMapIterator position = m_64.find(key);
    if (!(position == m_64.end()))
        point = SBGeoPoint2D(RHActorField<float>(position.m_node, 0x10),
                             RHActorField<float>(position.m_node, 0x14));
    return point;
}

// FUNCTION: GAME 0x005bd650
void RHBonusInfo::FUN_005bd650(int value1, int value2)
{
    RHActorValueList &keys = *(RHActorValueList *)((char *)this + 0x1e0);
    unsigned short index = keys.Find(value1, true);
    if (index == 0xffff)
    {
        RHActorValueList &values = *(RHActorValueList *)((char *)this + 0x204);
        index = values.Find(value1, false);
        if (index == 0xffff)
        {
            RHUnk004b1520List &keyList = *(RHUnk004b1520List *)&keys;
            keyList.FUN_00424410(keyList.end(), *(void *const *)&value1);
            keys.dirty = true;
            RHUnk004b1520List &valueList = *(RHUnk004b1520List *)&values;
            valueList.FUN_00424410(valueList.end(), *(void *const *)&value2);
            values.dirty = true;
            return;
        }
    }
    RHActorValueList &values = *(RHActorValueList *)((char *)this + 0x204);
    ((RHSeqList *)&values)->GoTo(index);
    *(int *)&values.cursor.node->data = value2;
}

// FUNCTION: GAME 0x005bd7b0
void RHBonusInfo::FUN_005bd7b0(int value)
{
    RHActorValueList &keys = *(RHActorValueList *)((char *)this + 0x1e0);
    int count = keys.count;
    keys.value = value;
    keys.searched = true;
    (std::list<int>::iterator &)keys.cursor = ((std::list<int> *)&keys)->begin();
    int position = 0;
    for (; position < count; ++position, ++((std::list<int>::iterator &)keys.cursor))
        if (*(std::list<int>::iterator &)keys.cursor == keys.value)
            break;
    if (position < count)
    {
        keys.found = position;
        keys.dirty = false;
        keys.index = position;
    }
    else
    {
        keys.dirty = true;
        keys.found = -1;
    }
    int index = keys.found;
    if ((unsigned short)index != 0xffff)
    {
        ((RHSeqList *)&keys)->GoTo((unsigned short)index);
        keys.Erase(keys.cursor);
        RHActorValueList &values = *(RHActorValueList *)((char *)this + 0x204);
        ((RHSeqList *)&values)->GoTo((unsigned short)index);
        typedef std::list<void *>::iterator Iterator;
        Iterator current = (Iterator &)values.cursor;
        Iterator (Iterator::*advance)(int) = &Iterator::operator++;
        ((std::list<void *> *)&values)->erase((current.*advance)(0));
        values.dirty = true;
    }
}

// FUNCTION: GAME 0x005df550
RHUnk00613e90 RHUnk00613e90::FUN_005df550(const RHUnk00613e90 &other) const
{
    RHUnk00613e90 result(m_0 - other.m_0, m_4 - other.m_4, m_8 - other.m_8);
    return result;
}

// FUNCTION: GAME 0x005fc0b0
bool SBGeoPoint2D::operator==(const SBGeoPoint2D &other) const
{
    return m_x == other.m_x && m_y == other.m_y;
}

// TEMPLATE: GAME 0x005fc3e0 FOLDED
// ??0SBGeoVector2D@@QAE@ABVSBGeoPoint2D@@@Z
SBGeoVector2D::SBGeoVector2D(const SBGeoPoint2D &other) : SBGeoPoint2D()
{
    FUN_005fc390(other);
}


// STUB: GAME 0x005fc700
float SBGeoPoint2D::FUN_005fc700(float scale) const
{
    float scaled = m_y / scale;
    volatile float &rounded = scale;
    rounded = scaled;
    if (m_x > 0.0f)
    {
        if (!(scaled > 0.0f))
            scaled = -scaled;
        if (scaled >= m_x)
            return scaled;
        return m_x;
    }
    if (scaled > 0.0f)
    {
        float distance = -m_x;
        return distance > rounded ? distance : rounded;
    }
    float distance = -m_x;
    rounded = -rounded;
    return distance > rounded ? distance : rounded;
}

// FUNCTION: GAME 0x00607a70
SBGeoBoundingBox2D::SBGeoBoundingBox2D(const SBGeoBoundingBox2D &other)
{
    ((RHMobileUnk00607da0 *)this)->FUN_00607990((const RHMobileUnk00607da0 &)other);
}

// FUNCTION: GAME 0x0060fbf0
RHUnk0060fbf0::RHUnk0060fbf0()
{
    m_0 = 0;
    m_2 = 0;
    m_4 = 0;
}

// FUNCTION: GAME 0x0060fc00
RHUnk0060fbf0::RHUnk0060fbf0(const RHUnk0060fbf0 &other)
{
    FUN_0060fa30(other);
}

// FUNCTION: GAME 0x0060fc90
RHUnk0060fbf0::~RHUnk0060fbf0()
{
    FUN_0060fa20();
}

// FUNCTION: GAME 0x0060fca0
RHUnk0060fbf0 &RHUnk0060fbf0::FUN_0060fca0(const RHUnk0060fbf0 &other)
{
    if (this != &other)
    {
        FUN_0060fa20();
        FUN_0060fa30(other);
    }
    return *this;
}

// FUNCTION: GAME 0x0060fcc0
unsigned short RHUnk0060fbf0::FUN_0060fcc0() const
{
    return m_2;
}

// FUNCTION: GAME 0x0060fcd0
unsigned short RHUnk0060fbf0::FUN_0060fcd0() const
{
    return m_4;
}

void RHActorEmitWidened(RHUnk0053bf20 *first, RHUnk00560410 *second,
                        RHUnk0060fbf0 *third, RHUnk004e52a0 *list,
                        SBGeoPoint2D *point)
{
    first->FUN_0053bf20();
    second->FUN_00560410(0);
    new RHUnk0060fbf0;
    third->FUN_0060fca0(*third);
    third->FUN_0060fcc0();
    third->FUN_0060fcd0();
    list->FUN_004e52a0();
    point->FUN_005fc700(1.0f);
    ((RHActorSequencePointCalls *)first)->FUN_005871b0(0);
    ((RHSequenceElement *)first)->Unk00587160(0);
    new SBGeoBoundingBox2D(*(SBGeoBoundingBox2D *)first);
}


struct RHUnk0046bbf0OrderList
{
    std::list<RHOrder *> m_list;
    std::list<RHOrder *>::iterator m_current;
};

// FUNCTION: GAME 0x0046bbf0
void RHElementActor::FUN_0046bbf0()
{
    if (RHActorField<void *>(this, 0x130) &&
        RHActorField<int>(RHActorField<void *>(this, 0x130), 0x10) == 0x16)
    {
        RHActorField<int>(RHActorField<void *>(this, 0x130), 0x10) = 0x14;
        RHSeqList &list = RHActorField<RHSeqList>(RHActorField<void *>(this, 0x130), 0x18);
        RHUnk0046bbf0OrderList &orders = (RHUnk0046bbf0OrderList &)list;
        std::list<RHOrder *>::iterator end;
        for (orders.m_current = orders.m_list.begin(); end = orders.m_list.end(), orders.m_current != end; ++orders.m_current)
            delete *orders.m_current;
        RHScriptNode *head = list.m_head;
        RHScriptNode *current = head->next;
        while (current != head)
        {
            RHScriptNode *node = current;
            current = current->next;
            FUN_0048f170(node);
            node->prev->next = node->next;
            node->next->prev = node->prev;
            ::operator delete(node);
            --list.m_count;
        }
        list.m_valid = true;
        ((RHActorActionCalls *)this)->V78(RHActorField<void *>(this, 0x130), 0);
    }
}

// FUNCTION: GAME 0x0046ea20
void RHElementActor::FUN_0046ea20()
{
    SBArray<RHSector *> &sectors = g_unk0x6c0a9c->m_sectors;
    unsigned short count = sectors.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        RHSectorScript *sector = (RHSectorScript *)sectors[index];
        if (sector && (char)(RHActorField<unsigned>(sector, 0x30) & 8) > 0)
        {
            RHElementActor *actor = this;
            bool present = ((RHSectorActorList *)&sector->m_cc)->Unk004b8f80(actor, true) != -1;
            bool inside = sector->FUN_0057ff00(this);
            if (!present)
            {
                if (inside)
                {
                    sector->Enter(this);
                    if (m_elementType == 12 && sector->m_f4 != 14)
                        RHActorField<int>(this, 0x5f0) = sector->m_f4;
                }
            }
            else if (!inside)
            {
                sector->Leave(this);
                if (m_elementType == 12 && sector->m_f4 != 14)
                    RHActorField<int>(this, 0x5f0) = 12;
            }
        }
    }
}

void RHElementActor::Emit(SBFile &file, std::string &name)
{
    FUN_0046c6b0(m_128, 0);
    FUN_00469300(0, false);
    FUN_00469770(0, false, false);
    FUN_0046a900(0, false, false);
    FUN_0046ea20();
    FUN_00464150();
    RHElement::FUN_00462940(0);
    FUN_0046bbf0();
    FUN_0046ad00(this, this);
    RHElementActor::IsIgnored();
    FUN_00463250(0);
    RHElementActor::MouseFocus(0);
    FUN_0046d710();
    FUN_0046d5f0(this, false);
    FUN_0046d750(m_128, 10000);
    FUN_0046e270();
    FUN_0046e960();
    FUN_0046e980(false, false);
    IsDead();
    Serialize(file);
    ExecuteImmediately(0);
    Translate(0, RHcommandUnk0);
    CheckForLineCrossing();
    InitializeScript(name);
    FUN_004626e0();
    FUN_00468ee0(0);
    FUN_00467210();
}

void __stdcall FUN_0048a970(RHElementActor *) {}
