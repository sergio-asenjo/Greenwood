#include "SBNullstr.h"
#include "RHElementActorPC.h"
#include "RHElementActorPC_calls.h"
#include "RHCampaignCommandLine.h"
#include "RHCampaignValueCalls.h"
#include "RHCampaignPropertyCalls.h"
#include "RHCampaignCore.h"
#include "RHElementPurse.h"
#include "RHElementAle.h"
#include "RHElementActorCivilianCore.h"
#include "RHElementScrollCore.h"
#include "RHElementTarget.h"
#include "RHGate.h"
#include "RHJumpSector.h"
#include "RHSectorBuilding.h"
#include "RHUnk0042fde0.h"
#include "RHUnk005fc3b0.h"
#include "RHUnk00571160Position.h"
#include "RHProjectileVector.h"
#include "RHSequenceElementGeneric.h"
#include "RHSequenceConstructionCalls.h"
#include "RHSequenceInteractionAction.h"
#include "RHSequenceMovementConstruction.h"
#include "RHSequencePropertyScalarCalls.h"
#include "RHSpriteCore.h"
#include "RHActorOrderMotion.h"
#include "RHActorTranslation.h"
#include "RHActorPositionCalls.h"
#include "RHSequenceTimedCalls.h"
#include "RHOrderCore.h"
#include "RHMessenger.h"
#include "RHEngine.h"
#include "RHFastFindGridCore.h"
#include "RHSectorProductionPC.h"
#include "RHElementActorNPC.h"

// GLOBAL: GAME 0x006c0689
char g_unk0x6c0689;

static inline bool CharacterNameEquals(const std::string &name, const std::string &other)
{
    return ((RHCampaignCommandLine *)&name)->FUN_0045a010((const RHProfileText &)other) == 0;
}

void EmitRHElementActorPCStubCtor() {}

RHMessenger *RHUnk00546050();
void FUN_0048c5b0(void *element, int value);
extern RHEngine *g_pEngine;
extern RHTitbits *g_unk0x6c10e8;

static void FaceJumpLine(RHElementActorPC *actor)
{
    RHUnk00586f70 *properties = reinterpret_cast<RHUnk00586f70 *>(actor->m_130);
    RHUnk0051e1e0 *line = reinterpret_cast<RHUnk0051e1e0 *>(properties->FUN_00587340(0x17));
    const RHUnk0042fde0 &segment = reinterpret_cast<const RHUnk0042fde0 &>(line->Line());
    SBGeoVector2D direction = segment.FUN_0042fde0();
    actor->m_50->SetHeading(reinterpret_cast<const RHUnk005fc3b0 &>(direction).FUN_005fc8f0(true, 1.0f).FUN_005fcc50(1.0f));
}

static inline void AdvanceFlight(RHElementActorPC *actor)
{
    RHSprite *sprite = actor->m_50;
    sprite->m_c.x += sprite->m_60.x;
    sprite->m_c.y += sprite->m_60.y;
    sprite->m_c.z += sprite->m_60.z;
    sprite->SetValidity(1);
    actor->Position()->FUN_0055f290();
}

static inline void MatchPartnerAnimation(RHElementActor *partner, const RHSprite *source, int animation)
{
    RHSprite *sprite = partner->m_50;
    unsigned short heading = sprite->m_d4;
    sprite->FUN_005bd450();
    RHSpriteFrameTable *frames = static_cast<RHSpriteFrameTable *>(reinterpret_cast<RHUnk005b5e00 *>(sprite)->Unk());
    sprite->m_184 = frames->m_04[animation] + heading;
    sprite->m_1dc = animation;
    partner->m_50->m_186 = source->m_186;
    partner->m_50->m_188 = source->m_188;
}

static inline void SetReleasePoint(RHElementActor *released, RHFastFindGrid *grid, SBGeoBoundingBox2D &bounds,
                                   RHSprite *sprite, const SBGeoPoint2D &fallback)
{
    if (grid->FUN_004f5e50(bounds, sprite->m_20, sprite->Layer()))
        released->m_80 = bounds.FUN_00608f40();
    else
        released->m_80 = fallback;
    released->m_71 = 1;
}

static inline void ShowMoney(RHElement *element, unsigned short amount)
{
    g_unk0x6c10e8->AddTitbit(element->m_50->m_c, element->m_50->Layer(),
        static_cast<RHtitbitKind>(4), 0, amount, 0, false, -1);
}

static inline void AppendPCInteractionOrder(RHUnk00585ea0 *interaction, RHOrder *order, int code)
{
    order->m_2a = 0;
    order->m_24 = code;
    order->m_30 = static_cast<RHElement *>(interaction->m_64);
    interaction->FUN_00585970(order);
}

// STUB: GAME 0x00494920
void RHElementActorPC::Translate(RHSequenceElement *element, RHcommand command)
{
    RHActorTranslationSequenceCalls *sequence = reinterpret_cast<RHActorTranslationSequenceCalls *>(element);
    RHUnk00585ea0 *interaction = reinterpret_cast<RHUnk00585ea0 *>(element);
    RHSequenceElementGeneric *properties = static_cast<RHSequenceElementGeneric *>(element);
    RHOrder *order;
    bool explicitCommand;
    int selected;
    if (!command)
    {
        selected = element->m_10;
        explicitCommand = false;
    }
    else
    {
        selected = command;
        explicitCommand = true;
    }
    switch (selected)
    {
    case 0xa0:
        m_14c = element->Unk00587160(2);
    case 0xa1:
    case 0xa9:
        switch (element->m_3c)
        {
        case 14:
            AppendTranslatedOrder(sequence, new RHOrder, 0xb6);
            return;
        case 15:
            AppendTranslatedOrder(sequence, new RHOrder, 0xc7);
            return;
        case 16:
            AppendTranslatedOrder(sequence, new RHOrder, 0x82);
            return;
        case 11:
            AppendTranslatedOrder(sequence, new RHOrder, 0xba);
            return;
        case 20:
            AppendTranslatedOrder(sequence, new RHOrder, 0xf2);
            return;
        case 21:
            AppendTranslatedOrder(sequence, new RHOrder, 0x86);
            return;
        case 23:
            order = new RHOrder;
            switch (element->m_40)
            {
            case 4:
                order->m_24 = 0x114;
                order->m_2a = 0;
                break;
            case 5:
                order->m_24 = 0x117;
                order->m_2a = 0;
                break;
            default:
                order->m_24 = 0x146;
            }
            sequence->FUN_00585970(order);
            return;
        case 22:
            AppendTranslatedOrder(sequence, new RHOrder, 0x88);
            return;
        case 1:
            if (m_144 == 17)
            {
                m_14c = 25;
                AppendTranslatedOrder(sequence, new RHOrder, 0xfc);
                return;
            }
        }
        break;
    case 0x4d:
        AppendTranslatedOrder(sequence, new RHOrder, 0x0d);
        return;
    case 0x4e:
        AppendTranslatedOrder(sequence, new RHOrder, 0x12);
        return;
    case 0x53:
        TranslateJump(element);
        return;
    case 0x5d:
        AppendTranslatedOrder(sequence, new RHOrder, 0xb4);
        return;
    case 0x5e:
        if ((explicitCommand ? element->m_3c : m_50->m_88) == 15)
        {
            if (m_5cc)
            {
                AppendTranslatedOrder(sequence, new RHOrder, 0xc8);
                AppendTranslatedOrder(sequence, new RHOrder, 0xb5);
            }
            else
                AppendTranslatedOrder(sequence, new RHOrder, 0xf9);
        }
        else
            AppendTranslatedOrder(sequence, new RHOrder, 0xb5);
        return;
    case 0x5f:
    {
        RHElementActorPC *partner = static_cast<RHElementActorPC *>(interaction->m_64);
        if (!partner->FUN_0049ff70())
        {
            static_cast<RHSequenceManager *>(m_5c)->Unk0058a940("", 0, new RHUnk00584d60(1, 0x5e, partner));
            sequence->SetState(5, true);
        }
        else
        {
            order = new RHOrder;
            order->m_2a = 0;
            order->m_24 = 0x80;
            order->m_30 = partner;
            sequence->FUN_00585970(order);
        }
        return;
    }
    case 0x60:
        AppendTranslatedOrder(sequence, new RHOrder, 0x81);
        return;
    case 0x65:
        AppendPCInteractionOrder(interaction, new RHOrder, 0xb9);
        return;
    case 0x66:
        AppendTranslatedOrder(sequence, new RHOrder, 0xbc);
        return;
    case 0x61:
        FUN_0046bcb0(8);
        AppendTranslatedOrder(sequence, new RHOrder, 0xf6);
        return;
    case 0x62:
        AppendTranslatedOrder(sequence, new RHOrder, 0xf7);
        return;
    case 0x63:
        m_14c = 25;
        AppendTranslatedOrder(sequence, new RHOrder, 0xfb);
        AppendTranslatedOrder(sequence, new RHOrder, 0xfc);
        AppendTranslatedOrder(sequence, new RHOrder, 0xfd);
        return;
    case 0x64:
        AppendTranslatedOrder(sequence, new RHOrder, 0xfd);
        return;
    case 0x2d:
        if (m_50->m_88 == 16)
        {
            order = new RHOrder;
            order->m_24 = 0x12d;
            order->m_2a = 0;
            order->m_08 = static_cast<RHElementActorHuman *>(m_254)->m_50->m_c;
            m_254 = 0;
        }
        else
        {
            order = new RHOrder;
            order->m_2a = 0;
            order->m_24 = 0x2c;
            m_5cc = 0;
        }
        sequence->FUN_00585970(order);
        return;
    case 0x54:
    {
        RHElementObject *object = static_cast<RHElementObject *>(interaction->m_64);
        if (!object)
        {
            order = new RHOrder;
            order->m_2a = 0;
            order->m_24 = element->m_3c == 10 ? 0xf8 : 0x7e;
        }
        else if (object->m_b0 == 9)
        {
            order = new RHOrder;
            order->m_2a = 0;
            order->m_24 = 0xa9;
            order->m_30 = object;
        }
        else
        {
            order = new RHOrder;
            order->m_2a = 0;
            order->m_24 = element->m_3c == 10 ? 0xf8 : 0x7e;
            order->m_30 = object;
        }
        sequence->FUN_00585970(order);
        return;
    }
    case 0x67:
    {
        SBGeoPoint2D point;
        RHaction action = static_cast<RHaction>(element->Unk00587160(0x0b));
        element->Unk00587160(0x19);
        if (GetAmmoAmount(action) != 0xffff && FUN_0049eab0(point) == true)
        {
            order = new RHOrder;
            order->m_24 = element->m_3c == 10 ? 0x142 : 0x141;
            sequence->FUN_00585970(order);
        }
        else
            sequence->SetState(0, true);
        return;
    }
    case 0x68:
        order = new RHOrder;
        order->m_24 = element->m_3c == 10 ? 0x143 : 0xf1;
        sequence->FUN_00585970(order);
        return;
    case 0x69:
        if (GetAmmoAmount(static_cast<RHaction>(13)) > 0)
            AppendTranslatedOrder(sequence, new RHOrder, 0xee);
        else
            sequence->SetState(0, true);
        return;
    case 0x75:
        m_14c = 25;
        AppendTranslatedOrder(sequence, new RHOrder, 0xfe);
        return;
    case 0x57:
        AppendPCInteractionOrder(interaction, new RHOrder, 0xd9);
        return;
    case 0x6a:
    {
        unsigned short layer = element->Unk00587160(0x1b);
        const RHUnk00613e90 &property = properties->FUN_00587290(0x1a);
        RHUnk00613e90 position(property);
        RHUnk00613e90 &destination = RHActorPCField<RHUnk00613e90>(this, 0x5d4);
        if (position.x != 0.0f || position.y != 0.0f || position.z != 0.0f)
        {
            destination = position;
            g_unk0x6c10e8->FUN_005c8120(10, this);
            g_unk0x6c10e8->AddTitbit(destination, layer, static_cast<RHtitbitKind>(10), this, 0, this, false, -1);
        }
        RHElementActorPC *partner = reinterpret_cast<RHElementActorPC *>(element->Unk00587160(0x1c));
        if (partner)
            FUN_004a0cc0(partner);
        if (m_144 == 12 || m_144 == 14)
        {
            sequence->SetState(0, true);
            if (m_5e0)
            {
                RHSequenceElementMovement *movement;
                if (destination.x == 0.0f && destination.y == 0.0f && destination.z == 0.0f)
                    movement = new RHSequenceElementMovement(1, 0x15, this, 6, m_5e0, 50.0f, 0UL);
                else
                    movement = new RHSequenceElementMovement(1, 0x15, this, 6, m_5e0, 0.0f, 0x20000UL);
                static_cast<RHSequenceManager *>(m_5c)->Unk0058a940("", 0, movement);
            }
        }
        else
            AppendTranslatedOrder(sequence, new RHOrder, 0xaa);
        return;
    }
    case 0x6b:
        AppendTranslatedOrder(sequence, new RHOrder, 0xad);
        return;
    case 0x58:
        AppendPCInteractionOrder(interaction, new RHOrder, 0xda);
        return;
    case 0x59:
        AppendPCInteractionOrder(interaction, new RHOrder, 0xdc);
        return;
    case 0x5a:
        AppendTranslatedOrder(sequence, new RHOrder, 0x7c);
        return;
    case 0x5b:
        order = new RHOrder;
        order->m_2a = 0;
        order->m_08 = properties->FUN_00587290(0x20);
        order->m_24 = 0xf3;
        sequence->FUN_00585970(order);
        return;
    case 0x5c:
        order = new RHOrder;
        order->m_2a = 0;
        order->m_08 = properties->FUN_00587290(0x1f);
        order->m_24 = 0xa8;
        sequence->FUN_00585970(order);
        return;
    case 0x6d:
    {
        RHElementActorPC *partner = static_cast<RHElementActorPC *>(interaction->m_64);
        if ((partner->m_144 == 12 || partner->m_144 == 14 || partner->m_144 == 13) && !partner->m_5e0)
        {
            if (element->m_3c != 10)
                AppendTranslatedOrder(sequence, new RHOrder, 0x0d);
            order = new RHOrder;
            order->m_2a = 0;
            order->m_30 = partner;
            order->m_24 = 0x13f;
            sequence->FUN_00585970(order);
        }
        else
            sequence->SetState(6, true);
        return;
    }
    case 0x6e:
        AppendTranslatedOrder(sequence, new RHOrder, 0xb8);
        return;
    case 0x0a:
    {
        RHUnk0051aa00 *gate = reinterpret_cast<RHUnk0051aa00 *>(
            reinterpret_cast<RHUnk00586f70 *>(element)->FUN_00587340(0x24));
        order = new RHOrder;
        order->m_2a = 0;
        order->m_24 = gate->m_88 == 2 ? 0x10f : 0xef;
        sequence->FUN_00585970(order);
        return;
    }
    case 0x70:
        AppendTranslatedOrder(sequence, new RHOrder, 0x34);
        AppendPCInteractionOrder(interaction, new RHOrder, 0x8b);
        AppendTranslatedOrder(sequence, new RHOrder, 0x35);
        return;
    case 0x6f:
        AppendPCInteractionOrder(interaction, new RHOrder, 0x8a);
        return;
    case 0x74:
        AppendPCInteractionOrder(interaction, new RHOrder, 0x147);
        return;
    case 0x71:
        AppendPCInteractionOrder(interaction, new RHOrder, 0x7d);
        return;
    case 0x72:
        AppendPCInteractionOrder(interaction, new RHOrder, 0xf0);
        return;
    case 0x73:
    {
        order = new RHOrder;
        AppendPCInteractionOrder(interaction, order, 0xf4);
        if (order->m_30 && order->m_30->m_elementType == 4)
        {
            RHElementActorNPC *npc = static_cast<RHElementActorNPC *>(order->m_30);
            if (npc->m_144 >= 2 && npc->m_144 <= 3)
            {
                RHMalignityStimulus stimulus;
                stimulus.m_20 = 0x46;
                *reinterpret_cast<unsigned short *>(stimulus.m_00) = 0;
                static_cast<RHArtificialIntelligence *>(npc)->V24(&stimulus);
            }
        }
        return;
    }
    }
    RHElementActorHuman::Translate(element, command);
}

// STUB: GAME 0x00496510
int RHElementActorPC::Execute(RHOrder *order)
{
    if (m_149)
        return 2;
    if (!order)
        return 3;

    int command = order->m_24;
    int result;
    switch (command)
    {
    case 0xe:
        if (m_50->PerformAction(order, command, 0, false) == 1)
            Unk0046bcf0(10, 0);
        return 2;
    case 0x10:
        result = RHActorOrderMotion(this, order, command, 1);
        if (result == 1)
            Unk0046bcf0(10, 2);
        return result;
    case 0x19: case 0x1c: case 0x1f: case 0x61:
        if (m_148)
        {
            if (!CheckSequenceElementValidity(m_130, true))
                return 4;
            FaceJumpLine(this);
            RHUnk00546050()->RHUnk005460c0(RHUnk00549250(0x20, this));
            m_50->m_fd = 0;
            m_50->m_fe = 0;
            m_50->m_fc = 0;
        }
        m_50->Turn();
        if (command == 0x1f || command == 0x61)
            result = m_50->PerformMotion(order, RHActorMovement(this)->FollowingOrder(), command, 5, 1.0f, 0, false);
        else
            result = m_50->PerformAction(order, command, 0, false);
        if (result == 3)
            Unk0046bcf0(9, command == 0x61 ? 8 : 2);
        else if (result == 0 && command == 0x1c)
        {
            m_50->SetValidity(1);
            m_50->m_c.z -= 50.0f;
            Position()->FUN_0055f290();
        }
        return result;
    case 0x1a: case 0x1d: case 0x20: case 0x63:
    {
        if (m_148)
        {
            RHUnk00613e90 displacement = order->m_08.FUN_005df550(m_50->m_c);
            float distance = displacement.Norm();
            float speed = command == 0x1a ? 15.0f : command == 0x1d ? 20.0f : 8.0f;
            m_14c = static_cast<int>(distance * (1.0f / speed) - 1.0f);
            if (!m_14c)
                m_14c = 1;
            m_50->m_8 = 2;
            m_50->m_60 = displacement.Scaled(speed / distance);
        }
        m_50->Turn();
        m_50->PerformAction(order, command, 8, false);
        AdvanceFlight(this);
        if (--m_14c)
            return 2;
        if (RHActorMovement(this)->FollowingOrder() && RHActorMovement(this)->FollowingOrder()->m_24 != command)
        {
            RHUnk00586f70 *properties = reinterpret_cast<RHUnk00586f70 *>(m_130);
            RHUnk0051e1e0 *line = reinterpret_cast<RHUnk0051e1e0 *>(properties->FUN_00587340(0x18));
            ChangeLayerAndSector(line->GetLayer(), line->Owner());
            m_50->m_c = order->m_08;
            m_50->SetValidity(1);
            m_50->ComputePositionMap();
            SBGeoPoint2D midpoint;
            line->Center(midpoint);
            m_50->SetObstacleAndMaterial(static_cast<RHUnk0057d490 *>(m_50->m_dc)->FUN_0057d800(midpoint));
            m_50->m_3c = m_50->m_20;
            Position()->FUN_0055f290();
            Info()->FUN_005bd560(0, true);
        }
        return 3;
    }
    case 0x1b: case 0x1e: case 0x21: case 0x62:
        m_50->Turn();
        if (command == 0x1b)
            result = m_50->PerformMotion(order, RHActorMovement(this)->FollowingOrder(), command, 5, 1.0f, 0, false);
        else
            result = m_50->PerformAction(order, command, 0, false);
        if (result == 0 && command == 0x1b)
        {
            m_50->SetValidity(1);
            m_50->m_c.z += 60.0f;
            Position()->FUN_0055f290();
            Info()->FUN_005bd560(0, true);
        }
        else if (result == 1)
            Unk0046bcf0(command == 0x1b || command == 0x1e ? 10 : 1, command == 0x62 ? 7 : 0);
        else if (result == 3)
        {
            int message = RHActorPCField<char>(m_50->m_dc, 0xec) ? 0x20 : 0x21;
            RHUnk00546050()->RHUnk005460c0(RHUnk00549250(message, this));
            RHUnk00546050()->RHUnk005460c0(RHUnk5490f0(0x21));
            if (command == 0x62 && m_260.count &&
                m_50->m_dc != static_cast<RHElementActorHuman *>(m_260.head->next->data)->m_50->m_dc)
                UpdateSwordfightDistance();
            if (command != 0x1e)
                m_50->m_fd = 1;
        }
        return result;
    case 0x28: case 0x68: case 0x6f: case 0x60:
        result = RHElementActorHuman::Execute(order);
        if (result == (command == 0x60 ? 1 : 0))
            HeroSpeaking(1, 0, 0xff);
        return result;
    case 0x34:
        if (m_130->m_10 == 0x70)
            return RHElementActorHuman::Execute(order);
        result = RHElementActorHuman::Execute(order);
        if (result == 1)
            HeroSpeaking(0, 0, 0xff);
        return result;
    case 0x3b: case 0x3c: case 0x3f: case 0x40:
    case 0x47: case 0x48: case 0x4b:
        result = RHElementActorHuman::Execute(order);
        if (result == 1 && rand() > 0x3fff)
            HeroSpeaking(command < 0x47 ? 3 : 4, 0, 0xff);
        return result;
    case 0x5d: case 0x5e:
        result = RHElementActorHuman::Execute(order);
        if (result == 0 && GetAmmoAmount(static_cast<RHaction>(1)) == 0)
            FUN_0049d890(FUN_0049d590(1));
        return result;
    case 0x7a: case 0x11a:
        if (m_148 && !CheckSequenceElementValidity(m_130, true))
            return 3;
        m_50->Turn();
        result = m_50->PerformAction(order, command, 0, false);
        if (result == 0)
        {
            Unk0046bcf0(command == 0x7a ? 1 : 10, 0);
            if (CheckSequenceElementValidity(m_130, true))
            {
                RHElement *target = order->m_30;
                if (target->m_elementType == 4)
                {
                    int money = RHActorPCField<int>(target, 0x4f0);
                    if (money)
                    {
                        reinterpret_cast<RHUnk00450b60 *>(g_unk0x6c07fc)->Unk(1, money);
                        ShowMoney(target, money);
                        RHActorPCField<int>(target, 0x4f0) = 0;
                        HeroSpeaking(0x15, 0, 0xff);
                    }
                }
                else if (target->m_elementType == 9)
                    RHSequenceManager::Instance()->Unk0058a940("", 0, new RHUnk00585ea0(1, 0x97, target, this));
            }
        }
        return result;
    case 0x7c: case 0xa8:
    {
        RHSequenceElementGeneric *element = static_cast<RHSequenceElementGeneric *>(command == 0x7c ? m_130 : order->m_38);
        int property = command == 0x7c ? 0x1e : 0x1f;
        if (m_148)
        {
            if (!CheckSequenceElementValidity(element, false))
                return 3;
            RHUnk00613e90 point = element->FUN_00587290(property);
            m_50->SetHeading(SBGeoPoint2D(point.x, point.y).Unk005fc110(FUN_004237d0()).FUN_005fcc50(0.57357645f));
        }
        result = m_50->PerformAction(order, command, FUN_00467210() ? 11 : 0, false);
        if (result == 0)
        {
            if (command == 0x7c)
                FUN_0049f080(element->FUN_00587290(property));
            else
                FUN_0049f380(element->FUN_00587290(property));
        }
        return result;
    }
    case 0x7d:
    {
        if (m_148)
        {
            if (!CheckSequenceElementValidity(m_130, true))
                return 4;
            m_50->SetHeading((order->m_30->m_50->m_d4 + 8) % 16);
                    HeroSpeaking(0x10, 0, 0xff);
        }
        result = m_50->PerformAction(order, command, FUN_00467210() ? 11 : 0, false);
        if (result == 0)
        {
            if (!CheckSequenceElementValidity(m_130, true))
                return 4;
            RHElement *target = order->m_30;
            int price = command;
            if (target->m_elementType == 9)
            {
                RHSequenceManager::Instance()->Unk0058a940("", 0, new RHUnk00585ea0(1, 0x9b, target, this));
                price = 50;
            }
            else if (target->m_kind5 == 4 && static_cast<RHElementActorCivilian *>(target)->FUN_00470ca0())
            {
                RHSequenceManager::Instance()->Unk0058a940("", 0, new RHUnk00584d60(1, 0x76, target));
                price = 50;
            }
            reinterpret_cast<RHUnk00450b60 *>(g_unk0x6c07fc)->Unk(1, -price);
        }
        return result;
    }
    case 0x7e: case 0xf8:
    {
        if (m_148)
        {
            if (!CheckSequenceElementValidity(m_130, true))
                return 4;
            m_50->SetHeading(SBGeoVector2D(m_50->m_20, order->m_30->m_50->m_20).FUN_005fcc50(1.0f));
        }
        result = m_50->PerformAction(order, command, m_50->Turn() ? 11 : 0, false);
        if (result == 3)
            Unk0046bcf0(command == 0x7e ? 1 : 10, 0);
        if (result != 0)
            return result;
        if (!CheckSequenceElementValidity(m_130, true))
            return 4;
        RHElementObject *object = static_cast<RHElementObject *>(order->m_30);
        GetAmmoAmount(static_cast<RHaction>(4));
        object->m_fd = 1;
        RHUnk00450b60 *campaign = reinterpret_cast<RHUnk00450b60 *>(g_unk0x6c07fc);
        switch (object->m_b0)
        {
        case 7:
        {
            unsigned short count = RHActorPCField<unsigned short>(object, 0x168);
            unsigned short amount = static_cast<RHElementPurse *>(object)->FUN_004b98a0() + count * 10;
            campaign->Unk(1, amount);
            ShowMoney(object, amount);
            FUN_0049fbf0(object, false);
            break;
        }
        case 8:
            campaign->Unk(1, 10);
            ShowMoney(object, 10);
            g_pEngine->RemoveElement(object, true, true);
            break;
        case 0xc:
            static_cast<RHElementScroll *>(object)->FUN_004ba4e0(reinterpret_cast<unsigned long>(this));
            break;
        case 0xe:
            campaign->Unk(0, static_cast<unsigned short>(object->m_ae));
            g_pEngine->RemoveElement(object, true, true);
            break;
        case 0x17:
            campaign->Unk(1, static_cast<unsigned short>(object->m_ae));
            campaign->Unk(2, static_cast<unsigned short>(object->m_ae) * 10 / 100);
            ShowMoney(object, object->m_ae);
            g_pEngine->RemoveElement(object, true, true);
            HeroSpeaking(0x14, 0, 0xff);
            break;
        case 0x1a: case 0x1b: case 0x1c: case 0x1d: case 0x1e: case 0x1f: case 0x20:
            reinterpret_cast<RHCampaign *>(g_unk0x6c07fc)->AddRelicToCollection(static_cast<RHElementBonus *>(object));
            campaign->Unk(2, 1000);
            g_pEngine->RemoveElement(object, true, true);
            break;
        default:
            FUN_0049fbf0(object, true);
        }
        return result;
    }
    case 0x80:
    {
        if (m_148)
        {
            if (!CheckSequenceElementValidity(m_130, true))
                return 3;
            RHElementActorPC *partner = static_cast<RHElementActorPC *>(order->m_30);
            partner->m_5cc = this;
            FUN_00479920(partner);
            partner->m_50->SetHeading(m_50->m_20.Unk005fc110(partner->m_50->m_20).FUN_005fcc50(0.57357645f));
            Unk0046bcf0(16, 0);
            static_cast<RHElementActorPC *>(m_254)->Unk0046bcf0(15, 0);
            m_50->SetPoint(static_cast<RHElementActorPC *>(m_254)->m_50->m_20);
            Position()->FUN_0055f290();
            static_cast<RHElementActorPC *>(m_254)->FreezeExecution();
        }
        m_50->SetHeading((static_cast<RHElementActorPC *>(m_254)->m_50->m_d4 - 8) & 15);
        m_50->Turn();
        result = m_50->PerformAction(order, command, 0, false);
        MatchPartnerAnimation(static_cast<RHElementActorPC *>(m_254), m_50, 0xb7);
        Info()->FUN_005bd560(m_254, false);
        if (result == 3)
            static_cast<RHScriptBatchCalls *>(m_254)->Unk00464630();
        return result;
    }
    case 0x81:
    {
        if (m_148)
            static_cast<RHElementActorPC *>(m_254)->FreezeExecution();
        result = m_50->PerformAction(order, command, 0, false);
        MatchPartnerAnimation(static_cast<RHElementActorPC *>(m_254), m_50, 0xc8);
        Info()->FUN_005bd560(m_254, false);
        if (result == 3)
        {
            Unk0046bcf0(1, 0);
            RHElementActorPC *partner = static_cast<RHElementActorPC *>(m_254);
            partner->Unk0046bcf0(14, 0);
            SBGeoBoundingBox2D bounds(*m_50->Unk0055fa10(1));
            bounds.Translate(SBGeoVector2D(partner->FUN_00462920()));
            SBGeoPoint2D point = m_50->m_20;
            unsigned short heading = m_50->m_d4;
            CopyPositionMapEtc(partner, true);
            m_50->SetHeadingInstantly(heading & 15);
            m_50->SetPoint(point);
            Position()->FUN_0055f290();
            SetReleasePoint(this, m_64, bounds, m_50, partner->m_50->m_20);
            reinterpret_cast<RHScriptBatchCalls *>(partner)->Unk00464630();
            partner->m_5cc = 0;
            m_254 = 0;
        }
        return result;
    }
    case 0x82:
        if (!m_254)
            return 3;
        m_50->SetHeadingInstantly((static_cast<RHElement *>(m_254)->m_50->m_d4 - 8) & 15);
        result = m_50->PerformAction(order, command, 0, false);
        Info()->FUN_005bd560(m_254, false);
        if (result == 1)
            Unk0046bcf0(16, 0);
        return 2;
    case 0x83: case 0x84:
        if (m_148)
        {
            if (!CheckSequenceElementValidity(m_130, true))
                return 4;
            static_cast<RHScriptBatchCalls *>(m_254)->Unk00464630();
            static_cast<RHElementActorPC *>(m_254)->m_5cc = 0;
            static_cast<RHSequenceManager *>(m_5c)->Unk0058a940("", 0, new RHUnk00584d60(1, 0x5e, m_254));
            m_254 = 0;
            m_50->m_fd = 0;
            m_50->m_fe = 0;
            m_50->m_fc = 0;
            FaceJumpLine(this);
        }
        m_50->Turn();
        result = m_50->PerformAction(order, command, 0, false);
        if (result == 1)
            Unk0046bcf0(9, 2);
        else if (result == 3)
        {
            m_70 = 1;
            m_74 = m_50->m_c;
            m_74.z += 40.0f;
        }
        return result;
    case 0x86: case 0x88: case 0x146:
        return m_50->PerformAction(order, command == 0x146 ? 0x86 : command, 1, false);
    case 0x87: case 0x89:
        result = m_50->PerformAction(order, command, 0, false);
        if (result == 0)
        {
            Unk0046bcf0(1, 0);
            g_unk0x6c10e8->FUN_005c8120(15, this);
        }
        return result;
    case 0x8a: case 0x8b: case 0x147:
        if (m_148)
            m_50->SetHeading(SBGeoVector2D(FUN_004679b0(), order->m_30->FUN_00462920()).FUN_005fcc50(1.0f));
        result = m_50->PerformAction(order, command == 0x147 ? 0x7e : command, FUN_00467210() ? 11 : 0, false);
        if (result == 0)
            RHSequenceManager::Instance()->Unk0058a940("", 0,
                new RHUnk00585ea0(1, command == 0x8b ? 0x94 : 0x95, order->m_30, this));
        return result;
    case 0xaa: case 0xab:
    {
        RHUnk00613e90 &point = RHActorPCField<RHUnk00613e90>(this, 0x5d4);
        if (point.x || point.y || point.z)
        {
            if (command == 0xab || (m_148 && !m_5e0))
            {
                SBGeoPoint2D projected(point.x, command == 0xab ? point.y - point.z : point.y);
                m_50->SetHeading(projected.Unk005fc110(FUN_004237d0()).FUN_005fcc50(0.57357645f));
            }
        }
        bool turning = FUN_00467210();
        if (command == 0xab)
        {
            if (turning)
                UpdateShield();
            if (m_50->PerformAction(order, command, 0, false) == 1)
                Unk0046bcf0(1, 12);
            return 2;
        }
        result = RHElementActorHuman::Execute(order);
        if (result == 0)
            m_130->Unk00587160(0x1b);
        else if (result == 3 && m_5e0)
        {
            bool stationary = !point.x && !point.y && !point.z;
            RHSequenceElementMovement *movement = new RHSequenceElementMovement(1, 0x15, this,
                stationary ? 10 : 6, m_5e0, stationary ? 50.0f : 0.0f, stationary ? 0 : 0x20000UL);
            static_cast<RHSequenceManager *>(m_5c)->Unk0058a940("", 0, movement);
        }
        return result;
    }
    case 0xad:
        result = RHElementActorHuman::Execute(order);
        if (result == 0)
        {
            FUN_004a0cc0(0);
            g_unk0x6c10e8->FUN_005c8120(10, this);
            Unk0046bcf0(1, 0);
        }
        return result;
    case 0xb4: case 0xb5:
        if (m_148 && !CheckSequenceElementValidity(m_130, true))
            return 3;
        result = m_50->PerformAction(order, command, 0, false);
        if (result == 0)
        {
            Unk0046bcf0(command == 0xb4 ? 14 : 1, 0);
            RHUnk00546050()->RHUnk005460c0(RHUnk00549250(command == 0xb4 ? 0x16 : 0x17, this, 10));
        }
        return result;
    case 0xb6:
        m_50->Turn();
        if (m_50->PerformAction(order, command, 0, false) == 1)
            Unk0046bcf0(14, 0);
        return 2;
    case 0xb8:
        if (m_148 && !CheckSequenceElementValidity(m_130, true))
            return 3;
        FUN_00467210();
        result = m_50->PerformAction(order, command, 0, false);
        if (result == 0)
        {
            RHElement *target = static_cast<RHElement *>(reinterpret_cast<RHUnk00585ea0 *>(m_130)->m_64);
            if ((target->m_04 & 3) == 2)
                RHActorPCField<char>(target, 0xa8) = 0;
            else if (target->m_elementType == 9)
                RHSequenceManager::Instance()->Unk0058a940("", 0, new RHUnk00585ea0(1, 0x96, target, this));
        }
        else if (result == 1)
            Unk0046bcf0(1, 0);
        return result;
    case 0xb9: case 0xba: case 0xbc:
    {
        if (m_148)
        {
            if (command == 0xb9)
            {
                if (!CheckSequenceElementValidity(m_130, true))
                    return 4;
                m_5cc = static_cast<RHElementActor *>(order->m_30);
                int posture = m_5cc->m_50->m_88;
                RHActorPCField<int>(this, 0x5d0) = posture == 12 ? 13 : posture;
                static_cast<RHElementActorHuman *>(m_5cc)->FUN_00479920(this);
            }
            else if (command == 0xbc && (m_130->m_10 == 0x32 || !CheckSequenceElementValidity(m_130, true)))
            {
                if (m_130->m_10 != 0x66)
                    DropCorpse(12, true);
                return 3;
            }
            m_5cc->FreezeExecution();
            if (command != 0xba)
            {
                m_5cc->m_50->SetHeadingInstantly((m_50->m_d4 - 4) & 15);
                if (command == 0xb9)
                {
                    m_5cc->m_50->SetPoint(m_50->m_20);
                    m_5cc->Position()->FUN_0055f290();
                }
                if (RHActorPCField<unsigned>(m_50->m_dc, 0x30) & 0x2000)
                {
                    m_604[0] = 0;
                    m_48a = 1;
                    static_cast<RHElementActorHuman *>(m_5cc)->FUN_00485940(0, 2, true, 1.0f);
                }
            }
        }
        if (command == 0xb9 && !order->m_2e && !CheckSequenceElementValidity(m_130, true))
            return 4;
        result = m_50->PerformAction(order, command, 0, false);
        bool alternate = HasContextualAction(0x19);
        int animation = command == 0xb9 ? (alternate ? 0x76 : 0x78) :
            command == 0xba ? (alternate ? 0x77 : 0x79) : (alternate ? 0xb2 : 0xb3);
        MatchPartnerAnimation(m_5cc, m_50, animation);
        m_5cc->Info()->FUN_005bd560(this, false);
        if ((command == 0xb9 && result == 0) || (command == 0xba && result == 1))
        {
            Unk0046bcf0(11, 0);
            m_5cc->Unk0046bcf0(7, 0);
        }
        else if (command == 0xbc && result == 3)
            DropCorpse(12, (RHActorPCField<unsigned>(m_50->m_dc, 0x30) & 0x2000) != 0);
        return command == 0xba ? 2 : result;
    }
    case 0xbb: case 0xc9:
    {
        if (m_148)
        {
            m_5cc->FreezeExecution();
            if (command == 0xc9)
            {
                m_5cc->m_50->FUN_005b76e0(0x82, 0);
                reinterpret_cast<RHUnk005bd5b0 *>(m_5cc->m_50)->Unk(false);
            }
        }
        if (command == 0xc9)
            result = RHActorOrderMotion(this, order, command, 1);
        else if (RHActorMovement(this)->m_88 & 4)
            result = PerformSeek(order, RHActorMovement(this)->FollowingOrder(), command, 1);
        else
        {
            FUN_00467210();
            float speed = RHActorMovement(this)->GetSpeedFactor();
            result = m_50->PerformMotion(order, RHActorMovement(this)->FollowingOrder(), command, 1, speed, 0, false);
        }
        unsigned short heading = (m_50->m_d4 - (command == 0xc9 ? 8 : 4)) & 15;
        reinterpret_cast<RHActorPositionCalls *>(m_5cc->Position())->FUN_00464530(m_50->m_20);
        m_5cc->m_50->SetHeadingInstantly(heading);
        if (command == 0xc9)
            m_5cc->m_50->PerformAction(0, 0x82, 0, false);
        else
            m_5cc->m_50->FUN_005b76e0(HasContextualAction(0x19) ? 0x77 : 0x79, heading);
        m_5cc->Position()->FUN_0055f290();
        m_5cc->Info()->FUN_005bd560(this, false);
        if (command == 0xc9 && !FUN_0049ff70())
        {
            static_cast<RHSequenceManager *>(m_5c)->Unk0058a940("", 0, new RHUnk005861c0(1, 0x26, m_5cc, 0, 0));
            return 4;
        }
        if (result == 1)
        {
            Unk0046bcf0(command == 0xc9 ? 15 : 11, 2);
            if (command == 0xbb)
                m_5cc->Unk0046bcf0(7, 0);
        }
        else if (result == 3)
            Unk0046bcf0(command == 0xc9 ? 15 : 11, 0);
        return result;
    }
    case 0xc7:
        if (m_5cc)
        {
            if (m_148)
                reinterpret_cast<RHScriptBatchCalls *>(m_5cc)->Unk00464630();
            m_5cc->m_50->SetHeadingInstantly((m_50->m_d4 - 8) & 15);
        }
        m_50->Turn();
        if (m_50->PerformAction(order, command, 0, false) == 1)
            Unk0046bcf0(15, 0);
        return 2;
    case 0xc8:
        if (m_5cc)
        {
            if (m_148)
                m_5cc->FreezeExecution();
            m_5cc->m_50->SetHeading((m_50->m_d4 - 8) & 15);
            Unk0046bcf0(14, 0);
        }
        m_50->Turn();
        result = m_50->PerformAction(order, command, 0, false);
        if (m_5cc)
        {
            MatchPartnerAnimation(m_5cc, m_50, 0x81);
            m_5cc->Info()->FUN_005bd560(this, false);
        }
        if (m_5cc && result == 0)
            m_5cc->Unk0046bcf0(1, 0);
        else if (m_5cc && result == 3)
        {
            SBGeoBoundingBox2D bounds(*m_5cc->m_50->Unk0055fa10(1));
            bounds.Translate(SBGeoVector2D(FUN_00462920()));
            SetReleasePoint(m_5cc, m_64, bounds, m_50, m_50->m_20);
            m_5cc->Unk0046bcf0(1, 0);
            reinterpret_cast<RHScriptBatchCalls *>(m_5cc)->Unk00464630();
            static_cast<RHElementActorHuman *>(m_5cc)->FUN_00479920(0);
            m_5cc = 0;
        }
        return result;
    case 0xd9:
    {
        RHElement *target = static_cast<RHElement *>(reinterpret_cast<RHUnk00585ea0 *>(m_130)->m_64);
        if (m_148)
        {
            if (!CheckSequenceElementValidity(m_130, true))
                return 3;
            if (target != this)
                m_50->SetHeading(target->m_50->m_20.Unk005fc110(m_50->m_20).FUN_005fcc50(0.57357645f));
        }
        m_50->Turn();
        result = m_50->PerformAction(order, target == this ? 0xee : command, 0, false);
        if (result == 0)
        {
            if (!CheckSequenceElementValidity(m_130, true))
                return 3;
            Unk0046bcf0(1, 0);
            if (target->m_elementType == 12)
            {
                RHElementActorPC *pc = static_cast<RHElementActorPC *>(target);
                reinterpret_cast<RHSectorProductionPC *>(pc)->FUN_00484360(75);
                pc->SetConcussionOfTheBrain(0, 0, false);
                pc->HeroSpeaking(0x16, 0, 0xff);
            }
            else if (target->m_elementType == 9)
                RHSequenceManager::Instance()->Unk0058a940("", 0, new RHUnk00585ea0(1, 0x9a, target, this));
            DecreaseAmmoAmount(static_cast<RHaction>(0x10), 1, true);
        }
        return result;
    }
    case 0xda: case 0xdc:
    {
        RHUnk00585ea0 *element = reinterpret_cast<RHUnk00585ea0 *>(m_130);
        if (m_148)
        {
            if (!CheckSequenceElementValidity(m_130, false))
                return 3;
            m_50->SetHeading(static_cast<RHElement *>(element->m_64)->FUN_004237d0()
                .Unk005fc110(FUN_004237d0()).FUN_005fcc50(0.57357645f));
        }
        result = m_50->PerformAction(order, command, FUN_00467210() ? 11 : 0, false);
        if (result == 0)
        {
            if (command == 0xda)
                FUN_0049ece0(element->m_64);
            else
                FUN_0049eeb0(element->m_64);
        }
        return result;
    }
    case 0xee:
        if (m_148 && !CheckSequenceElementValidity(m_130, false))
            return 3;
        m_50->Turn();
        result = m_50->PerformAction(order, command, 0, false);
        if (result == 0 && CheckSequenceElementValidity(m_130, false))
        {
            unsigned short remaining = GetAmmoAmount(static_cast<RHaction>(0xd)) - 1;
            bool doubleStrength = FUN_0049d4f0(0xe);
            SetAmmoAmount(static_cast<RHaction>(doubleStrength ? 0xe : 0xd), remaining);
            unsigned short life = GetLifePoints() + (doubleStrength ? 80 : 40);
            SetLifePoints(life > 100 ? 100 : life, 0, true);
        }
        else if (result == 3)
            Unk0046bcf0(1, 0);
        return result;
    case 0xef: case 0x10f:
        if (m_148 && !CheckSequenceElementValidity(m_130, true))
            return 3;
        FUN_00467210();
        result = m_50->PerformAction(order, command, 0, false);
        if (result == 0)
        {
            RHUnk0051aa00 *gate = reinterpret_cast<RHUnk0051aa00 *>(
                reinterpret_cast<RHUnk00586f70 *>(m_130)->FUN_00587340(0x24));
            gate->m_8c[0] = gate->m_8c[2] = gate->m_8c[1] = gate->m_8c[3] = 0;
        }
        return result;
    case 0xf0:
        if (!CheckSequenceElementValidity(order->m_38, m_148 != 0))
            return 4;
        if (m_148)
            m_50->SetHeading(order->m_30->m_50->m_20.Unk005fc110(FUN_004679b0()).FUN_005fcc50(0.57357645f));
        FUN_00467210();
        result = m_50->PerformAction(order, command, 0, false);
        if (result == 0)
        {
            RHElement *target = order->m_30;
            target->FUN_00462940(0x12);
            if (target->m_kind5 == 20)
                static_cast<RHElementActorNPC *>(target)->Intelligence().Unk00418c40(0x20, 0);
            reinterpret_cast<RHScriptBatchCalls *>(target)->Unk00464630();
        }
        return result;
    case 0xf1: case 0x143:
        if (m_148 && !CheckSequenceElementValidity(m_130, true))
            return 3;
        FUN_00467210();
        result = m_50->PerformAction(order, command == 0x143 ? 0xf8 : command, 0, false);
        if (!result)
        {
            RHElementAle *ale = new RHElementAle;
            ale->Create();
            ale->SetQuantity(1);
            ale->CopyPositionMapEtc(this, true);
            g_pEngine->AddElement(ale, false, true);
            FUN_0048c5b0(ale, 2);
            DecreaseAmmoAmount(static_cast<RHaction>(0xc), 1, true);
        }
        return result;
    case 0xf2:
        FUN_00467210();
        if (m_50->PerformAction(order, command, 0, false) == 1)
            Unk0046bcf0(20, 0);
        FUN_004a0670();
        return 2;
    case 0xf6:
        FUN_00467210();
        result = m_50->PerformAction(order, command, 0, false);
        if (result == 0)
        {
            Unk0046bcf0(20, 0);
            reinterpret_cast<RHScriptBatchCalls *>(this)->Unk00464630();
            RHUnk00546050()->RHUnk005460c0(RHUnk00549250(0x16, this, 18));
            FUN_004a06e0(1);
            RHElementActorNPC::FUN_0048c620(this);
        }
        return result;
    case 0xf7: case 0xf9: case 0xfd:
        FUN_00467210();
        result = m_50->PerformAction(order, command, 0, false);
        if (result == (command == 0xf9 ? 3 : 0))
        {
            Unk0046bcf0(1, 0);
            reinterpret_cast<RHScriptBatchCalls *>(this)->Unk00464630();
            if (!g_pEngine->FUN_0049b590(this))
                FUN_0049d680(0);
            else
                RHUnk00546050()->RHUnk005460c0(RHUnk00549250(0x17, this, command == 0xf7 ? 18 : command == 0xf9 ? 10 : 15));
            if (command == 0xf7)
                FUN_004a06e0(0);
        }
        return result;
    case 0xfb:
        FUN_00467210();
        result = m_50->PerformAction(order, command, 0, false);
        if (result == 0)
        {
            Unk0046bcf0(1, 17);
            RHUnk00546050()->RHUnk005460c0(RHUnk00549250(0x16, this, 15));
        }
        return result;
    case 0xfc:
        if (m_148)
            m_14c = 25;
        if (m_14c && --m_14c == 0)
        {
            unsigned count = g_pEngine->m_elements.size();
            for (unsigned i = 0; i < count; ++i)
            {
                RHElement *target = g_pEngine->m_elements[i];
                if (target->m_08 && (target->m_elementType == 4 || (target->m_04 & 3) == 3) && FUN_004a05f0(target))
                    target->RevealBlip();
                if (target->m_elementType == 9 && FUN_004a05f0(target))
                    static_cast<RHElementTarget *>(target)->FUN_004bc3d0(reinterpret_cast<int>(this));
            }
            return 3;
        }
        FUN_00467210();
        if (m_50->PerformAction(order, command, 0, false) == 1)
            Unk0046bcf0(1, 17);
        return 2;
    case 0xfe:
        if (m_148)
            m_14c = 25;
        result = m_50->PerformAction(order, command, 0, false);
        if (m_14c)
            --m_14c;
        if (result == 0)
        {
            RHUnk00571160Position position;
            m_50->GetPosition(position);
            RHAnimalNoisePosition noise = {position.x, position.y, reinterpret_cast<int>(position.area), position.layer};
            RHElementActorNPC::Noise(10, noise, m_50->m_c.z, 0);
        }
        return result;
    case 0x12d:
        if (m_148)
        {
            RHUnk00613e90 descent(0.0f, 0.0f, -40.0f);
            float height = descent.Norm();
            m_14c = static_cast<int>(height * 0.1f);
            m_50->m_8 = 2;
            m_50->m_60 = descent.Scaled(10.0f / height);
            m_50->SetValidity(1);
            m_50->m_c.z = height;
        }
        FUN_00467210();
        result = m_50->PerformAction(order, 0x2c, 0, false);
        if (m_14c)
        {
            if (!--m_14c)
            {
                m_50->m_8 = 2;
                m_50->m_60 = RHUnk00613e90(0.0f, 0.0f, 0.0f);
                m_50->m_c = order->m_08;
                m_50->SetValidity(1);
                Position()->FUN_0055f290();
                m_50->m_28 = m_50->m_c;
                m_50->m_3c = m_50->m_20;
                Unk0046bcf0(IsDead() ? 13 : 3, 0);
                return 3;
            }
            AdvanceFlight(this);
        }
        if (result == 1)
            Unk0046bcf0(9, 2);
        return result;
    case 0x12f: case 0x130:
        result = RHElementActorHuman::Execute(order);
        if (m_130 && m_130->m_5c && m_50->m_20.FUN_005fc0e0(m_50->m_3c) && FUN_0049b6a0())
            return 4;
        return result;
    case 0x131:
    {
        int animation = FUN_0049f6c0(order->m_14);
        RHSequenceElementMovement *movement = RHActorMovement(this);
        if (movement->m_88 & 4)
            result = PerformSeek(order, movement->FollowingOrder(), animation, 1);
        else
        {
            float speed = movement->GetSpeedFactor();
            result = m_50->PerformMotion(order, RHActorMovement(this)->FollowingOrder(), animation, 1, speed, 0, false);
        }
        UpdateShield();
        Unk0046bcf0(1, 14);
        if (result == 3)
            Unk0046bcf0(1, 12);
        return result;
    }
    case 0x132:
        FUN_00485940(0, 2, order->m_2a != 0, order->m_float04);
        if (m_5cc)
            static_cast<RHElementActorHuman *>(m_5cc)->FUN_00485940(0, 2, order->m_2a != 0, order->m_float04);
        return 3;
    case 0x13f:
    {
        RHElementActorPC *target = static_cast<RHElementActorPC *>(reinterpret_cast<RHUnk00585ea0 *>(m_130)->m_64);
        if (m_148)
            target->FUN_004a0cc0(this);
        if (!CheckSequenceElementValidity(m_130, false))
            return 3;
        if (target->FUN_00462920().Unk005fc110(FUN_004679b0()).Unk005fc6d0(1.0f) > 25.0f &&
            reinterpret_cast<RHUnkPathGeometry *>(m_64)->Unk004f9260(target->FUN_00462920(), target->FUN_004679b0(), target->m_50->Layer()))
        {
            RHSequence *sequence = new RHSequence;
            RHSequenceElementMovement *movement = new RHSequenceElementMovement(1, 0x15, this, 0x10, target, 0.0f, 0x400UL);
            movement->AppendToSequence(sequence);
            RHSequence *next = new RHSequence;
            RHUnk00585ea0 *interaction = new RHUnk00585ea0(1, 0x6d, this, target);
            interaction->AppendToSequence(next);
            movement->m_68 = next;
            static_cast<RHSequenceManager *>(m_5c)->Launch("", 0, sequence);
        }
        return 2;
    }
    case 0x141: case 0x142:
    {
        if (m_148)
        {
            if (!CheckSequenceElementValidity(m_130, true))
                return 4;
            m_stackDroppedBonus = false;
            if (FUN_004679b0() == m_4f0 && m_lastDropHeading == m_50->m_d4)
            {
                int action = order->m_38->Unk00587160(0xb);
                unsigned quantity = order->m_38->Unk00587160(0x19);
                if (m_lastDroppedBonus->m_12)
                {
                    if (m_lastDroppedBonus->m_a8 == action && static_cast<unsigned short>(m_lastDroppedBonus->m_ae) + quantity <= 5)
                        m_stackDroppedBonus = true;
                    else
                        m_50->SetHeading((m_lastDropHeading + 1) & 15);
                }
            }
        }
        result = m_50->PerformAction(order, command == 0x142 ? 0xf8 : 0x7e, FUN_00467210() ? 11 : 0, false);
        if (result == 0)
        {
            RHaction action = static_cast<RHaction>(order->m_38->Unk00587160(0xb));
            unsigned quantity = order->m_38->Unk00587160(0x19);
            if (quantity < GetAmmoAmount(action))
                SetAmmoAmount(action, GetAmmoAmount(action) - quantity);
            else
            {
                quantity = GetAmmoAmount(action);
                SetAmmoAmount(action, 0);
            }
            if (m_stackDroppedBonus)
                m_lastDroppedBonus->SetQuantity(m_lastDroppedBonus->m_ae + quantity);
            else
            {
                RHFastFindGrid *grid = g_unk0x6c0a9c;
                RHElementBonus *bonus = new RHElementBonus(static_cast<int>(action), false, quantity);
                bonus->CopyPositionMapEtc(this, true);
                bonus->Info()->FUN_005bd560(0, true);
                g_pEngine->AddElement(bonus, false, true);
                SBGeoBoundingBox2D bounds(bonus->m_50->m_20, bonus->m_50->m_20);
                RHActorPositionCalls *position = reinterpret_cast<RHActorPositionCalls *>(&bonus->Info()->m_4);
                if (grid->FUN_004f5e50(bounds, FUN_004679b0(), m_50->Layer()))
                    position->FUN_00464530(bounds.FUN_00608f40());
                else
                    position->FUN_00464530(FUN_004679b0());
                bonus->Info()->m_4.FUN_0055f290();
                m_lastDroppedBonus = bonus;
            }
            m_4f0 = FUN_004679b0();
            m_lastDropHeading = m_50->m_d4;
        }
        return result;
    }
    default:
        return RHElementActorHuman::Execute(order);
    }
}

static inline bool CanInteractWithFallenActor(RHElementActorHuman *target)
{
    int posture = target->m_50->m_88;
    return target->m_12 && (target->IsUnconscious() || target->IsDead()) &&
        (posture == 3 || posture == 12 || posture == 13 || posture == 18);
}

static inline bool QuickActionAvailable(RHElementActorPC &actor, int action)
{
    if (!actor.CanExecuteCommands(false, false))
        return false;
    unsigned short slot = actor.FUN_0049d590(action);
    return !actor.m_508[slot] && !actor.m_50b[slot];
}

static inline bool CanTargetHostileActor(RHElementActorHuman *actor)
{
    return !actor->RHElement::m_08 && actor->m_kind5 == 20 && actor->DetectionCamp() != 0 && !actor->FUN_004860b0();
}

static inline bool CanThrowAtSequencePoint(RHElementActorPC &actor, RHSequenceElementGeneric *element,
                                          RHaction action, int property, int projectile)
{
    if (!actor.CanExecuteCommands(false, false) || actor.GetAmmoAmount(action) == 0)
        return false;
    RHUnk00613e90 point = element->FUN_00587290(property);
    return actor.FUN_004a16c0(projectile, point, 0);
}

// STUB: GAME 0x0049c680
bool RHElementActorPC::CheckSequenceElementValidity(RHSequenceElement *element, bool checkRange)
{
    RHUnk00585ea0 *interaction = reinterpret_cast<RHUnk00585ea0 *>(element);
    switch (element->m_10)
    {
    case 0x15:
    {
        if (!CanExecuteCommands(true, true))
            return false;
        RHElement *target = static_cast<RHElement *>(reinterpret_cast<RHSequenceElementMovement *>(element)->m_84);
        return !target || target->m_12;
    }
    case 0x14: case 0x16: case 0x17: case 0x4d: case 0x4e:
        return CanExecuteCommands(true, true);
    case 0x53:
    {
        RHUnk00586f70 *properties = reinterpret_cast<RHUnk00586f70 *>(element);
        RHUnk0051e1e0 *line = reinterpret_cast<RHUnk0051e1e0 *>(properties->FUN_00587340(0x17));
        return m_50->m_88 == 16 || line->m_sector->FUN_0051e890(line) <= 0.0f || !line->m_mode;
    }
    case 0x65:
    {
        if (FUN_004860b0())
            return false;
        RHElementActorHuman *target = static_cast<RHElementActorHuman *>(interaction->m_64);
        if (!CanInteractWithFallenActor(target) || (target->m_254 && target->m_254 != this))
            return false;
        return !checkRange || target->m_50->m_20.Unk005fc110(m_50->m_20).FUN_005fc700(1.0f) < 40.0f;
    }
    case 0x66:
        return m_5cc != 0;
    case 0x5d:
        return QuickActionAvailable(*this, 10);
    case 0x61:
        return QuickActionAvailable(*this, 18);
    case 0x5f:
    {
        if (!CanExecuteCommands(false, false))
            return false;
        RHElementActorPC *target = static_cast<RHElementActorPC *>(interaction->m_64);
        if (target->m_50->m_88 != 14 || target->m_500 != 10)
            return false;
        if (checkRange && target->m_50->m_20.Unk005fc110(m_50->m_20).FUN_005fc700(1.0f) >= 40.0f)
            return false;
        return target->FUN_0049ff70();
    }
    case 0x60:
        return m_254 && m_50->m_88 == 16;
    case 0x69:
        return CanExecuteCommands(true, false) && GetAmmoAmount(static_cast<RHaction>(13)) > 0 && GetLifePoints() < 100;
    case 0x57:
    {
        if (!CanExecuteCommands(true, false) || GetAmmoAmount(static_cast<RHaction>(16)) == 0)
            return false;
        RHElement *target = static_cast<RHElement *>(interaction->m_64);
        if ((target->m_04 & 7) != 4)
            return true;
        short life = static_cast<RHElementActorHuman *>(target)->GetLifePoints();
        if (life > 0 && life < 100)
            return !checkRange || m_50->m_20.Unk005fc110(target->m_50->m_20).Unk005fc6d0(1.0f) < 1600.0f;
    }
    case 0x58:
    {
        if (!CanExecuteCommands(false, false))
            return false;
        RHElement *target = static_cast<RHElement *>(interaction->m_64);
        if (GetAmmoAmount(static_cast<RHaction>(11)) == 0)
            return false;
        if ((target->m_04 & 7) == 4 && !CanTargetHostileActor(static_cast<RHElementActorHuman *>(target)))
            return false;
        RHUnk00613e90 position;
        return FUN_004a16c0(4, position, target);
    }
    case 0x59:
    {
        if (!CanExecuteCommands(false, false))
            return false;
        RHElement *target = static_cast<RHElement *>(interaction->m_64);
        if (GetAmmoAmount(static_cast<RHaction>(5)) == 0)
            return false;
        if ((target->m_04 & 7) == 4)
        {
            RHElementActorHuman *actor = static_cast<RHElementActorHuman *>(target);
            if (!CanTargetHostileActor(actor) || actor->IsVIP())
                return false;
        }
        RHUnk00613e90 position;
        return FUN_004a16c0(6, position, target);
    }
    case 0x6d:
    {
        if (!CanExecuteCommands(false, false))
            return false;
        RHElementActorPC *target = static_cast<RHElementActorPC *>(interaction->m_64);
        if (target->m_144 != 12 && target->m_144 != 14 && target->m_144 != 13)
            return false;
        return !target->m_5e0 || target->m_5e0 == this;
    }
    case 0x5a:
    {
        if (!CanExecuteCommands(false, false) || GetAmmoAmount(static_cast<RHaction>(4)) == 0 || g_unk0x6c07fc->Get(1) < 50)
            return false;
        RHUnk00613e90 destination = static_cast<RHSequenceElementGeneric *>(element)->FUN_00587290(0x1e);
        if (!FUN_004a16c0(7, destination, 0))
            return false;
        SBGeoVector2D heading(FUN_004237d0(), SBGeoPoint2D(destination.x, destination.y));
        RHUnk00613e90 origin;
        FUN_00479770(origin, heading.FUN_005fcc50(0.57357645f), 0x7c, 1);
        RHElementPurse purse(0);
        purse.ComputeTrajectory(origin, purse.ComputeInitialThrowVelocity(
            RHProjectileVector(origin, destination), 15.0f, 0.2f, 0, 0));
        return purse.m_50->Layer() != 0xffff;
    }
    case 0x5b:
        return CanThrowAtSequencePoint(*this, static_cast<RHSequenceElementGeneric *>(element), static_cast<RHaction>(19), 0x20, 11);
    case 0x5c:
        return CanThrowAtSequencePoint(*this, static_cast<RHSequenceElementGeneric *>(element), static_cast<RHaction>(17), 0x1f, 9);
    case 0x6e:
    {
        if (!CanExecuteCommands(!checkRange, !checkRange))
            return false;
        RHElement *target = static_cast<RHElement *>(interaction->m_64);
        if (!RHActorPCField<char>(target, 0xa8))
            return false;
        return !checkRange || target->m_50->m_20.Unk005fc110(m_50->m_20).Unk005fc6d0(1.0f) <= 1600.0f;
    }
    case 0x68:
        return CanExecuteCommands(!checkRange, !checkRange) && GetAmmoAmount(static_cast<RHaction>(12)) > 0;
    case 0x0a:
    {
        if (!CanExecuteCommands(true, true))
            return false;
        RHUnk00586f70 *properties = reinterpret_cast<RHUnk00586f70 *>(element);
        RHUnk0051aa00 *gate = reinterpret_cast<RHUnk0051aa00 *>(properties->FUN_00587340(0x24));
        return gate->m_8c[3] != 0;
    }
    case 0x72:
    {
        if (!CanExecuteCommands(true, !checkRange))
            return false;
        RHElementActorHuman *target = static_cast<RHElementActorHuman *>(interaction->m_64);
        if (!target->IsUnconscious() || target->m_50->m_88 != 3)
            return false;
        return !checkRange || target->m_50->m_20.Unk005fc110(m_50->m_20).Unk005fc6d0(1.0f) <= 1600.0f;
    }
    case 0x55:
    {
        if (!CanExecuteCommands(true, !checkRange))
            return false;
        RHElementActorHuman *target = static_cast<RHElementActorHuman *>(interaction->m_64);
        if (!CanInteractWithFallenActor(target))
            return false;
        return !checkRange || target->m_50->m_20.Unk005fc110(m_50->m_20).Unk005fc6d0(1.0f) <= 3600.0f;
    }
    case 0x6f:
    case 0x70:
    {
        RHElement *target = static_cast<RHElement *>(interaction->m_64);
        if (!CanExecuteCommands(!checkRange, !checkRange) || !target->m_12)
            return false;
        return !checkRange || SBGeoVector2D(m_50->m_20, target->m_50->m_20).Unk005fc6d0(1.0f) <= 1600.0f;
    }
    case 0x67:
        return CanExecuteCommands(false, false);
    case 0x63: case 0x75:
        return CanExecuteCommands(true, false);
    case 0x71:
    {
        if (g_unk0x6c07fc->Get(1) < 50)
            return false;
        RHElement *target = static_cast<RHElement *>(interaction->m_64);
        return !checkRange || SBGeoVector2D(m_50->m_20, target->m_50->m_20).Unk005fc6d0(1.0f) <= 2025.0f;
    }
    case 2: case 0x13: case 0x1a: case 0x1b: case 0x1c:
    case 0x51: case 0x52: case 0x5e: case 0x62: case 0xa0: case 0xa1: case 0xa9:
        return true;
    default:
        return RHElementActorHuman::CheckSequenceElementValidity(element, checkRange);
    }
}

// FUNCTION: GAME 0x00492280
int RHElementActorPC::GetResourceForCharacter(const std::string &name)
{
    if (CharacterNameEquals(name, std::string("Robin des bois")))
        return 0x47;
    if (CharacterNameEquals(name, std::string("Robin des villes")))
        return 0x47;
    if (CharacterNameEquals(name, std::string("Petit Jean")))
        return 0x2a;
    if (CharacterNameEquals(name, std::string("Frere Tuck")))
        return 0x48;
    if (CharacterNameEquals(name, std::string("Stutely")))
        return 0x4a;
    if (CharacterNameEquals(name, std::string("Will Ecarlate")))
        return 0x4b;
    if (name == std::string("Lady Marianne"))
        return 0x49;
    if (name == std::string("Paysan A"))
        return 0x71;
    if (name == std::string("Paysan B"))
        return 0x72;
    if (name == std::string("Paysan C"))
        return 0x73;
    return 0x47;
}

// FUNCTION: GAME 0x00492730
int RHElementActorPC::GetFightingResourceForCharacter()
{
    {
        std::string name(RHActorPCField<std::string>(m_5fc, 0x14));
        if (CharacterNameEquals(name, std::string("Robin des bois")))
            return 0x12b;
        if (CharacterNameEquals(name, std::string("Robin des villes")))
            return 0x12b;
        if (CharacterNameEquals(name, std::string("Petit Jean")))
            return 0x12e;
        if (CharacterNameEquals(name, std::string("Frere Tuck")))
            return 0x12f;
        if (CharacterNameEquals(name, std::string("Stutely")))
            return 0x12c;
        if (CharacterNameEquals(name, std::string("Will Ecarlate")))
            return 0x12d;
        if (CharacterNameEquals(name, std::string("Lady Marianne")))
            return 0x130;
        if (name == std::string("Paysan A"))
            return 0x131;
        if (name == std::string("Paysan B"))
            return 0x132;
        if (name == std::string("Paysan C"))
            return 0x133;
    }
    return 0x47;
}

// FUNCTION: GAME 0x00492f50
int RHElementActorPC::ConvertActionToResource(const std::string &name, int, unsigned short slot)
{
    if (name == std::string("Robin des bois") || name == std::string("Robin des villes"))
    {
        switch (slot) {
        case 0: return 0x4c;
        case 1: return 0x4d;
        case 2: return 0x4e;
        }
    }
    else if (name == std::string("Petit Jean"))
    {
        switch (slot) {
        case 0: return 0x2b;
        case 1: return 0x2c;
        case 2: return 0x2d;
        }
    }
    else if (name == std::string("Frere Tuck"))
    {
        switch (slot) {
        case 0: return 0x4f;
        case 1: return 0x50;
        case 2: return 0x51;
        }
    }
    else if (name == std::string("Stutely"))
    {
        switch (slot) {
        case 0: return 0x55;
        case 1: return 0x56;
        case 2: return 0x57;
        }
    }
    else if (name == std::string("Will Ecarlate"))
    {
        switch (slot) {
        case 0: return 0x58;
        case 1: return 0x59;
        case 2: return 0x5a;
        }
    }
    else if (name == std::string("Lady Marianne"))
    {
        switch (slot) {
        case 0: return 0x52;
        case 1: return 0x53;
        case 2: return 0x54;
        }
    }
    else if (name == std::string("Paysan A"))
    {
        switch (slot) {
        case 0: return 0xc0;
        case 1: return 0xc1;
        case 2: return -1;
        }
    }
    else if (name == std::string("Paysan B"))
    {
        switch (slot) {
        case 0: return 0x74;
        case 1: return 0x75;
        case 2: return -1;
        }
    }
    else if (name == std::string("Paysan C"))
    {
        switch (slot) {
        case 0: return 0xc2;
        case 1: return 0xc3;
        case 2: return -1;
        }
    }
    return -1;
}
