#include "SBNullstr.h"
#include "SBGeoBoundingBox2DCore.h"
#include "SBDrawManagerCore.h"
extern float g_unk0x006774e4;
#include "RHElementActorHuman.h"
#include "RHElementActorPC.h"
#include "RHActorInteractionDistance.h"
#include "RHArtificialIntelligenceActorCalls.h"
#include "RHHumanStatus.h"
#include "RHActorAreaCalls.h"
#include "RHSectorBuilding.h"
#include "RHSectorLift.h"
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <vector>
#include "RHPlayerProfileAccess.h"
#include "RHSequenceOrderListOps.h"
#include "RHSequenceInteractionAction.h"
#include "RHSequenceMovementConstruction.h"
#include "RHSequenceElementDamage.h"
#include "RHHtHWeaponProfile.h"
#include "RHRepulsivePointList.h"
#include "RHSword.h"
#include "RHBow.h"
#include "RHElementActorNPC.h"
#include "RHElementActorSoldierCore.h"
#include "RHElementArrow.h"
#include "RHElementTarget.h"
#include "RHProjectileVector.h"
#include "RHArtificialIntelligenceCore.h"
#include "RHUnk0060bd40.h"
#include "RHSequenceTimedCalls.h"

// TEMPLATE: GAME 0x0044ea00
// ?insert@?$list@PAVRHElementActorHuman@@V?$allocator@PAVRHElementActorHuman@@@std@@@std@@QAEXViterator@12@Vconst_iterator@12@1@Z
template class std::list<RHElementActorHuman *>;

#include "RHPlayerProfileManagerStorage.h"


// GLOBAL: GAME 0x006ae494
float g_unk0x006ae494[16] = { 0, 6.1f, 11.3f, 14.8f, 16, 14.8f, 11.3f, 6.1f, 0, -6.1f, -11.3f, -14.8f, -16, -14.8f, -11.3f, -6.1f };
// GLOBAL: GAME 0x006ae4d4
float g_unk0x006ae4d4[16] = { -9.18f, -8.49f, -6.48f, -3.5f, 0, 3.5f, 6.48f, 8.49f, 9.18f, 8.49f, 6.48f, 3.5f, 0, -3.5f, -6.48f, -8.49f };
class RHUnk0048a970;
extern RHUnk0048a970 *g_unk0x6c0b3c;
#include "RHSoundInstance.h"
extern char g_unk0x6c0691;
extern bool g_unk0x006c0754;
extern bool g_unk0x006c0788;

// FUNCTION: GAME 0x00470190
void RHElementActorHuman::SendBeforeDoorToFight(RHMalignityPosition, unsigned short, unsigned short, RHElementActorHuman *)
{
}

// FUNCTION: GAME 0x0049b6a0
bool RHElementActorHuman::FUN_0049b6a0()
{
    RHElementActorHuman *self = this;
    unsigned count = self->m_260.count;
    SBGeoPoint2D point;
    SBGeoVector2D forward;
    SBGeoVector2D normal;
    SBGeoVector2D offset;

    if ((unsigned short)count < 2)
        return false;

    float positive = 70.0f;
    float negative = 70.0f;

    point = RHActorField<SBGeoPoint2D>(RHActorField<void *>(self, 0x50), 0x24);
    forward = RHActorField<SBGeoPoint2D>(RHActorField<void *>(self, 0x50), 0x24).Unk005fc110(
        RHActorField<SBGeoPoint2D>(RHActorField<void *>(self, 0x50), 0x40));
    forward.m_y *= 1.7434468f;
    ((RHUnk005fc3b0 *)&forward)->FUN_005fc7c0(1.0f);
    normal = ((RHUnk005fc3b0 *)&forward)->FUN_005fc8f0(true, 1.0f);

    if ((unsigned short)count > 0)
    {
        RHHumanList &opponents = self->m_260;
        unsigned remaining = count & 0xffff;
        int index = 0;
        do
        {
            ((RHTitbitList *)&opponents)->At(index);
            offset = RHActorField<SBGeoPoint2D>(
                RHActorField<void *>(opponents.cursor->data, 0x50), 0x24).Unk005fc110(point);
            offset.m_y *= 1.7434468f;
            float ahead = offset.FUN_005fc660(forward);
            if (ahead >= 5.0f && ahead <= 30.0f)
            {
                float side = offset.FUN_005fc660(normal);
                if (side >= 0.0f)
                {
                    if (side < positive)
                        positive = side;
                }
                else if (-side < negative)
                {
                    negative = -side;
                }
            }
            ++index;
        } while (--remaining != 0);
    }
    return negative + positive < 70.0f;
}


// FUNCTION: GAME 0x0047a450
bool RHElementActorHuman::IsDangerousAsMenacer(RHElementActor *other)
{
    void *current = *(void **)((char *)this + 0x134);
    if (!current)
        goto rejected;
    switch (*(int *)((char *)current + 0x24))
    {
    case 3:
    case 6:
    case 0x59:
        break;
    default:
rejected:
        return false;
    }
    return ((SBGeoPoint2D *)(*(char **)((char *)other + 0x50) + 0x24))->Unk005fc110(
        *(SBGeoPoint2D *)(*(char **)((char *)this + 0x50) + 0x24)).FUN_005fc660(
            FUN_004135b0()) > 0.0f;
}

// GLOBAL: GAME 0x006b793c
int g_unk0x006b793c[16] = { 0, 1, 2, 3, 1, 4, 5, 6, 2, 5, 7, 8, 3, 6, 8, 9 };
// GLOBAL: GAME 0x006b797c
int g_unk0x006b797c[9] = { 0, 1, 2, 3, 4, 5, 6, 7, 8 };

DECOMP_SIZE_ASSERT(RHElementActorHuman, 0x49c)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorHuman, m_1d0) == 0x1d0)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorHuman, m_1ec) == 0x1ec)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorHuman, m_294) == 0x294)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorHuman, m_43c) == 0x43c)
DECOMP_SIZE_ASSERT(RHSequenceElementDamage, 0x7c)
DECOMP_SIZE_ASSERT(RHSword, 0x08)
DECOMP_SIZE_ASSERT(RHHumanMapNode, 0x14)
DECOMP_SIZE_ASSERT(RHHumanMapIterator, 0x04)
DECOMP_SIZE_ASSERT(RHHumanMap, 0x10)
DECOMP_SIZE_ASSERT(RHUnk00586f70, 0x74)
DECOMP_SIZE_ASSERT(RHHumanEngineActorArray, 0x4964)
DECOMP_SIZE_ASSERT(RHHumanOpponent, 0x08)
DECOMP_SIZE_ASSERT(RHHumanOpponentNode, 0x10)
DECOMP_SIZE_ASSERT(RHHumanOpponentIterator, 0x04)
DECOMP_SIZE_ASSERT(RHHumanList, 0x18)
DECOMP_SIZE_ASSERT(RHHumanVirtualCalls, 0x04)
DECOMP_SIZE_ASSERT(RHUnk00613e90, 0x0c)
DECOMP_SIZE_ASSERT(RHUnk005866a0, 0x74)
DECOMP_SIZE_ASSERT(RHSoundSettings, 0x18)
DECOMP_SIZE_ASSERT(RHSoundChannelSettings, 0x20)
DECOMP_SIZE_ASSERT(SBGeoBoundingBox2D, 0x14)
DECOMP_SIZE_ASSERT(SBGeoVector2D, 0x08)
DECOMP_STATIC_ASSERT(sizeof(RHHumanFloatList::Node) == 0x0c)
DECOMP_SIZE_ASSERT(RHHumanFloatIterator, 0x04)
DECOMP_SIZE_ASSERT(RHHumanFloatList, 0x24)
DECOMP_SIZE_ASSERT(RHUnkHumanPlacementA, 0x08)
DECOMP_SIZE_ASSERT(RHUnkHumanPlacementB, 0x08)

// FUNCTION: GAME 0x00471630
RHElementActorHuman::RHElementActorHuman(unsigned long type, bool flag, RHHumanStatus *status)
    : RHElementActor(type, flag), m_1b8(std::allocator<RHSequenceElement *>()),
      m_status(status), m_1c8(0), m_1ca(0), m_1cc(0), m_1ce(0),
      m_20c(std::allocator<RHElementActorHuman *>()), m_bow(0), m_25c(0),
      m_260(std::allocator<RHHumanOpponent>()), m_496(0)
{
    m_254 = 0;
    m_43c.SetForce(4.0f, 12.0f);
    RHPositionInterface &position = RHActorField<RHPositionInterface>(m_50, 4);
    position.m_118 = position.m_11c = 4.0f;
    m_47c = 0;
    m_480 = 0;
    m_48a = 1;
    m_48c = 1.0f;
    m_490 = 0;
    m_492 = 0;
    RHActorField<int>(this, 0x1d0) = 0;
    RHActorField<int>(this, 0x1d4) = 0;
    RHActorField<short>(this, 0x1dc) = 0;
    RHActorField<int>(this, 0x1d8) = 0;
    RHActorField<short>(this, 0x1e4) = 0;
    RHActorField<int>(this, 0x1e0) = 3;
    m_497 = 0;
    m_28c = 0xb;
    m_290 = 0;
    ((RHSightObstacle *)&m_294)->FUN_005a3ec0();
    *(short *)((char *)this + 0x23c) = 0;
    m_23e = 0;
    m_23f = 0;
    for (unsigned i = 0; i < 9; ++i)
        m_240[i] = 0;
    m_498 = 0;
}

// SYNTHETIC: GAME 0x00471870
// RHElementActorHuman::`scalar deleting destructor'

// SYNTHETIC: GAME 0x004861d0
// ??_ERHElementActorHuman@@WBAE@AEPAXI@Z

// STUB: GAME 0x00471890
RHElementActorHuman::~RHElementActorHuman()
{
    ::operator delete(m_bow);
    if (m_25c)
        ::operator delete(m_25c);
}

// GLOBAL: GAME 0x00677554
float g_unk0x677554 = 60.0f;

inline bool RHHumanAtDestination(void *info)
{
    void *position = (char *)info + 4;
    return RHActorField<SBGeoPoint2D>(position, 0x20).FUN_005fc0e0(RHActorField<SBGeoPoint2D>(position, 0x3c));
}

// FUNCTION: GAME 0x00470160
char RHElementActorHuman::IsDead() const
{
    return GetLifePoints() <= 0;
}

// FUNCTION: GAME 0x00471a50
bool RHElementActorHuman::IsInMotion()
{
    void *info = RHActorField<void *>(this, 0x50);
    if (RHActorField<SBGeoPoint2D>(info, 0x48).FUN_005fc0e0(RHActorField<SBGeoPoint2D>(info, 0x24)) &&
        RHActorField<SBGeoPoint2D>(RHActorField<void *>(this, 0x50), 0x48).FUN_005fc0e0(SBGeoPoint2D(0, 0)) ||
        RHHumanAtDestination(RHActorField<void *>(this, 0x50)))
        return true;
    return false;
}

inline bool RHHumanPositionUnchanged(void *base)
{
    return RHActorField<float>(base, 0x0c) == RHActorField<float>(base, 0x28) &&
        RHActorField<float>(base, 0x10) == RHActorField<float>(base, 0x2c) &&
        RHActorField<float>(base, 0x14) == RHActorField<float>(base, 0x30);
}

// FUNCTION: GAME 0x00471b00
char RHElementActorHuman::FUN_004b9f40()
{
    if (m_1c8 > 0 && GetConcussionHealingSpeed() > 0)
    {
        short remaining = RHActorField<short>(this, 0x1ca);
        if (remaining == 0)
        {
            AddConcussionOfTheBrain(-1, 0);
            remaining = GetConcussionHealingSpeed();
        }
        else
            --remaining;
        RHActorField<unsigned short>(this, 0x1ca) = remaining;
    }
    FUN_00485d90();
    if (!RHElementActor::FUN_004b9f40())
        return false;
    FUN_0047ef70();
    if ((((RHActorField<unsigned>(this, 0x0c) & 31) ^ RHActorField<unsigned>(g_pEngine, 0x4a94)) & 63) == 0 &&
        m_260.count == 0 && RHHumanPositionUnchanged((char *)RHActorField<void *>(this, 0x50) + 4))
    {
        unsigned amount = (int)GetEndurance() / 10;
        unsigned short previous = RHActorField<unsigned short>(this, 0x1cc);
        RHActorField<unsigned short>(this, 0x1cc) = previous - (amount > previous ? previous : amount);
    }
    return true;
}

// FUNCTION: GAME 0x00471c00
void RHElementActorHuman::SetConcussionOfTheBrain(unsigned short amount, RHElement *source, bool force)
{
    if (RHActorField<unsigned char>(this, 0x496) && amount > RHActorField<unsigned short>(this, 0x1c8))
        return;
    if (RHActorField<char>(g_unk0x6c0b3c, 0x5a) && amount > RHActorField<unsigned short>(this, 0x1c8))
        return;
    unsigned short previous = RHActorField<unsigned short>(this, 0x1c8);
    RHActorField<unsigned short>(this, 0x1c8) = amount;
    if ((short)amount < 0)
        RHActorField<unsigned short>(this, 0x1c8) = 0;
    else if (amount > 0x12c)
        RHActorField<unsigned short>(this, 0x1c8) = 0x12c;
    struct Kind4 { unsigned value : 4; };
    struct Kind5 { unsigned value : 5; };
    void *info = RHActorField<void *>(this, 0x50);
    if (RHActorField<int>(info, 0x8c) == 0x12 || RHActorField<void *>(this, 0x254) ||
        (((Kind4 *)((char *)this + 4))->value == 4 &&
            RHActorField<unsigned char>((char *)this + 0x49c + RHActorField<int *>(this, 0x49c)[1], 0x1c4) &&
            previous >= 0x1e && !force))
    {
        if (RHActorField<unsigned short>(this, 0x1c8) < 0x1e)
            RHActorField<unsigned short>(this, 0x1c8) = 0x1e;
    }
    if (RHActorField<char>(this, 0x1ce))
    {
        if (RHActorField<unsigned short>(this, 0x1c8) < 0x1e)
        {
            if (RHActorField<void *>(this, 0x254) || RHActorField<int>(info, 0x8c) == 0x12)
                RHActorField<unsigned short>(this, 0x1c8) = 0x1e;
            else
            {
                RHActorField<char>(this, 0x1ce) = 0;
                if (((Kind4 *)((char *)this + 4))->value == 4)
                ((RHArtificialIntelligence *)((char *)this + 0x49c +
                        RHActorField<int *>(this, 0x49c)[1]))->DispatchWorldEvent(0xd);
                if (((Kind4 *)((char *)this + 4))->value == 0xc ||
                    (((Kind5 *)((char *)this + 4))->value == 0x14 &&
                        g_unk0x006c0754 && g_unk0x006c0788))
                {
                    RHMalignityActorCalls **first =
                        *(RHMalignityActorCalls ***)((char *)g_pEngine + 0x495c);
                    unsigned short count;
                    if (!first)
                        count = 0;
                    else
                        count =
                            (unsigned short)(*(RHMalignityActorCalls ***)((char *)g_pEngine + 0x4960) - first);
                    for (int index = 0; count > 0; ++index, --count)
                    {
                        if (((RHHumanVirtualCalls *)(*(RHMalignityActorCalls ***)((char *)g_pEngine + 0x495c))[index])->V130() !=
                            ((RHHumanVirtualCalls *)this)->V130())
                            (*(RHElementActorNPC ***)((char *)g_pEngine + 0x495c))[index]->FUN_0048e420(this);
                    }
                }
            }
        }
    }
    else if (RHActorField<unsigned short>(this, 0x1c8) >= 0x46)
    {
        RHActorField<char>(this, 0x1ce) = 1;
        FUN_0047ca50();
        RHUnk00613e90 point;
        g_unk0x6c10e8->AddTitbit(point, 0, (RHtitbitKind)1, (RHElement *)this, 0, 0, false, -1);
    }
    if (RHActorField<char>(this, 0x1ce) == 1 && RHActorField<unsigned short>(this, 0x1ca) == 0)
        m_1ca = GetConcussionHealingSpeed();
}

// FUNCTION: GAME 0x00471e50
void RHElementActorHuman::AddConcussionOfTheBrain(short amount, RHElement *source)
{
    if (!RHActorField<unsigned char>(this, 0x496))
    {
        if (amount > 0)
            SetConcussionOfTheBrain(GetNewConcussionValue(amount), source, false);
        else
        {
            unsigned short current = RHActorField<unsigned short>(this, 0x1c8);
            if (current >= -amount)
                SetConcussionOfTheBrain(current + amount, source, false);
            else
                SetConcussionOfTheBrain(0, source, false);
        }
    }
}

// FUNCTION: GAME 0x00471ed0
unsigned short RHElementActorHuman::GetNewConcussionValue(unsigned short amount) const
{
    unsigned short value = RHActorField<unsigned short>((void *)this, 0x1c8);
    if ((unsigned short)((RHHumanVirtualCalls *)this)->V0cc())
        value += amount * 100 / (short)((RHHumanVirtualCalls *)this)->V0cc();
    return value;
}

// FUNCTION: GAME 0x00471f20
int RHElementActorHuman::DeterminePriority(RHSequenceElement *element)
{
    int kind = *(int *)((char *)element + 0x5c);
    if (kind == 0xb)
    {
        switch (*(int *)((char *)element + 0x10))
        {
        case 0x21: case 0x22: case 0x23: case 0x24:
        case 0x45: case 0x4b: case 0x55: case 0x56:
        case 0x6a: case 0x6b: case 0xb0: case 0xb2:
            return 8;
        case 0x37: case 0x38: case 0x39: case 0x3a: case 0x46:
            return 9;
        case 0x34: case 0x35: case 0x36: case 0x3b: case 0x3c:
        case 0x3d: case 0x3e: case 0x3f: case 0x40: case 0x41:
        case 0x42: case 0x43:
            return 7;
        case 0x26: case 0x27: case 0x28: case 0x29: case 0x2a:
        case 0x2b: case 0x2c: case 0x44:
            return 5;
        case 0x1d: case 0x1f: case 0x20: case 0x32: case 0x33: case 0x6c:
            return 1;
        case 0x4a:
            return 2;
        case 0xa1:
            if (((RHHumanVirtualCalls *)this)->V048())
                return 2;
            if (*(unsigned char *)((char *)this + 0x1ce))
                return 3;
        }
        return RHElementActor::DeterminePriority(element);
    }
    return kind;
}

// FUNCTION: GAME 0x00474890
void RHElementActorHuman::DetermineMovementAnimation(RHSequenceElementMovement *value)
{
    if (RHActorField<int>(value, 0x3c) == 1 &&
        RHActorField<int>(value, 0x40) >= 7 && RHActorField<int>(value, 0x40) <= 11)
    {
        switch (RHActorField<int>(value, 0x94))
        {
        case 10:
            RHActorField<int>(value, 0x94) = 0x130;
            break;
        case 6: case 187:
            RHActorField<int>(value, 0x94) = 0x12f;
            break;
        }
    }
    else
        RHElementActor::DetermineMovementAnimation(value);
}

// FUNCTION: GAME 0x004748f0
void RHElementActorHuman::TranslateArrowDamage(RHSequenceElementDamage *damage)
{
    RHActorTranslationSequenceCalls *sequence = reinterpret_cast<RHActorTranslationSequenceCalls *>(damage);
    SayOuch();
    RHOrder *order = new RHOrder;
    int standing;
    int knocked;
    switch (RHActorField<int>(RHActorField<void *>(this, 0x50), 0x8c))
    {
    case 1: case 6: case 8: case 11: case 14: case 15:
    case 19: case 21: case 23: case 24:
        switch (RHActorField<unsigned>(this, 0x144))
        {
        case 0: case 1: case 2: case 3: case 12: case 13: case 14: case 16: case 17:
            standing = 0x28;
            knocked = 0x29;
            break;
        case 7: case 8: case 9: case 10: case 11: case 15:
            standing = 0x68;
            knocked = 0x69;
            break;
        case 4: case 5: case 6:
            standing = 0x6f;
            knocked = 0x70;
            break;
        default:
            standing = 0x28;
            knocked = 0x29;
            break;
        }
        break;
    case 10: case 20: case 22:
        standing = 0x2a;
        knocked = 0x2b;
        break;
    case 3: case 7: case 9: case 16: case 17: case 18:
        if (((RHHumanVirtualCalls *)this)->V048() && !((RHHumanVirtualCalls *)this)->V0f4())
            ((RHHumanVirtualCalls *)this)->V044(12);
    case 12: case 13:
        if (((RHHumanVirtualCalls *)this)->V0f4() && ((RHHumanVirtualCalls *)this)->V048())
            knocked = 0x29;
        else
        {
            sequence->SetState(0, true);
            return;
        }
        break;
    case 4: case 5:
        TranslateLadderWallFall(damage);
        return;
    default:
        return;
    }
    if (((RHHumanVirtualCalls *)this)->V048())
        order->m_24 = knocked;
    else
        order->m_24 = standing;
    order->m_2a = 0;
    sequence->FUN_00585970(order);
    TranslateRoll(damage);
}

// FUNCTION: GAME 0x00474ad0
void RHElementActorHuman::TranslateDamage(RHSequenceElementDamage *damage)
{
    RHActorTranslationSequenceCalls *sequence = reinterpret_cast<RHActorTranslationSequenceCalls *>(damage);
    SayOuch();
    int concussed;
    int dead;
    int standing;
    switch (RHActorField<int>(RHActorField<void *>(this, 0x50), 0x8c))
    {
    case 1: case 6: case 8: case 11: case 14: case 15:
    case 19: case 21: case 23: case 24:
        switch (RHActorField<unsigned>(this, 0x144))
        {
        case 0: case 1: case 2: case 3: case 12: case 13: case 14: case 16: case 17:
            concussed = 0x2c; dead = 0x29; standing = 0x2c; break;
        case 7: case 8: case 9: case 10: case 11: case 15:
            concussed = 0x6b; dead = 0x69; standing = 0x66; break;
        case 4: case 5: case 6:
            concussed = 0x72; dead = 0x70; standing = concussed; break;
        default:
            return;
        }
        break;
    case 10: case 20: case 22:
        concussed = 0x2e; dead = 0x2b; standing = concussed; break;
    case 3: case 7: case 9: case 16: case 17: case 18:
        if (((RHHumanVirtualCalls *)this)->V048() && !((RHHumanVirtualCalls *)this)->V0f4())
            ((RHHumanVirtualCalls *)this)->V044(12);
    case 12: case 13:
        if (((RHHumanVirtualCalls *)this)->V0f4() && ((RHHumanVirtualCalls *)this)->V048())
            dead = 0x29;
        else
        {
            sequence->SetState(0, true);
            return;
        }
        break;
    case 4: case 5:
        TranslateLadderWallFall(damage);
        return;
    default:
        concussed = 0x2c; dead = 0x29; standing = concussed;
    }
    RHOrder *order;
    if (((RHHumanVirtualCalls *)this)->V048())
    {
        FUN_0047ca50();
        order = new RHOrder;
        order->m_24 = dead;
    }
    else if (!RHActorField<char>(this, 0x1ce))
    {
        order = new RHOrder;
        order->m_24 = standing;
    }
    else
    {
        FUN_0047ca50();
        order = new RHOrder;
        order->m_24 = concussed;
    }
    order->m_2a = 0;
    sequence->FUN_00585970(order);
    if (damage->m_10 != 0x2c)
        TranslateRoll(damage);
}

inline SBGeoPoint2D &RHHumanDoorPoint(void *area)
{
    return RHActorField<SBGeoPoint2D>(RHActorField<void *>(area, 0x100), 0x18);
}

inline RHUnk0057d490 *RHHumanDoorArea(void *area)
{
    return RHActorField<RHUnk0057d490 *>(RHActorField<void *>(area, 0x100), 0xc);
}

// FUNCTION: GAME 0x004752d0
void RHElementActorHuman::TranslateLadderWallFall(RHSequenceElement *element)
{
    RHActorTranslationSequenceCalls *sequence = reinterpret_cast<RHActorTranslationSequenceCalls *>(element);
    SayOuch();
    void *area = RHActorField<void *>(RHActorField<void *>(this, 0x50), 0xe0);
    RHActorTranslationSequenceCalls *previous = RHActorField<RHActorTranslationSequenceCalls *>(sequence, 0x50);
    if (previous)
        previous->SetState(6, true);
    SBGeoPoint2D point(RHHumanDoorPoint(area));
    void *projection = RHHumanDoorArea(area)->FUN_0057d800(point);
    RHUnk00613e90 position;
    position.x = point.m_x;
    if (projection)
    {
        position.z = (point.m_x * RHActorField<float>(projection, 0xf4) +
            point.m_y * RHActorField<float>(projection, 0xf8) + RHActorField<float>(projection, 0xfc)) /
            (1.0f - RHActorField<float>(projection, 0xf8));
        position.y = point.m_y + position.z;
    }
    else
    {
        position.z = 0;
        position.y = point.m_y;
    }
    RHOrder *order = new RHOrder;
    order->m_24 = 0x12c;
    order->m_2a = 0;
    RHActorField<RHUnk00613e90>(order, 8) = position;
    sequence->FUN_00585970(order);
    ((RHActorAreaCalls *)area)->FUN_0057dfc0((RHElementActor *)this, false);
    ((RHActorAreaCalls *)area)->FUN_0057df20((RHElementActor *)this, false);
}

// FUNCTION: GAME 0x00475430
void RHElementActorHuman::GetTransitionFlags(RHSequenceElement *element, unsigned long &first, unsigned long &second, unsigned long &third)
{
    switch (*(int *)((char *)element + 0x10))
    {
    case 0xa0: case 0xa1:
        first = 0x1dff9; third = 4; break;
    case 0x1d: case 0x1f:
        first = 0x10099; second = 0x40001; third = 0x80; break;
    case 0x20:
        first = 0x89; second = 0x40001; break;
    case 0x21:
        first = 0x99; second = 0x40001; third = 0x10; break;
    case 0x22:
        first = 0x99; second = 0x40001; third = 8; break;
    case 0x24:
        first = 0x10089; second = 1; third = 8; break;
    case 0x23: case 0xb2:
        first = 0x10099; second = 0x44001; third = 8; break;
    case 0x34: case 0x35: case 0x37: case 0x38: case 0x39: case 0x3a:
    case 0x3b: case 0x3c: case 0x3d: case 0x3e: case 0x3f: case 0x40:
    case 0x41: case 0x42: case 0x43: case 0x44: case 0x46:
        first = 0x8a1; second = 1; third = 0x20; break;
    case 0x33: case 0x45:
        first = 0xa1; second = 1; third = 0x20; break;
    case 0x36:
        first = 0xe1; second = 1; third = 0x40; break;
    case 0x55:
        first = 0x81; second = 0x41; break;
    case 0x4b:
        first = 0x81; second = 1; break;
    case 0x56:
        first = 0x81; second = 1; break;
    case 0x6a:
        first = 0x281; second = 1; break;
    case 0xb0:
        first = 0x87; second = 1; break;
    case 0x6b:
        first = 0x281; second = 1; break;
    case 0x6c:
        first = 0x681; second = 1; third = 0x100; break;
    case 0x26: case 0x27: case 0x28: case 0x29: case 0x2a: case 0x2b:
    case 0x2c: case 0x47: case 0x4a:
        break;
    default:
        RHElementActor::GetTransitionFlags(element, first, second, third);
    }
}

// FUNCTION: GAME 0x00475750
bool RHElementActorHuman::MakePostureTransition(unsigned long flags, RHSequenceElement *element)
{
    RHActorTranslationSequenceCalls *sequence = reinterpret_cast<RHActorTranslationSequenceCalls *>(element);
    if (RHActorField<int>(RHActorField<void *>(this, 0x50), 0x8c) != 24)
        return RHElementActor::MakePostureTransition(flags, element);
    if ((flags & 1) && !(flags & 0x20000))
    {
        RHOrder *order = new RHOrder;
        order->m_24 = 0x10d;
        order->m_2a = 0;
        sequence->FUN_00585970(order);
        RHActorField<int>(sequence, 0x3c) = 1;
    }
    return true;
}

#include "RHSoldierHumanCalls.h"

static inline bool RHHumanStandingTransition(RHElementActorHuman *actor, unsigned char flags, RHSoldierTransition *element)
{
    if ((flags & 1) && !(flags & 0x10))
    {
        ((RHHumanVirtualCalls *)actor)->V078(element, 0x21);
        if (!(flags & 8))
        {
            ((RHHumanVirtualCalls *)actor)->V078(element, 0x20);
            element->m_40 = 0;
            return true;
        }
        element->m_40 = 4;
    }
    return true;
}

// FUNCTION: GAME 0x00475970
bool RHElementActorHuman::MakeActionTransition(unsigned long flags, RHSequenceElement *value)
{
    RHSoldierTransition *element = (RHSoldierTransition *)value;
    switch (*(int *)((char *)this + 0x144))
    {
    case 4:
        if ((flags & 1) && !(flags & 8))
        {
            ((RHHumanVirtualCalls *)this)->V078(element, 0x20);
            element->m_40 = 0;
        }
        break;
    case 5:
        return RHHumanStandingTransition(this, (unsigned char)flags, element);
    case 7: case 8: case 9:
        if (!(flags & 1) || (flags & 0x20))
            break;
        ((RHHumanVirtualCalls *)this)->V078(element, 0x33);
        element->m_40 = 0;
        break;
    case 10:
        if (!(flags & 0x40))
        {
            ((RHHumanVirtualCalls *)this)->V078(element, 0x36);
            element->m_40 = 7;
        }
        break;
    case 11:
        break;
    case 12: case 13: case 14:
        if (!(flags & 1) || (flags & 0x200))
            break;
        ((RHHumanVirtualCalls *)this)->V078(element, 0x6b);
        element->m_40 = 0;
        break;
    case 15:
        if ((flags & 1) && !(flags & 0x800))
        {
            ((RHHumanVirtualCalls *)this)->V078(element, 0x8b);
            element->m_40 = 0;
        }
        break;
    case 16:
        if (!(flags & 1) || (flags & 0x1000))
            break;
        ((RHHumanVirtualCalls *)this)->V078(element, 0x8e);
        element->m_40 = 0;
        break;
    default:
        return RHElementActor::MakeActionTransition(flags, value);
    }
    return true;
}

// FUNCTION: GAME 0x00475b00
bool RHElementActorHuman::MakeFinalActionTransition(unsigned long flags, RHSequenceElement *value)
{
    if (flags & 8)
    {
        switch (RHActorField<unsigned>(value, 0x40))
        {
        case 0:
            ((RHHumanVirtualCalls *)this)->V078(value, 29);
        case 4:
            RHActorField<unsigned>(value, 0x40) = 4;
            break;
        case 5:
            RHActorField<unsigned>(value, 0x40) = 5;
            break;
        case 6:
            RHActorField<unsigned>(value, 0x40) = 6;
            break;
        }
        return true;
    }
    if (flags & 16)
    {
        switch (RHActorField<unsigned>(value, 0x40))
        {
        case 0:
            ((RHHumanVirtualCalls *)this)->V078(value, 29);
        case 4:
            ((RHHumanVirtualCalls *)this)->V078(value, 34);
            break;
        case 6:
            ((RHHumanVirtualCalls *)this)->V078(value, 34);
            break;
        }
        RHActorField<unsigned>(value, 0x40) = 5;
        return true;
    }
    if (flags & 128)
        return true;
    return RHElementActor::MakeFinalActionTransition(flags, value);
}

struct RHHumanHeading
{
    char m_00[0xd8];
    unsigned m_heading : 4;
};


// FUNCTION: GAME 0x00479320
void RHElementActorHuman::FUN_00479320(RHUnk00613e90 &point)
{
    point = RHActorField<RHUnk00613e90>(RHActorField<void *>(this, 0x50), 0x10);
    switch (RHActorField<int>(RHActorField<void *>(this, 0x50), 0x8c))
    {
    case 1: case 4: case 5: case 6: case 9: case 11: case 14: case 15:
    case 19: case 21: case 23: case 24:
    {
        bool alternate = ((RHHumanVirtualCalls *)this)->V0f4();
        float height = point.z;
        if (alternate)
            height += 30.0f;
        else
            height += 25.0f;
        point.z = height;
        break;
    }
    case 16:
    {
        float height = point.z;
        height += 65.0f;
        point.z = height;
        break;
    }
    case 7:
    {
        float height = point.z;
        height += 55.0f;
        point.z = height;
        break;
    }
    case 8: case 10: case 20: case 22:
    {
        float height = point.z;
        height += 10.0f;
        point.z = height;
        break;
    }
    case 3: case 12: case 13: case 17: case 18:
    {
        float height = point.z;
        height += 5.0f;
        point.z = height;
        break;
    }
    }
}

// FUNCTION: GAME 0x00479430
void RHElementActorHuman::FUN_00479430(RHUnk00613e90 &point, float height)
{
    SBGeoPoint2D projected;
    {
        void *sprite = RHActorField<void *>(this, 0x50);
        const SBGeoVector2D &offset = SBGeoVector2D(*(SBGeoVector2D *)((RHUnk005b5e00 *)sprite)->Unk005bdd30(
            RHActorField<unsigned short>(sprite, 0x184)));
        projected = RHActorField<SBGeoPoint2D>(RHActorField<void *>(this, 0x50), 0x1c).Unk005fc190(offset);
    }
    float base = RHActorField<float>(RHActorField<void *>(this, 0x50), 0x18);
    point.x = projected.m_x;
    float y = base;
    y += projected.m_y;
    point.y = y;
    if (height >= 0.0f)
        point.z = base + height;
    else
    {
        switch (RHActorField<int>(RHActorField<void *>(this, 0x50), 0x8c))
        {
        case 1: case 4: case 5: case 6: case 9: case 11: case 14: case 15:
        case 21: case 23: case 24:
        {
            bool alternate = ((RHHumanVirtualCalls *)this)->V0f4();
            float z = base;
            if (alternate)
                z += 45.0f;
            else
                z += 25.0f;
            point.z = z;
            break;
        }
        case 19:
        {
            float z = base;
            z += 25.0f;
            point.z = z;
            break;
        }
        case 16:
        {
            float z = base;
            z += 65.0f;
            point.z = z;
            break;
        }
        case 7:
        {
            float z = point.z;
            z += 55.0f;
            point.z = z;
            break;
        }
        case 8: case 10: case 20: case 22:
        {
            float z = base;
            z += 10.0f;
            point.z = z;
            break;
        }
        case 3: case 12: case 13: case 17: case 18:
        {
            float z = base;
            z += 5.0f;
            point.z = z;
            break;
        }
        }
    }
}

SBGeoVector2D FUN_005fc580(const SBGeoVector2D &point, float factor);

// FUNCTION: GAME 0x00479770
void RHElementActorHuman::FUN_00479770(RHUnk00613e90 &point, short index, int animation, int posture)
{
    SBGeoPoint2D projected;
    {
        void *sprite = RHActorField<void *>(this, 0x50);
        void *resource = ((RHUnk005b5e00 *)sprite)->Unk();
        const SBGeoVector2D &offset = SBGeoVector2D(*(SBGeoVector2D *)((RHUnk005b5e00 *)sprite)->Unk005bdd30(
            RHActorField<short *>(resource, 4)[animation] + index));
        projected = RHActorField<SBGeoPoint2D>(RHActorField<void *>(this, 0x50), 0x1c).Unk005fc190(offset);
    }
    float base = RHActorField<float>(RHActorField<void *>(this, 0x50), 0x18);
    point.x = projected.m_x;
    float y = base;
    y += projected.m_y;
    point.y = y;
    switch (posture)
    {
    case 1: case 4: case 5: case 6: case 9: case 11: case 14: case 15:
    case 21: case 23: case 24:
    {
        bool alternate = ((RHHumanVirtualCalls *)this)->V0f4();
        float z = base;
        if (alternate)
            z += 40.0f;
        else
            z += 25.0f;
        point.z = z;
        break;
    }
    case 19:
    {
        float z = base;
        z += 25.0f;
        point.z = z;
        break;
    }
    case 16:
    {
        float z = base;
        z += 65.0f;
        point.z = z;
        break;
    }
    case 7:
    {
        float z = point.z;
        z += 55.0f;
        point.z = z;
        break;
    }
    case 8: case 10: case 20: case 22:
    {
        float z = base;
        z += 10.0f;
        point.z = z;
        break;
    }
    case 3: case 12: case 13: case 17: case 18:
    {
        float z = base;
        z += 5.0f;
        point.z = z;
        break;
    }
    }
}

// FUNCTION: GAME 0x00478960
void RHElementActorHuman::FUN_004621d0(RHUnk00613e90 &point) const
{
    point = m_50->m_c;
    switch (m_50->m_88)
    {
    case 1: case 4: case 5: case 6: case 9: case 11: case 14: case 15: case 21: case 23: case 24:
        if (IsRider())
        {
            float height = point.z;
            point.z = height + g_unk0x677554;
        }
        else
            point.z += 45.0f;
        break;
    case 19:
    {
        SBGeoVector2D offset = FUN_005fc580(FUN_004135b0(), 40.0f);
        point.x += offset.m_x;
        point.y += offset.m_y;
        point.z += 45.0f;
        break;
    }
    case 16:
        point.z += 85.0f;
        break;
    case 7: case 8: case 10: case 20: case 22:
        point.z += 25.0f;
        break;
    case 3: case 12: case 13: case 17: case 18:
        point.z += 2.0f;
        break;
    }
}

static inline void RHHumanPostureOffset(RHUnk00613e90 &point, void *info)
{
    short direction = RHActorField<short>(info, 0xd8);
    if (RHActorField<unsigned char>(info, 0xc0))
    {
        point.x += g_unk0x006ae494[direction] * 0.5f;
        point.y += g_unk0x006ae4d4[direction] * 0.5f;
        point.z += 5.0f;
        return;
    }
    point.x += g_unk0x006ae494[direction];
    point.y += g_unk0x006ae4d4[direction];
    point.z += 5.0f;
}

// FUNCTION: GAME 0x00478c20
void RHElementActor::FUN_00478c20(RHUnk00613e90 &point, int posture)
{
    point = RHActorField<RHUnk00613e90>(RHActorField<void *>(this, 0x50), 0x10);
    if (!posture)
        posture = RHActorField<int>(RHActorField<void *>(this, 0x50), 0x8c);
    switch (posture)
    {
    case 1: case 4: case 5: case 6: case 9: case 11: case 14: case 15: case 21: case 23: case 24:
        if (((RHHumanVirtualCalls *)this)->V0f4())
        {
            float height = point.z;
            point.z = height + g_unk0x677554;
            return;
        }
        point.z += 45.0f;
        return;
    case 16:
        point.z += 85.0f;
        return;
    case 8: case 10: case 20: case 22:
        point.z += 25.0f;
        return;
    case 3: case 12: case 13: case 17: case 18:
    {
        RHHumanPostureOffset(point, RHActorField<void *>(this, 0x50));
        return;
    }
    case 19:
    {
        SBGeoVector2D offset = FUN_005fc580(FUN_004135b0(), 40.0f);
        point.x += offset.m_x;
        point.y += offset.m_y;
        point.z += 45.0f;
        break;
    }
    }
}

// STUB: GAME 0x004795f0
void RHElementActorHuman::ComputeBowPoint(RHUnk00613e90 &point, int type, short direction)
{
    void *sprite = RHActorField<void *>(this, 0x50);
    float height = RHActorField<float>(sprite, 0x18);
    int animation;
    switch (type)
    {
    case 0:
        animation = 0x5d;
        break;
    case 1:
        animation = 0x5e;
        break;
    case 2:
        animation = 0xed;
        break;
    }
    if (direction == -1)
        direction = RHActorField<short>(sprite, 0xd8);
    SBGeoPoint2D projected = RHActorField<SBGeoPoint2D>(RHActorField<void *>(this, 0x50), 0x1c).Unk005fc190(
        SBGeoVector2D(*((RHUnk005b5e00 *)sprite)->Unk005bdd30(
            (*static_cast<const std::vector<unsigned short> *>(((RHUnk005b5e00 *)sprite)->Unk()))[animation] + direction)));
    point.x = projected.m_x;
    float y = height;
    y += projected.m_y;
    point.y = y;
    point.z = height;
    switch (type)
    {
    case 0:
        point.z += 40.0f;
        break;
    case 1:
        point.z += 50.0f;
        break;
    case 2:
    {
        SBGeoVector2D forward = FUN_005fc580(FUN_004135b0(), 20.0f);
        point.x += forward.m_x;
        point.y += forward.m_y;
        point.z += 40.0f;
        break;
    }
    }
}

// FUNCTION: GAME 0x00478ae0
void RHElementActor::FUN_00478ae0(RHUnk00613e90 &point)
{
    point = RHActorField<RHUnk00613e90>(RHActorField<void *>(this, 0x50), 0x10);
    void *info = RHActorField<void *>(this, 0x50);
    switch (RHActorField<int>(info, 0x8c))
    {
    case 1: case 4: case 5: case 6: case 9: case 11: case 14: case 15: case 19: case 21: case 23: case 24:
    {
        if (((RHHumanVirtualCalls *)this)->V0f4())
        {
            float height = point.z;
            point.z = height + 5.0f;
        }
        else
        {
            float height = point.z;
            point.z = height + 5.0f;
        }
        break;
    }
    case 7: case 16:
    {
        float height = point.z;
        point.z = height + 45.0f;
        break;
    }
    case 3: case 12: case 13: case 17: case 18:
    {
        short direction = RHActorField<short>(info, 0xd8);
        if (RHActorField<unsigned char>(info, 0xc0))
        {
            float x = g_unk0x006ae494[direction];
            point.x -= x * 0.5f;
            float y = g_unk0x006ae4d4[direction];
            point.y -= y * 0.5f;
            float height = point.z;
            point.z = height + 5.0f;
            break;
        }
        point.x -= g_unk0x006ae494[direction];
        point.y -= g_unk0x006ae4d4[direction];
    }
    case 8: case 10: case 20: case 22:
    {
        float height = point.z;
        point.z = height + 5.0f;
    }
    }
}

// Native keeps distinct temporary slots with one shared destructor tail; VC6 does not.
// STUB: GAME 0x00478e50
void RHElementActor::FUN_00478e50(RHUnk00613e90 &point)
{
    SBGeoPoint2D position;
    SBGeoVector2D offset;
    if (((RHHumanVirtualCalls *)this)->V0f4())
    {
        SBGeoVector2D forward = FUN_005fc580(FUN_004135b0(), 10.0f);
        point = RHElement::m_50->m_c;
        point.x -= forward.m_x;
        point.y -= forward.m_y;
        point.z += 65.0f;
        return;
    }
    switch (RHElement::m_50->m_88)
    {
    case 3: case 17: case 18:
    {
        position = RHElement::m_50->m_18.Unk005fc190(
            SBGeoVector2D(*((RHUnk005b5e00 *)RHElement::m_50)->Unk005bdd30(RHElement::m_50->m_184)));
        float height = RHElement::m_50->m_c.z + 5.0f;
        RHPositionInterface::SetVector(point, position.m_x, position.m_y + height, height);
        break;
    }
    case 12:
    {
        offset = FUN_004135b0();
        position = RHElement::m_50->m_20.Unk005fc190(FUN_005fc580(offset, 30.0f));
        float height = RHElement::m_50->m_c.z + 5.0f;
        RHPositionInterface::SetVector(point, position.m_x, position.m_y + height, height);
        break;
    }
    case 13:
    {
        offset = FUN_004135b0();
        position = RHElement::m_50->m_20.FUN_005fc200(FUN_005fc580(offset, 30.0f));
        float height = RHElement::m_50->m_c.z + 5.0f;
        RHPositionInterface::SetVector(point, position.m_x, position.m_y + height, height);
        break;
    }
    case 7:
    {
        short direction = RHElement::m_50->m_d4;
        point = RHElement::m_50->m_c;
        switch (m_134 == 0 ? 0x11b : m_134->m_24)
        {
        case 0x77:
        case 0x79:
            direction = (direction - 8) & 15;
        }
        point.x += g_unk0x006ae494[direction] * 0.5f;
        point.y += g_unk0x006ae4d4[direction] * 0.5f;
        point.z += 32.0f;
        break;
    }
    case 19:
    {
        offset = FUN_004135b0();
        position = RHElement::m_50->m_20.Unk005fc190(FUN_005fc580(offset, 10.0f));
        float height = RHElement::m_50->m_c.z;
        RHPositionInterface::SetVector(point, position.m_x, height + position.m_y, height + 45.0f);
        break;
    }
    default:
        FUN_00478c20(point, 0);
    }
}

// FUNCTION: GAME 0x00479920
void RHElementActorHuman::FUN_00479920(RHElementActorHuman *actor)
{
    if (actor)
    {
        m_254 = actor;
        RHActorField<char>(this, 0x110) = 0;
        return;
    }
    if (m_254)
    {
        RHActorField<unsigned short>(RHActorField<void *>(this, 0x50), 0xda) =
            RHActorField<RHHumanHeading *>(m_254, 0x50)->m_heading;
        m_254 = 0;
    }
}

#include "RHEngineSerializationCalls.h"

class RHElementNet
{
public:
    void FUN_004b1270();
};

class RHHumanTypeView
{
public:
    unsigned Type() const { return RHActorField<volatile unsigned>((void *)this, 4) & 15; }
};

// FUNCTION: GAME 0x00479970
void RHElementActorHuman::SendCondolationCard(RHSequenceElement *element)
{
    if (element->m_10 == 0x54)
    {
        void *value = RHActorField<void *>(element, 0x64);
        if (RHActorField<int>(value, 0xb0) == 9 && RHActorField<char>(value, 0x12))
        {
            g_pEngine->RemoveElement((RHElement *)value, false, true);
            ((RHElementNet *)value)->FUN_004b1270();
            if (((RHHumanTypeView *)this)->Type() == 12)
                IncreaseAmmoAmount((RHaction)17, 1);
        }
    }
    RHElementActor::SendCondolationCard(element);
}

// FUNCTION: GAME 0x0047a870
void RHElementActorHuman::PostProcessPath(RHSequenceElementMovement *movement)
{
    RHElementActor::PostProcessPath(movement);
}

// FUNCTION: GAME 0x0047a880
void RHElementActorHuman::ExecuteImmediately(RHSequenceElement *element)
{
    RHElementActor::ExecuteImmediately(element);
}

// FUNCTION: GAME 0x0047a890
float RHElementActorHuman::GetAverageSpeed() const
{
    float value = ((RHSprite *)(*(void **)((char *)this + 0x50)))->FUN_005bdcb0();
    return value;
}
// FUNCTION: GAME 0x0047ac60
unsigned char RHElementActorHuman::FUN_0047ac60()
{
    void *value = *(void **)((char *)this + 0x134);
    if (value == 0)
        goto done;
    switch (*(int *)((char *)value + 0x24))
    {
    case 0x30:
    case 0x6c:
    case 0x73:
        return 1;
    }
done:
    return 0;
}

// FUNCTION: GAME 0x0047a8a0
void RHElementActorHuman::FUN_0047a8a0()
{
    unsigned &remaining = *(unsigned *)((char *)this + 0x480);
    unsigned &duration = *(unsigned *)((char *)this + 0x484);
    unsigned short &frame = *(unsigned short *)((char *)this + 0x488);
    unsigned char &completed = *(unsigned char *)((char *)this + 0x48a);
    float &progress = *(float *)((char *)this + 0x48c);

    if (remaining > 0)
    {
        --remaining;
        if (remaining > 0)
        {
            if (completed)
                frame = (unsigned short)((int)((float)remaining * g_unk0x677554 / (float)duration) + 0x28);
            else
                frame = (unsigned short)((int)(((float)duration - (float)remaining) * g_unk0x677554 / (float)duration) + 0x28);
        }
        else
        {
            completed = 1;
            progress = 1.0f;
        }
    }
}

// FUNCTION: GAME 0x0047ab00
void RHElementActorHuman::FUN_0047ab00(int first, int second)
{
    *(RHUnkHumanPlacementA **)((char *)this + 0x25c) = new RHUnkHumanPlacementA(first);

    if (second != -1)
    {
        *(RHUnkHumanPlacementB **)((char *)this + 0x258) = new RHUnkHumanPlacementB(second);
    }
}

struct RHHumanPositionRangeArray
{
    unsigned allocator;
    RHUnkHumanPositionRange **first;
    RHUnkHumanPositionRange **last;
    unsigned Size() const
    {
        if (!first)
            return 0;
        return last - first;
    }
    RHUnkHumanPositionRange *At(unsigned short index) { return first[index]; }
};

// FUNCTION: GAME 0x0047aba0
void RHElementActorHuman::FUN_0047aba0()
{
    if (*(unsigned char *)((char *)this + 0x110) != 0)
        return;

    RHHumanPositionRangeArray &ranges = RHActorField<RHHumanPositionRangeArray>(g_unk0x6c0a9c, 0x4080);
    RHUnk00571160Position position;
    ((RHPositionInterface *)(*(char **)((char *)this + 0x50) + 4))->GetPosition(position);
    unsigned short count = (unsigned short)ranges.Size();
    for (unsigned short index = 0; index < count; ++index)
    {
        RHUnkHumanPositionRange *entry = ranges.At(index);
        if (*(int *)((char *)entry + 4) == 1 &&
            entry->FUN_0051afe0(position))
        {
            *(unsigned char *)((char *)this + 0x110) = 1;
            return;
        }
    }

    *(unsigned char *)((char *)this + 0x110) = 0;
}

// FUNCTION: GAME 0x0047a960
void RHElementActorHuman::FUN_0047a960(const SBGeoBoundingBox2D &view, float scale, char force)
{
    if (m_480 == 0 && force == 0)
        return;

    SBGeoVector2D vector;
    SBGeoBoundingBox2D source;
    SBGeoBoundingBox2D destination;
    RHspriteRenderingInfo info;
    info.m_surface = *(unsigned long *)((char *)this + 0x54);
    info.m_05 = 0;
    info.m_masks = 1;
    info.m_flags = 4;
    info.m_color = *(unsigned short *)((char *)this + 0x98);

    ((RHSprite *)RHActorField<void *>(this, 0x50))->CreateTargetSprite(info);
    ((SBDrawManager *)*(void **)((char *)this + 0x60))->FUN_005e61e0(
        *(unsigned long *)((char *)this + 0x58), 0,
        ((SBDrawManager *)*(void **)((char *)this + 0x60))->FUN_005e5f60(
            *(unsigned long *)((char *)this + 0x58)), 0);
    ((RHSprite *)RHActorField<void *>(this, 0x50))->FUN_005bb850(
        *(unsigned long *)((char *)this + 0x58),
        *(unsigned short *)((char *)this + 0x94 + *(unsigned *)((char *)this + 0xa0) * 2),
        (unsigned long)*(unsigned short *)((char *)this + 0xa4), vector, 1);
    if (((RHSprite *)RHActorField<void *>(this, 0x50))->FUN_005ba6c0(
            view, scale, source, destination, vector))
    {
        if (force)
            ((SBDrawManager *)*(void **)((char *)this + 0x60))->BlitAlphaConstant(
                *(unsigned long *)((char *)this + 0x58), &source, 0, &destination, 100, 1);
        else
            ((SBDrawManager *)*(void **)((char *)this + 0x60))->BlitAlphaConstant(
                *(unsigned long *)((char *)this + 0x58), &source, 0, &destination,
                *(unsigned short *)((char *)this + 0x488), 1);
    }
}

// STUB: GAME 0x0047ac90
bool RHElementActorHuman::CheckSequenceElementValidity(RHSequenceElement *element, bool checkRange)
{
    RHUnk00585ea0 *interaction = reinterpret_cast<RHUnk00585ea0 *>(element);
    switch (element->m_10)
    {
    case 0x4b:
    {
        RHElement *target = static_cast<RHElement *>(interaction->m_64);
        SBGeoVector2D delta(m_50->m_20, target->m_50->m_20);
        if (checkRange)
        {
            float reach = RHActorInteractionDistance(m_50, 0xbd);
            if (delta.Unk005fc6a0(1.0f) > reach + 20.0f)
                return false;
        }
        return true;
    }
    case 0x56:
    case 0x73:
    {
        RHElementActorHuman *target = static_cast<RHElementActorHuman *>(interaction->m_64);
        if (m_elementType == 12 &&
            (reinterpret_cast<RHArtificialIntelligenceActorCalls *>(this)->Unk00485e60() ||
             target->RHElement::m_08 || target->DetectionCamp() != 1 || target->IsVIP() || target->IsRider() ||
             target->FUN_004860b0() || (element->m_10 != 0x56 && target->m_kind5 == 4)))
            return false;
        return !checkRange || SBGeoVector2D(m_50->m_20, target->m_50->m_20).Unk005fc6d0(1.0f) <= 1600.0f;
    }
    case 0x32:
    {
        RHElementActorHuman *target = reinterpret_cast<RHElementActorHuman *>(element->Unk00587160(0x21));
        if (m_elementType == 12 && target->RHElement::m_08)
            return false;
        if (target->IsRider() && target->m_144 == 3)
            return false;
        if (m_kind5 == 20 && IsVIP() && !static_cast<RHElementActorPC *>(target)->IsRobin())
            return false;
        return target->m_kind5 != 20 || !target->IsVIP() || static_cast<RHElementActorPC *>(this)->IsRobin();
    }
    case 0x23:
    case 0xb2:
    {
        RHSector *area = static_cast<RHSector *>(m_50->m_dc);
        if ((area->m_30 & 0x2000) || ((area->m_30 & 0x200) && static_cast<RHSectorLift *>(area)->m_f0 != 1))
            return false;
        RHElement *target = static_cast<RHElement *>(interaction->m_64);
        if (m_elementType == 12)
        {
            if (target->m_08 || ((target->m_04 & 7) == 4 && static_cast<RHElementActorHuman *>(target)->FUN_004860b0()))
                return false;
            if (target->m_elementType == 4 &&
                (static_cast<RHElementActorHuman *>(target)->DetectionCamp() == 0 ||
                 target->m_kind5 == 4 || static_cast<RHElementActorHuman *>(target)->IsVIP()))
                return false;
            if (!static_cast<RHElementActorPC *>(this)->CanExecuteCommands(false, false))
                return false;
        }
        int type;
        return !FUN_004860b0() && FUN_0047b760(target, &type) == 0;
    }
    case 0x45:
    {
        if (m_elementType == 12 && !static_cast<RHElementActorPC *>(this)->CanExecuteCommands(true, checkRange))
            return false;
        SBGeoVector2D distance;
        RHElementActorHuman *target = static_cast<RHElementActorHuman *>(interaction->m_64);
        if (m_elementType == 12 &&
            (!target->m_12 || target->RHElement::m_08 || target->IsDead() || !target->IsUnconscious() ||
             (target->m_50->m_88 != 3 && target->m_50->m_88 != 0x12) ||
             target->m_kind5 != 20 || target->IsVIP()))
            return false;
        if (!checkRange)
            return true;
        distance = SBGeoVector2D(m_50->m_20, target->m_50->m_20);
        return distance.Unk005fc6d0(1.0f) <= 2025.0f;
    }
    case 0x33:
    case 0x34:
    case 0x6a:
    case 0xb0:
        return true;
    case 0x54:
    {
        RHElementObject *object = static_cast<RHElementObject *>(interaction->m_64);
        float range = 900.0f;
        switch (object->m_b0)
        {
        case 7:
            if (object->m_fd)
                return false;
            break;
        case 9:
            if (!object->m_12)
                return false;
            range = 4900.0f;
            break;
        case 12:
            if (!object->m_12 || reinterpret_cast<RHUnk004b9f30 *>(object)->Get() == 2)
                return false;
            break;
        default:
            if (!object->m_12 || (m_elementType == 12 && !object->FUN_004b2420(this)))
                return false;
            break;
        }
        return !checkRange || object->m_50->m_20.Unk005fc110(m_50->m_20).Unk005fc6d0(1.0f) <= range;
    }
    case 0x55:
    {
        RHElement *target = static_cast<RHElement *>(interaction->m_64);
        if (target->m_08 || !target->m_12 ||
            ((target->m_04 & 7) == 4 && !static_cast<RHElementActorHuman *>(target)->FUN_004860b0()))
            return false;
        return !checkRange || target->m_50->m_20.Unk005fc110(m_50->m_20).Unk005fc6d0(1.0f) < 1600.0f;
    }
    default:
        return false;
    }
}

struct RHUnk0047c420Message
{
    void *m_00;
    undefined m_04[0x18];
    int m_1c;
    int m_20;
    int m_24;
    undefined m_28;
    RHUnk0047c420Message() : m_24(0), m_28(0) {}
    ~RHUnk0047c420Message() {}
};

DECOMP_SIZE_ASSERT(RHUnk0047c420Message, 0x2c)

// STUB: GAME 0x00474d60
void RHElementActorHuman::TranslateSwordDamage(RHSequenceElementDamage *damage, unsigned long flags)
{
    RHActorTranslationSequenceCalls *sequence = reinterpret_cast<RHActorTranslationSequenceCalls *>(damage);
    if (flags == 4)
    {
        int weapon = RHActorField<int>(this, 0x144);
        if (weapon == 10 || weapon == 11)
            return;
        RHOrder *order = new RHOrder;
        order->m_24 = 0x4e;
        order->m_2a = 0;
        sequence->FUN_00585970(order);
        return;
    }
    int first;
    int second;
    int third;
    int fourth;
    SayOuch();
    switch (RHActorField<int>(RHActorField<void *>(this, 0x50), 0x8c))
    {
    case 1: case 6: case 8: case 11: case 14: case 15:
    case 19: case 21: case 23: case 24:
        switch (RHActorField<unsigned>(this, 0x144))
        {
        case 4: case 5: case 6:
            first = 0x70; second = 0x72; third = 0x75; fourth = 0x72;
            break;
        case 7: case 8: case 9: case 10: case 11: case 15:
            first = 0x69; second = 0x6b; third = 0x6e; fourth = 0x66;
            break;
        default:
            first = 0x29; second = 0x2c; third = 0x31; fourth = 0x2c;
            break;
        }
        break;
    case 10: case 20: case 22:
        first = 0x2b; second = 0x2e; third = 0x31; fourth = 0x2e;
        break;
    case 3: case 7: case 9: case 16: case 17: case 18:
        if (((RHHumanVirtualCalls *)this)->V048() && !((RHHumanVirtualCalls *)this)->V0f4())
            ((RHHumanVirtualCalls *)this)->V044(12);
    case 12: case 13:
        if (!((RHHumanVirtualCalls *)this)->V0f4() || (short)((RHHumanVirtualCalls *)this)->V0cc() > 0)
        {
            sequence->SetState(0, true);
            return;
        }
        first = 0x29;
        second = 0x29;
        break;
    case 4: case 5:
        TranslateLadderWallFall(damage);
        return;
    default:
        return;
    }
    if (((RHHumanVirtualCalls *)this)->V048())
    {
        FUN_0047ca50();
        if (damage->GetOrigin()->m_kind5 == 0x14)
        {
            void *actor = damage->GetOrigin();
            RHUnk0047c420Message message;
            message.m_20 = 0x42;
            *(unsigned short *)&message.m_00 = 0;
            message.m_1c = 0;
            ((RHHumanVirtualCalls *)((char *)actor + 0x6e8 + RHActorField<int *>(actor, 0x6e8)[1]))->V024(&message);
        }
        if (!((RHHumanVirtualCalls *)this)->V0f4() &&
            ((RHHumanWeaponCalls *)damage->GetSword())->FUN_005c1db0(damage->GetSwordStrike()) != 0)
        {
            RHOrder *order = new RHOrder;
            order->m_24 = second;
            order->m_2a = 0;
            sequence->FUN_00585970(order);
        }
        else
        {
            RHOrder *order = new RHOrder;
            order->m_24 = first;
            order->m_2a = 0;
            sequence->FUN_00585970(order);
        }
        TranslateRoll(damage);
    }
    else
    {
        if ((flags & 1) && damage->GetOrigin()->m_kind5 == 0x14)
        {
            void *actor = damage->GetOrigin();
            RHUnk0047c420Message message;
            message.m_20 = 0x41;
            *(unsigned short *)&message.m_00 = 0;
            message.m_1c = 0;
            ((RHHumanVirtualCalls *)((char *)actor + 0x6e8 + RHActorField<int *>(actor, 0x6e8)[1]))->V024(&message);
        }
        if (RHActorField<char>(this, 0x1ce))
        {
            FUN_0047ca50();
            RHOrder *order = new RHOrder;
            order->m_24 = second;
            order->m_2a = 0;
            sequence->FUN_00585970(order);
            TranslateRoll(damage);
        }
        else if (flags & 2)
        {
            RHOrder *order = new RHOrder;
            order->m_24 = second;
            order->m_2a = 0;
            sequence->FUN_00585970(order);
            TranslateRoll(damage);
        }
        else if (flags & 1)
        {
            RHOrder *order = new RHOrder;
            order->m_24 = fourth;
            order->m_2a = 0;
            sequence->FUN_00585970(order);
        }
    }
    if (!((RHHumanVirtualCalls *)this)->V048() && !RHActorField<char>(this, 0x1ce) && (flags & 2))
    {
        RHOrder *order = new RHOrder;
        order->m_24 = third;
        order->m_2a = 0;
        sequence->FUN_00585970(order);
        if (RHActorField<void *>(this, 0x268) && RHActorField<unsigned short>(this, 0x1c8) > 40)
        {
            order = new RHOrder;
            order->m_24 = 0x67;
            order->m_2a = 0;
            sequence->FUN_00585970(order);
        }
    }
}

#include "RHMalignityGeometryCalls.h"

// FUNCTION: GAME 0x004820e0
unsigned FUN_004820e0(unsigned value)
{
    switch (value)
    {
    case 0x43: return 0;
    case 0x44: return 1;
    case 0x4b: return 2;
    case 0x46: return 3;
    case 0x45: return 4;
    case 0x4a: return 5;
    case 0x49: return 6;
    case 0x48: return 7;
    case 0x47: return 8;
    default: return 0xb;
    }
}

unsigned short RHHumanWeaponCalls::FUN_005c1b50(int)
{
    return 0;
}

int RHUnkHumanPositionProvider::FUN_005b8050(void *, void *, int, int)
{
    return 0;
}

void RHUnkHumanPositionProvider::FUN_005bd450() {}

void *RHUnkHumanPositionProvider::FUN_005b5e00()
{
    return 0;
}


// FUNCTION: GAME 0x005fcdb0
unsigned char FUN_005fcdb0(float value)
{
    if (value >= 0.0f)
        return (int)(value * 2.546479018608091) & 0xf;
    return 0xf - FUN_005fcdb0(-value);
}

double FUN_005fcdf0(unsigned short value);

// FUNCTION: GAME 0x0047f4f0
void RHElementActorHuman::Kill(RHElement *)
{
    FUN_0047ca50();
    g_unk0x6c10e8->RemoveUnconsciousStarsIf((RHElementActor *)this);
    *(char *)((char *)this + 0x1ce) = 0;
    *(unsigned short *)((char *)this + 0x1c8) = 0;
}

// Parked: opponent-front and position-copy register scheduling remain different.
// STUB: GAME 0x0047f420
bool RHElementActorHuman::FUN_0047f420()
{
    RHElementActorHuman *other;
    if (m_260.count != 0)
        other = (RHElementActorHuman *)m_260.head->next->data;
    else
        other = 0;
    RHUnk00613e90 otherPosition = RHActorField<RHUnk00613e90>(RHActorField<void *>(other, 0x50), 0x10);
    RHUnk00613e90 &ourPosition = RHActorField<RHUnk00613e90>(RHActorField<void *>(this, 0x50), 0x10);
    float x = otherPosition.x - ourPosition.x;
    float y = otherPosition.y - ourPosition.y;
    float z = otherPosition.z - ourPosition.z;
    float distance = (float)sqrt((z * z + x * x) + y * y);
    if (m_25c->GetRange(2) < distance && other->m_25c->GetRange(2) > distance)
        return true;
    return false;
}

// Parked: argument reload scheduling and duplicate angle-result return blocks remain different.
// STUB: GAME 0x00480e90
int RHElementActorHuman::FUN_00480e90(void *first, void *second, int weaponData)
{
    int kind = m_25c->GetStrikeKind(weaponData);
    int direction = RHActorField<RHHumanWeaponCalls *>(this, 0x25c)->FUN_005c1d70(weaponData);
    int result;
    switch (kind)
    {
    case 3:
    case 4:
        result = FUN_00481050(first, *(void *volatile *)&second, weaponData);
        break;
    case 5:
    case 6:
        result = RHActorField<RHSprite *>(this, 0x50)->PerformAction((RHOrder *)first, (int)*(void *volatile *)&second, 0, false);
        break;
    default:
        result = (int)second;
        break;
    }
    switch (kind)
    {
    case 3:
    case 5:
        FUN_0047faf0(result, weaponData);
        break;
    case 4:
    case 6:
        FUN_0047f520(result, weaponData);
        break;
    }
    if (RHActorField<RHSprite *>(this, 0x50)->IsActionDone((RHOrder *)first, (int)second) == true &&
        ((direction == 0 && m_234 < m_238) || (direction == 1 && m_234 > m_238)))
    {
        float candidate = m_234;
        float step;
        if (direction == 1)
            step = -RHActorField<RHHumanWeaponCalls *>(this, 0x25c)->FUN_005c1f50(weaponData);
        else
            step = RHActorField<RHHumanWeaponCalls *>(this, 0x25c)->FUN_005c1f50(weaponData);
        candidate += step;
        unsigned char candidateAngle = FUN_005fcdb0(candidate);
        unsigned char maximumAngle = FUN_005fcdb0(m_238);
        if ((direction == 0 && candidate < m_238) || (direction == 1 && candidate > m_238) ||
            candidateAngle == maximumAngle)
            m_234 = candidate;
        else
            m_234 = m_238;
    }
    return result;
}

#include "RHEngineWidenedCalls.h"

// FUNCTION: GAME 0x00481050
int RHElementActorHuman::FUN_00481050(void *first, void *second, int weaponData)
{
    if (!RHActorField<RHSprite *>(this, 0x50)->IsActionDone((RHOrder *)first, (int)second))
        return RHActorField<RHSprite *>(this, 0x50)->PerformAction((RHOrder *)first, (int)second, 0, false);
    int direction = RHActorField<RHHumanWeaponCalls *>(this, 0x25c)->FUN_005c1d70(weaponData);
    unsigned short heading = FUN_005fcdb0(m_234);
    char *sprite = (char *)RHActorField<void *>(this, 0x50) + 4;
    *(unsigned short *)(sprite + 0xd4) = heading & 0xf;
    *(unsigned short *)(sprite + 0xd6) = heading & 0xf;
    RHSprite *position = RHActorField<RHSprite *>(this, 0x50);
    position->FUN_005bd450();
    unsigned index = RHActorField<unsigned>(position, 0x1dc);
    void *table = ((RHUnk005b5e00 *)position)->Unk();
    RHActorField<unsigned short>(position, 0x184) = RHActorField<unsigned short *>(table, 4)[index] + heading;
    if ((direction == 0 && m_234 >= m_238) || (direction == 1 && m_234 <= m_238))
        return RHActorField<RHSprite *>(this, 0x50)->PerformAction((RHOrder *)first, (int)second, 0, false);
    return 2;
}

#include "RHSoldierHumanCalls.h"

// Parked: opponent-query registers and the cursor-load scratch register differ.
// STUB: GAME 0x00481d40
int RHElementActorHuman::FUN_00481d40(void *first, void *second)
{
    struct Kind5 { unsigned value : 5; };
    if (RHActorField<char>(this, 0x148))
    {
        RHTitbits *context = g_unk0x6c10e8;
        RHUnk00613e90 point;
        FUN_00478e50(point);
        ((RHTitbits *)context)->AddTitbit(point,
            RHActorField<unsigned short>(RHActorField<void *>(this, 0x50), 0xde),
            (RHtitbitKind)2, (RHElement *)this, 0, 0, false, -1);
        m_288 = 0;
        if (*(volatile unsigned *)&m_260.count != 0)
        {
            RHScriptNode *node = m_260.head->next;
            RHElementActorHuman *other = (RHElementActorHuman *)node->data;
            if (other && (other->m_260.count ? other->m_260.head->next->data : 0) == this)
            {
                RHElementActorHuman *opponent = (RHElementActorHuman *)node->data;
                opponent->m_288 = 1;
                opponent->m_289 = 1;
            }
        }
        unsigned total = m_260.count;
        {
            for (unsigned short index = 0; index < (unsigned short)total; ++index)
            {
                RHHumanList &opponents = m_260;
                ((RHTitbitList *)&opponents)->At(index);
                void *actor = opponents.cursor->data;
                if (((Kind5 *)((char *)actor + 4))->value == 0x14)
                {
                    void *script = (char *)actor + 0x6e8;
                    ((RHArtificialIntelligence *)((char *)script + RHActorField<int *>(script, 0)[1]))->DispatchWorldEvent(0x38);
                }
            }
        }
    }
    int result;
    short &delay = *(short *)((char *)this + 0x1cc);
    if (!RHActorField<RHSprite *>(this, 0x50)->IsActionDone((RHOrder *)first, (int)second))
    {
        result = ((RHSprite *)RHActorField<void *>(this, 0x50))->PerformAction((RHOrder *)first, (int)second, 0, false);
        delay = delay - 5 > 0 ? delay - 5 : 0;
    }
    else
    {
        delay = delay - 5 > 0 ? delay - 5 : 0;
        if (delay == 0)
            result = ((RHSprite *)RHActorField<void *>(this, 0x50))->PerformAction((RHOrder *)first, (int)second, 0, false);
        else
            goto waiting;
    }
    if (result == 3 && ((Kind5 *)((char *)this + 4))->value == 0x14)
    {
        void *script = (char *)this + 0x6e8;
        ((RHArtificialIntelligence *)((char *)script + RHActorField<int *>(script, 0)[1]))->DispatchWorldEvent(0x39);
    }
    return result;
waiting:
    return 2;
}

#include "RHSequenceTimedCalls.h"
#include "RHSequenceConstructionCalls.h"
#include "SBGeoVectorRotation.h"

#include "RHActorWorldPoint.h"

#include "RHPositionInterfaceCore.h"

class RHUnk6c1040;
extern RHUnk6c1040 *g_unk0x6c1040;

static inline void RHHumanSetTargetHeading(void *position, unsigned short heading)
{
    RHActorField<unsigned short>(position, 0xd6) = heading & 0xf;
}

// FUNCTION: GAME 0x00481ef0
int RHElementActorHuman::FUN_00481ef0(RHOrder *order, int animation, int weaponData)
{
    RHHumanSetTargetHeading((char *)RHActorField<void *>(this, 0x50) + 4,
        ((RHUnk005fc3b0 *)&RHActorField<RHElement *>(order, 0x30)->FUN_004237d0().Unk005fc110(
            FUN_004237d0()))->FUN_005fcc50(0.57357645f));
    ((RHPositionInterface *)((char *)RHActorField<void *>(this, 0x50) + 4))->Turn();
    int result = RHActorField<RHSprite *>(this, 0x50)->PerformAction(order, animation, 0, false);
    if (result == 0)
    {
        RHUnk00613e90 delta;
        delta = RHActorField<RHUnk00613e90>(RHActorField<void *>(this, 0x50), 0x10);
        RHUnk00613e90 &target = RHActorField<RHUnk00613e90>(RHActorField<void *>(RHActorField<void *>(order, 0x30), 0x50), 0x10);
        delta.x -= target.x;
        delta.y -= target.y;
        delta.z -= target.z;
        float distance = (float)sqrt((delta.z * delta.z + delta.y * delta.y) + delta.x * delta.x);
        if (RHActorField<RHHumanWeaponCalls *>(this, 0x25c)->FUN_005c1e80(weaponData) <= distance &&
            m_25c->GetStrikeMaximalDistance(weaponData) >= distance)
        {
            RHUnk005861c0 *element = new RHUnk005861c0(1, 0x27, RHActorField<void *>(order, 0x30), this,
                RHActorField<RHSword *>(this, 0x25c), weaponData);
            RHSequenceManager::Instance()->Unk0058a940("", 0, element);
        }
    }
    return result;
}

// STUB: GAME 0x0047f520
void RHElementActorHuman::FUN_0047f520(int mode, int weaponData)
{
    RHHumanWeaponCalls *weapon =
        (RHHumanWeaponCalls *)RHActorField<void *>(this, 0x25c);
    if (mode == 0)
    {
        unsigned short direction = weapon->FUN_005c1d70(weaponData);
        m_20c.Clear();
        unsigned short actors = g_pEngine->m_actors.size();
        for (unsigned short index = 0; index < actors; ++index)
        {
            RHElementActorHuman *candidate =
                static_cast<RHElementActorHuman *>(g_pEngine->m_actors[index]);
            if (!FUN_00483070(candidate))
                continue;
            RHUnk00613e90 &own = RHActorField<RHUnk00613e90>(RHActorField<void *>(this, 0x50), 0x10);
            RHUnk00613e90 &other = RHActorField<RHUnk00613e90>(RHActorField<void *>(candidate, 0x50), 0x10);
            float dx = own.x - other.x;
            float dy = own.y - other.y;
            float dz = own.z - other.z;
            float distance = (float)sqrt(dx * dx + dy * dy + dz * dz);
            unsigned short minimum = weapon->FUN_005c1e80(weaponData);
            unsigned short maximum = m_25c->GetStrikeMaximalDistance(weaponData);
            if (distance >= minimum && distance <= maximum)
            {
                m_20c.Insert(candidate);
                m_20c.valid = true;
            }
        }
        float heading = (float)FUN_005fcdf0(
            RHActorField<unsigned short>(RHActorField<void *>(this, 0x50), 0xd8));
        m_234 = heading;
        if (direction == 1)
            m_230 = heading + weapon->FUN_005c1ed0(weaponData);
        else
            m_230 = heading - weapon->FUN_005c1ed0(weaponData);
        m_238 = m_234 + (direction == 1 ? -6.2831855f : 6.2831855f);
        return;
    }
    if (mode == 2)
    {
        if (m_20c.count < 1)
            return;
        unsigned short direction = weapon->FUN_005c1d70(weaponData);
        int team = ((RHHumanVirtualCalls *)this)->V130();
        unsigned char first = FUN_005fcdb0(m_234);
        unsigned char last = FUN_005fcdb0(m_230);
        unsigned short count = (unsigned short)m_20c.count;
        for (unsigned short index = 0; index < count; ++index)
        {
            m_20c.GoTo(index);
            RHElementActorHuman *candidate = (RHElementActorHuman *)m_20c.cursor->data;
            SBGeoVector2D delta =
                RHActorField<SBGeoPoint2D>(RHActorField<void *>(candidate, 0x50), 0x24).Unk005fc110(
                    RHActorField<SBGeoPoint2D>(RHActorField<void *>(this, 0x50), 0x24));
            if (!delta.IsBetween(first, last))
                continue;
            RHUnk005861c0 *element =
                new RHUnk005861c0(1, 0x27, candidate, this, m_25c, weaponData);
            RHSequenceManager::Instance()->Unk0058a940("", 0, element);
            m_20c.GoTo(index);
            if ((RHActorField<unsigned>(candidate, 4) & 0x1f) == 4)
                continue;
            if (((RHHumanVirtualCalls *)candidate)->V130() != team)
                continue;
            if (!((RHHumanVirtualCalls *)this)->V168() &&
                !((RHHumanVirtualCalls *)candidate)->V0f8())
                continue;
            if (!((RHHumanVirtualCalls *)candidate)->V168() &&
                !((RHHumanVirtualCalls *)this)->V0f8())
                continue;
            RHUnk005866a0 *reaction = new RHUnk005866a0(1, 0x32, candidate);
            reaction->Unk00586ed0(0x21, (int)this);
            reaction->Unk00586ed0(0x18, 0);
            reaction->Unk00586e00(0x22, false);
            RHSequenceManager::Instance()->Unk0058a940("", 0, reaction);
        }
        return;
    }
    if (mode == 3)
        m_20c.Clear();
}

// STUB: GAME 0x0047faf0
void RHElementActorHuman::FUN_0047faf0(int mode, int weaponData)
{
    RHHumanWeaponCalls *weapon =
        (RHHumanWeaponCalls *)RHActorField<void *>(this, 0x25c);
    if (mode == 0)
    {
        unsigned short direction = weapon->FUN_005c1d70(weaponData);
        m_20c.Clear();
        float heading = (float)FUN_005fcdf0(
            RHActorField<unsigned short>(RHActorField<void *>(this, 0x50), 0xd8));
        unsigned char first;
        unsigned char last;
        if (direction == 1)
        {
            m_230 = heading + weapon->FUN_005c1ed0(weaponData);
            m_238 = m_230 - 3.1415927f;
            first = FUN_005fcdb0(m_238);
            last = FUN_005fcdb0(m_230);
        }
        else
        {
            m_230 = heading - weapon->FUN_005c1ed0(weaponData);
            m_238 = m_230 + 3.1415927f;
            first = FUN_005fcdb0(m_230);
            last = FUN_005fcdb0(m_238);
        }
        m_234 = heading;
        unsigned short actors = g_pEngine->m_actors.size();
        for (unsigned short index = 0; index < actors; ++index)
        {
            RHElementActorHuman *candidate =
                static_cast<RHElementActorHuman *>(g_pEngine->m_actors[index]);
            if (!FUN_00483070(candidate))
                continue;
            SBGeoVector2D delta;
            RHUnk00613e90 own;
            {
                SBGeoVector2D other(RHActorField<SBGeoPoint2D>(
                    RHActorField<void *>(candidate, 0x50), 0x24));
                delta = other;
            }
            {
                SBGeoVector2D own2D(RHActorField<SBGeoPoint2D>(
                    RHActorField<void *>(this, 0x50), 0x24));
                delta.FUN_005fc250(own2D);
            }
            own = RHActorField<RHUnk00613e90>(RHActorField<void *>(this, 0x50), 0x10);
            RHUnk00613e90 &other3 =
                RHActorField<RHUnk00613e90>(RHActorField<void *>(candidate, 0x50), 0x10);
            float dx = own.x - other3.x;
            float dy = own.y - other3.y;
            float dz = own.z - other3.z;
            float distance = (float)sqrt(dz * dz + dy * dy + dx * dx);
            unsigned short minimum = weapon->FUN_005c1e80(weaponData);
            unsigned short maximum = m_25c->GetStrikeMaximalDistance(weaponData);
            if (distance >= minimum && distance <= maximum && delta.IsBetween(first, last))
            {
                m_20c.Insert(candidate);
                m_20c.valid = true;
            }
        }
        return;
    }
    if (mode == 2)
    {
        if (m_20c.count < 1)
            return;
        unsigned short direction = weapon->FUN_005c1d70(weaponData);
        bool team = ((RHHumanVirtualCalls *)this)->V130();
        unsigned char first = FUN_005fcdb0(m_230);
        unsigned char last = FUN_005fcdb0(m_234);
        unsigned short count = (unsigned short)m_20c.count;
        for (unsigned short index = 0; index < count; ++index)
        {
            m_20c.GoTo(index);
            RHElementActorHuman *candidate = (RHElementActorHuman *)m_20c.cursor->data;
            SBGeoVector2D delta =
                RHActorField<SBGeoPoint2D>(RHActorField<void *>(candidate, 0x50), 0x24).Unk005fc110(
                    RHActorField<SBGeoPoint2D>(RHActorField<void *>(this, 0x50), 0x24));
            if (direction == 0 ? !delta.IsBetween(first, last) : !delta.IsBetween(last, first))
                continue;
            RHUnk005861c0 *element =
                new RHUnk005861c0(1, 0x27, candidate, this, m_25c, weaponData);
            RHSequenceManager::Instance()->Unk0058a940("", 0, element);
            m_20c.GoTo(index);
            if ((RHActorField<unsigned>(candidate, 4) & 0x1f) == 4)
                continue;
            if (((RHHumanVirtualCalls *)candidate)->V130() != team)
                continue;
            if (!((RHHumanVirtualCalls *)this)->V168() &&
                !((RHHumanVirtualCalls *)candidate)->V0f8())
                continue;
            if (!((RHHumanVirtualCalls *)candidate)->V168() &&
                !((RHHumanVirtualCalls *)this)->V0f8())
                continue;
            RHUnk005866a0 *reaction = new RHUnk005866a0(1, 0x32, candidate);
            reaction->Unk00586ed0(0x21, (int)this);
            reaction->Unk00586ed0(0x18, 0);
            reaction->Unk00586e00(0x22, false);
            RHActorField<RHSequenceManager *>(this, 0x5c)->Unk0058a940("", 0, reaction);
        }
        return;
    }
    if (mode == 3)
        m_20c.Clear();
}

// STUB: GAME 0x004801d0
int RHElementActorHuman::FUN_004801d0(void *first, void *second, int weaponData)
{
    RHUnkHumanPositionProvider *position =
        (RHUnkHumanPositionProvider *)RHActorField<void *>(this, 0x50);
    int result = position->FUN_005b8050(first, second, 0, 0);
    RHHumanWeaponCalls *weapon =
        (RHHumanWeaponCalls *)RHActorField<void *>(this, 0x25c);
    if (result == 0)
    {
        unsigned short direction = weapon->FUN_005c1d70(weaponData);
        m_20c.Clear();
        float heading = (float)FUN_005fcdf0(
            RHActorField<unsigned short>(RHActorField<void *>(this, 0x50), 0xd8));
        unsigned char firstAngle;
        unsigned char lastAngle;
        if (direction == 1)
        {
            m_230 = heading + weapon->FUN_005c1ed0(weaponData);
            m_238 = heading - weapon->FUN_005c1f10(weaponData);
            firstAngle = FUN_005fcdb0(m_238);
            lastAngle = FUN_005fcdb0(m_230);
        }
        else
        {
            m_230 = heading - weapon->FUN_005c1ed0(weaponData);
            m_238 = heading + weapon->FUN_005c1f10(weaponData);
            firstAngle = FUN_005fcdb0(m_230);
            lastAngle = FUN_005fcdb0(m_238);
        }
        m_234 = heading;
        unsigned short actors = g_pEngine->m_actors.size();
        for (unsigned short index = 0; index < actors; ++index)
        {
            RHElementActorHuman *candidate =
                static_cast<RHElementActorHuman *>(g_pEngine->m_actors[index]);
            if (!FUN_00483070(candidate))
                continue;
            SBGeoVector2D delta;
            RHUnk00613e90 own;
            {
                SBGeoVector2D other(RHActorField<SBGeoPoint2D>(
                    RHActorField<void *>(candidate, 0x50), 0x24));
                delta = other;
            }
            {
                SBGeoVector2D own2D(RHActorField<SBGeoPoint2D>(
                    RHActorField<void *>(this, 0x50), 0x24));
                delta.FUN_005fc250(own2D);
            }
            own = RHActorField<RHUnk00613e90>(RHActorField<void *>(this, 0x50), 0x10);
            RHUnk00613e90 &other3 =
                RHActorField<RHUnk00613e90>(RHActorField<void *>(candidate, 0x50), 0x10);
            float dx = own.x - other3.x;
            float dy = own.y - other3.y;
            float dz = own.z - other3.z;
            float distance = (float)sqrt(dz * dz + dy * dy + dx * dx);
            unsigned short minimum = weapon->FUN_005c1e80(weaponData);
            if (distance >= minimum && distance <= m_25c->GetStrikeMaximalDistance(weaponData) &&
                delta.IsBetween(firstAngle, lastAngle))
            {
                m_20c.Insert(candidate);
                m_20c.valid = true;
            }
        }
        return result;
    }
    if (m_20c.count > 0 && result == 2)
    {
        unsigned short direction = weapon->FUN_005c1d70(weaponData);
        bool team = ((RHHumanVirtualCalls *)this)->V130();
        float step = weapon->FUN_005c1f50(weaponData);
        if (direction == 1)
            step = -step;
        m_234 += step;
        unsigned char firstAngle = FUN_005fcdb0(m_230);
        unsigned char lastAngle = FUN_005fcdb0(m_234);
        unsigned short count = (unsigned short)m_20c.count;
        for (unsigned short index = 0; index < count; ++index)
        {
            m_20c.GoTo(index);
            RHElementActorHuman *candidate = (RHElementActorHuman *)m_20c.cursor->data;
            SBGeoVector2D delta;
            {
                SBGeoVector2D other(RHActorField<SBGeoPoint2D>(
                    RHActorField<void *>(candidate, 0x50), 0x24));
                delta = other;
            }
            {
                SBGeoVector2D own(RHActorField<SBGeoPoint2D>(
                    RHActorField<void *>(this, 0x50), 0x24));
                delta.FUN_005fc250(own);
            }
            bool between = direction == 0 ? delta.IsBetween(firstAngle, lastAngle)
                                          : delta.IsBetween(lastAngle, firstAngle);
            if (!between)
                continue;
            RHUnk005861c0 *element =
                new RHUnk005861c0(1, 0x27, candidate, this, m_25c, weaponData);
            RHSequenceManager::Instance()->Unk0058a940("", 0, element);
            m_20c.GoTo(index);
            if ((RHActorField<unsigned>(candidate, 4) & 0x1f) == 4)
                continue;
            if (((RHHumanVirtualCalls *)candidate)->V130() != team)
                continue;
            if (!((RHHumanVirtualCalls *)this)->V168() &&
                !((RHHumanVirtualCalls *)candidate)->V0f8())
                continue;
            if (!((RHHumanVirtualCalls *)candidate)->V168() &&
                !((RHHumanVirtualCalls *)this)->V0f8())
                continue;
            RHUnk005866a0 *reaction = new RHUnk005866a0(1, 0x32, candidate);
            reaction->Unk00586ed0(0x21, (int)this);
            reaction->Unk00586ed0(0x18, 0);
            reaction->Unk00586e00(0x22, false);
            RHActorField<RHSequenceManager *>(this, 0x5c)->Unk0058a940("", 0, reaction);
        }
        return result;
    }
    if (result == 3)
        m_20c.Clear();
    return result;
}

// STUB: GAME 0x004808f0
int RHElementActorHuman::FUN_004808f0(void *first, void *second, int weaponData)
{
    RHUnkHumanPositionProvider *position =
        (RHUnkHumanPositionProvider *)RHActorField<void *>(this, 0x50);
    int result = position->FUN_005b8050(first, second, 0, 0);
    RHHumanWeaponCalls *weapon =
        (RHHumanWeaponCalls *)RHActorField<void *>(this, 0x25c);
    if (result == 0)
    {
        SBGeoVector2D direction;
        SBGeoVector2D perpendicular;
        SBGeoVector2D delta;
        unsigned minimum = weapon->FUN_005c1e80(weaponData);
        unsigned maximum = m_25c->GetStrikeMaximalDistance(weaponData);
        unsigned width = m_25c->FUN_005c1f90(weaponData);
        m_20c.Clear();
        direction = FUN_004135b0();
        perpendicular = direction;
        ((RHEngineCameraRotationCalls *)&perpendicular)->FUN_005fc9a0(1.5707963705062866211f, 1.0f);
        ((RHUnk005fc3b0 *)&direction)->FUN_005fc7c0(1.0f);
        ((RHUnk005fc3b0 *)&perpendicular)->FUN_005fc7c0(1.0f);
        unsigned short actors = g_pEngine->m_actors.size();
        for (unsigned short index = 0; index < actors; ++index)
        {
            RHElementActorHuman *candidate =
                static_cast<RHElementActorHuman *>(g_pEngine->m_actors[index]);
            if (!FUN_00483070(candidate))
                continue;
            {
                SBGeoVector2D other(RHActorField<SBGeoPoint2D>(
                    RHActorField<void *>(candidate, 0x50), 0x24));
                delta = other;
            }
            {
                SBGeoVector2D own(RHActorField<SBGeoPoint2D>(
                    RHActorField<void *>(this, 0x50), 0x24));
                delta.FUN_005fc250(own);
            }
            float along = delta.FUN_005fc660(direction);
            float across = delta.FUN_005fc660(perpendicular);
            float ownZ = RHActorField<float>(RHActorField<void *>(this, 0x50), 0x18);
            float otherZ = RHActorField<float>(RHActorField<void *>(candidate, 0x50), 0x18);
            if ((float)minimum <= along && (float)maximum >= along &&
                (unsigned)abs((int)across) <= width / 2 &&
                (float)(unsigned)abs((int)(ownZ - otherZ)) <= 40.0f)
            {
                RHSequence *sequence = new RHSequence;
                RHUnk005861c0 *element =
                    new RHUnk005861c0(1, 0x27, candidate, this, m_25c, weaponData);
                element->AppendToSequence(sequence);
                RHSequenceManager::Instance()->Launch("", 0, sequence);
            }
        }
        return result;
    }
    if (result == 3)
    {
        bool team = ((RHHumanVirtualCalls *)this)->V130();
        while (m_20c.count > 0)
        {
            RHScriptNode *node = m_20c.head->next;
            RHElementActorHuman *candidate = (RHElementActorHuman *)node->data;
            if ((RHActorField<unsigned>(candidate, 4) & 0x1f) != 4 &&
                ((RHHumanVirtualCalls *)candidate)->V130() == team &&
                (((RHHumanVirtualCalls *)this)->V168() ||
                 !((RHHumanVirtualCalls *)candidate)->V0f8()) &&
                (((RHHumanVirtualCalls *)candidate)->V168() ||
                 !((RHHumanVirtualCalls *)this)->V0f8()))
            {
                RHUnk005866a0 *reaction = new RHUnk005866a0(1, 0x32, candidate);
                reaction->Unk00586ed0(0x21, (int)this);
                reaction->Unk00586ed0(0x18, 0);
                reaction->Unk00586e00(0x22, false);
                RHActorField<RHSequenceManager *>(this, 0x5c)->Unk0058a940("", 0, reaction);
            }
            RHScriptNode *next = node->next;
            node->prev->next = next;
            next->prev = node->prev;
            operator delete(node);
            --m_20c.count;
            m_20c.valid = true;
        }
        return result;
    }
    return result;
}

// STUB: GAME 0x00481150
int RHElementActorHuman::ExecuteRiderCharge(RHOrder *order)
{
    RHUnk0060bd40 polygon;
    RHUnk005fc3b0 forward;
    RHUnk005fc3b0 side;
    forward.Unk005fcd40(m_50->m_d4, 0.57357645f);
    side.Unk005fcd40((m_50->m_d4 + 4) & 15, 0.57357645f);
    SBGeoPoint2D center = m_50->m_20;
    unsigned short layer = m_50->m_da;
    if (m_148)
    {
        m_20c.Clear();
        polygon.FUN_0060c260(center.FUN_005fc200(20.0f * forward).FUN_005fc200(20.0f * side));
        polygon.FUN_0060c260(center.Unk005fc190(180.0f * forward).FUN_005fc200(20.0f * side));
        polygon.FUN_0060c260(center.Unk005fc190(180.0f * forward).Unk005fc190(80.0f * side));
        polygon.FUN_0060c260(center.FUN_005fc200(20.0f * forward).Unk005fc190(80.0f * side));
        unsigned short actors = g_pEngine->m_actors.size();
        for (unsigned short i = 0; i < actors; ++i)
        {
            RHElementActorHuman *candidate = static_cast<RHElementActorHuman *>(g_pEngine->m_actors[i]);
            if (FUN_00483070(candidate) && candidate->m_50->m_da == layer && polygon.FUN_0060be00(candidate->m_50->m_20))
            {
                m_20c.Insert(candidate);
                m_20c.valid = true;
            }
        }
        polygon.FUN_0060c280();
    }

    m_50->Turn();
    RHSequenceElementMovement *movement = reinterpret_cast<RHSequenceElementMovement *>(m_130);
    RHOrder *following = movement->FollowingOrder();
    float speed = reinterpret_cast<RHSequenceElementMovement *>(m_130)->GetSpeedFactor();
    int result = m_50->PerformMotion(order, following, 0x9c, 2, speed, 0, false);
    unsigned frame = m_50->m_186;
    RHSpriteFrameTable *frames = static_cast<RHSpriteFrameTable *>(reinterpret_cast<RHUnk005b5e00 *>(m_50)->Unk());
    bool finished = frame == m_50->FUN_005bdcf0(frames->m_04[0x9c]) - 1;
    int distance = frame * 5;
    if (distance > 50)
        distance = 50;
    SBGeoPoint2D rear = center.Unk005fc190(-float(distance) * forward);
    SBGeoPoint2D front = finished ? center.Unk005fc190(15.0f * forward) : center;
    polygon.FUN_0060c260(rear);
    polygon.FUN_0060c260(front);
    polygon.FUN_0060c260(front.Unk005fc190(60.0f * side));
    polygon.FUN_0060c260(rear.Unk005fc190(60.0f * side));
    for (unsigned short index = 0; index < static_cast<unsigned short>(m_20c.count);)
    {
        RHElementActorHuman *candidate = static_cast<RHElementActorHuman *>(m_20c.At(index));
        if (candidate->m_50->m_da != layer || !polygon.FUN_0060be00(candidate->m_50->m_20))
        {
            ++index;
            continue;
        }
        RHSequenceManager::Instance()->Unk0058a940("", 0, new RHUnk005861c0(1, 0x27, candidate, this, m_25c, 9));
        m_20c.GoTo(index);
        m_20c.erase(RHScriptIter(m_20c.cursor));
        m_20c.valid = true;
    }
    if (result == 1)
        Unk0046bcf0(1, 3);
    if (finished)
    {
        order->m_24 = 10;
        order->FUN_0054e730();
    }
    return result;
}


#include "RHArtificialMalignityCore.h"

// Parked: propagation register lifetimes and EH scheduling differ.
// STUB: GAME 0x0044d400
void RHArtificialMalignity::FUN_0044d400(int value, bool propagate)
{
    bool shared;
    switch (value)
    {
    case 59: case 60: case 61: case 62: case 63: case 64: case 65:
        shared = false;
        break;
    case 66: case 67:
        shared = true;
        break;
    default:
        return;
    }
    if (propagate && shared)
    {
        int offset = ((RHHumanVirtualCalls *)VirtualBase().m_actor)->V130() << 5;
        void **first = RHActorField<void **>(g_pEngine, offset + 0x4ccc);
        unsigned short count = first ? RHActorField<void **>(g_pEngine, offset + 0x4cd0) - first : 0;
        SBGeoVector2D radius(400.0f, 400.0f);
        SBGeoPoint2D center(RHActorField<SBGeoPoint2D>(RHActorField<void *>(VirtualBase().m_actor, 0x50), 0x24));
        SBGeoBoundingBox2D box(center.FUN_005fc200(radius), center.Unk005fc190(radius));
        for (unsigned short i = 0; i < count; ++i)
        {
            void *actor = RHActorField<void **>(g_pEngine, offset + 0x4ccc)[i];
            if (actor != VirtualBase().m_actor && (RHActorField<unsigned>(actor, 4) & 31) == 20)
            {
                int *base = RHActorField<int *>(actor, 0x49c);
                if (RHActorField<int>(actor, base[1] + 0x4a8) == 4 &&
                    ((RHHumanVirtualCalls *)actor)->V124() >= 70 &&
                    box.FUN_00608400(((RHHumanActorCalls *)actor)->FUN_004237d0()))
                    ((RHArtificialMalignity *)((char *)actor + 0x6e8))->FUN_0044d400(value, false);
            }
        }
    }
    if (value != m_288)
    {
        if (value != m_28c)
            m_290 = m_28c;
        m_28c = m_288;
        m_288 = value;
        unsigned short amount = ((RHHumanVirtualCalls *)VirtualBase().m_actor)->V124();
        if (amount < 50)
            m_28c = 0;
        if (amount < 80)
            m_290 = 0;
    }
}

#define RH_HUMAN_ACCESS(value, size, line) \
    if (file.Access(&(value), size) < 0) \
    { \
        SBString *error = file.GetError(); \
        const char *reason = error->m_chars ? error->m_chars : ""; \
        SBAssert(0, sourceFile, line, "Serialize failed reason is %s", reason); \
        return false; \
    }

// LIBRARY: GAME 0x00471440
// ?_Ucopy@?$vector@GV?$allocator@G@std@@@std@@IAEPAGPBG0PAG@Z

// LIBRARY: GAME 0x00471470
// ?_Ufill@?$vector@GV?$allocator@G@std@@@std@@IAEXPAGIABG@Z

// Parked: posture/combat dispatch and original EH states remain incomplete.
// STUB: GAME 0x00472070
void RHElementActorHuman::Translate(RHSequenceElement *element, RHcommand command)
{
    RHUnk005fc3b0 point;
    int selected = command ? command : element->m_10;
    RHActorTranslationSequenceCalls *sequence = (RHActorTranslationSequenceCalls *)element;
    int orderCode;
    bool target = true;
    switch (selected)
    {
    case 0xa0:
        m_14c = element->Unk00587160(2);
    case 0xa1:
    case 0xa9:
    {
        int posture = element->m_3c;
        if (posture == 1)
        {
            bool unconscious = IsUnconscious();
            if (unconscious || IsDead())
            {
                SBAssert(0, "P:\\Robin Hood\\RHelementactorhuman.cpp", unconscious ? 620 : 634,
                    // STRING: GAME 0x006ae514
                    "ACHTUNG ! Actor having heart-attack (posture : %d, action state : %d", m_50->m_88, m_144);
                sequence->m_orders.DeleteAll();
                sequence->m_orders.m_dirty = true;
                RHOrder *fall = new RHOrder;
                fall->m_24 = FUN_004838f0(true);
                fall->m_2a = 0;
                sequence->FUN_00585970(fall);
                posture = unconscious ? 3 : 13;
            }
        }
        else if (posture == 9)
            posture = IsUnconscious() ? 3 : IsDead() ? 13 : 1;

        RHOrder *order = new RHOrder;
        int action = element->m_40;
        switch (posture)
        {
        case 1:
            if (m_260.count)
            {
                switch (action)
                {
                case 7: case 8: case 9: order->m_24 = 0x36; break;
                case 10: case 11: order->m_24 = 0x4d; break;
                default: order->m_24 = 0x34; break;
                }
            }
            else
            {
                switch (action)
                {
                case 4: order->m_24 = 0x59; break;
                case 5: order->m_24 = 0x5c; break;
                case 7: case 8: case 9: order->m_24 = 0x36; break;
                case 10: case 11: order->m_24 = 0x4d; break;
                case 12: case 13: case 14: order->m_24 = 0xab; break;
                case 15: order->m_24 = 0x98; break;
                case 16: order->m_24 = 0xa2; break;
                default: goto inherited;
                }
            }
            break;
        case 3:
            if (IsUnconscious() || selected == 0xa0)
            {
                switch (action)
                {
                case 4: case 5: case 6: order->m_24 = 0x73; break;
                case 7: case 8: case 9: case 10: case 11: case 15: order->m_24 = 0x6c; break;
                default: order->m_24 = 0x30; break;
                }
                break;
            }
            if (!m_23c)
            {
                switch (action)
                {
                case 4: case 5: case 6: order->m_24 = 0x75; break;
                case 7: case 8: case 9: case 10: case 11: case 15: order->m_24 = 0x6e; break;
                default: order->m_24 = 0x31; break;
                }
                break;
            }
            FUN_00462940(17);
        case 17:
            order->m_24 = 0x144;
            break;
        case 7:
            order->m_24 = m_254 && static_cast<RHElementActorHuman *>(m_254)->IsVIP() ? 0x77 : 0x79;
            break;
        case 12:
            switch (action)
            {
            case 4: case 5: case 6: order->m_24 = 0x71; break;
            case 7: case 8: case 9: case 10: case 11: case 15: order->m_24 = 0x6a; break;
            default: order->m_24 = 0x2f; break;
            }
        case 15:
        case 16:
            sequence->FUN_00585970(order);
            return;
        case 13:
            switch (action)
            {
            case 4: case 5: case 6: order->m_24 = 0x74; break;
            case 7: case 8: case 9: case 10: case 11: case 15: order->m_24 = 0x6d; break;
            default: goto inherited;
            }
            break;
        case 18: order->m_24 = 0xdb; break;
        case 24: order->m_24 = 0x10e; break;
        default: goto inherited;
        }
        order->m_2a = 0;
        sequence->FUN_00585970(order);
        return;
    }
    case 0x2b:
        m_50->SetHeadingInstantly(static_cast<RHSequenceElementDamage *>(element)->GetOrigin()->m_50->m_d4 & 15);
    case 0x26:
    {
        RHSequenceElementDamage *damage = static_cast<RHSequenceElementDamage *>(element);
        short concussion = damage->m_6a;
        AddConcussionOfTheBrain(concussion, damage->GetOrigin());
        unsigned short wound = damage->m_68;
        GetWounded(wound, damage->GetOrigin());
        TranslateDamage(damage);
        return;
    }
    case 0x27:
    {
        RHSequenceElementDamage *damage = static_cast<RHSequenceElementDamage *>(element);
        if (!damage->m_48->m_12)
        {
            sequence->SetState(0, true);
            return;
        }
        unsigned long flags = ReceiveSwordDamage(damage);
        int strike = damage->GetSwordStrike();
        int kind = damage->GetSword()->GetStrikeKind(strike);
        RHSound *sound = reinterpret_cast<RHSound *>(g_unk0x006c1070);
        bool pushed = false;
        if (kind == 2 || kind == 6 || kind == 4 || strike == 9)
        {
            TranslatePushDamage(damage, flags);
            pushed = true;
            RHScriptNode *last = m_1b8.head;
            RHScriptNode *node = last->next;
            while (node != last)
            {
                RHScriptNode *removed = node;
                node = node->next;
                m_1b8.erase(RHScriptIter(removed));
            }
        }
        if (m_kind5 == 0x14 && damage->GetOrigin())
        {
            RHElementActor *source = static_cast<RHElementActor *>(damage->GetOrigin());
            static_cast<RHElementActorSoldier *>(this)->FUN_0044d400(source->FUN_0046bd20(), true);
        }
        bool cutting = strike == 0 || strike == 1 || strike == 3 || strike == 4;
        if (flags != 4)
        {
            RHElementActorHuman *source = static_cast<RHElementActorHuman *>(damage->GetOrigin());
            sound->FUN_005a8330(cutting ? 0 : 1, source->GetWeaponMaterial(), GetArmorMaterial(), m_50->m_20);
        }
        if (m_144 == 10)
        {
            RHElementActorHuman *source = static_cast<RHElementActorHuman *>(damage->GetOrigin());
            sound->FUN_005a8220(cutting ? 1 : 2, GetWeaponMaterial(), source->GetWeaponMaterial(), m_50->m_20);
        }
        if (!flags)
            return;
        if (!pushed)
            TranslateSwordDamage(damage, flags);
        if (flags != 4 && damage->GetSwordStrike() < 10)
        {
            RHElementActorHuman *source = static_cast<RHElementActorHuman *>(damage->GetOrigin());
            float roll = rand() % 100;
            if (roll < source->GetFightingAbility() * 0.2f)
            {
                bool selectedPC = false;
                if (damage->GetOrigin()->m_elementType == 12)
                {
                    RHElementActor *pc = static_cast<RHElementActor *>(damage->GetOrigin());
                    selectedPC = pc ? g_pEngine->m_49f8.Unk004b8f80(pc, true) != -1 : g_pEngine->m_49f8.m_count != 0;
                }
                if (!selectedPC)
                {
                    RHUnk00584d60 *reaction = new RHUnk00584d60(1, 0x46, damage->GetOrigin());
                    static_cast<RHSequenceManager *>(m_5c)->Unk0058a940("", 0, reaction);
                }
            }
        }
        if (damage->GetOrigin() && damage->GetOrigin()->m_elementType == 12 && DetectionCamp() == 1)
        {
            if (m_1ce)
            {
                unsigned short effect = damage->GetSword()->GetStrikeCuttingEffect(damage->GetSwordStrike(), damage->GetOrigin());
                static_cast<RHElementActorPC *>(damage->GetOrigin())->HeroSpeaking(effect <= 50 ? 5 : 2, 0, 0xff);
            }
            if (IsDead())
                static_cast<RHElementActorPC *>(damage->GetOrigin())->HeroSpeaking(7, 0, 0xff);
        }
        return;
    }
    case 0x2a:
    {
        RHSequenceElementDamage *damage = static_cast<RHSequenceElementDamage *>(element);
        short concussion = damage->m_6a;
        AddConcussionOfTheBrain(concussion, damage->GetOrigin());
        if (m_elementType == 4)
        {
            RHElement *source = damage->GetOrigin();
            RHElementActorNPC *npc = static_cast<RHElementActorNPC *>(this);
            if (!m_1ce)
            {
                RHMalignityStimulus stimulus;
                stimulus.m_20 = 14;
                if (source && (source->m_04 & 7) == 4)
                {
                    stimulus.m_type = 3;
                    stimulus.m_actor = static_cast<RHElementActor *>(source);
                }
                else
                    *reinterpret_cast<unsigned short *>(stimulus.m_00) = 0;
                npc->V24(&stimulus);
            }
            else if (source)
            {
                if (source->m_kind5 == 0x14 && static_cast<RHElementActorHuman *>(source)->DetectionCamp() == DetectionCamp())
                {
                    npc->m_2ac = true;
                    npc->m_2ad = false;
                }
                else if (source->m_elementType == 12)
                    static_cast<RHElementActorPC *>(source)->HeroSpeaking(5, 0, 0xff);
            }
        }
        if (m_50->m_88 == 3)
            sequence->SetState(0, true);
        else
        {
            if (m_1ce)
                FUN_0047ca50();
            TranslateHitDamage(damage);
        }
        return;
    }
    case 0x4a:
    {
        GetWounded(GetLifePoints(), RHActorField<RHElement *>(element, 0x64));
        SayOuch();
        if (!IsRider())
        {
            if (IsDead())
                FUN_00462940(IsDead() ? 13 : 3);
            sequence->SetState(0, true);
            return;
        }
        switch (m_144)
        {
        case 4: case 5: case 6: orderCode = 0x70; break;
        case 7: case 8: case 9: case 10: case 11: case 15: orderCode = 0x69; break;
        default: orderCode = 0x29; break;
        }
        target = false;
        break;
    }
    case 0x28:
    {
        RHSequenceElementDamage *damage = static_cast<RHSequenceElementDamage *>(element);
        if (!damage->m_48->m_12)
        {
            sequence->SetState(0, true);
            return;
        }
        ReceivePiercingDamage(damage);
        TranslateArrowDamage(damage);
        if (IsDead())
            static_cast<RHElementActorHuman *>(damage->GetOrigin())->AddExperience(RHHumanStatus::Shooting, 20);
        if (damage->GetArrow())
            m_50->SetHeadingInstantly((damage->GetArrow()->m_128 ^ 8) & 15);
        return;
    }
    case 0x29:
    {
        RHSequenceElementDamage *damage = static_cast<RHSequenceElementDamage *>(element);
        if (!damage->m_48->m_12)
            sequence->SetState(0, true);
        else
        {
            ReceivePiercingDamage(damage);
            TranslateDamage(damage);
        }
        return;
    }
    case 60: orderCode = 0x44; break;
    case 61: orderCode = 0x4b; break;
    case 62: orderCode = 0x46; break;
    case 63: orderCode = 0x45; break;
    case 64: orderCode = 0x4a; break;
    case 65: orderCode = 0x49; break;
    case 66: orderCode = 0x48; break;
    case 67: orderCode = 0x47; break;
    case 68:
        orderCode = 0x65;
        target = false;
        break;
    case 69: orderCode = 0x64; break;
    case 70:
        orderCode = 0x60;
        target = false;
        break;
    case 71:
    {
        int action = command ? RHActorField<int>(element, 0x40) : RHActorField<int>(this, 0x144);
        orderCode = action >= 4 && action <= 6 ? 0x75 :
            ((action >= 7 && action <= 11) || action == 15) ? 0x6e : 0x31;
        target = false;
        break;
    }
    case 85:
        orderCode = RHActorField<int>(RHActorField<void *>(this, 0x50), 0x8c) == 10 ? 0x11a : 0x17a;
        break;
    case 110:
        if (RHActorField<int>(this, 0x144) == 12)
        {
            sequence->SetState(0, true);
            return;
        }
        orderCode = 0xaa;
        target = false;
        break;
    case 111:
        orderCode = 0xad;
        target = false;
        break;
    case 112:
        orderCode = 0xac;
        target = false;
        break;
    case 29:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
    case 58:
    case 59:
    case 75:
    case 76:
    case 84:
    case 86:
    case 176:
    case 178:
        return;
    default:
inherited:
        RHElementActor::Translate(element, command);
        return;
    }
    RHOrder *order = new RHOrder;
    order->m_24 = orderCode;
    order->m_2a = 0;
    if (target)
        order->m_30 = RHActorField<RHElement *>(element, 0x64);
    sequence->FUN_00585970(order);
}

// Parked: sequence-list cursor uses ebx instead of ebp, shifting failure branches.
// STUB: GAME 0x004799e0
bool RHElementActorHuman::Serialize(SBFile &file)
{
    // STRING: GAME 0x006ae46c
    const char *sourceFile = "P:\\Robin Hood\\RHelementactorhuman.cpp";
    // STRING: GAME 0x006ae55c
    RHSerializeName(file, "RHElementActorHuman");
    if (file.m_version >= 21)
    {
        RH_HUMAN_ACCESS(m_23f, 1, 5745);
    }
    RH_HUMAN_ACCESS(*(short *)((char *)this + 0x1ca), 2, 5748);
    RH_HUMAN_ACCESS(*((char *)this + 0x1ce), 1, 5751);
    RH_HUMAN_ACCESS(*(short *)((char *)this + 0x1cc), 2, 5752);
    RH_HUMAN_ACCESS(*(short *)((char *)this + 0x1c8), 2, 5753);
    RH_HUMAN_ACCESS(m_492, 2, 5754);
    RH_HUMAN_ACCESS(m_494, 2, 5755);
    RH_HUMAN_ACCESS(m_496, 1, 5756);
    RH_HUMAN_ACCESS(m_497, 1, 5757);
    RH_HUMAN_ACCESS(m_288, 1, 5758);
    RH_HUMAN_ACCESS(m_289, 1, 5759);
    RH_HUMAN_ACCESS(m_28a, 2, 5760);
    RH_HUMAN_ACCESS(m_23e, 1, 5761);
    unsigned opponentCount;
    RHHumanOpponent opponent;
    if (file.m_bLoading)
    {
        RHHumanList &list = m_260;
        list.Clear();
        RH_HUMAN_ACCESS(opponentCount, 2, 5772);
        for (unsigned short i = 0; i < (unsigned short)opponentCount; ++i)
        {
            g_pEngine->FUN_004c3bd0(file, opponent.m_actor);
            (*(RHFastFindGrid **)((char *)this + 0x64))->SerializeLinePointer(file, opponent.m_line);
            ((RHHumanOpponentListCalls *)&list)->FUN_00486110(RHHumanOpponentIterator((RHHumanOpponentNode *)list.head), opponent);
            list.valid = 1;
        }
    }
    else
    {
        opponentCount = m_260.count;
        RH_HUMAN_ACCESS(opponentCount, 2, 5786);
        for (unsigned short i = 0; i < (unsigned short)opponentCount; ++i)
        {
            RHHumanList &list = m_260;
            ((RHTitbitList *)&list)->At(i);
            opponent = ((RHHumanOpponentNode *)list.cursor)->value;
            g_pEngine->FUN_004c3bd0(file, opponent.m_actor);
            (*(RHFastFindGrid **)((char *)this + 0x64))->SerializeLinePointer(file, opponent.m_line);
        }
    }
    RH_HUMAN_ACCESS(m_490, 1, 5797);
    RH_HUMAN_ACCESS(m_480, 4, 5800);
    RH_HUMAN_ACCESS(m_484, 4, 5801);
    RH_HUMAN_ACCESS(m_488, 2, 5802);
    RH_HUMAN_ACCESS(m_48a, 1, 5803);
    RH_HUMAN_ACCESS(m_48c, 4, 5804);
    RHEngine *engine = g_pEngine;
    engine->SerializeNestedB(file, &m_254);
    m_43c.Serialize(file);
    RH_HUMAN_ACCESS(m_47c, 1, 5812);
    ((RHUnkPathGeometry *)g_unk0x6c0a9c)->Unk004fbec0(file, m_498);
    RH_HUMAN_ACCESS(m_1d0, 28, 5816);
    ((RHElementActor *)this)->RHElementActor::Serialize(file);
    ((RHSightObstacle *)&m_294)->Serialize(file);
    unsigned actorCount;
    void *actor;
    if (file.m_bLoading)
    {
        RHHumanList &list = m_20c;
        list.Clear();
        RH_HUMAN_ACCESS(actorCount, 2, 5832);
        for (unsigned short i = 0; i < (unsigned short)actorCount; ++i)
        {
            g_pEngine->FUN_004c3bd0(file, actor);
            list.Insert(actor);
            list.valid = 1;
        }
    }
    else
    {
        actorCount = m_20c.count;
        RH_HUMAN_ACCESS(actorCount, 2, 5844);
        for (unsigned short i = 0; i < (unsigned short)actorCount; ++i)
        {
            RHHumanList &list = m_20c;
            ((RHTitbitList *)&list)->At(i);
            actor = list.cursor->data;
            g_pEngine->FUN_004c3bd0(file, actor);
        }
    }
    RH_HUMAN_ACCESS(m_230, 4, 5853);
    RH_HUMAN_ACCESS(m_234, 4, 5854);
    RH_HUMAN_ACCESS(m_238, 4, 5855);
    RH_HUMAN_ACCESS(m_23c, 2, 5858);
    for (unsigned i = 0; i < 9; ++i)
    {
        RH_HUMAN_ACCESS(m_240[i], 2, 5863);
    }
    if (file.m_bLoading)
    {
        RHHumanListStd &list = m_1b8;
        RHScriptNode *sentinel = list.head;
        RHScriptNode *current = sentinel->next;
        while (current != sentinel)
        {
            RHScriptNode *previous = current;
            current = current->next;
            list.erase(RHScriptIter(previous));
        }
        if (file.m_version >= 28)
        {
            unsigned count;
            RH_HUMAN_ACCESS(count, 4, 5876);
            list.Resize(count, (void *)0);
            for (std::list<RHSequenceElement *>::iterator node = ((std::list<RHSequenceElement *> *)&m_1b8)->begin(); node != ((std::list<RHSequenceElement *> *)&m_1b8)->end(); ++node)
                (*(RHSequenceManager **)((char *)this + 0x5c))->PreSerializePointer(file, &*node, true);
        }
    }
    else
    {
        unsigned count = m_1b8.count;
        RH_HUMAN_ACCESS(count, 4, 5889);
        for (std::list<RHSequenceElement *>::iterator node = ((std::list<RHSequenceElement *> *)&m_1b8)->begin(); node != ((std::list<RHSequenceElement *> *)&m_1b8)->end(); ++node)
            (*(RHSequenceManager **)((char *)this + 0x5c))->PreSerializePointer(file, &*node, true);
    }
    if (file.m_version >= 33)
    {
        RH_HUMAN_ACCESS(m_28c, 4, 5899);
        engine->FUN_004c3bd0(file, m_290);
    }
    return true;
}

// FUNCTION: GAME 0x0047b760
int RHElementActorHuman::FUN_0047b760(void *actor, int *value)
{
    int other;
    if ((RHActorField<unsigned>(actor, 4) & 7) == 4)
    {
        if (RHActorField<int>(RHActorField<void *>(actor, 0x50), 0x8c) != 19)
        {
            RHUnk00613e90 point;
            ((RHElementActorHuman *)actor)->FUN_00479320(point);
            return CanShootWithBowAt(point, *value, false);
        }
        else
        {
            RHUnk00613e90 point;
            ((RHElementActorHuman *)actor)->FUN_00479320(point);
            if (!CanShootWithBowAt(point, *value, false))
            {
                if (*value == 1)
                {
                    ((RHElementActor *)actor)->FUN_00478c20(point, false);
                    if (CanShootWithBowAt(point, other, false) && other == 0)
                        *value = 0;
                }
                return 0;
            }
            ((RHElementActor *)actor)->FUN_00478c20(point, false);
            return CanShootWithBowAt(point, *value, false);
        }
    }
    if (RHActorField<undefined>(g_pEngine, 0x4aa8))
        return CanShootWithBowAt(RHActorField<RHUnk00613e90>(RHActorField<void *>(actor, 0x50), 0x10), *value, true);
    return CanShootWithBowAt(RHActorField<RHUnk00613e90>(RHActorField<void *>(actor, 0x50), 0x10), *value, false);
}

static inline bool RHHumanBowPathBlocked(const RHUnk00613e90 &launch, const RHUnk00613e90 &target)
{
    RHFastFindGrid *grid = g_unk0x6c0a9c;
    return !grid->FUN_004eff80(launch, target.FUN_005df5a0(RHUnk00613e90(0, 0, 1)), 3);
}

// FUNCTION: GAME 0x0047b8a0
int RHElementActorHuman::CanShootWithBowAt(const RHUnk00613e90 &point, int &type, bool extended)
{
    if (m_elementType == 12 && GetAmmoAmount(static_cast<RHaction>(1)) == 0)
        return 1;
    RHUnk00613e90 origin;
    FUN_00479430(origin, -666.0f);
    float height = origin.z - point.z;
    bool inRange;
    if (height > 0.0f)
    {
        RHUnk005fc3b0 planar;
        planar.m_x = point.x - origin.x;
        planar.m_y = (point.y - origin.y) * 1.33f;
        float slope = (float)tan(0.3f);
        float range = m_bow->FUN_004500a0() + slope * height;
        if (extended)
            range += range;
        range *= range;
        inRange = planar.Unk005fc6d0(1.0f) < range;
    }
    else
    {
        RHUnk005fc3b0 planar;
        planar.m_x = point.x - origin.x;
        planar.m_y = (point.y - origin.y) * 1.33f;
        float range = (float)m_bow->FUN_004500a0();
        if (extended)
            range += range;
        range *= range;
        inRange = planar.Unk005fc6d0(1.0f) < range;
    }
    if (!inRange)
        return 2;
    type = m_bow->FUN_004504b0(point.FUN_005df550(origin).Norm());
    if (m_50->m_88 == 19)
        type = 2;
    RHUnk00613e90 launch;
    ComputeBowPoint(launch, type, -1);
    bool blocked = false;
    if (!extended)
        blocked = RHHumanBowPathBlocked(launch, point);
    if (blocked == true)
        type = 1;
    return 0;
}

static inline void SetBowVelocity(RHElementArrow *arrow, RHProjectileVector &velocity, float range,
                                 int type, float gravity, const RHElement *target)
{
    switch (type)
    {
    case 0:
    case 2:
        velocity = arrow->ComputeInitialThrowVelocity(velocity, 0.001f, gravity,
            1 - (int)(range * -0.003f), target);
        break;
    case 1:
    {
        float height = range * 0.1f;
        if (height < 1.0f)
            height = 1.0f;
        velocity = arrow->ComputeInitialThrowVelocity(velocity, height, gravity, 0, target);
        break;
    }
    }
}

// STUB: GAME 0x0047bb60
void RHElementActorHuman::ShootWithBowAt(const RHElement *target)
{
    RHUnk00613e90 origin;
    RHProjectileVector velocity;
    RHUnk00613e90 destination;
    RHElementArrow *arrow = new RHElementArrow(this, m_bow);
    arrow->Create(true);
    arrow->SetQuantity(1);
    int type;
    float gravity;
    switch (m_144)
    {
    case 4:
        arrow->SetPreviewTrajectory(true);
        gravity = 0.1f;
        type = 0;
        break;
    case 5:
        arrow->SetPreviewTrajectory(false);
        gravity = 0.9f;
        type = 1;
        break;
    case 6:
        arrow->SetPreviewTrajectory(true);
        gravity = 0.1f;
        type = 2;
        break;
    }

    if ((target->m_04 & 7) == 4)
    {
        RHElementActorHuman *actor = static_cast<RHElementActorHuman *>(const_cast<RHElement *>(target));
        actor->FUN_00479320(destination);
        ComputeBowPoint(origin, type, -1);
        int alternative;
        if (actor->m_50->m_88 == 19 && type == 0 &&
            (CanShootWithBowAt(destination, alternative, false) != 0 || alternative == 1))
            actor->FUN_00478c20(destination, false);
        velocity = RHProjectileVector(destination.FUN_005df550(origin));
        float range = velocity.Norm();
        SetBowVelocity(arrow, velocity, range, type, gravity, target);

        if (target->m_kind5 == 20)
        {
            RHElementActorSoldier &soldier = static_cast<RHElementActorSoldier &>(*actor);
            RHElementActorHuman *holder = static_cast<RHArtificialMalignity &>(soldier).m_npcActor;
            if (holder->m_25c->m_profile->m_17 &&
                static_cast<RHSpriteFrameTable *>(reinterpret_cast<RHUnk005b5e00 *>(holder->m_50)->Unk())->m_04[0xab] != 0xffff &&
                soldier.IsDetecting(this))
                static_cast<RHElementActorNPC &>(soldier).DispatchActorEvent(this, 0x36);
        }
        unsigned chance = m_bow->FUN_004500c0(GetShootingAbility(), (unsigned)range);
        if ((unsigned)(rand() % 100 + 1) > chance)
        {
            RHUnk00613e90 miss((float)(rand() % 5 - 2), (float)(rand() % 5 - 2), (float)(rand() % 5 - 2));
            float scale = 1.0f - (unsigned)m_status->m_entries[1].m_f4 * 0.01f;
            miss.x *= scale;
            miss.y *= scale;
            miss.z *= scale;
            velocity.x += miss.x;
            velocity.y += miss.y;
            velocity.z += miss.z;
        }
    }
    else
    {
        ComputeBowPoint(origin, type, -1);
        destination = static_cast<const RHElementTarget *>(target)->GetCenter();
        velocity = RHProjectileVector(destination.FUN_005df550(origin));
        float range = velocity.Norm();
        if (g_pEngine->m_4aa8 && m_elementType == 12)
            arrow->m_135 = true;
        SetBowVelocity(arrow, velocity, range, type, gravity, 0);
    }
    arrow->ComputeTrajectory(origin, velocity);
    arrow->FUN_004b9f40();
    RHMalignityPosition position;
    position.x = m_50->m_20.m_x;
    position.y = m_50->m_20.m_y;
    position.layer = m_50->m_da;
    position.area = m_50->m_dc;
    arrow->impactPosition = position;
    g_pEngine->AddElement(arrow, false, true);
    DecreaseAmmoAmount((RHaction)1, 1, true);
}


DECOMP_SIZE_ASSERT(RHHumanListStd, 0xc)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorHuman, m_status) == 0x1c4)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorHuman, m_1c8) == 0x1c8)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorHuman, m_1ca) == 0x1ca)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorHuman, m_1cc) == 0x1cc)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorHuman, m_1ce) == 0x1ce)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorHuman, m_1d0) == 0x1d0)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorHuman, m_25c) == 0x25c)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorHuman, m_260) == 0x260)
DECOMP_STATIC_ASSERT(offsetof(RHRepulsivePointList, m_10) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorNPC, m_4a0) == 0x4a0)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialIntelligence, m_80) == 0x80)
DECOMP_STATIC_ASSERT(offsetof(RHSprite, m_20) == 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHSprite, m_d6) == 0xda)

inline const RHElement *RHElementActorNPC::AIOpponent(const int *const &baseOffsets) const
{
    return reinterpret_cast<const RHArtificialIntelligence *>(
        reinterpret_cast<const char *>(&baseOffsets) + baseOffsets[1])->m_80;
}

// FUNCTION: GAME 0x0047c130
int RHElementActorHuman::FUN_0047c130(const SBGeoPoint2D &point, bool)
{
    SBGeoPoint2D target;
    RHUnk005fc3b0 facing;
    SBGeoVector2D step;
    if (m_260.count)
    {
        const RHElement *opponent;
        target = (opponent = static_cast<RHElementActorHuman *>(*m_260.FUN_0046eb80()))->FUN_004237d0();
    }
    else if (m_kind5 == 20)
    {
        RHElementActorNPC &npc = *static_cast<RHElementActorNPC *>(this);
        target = npc.AIOpponent(npc.AIBaseOffsetsRef())->FUN_004237d0();
    }
    else
        return 0x37;

    facing.FUN_005fc430(target.Unk005fc110(FUN_004237d0()));
    m_50->SetHeading(facing.FUN_005fcc50(0.57357645f));
    m_50->Turn();
    step = point.Unk005fc110(m_50->m_20);
    float angle = step.FUN_005fca90(facing, 1.0f);
    if (angle < 0.0f)
        angle += 6.2831854820251465f;
    if (angle >= 0.7853981852531433f && angle < 5.4977874755859375f)
    {
        if (angle < 2.3561944961547852f)
            return 0x39;
        if (angle < 3.9269909858703613f)
            return 0x38;
        return 0x3a;
    }
    return 0x37;
}

static inline void RHHumanRepulsiveCenter(RHElementActorHuman &actor, const RHSprite *sprite)
{
    float y = sprite->m_20.m_y;
    float x = sprite->m_20.m_x;
    actor.m_43c.m_x = x;
    actor.m_43c.m_y = y;
}

// FUNCTION: GAME 0x0047a520
void RHElementActorHuman::GetRepulsiveObjects(RHRepulsivePointList &points, RHRepulsiveLineList &, RHElementActor *)
{
    typedef bool (__fastcall *Predicate)(RHElementActorHuman *);
    Predicate const *vtable = *reinterpret_cast<Predicate const *const *>(this);
    if (vtable[0xf4 / 4](this))
    {
        RHUnk00520ae0 *point = &m_43c;
        point->SetForce(20.0f, 35.0f);
        RHHumanRepulsiveCenter(*this, m_50);
        points.Append(&m_43c);
        return;
    }

    switch (m_50->m_88)
    {
    case 1:
        goto opponents;
    case 14:
        goto opponents;
    case 15:
        goto opponents;
    case 19:
        goto opponents;
    case 24:
        goto opponents;
    opponents:
        if (m_260.count)
        {
            RHUnk00520ae0 *point = &m_43c;
            point->SetForce(4.0f, m_25c->GetRange(2) * 0.5f);
            RHHumanRepulsiveCenter(*this, m_50);
            points.Append(&m_43c);
            return;
        }
        goto standard;
    case 6:
        goto standard;
    case 10:
        goto standard;
    case 11:
        goto standard;
    case 21:
        goto standard;
    case 23:
        goto standard;
    standard:
        {
            RHUnk00520ae0 *point = &m_43c;
            point->SetForce(4.0f, 12.0f);
            RHHumanRepulsiveCenter(*this, m_50);
            points.Append(&m_43c);
            return;
        }
    case 3:
        goto moving;
    case 12:
        goto moving;
    case 13:
        goto moving;
    case 17:
        goto moving;
    case 18:
        goto moving;
    moving:
        {
            RHUnk00520ae0 *point = &m_43c;
            if (m_47c)
                point->SetForce(5.0f, 7.0f);
            else
                point->SetForce(10.0f, 15.0f);
            RHHumanRepulsiveCenter(*this, m_50);
            points.Append(&m_43c);
            return;
        }
    case 8:
        goto retreating;
    case 20:
        goto retreating;
    case 22:
        goto retreating;
    retreating:
        {
            SBGeoPoint2D center = m_50->m_20.Unk005fc190(-10.0f * FUN_004135b0());
            RHUnk00520ae0 *point = &m_43c;
            point->SetForce(10.0f, 15.0f);
            float x = center.m_x;
            float y = center.m_y;
            m_43c.m_x = x;
            m_43c.m_y = y;
            points.AppendInline(point);
        }
    }
}

void EmitHumanRepulsiveObjects(RHElementActorHuman &self, RHRepulsivePointList &points, RHRepulsiveLineList &lines, RHElementActor *actor)
{
    self.RHElementActorHuman::GetRepulsiveObjects(points, lines, actor);
}

// FUNCTION: GAME 0x0047c420
void RHElementActorHuman::FUN_0047c420(void *value)
{
    if (m_260.count == 0)
    {
        FUN_0046bcb0(7);
        if ((RHActorField<unsigned>(this, 4) & 31) == 20)
        {
            RHUnk0047c420Message message;
            message.m_20 = 23;
            message.m_00 = value;
            message.m_1c = 3;
            ((RHHumanVirtualCalls *)((char *)this + 0x49c + RHActorField<int *>(this, 0x49c)[1]))->V024(&message);
        }
    }
}

// FUNCTION: GAME 0x0047c4c0
int RHElementActorHuman::FUN_0047c4c0(RHElementActorHuman *actor)
{
    if (((RHHumanVirtualCalls *)this)->V048() || RHActorField<undefined>(this, 0x1ce) || m_23c != 0)
        return 0;
    if (!actor || ((RHHumanVirtualCalls *)actor)->V048() || RHActorField<undefined>(actor, 0x1ce) || actor->m_23c != 0)
        return 0;
    void *first = RHActorField<void *>(RHActorField<void *>(this, 0x50), 0xe0);
    if ((undefined)(RHActorField<unsigned>(first, 0x30) >> 13) & 1)
        return 0;
    void *second = RHActorField<void *>(RHActorField<void *>(actor, 0x50), 0xe0);
    if ((undefined)(RHActorField<unsigned>(second, 0x30) >> 13) & 1)
        return 0;
    if ((RHActorField<unsigned>(this, 4) & 31) == 20 &&
        ((RHHumanVirtualCalls *)this)->V0f8() && !((RHHumanVirtualCalls *)actor)->V168())
        return 0;
    if ((RHActorField<unsigned>(actor, 4) & 31) == 20 &&
        ((RHHumanVirtualCalls *)actor)->V0f8() && !((RHHumanVirtualCalls *)this)->V168())
        return 0;
    first = RHActorField<void *>(RHActorField<void *>(this, 0x50), 0xe0);
    if (((undefined)(RHActorField<unsigned>(first, 0x30) >> 9) & 1) &&
        (RHActorField<int>(first, 0xf0) == 3 || RHActorField<int>(first, 0xf0) == 2))
        return 0;
    second = RHActorField<void *>(RHActorField<void *>(actor, 0x50), 0xe0);
    if (((undefined)(RHActorField<unsigned>(second, 0x30) >> 9) & 1) &&
        (RHActorField<int>(second, 0xf0) == 3 || RHActorField<int>(second, 0xf0) == 2))
        return 0;
    return 1;
}

// FUNCTION: GAME 0x0047d4c0
void RHHumanActorCalls::FUN_0047d4c0()
{
    RHElementActorHuman *actor = (RHElementActorHuman *)this;
    unsigned count = actor->m_260.count;
    RHElementActorHuman *other;
    if (count)
        other = (RHElementActorHuman *)((RHHumanOpponentNode *)actor->m_260.head->next)->value.m_actor;
    else
        other = 0;
    if (count)
    {
        if (other->m_260.count)
        {
            actor->m_288 = 1;
            actor->m_289 = 1;
            if (other->m_260.count &&
                ((RHHumanOpponentNode *)other->m_260.head->next)->value.m_actor == actor)
                other->m_288 = 0;
        }
    }
}

// Residual: the argument-load order and compare registers remain different after five source shapes.
// STUB: GAME 0x0047d520
void RHHumanActorCalls::FUN_0047d520(void *actor, int value)
{
    RHElementActorHuman *self = (RHElementActorHuman *)this;
    if (self->m_260.count == 0)
        return;
    if (((RHHumanOpponentNode *)self->m_260.head->next)->value.m_actor == actor)
    {
        self->m_290 = actor;
        self->m_28c = value;
    }
}

static inline RHElementActorHuman *RHHumanFirstOpponent(RHElementActorHuman *actor)
{
    return actor->m_260.count ? (RHElementActorHuman *)((RHHumanOpponentNode *)actor->m_260.head->next)->value.m_actor : 0;
}

// FUNCTION: GAME 0x0047d270
bool RHHumanActorCalls::FUN_0047d270(void *actor)
{
    RHElementActorHuman *self = (RHElementActorHuman *)this;
    unsigned count = self->m_260.count;
    for (unsigned i = 0; i < count; ++i)
    {
        RHHumanList &list = self->m_260;
        ((RHTitbitList *)&list)->At(i);
        if (actor == list.cursor->data)
        {
            ((RHTitbitList *)&list)->At(i);
            RHScriptNode *node = list.cursor;
            node->prev->next = node->next;
            node->next->prev = node->prev;
            ::operator delete(node);
            --list.count;
            list.valid = 1;
            self->FUN_0047ebc0();
            if (self->m_260.count != 0)
            {
                RHElementActorHuman *first = RHHumanFirstOpponent(self);
                if (first->m_260.count != 0)
                    FUN_0047d4c0();
            }
            else
                self->FUN_0047ca50();
            return true;
        }
    }
    return false;
}

// FUNCTION: GAME 0x0047ce70
bool RHElementActorHuman::FUN_0047ce70(RHElementActorHuman *actor, void *line)
{
    unsigned count = m_260.count;
    for (unsigned index = 0; index < count; ++index)
    {
        RHHumanList &opponents = m_260;
        ((RHTitbitList *)&opponents)->At(index);
        if (*(RHElementActorHuman *volatile *)&actor == ((RHHumanOpponentNode *)opponents.cursor)->value.m_actor)
        {
            if (index)
            {
                ((RHTitbitList *)&opponents)->At(index);
                RHHumanOpponent &selected = ((RHHumanOpponentNode *)opponents.cursor)->value;
                ((RHTitbitList *)&opponents)->At(0);
                RHHumanOpponentNode *first = (RHHumanOpponentNode *)opponents.cursor;
                RHHumanOpponent previous = first->value;
                first->value = selected;
                ((RHTitbitList *)&opponents)->At(index);
                ((RHHumanOpponentNode *)opponents.cursor)->value = previous;
                ((RHTitbitList *)&opponents)->At(0);
                ((RHHumanOpponentNode *)opponents.cursor)->value.m_line = line;
            }
            return false;
        }
    }
    RHHumanOpponent value;
    value.m_actor = actor;
    value.m_line = line;
    RHHumanList &opponents = m_260;
    ((RHHumanOpponentListCalls *)&opponents)->FUN_00486110(
        RHHumanOpponentIterator((RHHumanOpponentNode *)opponents.head->next), value);
    opponents.valid = 1;
    FUN_0047ebc0();
    if (m_260.count)
    {
        RHHumanOpponentNode *first = (RHHumanOpponentNode *)m_260.head->next;
        RHElementActorHuman *other = *(RHElementActorHuman *volatile *)&first->value.m_actor;
        if (other->m_260.count)
            ((RHHumanActorCalls *)this)->FUN_0047d4c0();
    }
    return true;
}

// FUNCTION: GAME 0x0047cf80
bool RHElementActorHuman::FUN_0047cf80(RHElementActorHuman *actor, void *line)
{
    unsigned count = m_260.count;
    for (unsigned index = 0; index < count; ++index)
    {
        RHHumanList &opponents = m_260;
        if (actor == RHHumanOpponentAt(opponents, index).m_actor)
        {
            RHHumanOpponentAt(opponents, index).m_line = line;
            return true;
        }
    }
    return false;
}

// FUNCTION: GAME 0x0047d1b0
void RHElementActorHuman::FUN_0047d1b0()
{
    unsigned count = m_260.count;
    for (unsigned index = 0; index < count; ++index)
    {
        RHHumanList &opponents = m_260;
        ((RHTitbitList *)&opponents)->At(index);
        RHHumanOpponent &opponent = ((RHHumanOpponentNode *)opponents.cursor)->value;
        RHElementActorHuman *other = (RHElementActorHuman *)opponent.m_actor;
        void *otherArea = RHActorField<void *>(RHActorField<void *>(other, 0x50), 0xe0);
        void *ownArea = RHActorField<void *>(RHActorField<void *>(this, 0x50), 0xe0);
        if (otherArea == ownArea)
        {
            if (opponent.m_line)
            {
clearLine:
                opponent.m_line = 0;
                other->FUN_0047cf80(this, 0);
            }
        }
        else if (!opponent.m_line || RHActorField<void *>(opponent.m_line, 0x1c) != ownArea ||
            RHActorField<void *>(RHActorField<void *>(opponent.m_line, 0x20), 0x1c) != otherArea)
        {
            void *ownLine = FUN_00484870(other);
            if (!ownLine)
                goto clearLine;
            void *otherLine = other->FUN_00484870(this);
            if (!otherLine || ownLine != RHActorField<void *>(otherLine, 0x20))
                goto clearLine;
            opponent.m_line = ownLine;
            other->FUN_0047cf80(this, otherLine);
        }
    }
}

static inline RHHumanOpponent &RHHumanPrunedOpponentAt(RHHumanList &list, int wanted)
{
    int size = list.count;
    if (list.valid)
    {
        if (wanted <= (size + 1) / 2)
            FUN_005c9010((RHUnk005c9010Iterator &)(list.cursor = list.head->next), wanted, std::bidirectional_iterator_tag());
        else
            FUN_005c9010((RHUnk005c9010Iterator &)(list.cursor = list.head), wanted - size, std::bidirectional_iterator_tag());
        list.valid = 0;
        list.index = wanted;
    }
    else
    {
        int previous = list.index;
        if (wanted != previous)
        {
            if (wanted < previous)
            {
                if (wanted < (previous + 1) / 2)
                    FUN_005c9010((RHUnk005c9010Iterator &)(list.cursor = list.head->next), wanted, std::bidirectional_iterator_tag());
                else
                    FUN_005c9010((RHUnk005c9010Iterator &)list.cursor, wanted - previous, std::bidirectional_iterator_tag());
            }
            else if (wanted < (previous + size) / 2)
                FUN_005c9010((RHUnk005c9010Iterator &)list.cursor, wanted - previous, std::bidirectional_iterator_tag());
            else
            {
                list.cursor = list.head;
                int distance = wanted - size;
                while (distance > 0) { list.cursor = list.cursor->next; --distance; }
                while (distance < 0) { list.cursor = list.cursor->prev; ++distance; }
            }
            list.index = wanted;
        }
    }
    return ((RHHumanOpponentNode *)list.cursor)->value;
}

// Parked: cached cursor address liveness adds a frame slot and changes traversal registers.
// STUB: GAME 0x0047cb00
void RHElementActorHuman::FUN_0047cb00()
{
    float maximum = m_25c->GetRange(3);
    bool changed = false;
    for (int index = (int)m_260.count - 1; index >= 0; --index)
    {
        RHHumanList &opponents = m_260;
        ((RHTitbitList *)&opponents)->At(index);
        RHElementActorHuman *other = (RHElementActorHuman *)opponents.cursor->data;
        float distance = ((RHUnk005fc3b0 *)&RHActorField<SBGeoPoint2D>(RHActorField<void *>(other, 0x50), 0x24).Unk005fc110(
            RHActorField<SBGeoPoint2D>(RHActorField<void *>(this, 0x50), 0x24)))->Unk005fc6a0(1.0f);
        if (distance > maximum &&
            (float)other->m_25c->GetRange(3) < distance)
        {
            RHHumanPrunedOpponentAt(opponents, index);
            RHScriptNode *node = opponents.cursor;
            node->prev->next = node->next;
            node->next->prev = node->prev;
            ::operator delete(node);
            --opponents.count;
            opponents.valid = 1;
            ((RHHumanActorCalls *)other)->FUN_0047d270(this);
            other->FUN_0047cd40();
            changed = true;
        }
    }
    if (changed)
        FUN_0047cd40();
}

// Parked: sequence pointer registers and message-construction scheduling differ.
// STUB: GAME 0x0047cd40
void RHElementActorHuman::FUN_0047cd40()
{
    if (m_260.count == 0)
    {
        void *sequence = RHActorField<void *>(this, 0x130);
        if (sequence && RHActorField<unsigned char>(sequence, 4) == 4)
            RHActorField<int>(sequence, 0x94) = RHActorField<int>(sequence, 0x94) == 0x12f ? 6 : 10;
        RHUnk00584d60 *event = new RHUnk00584d60(1, 0x33, this);
        RHActorField<RHSequenceManager *>(this, 0x5c)->Unk0058a940("", 0, event);
        if ((RHActorField<unsigned>(this, 4) & 0xf) == 0xc)
            ((RHHumanActorCalls *)this)->FUN_0049d780();
        else if ((RHActorField<unsigned>(this, 4) & 0x1f) == 0x14)
        {
            RHUnk0047c420Message message;
            message.m_20 = 0x18;
            *(unsigned short *)&message.m_00 = 0;
            message.m_1c = 0;
            int *base = RHActorField<int *>(this, 0x49c);
            ((RHHumanVirtualCalls *)((char *)this + 0x49c + base[1]))->V024(&message);
        }
    }
    else if ((unsigned)m_260.count >= 2)
        FUN_0047d670();
}

#include "RHJumpSector.h"
#include "RHActorMessage.h"
#include "RHMessenger.h"

// STUB: GAME 0x0047c600
bool RHElementActorHuman::EnterSwordFight(RHElementActorHuman *actor, bool single, RHUnk0051e1e0 *line)
{
    FUN_00485e00();
    if (!(unsigned char)FUN_0047c4c0(actor))
        return false;
    bool existing = FUN_0047d320(actor);
    if (!existing)
    {
        RHUnk00613e90 eyes;
        RHUnk00613e90 otherEyes;
        FUN_00478c20(eyes, 1);
        actor->FUN_00478c20(otherEyes, 1);
        if (fabs(m_50->m_c.z - actor->m_50->m_c.z) > 40.0f && m_50->m_dc != actor->m_50->m_dc)
            return false;
        float distance = m_50->m_c.FUN_005df550(actor->m_50->m_c).Norm();
        if (m_25c->GetRange(3) < distance || actor->m_25c->GetRange(3) < distance ||
            !m_64->FUN_004eff80(eyes, otherEyes, 2))
            return false;
        if (single == true && (m_260.count ||
            (actor->m_260.count && RHHumanFirstOpponent(actor)->m_260.count > 1)))
            return false;
        if (actor->IsRider() && actor->m_144 == 3)
            return false;
    }
    m_497 = 0;
    if (!actor->m_260.count)
    {
        RHUnk005866a0 *element = new RHUnk005866a0(1, 0x32, actor);
        element->Unk00586ed0(0x21, (int)this);
        element->Unk00586ed0(0x18, (int)(line ? line->m_other : 0));
        element->Unk00586e00(0x22, false);
        static_cast<RHSequenceManager *>(m_5c)->Unk0058a940("", 0, element);
    }
    else if (!existing)
    {
        for (unsigned index = 0; index < actor->m_260.count; ++index)
        {
            RHElementActorHuman *other = static_cast<RHElementActorHuman *>(RHHumanOpponentAt(actor->m_260, index).m_actor);
            if (other->m_260.count > 1)
            {
                ((RHHumanActorCalls *)other)->FUN_0047d270(actor);
                ((RHHumanActorCalls *)actor)->FUN_0047d270(other);
            }
        }
        if (m_260.count && actor->m_260.count)
        {
            RHElementActorHuman *fighter = DetectionCamp() == 0 ? this : actor;
            for (unsigned index = 0; index < fighter->m_260.count; ++index)
            {
                RHElementActorHuman *other = static_cast<RHElementActorHuman *>(RHHumanOpponentAt(fighter->m_260, index).m_actor);
                ((RHHumanActorCalls *)other)->FUN_0047d270(fighter);
                ((RHHumanActorCalls *)fighter)->FUN_0047d270(other);
            }
        }
    }
    actor->FUN_0047ce70(this, line ? line->m_other : 0);
    FUN_0047ce70(actor, line);
    if (m_elementType == 12)
    {
        RHUnk00546050()->RHUnk005460c0(RHUnk00549250(0x16, this, 0));
        static_cast<RHElementActorPC *>(this)->FUN_0049d6c0();
    }
    return true;
}

// STUB: GAME 0x0047d670
void RHElementActorHuman::FUN_0047d670()
{
    RHUnk004b1520List candidates;
    unsigned count = m_260.count;
    unsigned index = 0;
    if (count != 0)
    {
        do
        {
            m_260.GoTo(index);
            RHElementActorHuman *opponent = (RHElementActorHuman *)m_260.cursor->data;
            unsigned short heading = *(unsigned short *)((char *)m_50 + 0xd8);
            SBGeoVector2D direction =
                ((SBGeoPoint2D *)((char *)opponent->m_50 + 0x24))->Unk005fc110(
                    *(SBGeoPoint2D *)((char *)m_50 + 0x24));
            unsigned char angle = direction.FUN_005fcc50(0.57357645f);
            unsigned char difference = (unsigned char)(heading - angle) & 0xf;
            if (difference < 3 || difference > 0xd)
                candidates.FUN_00424410(candidates.end(), *(void *const *)&index);
            ++index;
        } while (index < count);
    }
    unsigned selected;
    if (candidates.Count() == 0)
    {
        float best = 1.0e15f;
        selected = 0;
        for (unsigned candidateIndex = 0; candidateIndex < count; ++candidateIndex)
        {
            m_260.GoTo(candidateIndex);
            RHElementActorHuman *opponent = (RHElementActorHuman *)m_260.cursor->data;
            SBGeoVector2D direction =
                ((SBGeoPoint2D *)((char *)opponent->m_50 + 0x24))->Unk005fc110(
                    *(SBGeoPoint2D *)((char *)m_50 + 0x24));
            float distance = direction.Unk005fc6a0(1.0f);
            if (distance < best)
            {
                best = distance;
                selected = candidateIndex;
            }
        }
    }
    else
    {
        candidates.GoTo(rand() % candidates.Count());
        selected = *(unsigned *)&candidates.m_0c.node->data;
    }
    if (selected != 0)
    {
        m_260.GoTo(0);
        RHScriptNode *first = m_260.cursor;
        m_260.GoTo(selected);
        RHScriptNode *chosen = m_260.cursor;
        void *actor = chosen->data;
        void *line = *(void **)((char *)chosen + 0xc);
        chosen->data = first->data;
        *(void **)((char *)chosen + 0xc) = *(void **)((char *)first + 0xc);
        m_260.GoTo(0);
        first = m_260.cursor;
        first->data = actor;
        *(void **)((char *)first + 0xc) = line;
        ((RHHumanActorCalls *)this)->FUN_0047d4c0();
    }
}

// FUNCTION: GAME 0x0047ca50
void RHElementActorHuman::FUN_0047ca50()
{
    unsigned count = m_260.count;
    for (unsigned index = 0; index < count; ++index)
    {
        RHHumanList &opponents = m_260;
        ((RHTitbitList *)&opponents)->At(index);
        ((RHHumanActorCalls *)opponents.cursor->data)->FUN_0047d270(this);
    }
    RHHumanList &opponents = m_260;
    RHScriptNode *sentinel = opponents.head;
    RHScriptNode *current = sentinel->next;
    while (current != sentinel)
    {
        RHScriptNode *previous = current;
        current = current->next;
        ((RHUnk0046eb30 *)&opponents)->erase(RHScriptIter(previous));
    }
    opponents.valid = 1;
    if (((RHHumanVirtualCalls *)this)->V048())
        return;
    struct Kind4 { unsigned value : 4; };
    struct Kind5 { unsigned value : 5; };
    if (((Kind4 *)((char *)this + 4))->value == 0xc)
        ((RHHumanActorCalls *)this)->FUN_0049d780();
    else if (((Kind5 *)((char *)this + 4))->value == 0x14)
    {
        ((RHArtificialIntelligence *)((char *)this + 0x49c + RHActorField<int *>(this, 0x49c)[1]))->DispatchWorldEvent(0x18);
    }
}

static inline RHHumanOpponent &RHHumanStrengthOpponentAt(RHHumanList &list, int wanted)
{
    int size = list.count;
    if (list.valid)
    {
        if (wanted <= (size + 1) / 2)
            FUN_005c9010((RHUnk005c9010Iterator &)RHHumanSetCursor(list, RHScriptIter(list.head->next)), wanted, std::bidirectional_iterator_tag());
        else
            FUN_005c9010((RHUnk005c9010Iterator &)RHHumanSetCursor(list, RHScriptIter(list.head)), wanted - size, std::bidirectional_iterator_tag());
        list.valid = 0;
        list.index = wanted;
    }
    else
    {
        int previous = list.index;
        if (wanted != previous)
        {
            if (wanted < previous)
            {
                if (wanted < (previous + 1) / 2)
                    FUN_005c9010((RHUnk005c9010Iterator &)RHHumanSetCursor(list, RHScriptIter(list.head->next)), wanted, std::bidirectional_iterator_tag());
                else
                    FUN_005c9010((RHUnk005c9010Iterator &)list.cursor, wanted - previous, std::bidirectional_iterator_tag());
            }
            else
            {
                if (wanted < (previous + size) / 2)
                {
                    int distance = wanted - previous;
                    while (distance > 0) { list.cursor = list.cursor->next; --distance; }
                    while (distance < 0) { list.cursor = list.cursor->prev; ++distance; }
                }
                else
                {
                    list.cursor = list.head;
                    int distance = wanted - size;
                    while (distance > 0) { list.cursor = list.cursor->next; --distance; }
                    while (distance < 0) { list.cursor = list.cursor->prev; ++distance; }
                }
            }
            list.index = wanted;
        }
    }
    return ((RHHumanOpponentNode *)list.cursor)->value;
}

// FUNCTION: GAME 0x0047d320
bool RHElementActorHuman::FUN_0047d320(RHElementActorHuman *actor)
{
    unsigned count = m_260.count;
    for (unsigned index = 0; index < count; ++index)
    {
        if (actor == RHHumanStrengthOpponentAt(m_260, index).m_actor)
            return true;
    }
    return false;
}

// FUNCTION: GAME 0x0047d560
bool RHElementActorHuman::FUN_0047d560()
{
    bool changed = false;
    RHUnk00585ea0 *event;
    if (m_28c != 0xb)
    {
        switch (m_28c)
        {
        case 0xc:
            event = new RHUnk00585ea0(1, 0x39, this, m_290);
            goto dispatch;
        case 0xd:
            event = new RHUnk00585ea0(1, 0x3a, this, m_290);
            goto dispatch;
        case 0xe:
            event = new RHUnk00585ea0(1, 0x35, this, m_290);
dispatch:
            RHActorField<RHSequenceManager *>(this, 0x5c)->Unk0058a940("", 0, event);
            changed = true;
        }
    }
    m_28c = 0xb;
    m_290 = 0;
    return changed;
}

// FUNCTION: GAME 0x00482150
void RHElementActorHuman::SetLifePoints(short value, RHElement *source, bool flag)
{
    if (((RHHumanVirtualCalls *)this)->V048())
        return;
    short amount = value;
    if (amount < 0)
        amount = 0;
    struct Kind4 { unsigned value : 4; };
    if (RHActorField<char>(g_unk0x6c0b3c, 0x5a) &&
        ((Kind4 *)((char *)this + 4))->value == 0xc)
    {
        short current = (short)((RHHumanVirtualCalls *)this)->V0cc();
        if ((short)amount < current && g_unk0x6c0691)
            return;
    }
    if (flag)
    {
        short current = (short)((RHHumanVirtualCalls *)this)->V0cc();
        if ((short)amount <= current)
        {
            unsigned short frame = *(unsigned short *)((char *)RHActorField<void *>(this, 0x50) + 0xde);
            RHUnk00613e90 point(0.0f, 0.0f, 2.0f);
            RHTitbits *context = g_unk0x6c10e8;
            context->AddTitbit(
                point, frame, (RHtitbitKind)4, (RHElement *)this, ((RHHumanVirtualCalls *)this)->V0cc() - amount, 0, false, -1);
        }
    }
    StoreLifePoints(m_496 ? 100 : amount);
    if (((RHHumanVirtualCalls *)this)->V048())
    {
        ((RHHumanVirtualCalls *)this)->V05c(source);
    }
}

// FUNCTION: GAME 0x00482240
unsigned short RHElementActorHuman::FUN_00482240(int index, RHElementActorHuman *other)
{
    RHUnk005fc3b0 point;
    RHSword *otherWeapon = other->m_25c;
    unsigned short chance = m_25c->GetStrikeCuttingEffect(index, this);
    if ((int)chance > (short)((RHHumanVirtualCalls *)other)->V0cc())
        chance = ((RHHumanVirtualCalls *)other)->V0cc();
    unsigned short adjustedChance;
    if (otherWeapon)
    {
        unsigned short opponentWeaponChance = ((RHHumanWeaponCalls *)otherWeapon)->FUN_005c1b70(
            other, this, RHActorField<RHHumanWeaponCalls *>(this, 0x25c)->FUN_005c1d70(index));
        int remaining = 100 - opponentWeaponChance;
        float adjusted = (float)remaining;
        adjusted *= chance;
        adjusted *= 0.01f;
        adjustedChance = (unsigned short)adjusted;
        if (adjustedChance > 0)
            chance = adjustedChance;
    }
    else
        adjustedChance = index;
    unsigned short weaponChance = RHActorField<RHHumanWeaponCalls *>(this, 0x25c)->FUN_005c1db0(index);
    if (otherWeapon)
    {
        unsigned short modifier = *(unsigned short *)(*(char **)((char *)otherWeapon + 4) + 0x12);
        weaponChance = (unsigned short)((float)(100 - modifier) * weaponChance * 0.01f);
        if (adjustedChance > 0)
            weaponChance = adjustedChance;
    }
    (void)point;
    return chance + weaponChance;
}

// FUNCTION: GAME 0x00483070
bool RHElementActorHuman::FUN_00483070(RHElementActorHuman *other)
{
    struct Kind3 { unsigned value : 3; };
    struct Kind4 { unsigned value : 4; };
    struct Kind5 { unsigned value : 5; };
    if (((Kind3 *)((char *)other + 4))->value != 4 || !RHActorField<char>(other, 0x12) || other == this ||
        RHActorField<char>(other, 0x1ce) || ((RHHumanVirtualCalls *)other)->V048() ||
        RHActorField<int>(RHActorField<void *>(other, 0x50), 0x8c) == 22 ||
        other->m_23c != 0)
        return false;
    if (((Kind5 *)((char *)other + 4))->value == 20 &&
        ((RHHumanVirtualCalls *)other)->V0f8() &&
        ((Kind4 *)((char *)this + 4))->value == 12 &&
        !((RHHumanVirtualCalls *)this)->V168())
        return false;
    RHUnk00613e90 first;
    RHUnk00613e90 second;
    ((RHElementActorHuman *)this)->FUN_00479320(first);
    ((RHElementActorHuman *)other)->FUN_00479320(second);
    typedef unsigned char (RHMalignityGeometryCalls::*Geometry)(const RHUnk00613e90 &, const RHUnk00613e90 &, int);
    Geometry geometry = (Geometry)&RHMalignityGeometryCalls::FUN_004eff80;
    if ((((RHMalignityGeometryCalls *)g_unk0x6c0a9c)->*geometry)(first, second, 1))
        return true;
    return false;
}

static inline unsigned short RHHumanScanHeading(void *actor)
{
    return RHActorField<unsigned short>(RHActorField<void *>(actor, 0x50), 0xd8);
}

// FUNCTION: GAME 0x00482390
void RHElementActorHuman::FUN_00482390(RHHumanList *result, int weaponData, bool alternate)
{
    RHActorField<RHHumanWeaponCalls *>(this, 0x25c)->FUN_005c1d70(weaponData);
    for (unsigned i = 0; i < (unsigned short)RHActorField<std::vector<RHElementActorHuman *> >(g_pEngine, 0x4918).size(); ++i)
    {
        RHElementActorHuman *candidate = RHActorField<std::vector<RHElementActorHuman *> >(g_pEngine, 0x4918)[(unsigned short)i];
        if (!FUN_00483070(candidate))
            continue;
        SBGeoVector2D delta;
        {
            SBGeoVector2D own(RHActorField<SBGeoVector2D>(RHActorField<void *>(this, 0x50), 0x24));
            delta = own;
        }
        {
            SBGeoVector2D other(RHActorField<SBGeoVector2D>(RHActorField<void *>(candidate, 0x50), 0x24));
            delta.FUN_005fc250(other);
        }
        if (delta.FUN_005fc700(1.0f) < 150.0f)
        {
            float distance = ((RHUnk005fc3b0 *)&delta)->Unk005fc6a0(1.0f);
            unsigned short reach = m_25c->GetStrikeMaximalDistance(weaponData);
            if (alternate && RHActorField<void *>(candidate, 0x134) &&
                RHActorField<int>(RHActorField<void *>(candidate, 0x134), 0x24) == 0x12f)
            {
                short facing = RHActorField<short>(RHActorField<void *>(this, 0x50), 0xd8);
                unsigned short turn = (((RHUnk005fc3b0 *)&delta)->FUN_005fcc50(1.0f) - facing + 16) % 16;
                float angle = turn * 5 * 3.1415927f;
                reach = angle / (RHActorField<RHHumanWeaponCalls *>(this, 0x25c)->FUN_005c1f50(weaponData) * 8.0f) +
                    reach + 10.0f;
            }
            if (reach >= distance)
            {
                ((std::list<RHElementActorHuman *> *)result)->push_back(candidate);
                result->valid = 1;
            }
        }
    }
}

// FUNCTION: GAME 0x00482600
void RHElementActorHuman::FUN_00482600(RHHumanList *result, int weaponData)
{
    unsigned side = RHActorField<RHHumanWeaponCalls *>(this, 0x25c)->FUN_005c1d70(weaponData);
    float facing = FUN_005fcdf0(RHHumanScanHeading(this));
    unsigned char first;
    unsigned char last;
    if (side == 1)
    {
        m_230 = RHActorField<RHHumanWeaponCalls *>(this, 0x25c)->FUN_005c1ed0(weaponData) + facing;
        m_238 = m_230 - 3.1415927f;
        first = FUN_005fcdb0(m_238);
        last = FUN_005fcdb0(m_230);
    }
    else
    {
        m_230 = facing - RHActorField<RHHumanWeaponCalls *>(this, 0x25c)->FUN_005c1ed0(weaponData);
        m_238 = m_230 + 3.1415927f;
        first = FUN_005fcdb0(m_230);
        last = FUN_005fcdb0(m_238);
    }
    m_234 = facing;
    for (unsigned i = 0; i < (unsigned short)RHActorField<std::vector<RHElementActorHuman *> >(g_pEngine, 0x4918).size(); ++i)
    {
        RHElementActorHuman *candidate = RHActorField<std::vector<RHElementActorHuman *> >(g_pEngine, 0x4918)[(unsigned short)i];
        if (!FUN_00483070(candidate))
            continue;
        SBGeoVector2D delta;
        {
            SBGeoVector2D other(RHActorField<SBGeoVector2D>(RHActorField<void *>(candidate, 0x50), 0x24));
            delta = other;
        }
        {
            SBGeoVector2D own(RHActorField<SBGeoVector2D>(RHActorField<void *>(this, 0x50), 0x24));
            delta.FUN_005fc250(own);
        }
        if (delta.FUN_005fc700(1.0f) < 150.0f)
        {
            float distance = ((RHUnk005fc3b0 *)&delta)->Unk005fc6a0(1.0f);
            if (RHActorField<RHHumanWeaponCalls *>(this, 0x25c)->FUN_005c1e80(weaponData) <= distance &&
                m_25c->GetStrikeMaximalDistance(weaponData) >= distance &&
                delta.IsBetween(first, last))
            {
                ((std::list<RHElementActorHuman *> *)result)->push_back(candidate);
                result->valid = 1;
            }
        }
    }
}

// FUNCTION: GAME 0x004828b0
void RHElementActorHuman::FUN_004828b0(RHHumanList *result, int weaponData)
{
    unsigned side = RHActorField<RHHumanWeaponCalls *>(this, 0x25c)->FUN_005c1d70(weaponData);
    float facing = FUN_005fcdf0(RHHumanScanHeading(this));
    unsigned char minimumAngle;
    unsigned char maximumAngle;
    if (side == 1)
    {
        m_230 = RHActorField<RHHumanWeaponCalls *>(this, 0x25c)->FUN_005c1ed0(weaponData) + facing;
        m_238 = facing - RHActorField<RHHumanWeaponCalls *>(this, 0x25c)->FUN_005c1f10(weaponData);
        minimumAngle = FUN_005fcdb0(m_238);
        maximumAngle = FUN_005fcdb0(m_230);
    }
    else
    {
        m_230 = facing - RHActorField<RHHumanWeaponCalls *>(this, 0x25c)->FUN_005c1ed0(weaponData);
        m_238 = RHActorField<RHHumanWeaponCalls *>(this, 0x25c)->FUN_005c1f10(weaponData) + facing;
        minimumAngle = FUN_005fcdb0(m_230);
        maximumAngle = FUN_005fcdb0(m_238);
    }
    m_234 = facing;
    for (unsigned long i = 0; i < (unsigned short)RHActorField<std::vector<RHElementActorHuman *> >(g_pEngine, 0x4918).size(); ++i)
    {
        RHElementActorHuman *candidate = RHActorField<std::vector<RHElementActorHuman *> >(g_pEngine, 0x4918)[(unsigned short)i];
        struct Kind3 { unsigned value : 3; };
        if (((Kind3 *)((char *)candidate + 4))->value != 4 ||
            RHActorField<char>(candidate, 0x12) != 1 || candidate == this || !candidate)
            continue;
        SBGeoVector2D delta;
        {
            SBGeoVector2D other(RHActorField<SBGeoVector2D>(RHActorField<void *>(candidate, 0x50), 0x24));
            delta = other;
        }
        {
            SBGeoVector2D own(RHActorField<SBGeoVector2D>(RHActorField<void *>(this, 0x50), 0x24));
            delta.FUN_005fc250(own);
        }
        if (delta.FUN_005fc700(1.0f) < 150.0f)
        {
            float distance = ((RHUnk005fc3b0 *)&delta)->Unk005fc6a0(1.0f);
            if (RHActorField<RHHumanWeaponCalls *>(this, 0x25c)->FUN_005c1e80(weaponData) <= distance &&
                m_25c->GetStrikeMaximalDistance(weaponData) >= distance &&
                delta.IsBetween(minimumAngle, maximumAngle))
            {
                ((std::list<RHElementActorHuman *> *)result)->push_back(candidate);
                result->valid = 1;
            }
        }
    }
}

#include "SBGeoVectorRotation.h"
#include "RHSword.h"

// FUNCTION: GAME 0x00482b90
void RHElementActorHuman::FUN_00482b90(RHHumanList *result, int weaponData)
{
    SBGeoVector2D direction;
    unsigned i = 0;
    SBGeoVector2D perpendicular;
    unsigned minimum = RHActorField<RHHumanWeaponCalls *>(this, 0x25c)->FUN_005c1e80(weaponData);
    unsigned maximum = m_25c->GetStrikeMaximalDistance(weaponData);
    unsigned width = RHActorField<RHSword *>(this, 0x25c)->FUN_005c1f90(weaponData);
    direction = FUN_004135b0();
    perpendicular = direction;
    ((RHEngineCameraRotationCalls *)&perpendicular)->FUN_005fc9a0(1.5707963705062866211f, 1.0f);
    ((RHUnk005fc3b0 *)&direction)->FUN_005fc7c0(1.0f);
    ((RHUnk005fc3b0 *)&perpendicular)->FUN_005fc7c0(1.0f);
    for (; i < (unsigned short)RHActorField<std::vector<RHElementActorHuman *> >(g_pEngine, 0x4918).size(); ++i)
    {
        RHElementActorHuman *candidate = RHActorField<std::vector<RHElementActorHuman *> >(g_pEngine, 0x4918)[(unsigned short)i];
        if (!FUN_00483070(candidate))
            continue;
        RHElementActorHuman *victim = candidate;
        SBGeoVector2D delta;
        {
            SBGeoVector2D other(RHActorField<SBGeoVector2D>(RHActorField<void *>(victim, 0x50), 0x24));
            delta = other;
        }
        {
            SBGeoVector2D own(RHActorField<SBGeoVector2D>(RHActorField<void *>(this, 0x50), 0x24));
            delta.FUN_005fc250(own);
        }
        if (delta.FUN_005fc700(1.0f) < 150.0f)
        {
            float along = delta.FUN_005fc660(direction);
            float across = delta.FUN_005fc660(perpendicular);
            if (minimum <= along && maximum >= along && (unsigned)abs((int)across) <= width / 2)
            {
                RHScriptNode *node = result->head;
                node->prev = ((RHUnk0046eb30 *)result)->Unk0059f720(node, node->prev);
                node = node->prev;
                RHScriptNode *previous = node->prev;
                *(RHScriptNode *volatile *)&previous->next = node;
                RHSequenceElement *const &payload = *(RHSequenceElement *const *)&victim;
                RHSeqList::CopyData((RHSequenceElement **)&node->data, &payload);
                unsigned count = result->count + 1;
                result->valid = 1;
                result->count = count;
            }
        }
    }
}

// Parked: the list-node access and nested vector/EH cleanup shape still differ.
// Parked: VC6 jump-threads the null first-opponent test that the target keeps.
// STUB: GAME 0x00482e50
void RHElementActorHuman::FUN_00482e50(RHHumanList *result, int weaponData)
{
    RHElementActorHuman *target = RHHumanFirstOpponent(this);
    if (target)
    {
        SBGeoVector2D delta;
        {
            SBGeoVector2D own(RHActorField<SBGeoVector2D>(RHActorField<void *>(this, 0x50), 0x24));
            delta = own;
        }
        {
            SBGeoVector2D other(RHActorField<SBGeoVector2D>(RHActorField<void *>(target, 0x50), 0x24));
            delta.FUN_005fc250(other);
        }
        float distance = ((RHUnk005fc3b0 *)&delta)->Unk005fc6a0(1.0f);
        if (RHActorField<RHHumanWeaponCalls *>(this, 0x25c)->FUN_005c1e80(weaponData) <= distance &&
            m_25c->GetStrikeMaximalDistance(weaponData) >= distance)
        {
            ((std::list<RHElementActorHuman *> *)result)->push_back(target);
            result->valid = 1;
        }
    }
}

// FUNCTION: GAME 0x00482fd0
void RHElementActorHuman::FUN_00482fd0(RHHumanList *result, int weaponData, bool alternate)
{
    unsigned type = m_25c->GetStrikeKind(weaponData);
    switch (type)
    {
    case 0: FUN_00482e50(result, weaponData); return;
    case 1: FUN_004828b0(result, weaponData); return;
    case 2:
    {
        FUN_00482b90(result, weaponData);
        return;
    }
    case 3:
    case 5: FUN_00482600(result, weaponData); return;
    case 4:
    case 6: FUN_00482390(result, weaponData, alternate); return;
    default: return;
    }
}

#include "RHElementActorCivilianCore.h"
#include "RHPortraitActorCalls.h"

// Parked: recovered action eligibility needs byte-local and branch-layout alignment.
// STUB: GAME 0x00483160
bool RHElementActorHuman::IsFocusable(const SBGeoPoint2D &point, RHElementActorPC *target, RHfocus type) const
{
    void *context = const_cast<SBGeoPoint2D *>(&point);
    if (!m_12 || (type != 5 && type != 16 && RHActorField<unsigned>(g_pEngine, 0x4a00) > 1))
        return false;
    RHHumanVirtualCalls *actor = (RHHumanVirtualCalls *)this;
    RHHumanVirtualCalls *other = (RHHumanVirtualCalls *)target;
    switch (type)
    {
    case 16:
    {
        bool armed = target->HasContextualAction(0x19) || target->HasContextualAction(0x1a);
        bool action17 = target->HasContextualAction(0x17);
        bool action1d = target->HasContextualAction(0x1d);
        bool action18 = target->HasContextualAction(0x18);
        bool action1b = target->HasContextualAction(0x1b);
        bool standing = !actor->V048() && m_kind5 == 20 && !actor->V0f8();
        if (!actor->V048())
            actor->V0f8();
        bool teamZero = actor->V130() == 0;
        if (armed && (RHElement::m_08 || !actor->V0f4()))
            return m_50->FUN_005b9e30(context, RHActorField<void *>(this, 0x54), RHActorField<bool>(this, 8));
        if (other->V0f8() && (RHElement::m_08 || (m_kind5 == 4 && ((RHElementActorCivilian *)this)->FUN_00470ca0())))
            return m_50->FUN_005b9e30(context, RHActorField<void *>(this, 0x54), RHActorField<bool>(this, 8));

        bool compatible = other->V168() || !actor->V0f8();
        bool available = !actor->V048() || (m_elementType == 4 && RHActorField<unsigned>(this, 0x4f0) > 0);
        bool permitted = RHElement::m_08 || (compatible && available);
        if ((action17 && permitted) || (action1d && (RHElement::m_08 || standing)))
            return m_50->FUN_005b9e30(context, RHActorField<void *>(this, 0x54), RHActorField<bool>(this, 8));
        if (action18 && (RHElement::m_08 || (!actor->V048() && m_kind5 != 4 && teamZero)))
            return m_50->FUN_005b9e30(context, RHActorField<void *>(this, 0x54), RHActorField<bool>(this, 8));
        if (action1b && (RHElement::m_08 || (m_elementType == 4 && !actor->V048() && !actor->V0f8() && !actor->V0f4())))
            return m_50->FUN_005b9e30(context, RHActorField<void *>(this, 0x54), RHActorField<bool>(this, 8));
        break;
    }
    case 3:
        if (!RHElement::m_08 && !actor->V048() && actor->V130() == 0 &&
            m_kind5 != 4 && m_1ce && (m_elementType != 12 || !((RHUnk005d73d0Actor *)this)->FUN_0049f510()) &&
            target->HasContextualAction(0x18))
            return m_50->FUN_005b9e30(context, RHActorField<void *>(this, 0x54), false);
        if (RHElement::m_08 || !FUN_004860b0() ||
            RHActorField<int>(RHActorField<void *>(this, 0x50), 0x8c) == 7 || RHActorField<short>(this, 0x23c) != 0 ||
            actor->V0f4() || RHActorField<char>(this, 0xa6) ||
            (!target->HasContextualAction(0x19) && !target->HasContextualAction(0x1a)))
            break;
        return m_50->FUN_005b9e30(context, RHActorField<void *>(this, 0x54), false);
    }
    return false;
}

// FUNCTION: GAME 0x00483500
bool RHElementActorHuman::FUN_004b26a0(const SBGeoPoint2D *point, unsigned short flags, RHElementActorPC *actor)
{
    if ((m_elementType == 12 || (m_kind5 == 20 && DetectionCamp() == actor->DetectionCamp())) &&
        IsUnconscious() && actor->HasContextualAction(0x18))
    {
        RHUnk00585ea0 *action = new RHUnk00585ea0(1, 0x4b, actor, this);
        float distance = RHActorInteractionDistance(actor->m_50, 0xbd);
        actor->FUN_0049ffe0(action, flags, (unsigned)distance, 0x28, 0, 0, 0);
        return true;
    }
    if ((IsDead() || IsUnconscious()) &&
        (actor->HasContextualAction(0x19) || actor->HasContextualAction(0x1a)) &&
        !IsHeavy())
    {
        RHUnk00585ea0 *action = new RHUnk00585ea0(1, 0x65, actor, this);
        float distance = RHActorInteractionDistance(actor->m_50, 0xb9);
        actor->FUN_0049ffe0(action, flags, (unsigned)distance, 0x27, 0, 0, 0x80000);
        return true;
    }
    return RHElementActor::FUN_004b26a0(point, flags, actor);
}

#define SBGEO_BOUNDINGBOX2D_VIEW
#include "RHActorSequenceStorage.h"

// FUNCTION: GAME 0x004837f0
RHUnk0045aaf0 *RHElementActorHuman::MouseFocus(RHElementActorPC *target)
{
    if (RHActorField<char>(this, 0x1ce) &&
        ((RHElementActorPC *)target)->HasContextualAction(0x18))
    {
        struct Kind4 { unsigned value : 4; };
        struct Kind5 { unsigned value : 5; };
        if (((Kind4 *)((char *)this + 4))->value == 12 ||
            ((Kind5 *)((char *)this + 4))->value == 20 &&
            ((RHHumanVirtualCalls *)this)->V130() == ((RHHumanVirtualCalls *)target)->V130())
        {
            RHUnk0045aaf0 *sequence = (RHUnk0045aaf0 *)((char *)this + 0x14);
            sequence->FUN_0045abc0(0x5d, 0, 0);
            RHActorField<char>(this, 0x92) = 1;
            RHActorField<int>(this, 0xa0) = 0;
            RHActorField<unsigned short>(this, 0xa4) = 2;
            return sequence;
        }
    }
    if ((RHActorField<char>(this, 0x1ce) || ((RHHumanVirtualCalls *)this)->V048()) &&
        (((RHElementActorPC *)target)->HasContextualAction(0x19) ||
         ((RHElementActorPC *)target)->HasContextualAction(0x1a)) &&
        RHActorField<int>(RHActorField<void *>(this, 0x50), 0x8c) != 7)
    {
        RHUnk0045aaf0 *sequence;
        if (((RHHumanVirtualCalls *)this)->V0f0())
        {
            sequence = (RHUnk0045aaf0 *)((char *)this + 0x14);
            sequence->FUN_0045abc0(0x5c, 0, 0);
        }
        else
        {
            sequence = (RHUnk0045aaf0 *)((char *)this + 0x14);
            sequence->FUN_0045abc0(0x5b, 0, 0);
            RHActorField<char>(this, 0x92) = 1;
            RHActorField<int>(this, 0xa0) = 0;
            RHActorField<unsigned short>(this, 0xa4) = 2;
        }
        return sequence;
    }
    return RHElementActor::MouseFocus(target);
}

// deferred: coupled to RHScript::StopActor pending reccmp #534.
void RHUnk0047ca50::Unk()
{
    RHElementActorHuman *actor = (RHElementActorHuman *)this;
    unsigned count = actor->m_260.count;
    for (unsigned i = 0; i < count; ++i)
    {
        ((RHTitbitList *)&actor->m_260)->At(i);
        ((RHHumanActorCalls *)actor->m_260.cursor->data)->FUN_0047d270(this);
    }
    RHHumanList &list = actor->m_260;
    RHScriptNode *sentinel = list.head;
    RHScriptNode *current = sentinel->next;
    while (current != sentinel)
    {
        RHScriptNode *previous = current;
        current = current->next;
        ((RHUnk0046eb30 *)&list)->erase(RHScriptIter(previous));
    }
    list.valid = 1;
    if (!((RHHumanVirtualCalls *)this)->V048())
    {
        unsigned type = RHActorField<unsigned>(this, 4);
        if ((type & 15) == 12)
            ((RHHumanActorCalls *)this)->FUN_0049d780();
        else if ((type & 31) == 20)
        {
            int *base = RHActorField<int *>(this, 0x49c);
            ((RHArtificialIntelligence *)((char *)this + 0x49c + base[1]))->DispatchWorldEvent(24);
        }
    }
}

// Parked: cached-cursor expansion and opponent-swap receiver scheduling differ.
// STUB: GAME 0x0047d920
void RHElementActorHuman::FUN_0047d920(RHElementActorHuman *actor)
{
    unsigned count = m_260.count;
    for (unsigned short i = 0; i < (unsigned short)count; ++i)
    {
        if (RHHumanOpponentAt(m_260, i).m_actor == actor)
        {
            ((RHTitbitList *)&m_260)->At(0);
            RHHumanOpponent &first = ((RHHumanOpponentNode *)m_260.cursor)->value;
            ((RHTitbitList *)&m_260)->At(i);
            RHHumanOpponent &selected = ((RHHumanOpponentNode *)m_260.cursor)->value;
            RHHumanOpponent previous = selected;
            selected = first;
            RHHumanOpponentAt(m_260, 0) = previous;
            ((RHHumanActorCalls *)this)->FUN_0047d4c0();
            return;
        }
    }
    if ((undefined)FUN_0047c4c0(actor))
    {
        RHUnk005866a0 *element = new RHUnk005866a0(1, 50, this);
        element->Unk00586ed0(33, (int)actor);
        element->Unk00586ed0(24, 0);
        element->Unk00586e00(34, false);
        RHActorField<RHSequenceManager *>(this, 0x5c)->Unk0058a940("", 0, element);
    }
}

static inline unsigned RHHumanSquaredDistance(const RHUnk00613e90 &delta)
{
    return (unsigned)(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
}

// STUB: GAME 0x0047dc00
void RHElementActorHuman::EvaluateSwordfight()
{
    RHElementActorHuman *opponent = RHHumanFirstOpponent(this);
    if (!m_260.count)
    {
        RHUnk00584d60 *end = new RHUnk00584d60(1, 0x33, this);
        static_cast<RHSequenceManager *>(m_5c)->Unk0058a940("", 0, end);
        return;
    }
    if (!opponent->m_260.count)
        return;

    RHUnk00613e90 ownEyes;
    RHUnk00613e90 otherEyes;
    FUN_00478c20(ownEyes, 1);
    opponent->FUN_00478c20(otherEyes, 1);
    bool separated = (float)fabs(m_50->m_c.z - opponent->m_50->m_c.z) > 40.0f && m_50->m_dc != opponent->m_50->m_dc;
    if (!separated)
    {
        float distance = m_50->m_c.FUN_005df550(opponent->m_50->m_c).Norm();
        separated = m_25c->GetRange(3) < distance || opponent->m_25c->GetRange(3) < distance ||
                    !m_64->FUN_004eff80(ownEyes, otherEyes, 2);
    }
    if (separated)
    {
        ((RHHumanActorCalls *)this)->FUN_0047d270(opponent);
        ((RHHumanActorCalls *)opponent)->FUN_0047d270(this);
        FUN_0047cd40();
        opponent->FUN_0047cd40();
        return;
    }
    if (m_1cc >= 100)
    {
        RHUnk00584d60 *end = new RHUnk00584d60(1, 0x44, this);
        static_cast<RHSequenceManager *>(m_5c)->Unk0058a940("", 0, end);
        return;
    }
    if (!m_134 || m_134->m_24 != 0x36)
        return;
    if (m_elementType == 12 && (int)m_260.count >= 2 && rand() % 3 == 0)
        FUN_0047d670();
    opponent = RHHumanFirstOpponent(this);
    if (RHHumanFirstOpponent(opponent) == this)
    {
        if (!m_288)
        {
            UpdateSwordfightDistance();
            return;
        }
        if (m_289)
            m_289 = 0;
        else if (rand() % 100 <= (unsigned short)m_28a || FUN_0047f420())
        {
            m_288 = 0;
            opponent->m_288 = 1;
            opponent->m_289 = 1;
            return;
        }
    }
    else if (rand() % 100 >= 10)
        return;

    unsigned range = m_25c->GetRange(2);
    if (RHHumanSquaredDistance(opponent->m_50->m_c.FUN_005df550(m_50->m_c)) > range * range)
    {
        UpdateSwordfightDistance();
        return;
    }
    if (m_elementType == 12 && !g_pEngine->FUN_0049b590(this))
    {
        int strike = FUN_00485240(false);
        if (strike)
        {
            RHUnk00585ea0 *action = new RHUnk00585ea0(1, strike, this, RHHumanFirstOpponent(this));
            RHSequenceManager::Instance()->Unk0058a940("", 0, action);
        }
    }
    SBGeoPoint2D destination;
    if (IsStepBackNeeded(destination))
    {
        RHUnk00588530 *move = new RHUnk00588530(1, 0x14, this, 6, destination, 0, 0.0f, 0x100);
        static_cast<RHSequenceManager *>(m_5c)->Unk0058a940("", 0, move);
    }
    else if (rand() & 1)
    {
        RHUnk00585ea0 *action = new RHUnk00585ea0(1, 0x37, this, opponent);
        static_cast<RHSequenceManager *>(m_5c)->Unk0058a940("", 0, action);
        ((RHHumanActorCalls *)opponent)->FUN_0047d520(this, 12);
    }
    else
    {
        RHUnk00585ea0 *action = new RHUnk00585ea0(1, 0x38, this, opponent);
        static_cast<RHSequenceManager *>(m_5c)->Unk0058a940("", 0, action);
        ((RHHumanActorCalls *)opponent)->FUN_0047d520(this, 13);
    }
}

RHUnk005fc3b0::RHUnk005fc3b0(const SBGeoPoint2D &point) : SBGeoVector2D(point) {}

// STUB: GAME 0x0047e1e0
bool RHElementActorHuman::UpdateSwordfightDistance()
{
    RHElementActorHuman *opponent = RHHumanFirstOpponent(this);
    if (m_elementType == 12)
    {
        RHElementActor *actor = this;
        if (actor ? g_pEngine->m_49f8.Unk004b8f80(actor, true) != -1 : g_pEngine->m_49f8.m_count != 0)
            return false;
    }
    if (m_kind5 == 20 && RHActorField<char>(this, 0xa39))
        return false;

    m_260.GoTo(0);
    void *line = ((RHHumanOpponentNode *)m_260.cursor)->value.m_line;
    SBGeoPoint2D origin(m_50->m_20);
    SBGeoPoint2D destination;
    if (line)
    {
        if (!opponent->FUN_00484a70(m_50->m_dc) || !FUN_00484bb0(destination, opponent, line) ||
            !(destination.Unk005fc110(origin).FUN_005fc700(1.0f) > 1.0f) ||
            !m_64->Unk004f9170(origin, destination, m_50->m_da, &m_50->Box()))
            return false;
        RHUnk00588530 *move = new RHUnk00588530(1, 0x14, this, 6, destination, 0, 0.0f, 0);
        RHSequenceManager::Instance()->Unk0058a940("", 0, move);
        return true;
    }

    RHUnk00613e90 delta = opponent->m_50->m_c;
    const RHUnk00613e90 &position = m_50->m_c;
    delta.x -= position.x;
    delta.y -= position.y;
    delta.z -= position.z;
    RHUnk005fc3b0 direction(opponent->m_50->m_20);
    direction.FUN_005fc250(SBGeoVector2D(m_50->m_20));
    float distance = (float)sqrt(delta.z * delta.z + delta.x * delta.x + delta.y * delta.y);
    bool retreat = false;
    float step;
    if (m_25c->GetRange(2) < distance && opponent->m_25c->GetRange(2) < distance && !m_497)
        step = (float)abs((short)m_50->FUN_005bddb0(0x38));
    else if (m_25c->GetRange(0) > distance)
    {
        step = (float)-abs((short)m_50->FUN_005bddb0(0x38));
        retreat = true;
    }
    else
        return false;
    if (step == 0.0f || (m_50->m_dc != opponent->m_50->m_dc && step <= 0.0f))
        return false;

    if (distance != 0.0f)
        direction.FUN_005fc4d0(step / distance);
    else
    {
        direction.Unk005fcd40(rand() % 16, 1.0f);
        direction.FUN_005fc4d0(step);
    }
    destination = origin;
    destination.FUN_005fc1e0(direction);
    bool reachable = g_unk0x6c0a9c->Unk004f9170(origin, destination, m_50->m_da, &m_50->Box());
    if (retreat && !reachable)
    {
        SBGeoBoundingBox2D box(m_50->Box());
        box.Translate(SBGeoVector2D(destination));
        if (g_unk0x6c0a9c->FUN_004f5e50(box, origin, m_50->m_da))
        {
            destination = box.FUN_00608f40();
            reachable = true;
        }
    }
    if (reachable)
    {
        RHUnk00588530 *move = new RHUnk00588530(1, 0x14, this, 6, destination, 0, 0.0f, 0);
        RHSequenceManager::Instance()->Unk0058a940("", 0, move);
    }
    return reachable;
}

// Parked: word narrowing and posture-result liveness still disagree after two bounded shapes.
// STUB: GAME 0x0047e7d0
unsigned long RHElementActorHuman::ReceiveSwordDamage(const RHSequenceElementDamage *element)
{
    unsigned long result = 0;
    const RHSword *weapon = element->GetSword();
    if (RHActorField<int>(this, 0x144) == 11 || RHActorField<int>(this, 0x144) == 10)
    {
        if ((RHActorField<int>(this, 0x144) == 10 && element->GetSwordStrike() != 12 && element->GetSwordStrike() != 13) ||
            RHActorField<int>(this, 0x144) == 11)
            return 4;
    }
    else if (RHActorField<RHHumanWeaponCalls *>(this, 0x25c))
    {
        unsigned short chance = RHActorField<RHHumanWeaponCalls *>(this, 0x25c)->FUN_005c1b70(
            this, element->GetOrigin(), RHActorField<RHHumanWeaponCalls *>(this, 0x25c)->FUN_005c1d70(element->GetSwordStrike()));
        if (rand() % 99 + 1 > chance)
        {
            chance = weapon->GetStrikeCuttingEffect(element->GetSwordStrike(), element->GetOrigin());
            if (chance > 0)
            {
                GetWounded(chance, element->GetOrigin());
                if (((RHHumanVirtualCalls *)this)->V048())
                {
                    unsigned count = m_status->m_entries[0].m_f4;
                    unsigned amount = 20;
                    unsigned other = static_cast<RHElementActorHuman *>(element->GetOrigin())
                        ->m_status->m_entries[0].m_f4;
                    if (count > other)
                        amount += count - other;
                    static_cast<RHElementActorHuman *>(element->GetOrigin())->AddExperience(RHHumanStatus::Fighting, amount);
                }
                result = 1;
            }
        }
        chance = RHActorField<unsigned short>(RHActorField<void *>(RHActorField<void *>(this, 0x25c), 4), 0x12);
        if (rand() % 99 + 1 > chance)
        {
            chance = ((RHHumanWeaponCalls *)weapon)->FUN_005c1db0(element->GetSwordStrike());
            if (chance > 0)
            {
                AddConcussionOfTheBrain(chance, element->GetOrigin());
                return result | 2;
            }
        }
    }
    else
        return 3;
    return result;
}

// FUNCTION: GAME 0x0047b660
void RHElementActorHuman::FUN_0047b660(const RHUnk00613e90 &point)
{
    int action = RHActorField<int>(this, 0x144);
    int state;
    CanShootWithBowAt(point, state, false);
    switch (state)
    {
    case 0:
        if (action == 5 && RHActorField<void *>(this, 0x134) &&
            RHActorField<int>(RHActorField<void *>(this, 0x134), 0x24) == 0x5c)
        {
            RHUnk00584d60 *element = new RHUnk00584d60(1, 0x21, this);
            RHSequenceManager::Instance()->Unk0058a940("", 0, element);
        }
        break;
    case 1:
        if (action == 4 && RHActorField<void *>(this, 0x134) &&
            RHActorField<int>(RHActorField<void *>(this, 0x134), 0x24) == 0x59)
        {
            RHUnk00584d60 *element = new RHUnk00584d60(1, 0x22, this);
            RHSequenceManager::Instance()->Unk0058a940("", 0, element);
        }
        break;
    }
}

// FUNCTION: GAME 0x0047e9a0
void RHElementActorHuman::GetWounded(unsigned long amount, RHElement *source)
{
    SetLifePoints(GetLifePoints() - amount, source, true);
}

// FUNCTION: GAME 0x0047e9d0
void RHElementActorHuman::ReceivePiercingDamage(const RHSequenceElementDamage *element)
{
    unsigned short value = element->m_68;
    GetWounded(value, element->GetOrigin());
    value = element->m_6a;
    AddConcussionOfTheBrain(value, element->GetOrigin());
}

// FUNCTION: GAME 0x00470180
unsigned short RHElementActorHuman::GetFightingAbility()
{
    return 0;
}

static inline void AdvanceOpponent(RHScriptNode *&node, int distance)
{
    for (; distance > 0; --distance)
        node = node->next;
    for (; distance < 0; ++distance)
        node = node->prev;
}

// TEMPLATE: GAME 0x005c8e40 FOLDED
// ?GoTo@RHHumanList@@QAEXH@Z
void RHHumanList::GoTo(int wanted)
{
    int size = count;
    if (valid)
    {
        if (wanted <= (size + 1) / 2)
        {
            cursor = head->next;
            AdvanceOpponent(cursor, wanted);
        }
        else
        {
            cursor = head;
            AdvanceOpponent(cursor, wanted - size);
        }
        valid = false;
        index = wanted;
    }
    else
    {
        int previous = index;
        if (wanted != previous)
        {
            if (wanted < previous)
            {
                if (wanted < (previous + 1) / 2)
                {
                    cursor = head->next;
                    AdvanceOpponent(cursor, wanted);
                }
                else
                    AdvanceOpponent(cursor, wanted - previous);
            }
            else
            {
                if (wanted < (previous + size) / 2)
                    AdvanceOpponent(cursor, wanted - previous);
                else
                {
                    cursor = head;
                    AdvanceOpponent(cursor, wanted - size);
                }
            }
            index = wanted;
        }
    }
}

// FUNCTION: GAME 0x0047ea20
unsigned short RHElementActorHuman::FUN_0047ea20()
{
    unsigned short total = 0;
    unsigned count = m_260.count;
    for (unsigned i = 0; i < count; ++i)
        total += static_cast<RHElementActorHuman *>(RHHumanStrengthOpponentAt(m_260, i).m_actor)->GetFightingAbility();
    return total;
}

// FUNCTION: GAME 0x0047ebc0
void RHElementActorHuman::FUN_0047ebc0()
{
    unsigned short own = GetFightingAbility();
    unsigned short other = FUN_0047ea20();
    if (own == other)
        m_28a = 50;
    else
        m_28a = own * 100 / (own + other);
}

// STUB: GAME 0x0047ec10
bool RHElementActorHuman::IsStepBackNeeded(SBGeoPoint2D &destination)
{
    if (m_elementType == 12)
    {
        RHEngine *engine = g_pEngine;
        RHElementActor *actor = this;
        bool listed;
        if (actor)
            listed = engine->m_49f8.Unk004b8f80(actor, true) != -1;
        else
            listed = engine->m_49f8.m_count != 0;
        if (listed)
            return false;
    }
    if (m_kind5 == 20)
        return false;
    if (IsInLineFormation())
        return false;

    unsigned short threat = 0;
    RHElementActorHuman *principal = m_260.count ? static_cast<RHElementActorHuman *>(m_260.head->next->data) : 0;
    unsigned short opponents = principal->FUN_0047ea20();
    SBGeoVector2D front = FUN_004135b0();
    RHUnk005fc3b0 displacement;
    RHUnk00613e90 separation;
    unsigned ownRange = m_25c->GetRange(2);
    unsigned count = m_260.count;
    unsigned i = 0;
    if (i < count)
    {
        do
        {
            RHElementActorHuman *opponent = static_cast<RHElementActorHuman *>(m_260.At(i));
            separation = opponent->m_50->m_c.FUN_005df550(m_50->m_c);
            displacement.Set((float)(double)separation.x, (float)(double)separation.y);
            if (front.FUN_005fc660(displacement) >= 0.0f)
            {
                unsigned range = opponent->m_25c->GetRange(2);
                range = ownRange > range ? ownRange : range;
                unsigned rangeSquared = range * range;
                if (displacement.Unk005fc6d0(1.0f) <= (float)rangeSquared)
                    threat += opponent->GetFightingAbility();
                else
                    ++threat;
            }
        } while (++i < count);
    }
    if (rand() % 100 * threat <= opponents * 100)
        return false;

    front.FUN_005fc4d0((float)-abs((short)m_50->FUN_005bddb0(0x38)));
    destination = m_50->m_20.Unk005fc190(front);
    if (!m_64->Unk004f9170(m_50->m_20, destination, m_50->m_da, &m_50->Box()))
        return false;
    return true;
}

// STUB: GAME 0x0047ef70
void RHElementActorHuman::FUN_0047ef70()
{
    SBGeoPoint2D position;
    SBGeoVector2D extent;
    if ((RHActorField<unsigned>(this, 4) & 15) == 4)
        return;
    position = RHActorField<SBGeoPoint2D>(RHActorField<void *>(this, 0x50), 0x24);
    memcpy(m_1d0, &position, sizeof(position));
    void *info = RHActorField<void *>(this, 0x50);
    RHActorField<unsigned short>(this, 0x1dc) = RHActorField<unsigned short>(info, 0xde);
    RHActorField<void *>(this, 0x1d8) = RHActorField<void *>(info, 0xe0);
    RHActorField<short>(this, 0x1e6) = (short)RHActorField<float>(info, 0x18);
    void *area = RHActorField<void *>(info, 0xe0);
    if (!(((unsigned char)(RHActorField<unsigned>(area, 0x30) >> 13) & 1) && area) &&
        RHActorField<char>(this, 0x12))
    {
        RHOrder *order = RHActorField<RHOrder *>(this, 0x134);
        int command = order == 0 ? 0x11b : order->m_24;
        switch (command)
        {
        case 0: case 1: case 3: case 0x0e:
        case 0x55: case 0x56: case 0x57: case 0x58: case 0x59:
        case 0x5a: case 0x5b: case 0x5c: case 0x5d: case 0x5e:
        case 0x9e: case 0x9f: case 0xa0: case 0x124: case 0x125:
            RHActorField<unsigned short>(this, 0x1e4) = 15;
            return;
        case 0x1e:
            RHActorField<unsigned short>(this, 0x1e4) = 80;
            break;
        case 2: case 4: case 5: case 6: case 7: case 8: case 0x0d:
        case 0x0f: case 0x10: case 0x11: case 0x12: case 0x13:
        case 0x14: case 0x15: case 0x16: case 0x17: case 0x18:
        case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27:
        case 0x31: case 0x32: case 0x51: case 0x52:
        case 0xff: case 0x100: case 0x127: case 0x12f:
            switch (RHActorField<unsigned>(info, 0xfc))
            {
            case 0: case 2: case 7:
                RHActorField<unsigned short>(this, 0x1e4) = 20;
                break;
            case 1: case 3: case 6:
                RHActorField<unsigned short>(this, 0x1e4) = 40;
                break;
            case 4:
                RHActorField<unsigned short>(this, 0x1e4) = 10;
                break;
            case 5:
                RHActorField<unsigned short>(this, 0x1e4) = 200;
                break;
            }
            break;
        case 0x3b: case 0x3c: case 0x3d: case 0x3e: case 0x3f:
        case 0x40: case 0x41: case 0x42: case 0x43: case 0x44:
        case 0x45: case 0x46: case 0x47: case 0x48: case 0x49:
        case 0x4a: case 0x4b: case 0x4c: case 0x4d: case 0x4e:
        case 0x4f: case 0x60: case 0x64:
            RHActorField<unsigned short>(this, 0x1e4) = 200;
            break;
        case 9: case 0x0a: case 0x0b: case 0x0c:
        case 0x33: case 0x53: case 0x54:
        case 0x126: case 0x128: case 0x129: case 0x130:
            switch (RHActorField<unsigned>(info, 0xfc))
            {
            case 0:
                RHActorField<unsigned short>(this, 0x1e4) = 70;
                break;
            case 1: case 3: case 6:
                RHActorField<unsigned short>(this, 0x1e4) = 150;
                break;
            case 2: case 7:
                RHActorField<unsigned short>(this, 0x1e4) = 75;
                break;
            case 4:
                RHActorField<unsigned short>(this, 0x1e4) = 50;
                break;
            case 5:
                RHActorField<unsigned short>(this, 0x1e4) = 400;
                break;
            }
            break;
        case 0x7f: case 0xbc:
            switch (RHActorField<unsigned>(info, 0xfc))
            {
            case 0: case 2: case 7: case 10:
                RHActorField<unsigned short>(this, 0x1e4) = 50;
                break;
            case 1: case 3: case 6:
                RHActorField<unsigned short>(this, 0x1e4) = 100;
                break;
            case 4:
                RHActorField<unsigned short>(this, 0x1e4) = 30;
                break;
            case 5:
                RHActorField<unsigned short>(this, 0x1e4) = 300;
                break;
            }
            break;
        case 0x1b: case 0x21: case 0x62:
            RHActorField<unsigned short>(this, 0x1e4) = 50;
            break;
        default:
            RHActorField<unsigned short>(this, 0x1e4) = 0;
            break;
        }
        int amount = RHActorField<unsigned short>(this, 0x1e4);
        float height = (float)amount * 0.57357645f + 100.0f;
        extent.Set((float)(amount + 100), height);
        RHActorField<SBGeoBoundingBox2D>(this, 0x1ec).FUN_00609050(
            position.FUN_005fc200(extent), position.Unk005fc190(extent));
    }
    else
        RHActorField<unsigned short>(this, 0x1e4) = 0;
}

// FUNCTION: GAME 0x004838f0
int RHElementActorHuman::FUN_004838f0(bool alternate)
{
    switch (RHActorField<int>(RHActorField<void *>(this, 0x50), 0x8c))
    {
    case 1:
    case 6:
    case 8:
    case 11:
    case 14:
    case 15:
    case 19:
    case 21:
    case 23:
    case 24:
        switch (RHActorField<unsigned>(this, 0x144))
        {
        case 0:
        case 1:
        case 2:
        case 3:
        case 12:
        case 14:
        case 16:
        case 17:
            return alternate ? 0x137 : 0x133;
        case 4:
        case 5:
        case 6:
            return alternate ? 0x138 : 0x134;
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 15:
            return alternate ? 0x139 : 0x135;
        case 13:
            break;
        }
        return alternate ? 0x137 : 0x133;
    case 10:
    case 20:
    case 22:
        return alternate ? 0x13a : 0x136;
    default:
        return 0x11b;
    }
}

#include "RHUnk00571160Position.h"

DECOMP_SIZE_ASSERT(RHUnk00571160Position, 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHSequenceElement, m_5c) == 0x5c)
DECOMP_STATIC_ASSERT(offsetof(RHElementActor, m_144) == 0x144)

// STUB: GAME 0x004839d0
int RHElementActorHuman::ExecuteFallingHit(RHOrder *order, int animation, bool inPlace)
{
    if (inPlace)
    {
        int result = m_50->PerformAction(order, animation, 0, false);
        if (result == 0 || result == 3)
            FUN_00462940(IsDead() ? 13 : 3);
        return result;
    }
    if (m_148)
    {
        m_130->m_5c = 0;
        RHUnk005fc3b0 direction;
        RHElement *target = order->m_30;
        if (target)
        {
            if ((target->m_04 & 7) == 4)
            {
                RHElementActorHuman *human = static_cast<RHElementActorHuman *>(target);
                if (human->IsRider() && human->m_134 && human->m_134->m_24 == 0x122)
                    direction.Unk005fcd40(human->m_50->m_d4, 0.57357645f);
                else
                {
                    const SBGeoPoint2D &source = order->m_30->m_50->m_20;
                    direction.SBGeoVector2D::operator=(m_50->m_20.Unk005fc110(source));
                }
            }
            else
            {
                const SBGeoPoint2D &source = target->m_50->m_20;
                const SBGeoPoint2D &origin = m_50->m_20;
                direction.SBGeoVector2D::operator=(origin.Unk005fc110(source));
            }
        }
        else
        {
            direction.Unk005fcd40((m_50->m_d4 - 8) & 15, 0.57357645f);
        }
        RHUnk00571160Position position;
        m_50->GetPosition(position);
        direction.FUN_005fc4d0(30.0 / direction.Unk005fc6a0(1.0f));
        m_50->SetHeading((direction.FUN_005fcc50(1.0f) + 8) % 16);
        unsigned short heading = ((direction.FUN_005fcc50(1.0f) + 8) % 16) & 15;
        m_50->SetHeadingInstantly(heading);
        m_50->ReadyForTakeOff(animation, position, &direction, m_50->Box(), 0);
    }
    int result = m_50->PerformFlight(order, animation, 0, 0, false);
    switch (result)
    {
    case 3:
        FUN_00462940(IsDead() ? 13 : 3);
        FUN_0046ea20();
        break;
    case 1:
        Unk0046bcf0(9, 2);
        break;
    }
    RHElement *target = order->m_30;
    if (target)
        ApplyDominoEffect(target);
    return result;
}

// FUNCTION: GAME 0x00483c90
void RHElementActorHuman::TranslateHitDamage(RHSequenceElementDamage *damage)
{
    RHActorTranslationSequenceCalls *sequence = reinterpret_cast<RHActorTranslationSequenceCalls *>(damage);
    switch (RHActorField<int>(RHActorField<void *>(this, 0x50), 0x8c))
    {
    case 3: case 7: case 9: case 12: case 13: case 16: case 17: case 18:
        sequence->SetState(0, true);
        return;
    }
    SayOuch();
    RHOrder *order = new RHOrder;
    order->m_24 = FUN_004838f0(damage->FUN_005864e0());
    order->m_2a = 0;
    order->m_30 = damage->GetOrigin();
    sequence->FUN_00585970(order);
    TranslateRoll(damage);
}

#include "RHSectorProductionPC.h"

// FUNCTION: GAME 0x00484050
int RHElementActorHuman::ExecuteFallingPushed(RHOrder *order, int animation)
{
    if (m_148)
    {
        RHSequenceElement &current = *m_130;
        current.m_5c = 0;
        const RHSequenceElementDamage *source;
        SBGeoVector2D direction(static_cast<RHElementActor *>(
            (source = static_cast<const RHSequenceElementDamage *>(order->m_38))->GetOrigin())->FUN_004135b0());
        const SBGeoPoint2D &origin = source->GetOrigin()->m_50->m_20;
        const SBGeoVector2D &separation = SBGeoVector2D(origin, m_50->m_20);
        float distance = separation.FUN_005fc660(static_cast<RHElementActor *>(source->GetOrigin())->FUN_004135b0());

        int strike = source->GetSwordStrike();
        if (strike == 9)
        {
            direction.FUN_005fc4d0(source->GetSword()->FUN_005c1f90(strike));
        }
        else
        {
            switch (source->GetSword()->GetStrikeKind(strike))
            {
            case 4:
            case 6:
            {
                const SBGeoPoint2D &origin = source->GetOrigin()->m_50->m_20;
                direction = SBGeoVector2D(origin, m_50->m_20);
                direction.FUN_005fc7c0(1.0f);
                unsigned long reach = source->GetSword()->GetStrikeMaximalDistance(source->GetSwordStrike());
                direction.FUN_005fc4d0(double(reach) - distance);
                break;
            }
            case 2:
            {
                unsigned long reach = source->GetSword()->GetStrikeMaximalDistance(source->GetSwordStrike());
                direction.FUN_005fc4d0(double(reach) - distance);
                break;
            }
            }
        }

        unsigned short heading = (direction.FUN_005fcc50(1.0f) + 8) % 16;
        m_50->SetHeading(heading);
        unsigned short instantHeading = (direction.FUN_005fcc50(1.0f) + 8) % 16;
        RHPositionInterface &spritePosition = *(RHPositionInterface *)((char *)m_50 + 4);
        spritePosition.m_d4 = instantHeading & 15;
        spritePosition.m_d6 = instantHeading & 15;
        if (IsRider())
        {
            direction.m_x = 0.0f;
            direction.m_y = 0.0f;
        }
        RHUnk00571160Position position;
        m_50->RHPositionInterface::GetPosition(position);
        const SBGeoBoundingBox2D &bounds = *m_50->Unk0055fa10(3);
        m_50->ReadyForTakeOff(animation, position, &direction, bounds, 0);
    }

    RHOrder *flightOrder = order;
    int flightAnimation = animation;
    int result = m_50->RHSprite::PerformFlight(flightOrder, flightAnimation, 0, 0, false);
    switch (result)
    {
    case 3:
        Unk0046bcf0(IsDead() ? 13 : 3, 7);
        FUN_0046ea20();
        break;
    case 1:
        Unk0046bcf0(9, 7);
        break;
    }
    RHElement *target = flightOrder->m_30;
    ApplyDominoEffect(target);
    return result;
}

// FUNCTION: GAME 0x00484360
void RHSectorProductionPC::FUN_00484360(int amount)
{
    short value = ((RHHumanVirtualCalls *)this)->V0cc() + amount;
    if (value > 100)
        ((RHHumanVirtualCalls *)this)->V0d4(100, 0, true);
    else
        ((RHHumanVirtualCalls *)this)->V0d4(value, 0, true);
}

// Parked: neutral-constant lifetime changes the frame and switch scheduling; two complete shapes exhausted.
// STUB: GAME 0x00483d90
void RHElementActorHuman::TranslatePushDamage(RHSequenceElementDamage *damage, unsigned long flags)
{
    RHActorTranslationSequenceCalls *sequence = reinterpret_cast<RHActorTranslationSequenceCalls *>(damage);
    int third = 0x11b;
    int second = third;
    int first;
    SayOuch();
    if (((RHHumanVirtualCalls *)this)->V0f4() && ((RHHumanVirtualCalls *)this)->V048())
        first = 0x29;
    else
    {
        switch (RHActorField<int>(RHActorField<void *>(this, 0x50), 0x8c))
        {
        case 1: case 6: case 8: case 11: case 14: case 15:
        case 19: case 21: case 23: case 24:
            switch (RHActorField<unsigned>(this, 0x144))
            {
            case 0: case 1: case 2: case 3: case 12: case 13: case 14: case 16: case 17:
                first = 0x13b; second = 0x31; break;
            case 4: case 5: case 6:
                first = 0x13c; second = 0x75; break;
            case 7: case 8: case 9: case 10: case 11: case 15:
                first = 0x13d; second = 0x6e; third = 0x67; break;
            default:
                return;
            }
            break;
        case 10: case 20: case 22:
            first = 0x13e;
            break;
        case 4: case 5:
            TranslateLadderWallFall(damage);
            return;
        default:
            if (((RHHumanVirtualCalls *)this)->V048())
                ((RHHumanVirtualCalls *)this)->V044(12);
            else if (RHActorField<char>(this, 0x1ce))
                ((RHHumanVirtualCalls *)this)->V044(3);
            return;
        }
    }
    RHOrder *order = new RHOrder;
    order->m_24 = first;
    order->m_2a = 0;
    order->m_30 = damage->GetOrigin();
    sequence->FUN_00585970(order);
    if (!((RHHumanVirtualCalls *)this)->V048() && !RHActorField<char>(this, 0x1ce) && (flags & 2))
    {
        order = new RHOrder;
        order->m_24 = second;
        order->m_2a = 0;
        order->m_30 = damage->GetOrigin();
        sequence->FUN_00585970(order);
        if (third != 0x11b && RHActorField<unsigned short>(this, 0x1c8) > 40)
        {
            order = new RHOrder;
            order->m_24 = third;
            order->m_2a = 0;
            order->m_30 = damage->GetOrigin();
            sequence->FUN_00585970(order);
        }
    }
    TranslateRoll(damage);
}

// FUNCTION: GAME 0x00484610
void RHElementActorHuman::TranslateRoll(RHSequenceElement *element)
{
    RHSightObstacle *area = static_cast<RHSightObstacle *>(m_50->m_e8);
    SBGeoPoint2D point;
    if (IsRollNeeded(area) && FindRollPoint(point, area, false))
    {
        RHOrder *order = new RHOrder;
        order->m_24 = 0x7f;
        RHActorField<SBGeoPoint2D>(order, 0x14) = point;
        reinterpret_cast<RHUnk00584d60 *>(element)->FUN_00585970(order);
    }
}

#include "RHPathQueryCalls.h"

// FUNCTION: GAME 0x004847c0
void *RHElementActorHuman::FUN_004847c0(float maximum, void *filter) const
{
    void *area = RHActorField<void *>(RHActorField<void *>((void *)this, 0x50), 0xe0);
    float nearest = 1.0e15f;
    void *result = 0;
    unsigned count = RHActorField<unsigned>(area, 0xd0);
    for (unsigned index = 0; index < count; ++index)
    {
        RHHumanList &list = RHActorField<RHHumanList>(area, 0xc8);
        ((RHPathQueryCalls *)&list)->FUN_005c8e40(index);
        void *entry = list.cursor->data;
        if (!filter || RHActorField<void *>(RHActorField<void *>(entry, 0x20), 0x1c) == filter)
        {
            float distance = ((RHUnk0042fde0 *)((char *)entry + 4))->FUN_0060b7a0(
                RHActorField<SBGeoPoint2D>(RHActorField<void *>((void *)this, 0x50), 0x24));
            if (distance < nearest && distance < maximum)
            {
                nearest = distance;
                result = entry;
            }
        }
    }
    return result;
}


inline float RHHumanJumpHeight(void *line)
{
    return RHActorField<float>(line, 0x30);
}

inline void *RHHumanSector(const RHElementActorHuman *actor)
{
    return RHActorField<void *>(RHActorField<void *>((void *)actor, 0x50), 0xe0);
}

inline const SBGeoPoint2D &RHHumanPosition(const RHElementActorHuman *actor)
{
    return RHActorField<SBGeoPoint2D>(RHActorField<void *>((void *)actor, 0x50), 0x24);
}

inline void RHHumanJumpCenter(void *line, SBGeoPoint2D &center)
{
    center.m_x = (RHActorField<float>(line, 0x0c) + RHActorField<float>(line, 4)) * 0.5f;
    center.m_y = (RHActorField<float>(line, 0x10) + RHActorField<float>(line, 8)) * 0.5f;
}

// FUNCTION: GAME 0x00484870
void *RHElementActorHuman::FUN_00484870(RHElementActorHuman *actor)
{
    void *sector = RHActorField<void *>(RHActorField<void *>(this, 0x50), 0xe0);
    if (sector == RHActorField<void *>(RHActorField<void *>(actor, 0x50), 0xe0))
        return 0;
    float maximum = m_25c->GetRange(2);
    void *line = actor->FUN_004847c0(maximum, RHHumanSector(this));
    if (!line)
        return 0;
    void *linked = RHActorField<void *>(line, 0x20);
    if ((float)fabs(RHHumanJumpHeight(linked) - RHHumanJumpHeight(line)) > 40.0f)
        return 0;
    SBGeoPoint2D first;
    SBGeoPoint2D second;
    RHHumanJumpCenter(linked, second);
    RHHumanJumpCenter(line, first);
    if (((RHUnk0042fde0 *)((char *)line + 4))->FUN_0060b7a0(RHHumanPosition(actor)) +
        ((RHUnk005fc3b0 *)&second.Unk005fc110(first))->Unk005fc6a0(1.0f) > maximum)
        return 0;
    return linked;
}

// FUNCTION: GAME 0x00484a70
int RHElementActorHuman::FUN_00484a70(void *value)
{
    unsigned count = m_260.count;
    int result = 0;
    if (count != 0)
    {
        for (int i = 0; i < count; ++i)
        {
            void *actor = RHHumanOpponentAt(m_260, i).m_actor;
            if (RHActorField<void *>(RHActorField<void *>(actor, 0x50), 0xe0) == value)
                ++result;
        }
    }
    return result;
}

static inline bool RHHumanLongerDisplacement(const SBGeoVector2D &first, const SBGeoVector2D &second)
{
    return first.Unk005fc6d0(1.0f) > second.Unk005fc6d0(1.0f);
}

// STUB: GAME 0x00484bb0
bool RHElementActorHuman::FUN_00484bb0(SBGeoPoint2D &result, RHElementActorHuman *actor, void *line)
{
    unsigned count = actor->m_260.count;
    void *area = m_50->m_dc;
    RHUnk0042fde0 *segment = (RHUnk0042fde0 *)((char *)line + 4);
    SBGeoVector2D direction = segment->FUN_0042fde0();
    const float margin = g_unk0x006774e4 / direction.Unk005fc6a0(1.0f);
    std::allocator<float> allocator;
    RHHumanFloatList fractions(allocator);
    float position = segment->FUN_0060ba80(m_50->m_20);
    float fraction;
    for (unsigned i = 0; i < count; ++i)
    {
        RHHumanList &opponents = actor->m_260;
        opponents.GoTo((unsigned short)i);
        RHElementActorHuman *opponent = static_cast<RHElementActorHuman *>(opponents.cursor->data);
        if (opponent != this && opponent->m_50->m_dc == area)
        {
            fraction = segment->FUN_0060ba80(opponent->m_50->m_20);
            fractions.Append(fraction);
        }
    }
    float lower;
    float upper;
    switch (fractions.size())
    {
    case 0:
        if (position >= 1.0f)
            result = segment->m_8;
        else if (position <= 0.0f)
            result = segment->m_0;
        else
            result = segment->m_0.Unk005fc190(position * direction);
        return true;
    case 1:
        lower = fraction - margin;
        upper = fraction + margin;
        break;
    case 2:
    {
        lower = fractions.front();
        float other = fractions.At(1);
        if (lower > other)
        {
            float temporary = lower;
            lower = other;
            other = temporary;
        }
        lower -= margin;
        upper = other + margin;
        break;
    }
    default:
        return false;
    }
    if (position >= 0.0f && position <= 1.0f &&
        (position <= lower || position >= upper))
    {
        result = m_50->m_20;
        return true;
    }
    if (lower >= 0.0f)
    {
        if (upper <= 1.0f)
        {
            result = segment->m_0.Unk005fc190(upper * direction);
            SBGeoPoint2D alternate = segment->m_0.Unk005fc190(lower * direction);
            if (RHHumanLongerDisplacement(m_50->m_20.Unk005fc110(result), m_50->m_20.Unk005fc110(alternate)))
                result = alternate;
            return true;
        }
        result = segment->m_0.Unk005fc190(lower * direction);
        return true;
    }
    if (upper <= 1.0f)
    {
        result = segment->m_0.Unk005fc190(upper * direction);
        return true;
    }
    return false;
}

// FUNCTION: GAME 0x004851b0
void RHElementActorHuman::ChangeLayerAndSector(unsigned short layer, RHSector *sector)
{
    RHActorField<unsigned short>(RHActorField<void *>(this, 0x50), 0xde) = layer;
    RHActorField<RHSector *>(RHActorField<void *>(this, 0x50), 0xe0) = sector;
    if (((RHHumanTypeView *)this)->Type() == 12)
    {
        RHElementActorHuman *other = RHActorField<RHElementActorHuman *>(this, 0x5cc);
        if (other)
        {
            RHActorField<unsigned short>(RHActorField<void *>(other, 0x50), 0xde) = layer;
            RHActorField<RHSector *>(RHActorField<void *>(other, 0x50), 0xe0) = sector;
        }
    }
    FUN_0047d1b0();
}

// GLOBAL: GAME 0x006779b0
extern const unsigned char g_unk0x006779b0[9] = {0x00, 0x28, 0x5f, 0x14, 0x14, 0x46, 0x46, 0x50, 0x50};

// GLOBAL: GAME 0x006779bc
extern const unsigned char g_unk0x006779bc[9] = {0x50, 0x32, 0x00, 0x14, 0x14, 0x00, 0x00, 0x50, 0x50};

// FUNCTION: GAME 0x00485200
void RHElementActorHuman::AddExperience(RHHumanStatus::RHSkillName skill, unsigned long amount)
{
    m_status->AddExperience(skill, amount);
}

// STUB: GAME 0x00485240
int RHElementActorHuman::FUN_00485240(bool flag)
{
    typedef unsigned short (__fastcall *SkillCall)(RHElementActorHuman *);
    typedef unsigned char (__fastcall *FatigueCall)(RHElementActorHuman *);
    void **const *const primaryVtable = reinterpret_cast<void **const *>(this);
    const unsigned skillSlot = 0x124 / sizeof(void *);
    const unsigned fatigueSlot = 0x158 / sizeof(void *);
    int result = 0;
    bool committed = false;
    int threshold = reinterpret_cast<SkillCall>((*primaryVtable)[skillSlot])(this) < 50
        ? 50 : reinterpret_cast<SkillCall>((*primaryVtable)[skillSlot])(this);
    bool engaged = true;
    if (rand() % 100 >= threshold)
    {
        engaged = false;
        if (flag)
        {
            committed = Type() == 4;
            if (!committed)
            {
                const unsigned short skill = reinterpret_cast<SkillCall>((*primaryVtable)[skillSlot])(this);
                committed = rand() % 100 >= skill;
            }
            engaged = committed;
        }
    }
    if (!engaged)
        return 0;
    if (m_260.count == 0)
        return 0;
    RHElementActor *target = (RHElementActor *)m_260.head->next->data;
    int command = target->m_134 == 0 ? 0x11b : target->m_134->m_24;
    short limit;
    if (FUN_004820e0(command) == 11 || (limit = (short)target->RHElement::m_50->FUN_005b8420()) == -1)
        limit = 1000;
    short best = 0;
    int bestIndex = 11;
    if (!committed)
    {
        unsigned short *cooldown = m_240;
        int index;
        for (index = 0; index < 9; ++index, ++cooldown)
        {
            if (*cooldown > 10)
                *cooldown -= 10;
            else
                *cooldown = 0;
        }
        cooldown = m_240;
        index = 0;
        for (int remaining = 9; remaining != 0; ++index, ++cooldown, --remaining)
        {
            bool urgent;
            bool usable;
            if (index >= 7 && index <= 8)
            {
                if (!reinterpret_cast<FatigueCall>((*primaryVtable)[fatigueSlot])(this))
                {
                    urgent = false;
                    usable = reinterpret_cast<SkillCall>((*primaryVtable)[skillSlot])(this) >= g_unk0x006779b0[index];
                }
                else
                {
                    urgent = true;
                    usable = true;
                }
            }
            else
            {
                usable = reinterpret_cast<SkillCall>((*primaryVtable)[skillSlot])(this) >= g_unk0x006779b0[index]
                    && reinterpret_cast<FatigueCall>((*primaryVtable)[fatigueSlot])(this) <= g_unk0x006779bc[index];
                urgent = false;
            }
            if (!usable)
                continue;
            int animation;
            int attack;
            bool paired;
            switch (index)
            {
            case 1:
                animation = 0x44;
                attack = 0x3c;
                paired = false;
                break;
            case 2:
                animation = 0x4b;
                attack = 0x3d;
                paired = false;
                break;
            case 3:
                animation = 0x46;
                attack = 0x3e;
                paired = false;
                break;
            case 4:
                animation = 0x45;
                attack = 0x3f;
                paired = false;
                break;
            case 5:
                animation = 0x4a;
                attack = 0x40;
                paired = true;
                break;
            case 6:
                animation = 0x49;
                attack = 0x41;
                paired = true;
                break;
            case 7:
                animation = 0x48;
                attack = 0x42;
                paired = true;
                break;
            case 8:
                animation = 0x47;
                attack = 0x43;
                paired = true;
                break;
            case 0:
                animation = 0x43;
                attack = 0x3b;
                paired = false;
                break;
            default:
                animation = 0x43;
                attack = 0x3b;
                paired = false;
                break;
            }
            if (limit < 1000 && RHElement::m_50->FUN_005b84b0(animation) + 2 >= limit)
                continue;
            short count;
            short value = FUN_00485590(index, &count);
            if (!urgent)
                value = (short)(value - *cooldown * 3.0f);
            else
                value += 500;
            if (count > 0 && (!paired || count > 1) && value > best)
            {
                best = value;
                bestIndex = index;
                result = attack;
            }
        }
    }
    if (bestIndex != 11)
        m_240[bestIndex] += 50;
    else if (flag == true && RHElement::m_50->FUN_005b84b0(0x4c) < limit)
        result = 0x34;
    return result;
}

inline int RHHumanFindActor(void *actor, RHElementActorHuman *const &value)
{
    RHHumanList &list = RHActorField<RHHumanList>(actor, 0x19c);
    typedef std::list<RHElementActorHuman *> Actors;
    Actors::iterator &cursor = (Actors::iterator &)list.cursor;
    RHScriptNode *head = list.head;
    int count = list.count;
    RHActorField<RHElementActorHuman *>(actor, 0x1bc) = value;
    RHActorField<undefined>(actor, 0x1b4) = 1;
    list.cursor = head->next;
    int index = 0;
    while (index < count)
    {
        if (*cursor == RHActorField<RHElementActorHuman *>(actor, 0x1bc))
            break;
        ++index;
        ++cursor;
    }
    if (index < count)
    {
        RHActorField<int>(actor, 0x1b8) = index;
        list.valid = 0;
        list.index = index;
    }
    else
    {
        list.valid = 1;
        RHActorField<int>(actor, 0x1b8) = -1;
    }
    return RHActorField<int>(actor, 0x1b8);
}

inline unsigned short RHHumanCandidateCount(void *engine)
{
    void **first = RHActorField<void **>(engine, 0x48dc);
    return first ? RHActorField<void **>(engine, 0x48e0) - first : 0;
}

// STUB: GAME 0x00485590
short RHElementActorHuman::FUN_00485590(int weaponData, short *outCount)
{
    char weapon = (char)weaponData;
    RHHumanList list;
    list.allocator = weapon;
    list.head = list.Unk0059f720(0, 0);
    list.count = 0;
    list.valid = true;
    short total = 0;
    int team = ((RHHumanVirtualCalls *)this)->V130();
    bool sameTeam = false;
    if ((RHActorField<unsigned>(this, 4) & 0x1f) == 0x14)
    {
        if (GetBloodAlcohol())
            sameTeam = true;
    }
    FUN_00482fd0(&list, weaponData, false);
    *outCount = 0;
    unsigned short count = (unsigned short)list.count;
    if (count != 0)
    {
        for (unsigned short i = 0; i < count; ++i)
        {
            ((RHPathQueryCalls *)&list)->FUN_005c8e40(i);
            RHElementActorHuman *other = (RHElementActorHuman *)list.cursor->data;
            if (((RHHumanVirtualCalls *)other)->V130() == team && !sameTeam)
            {
                *outCount = -1;
                return 0;
            }
            short score = FUN_00482240(weaponData, other);
            total += score;
            if (score != 0)
            {
                ++*outCount;
                total += 0x1e;
            }
        }
    }
    return total;
}

// Parked at 0.6095: engine-vector register allocation and cached-list cursor reload differ.
// STUB: GAME 0x004857b0
void RHElementActorHuman::FUN_004857b0(RHHumanListStorage &result)
{
    unsigned short remaining = m_23c;
    unsigned short count = RHHumanCandidateCount(g_pEngine);
    for (unsigned short index = 0; index < count && remaining > 0; ++index)
    {
        void *actor = RHActorField<void **>(g_pEngine, 0x48dc)[index];
        if ((RHActorField<unsigned>(actor, 4) & 3) == 3 &&
            RHActorField<int>(actor, 0xb0) == 9 && RHHumanFindActor(actor, this) != -1)
        {
            ((std::list<void *> *)&result)->push_back(actor);
            result.valid = 1;
            --remaining;
        }
    }
}

// FUNCTION: GAME 0x00485940
void RHElementActorHuman::FUN_00485940(int color, unsigned short value, bool completed, float duration)
{
    float ticks = duration * 20.0f;
    RHActorField<bool>(this, 0x48a) = completed;
    RHActorField<float>(this, 0x48c) = duration;
    RHActorField<int>(this, 0x480) = RHActorField<int>(this, 0x484) = (int)ticks;
    RHActorField<int>(this, 0xa0) = color;
    RHActorField<unsigned short>(this, 0xa4) = value;
}

inline unsigned RHHumanKind(const void *actor, unsigned mask)
{
    return RHActorField<volatile unsigned>(actor, 4) & mask;
}

// FUNCTION: GAME 0x004859b0
bool RHElementActorHuman::IsHurtableByArrow(RHElementArrow *target) const
{
    RHHumanVirtualCalls *actor = RHActorField<RHHumanVirtualCalls *>(target, 0x12c);
    if ((RHActorField<unsigned>(actor, 4) & 15) == 4)
    {
        if ((RHActorField<unsigned>(this, 4) & 31) == 4)
            goto reject;
        int camp = actor->V130();
        if (((RHHumanVirtualCalls *)this)->V130() != camp)
            goto accept;
        goto reject;
    }
    if (RHActorField<int>(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0(), 0x1c) != 2)
    {
        if ((RHActorField<unsigned>(this, 4) & 31) != 4)
        {
            int camp = actor->V130();
            if (((RHHumanVirtualCalls *)this)->V130() != camp)
                goto accept;
        }
        goto reject;
    }
accept:
    return true;
reject:
    return false;
}

#include <algorithm>

// Parked at 0.7273: layer word-store width and accessor scheduling differ.
// STUB: GAME 0x00485a40
void RHElementActorHuman::FUN_00485a40(void *result, unsigned short &heading)
{
    SBGeoPoint2D point;
    void *line = RHActorField<void *>(RHActorField<void *>(this, 0x50), 0xf4);
    void *sector;
    volatile unsigned short layer;
    bool forward;
    if ((char)((RHElementActor *)this)->FUN_0046e960() && line)
    {
        if (RHActorField<char>(this, 0x1a4))
        {
            layer = RHActorField<unsigned short>(line, 0x16);
            sector = RHActorField<void *>(line, 0x10);
            point = RHActorField<SBGeoPoint2D>(line, 0x20);
            switch (RHActorField<int>(line, 0x88))
            {
            case 2: case 4: case 6:
                forward = false;
                break;
            default:
                forward = true;
            }
        }
        else
        {
            layer = RHActorField<unsigned short>(line, 0x14);
            sector = RHActorField<void *>(line, 0x0c);
            point = RHActorField<SBGeoPoint2D>(line, 0x18);
            switch (RHActorField<int>(line, 0x88))
            {
            case 2: case 4: case 6:
                forward = true;
                break;
            default:
                forward = false;
            }
        }
    }
    else
    {
        sector = RHHumanSector(this);
        layer = RHActorField<unsigned short>(RHActorField<void *>(this, 0x50), 0xde);
        point = RHHumanPosition(this);
        forward = RHActorField<float>(RHActorField<void *>(this, 0x50), 0x140) > 0.0f;
    }
    unsigned flags = RHActorField<unsigned>(sector, 0x30);
    if ((unsigned char)(flags >> 9) & 1)
    {
        if (forward)
        {
            void *&exit = RHActorField<void *>(sector, 0x104);
            sector = RHActorField<void *>(exit, 0x0c);
            layer = RHActorField<unsigned short>(exit, 0x14);
            point = RHActorField<SBGeoPoint2D>(exit, 0x18);
            unsigned short direction = ((RHUnk005fc3b0 *)&RHActorField<SBGeoPoint2D>(exit, 0x18).Unk005fc110(
                RHActorField<SBGeoPoint2D>(exit, 0x94)))->FUN_005fcc50(0.57357645f);
            heading = direction;
        }
        else
        {
            void *&exit = RHActorField<void *>(sector, 0x100);
            sector = RHActorField<void *>(exit, 0x0c);
            layer = RHActorField<unsigned short>(exit, 0x14);
            point = RHActorField<SBGeoPoint2D>(exit, 0x18);
            unsigned short direction = ((RHUnk005fc3b0 *)&RHActorField<SBGeoPoint2D>(exit, 0x18).Unk005fc110(
                RHActorField<SBGeoPoint2D>(exit, 0x94)))->FUN_005fcc50(0.57357645f);
            heading = direction;
        }
    }
    else if (((unsigned char)(flags >> 13) & 1) && RHActorField<char>(this, 0x1a4))
    {
        RHHumanList &lines = RHActorField<RHHumanList>(sector, 0x5c);
        unsigned short count = lines.count;
        if (count > 1)
        {
            void *exit;
            do
            {
                ((RHPathQueryCalls *)&lines)->FUN_005c8e40(rand() % count);
                exit = lines.cursor->data;
            } while (exit == line);
            layer = RHActorField<unsigned short>(exit, 0x14);
            sector = RHActorField<void *>(exit, 0x0c);
            point = RHActorField<SBGeoPoint2D>(exit, 0x18);
            heading = ((RHUnk005fc3b0 *)&RHActorField<SBGeoPoint2D>(exit, 0x18).Unk005fc110(
                RHActorField<SBGeoPoint2D>(exit, 0x20)))->FUN_005fcc50(0.57357645f);
        }
    }
    else
        heading = RHActorField<unsigned short>(RHActorField<void *>(this, 0x50), 0xd8);
    float x = point.m_x;
    RHActorField<float>(result, 4) = point.m_y;
    RHActorField<float>(result, 0) = x;
    RHActorField<void *>(result, 8) = sector;
    RHActorField<unsigned short>(result, 0x0c) = layer;
}

// FUNCTION: GAME 0x00485d20
void RHElementActorHuman::FUN_00485d20(RHSequenceElement *element)
{
    typedef std::list<RHSequenceElement *> Elements;
    Elements &elements = *(Elements *)&m_1b8;
    if (std::find(elements.begin(), elements.end(), element) == elements.end())
    {
        RHScriptNode *next = m_1b8.head;
        RHScriptNode *previous = next->prev;
        RHScriptNode *node = (RHScriptNode *)::operator new(sizeof(RHScriptNode));
        node->next = next ? next : node;
        node->prev = previous ? previous : node;
        next->prev = node;
        node->prev->next = node;
        new (&node->data) void *(element);
        ++m_1b8.count;
    }
}

// FUNCTION: GAME 0x00485d90
void RHElementActorHuman::FUN_00485d90()
{
    if ((unsigned)m_1b8.count > 0)
    {
        int state = RHActorField<int>(RHActorField<void *>(this, 0x50), 0x1dc);
        if ((state == 0x59 || state == 0x5c) &&
            ((RHHumanVirtualCalls *)this)->V050(((std::list<RHSequenceElement *> *)&m_1b8)->front()))
        {
            RHScriptNode *node = m_1b8.head->next;
            node->prev->next = node->next;
            node->next->prev = node->prev;
            ::operator delete(node);
            --m_1b8.count;
        }
    }
}

// FUNCTION: GAME 0x00485e00
int RHElementActorHuman::FUN_00485e00()
{
    bool empty = m_1b8.count == 0;
    RHScriptNode *head = m_1b8.head;
    RHScriptNode *node = head->next;
    while (node != head)
    {
        RHScriptNode *old = node;
        node = node->next;
        old->prev->next = old->next;
        old->next->prev = old->prev;
        ::operator delete(old);
        --m_1b8.count;
    }
    return !empty;
}

// FUNCTION: GAME 0x00485e60
bool RHArtificialIntelligenceActorCalls::Unk00485e60()
{
    void *data = *(void **)((char *)this + 0x50);
    return *(void **)((char *)data + 0xf4) != 0 ||
        ((unsigned short)(*(unsigned *)((char *)(*(void **)((char *)data + 0xe0)) + 0x30) >> 13) & 1) != 0;
}

// FUNCTION: GAME 0x00485e90
void RHElementActorHuman::FUN_00462940(int value)
{
    int previous = RHActorField<int>(RHActorField<void *>(this, 0x50), 0x8c);
    bool wasBlocking = previous == 3 || previous == 13 || previous == 12 || previous == 18 || previous == 17;
    ((RHElementActor *)this)->RHElement::FUN_00462940(value);
    bool isBlocking = value == 3 || value == 13 || value == 12 || value == 18 || value == 17;
    if (wasBlocking)
    {
        if (!isBlocking)
            g_pEngine->FUN_004e39b0(this, false);
    }
    else if (isBlocking)
        g_pEngine->FUN_004e39b0(this, true);
}

class RHHumanVisibilityDispatch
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
    virtual bool V48() = 0;
};

#include "RHMapBox.h"


#include "RHMobileUnk00607da0.h"

#include "RHFastFindGridCore.h"

#include "RHPositionInterfaceCore.h"

inline SBGeoBoundingBox2D *RHHumanPositionBounds(void *base)
{
    return (SBGeoBoundingBox2D *)((RHPositionInterface *)base)->Unk0055fa10(RHActorField<int>(base, 0x88));
}

inline unsigned short RHHumanLayer(const RHElementActorHuman *actor)
{
    return RHActorField<unsigned short>(RHActorField<void *>((void *)actor, 0x50), 0xde);
}

inline void RHHumanUpdatePosition(void *base, const SBGeoPoint2D &point)
{
    RHActorField<SBGeoPoint2D>(base, 0x20) = point;
    {
        SBGeoVector2D offset((const SBGeoVector2D &)point);
        ((RHMobileUnk00607da0 *)((char *)base + 0xc0))->FUN_00607da0(
            (const RHMobileUnk00607da0 &)RHHumanPositionBounds(base)->FUN_006090d0(offset));
    }
    RHActorField<int>(base, 4) = 2;
}

// FUNCTION: GAME 0x00485f20
void RHElementActorHuman::FUN_00485f20()
{
    RHMapBox bounds(-10.0f, -5.0f, 10.0f, 5.0f);
    {
        SBGeoVector2D offset(RHActorField<SBGeoVector2D>(RHActorField<void *>(this, 0x50), 0x24));
        bounds.Translate(offset);
    }
    if (m_64->FUN_004f5e50(
        (SBGeoBoundingBox2D &)bounds, RHHumanPosition(this), RHHumanLayer(this)))
    {
        RHHumanUpdatePosition((char *)RHActorField<void *>(this, 0x50) + 4,
            ((SBGeoBoundingBox2D *)&bounds)->FUN_00608f40());
        ((RHBonusInfoBase *)((char *)RHActorField<void *>(this, 0x50) + 4))->FUN_0055f290();
        ((RHBonusInfo *)RHActorField<void *>(this, 0x50))->FUN_005bd560(0, true);
    }
}

// FUNCTION: GAME 0x004860b0
bool RHElementActorHuman::FUN_004860b0() const
{
    int state = *(int *)(*(char **)((char *)this + 0x50) + 0x8c);
    return ((RHHumanVisibilityDispatch *)this)->V48() ||
        *((char *)this + 0x1ce) ||
        *(short *)((char *)this + 0x23c) != 0 ||
        state == 0x12 || state == 7 ||
        (*(unsigned *)((char *)this + 4) & 0xf) == 0xc && ((RHUnk005d73d0Actor *)this)->FUN_0049f510();
}

// FUNCTION: GAME 0x00486110
RHHumanOpponentIterator RHHumanOpponentListCalls::FUN_00486110(RHHumanOpponentIterator position, const RHHumanOpponent &value)
{
    RHHumanOpponentNode *next = position.node;
    RHHumanOpponentNode *previous = next->previous;
    RHHumanOpponentNode *node = (RHHumanOpponentNode *)::operator new(sizeof(RHHumanOpponentNode));
    node->next = next ? next : node;
    node->previous = previous ? previous : node;
    next->previous = node;
    node->previous->next = node;
    new (&node->value) RHHumanOpponent(value);
    ++((RHHumanList *)this)->count;
    return RHHumanOpponentIterator(node);
}

// FUNCTION: GAME 0x0048c5b0
void FUN_0048c5b0(void *actor, int value)
{
    unsigned short count = g_pEngine->m_npcs.size();
    for (unsigned short i = 0; i < count; ++i)
        g_pEngine->m_npcs[i]->FUN_0048c700(actor, value);
    if (value == 1)
        RHActorField<undefined>(actor, 0x23f) = 1;
}

// FUNCTION: GAME 0x00586f70
void RHUnk00586f70::FUN_00586f70(int key, undefined value)
{
    *(undefined *)&m_64.find(key)->m_value = value;
}

// FUNCTION: GAME 0x005870c0
bool RHUnk00586f70::FUN_005870c0(int key)
{
    return *(bool *)&m_64.find(key)->m_value;
}

// FUNCTION: GAME 0x00587340
undefined4 RHUnk00586f70::FUN_00587340(int key)
{
    RHHumanMapIterator position = m_64.find(key);
    if (position != m_64.end())
        return position->m_value;
    return *(volatile int *)&key;
}

// FUNCTION: GAME 0x005a8220
bool RHSound::FUN_005a8220(int first, int second, int third, const SBGeoPoint2D &point)
{
    if (RHActorField<undefined>(this, 0x20b))
    {
        RHSoundSettings sound;
        sound.m_00 = 3;
        *(SBGeoPoint2D *)sound.m_04 = point;
        int variant = (rand() * 2) * 0.00003051850944757461548f;
        *(undefined *)sound.m_10 = 0;
        sound.m_0c = (void *)(variant + (g_unk0x006b793c[third + second * 4] + first * 10) * 2);
        RHSoundChannelSettings settings;
        if (((RHSoundGeometryView *)((char *)this + 0x138))->FUN_005b2ff0(sound, false, settings))
            FUN_005a72c0(sound, settings, 0);
        else
            return false;
    }
    return true;
}

// FUNCTION: GAME 0x005a8330
bool RHSound::FUN_005a8330(int first, int second, int third, const SBGeoPoint2D &point)
{
    if (RHActorField<undefined>(this, 0x20b))
    {
        RHSoundSettings sound;
        sound.m_00 = 3;
        *(SBGeoPoint2D *)sound.m_04 = point;
        *(undefined *)sound.m_10 = 0;
        sound.m_0c = (void *)(g_unk0x006b797c[third + second * 3] + first * 12 + 30);
        RHSoundChannelSettings settings;
        if (((RHSoundGeometryView *)((char *)this + 0x138))->FUN_005b2ff0(sound, false, settings))
            FUN_005a72c0(sound, settings, 0);
        else
            return false;
    }
    return true;
}


// STUB: GAME 0x005c1b70
unsigned short RHHumanWeaponCalls::FUN_005c1b70(void *actor, void *target, unsigned value)
{
    short direction = RHActorField<short>(RHActorField<void *>(actor, 0x50), 0xd8);
    unsigned short facing = ((RHUnk005fc3b0 *)&((RHElement *)target)->FUN_004237d0().Unk005fc110(
        ((RHElement *)actor)->FUN_004237d0()))->FUN_005fcc50(0.57357645f);
    float targetZ = RHActorField<float>(RHActorField<void *>(target, 0x50), 0x18);
    float actorZ = RHActorField<float>(RHActorField<void *>(actor, 0x50), 0x18);
    if (targetZ >= actorZ + 20.0f)
        return *(unsigned short *)(*(char **)((char *)this + 4) + 8);
    short side;
    switch (value)
    {
    case 0:
        side = facing + 4;
        break;
    case 1:
        side = facing - 4;
        break;
    case 2:
        side = facing;
        break;
    default:
        side = direction;
        break;
    }
    switch ((unsigned char)(side - direction) & 0xf)
    {
    case 0: case 1: case 15:
        return *(unsigned short *)(*(char **)((char *)this + 4) + 0xa);
    case 11: case 12: case 13: case 14:
        return *(unsigned short *)(*(char **)((char *)this + 4) + 0xc);
    case 6: case 7: case 8: case 9: case 10:
        return *(unsigned short *)(*(char **)((char *)this + 4) + 0xe);
    case 2: case 3: case 4: case 5:
        return *(unsigned short *)(*(char **)((char *)this + 4) + 0x10);
    }
    return 0;
}

// FUNCTION: GAME 0x005c1dd0
unsigned short RHSword::GetStrikeCuttingEffect(int index, void *actor) const
{
    float scale;
    if ((RHActorField<unsigned>(actor, 4) & 31) == 20 &&
        RHActorField<int>(RHActorField<void *>(actor, 0xa1c), 0x58) == 0)
        scale = ((RHHumanVirtualCalls *)actor)->V124() * 0.01f + 1.0f;
    else
        scale = 1.0f;
    switch (index)
    {
    case 0: case 1: case 2: case 3: case 4:
    case 5: case 6: case 7: case 8: case 9:
        return (unsigned short)m_profile->m_1c[index].m_0e * scale;
    case 12: case 13:
        return 1;
    default:
        return 0;
    }
}

void RHElementActorHuman::Emit(SBFile &file, RHSequenceElement *element, RHcommand command)
{
    FUN_0047c130(m_128, false);
    RHElementActorHuman::IsInMotion();
    RHElementActorHuman::FUN_004b9f40();
    GetNewConcussionValue(0);
    RHElementActorHuman::ChangeLayerAndSector(0, 0);
    FUN_004857b0(*(RHHumanList *)element);
    FUN_00485940(0, 0, false, 0.0f);
    FUN_00485a40(element, *(unsigned short *)element);
    FUN_00485d20(element);
    FUN_00485d90();
    FUN_00485e00();
    RHElementActorHuman::FUN_00462940(0);
    FUN_00485f20();
    RHElementActorHuman::DetermineMovementAnimation(reinterpret_cast<RHSequenceElementMovement *>(element));
    RHElementActorHuman::MakePostureTransition(command, element);
    RHElementActorHuman::MakeFinalActionTransition(command, element);
    FUN_00479920((RHElementActorHuman *)element);
    RHElementActorHuman::SendCondolationCard(element);
    Translate(element, command);
    Serialize(file);
    FUN_004838f0(false);
    FUN_0047c4c0(this);
    FUN_0047b760(this, (int *)element);
    FUN_0047c420(element);
    ((RHUnk0047ca50 *)this)->Unk();
    FUN_0047d920(this);
    FUN_00484a70(element);
    FUN_004847c0(0.0f, element);
    FUN_00484870(this);
    FUN_00484bb0(*(SBGeoPoint2D *)element, this, element);
    ((RHSound *)this)->FUN_005a8220(0, 0, 0, *(SBGeoPoint2D *)element);
    ((RHSound *)this)->FUN_005a8330(0, 0, 0, *(SBGeoPoint2D *)element);
    FUN_0047ebc0();
    FUN_0047b660(*(RHUnk00613e90 *)element);
    FUN_0046bd20();
    static_cast<RHSequenceElementDamage *>(element)->GetOrigin();
    static_cast<RHSequenceElementDamage *>(element)->GetSword();
    static_cast<RHSequenceElementDamage *>(element)->GetArrow();
    static_cast<RHSequenceElementDamage *>(element)->GetSwordStrike();
    m_25c->GetStrikeKind(0);
    m_25c->GetStrikeCuttingEffect(0, this);
    ((RHUnk00586f70 *)element)->FUN_00586f70(0, 0);
    ((RHUnk00586f70 *)element)->FUN_005870c0(0);
    ((RHUnk00586f70 *)element)->FUN_00587340(0);
}
