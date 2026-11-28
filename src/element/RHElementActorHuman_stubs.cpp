#include "SBNullstr.h"
#include "RHElementActorHuman.h"
#include "RHElementActorPC.h"
#include "RHElementActorSoldierCore.h"
#include "RHActorPositionCalls.h"
#include "RHActorAreaCalls.h"
#include "RHFastFindGridCore.h"
#include "RHOrderCore.h"
#include "RHSequenceMovementConstruction.h"
#include "RHSequenceInteractionAction.h"
#include "RHSectorLift.h"
#include "RHUnk0042fde0.h"

#include "RHWeapon.h"
#include "RHSword.h"

extern char g_unk0x6c0691;
extern RHElementActor *g_unk0x6c100c;

class RHProfileManager;
RHProfileManager *RHUnk00436500GetProfileManager();

// STUB: GAME 0x0046e2e0
void RHElementActor::PostProcessPath(RHSequenceElementMovement *movement)
{
    RHElementActor *volatile self = this;
    if (movement->m_88 & 0x80)
        PostProcessPathToLine(movement);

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
void RHElementActor::PostProcessPathToLine(RHSequenceElementMovement *movement)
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
    RHFastFindGrid *grid = m_64;
    unsigned short layer = *(unsigned short *)((char *)m_50 + 0xde);
    if (!grid->IsReachableThick(origin, destination, layer, FUN_00468ee0(style)))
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
        if (!grid->IsReachableThick((*orders.m_cursor)->m_14, destination, layer, extent))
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
// Several human-specific orders are still missing.
// STUB: GAME 0x00475bd0
int RHElementActorHuman::Execute(RHOrder *order)
{
    if (m_149)
        return 2;
    if (!order)
        return 3;
    int action = order->m_24;
    int result;
    switch (action)
    {
    case 0x132:
        FUN_00485940(0, 2, order->m_2a != 0, order->m_float04);
        return 3;
    case 0x55:
    case 0x110:
        result = m_50->PerformAction(order, action, 0, false);
        if (result == 1)
        {
            reinterpret_cast<RHScriptBatchCalls *>(this)->Unk0046bd10(4);
            if (m_elementType == 12 && !m_130->m_60)
                RHUnk00546050()->RHUnk005460c0(RHUnk00549250(0x16, this, 1));
        }
        return result;
    case 0x56:
    case 0x111:
        result = m_50->PerformAction(order, action, 0, false);
        if (result == 1)
        {
            if (action == 0x56)
                FUN_00462940(1);
            reinterpret_cast<RHScriptBatchCalls *>(this)->Unk0046bd10(0);
            if (m_elementType == 12)
            {
                RHElementActorPC *pc = static_cast<RHElementActorPC *>(this);
                if (!pc->GetAmmoAmount(static_cast<RHaction>(1)))
                    pc->FUN_0049d890(pc->FUN_0049d590(1));
                else if (!m_130->m_60)
                    RHUnk00546050()->RHUnk005460c0(RHUnk00549250(0x17, this, 1));
            }
        }
        return result;
    case 0x58:
    case 0x113:
        result = m_50->PerformAction(order, action, 0, false);
        if (result == 1)
            reinterpret_cast<RHScriptBatchCalls *>(this)->Unk0046bd10(0);
        return result;
    case 0x5b:
    case 0x116:
    case 0x5a:
    case 0x115:
        result = m_50->PerformAction(order, action, 0, false);
        if (result == 0 || result == 3)
            reinterpret_cast<RHScriptBatchCalls *>(this)->Unk0046bd10(action == 0x5b || action == 0x116 ? 4 : 5);
        return result;
    case 0x5d:
    case 0x118:
    case 0x5e:
    case 0x119:
    {
        RHSequenceElement *shot = m_130;
        if (m_148)
        {
            if (!CheckSequenceElementValidity(shot, true))
                return 4;
            RHElement *target = static_cast<RHElement *>(reinterpret_cast<RHUnk00585ea0 *>(shot)->m_64);
            m_50->SetHeading(target->FUN_004237d0().Unk005fc110(FUN_004237d0()).FUN_005fcc50(0.57357645f));
        }
        int turning = m_50->Turn() ? 11 : 0;
        result = m_50->PerformAction(order, action, turning, false);
        if (result == 0)
        {
            if (action == 0x5e || action == 0x119)
                shot = m_130;
            ShootWithBowAt(static_cast<RHElement *>(reinterpret_cast<RHUnk00585ea0 *>(shot)->m_64));
            Unk0046bcf0(m_50->m_88 == 23 ? 23 : 1, 4);
        }
        return result;
    }
    case 0x34:
        if (m_148)
        {
            if (order->m_30)
                m_50->SetHeading(order->m_30->FUN_004237d0().Unk005fc110(FUN_004237d0()).FUN_005fcc50(0.57357645f));
            Unk0046bcf0(1, 7);
        }
        m_50->Turn();
        return m_50->PerformAction(order, action, 0, false);
    case 0x35:
        if (m_148)
            Unk0046bcf0(1, 0);
        m_50->Turn();
    case 0x57:
    case 0x10e:
    case 0x112:
        return m_50->PerformAction(order, action, 0, false);
    case 0x36:
        if (m_260.count)
        {
            RHElementActorHuman *opponent = static_cast<RHElementActorHuman *>(m_260.head->next->data);
            m_50->SetHeading(opponent->FUN_004237d0().Unk005fc110(FUN_004237d0()).FUN_005fcc50(0.57357645f));
        }
        m_50->Turn();
        m_50->PerformAction(order, action, 0, false);
        if (!IsSoldierObservingSwordfight() && !FUN_0047d560())
            EvaluateSwordfight();
        return 2;
    case 0x12f:
    case 0x130:
    {
        RHSequenceElementMovement *movement = reinterpret_cast<RHSequenceElementMovement *>(m_130);
        if (!m_260.count && movement->m_5c && !(movement->m_88 & 0x200))
        {
            if (movement->m_5c >= 5)
                movement->FUN_00589c70(5);
            RHUnk00584d60 *element = new RHUnk00584d60(1, 0x33, this);
            static_cast<RHSequenceManager *>(m_5c)->Unk0058a940("", 0, element);
            if (m_kind5 == 0x14)
                static_cast<RHArtificialMalignity *>(static_cast<RHElementActorSoldier *>(this))->DispatchWorldEvent(0x18);
            return 4;
        }
        int animation = FUN_0047c130(order->m_14, action == 0x130);
        int method = action == 0x130 ? 3 : 1;
        movement = reinterpret_cast<RHSequenceElementMovement *>(m_130);
        if (movement->m_88 & 4)
            result = PerformSeek(order, movement->FollowingOrder(), animation, method);
        else
        {
            RHOrder *following = movement->FollowingOrder();
            result = m_50->PerformMotion(order, following, animation, method,
                reinterpret_cast<RHSequenceElementMovement *>(m_130)->FUN_005882e0(), 0, false);
        }
        FUN_0047cb00();
        if (result == 1)
        {
            Unk0046bcf0(1, action == 0x130 ? 9 : 8);
            m_288 = 0;
        }
        else if (result == 3)
            m_497 = m_130 && (reinterpret_cast<RHSequenceElementMovement *>(m_130)->m_88 & 0x100);
        else
            return result;

        if (m_260.count)
        {
            RHElementActorHuman *opponent = static_cast<RHElementActorHuman *>(m_260.head->next->data);
            if (opponent && opponent->m_260.count && opponent->m_260.head->next->data == this)
            {
                if (result == 1)
                {
                    opponent->m_288 = 1;
                    opponent->m_289 = 1;
                }
                else
                {
                    float distance = RHUnk00613e90(m_50->m_c, opponent->m_50->m_c).Norm();
                    if (m_25c->FUN_005c2130(distance, 2, 3) && opponent->m_25c->FUN_005c2130(distance, 2, 3))
                    {
                        RHUnk00584d60 *element = new RHUnk00584d60(1, 0x46, this);
                        static_cast<RHSequenceManager *>(m_5c)->Unk0058a940("", 0, element);
                    }
                }
            }
        }
        return result;
    }
    }
    return RHElementActor::Execute(order);
}

// FUNCTION: GAME 0x00464230
char RHElementActor::FUN_004b9f40()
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

    m_140 = Execute(m_134);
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

#include "SBListTraversal.h"

template<> void SBList<float>::GoTo(int wanted)
{
    GoToForTraversal(wanted);
}

// TEMPLATE: GAME 0x00424410 FOLDED
// ?FUN_00424410@RHHumanFloatList@@QAE?AURHHumanFloatIterator@@U2@ABM@Z
RHHumanFloatIterator RHHumanFloatList::FUN_00424410(RHHumanFloatIterator position, const float &value)
{
    Node *next = position.position._Mynode();
    Node *node = _Buynode(next, next->_Prev);
    next->_Prev = node;
    node->_Prev->_Next = node;
    new (&node->_Value) float(value);
    ++_Size;
    return RHHumanFloatIterator(iterator(node));
}

class RHNPCBaseCalls
{
public:
    bool FUN_004799e0(SBFile &file);
};

bool RHNPCBaseCalls::FUN_004799e0(SBFile &file)
{
    return ((RHElementActorHuman *)this)->Serialize(file);
}
