#include "SBNullstr.h"
#include "RHElementActorNPC_calls.h"
#include "RHElementActorHumanCore.h"
#include "RHArtificialIntelligenceActorCalls.h"
#include "RHSectorCore.h"
#include "RHElementObject.h"
#include "RHFastFindGridCore.h"
#include "RHEngine.h"
#include "RHElementActorPC.h"
#include "RHOrderCore.h"
#include "RHActorProfiles.h"
#include "RHUnk005fc3b0.h"

DECOMP_STATIC_ASSERT(offsetof(RHElementActorNPC, m_lastViewHeading) == 0x4d0)
DECOMP_STATIC_ASSERT(offsetof(RHviewParameters, m_turnAngle) == 0x1c)
DECOMP_STATIC_ASSERT(offsetof(RHviewParameters, m_target) == 0x68)
DECOMP_STATIC_ASSERT(offsetof(RHviewParameters, m_rangeScale) == 0x74)
DECOMP_STATIC_ASSERT(offsetof(RHviewParameters, m_rangePhase1) == 0x7c)
DECOMP_STATIC_ASSERT(offsetof(RHCharacterProfile, m_90) == 0x90)
DECOMP_STATIC_ASSERT(offsetof(RHCharacterProfile, m_92) == 0x92)

static inline bool InDetectionSector(RHSprite *sprite)
{
    const RHSector *sector = static_cast<const RHSector *>(sprite->m_dc);
    return sector && ((unsigned char)((unsigned)sector->m_30 >> 13) & 1);
}

static inline void AdvanceViewPhase(float &phase, float increment)
{
    phase += increment;
    if (phase > 6.2831855f)
        phase -= 6.2831855f;
}

// STUB: GAME 0x00486fa0
void RHElementActorNPC::RefreshView()
{
    SBGeoVector2D direction;
    RHUnk005fc3b0 heading;
    SBGeoVector2D previous;
    RHviewParameters &view = m_654;
    if (view.m_viewStatus != 5 && (IsUnconscious() || m_50->m_88 == 0x12 || IsDead()))
        view.m_viewStatus = 0;

    unsigned short facing = m_50->m_d4;
    heading.Unk005fcd40((unsigned char)facing, 1.0f);
    if (m_lastViewHeading != facing)
    {
        int steps = ((facing - m_lastViewHeading + 7) & 15) - 7;
        view.m_turnAngle -= steps * 0.3926991f;
        if (view.m_turnAngle < -1.5707964f)
        {
            view.m_turnAngle = -1.5707964f;
            view.m_48 = heading.FUN_005fc8f0(false, 1.0f);
        }
        else if (view.m_turnAngle > 1.5707964f)
        {
            view.m_turnAngle = 1.5707964f;
            view.m_48 = heading.FUN_005fc8f0(true, 1.0f);
        }
        view.m_09 = 1;
        m_lastViewHeading = facing;
    }
    if (m_50->m_88 == 0x13)
    {
        FUN_00486f30(4);
        view.m_00 = 1;
    }
    else if (view.m_viewStatus == 4)
    {
        FUN_00486f30(1);
        view.m_00 = 0;
    }
    if (!view.m_viewStatus || !m_12 || InDetectionSector(m_50))
        return;

    switch (view.m_viewStatus)
    {
    case 8:
        view.m_currentRange += 8;
        if (view.m_currentRange >= view.m_baseRange)
        {
            view.m_currentRange = view.m_baseRange;
            view.m_viewStatus = 1;
        }
    case 1: case 2: case 3:
    {
        float desired = 0.0f;
        if (view.m_viewStatus == 2)
        {
            desired = -0.7853982f;
            int order = m_134 ? m_134->m_24 : 0x11b;
            if (order != 0xcb && order != 0xcd)
                FUN_00486f30(1);
        }
        else if (view.m_viewStatus == 3)
        {
            desired = 0.7853982f;
            int order = m_134 ? m_134->m_24 : 0x11b;
            if (order != 1 && order != 0xca && order != 0xcc)
                FUN_00486f30(1);
        }
        view.m_20 = 0.5f;
        view.m_turnLimit = 0.8f;
        if (view.m_09)
        {
            if (view.m_turnAngle > desired && view.m_turnAngle > desired + view.m_turnStep)
                view.m_turnAngle -= view.m_turnStep;
            else if (view.m_turnAngle <= desired && view.m_turnAngle < desired - view.m_turnStep)
                view.m_turnAngle += view.m_turnStep;
            else
            {
                view.m_10 = 0.0f;
                view.m_turnAngle = desired;
                view.m_09 = 0;
            }
        }
        view.m_48 = heading.FUN_005fc9e0(view.m_turnAngle, 1.0f);
        break;
    }
    case 4:
        view.m_turnAngle = 0.0f;
        view.m_10 = 0.0f;
        view.m_09 = 0;
        view.m_20 = 1.52079642f;
        view.m_48 = heading;
        break;
    case 5:
        view.m_0a -= 5;
        view.m_baseRange -= view.m_rangeDecay;
        view.m_rangeDecay += 5;
        if ((short)view.m_baseRange < 0)
            FUN_00486f30(0);
        break;
    case 6:
        view.m_60 = view.m_target->FUN_004237d0();
    case 7:
    {
        direction = view.m_60.Unk005fc110(FUN_004237d0());
        if (direction.FUN_005fc700(1.0f) == 0.0f)
            direction = FUN_004135b0();
        direction.m_x *= 0.57357645f;
        bool left = view.m_48.FUN_005fc680(direction, 1.0f) > 0.0f;
        previous = view.m_48;
        if (heading.FUN_005fc660(direction) >= 0.0f)
        {
            if (left)
            {
                if (view.m_turnAngle >= view.m_turnLimit)
                    break;
                view.m_turnAngle += view.m_turnStep;
            }
            else
            {
                if (view.m_turnAngle <= -view.m_turnLimit)
                    break;
                view.m_turnAngle -= view.m_turnStep;
            }
            view.m_48 = heading.FUN_005fc9e0(view.m_turnAngle, 1.0f);
            float side = view.m_48.FUN_005fc680(direction, 1.0f);
            if ((left ? side < 0.0f : side > 0.0f) && view.m_48.FUN_005fc660(direction) > 0.0f)
            {
                view.m_48 = direction;
                view.m_turnAngle = -direction.FUN_005fca90(heading, 1.0f);
            }
        }
        else if (view.m_turnAngle == 0.0f)
            view.m_48 = heading;
        else if (view.m_turnAngle > view.m_turnStep && view.m_turnAngle > 0.0f)
        {
            view.m_turnAngle -= view.m_turnStep;
            view.m_48 = heading.FUN_005fc9e0(view.m_turnAngle, 1.0f);
        }
        else if (view.m_turnAngle < view.m_turnStep && view.m_turnAngle < 0.0f)
        {
            view.m_turnAngle += view.m_turnStep;
            view.m_48 = heading.FUN_005fc9e0(view.m_turnAngle, 1.0f);
        }
        else
        {
            view.m_turnAngle = 0.0f;
            view.m_10 = 0.0f;
            view.m_48 = heading;
            view.m_09 = 0;
        }
        break;
    }
    }

    view.m_24 = view.m_20;
    view.m_78 = (unsigned short)(view.m_currentRange * view.m_rangeScale);
    if (view.m_viewStatus == 6 || view.m_viewStatus == 7)
    {
        view.m_24 *= 0.7f;
        view.m_78 = (unsigned short)(view.m_78 * 1.4f);
    }
    if (IsRider())
        view.m_78 = (unsigned short)(view.m_78 * 1.4f);
    if (RHArtificialIntelligence::m_24)
    {
        AdvanceViewPhase(view.m_rangePhase1, 0.1f);
        AdvanceViewPhase(view.m_rangePhase2, 0.07634f);
        AdvanceViewPhase(view.m_anglePhase1, 0.12321f);
        AdvanceViewPhase(view.m_anglePhase2, 0.04546f);
        double weight = RHArtificialIntelligence::m_24 * 0.01;
        float rangeFactor = 1.0 - weight * (0.6 + 0.1 * (cos(view.m_rangePhase1) + sin(view.m_rangePhase2)));
        double angleFactor = 1.0 - weight * (0.2 + 0.1 * (sin(view.m_anglePhase1) + cos(view.m_anglePhase2)));
        view.m_78 = (unsigned short)(view.m_78 * rangeFactor);
        view.m_24 *= angleFactor;
        if (view.m_24 > 0.95f)
            view.m_24 = 0.95f;
    }
    RHUnk005fc3b0 &axis = reinterpret_cast<RHUnk005fc3b0 &>(view.m_48);
    view.m_50 = axis.FUN_005fc9e0(-view.m_24, 1.0f);
    view.m_50.m_y *= 0.57357645f;
    view.m_58 = axis.FUN_005fc9e0(view.m_24, 1.0f);
    view.m_58.m_y *= 0.57357645f;
}

// STUB: GAME 0x00488f60
float RHElementActorNPC::ComputeVisibility(RHDetectable &value, unsigned short frame)
{
    RHUnk00613e90 origin, target, offset;
    SBGeoVector2D direction, planar;
    RHUnk00613e90 position;
    bool refresh = false;
    switch ((unsigned char)m_654.m_viewStatus)
    {
    case 0: case 5:
        return 0.0f;
    case 6: case 7:
        refresh = true;
    }
    if (m_654.m_alert)
        refresh = true;

    int camp = DetectionCamp();
    int kind = value.m_04;
    if (camp == 1)
    {
        switch (kind)
        {
        case 0:
        {
            RHElementActorHuman *human = static_cast<RHElementActorHuman *>(value.m_00);
            if (human->IsDead() || human->m_23e ||
                (!value.m_08 && human->m_elementType == 12 && static_cast<RHElementActorPC *>(human)->m_5e8))
                break;
            float visibility;
            if (human->m_kind5 == 0x14)
            {
                if (refresh || frame % 16 == 0)
                    visibility = ComputeVisibility(human) * 16.0f;
                else
                    visibility = value.m_visibility;
            }
            else
            {
                if (RHElement::m_08 && !reinterpret_cast<RHArtificialIntelligenceActorCalls *>(this)->Unk00485e60())
                    break;
                if (refresh || frame % 2 == 0)
                {
                    float doubled = ComputeVisibility(human) * 2.0f;
                    const RHCharacterProfile *profile =
                        static_cast<RHCharacterProfile *>(static_cast<RHElementActorPC *>(human)->m_5fc);
                    float percentage = g_pEngine->m_4aa8 ? (float)(unsigned short)profile->m_92 :
                                                          (float)(unsigned short)profile->m_90;
                    visibility = percentage * doubled * 0.01f;
                }
                else
                    visibility = value.m_visibility;
                if (!m_348 && visibility > 0.0f && human->m_134)
                {
                    int order = human->m_134->m_24;
                    switch (order)
                    {
                    case 0xf6: case 0xf7:
                        m_348 = true;
                        break;
                    case 0xf2:
                        visibility = 0.0f;
                        break;
                    }
                }
            }
            return visibility;
        }
        case 1:
            if (FUN_0041a2e0() || InDetectionSector(m_50))
                break;
            if (frame % 8 == 0)
                return ComputeVisibility(static_cast<RHElementActorHuman *>(value.m_00)) * 24.0f;
            return value.m_visibility;
        case 3:
            if (!static_cast<RHElementActorHuman *>(value.m_00)->IsAbleToHelp() || InDetectionSector(m_50))
                break;
            if (frame % 8 == 0)
                return ComputeVisibility(static_cast<RHElementActorHuman *>(value.m_00)) * 8.0f;
            return value.m_visibility;
        case 4: case 5:
            if (static_cast<RHElementActorHuman *>(value.m_00)->IsDead() ||
                static_cast<RHElementActorHuman *>(value.m_00)->IsUnconscious() || InDetectionSector(m_50))
                break;
            if (frame % 8 == 0)
                return ComputeVisibility(static_cast<RHElementActorHuman *>(value.m_00)) * 8.0f;
            return value.m_visibility;
        case 2:
            if (InDetectionSector(m_50))
                return 0.0f;
            if (frame % 4 == 0)
                return ComputeVisibility(static_cast<RHElementObject *>(value.m_00)) * 4.0f;
            return value.m_visibility;
        }
    }
    else if (kind == 0)
    {
        if (static_cast<RHElementActorHuman *>(value.m_00)->IsDead())
            return 0.0f;
        if (frame % 16 == 0)
            return ComputeVisibility(static_cast<RHElementActorHuman *>(value.m_00)) * 16.0f;
        return value.m_visibility;
    }
    return 0.0f;
}
