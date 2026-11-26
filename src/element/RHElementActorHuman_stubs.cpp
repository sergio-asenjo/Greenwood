#include "SBNullstr.h"
#include "RHElementActorHuman.h"
#include "RHActorPositionCalls.h"
#include "RHActorAreaCalls.h"
#include "RHFastFindMovementQuery.h"
#include "RHOrderCore.h"
#include "RHSequenceMovementConstruction.h"
#include "RHSectorLift.h"
#include "RHUnk0042fde0.h"

#include "RHWeapon.h"

extern char g_unk0x6c0691;
extern RHElementActor *g_unk0x6c100c;

class RHProfileManager;
RHProfileManager *RHUnk00436500GetProfileManager();

// STUB: GAME 0x0046e2e0
void RHElementActorHuman::FUN_0046e2e0(void *value)
{
    RHUnk00588530 *movement = (RHUnk00588530 *)value;
    RHElementActorHuman *volatile self = this;
    if (movement->m_88 & 0x80)
        FUN_0046e560(movement);

    int index = 0x11b;
    int first;
    int second;
    first = index;
    second = index;
    int action = movement->m_94;
    if (movement->m_10 == 0x16 || movement->m_10 == 0x13)
    {
        int posture = movement->m_58;
        int style;
        if (posture == 2)
        {
            posture = self->m_144;
            style = *(int *)((char *)self->m_50 + 0x8c);
        }
        else
        {
            posture = *(int *)((char *)movement + 0x3c);
            style = *(int *)((char *)movement + 0x40);
        }

        switch (action)
        {
        case 6:
            switch (posture)
            {
            case 8:
                first = 0xa0;
                break;
            case 10:
                if (style == 2)
                {
                    first = 0x52;
                    goto after_switch;
                }
                first = 0x12;
                break;
            }
            if (style >= 0)
            {
                if (style <= 1)
                    second = 5;
                else if (style == 3)
                    second = 0xb;
            }
            break;
        case 10:
            switch (posture)
            {
            case 8:
                first = 0xa0;
                break;
            case 10:
                first = 0x54;
                break;
            case 0x13:
                first = 0xd0;
                break;
            }
            switch (style)
            {
            case 0:
            case 1:
                if (posture != 10)
                    second = 0x33;
                break;
            case 2:
                if (posture != 10)
                    second = 9;
                break;
            case 12:
            case 13:
            case 14:
                second = 0xad;
                break;
            }
            break;
        case 0x10:
            if (posture == 1)
            {
                switch (style)
                {
                case 2:
                    first = 0x51;
                    break;
                case 3:
                    first = 0x53;
                    break;
                default:
                    first = 0xd;
                    break;
                }
            }
            else if (style >= 0 && style <= 1)
                second = 0xf;
            break;
        }
after_switch:
        RHUnk00584d60 *next = (RHUnk00584d60 *)movement->m_4c;
        if (!(next && movement->m_48 == next->m_48 && (next->m_04 == 4 || next->m_10 == 0x53)))
        {
            if (action == 6)
                index = 8;
            else if (action == 10)
                index = ((movement->m_88 & 0x1000) != 0) ? 0x9c : 0xc;
            else if (action == 0x10)
                index = 0x11;
        }

        if (first != 0x11b)
        {
            short height = (short)((RHSprite *)self->m_50)->FUN_005bddb0(first);
            movement->FUN_005892a0(first, action, (float)height, *(SBGeoPoint2D *)((char *)self->m_50 + 0x24));
        }
        if (second != 0x11b)
        {
            short height = (short)((RHSprite *)self->m_50)->FUN_005bddb0(second);
            movement->FUN_005892a0(second, action, (float)height, *(SBGeoPoint2D *)((char *)self->m_50 + 0x24));
        }
        if (index != 0x11b && (movement->m_88 & 0x40) == 0)
        {
            short height = (short)((RHSprite *)self->m_50)->FUN_005bddb0(index);
            movement->FUN_00589490(index, action, (float)height, *(SBGeoPoint2D *)((char *)self->m_50 + 0x24));
        }
    }
    movement->FUN_00589ca0();
}

// STUB: GAME 0x0046e560
void RHElementActorHuman::FUN_0046e560(RHUnk00588530 *movement)
{
    RHSequenceOrderList &orders = movement->m_orders;
    const RHUnk0042fde0 &segment = *(const RHUnk0042fde0 *)((const char *)movement->m_80 + 4);
    SBGeoVector2D direction = segment.FUN_0042fde0();
    SBGeoPoint2D origin;
    SBGeoPoint2D destination;
    unsigned count = (unsigned short)orders.size();
    int firstIndex = *(int *)((char *)movement + 0x44);
    if (count - firstIndex > 1)
    {
        orders.GoTo((unsigned short)(count - 2));
        origin = (*orders.m_cursor)->m_14;
    }
    else
        origin = *(SBGeoPoint2D *)((char *)m_50 + 0x24);

    segment.FUN_0060b910(destination, origin);
    int style = *(int *)((char *)movement + 0x3c);
    RHEngineReinforcementCalls *grid = (RHEngineReinforcementCalls *)Grid();
    unsigned short layer = *(unsigned short *)((char *)m_50 + 0xde);
    if (!grid->FUN_004f6c20(origin, destination, layer, FUN_00468ee0(style)))
        return;

    if (!orders.empty())
        orders.back()->m_14 = destination;
    int candidate = (unsigned short)orders.size() - 3;
    int removal = candidate + 1;
    while (candidate >= firstIndex)
    {
        SBGeoVector2D extent = FUN_00468ee0(style);
        layer = *(unsigned short *)((char *)m_50 + 0xde);
        orders.GoTo((unsigned short)candidate);
        if (!grid->FUN_004f6c20((*orders.m_cursor)->m_14, destination, layer, extent))
            break;
        orders.GoTo(removal);
        delete *orders.m_cursor;
        orders.erase(orders.m_cursor);
        orders.m_dirty = true;
        if ((unsigned short)orders.size() - (unsigned)firstIndex <= 2)
            break;
        --candidate;
        --removal;
    }
}
// Parked: return-zero placeholder; the 11031 B native slot-35 body is not reconstructed.
// STUB: GAME 0x00475bd0
int RHElementActorHuman::FUN_00475bd0(RHOrder *) { return 0; }

// FUNCTION: GAME 0x00464230
bool RHElementActor::FUN_00464230()
{
    struct ElementSlot
    {
        RHSequenceElement *value;
    };
    volatile ElementSlot elementSlot = {m_130};

    if (m_71 != 0)
    {
        RHBonusInfoBase *position = Position();
        *(RHUnk00613e90 *)((char *)position + 0x28) = *(RHUnk00613e90 *)((char *)position + 0x0c);
        *(SBGeoPoint2D *)((char *)position + 0x3c) = *(SBGeoPoint2D *)((char *)position + 0x20);
        ((RHActorPositionCalls *)Position())->FUN_00464530(m_80);
        m_71 = 0;
        goto update;
    }
    if (m_70 == 0)
        goto updated;
    {
        RHBonusInfoBase *position = Position();
        *(RHUnk00613e90 *)((char *)position + 0x28) = *(RHUnk00613e90 *)((char *)position + 0x0c);
        *(SBGeoPoint2D *)((char *)position + 0x3c) = *(SBGeoPoint2D *)((char *)position + 0x20);
    }
    {
        RHBonusInfoBase *position = Position();
        *(RHUnk00613e90 *)((char *)position + 0x0c) = m_74;
        *(int *)((char *)position + 4) = 1;
    }
    m_70 = 0;

update:
    Position()->FUN_0055f290();
    Info()->FUN_005bd560(0, true);
    CheckForLineCrossing();

updated:
    if (m_130 != 0)
    {
        RHOrder *order;
        if (*(int *)((char *)m_130 + 0x20) > 0)
        {
            RHSequenceOrderList *list = (RHSequenceOrderList *)((char *)m_130 + 0x18);
            list->GoTo(0);
            order = *list->m_cursor;
        }
        else
            order = 0;
        m_134 = order;
        if (order == 0)
            FUN_004645f0();
    }
    else
        m_134 = 0;

    if (m_134 == 0)
    {
        if (m_149 != 0)
            return true;
        ((RHScriptBatchCalls *)this)->Unk00464630();
    }

    {
        RHBonusInfoBase *position = Position();
        *(RHUnk00613e90 *)((char *)position + 0x28) = *(RHUnk00613e90 *)((char *)position + 0x0c);
        *(SBGeoPoint2D *)((char *)position + 0x3c) = *(SBGeoPoint2D *)((char *)position + 0x20);
    }

    if (m_134 != 0 && m_114 != m_134->m_34)
    {
        m_148 = 1;
        m_114 = m_134->m_34;
    }

    m_140 = ((RHHumanVirtualCalls *)this)->V08c(m_134);
    m_13c = 0;

    RHSequenceElement *current = m_130;
    if (current == 0)
        goto stateDone;
    {
        int state = current->m_10;
        if (state == 0xa0)
        {
            if (m_14c != 0)
            {
                --m_14c;
                goto stateDone;
            }
            goto complete;
        }
        if (state != 0xa9)
            goto stateDone;
        {
            char *data = *(char **)((char *)current + 0x7c);
            RHSectorLift *lift = *(RHSectorLift **)((char *)current + 0x78);
            if (*(void **)((char *)Info() + 0xe0) != *(void **)(data + 0xc))
                goto stateDone;
            if (*(int *)(data + 0x88) == 4)
            {
                if (!lift->FUN_0057dec0())
                    goto stateDone;
                ((RHActorAreaCalls *)lift)->FUN_0057df20(this, true);
            }
            else
            {
                if (!lift->FUN_0057def0())
                    goto stateDone;
                ((RHActorAreaCalls *)lift)->FUN_0057dfc0(this, true);
            }
        }
    }
complete:
    m_140 = 3;
stateDone:

    m_148 = 0;
    if (*(int *)((char *)Info() + 0x134) != 0)
        *(int *)((char *)Info() + 0x134) = 0;

    CheckForLineCrossing();

    switch (m_140)
    {
    case 0:
        if (m_134 != 0)
            m_134->m_2e = 1;
        break;
    case 3:
        FUN_004645f0();
        break;
    case 4:
    {
        RHSequenceElement *order = elementSlot.value;
        if (order != 0)
            order->FUN_00585970((void *)5, true);
    }
    break;
    }

    if (*(char *)((char *)this + 0x100) != 0)
    {
        int action;
        if (m_134 == 0)
            action = 0x11b;
        else
            action = m_134->m_24;
        if (action != m_10c && g_unk0x6c0691 != 0)
        {
            RHElementActor *saved = g_unk0x6c100c;
            g_unk0x6c100c = this;
            if (m_134 == 0)
                action = 0x11b;
            else
                action = m_134->m_24;
            m_108.ActionChange(action, m_10c);
            g_unk0x6c100c = saved;
            m_10c = m_134 == 0 ? 0x11b : m_134->m_24;
        }
    }
    return true;
}

// FUNCTION: GAME 0x005c1b20
RHUnkHumanPlacementA::RHUnkHumanPlacementA(int value)
{
    ((RHWeapon *)this)->RHWeapon::RHWeapon();
    void **array = *(void ***)((char *)(void *)RHUnk00436500GetProfileManager() + 0x34);
    void *element = array[value];
    m_profile = element;
    m_vptr = 0x679e48;
}

// FUNCTION: GAME 0x00450040
RHUnkHumanPlacementB::RHUnkHumanPlacementB(int value)
{
    ((RHWeapon *)this)->RHWeapon::RHWeapon();
    void **array = *(void ***)((char *)(void *)RHUnk00436500GetProfileManager() + 0x44);
    void *element = array[value];
    m_profile = element;
    m_vptr = 0x67765c;
}
// FUNCTION: GAME 0x0051afe0
bool RHUnkHumanPositionRange::FUN_0051afe0(RHUnk00571160Position position)
{
    if (position.area == m_10 && FUN_0040ec60(*(const RHMalignityPosition *)&position, m_20).Unk005fc6d0(1.0f) <= 400.0f)
        return true;
    if (position.area == m_0c && FUN_0040ec60(*(const RHMalignityPosition *)&position, m_18).Unk005fc6d0(1.0f) <= 400.0f)
        return true;
    return false;
}

SBGeoPoint2D RHHumanActorCalls::FUN_004237d0() { return *(SBGeoPoint2D *)this; }

// TEMPLATE: GAME 0x00424410 FOLDED
// ?FUN_00424410@RHHumanFloatList@@QAE?AURHHumanFloatIterator@@U2@ABM@Z
RHHumanFloatIterator RHHumanFloatList::FUN_00424410(RHHumanFloatIterator position, const float &value)
{
    RHHumanFloatNode *next = position.node;
    RHHumanFloatNode *previous = next->previous;
    RHHumanFloatNode *node = (RHHumanFloatNode *)operator new(sizeof(RHHumanFloatNode));
    node->next = next ? next : node;
    node->previous = previous ? previous : node;
    next->previous = node;
    node->previous->next = node;
    new (&node->value) float(value);
    ++m_count;
    return RHHumanFloatIterator(node);
}

RHHumanFloatIterator RHHumanFloatList::FUN_0044e8b0(RHHumanFloatIterator, RHHumanFloatIterator last) { return last; }
RHHumanFloatIterator RHHumanFloatList::FUN_0046eb80() { return RHHumanFloatIterator(m_head->next); }

class RHNPCBaseCalls
{
public:
    bool FUN_004799e0(SBFile &file);
};

bool RHNPCBaseCalls::FUN_004799e0(SBFile &file)
{
    return ((RHElementActorHuman *)this)->Serialize(file);
}
