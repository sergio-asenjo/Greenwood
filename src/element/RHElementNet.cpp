#include "SBNullstr.h"
#include "RHElementNet.h"
#include "RHElementActorPC.h"
#include "RHElementActorCivilianCore.h"
#include "RHArtificialIntelligenceCore.h"
#include <new>
#include "RHSpriteCore.h"
#include "RHRepulsivePointList.h"
#include "RHBonusInfo.h"
#include "RHEngineWidenedCalls.h"
#include "RHSequenceManager.h"
#include "RHSequenceTimedCalls.h"
#include "RHUnk00571160Position.h"
#include "RHUnk005a3450.h"

class RHNetVictimCalls
{
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44(int state);
    virtual bool V48();
};

#include "RHActorCancelCalls.h"

class RHScriptBatchCalls
{
public:
    void Unk00464630();
};

extern float g_unk0x677554;
extern float g_unk0x006774cc;

inline void RHNetCopyPosition(float *destination, const char *sprite)
{
    float y = *(const float *)(sprite + 0x28);
    float x = *(const float *)(sprite + 0x24);
    destination[0] = x;
    destination[1] = y;
}

inline void RHNetPushRepulsivePoint(RHRepulsivePointList &list, void *point)
{
    RHRepulsivePointList::NodePtr next = list._Head;
    RHRepulsivePointList::NodePtr previous = next->_Prev;
    RHRepulsivePointList::NodePtr node = static_cast<RHRepulsivePointList::NodePtr>(
        operator new(sizeof(RHRepulsivePointList::Node)));
    node->_Next = next ? next : node;
    node->_Prev = previous ? previous : node;
    next->_Prev = node;
    node->_Prev->_Next = node;
    new (&node->_Value) void *(point);
    ++list._Size;
    list.m_10 = true;
}

inline RHScriptNode *&RHNetSetCursor(RHNetListStorage &list, RHScriptIter iterator)
{
    list.m_0c = iterator.node;
    return list.m_0c;
}

inline void RHNetGoTo(RHNetListStorage &list, int wanted)
{
    int size = list.m_08;
    if (list.m_10)
    {
        if (wanted <= (size + 1) / 2)
        {
            std::bidirectional_iterator_tag category;
            FUN_005c9010((RHUnk005c9010Iterator &)RHNetSetCursor(list, RHScriptIter(list.m_04->next)), wanted, category);
        }
        else
        {
            std::bidirectional_iterator_tag category;
            FUN_005c9010((RHUnk005c9010Iterator &)RHNetSetCursor(list, RHScriptIter(list.m_04)), wanted - size, category);
        }
        list.m_10 = false;
        list.m_14 = wanted;
    }
    else
    {
        int previous = list.m_14;
        if (wanted != previous)
        {
            if (wanted < previous)
            {
                if (wanted < (previous + 1) / 2)
                {
                    RHScriptIter &cursor = (RHScriptIter &)list.m_0c;
                    cursor = ((RHUnk0046eb30 *)&list)->FUN_0046eb80();
                    std::bidirectional_iterator_tag category;
                    FUN_005c9010((RHUnk005c9010Iterator &)cursor, wanted, category);
                }
                else
                {
                    std::bidirectional_iterator_tag category;
                    FUN_005c9010((RHUnk005c9010Iterator &)list.m_0c, wanted - previous, category);
                }
            }
            else if (wanted < (previous + size) / 2)
            {
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)list.m_0c, wanted - previous, category);
            }
            else
            {
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)RHNetSetCursor(list, RHScriptIter(list.m_04)), wanted - size, category);
            }
            list.m_14 = wanted;
        }
    }
}

DECOMP_SIZE_ASSERT(RHElementNet, 0x1c8)
DECOMP_SIZE_ASSERT(RHNetListStorage, 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHNetListStorage, m_searching) == 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHNetListStorage, m_found) == 0x1c)
DECOMP_STATIC_ASSERT(offsetof(RHNetListStorage, m_searchValue) == 0x20)
DECOMP_SIZE_ASSERT(RHUnk005209d0, 0x14)
DECOMP_SIZE_ASSERT(RHUnk00520ae0, 0x40)

// FUNCTION: GAME 0x004b07c0
RHElementNet::RHElementNet(void *victim) : RHElementProjectile(0x11, victim)
{
    *(unsigned long *)this = 0x006785dc;
    *(unsigned long *)((char *)this + 0xb0) = 9;
}

// FUNCTION: GAME 0x004b0860
void *RHElementNet::FUN_004b0860(unsigned flags)
{
    this->RHElementNet::~RHElementNet();
    if (flags & 1)
        operator delete(this);
    return this;
}

// STUB: GAME 0x004b0880
RHElementNet::~RHElementNet()
{
    RHScriptNode *head = m_19c.m_04;
    RHScriptNode *node = head->next;
    while (node != head)
    {
        RHScriptNode *erased = node;
        node = node->next;
        erased->prev->next = erased->next;
        erased->next->prev = erased->prev;
        operator delete(erased);
        --m_19c.m_08;
    }
}

// FUNCTION: GAME 0x004b09f0
void RHElementNet::FUN_004b8230()
{
    RHUnk00571160Position position;
    m_50->GetPosition(position);
    RHSprite *sprite = m_50;
    RHUnk005a3450 *obstacle = static_cast<RHUnk005a3450 *>(sprite->m_e8);
    if (!obstacle)
    {
        sprite->m_c.z = 0.001f;
        sprite->SetValidity(1);
    }
    else if (sprite->Layer() != 0xffff)
    {
        float height = obstacle->FirstPlane().FUN_005df9e0(sprite->m_c.x, sprite->m_c.y) + g_unk0x006774cc;
        m_actorInfo->m_4.SetHeight(height);
    }
    m_actorInfo->m_4.FUN_0055f290();
    RHElementActorNPC::Noise(1, reinterpret_cast<RHAnimalNoisePosition &>(position), m_actorInfo->m_4.Height(), 0);
}

static inline void SetNetAnimation(RHElementNet *net, int animation)
{
    if (net->m_b4 != animation)
    {
        net->m_b4 = animation;
        net->m_50->FUN_005bd450();
        net->m_50->FUN_005b76e0(animation, 0);
    }
}

static inline void UpdateNetVictimDisplayOrder(RHElementNet *net)
{
    unsigned count = net->m_19c.m_08;
    for (unsigned index = 0; index < count; ++index)
    {
        RHNetListStorage &victims = net->m_19c;
        ((RHSectorActorList *)&victims)->Unk005c8e40(index);
        RHElementActorHuman *victim = static_cast<RHElementActorHuman *>(victims.m_0c->data);
        if (victim->m_23c == 1)
            victim->m_actorInfo->FUN_005bd560(net, true);
    }
}

static inline void SetNetPosition(RHSprite *sprite, const RHUnk00613e90 &position)
{
    sprite->m_4 = 1;
    sprite->m_c = position;
}

static inline void ComputeNetDisplayOrder(RHElementNet *net, RHUnk00613e90 &position, float offset)
{
    position.y -= offset;
    SetNetPosition(net->m_50, position);
    net->m_actorInfo->FUN_005bd560(0, true);
    position.y += offset;
}

// STUB: GAME 0x004b0a90
char RHElementNet::FUN_004b9f40()
{
    if (m_132)
    {
        RHElementProjectile::FUN_004b9f40();
        if (m_50->m_c.z - m_10c.z <= g_unk0x677554 && m_50->m_60.z < 0.0f)
        {
            ApplyEffect();
            UpdateNetVictimDisplayOrder(this);
        }
        if (m_1c0)
        {
            if (--m_1c0 == 0)
            {
                if (m_1c4)
                    SetNetAnimation(this, 0xe0);
                else
                    SetNetAnimation(this, 0xdd);
            }
        }
        else if (m_b4 == 0xc4)
            ((RHEngineWidenedCalls *)m_50)->FUN_005b7f60(3);
        else
            ((RHEngineWidenedCalls *)m_50)->FUN_005b7f60(14);
        m_1c5 = 1;
        return true;
    }

    if (m_1c5)
    {
        m_1c5 = 0;
        RHUnk00613e90 position = m_50->m_c;
        if (m_1c4)
            ComputeNetDisplayOrder(this, position, 10.0f);
        else
            ComputeNetDisplayOrder(this, position, 40.0f);
        SetNetPosition(m_50, position);
        m_50->SetValidity(7);
        UpdateNetVictimDisplayOrder(this);
    }
    switch (m_b4)
    {
    case 0xdd:
        if (m_19c.m_08 == 0)
            SetNetAnimation(this, 0xc3);
        else
            SetNetAnimation(this, 0xde);
        break;
    case 0xe0:
        SetNetAnimation(this, 0xe1);
        break;
    case 0xde:
        if (!FUN_004b19d0())
        {
            ((RHEngineWidenedCalls *)m_50)->FUN_005b7f60(10);
            break;
        }
    case 0xc3:
    case 0xe1:
        ((RHEngineWidenedCalls *)m_50)->FUN_005b7f60(0);
        break;
    case 0xdf:
        ((RHEngineWidenedCalls *)m_50)->FUN_005b7f60(8);
        break;
    }
    return true;
}

static inline int FindNetVictim(RHNetListStorage &list, RHElementActorHuman *actor)
{
    list.m_searchValue = actor;
    list.m_searching = true;
    list.m_0c = list.m_04->next;
    int count = list.m_08;
    for (int index = 0; index < count; ++index)
    {
        if (list.m_0c->data == list.m_searchValue)
        {
            list.m_found = index;
            list.m_10 = false;
            list.m_14 = index;
            return index;
        }
        list.m_0c = list.m_0c->next;
    }
    list.m_10 = true;
    list.m_found = -1;
    return -1;
}

// STUB: GAME 0x004b0e50
void RHElementNet::ApplyEffect()
{
    if (m_1c4)
        return;

    RHUnk00613e90 landing = m_10c;
    SBList<RHElementActorHuman *> candidates;
    unsigned short count = (unsigned short)g_pEngine->m_actors.size();
    for (unsigned i = 0; i < count; ++i)
    {
        RHElementActor *element = g_pEngine->m_actors[(unsigned short)i];
        if (!element->m_12 || (element->RHElement::m_04 & 7) != 4)
            continue;
        RHElementActorHuman *human = static_cast<RHElementActorHuman *>(element);
        RHUnk00613e90 delta(human->m_50->m_c, landing);
        delta.y *= 1.7434468f;
        if (!(delta.y * delta.y + delta.x * delta.x + delta.z * delta.z < 1600.0f))
            continue;

        bool remark;
        bool deflected;
        if (human->m_kind5 == 0x14)
        {
            remark = human->IsVIP();
            deflected = human->IsRider();
        }
        else if (human->m_kind5 == 4)
        {
            remark = static_cast<RHElementActorCivilian *>(human)->FUN_00470ce0();
            deflected = false;
        }
        else
        {
            remark = false;
            deflected = static_cast<RHElementActorPC *>(human)->FUN_0049d4f0(0x11);
        }
        if (remark)
        {
            RHElementActorNPC *npc = static_cast<RHElementActorNPC *>(human);
            npc->Intelligence(npc->AIBaseOffsets()[1])->Unk00418c40(0x74, 0);
        }
        else if (!deflected)
        {
            candidates.InsertLast(human);
            continue;
        }
        SetNetAnimation(this, 0xe0);
        if (m_19c.m_08)
            return;
        m_1c4 = 1;
        break;
    }

    if (!m_1c4)
    {
        unsigned length = candidates.Count();
        for (unsigned index = 0; index < length; ++index)
        {
            ((RHSectorActorList *)&candidates)->Unk005c8e40(index);
            RHElementActorHuman *victim = *candidates.Current();
            if (FindNetVictim(m_19c, victim) != -1)
                continue;
            m_19c.FUN_00424410(m_19c.end(), victim);
            m_19c.m_10 = true;
            ++victim->m_23c;
            victim->FUN_0047ca50();
            RHUnk005861c0 *action = new RHUnk005861c0(1, 0x2c, victim, this);
            static_cast<RHSequenceManager *>(m_5c)->Unk0058a940("", 0, action);
        }
    }
    else
    {
        RHScriptIter current(m_19c.m_04->next);
        RHScriptIter end = m_19c.end();
        while (current.node != end.node)
            ((RHUnk0046eb30 *)&m_19c)->erase(current++);
        m_19c.m_10 = true;
    }
}

// FUNCTION: GAME 0x004b1270
void RHElementNet::FUN_004b1270()
{
    unsigned count = m_19c.m_08;
    for (unsigned index = 0; index < count; ++index)
    {
        RHNetListStorage &list = m_19c;
        ((RHTitbitList *)&list)->At(index);
        char *victim = (char *)list.m_0c->data;
        if (--*(short *)(victim + 0x23c) == 0)
        {
            if (*(int *)(*(char **)(victim + 0x50) + 0x8c) == 0x11)
                ((RHNetVictimCalls *)victim)->V44(3);
            ((RHElementActor *)victim)->FUN_0046bcb0(5);
            ((RHScriptBatchCalls *)victim)->Unk00464630();
            (*(RHBonusInfo **)(victim + 0x50))->FUN_005bd560(0, true);
            if ((*(unsigned *)(victim + 4) & 0xf) == 4)
            {
                ((RHArtificialIntelligence *)(victim + 0x49c + (*(int **)(victim + 0x49c))[1]))->DispatchWorldEvent(0x1e);
                if (!((RHNetVictimCalls *)victim)->V48() && !*(victim + 0x1ce))
                    RHElementActorNPC::FUN_0048c6a0(victim, 1);
            }
        }
    }
    RHScriptNode *head = m_19c.m_04;
    RHScriptNode *node = head->next;
    while (node != head)
    {
        RHScriptNode *erased = node;
        node = node->next;
        erased->prev->next = erased->next;
        erased->next->prev = erased->prev;
        operator delete(erased);
        --m_19c.m_08;
    }
    m_19c.m_10 = true;
}

// FUNCTION: GAME 0x004b1380
void RHElementNet::GetRepulsiveObjects(RHRepulsivePointList &points, RHRepulsiveLineList &, RHElementActor *)
{
    if (!*((char *)this + 0x132) && !m_1c4 && m_19c.m_08)
    {
        RHNetCopyPosition((float *)((char *)this + 0xc0), *(const char **)((char *)this + 0x50));
        RHNetCopyPosition((float *)((char *)&m_15c + 4), *(const char **)((char *)this + 0x50));
        RHUnk00520ae0 *outer = &m_member;
        outer->SetForce(40.0f, 15.0f);
        RHUnk00520ae0 *inner = &m_15c;
        inner->SetForce(15.0f, 30.0f);
        RHNetPushRepulsivePoint(points, outer);
        RHNetPushRepulsivePoint(points, inner);
    }
}

// FUNCTION: GAME 0x004b14a0
bool RHElementNet::FUN_004b14a0(void *point, void *pc, int focus) const
{
    if (*((char *)this + 0x12) && pc &&
        *(unsigned short *)(*(char **)((char *)this + 0x50) + 0xde) != 0xffff &&
        *(unsigned int *)((char *)g_pEngine + 0x4a00) <= 1 && focus == 3)
        return !*((char *)this + 0x132) && static_cast<RHElementActorPC *>(pc)->FUN_0049d4f0(0x11) &&
               (*(RHSprite **)((char *)this + 0x50))->FUN_005b9e30(point, *(void **)((char *)this + 0x54), false);
    return false;
}

// FUNCTION: GAME 0x004b1520
bool RHElementNet::Serialize(SBFile &file)
{
    RHElementProjectile::Serialize(file);
    unsigned int count;
    void *value;
    if (file.m_bLoading)
    {
        RHNetListStorage &list = m_19c;
        list.FUN_0044e8b0(((RHUnk0046eb30 *)&list)->FUN_0046eb80(), list.end());
        list.m_10 = true;
        if (file.Access(&count, 2) < 0)
        {
            SBString *error = file.GetError();
            SBAssert(0,
                     // STRING: GAME 0x006aece4
                     "P:\\Robin Hood\\RHElementNet.cpp",
                     523, "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
            return false;
        }
        for (unsigned short index = 0; index < (unsigned short)count; ++index)
        {
            g_pEngine->FUN_004c3bd0(file, value);
            list.FUN_00424410(list.end(), value);
            list.m_10 = true;
        }
    }
    else
    {
        count = m_19c.m_08;
        if (file.Access(&count, 2) < 0)
        {
            SBString *error = file.GetError();
            SBAssert(0, "P:\\Robin Hood\\RHElementNet.cpp", 535,
                     "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
            return false;
        }
        for (unsigned short index = 0; index < (unsigned short)count; ++index)
        {
            RHNetListStorage &list = m_19c;
            ((RHTitbitList *)&list)->At(index);
            value = list.m_0c->data;
            g_pEngine->FUN_004c3bd0(file, value);
        }
    }
    if (file.Access(&m_1c0, 4) < 0)
    {
        SBString *error = file.GetError();
        SBAssert(0, "P:\\Robin Hood\\RHElementNet.cpp", 544,
                 "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
        return false;
    }
    if (file.Access(&m_1c4, 1) < 0)
    {
        SBString *error = file.GetError();
        SBAssert(0, "P:\\Robin Hood\\RHElementNet.cpp", 545,
                 "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
        return false;
    }
    if (file.Access(&m_1c5, 1) < 0)
    {
        SBString *error = file.GetError();
        SBAssert(0, "P:\\Robin Hood\\RHElementNet.cpp", 546,
                 "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
        return false;
    }
    return true;
}

// FUNCTION: GAME 0x004b19d0
bool RHElementNet::FUN_004b19d0()
{
    unsigned count = m_19c.m_08;
    for (unsigned short index = 0; index < (unsigned short)count; ++index)
    {
        RHNetListStorage &list = m_19c;
        RHNetGoTo(list, index);
        char *element = *(char **)((char *)list.m_0c->data + 0x134);
        if (element && *(int *)(element + 0x24) == 0x85)
            return true;
    }
    return false;
}

#include "RHPathObstacleGrid.h"
#include "RHSequenceConstructionCalls.h"
#include "RHSequenceInteractionAction.h"
#include "RHSequenceMovementConstruction.h"
#include "RHActorMessage.h"
#include "RHMessenger.h"
#include "RHTitbitsCore.h"

extern RHMessenger *RHUnk00546050();
extern RHTitbits *g_unk0x6c10e8;

// FUNCTION: GAME 0x004b1b10
bool RHElementNet::FUN_004b26a0(const SBGeoPoint2D *, unsigned short flags, RHElementActorPC *actor)
{
    RHSequence *sequence;
    int animation;
    if (flags & 8)
    {
        if (!RHUnk00546050()->Flag20())
        {
            actor->FUN_0046bb80();
            return true;
        }
        animation = 10;
    }
    else
        animation = actor->m_50->m_88 == 10 ? 16 : 6;
    SBGeoBoundingBox2D box(actor->m_50->Box().FUN_006090d0(m_50->m_20));
    if (m_64->FUN_004f5890(box, m_50->Layer()))
    {
        sequence = new RHSequence;
        RHUnk00588530 *movement = new RHUnk00588530(1, 21, actor, animation, this, (float)(V68() + 15), 0x10000);
        movement->AppendToSequence(sequence);
        RHSequence *postSequence = new RHSequence;
        RHUnk00585ea0 *action = new RHUnk00585ea0(1, 0x54, actor, this);
        action->AppendToSequence(postSequence);
        movement->m_68 = postSequence;
        if (RHUnk00546050()->Flag20())
        {
            {
                unsigned short focus = RHUnk00546050()->Value26();
                unsigned short layer = m_50->m_da;
                RHUnk00613e90 position;
                actor->SetQuickActionSequence(sequence, 0, focus,
                    g_unk0x6c10e8->AddTitbit(position, layer, (RHtitbitKind)3, this, 0x27, actor, animation == 10, 0xffffffff));
            }
            RHUnk00546050()->RHUnk005460c0(RHUnk00549250(6, 0));
        }
        else
            static_cast<RHSequenceManager *>(m_5c)->Launch("", 0, sequence);
        return true;
    }
    return false;
}

void RHElementNet::Emit(SBFile &file)
{
    FUN_004b0860(0);
    FUN_004b1270();
    FUN_004b19d0();
    FUN_004b14a0(0, 0, 0);
    RHElementNet::Serialize(file);
}
