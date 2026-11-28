// RHElementActorSoldier.cpp — translation unit with __FILE__ evidence at
// 0x004a5790 ("P:\Robin Hood\RHelementactorsoldier.cpp",
// symbols/functions-by-file.tsv).
//
// BINDING (0x004a5790 -> RHElementActorSoldier::Serialize(SBFile&)):
//   - TU:        rhelementactorsoldier.cpp (embedded __FILE__ string
//                0x006ae880).
//   - Class:     RHElementActorSoldier (symbols/oracle-correlation.tsv:
//                rhelementactorsoldier -> class RHElementActorSoldier,
//                55 methods).
//   - Method:    RHElementActorSoldier::Serialize(SBFile&) — the Mac oracle's
//                rhelementactorsoldier.cpp has exactly one such method
//                (symbols/mac-functions-by-file.tsv: 0x000c5468 Serialize).
//   - Signals:
//       * the function first calls the base 0x0048b5d0 with `this` unchanged
//         and returns false immediately if it fails; 0x0048b5d0 writes the tag
//         "RHElementActorNPC" — i.e. the base RHElementActorNPC::Serialize is
//         invoked first on the same object;
//       * on success it writes the tag "RHElementActorSoldier" (string
//         0x006ae960) via 0x005e1b70 — the name matches the TU's class;
//       * then ONE SBFile::Access 0x005f52b0 on this+0xa3c (size 4) with the
//         "Serialize failed reason is %s" assert pattern (format 0x006a7390,
//         empty fallback 0x006773d0) at line 2518 (0x9d6) — the exact
//         serializer idiom seen in RHElementActorCivilian;
//       * no loop and no `new`.
//
// The `// STRING:` markers pin the literals to their original Game.exe
// addresses: the original is a fixed-base EXE, so its absolute string pointers
// carry no relocation records and reccmp cannot discover them by scanning.
// ("" 0x006773d0 and the format 0x006a7390 are annotated once, in
// src/RHSword.cpp; references here resolve to the same pooled entities.)

#include "SBNullstr.h"
#include "RHElementActorSoldier.h"
#include "RHElementActorPC.h"
#include "RHActorMessage.h"
#include "RHMessenger.h"
#include "RHSequenceConstructionCalls.h"
#include "RHSequenceMovementConstruction.h"
#include "RHSequenceGenericConstruction.h"
#include "RHUnk0042fde0.h"
#include "RHJumpSector.h"
#include "RHSword.h"
#include "RHHtHWeaponProfile.h"
#include "RHTitbitsCore.h"
#include "RHSightObstacle.h"
#include "RHTargetResourceCalls.h"
#include "RHCampaignProfiles.h"
#include "RHSpriteCore.h"
#include "RHMalignityActorCalls.h"
#include "RHMalignityAlertCalls.h"
#include "RHMalignityStimulus.h"
#include "RHMalignityPosition.h"
#include "RHScriptEngineCalls.h"
#include "RHSequenceManager.h"
#include "RHSequenceGenericCalls.h"
#include "RHCampaignPropertyCalls.h"
#include "SBDrawManager.h"
#include "RHMalignityCampaignIndexList.h"
#include "RHElementActorHumanCore.h"
#include "RHHumanStatus.h"
#include "RHCivilianSpriteView.h"
#include "RHActorTranslation.h"
#include "RHHumanSequenceElement.h"
#include "RHArtificialIntelligenceCore.h"
#include "RHActorOrderMotion.h"
#include "RHSequenceInteractionAction.h"
#include "RHSequenceTimedCalls.h"
#include "RHEngine.h"
#include "RHEngineReinforcementCalls.h"
#include "RHFastFindGridCore.h"
#include "RHUnk005fc3b0.h"

DECOMP_SIZE_ASSERT(RHElementActorNPC, 0xa78)
DECOMP_SIZE_ASSERT(RHElementActorSoldier, 0xdd0)
DECOMP_SIZE_ASSERT(RHOrder, 0x3c)
DECOMP_SIZE_ASSERT(RHMalignityStimulus, 0x2c)

class RHEngine;
class RHUnk00452030;
extern RHEngine *g_pEngine;
extern RHUnk00452030 *g_unk0x6c07fc;
extern SBDrawManager *g_unk0x6c11d0;
extern RHElementActor *g_unk0x6c100c;
extern RHTitbits *g_unk0x6c10e8;
extern char g_unk0x6c0691;
extern float g_unk0x006777c8;
bool FUN_005e0c90(SBFile &file, std::string &value);

#define RHSOLDIER_FIELD(type, offset) (*(type *)((char *)this + (offset)))
#define RHSOLDIER_PROFILE(type, offset) (*(type *)(RHSOLDIER_FIELD(char *, 0xa1c) + (offset)))
#define RHSOLDIER_VBASE ((char *)this + 0x49c + (*(int **)((char *)this + 0x49c))[1])
#define RHSOLDIER_AT(type, object, offset) (*(type *)((char *)(object) + (offset)))

// FUNCTION: GAME 0x004a1bc0
RHElementActorSoldier::RHElementActorSoldier()
    : RHElementActorNPC(0x14, 0), m_unkA3c(0)
{
    RHElement::m_10 = 0x103;
    RHElement::m_12 = 1;
    SetOutlineColors();
}

// FUNCTION: GAME 0x004a1cc0
unsigned short RHElementActorSoldier::GetFightingAbility()
{
    return FUN_00438710(RHSOLDIER_PROFILE(unsigned short, 0x3e), 0.5f, 2.0f, 100);
}

// FUNCTION: GAME 0x004a1cf0
unsigned short RHElementActorSoldier::GetEndurance()
{
    return RHSOLDIER_PROFILE(unsigned short, 0x40);
}

// FUNCTION: GAME 0x004a1d00
unsigned short RHElementActorSoldier::GetMaxLifePoints()
{
    return FUN_00438710(RHSOLDIER_PROFILE(unsigned short, 0x30), 0.5f, 1.5f, 10000);
}

// FUNCTION: GAME 0x004a1d30
bool RHElementActorSoldier::IsInLineFormation()
{
    return RHSOLDIER_FIELD(void *, 0xa24) || RHSOLDIER_FIELD(void *, 0xa28);
}

// FUNCTION: GAME 0x004a1d50
RHElementActorHuman *RHElementActorSoldier::GetLeftCombatNeighbour()
{
    return m_33c;
}

// FUNCTION: GAME 0x004a1d60
RHElementActorHuman *RHElementActorSoldier::GetRightCombatNeighbour()
{
    return m_340;
}

// FUNCTION: GAME 0x004a1d70
void RHElementActorSoldier::SetLeftCombatNeighbour(RHElementActorHuman *neighbour)
{
    m_33c = static_cast<RHElementActorSoldier *>(neighbour);
}

// FUNCTION: GAME 0x004a1d80
void RHElementActorSoldier::SetRightCombatNeighbour(RHElementActorHuman *neighbour)
{
    m_340 = static_cast<RHElementActorSoldier *>(neighbour);
}

// FUNCTION: GAME 0x004a1d90
int RHElementActorSoldier::GetWeaponMaterial()
{
    return RHSOLDIER_PROFILE(int, 0x80);
}

// FUNCTION: GAME 0x004a1da0
int RHElementActorSoldier::GetArmorMaterial()
{
    return RHSOLDIER_PROFILE(int, 0x84);
}

// FUNCTION: GAME 0x004a1db0
int RHElementActorSoldier::GetSpeechID()
{
    return RHSOLDIER_PROFILE(int, 0x44);
}

// SYNTHETIC: GAME 0x004a1dc0
// RHElementActorSoldier::`scalar deleting destructor'

// FUNCTION: GAME 0x004a1df0
RHElementActorSoldier::~RHElementActorSoldier()
{
}

// STUB: GAME 0x004a1e90
void RHElementActorSoldier::InitializeFromMissionStream(SBFile &file)
{
    unsigned short mapX, mapY, projectionIndex, animationIndex, direction;
    unsigned flags, state, identifier;
    int profileIndex, statusIndex, statusFlag, actorValue;
    file.Access(&mapX, 2);
    file.Access(&mapY, 2);
    file.Access(&flags, 4);
    file.Access(&state, 4);
    file.Access(&projectionIndex, 2);
    file.Access(&animationIndex, 2);
    file.Access(&direction, 2);
    file.Access(&identifier, 4);
    file.Access(&profileIndex, 4);
    file.Access(&RHSOLDIER_FIELD(unsigned char, 0xa38), 1);
    file.Access(&statusIndex, 4);
    file.Access(&statusFlag, 4);
    file.Access(&actorValue, 4);
    RHSOLDIER_FIELD(int, 0x4f0) = actorValue;
    RHSOLDIER_AT(unsigned char, RHSOLDIER_VBASE, 0x24) = statusFlag;
    RHSOLDIER_FIELD(unsigned short, 0xa20) = statusIndex;
    unsigned short count;
    file.Access(&count, 2);
    for (unsigned short i = 0; i < count; ++i)
    {
        unsigned short value;
        file.Access(&value, 2);
        RHCampaignIndexList<false> *list = (RHCampaignIndexList<false> *)(RHSOLDIER_VBASE + 0x320);
        unsigned short copy = value;
        list->FUN_004fe2e0(RHScriptIter(list->m_head), copy);
        RHSOLDIER_AT(bool, list, 0x10) = true;
    }
    file.Access(RHSOLDIER_VBASE + 8, 2);
    file.Access(RHSOLDIER_VBASE + 0xa, 2);
    if (!g_unk0x6c0e84)
        g_unk0x6c0e84 = new RHProfileManager;
    void **profiles = RHSOLDIER_AT(void **, g_unk0x6c0e84, 0x24);
    RHSOLDIER_FIELD(void *, 0xa1c) = profiles[profileIndex];
    SetOutlineColors();
    ((RHElementActorHuman *)this)->FUN_0047ab00(RHSOLDIER_PROFILE(int, 0x48) - 1, RHSOLDIER_PROFILE(int, 0x4c) - 1);
    StoreLifePoints(RHSOLDIER_PROFILE(short, 0x30));
    m_status = new RHHumanStatus(*RHSOLDIER_FIELD(RHSoldierProfile *, 0xa1c));
    char spriteMode = RHSOLDIER_AT(char, g_pEngine, 0x4aa8);
    RHSOLDIER_FIELD(RHSprite *, 0x50)->FUN_005bd050(
        !spriteMode,
        RHSOLDIER_PROFILE(std::string, 0), RHSOLDIER_PROFILE(std::string, 0x10), 0);
    SBGeoVector2D *extents = RHSOLDIER_AT(SBGeoVector2D *, RHSOLDIER_FIELD(void *, 0x64), 0x4164);
    SBGeoVector2D extent(extents[RHSOLDIER_PROFILE(unsigned char, 0x5d)]);
    RHSOLDIER_FIELD(RHSprite *, 0x50)->AssignBox(SBGeoBoundingBox2D(-extent, extent));
    RHSOLDIER_FIELD(RHSprite *, 0x50)->m_90 = RHSOLDIER_PROFILE(unsigned char, 0x5d);
    RHSOLDIER_FIELD(unsigned long, 0x54) = RHSOLDIER_FIELD(SBDrawManager *, 0x60)->Unk005e4ed0(
        RHSOLDIER_FIELD(RHCivilianSpriteView *, 0x50)->FUN_005bdef0(),
        RHSOLDIER_FIELD(RHCivilianSpriteView *, 0x50)->FUN_005bdf20(), 0, false);
    RHSOLDIER_FIELD(unsigned long, 0x58) = RHSOLDIER_FIELD(SBDrawManager *, 0x60)->Unk005e4ed0(
        (unsigned short)(RHSOLDIER_FIELD(RHCivilianSpriteView *, 0x50)->FUN_005bdef0() + 4),
        RHSOLDIER_FIELD(RHCivilianSpriteView *, 0x50)->FUN_005bdf20(), 0, false);
    ((RHBonusInfoBase *)(RHSOLDIER_FIELD(char *, 0x50) + 4))->SetPoint(SBGeoPoint2D((float)mapX, (float)mapY));
    RHSOLDIER_FIELD(RHSprite *, 0x50)->m_da = direction;
    {
        void *global = RHSOLDIER_FIELD(void *, 0x64);
        RHSOLDIER_FIELD(RHSprite *, 0x50)->m_dc = animationIndex == 0xffff
            ? RHSOLDIER_AT(void *, global, 0x4184)
            : RHSOLDIER_AT(void **, global, 0x4064)[animationIndex];
    }
    RHBonusProjection *projection;
    if (projectionIndex != 0xffff)
        projection = RHSOLDIER_AT(RHBonusProjection **, RHSOLDIER_FIELD(void *, 0x64), 0x4144)[projectionIndex];
    else
        projection = 0;
    if (projection)
    {
        if (!(projection->Flags() & 1))
            SBAssert(1, "P:\\Robin Hood\\RHelementactorsoldier.cpp", 0xd9,
                // STRING: GAME 0x006ae910
                "DA F\xc4LLT MIR NICHTS MEHR EIN ! Soldier (%d,%d) not lying on projection area !",
                RHSOLDIER_FIELD(RHBonusInfo *, 0x50)->X(),
                RHSOLDIER_FIELD(RHBonusInfo *, 0x50)->Y());
        if (!projection->Inside(RHSOLDIER_FIELD(RHSprite *, 0x50)->m_20))
            SBAssert(1, "P:\\Robin Hood\\RHelementactorsoldier.cpp", 0xdd,
                // STRING: GAME 0x006ae8a8
                "DA F\xc4LLT MIR NICHTS MEHR EIN ! Soldier (%d,%d) map position not lying in projection area screen box !",
                RHSOLDIER_FIELD(RHBonusInfo *, 0x50)->X(),
                RHSOLDIER_FIELD(RHBonusInfo *, 0x50)->Y());
    }
    RHElement::m_50->SetProjection(projection);
    RHSOLDIER_FIELD(RHSprite *, 0x50)->m_f8 = identifier;
    ((RHBonusInfoBase *)(RHSOLDIER_FIELD(char *, 0x50) + 4))->FUN_0055f290();
    RHSOLDIER_FIELD(RHBonusInfo *, 0x50)->FUN_005bd560(0, true);
    RHSOLDIER_FIELD(RHBonusInfo *, 0x50)->m_4.m_28 = RHSOLDIER_FIELD(RHBonusInfo *, 0x50)->m_4.m_c;
    RHSOLDIER_FIELD(RHBonusInfo *, 0x50)->RestorePoint();
    RHBonusInfoBase *position = (RHBonusInfoBase *)(RHSOLDIER_FIELD(char *, 0x50) + 4);
    position->SetFlags(flags & 0xf);
    RHSOLDIER_AT(unsigned, RHSOLDIER_VBASE, 0x28) = state;
    std::string script;
    unsigned char hasScript;
    file.Access(&hasScript, 1);
    if (hasScript)
    {
        FUN_005e0c90(file, script);
        if (g_unk0x6c0691)
        {
            RHElementActor *saved = g_unk0x6c100c;
            g_unk0x6c100c = (RHElementActor *)this;
            ((RHElementActor *)this)->InitializeScript(script);
            g_unk0x6c100c = saved;
        }
    }
}

// FUNCTION: GAME 0x004a2550
void RHElementActorSoldier::Kill(RHElement *element)
{
    RHElementActorNPC::Kill(element);
    if (((RHSoldierActorCalls *)this)->V130() == 0)
        ++*(int *)((char *)((RHScriptBatchCalls *)g_pEngine)->Unk004e3cc0() + 0x20);
}

// STUB: GAME 0x004a2590
void RHElementActorSoldier::Translate(RHSequenceElement *element, RHcommand command)
{
    RHcommand originalCommand = command;
    if (!command)
        command = (RHcommand)element->m_10;
    RHActorTranslationSequenceCalls *sequence = (RHActorTranslationSequenceCalls *)element;
    switch (command)
    {
    case 0x83:
        if (RHSOLDIER_AT(int, element, 0x3c) == 1 && !RHSOLDIER_FIELD(char, 0xa2c))
        {
            RHOrder *order = new RHOrder;
            order->m_24 = 0x8d;
            order->m_2a = 0;
            sequence->FUN_00585970(order);
        }
        else
        {
            sequence->V0c(0, true);
            RHSOLDIER_FIELD(char, 0xa2c) = 1;
        }
        goto finished;
    case 0x84:
        if (RHSOLDIER_AT(int, element, 0x3c) == 1)
        {
            RHOrder *order = new RHOrder;
            order->m_24 = 0x8e;
            order->m_2a = 0;
            sequence->FUN_00585970(order);
        }
        else
        {
            sequence->V0c(0, true);
            RHSOLDIER_FIELD(char, 0xa2c) = 0;
        }
        goto finished;
    case 0x85:
    {
        RHOrder *order = new RHOrder;
        order->m_24 = 0xe9;
        order->m_2a = 0;
        sequence->FUN_00585970(order);
        goto finished;
    }
    case 0x87:
    {
        RHOrder *order = new RHOrder;
        order->m_24 = RHSOLDIER_FIELD(char, 0xa2c) ? 0xcd : 0xcb;
        order->m_2a = 0;
        sequence->FUN_00585970(order);
        goto finished;
    }
    case 0x88:
    {
        RHOrder *order = new RHOrder;
        order->m_24 = RHSOLDIER_FIELD(char, 0xa2c) ? 0xcc : 0xca;
        order->m_2a = 0;
        sequence->FUN_00585970(order);
        goto finished;
    }
    case 0x46:
    {
        ((RHArtificialIntelligence *)RHSOLDIER_VBASE)->Unk00418c40(6, 0);
        RHOrder *order = new RHOrder;
        order->m_24 = 0x60;
        order->m_2a = 0;
        sequence->FUN_00585970(order);
        goto finished;
    }
    case 0xa0:
    case 0xa1:
    case 0xa9:
        if (RHSOLDIER_FIELD(char, 0xa2c) == 1 &&
            RHSOLDIER_AT(int, RHSOLDIER_FIELD(void *, 0x50), 0x8c) == 1 &&
            !RHSOLDIER_FIELD(int, 0x144) && !RHSOLDIER_FIELD(char, 0x1ce) &&
            !((RHSoldierActorCalls *)this)->V48())
        {
            RHOrder *order = new RHOrder;
            order->m_24 = 0x8c;
            sequence->FUN_00585970(order);
            if (command == 0xa0)
                RHSOLDIER_FIELD(int, 0x14c) = element->Unk00587160(2);
            goto finished;
        }
        if (RHSOLDIER_AT(int, RHSOLDIER_FIELD(void *, 0x50), 0x8c) == 0x13)
        {
            if (command == 0xa0)
                RHSOLDIER_FIELD(int, 0x14c) = element->Unk00587160(2);
            switch (RHSOLDIER_AT(int, element, 0x40))
            {
            case 4:
            case 6:
            {
                RHOrder *order = new RHOrder;
                order->m_24 = 0xec;
                sequence->FUN_00585970(order);
                goto finished;
            }
            default:
            {
                RHOrder *order = new RHOrder;
                order->m_24 = 0xd1;
                sequence->FUN_00585970(order);
                goto finished;
            }
            }
        }
        goto inherited;
    case 0x24:
    {
        RHOrder *order = new RHOrder;
        order->m_24 = 0xea;
        order->m_2a = 0;
        sequence->FUN_00585970(order);
        goto finished;
    }
    case 0x25:
    {
        RHOrder *order = new RHOrder;
        order->m_24 = 0xeb;
        order->m_2a = 0;
        sequence->FUN_00585970(order);
        goto finished;
    }
    case 0x89:
    {
        unsigned count;
        if (m_unkA3c)
            count = RHSOLDIER_PROFILE(unsigned short, 0x42) * 2;
        else
            count = RHSOLDIER_PROFILE(unsigned short, 0x42);
        if (RHSOLDIER_AT(int, RHSOLDIER_FIELD(void *, 0x50), 0x8c) == 4)
            TranslateLadderWallFall(element);
        {
            RHMalignityStimulus stimulus;
            RHArtificialIntelligence &intelligence = *(RHArtificialIntelligence *)((char *)this + 0x6e8 +
                (*(int **)((char *)this + 0x6e8))[1]);
            stimulus.m_20 = 0x1a;
            *(unsigned short *)stimulus.m_00 = 0;
            stimulus.m_type = 0;
            intelligence.V24(&stimulus);
        }
        for (; count > 0; --count)
        {
            RHOrder *order = new RHOrder;
            order->m_24 = 0xa6;
            order->m_2a = 0;
            sequence->FUN_00585970(order);
        }
        goto finished;
    }
    case 0x54:
    {
        RHElement *target = RHSOLDIER_AT(RHElement *, element, 0x64);
        int state = RHSOLDIER_AT(int, target, 0xb0);
        switch (state)
        {
        case 7:
        case 8:
        {
            RHOrder *order = new RHOrder;
            order->m_2a = 0;
            order->m_24 = 0x7e;
            order->m_30 = target;
            sequence->FUN_00585970(order);
            break;
        }
        case 9:
            goto inherited;
        }
        goto finished;
    }
    case 0x8c:
    {
        RHOrder *order = new RHOrder;
        order->m_2a = 0;
        order->m_24 = 0xd8;
        sequence->FUN_00585970(order);
        goto finished;
    }
    case 0x8a:
    {
        RHOrder *order = new RHOrder;
        order->m_2a = 0;
        order->m_24 = 0x34;
        sequence->FUN_00585970(order);
        order = new RHOrder;
        order->m_2a = 0;
        order->m_24 = 0x99;
        sequence->FUN_00585970(order);
        goto finished;
    }
    case 0x8b:
    {
        RHOrder *order = new RHOrder;
        order->m_2a = 0;
        order->m_24 = 0x9a;
        sequence->FUN_00585970(order);
        order = new RHOrder;
        order->m_2a = 0;
        order->m_24 = 0x35;
        sequence->FUN_00585970(order);
        goto finished;
    }
    case 0x8e:
    {
        RHOrder *order = new RHOrder;
        order->m_2a = 0;
        order->m_24 = 0xa3;
        sequence->FUN_00585970(order);
        goto finished;
    }
    case 0x86:
    {
        RHOrder *order = new RHOrder;
        order->m_2a = 0;
        order->m_24 = 0xcf;
        sequence->FUN_00585970(order);
        goto finished;
    }
    case 0x8d:
    {
        RHElement *target = RHSOLDIER_AT(RHElement *, element, 0x64);
        RHOrder *order = new RHOrder;
        order->m_2a = 0;
        order->m_24 = 0xa5;
        order->m_30 = target;
        sequence->FUN_00585970(order);
        goto finished;
    }
    }
inherited:
    RHElementActorNPC::Translate(element, originalCommand);
finished:
    return;
}

// Parked: identical switch operations retain rotating output registers and default argument scheduling.
// STUB: GAME 0x004a2e00
void RHElementActorSoldier::GetTransitionFlags(RHSequenceElement *element, unsigned long &first, unsigned long &second, unsigned long &third)
{
    switch (*(int *)((char *)element + 0x10))
    {
    case 0x83:
        first = 0xe1; second = 1; break;
    case 0x84: case 0x85:
        first = 0x81; second = 1; third = 0x80; break;
    case 0x87: case 0x88:
        first = 0x81; second = 1; break;
    case 0x32:
        first = 0xa0; second = 1; third = 0x80; break;
    case 0x89:
        first = 1; second = 1; break;
    case 0x54: case 0x8a: case 0x8c: case 0x8d:
        first = 0x81; second = 1; break;
    case 0x8b:
        first = 0x881; second = 1; break;
    case 0x86:
        first = 0x81; second = 0x4001; break;
    default:
        RHElementActorNPC::GetTransitionFlags(element, first, second, third);
    }
}

RHMessenger *RHUnk00546050();

// FUNCTION: GAME 0x004a2f90
bool RHElementActorSoldier::MakePostureTransition(unsigned long flags, RHSequenceElement *element)
{
    if (RHElement::m_50->m_88 != 19)
        return RHElementActorNPC::MakePostureTransition(flags, element);
    if ((flags & 1) && !(flags & 0x4000))
    {
        RHOrder *order = new RHOrder;
        order->m_24 = 0xd0;
        order->m_2a = 0;
        reinterpret_cast<RHActorTranslationSequenceCalls *>(element)->FUN_00585970(order);
        RHSOLDIER_AT(int, element, 0x3c) = 1;
    }
    return true;
}

static inline bool IsRunEventFrame(RHSprite *sprite, bool halfway)
{
    unsigned frame = sprite->m_186;
    RHSpriteFrameTable *frames = static_cast<RHSpriteFrameTable *>(reinterpret_cast<RHUnk005b5e00 *>(sprite)->Unk());
    unsigned count = sprite->FUN_005bdcf0(frames->m_04[10]);
    return frame == (halfway ? count / 2 : count) - 1;
}

// STUB: GAME 0x004a3040
int RHElementActorSoldier::Execute(RHOrder *order)
{
    if (m_149)
        return 2;
    if (!order)
        return 3;

    RHSprite *const &sprite = RHElement::m_50;
    int command = order->m_24;
    int result;
    switch (command)
    {
    case 3:
    case 0x8c:
    {
        int next = command == 3 ? 0x83 : 0x84;
        if ((RHSOLDIER_FIELD(char, 0xa2d) != 0) == (command == 3) &&
            !RHSequenceManager::Instance()->FUN_0058bd70(this, next))
            static_cast<RHSequenceManager *>(m_5c)->Unk0058a940("", 0, new RHUnk00584d60(1, next, this));
        if (command == 3)
            break;
        if (RHElementActorHuman::m_260.count)
            FUN_0047ca50();
        sprite->PerformAction(order, command, 0, false);
        return 2;
    }
    case 5: case 8: case 9: case 0xb: case 0xc: case 0x33:
    {
        if (!RHSOLDIER_FIELD(char, 0xa2c))
            break;
        int animation;
        switch (command)
        {
        case 5: animation = 0x90; break;
        case 8: animation = 0x92; break;
        case 9: animation = 0x95; break;
        case 0xb: animation = 0x93; break;
        case 0xc: animation = 0x94; break;
        default: animation = 0x91;
        }
        if ((command == 8 || command == 0xc) && reinterpret_cast<RHUnk00584d60 *>(m_130)->m_04 != 4)
            result = sprite->PerformAction(order, animation, 0, false);
        else
            result = RHActorOrderMotion(this, order, animation, 5);
        if (result == 0 || result == 3)
            Unk0046bcf0(1, command == 0xb ? 2 : command == 9 || command == 0x33 ? 3 : 0);
        return result;
    }
    case 6:
    {
        bool attentive = RHSOLDIER_FIELD(char, 0xa2c) != 0;
        if (!attentive && !RHSOLDIER_AT(unsigned char, RHSOLDIER_VBASE, 0x24))
            break;
        int animation = attentive ? 0x8f : command;
        if (RHActorMovement(this)->m_88 & 4)
            result = PerformSeek(order, RHActorMovement(this)->FollowingOrder(), animation, 1);
        else
        {
            if (RHSOLDIER_AT(unsigned char, RHSOLDIER_VBASE, 0x24))
                FUN_004a4a40();
            else
                sprite->Turn();
            RHOrder *following = RHActorMovement(this)->FollowingOrder();
            result = sprite->PerformMotion(order, following, animation, 1, RHActorMovement(this)->FUN_005882e0(), 0, false);
        }
        if (result == 1)
            Unk0046bcf0(1, 2);
        return result;
    }
    case 7: case 0x32: case 0x126:
        if (!RHSOLDIER_FIELD(char, 0xa2c) || (m_144 >= 7 && m_144 <= 11))
            break;
        if (command == 0x32)
        {
            sprite->PerformAction(order, 0x96, 0, false);
            return (m_130->m_10 == 0x1c ? sprite->TurnFast() : sprite->Turn()) ? 2 : 3;
        }
        if (command == 7)
            result = RHActorOrderMotion(this, order, 0x97, 1);
        else if (RHActorMovement(this)->m_88 & 4)
        {
            for (int i = 0; i < 2; ++i)
                result = PerformSeek(order, RHActorMovement(this)->FollowingOrder(), 0x97, 2);
        }
        else
        {
            for (int i = 0; i < 2; ++i)
            {
                sprite->Turn();
                RHOrder *following = RHActorMovement(this)->FollowingOrder();
                result = sprite->PerformMotion(order, following, 7, 2, RHActorMovement(this)->FUN_005882e0(), 0, false);
            }
        }
        if (result == 1)
            Unk0046bcf0(1, 2);
        return result;
    case 10:
        result = RHElementActorNPC::Execute(order);
        if (m_130 && (RHActorMovement(this)->m_88 & 0x4000) &&
            (IsRunEventFrame(sprite, true) || IsRunEventFrame(sprite, false)))
        {
            RHMalignityStimulus event;
            *reinterpret_cast<unsigned short *>(event.m_00) = 0;
            event.m_20 = 0x34;
            VirtualBase().V24(&event);
        }
        return result;
    case 0x34:
        if (order->m_30)
        {
            if (RHElementActor::m_148)
                sprite->SetHeading(order->m_30->m_50->m_20.Unk005fc110(sprite->m_20).FUN_005fcc50(0.57357645f));
            sprite->Turn();
        }
        result = sprite->PerformAction(order, command, 0, false);
        if (result == 0)
            Unk0046bcf0(1, 7);
        return result;
    case 0x6e:
        result = sprite->PerformAction(order, command, 0, false);
        if (result == 1)
            Unk0046bcf0(1, 7);
        else if (result == 3)
            VirtualBase().DispatchWorldEvent(0x39);
        return result;
    case 0x7e:
        if (RHElementActor::m_148)
        {
            RHElement *target = static_cast<RHElement *>(reinterpret_cast<RHUnk00585ea0 *>(m_130)->m_64);
            sprite->SetHeading(target->m_50->m_20.Unk005fc110(sprite->m_20).FUN_005fcc50(0.57357645f));
        }
        sprite->Turn();
        result = sprite->PerformAction(order, 0x7a, 0, false);
        if (result == 0)
        {
            RHElement *target = order->m_30;
            int kind = RHSOLDIER_AT(int, target, 0xb0);
            if (kind == 7 || kind == 8)
            {
                g_pEngine->RemoveElement(target, false, true);
                RHSOLDIER_FIELD(int, 0x4f0) += kind == 7 ? RHSOLDIER_AT(unsigned short, target, 0x168) * 10 : 10;
            }
        }
        else if (result == 3)
            Unk0046bcf0(1, 0);
        return result;
    case 0x8d: case 0x8e: case 0xe9:
        result = sprite->PerformAction(order, command, 0, false);
        if (result == 0 || result == 3)
            RHSOLDIER_FIELD(char, 0xa2c) = command == 0x8d;
        return result;
    case 0x98: case 0xec:
        sprite->PerformAction(order, command, 0, false);
        return 2;
    case 0x99: case 0x9a:
        result = sprite->PerformAction(order, command, 0, false);
        if (result == 3)
            Unk0046bcf0(1, command == 0x99 ? 15 : 7);
        return result;
    case 0x9c:
    {
        if (RHElementActor::m_148)
        {
            RHElementActorHuman *opponent = RHSOLDIER_AT(RHElementActorHuman *, RHSOLDIER_VBASE, 0x80);
            if (opponent)
                sprite->SetHeading(opponent->m_50->m_20.Unk005fc110(sprite->m_20).FUN_005fcc50(0.57357645f));
        }
        sprite->Turn();
        result = sprite->PerformMotion(order, RHActorMovement(this)->FollowingOrder(), command, 5, 1.0f, 0, false);
        if (result == 0)
        {
            RHElementActorHuman *opponent = RHSOLDIER_AT(RHElementActorHuman *, RHSOLDIER_VBASE, 0x80);
            if (opponent && !opponent->IsDead() && !opponent->IsUnconscious() &&
                sprite->m_c.FUN_005df550(opponent->m_50->m_c).Norm() <= RHElementActorHuman::m_25c->GetStrikeMaximalDistance(9))
            {
                opponent->FUN_0047c420(this);
                RHUnk005866a0 *turn = new RHUnk005866a0(1, 0x32, this);
                turn->Unk00586ed0(0x21, reinterpret_cast<int>(opponent));
                turn->Unk00586ed0(0x18, 0);
                turn->Unk00586e00(0x22, false);
                static_cast<RHSequenceManager *>(m_5c)->Unk0058a940("", 0, turn);
                RHSequenceManager::Instance()->Unk0058a940("", 0, new RHUnk005861c0(1, 0x27, opponent, this, RHElementActorHuman::m_25c, 9));
                opponent->m_50->SetHeadingInstantly((sprite->m_d6 + 8) & 15);
            }
            Unk0046bcf0(1, 7);
        }
        return result;
    }
    case 0xa2:
        Unk0046bcf0(1, 16);
        sprite->PerformAction(order, command, 0, false);
        return 2;
    case 0xa3: case 0xd0:
        result = sprite->PerformAction(order, command, 0, false);
        if (result == (command == 0xa3 ? 3 : 0))
            Unk0046bcf0(1, 0);
        return result;
    case 0xa5:
        if (RHElementActor::m_148 && !order->m_30->m_12)
            return 3;
        sprite->Turn();
        result = sprite->PerformAction(order, command, 0, false);
        if (result == 0)
        {
            if (!order->m_30->m_12)
                return 3;
            order->m_30->m_12 = 0;
        }
        else if (result == 1)
            Unk0046bcf0(1, 0);
        else if (result == 3)
        {
            unsigned char &amount = RHSOLDIER_AT(unsigned char, RHSOLDIER_VBASE, 0x24);
            unsigned total = RHSOLDIER_PROFILE(unsigned short, 0x50) + amount;
            amount = total > 100 ? 100 : total;
        }
        return result;
    case 0xa6:
        if (RHElementActor::m_148)
        {
            short delta = rand() % 17 - 8;
            if (delta)
                sprite->SetHeading(sprite->m_d4 + 16 + delta);
            reinterpret_cast<RHArtificialIntelligence *>(RHSOLDIER_VBASE)->Unk00418c40(0x19, 0);
        }
        if (sprite->Turn())
        {
            sprite->PerformAction(order, 0x96, 0, false);
            return 2;
        }
    case 0xd8:
        return sprite->PerformAction(order, command, 0, false);
    case 0xca: case 0xcb: case 0xcc: case 0xcd:
        result = sprite->PerformAction(order, command, 0, false);
        if (result == 0)
            FUN_00486f30(1);
        else if (result == 1)
            FUN_00486f30(command == 0xca || command == 0xcc ? 3 : 2);
        return result;
    case 0xcf: case 0xd1:
        result = sprite->PerformAction(order, command, 0, false);
        if (result == (command == 0xcf ? 0 : 1))
            Unk0046bcf0(19, 0);
        return command == 0xd1 ? 2 : result;
    case 0xea: case 0xeb:
        result = sprite->PerformAction(order, command, 0, false);
        if (result == 0 || result == 3)
        {
            if (command == 0xea)
                Unk0046bcf0(19, 6);
            else
                Unk0046bcf0(1, 4);
        }
        return result;
    case 0xed:
    {
        RHUnk00585ea0 *shot = reinterpret_cast<RHUnk00585ea0 *>(m_130);
        if (RHElementActor::m_148)
            sprite->SetHeading(static_cast<RHElement *>(shot->m_64)->m_50->m_20.Unk005fc110(sprite->m_20).FUN_005fcc50(0.57357645f));
        result = sprite->PerformAction(order, command, sprite->Turn() ? 11 : 0, false);
        if (result == 0)
        {
            ShootWithBowAt(static_cast<RHElement *>(shot->m_64));
            Unk0046bcf0(19, 4);
        }
        return result;
    }
    case 0x10e:
    {
        int voice = GetSpeechID();
        if (voice != 0x4c484453 && sprite->m_186 == 0 && sprite->m_188 == 0)
            FUN_0044d9c0();
        result = sprite->PerformAction(order, command, 0, false);
        if (voice == 0x4c484453 && sprite->m_186 == 40 && sprite->m_188 == 0)
            FUN_0044d9c0();
        return result;
    }
    case 0x122:
        return ExecuteRiderCharge(order);
    }
    return RHElementActorNPC::Execute(order);
}

// FUNCTION: GAME 0x004a44d0
void RHElementActorSoldier::PostProcessPath(RHSequenceElementMovement *movement)
{
    SBGeoPoint2D previous;
    SBGeoPoint2D destination;
    SBGeoVector2D segment;
    RHUnk005fc3b0 offset;
    SBGeoPoint2D midpoint;
    SBGeoPoint2D candidate;
    SBGeoVector2D clearance;
    SBGeoBoundingBox2D bounds;
    RHElementActorHuman::PostProcessPath(movement);
    if (!RHArtificialIntelligence::m_24 || movement->m_10 == 0x13)
        return;

    RHFastFindGrid *grid = g_unk0x6c0a9c;
    clearance = reinterpret_cast<RHEngineReinforcementCalls *>(this)->FUN_004a49e0();
    bounds.FUN_00607da0(RHElement::m_50->Box());
    unsigned short layer = RHElement::m_50->Layer();
    unsigned short increment;
    float scale;
    if (movement->m_94 == 10)
    {
        scale = (RHArtificialIntelligence::m_24 < 30 ? 30 : RHArtificialIntelligence::m_24) * 0.003f;
        increment = 60;
    }
    else
    {
        scale = (RHArtificialIntelligence::m_24 < 30 ? 30 : RHArtificialIntelligence::m_24) * 0.01f;
        increment = 30;
    }
    for (unsigned short pass = 0; pass < RHArtificialIntelligence::m_24; pass += increment)
    {
        previous = RHElement::m_50->m_20;
        unsigned short count = (unsigned short)movement->m_orders.size();
        for (unsigned short index = 0; index < count; ++index)
        {
            RHSequenceOrderList &orders = movement->m_orders;
            orders.GoTo(index);
            RHOrder *order = *orders.m_cursor;
            if (order->m_24 != 6 && order->m_24 != 10)
                continue;
            destination = order->m_14;
            segment = destination.Unk005fc110(previous);
            midpoint = previous.Unk005fc190(0.5f * segment);
            for (unsigned short attempt = 0; attempt < 3; ++attempt)
            {
                offset.Unk005fcd40(rand() & 15, 0.57357645f);
                float displacement = (rand() & 15) * segment.FUN_005fc700(1.0f) * scale;
                offset.FUN_005fc4d0(displacement * g_unk0x006777c8);
                candidate = midpoint.Unk005fc190(offset);
                if (grid->Unk004f9170(previous, candidate, layer, &bounds) &&
                    grid->IsReachableThick(candidate, destination, layer, clearance))
                {
                    RHOrder *copy = new RHOrder(*order);
                    copy->m_14 = candidate;
                    movement->InsertOrder(copy, index);
                    ++index;
                    ++count;
                    break;
                }
            }
            previous = destination;
        }
    }
}

// STUB: GAME 0x004a4a40
void RHElementActorSoldier::FUN_004a4a40()
{
    RHSprite *sprite = RHSOLDIER_FIELD(RHSprite *, 0x50);
    switch ((sprite->m_d4 - sprite->m_d6) & 15)
    {
    case 0:
    case 1:
    case 2:
    case 14:
    case 15:
        sprite->TurnSlow(5);
        break;
    default:
        sprite->TurnSlow(2);
        break;
    }
}

// FUNCTION: GAME 0x004a4aa0
bool RHElementActorSoldier::IsFocusable(const SBGeoPoint2D &point, RHElementActorPC *pc, RHfocus focus) const
{
    if (!RHSOLDIER_FIELD(char, 0x12))
        return false;
    if (focus != 5 && focus != 0x10 && focus != 2 &&
        *(unsigned *)((char *)g_pEngine + 0x4a00) > 1)
        return false;

    switch (focus)
    {
    case 3:
        if (RHSOLDIER_FIELD(void *, 0x500))
            return RHElementActorNPC::IsFocusable(point, pc, (RHfocus)3);
        break;
    case 5:
        if (RHSOLDIER_FIELD(char, 8) ||
            FUN_004860b0() ||
            ((RHSoldierActorCalls *)this)->V130() == 0 ||
            (((RHSoldierActorCalls *)this)->Vf4() && RHSOLDIER_FIELD(int, 0x144) == 3))
            return false;
        return RHSOLDIER_FIELD(RHSprite *, 0x50)->FUN_005b9e30(
            (void *)&point, RHSOLDIER_FIELD(void *, 0x54), false);
    case 0xf:
    {
        unsigned char state = *(unsigned char *)((char *)RHUnk00546050() + 0x20);
        if (state)
        {
            if (!RHSOLDIER_FIELD(char, 8) &&
                (((RHSoldierActorCalls *)this)->V48() ||
                 ((RHSoldierActorCalls *)this)->V130() == 0 ||
                  ((RHSoldierActorCalls *)this)->Vf8() ||
                  ((RHSoldierActorCalls *)this)->Vf4()))
                return false;
            bool includeKey = RHSOLDIER_FIELD(bool, 8);
            return RHSOLDIER_FIELD(RHSprite *, 0x50)->FUN_005b9e30(
                (void *)&point, RHSOLDIER_FIELD(void *, 0x54), includeKey);
        }
        if (RHSOLDIER_FIELD(char, 8) ||
            ((RHSoldierActorCalls *)this)->V130() == 0 ||
            FUN_004860b0() ||
            ((RHSoldierActorCalls *)this)->Vf8() ||
            ((RHSoldierActorCalls *)this)->Vf4())
            return false;
        return RHSOLDIER_FIELD(RHSprite *, 0x50)->FUN_005b9e30(
            (void *)&point, RHSOLDIER_FIELD(void *, 0x54), false);
    }
    }
    return RHElementActorNPC::IsFocusable(point, pc, focus);
}

// STUB: GAME 0x004a4c30
bool RHElementActorSoldier::FUN_004b26a0(const SBGeoPoint2D *point, unsigned short flags, RHElementActorPC *actor)
{
    if (IsVIP() && !actor->IsRobin())
    {
        RHUnk00584d60 *action = new RHUnk00584d60(1, 0x52, actor);
        static_cast<RHSequenceManager *>(m_5c)->Unk0058a940("", 0, action);
        return true;
    }
    int style;
    if (flags & 8)
    {
        if (!RHUnk00546050()->Flag20())
        {
            actor->FUN_0046bb80();
            return true;
        }
        style = 10;
    }
    else
        style = actor->m_50->m_88 == 10 ? 16 : 6;

    if (RHElement::m_08 || IsDead() || IsUnconscious() || DetectionCamp() != 1 || RHSOLDIER_FIELD(void *, 0x500))
        return RHElementActorNPC::FUN_004b26a0(point, flags, actor);

    bool queued = RHUnk00546050()->Flag20();
    RHUnk0051e1e0 *line = static_cast<RHUnk0051e1e0 *>(actor->FUN_00484870(this));
    if (!queued && line)
    {
        const RHUnk0042fde0 &linked = reinterpret_cast<const RHUnk0042fde0 &>(line->m_other->Line());
        float along = linked.FUN_0060ba80(RHElement::m_50->m_20) * linked.FUN_0042fde0().Unk005fc6a0(1.0f);
        const RHUnk0042fde0 &segment = reinterpret_cast<const RHUnk0042fde0 &>(line->Line());
        SBGeoPoint2D destination = line->Second().FUN_005fc200(along * segment.FUN_0042fde0().GetNormalized(1.0f));
        RHSequence *sequence = new RHSequence;
        (new RHSequenceElementMovement(1, 0x14, actor, style, destination, 0, 0.0f, 0))->AppendToSequence(sequence);
        RHUnk005866a0 *action = new RHUnk005866a0(2, 0x32, actor);
        action->Unk00586ed0(0x21, (int)this);
        action->Unk00586ed0(0x18, (int)line);
        action->Unk00586e00(0x22, false);
        action->AppendToSequence(sequence);
        static_cast<RHSequenceManager *>(m_5c)->Launch("", 0, sequence);
        return true;
    }

    RHSequence *sequence = new RHSequence;
    RHSequenceElementMovement *movement = new RHSequenceElementMovement(1, 0x15, actor, style, this,
        (float)actor->m_25c->GetRange(1), 0);
    movement->AppendToSequence(sequence);
    RHSequence *continuation = new RHSequence;
    RHUnk005866a0 *action = new RHUnk005866a0(1, 0x32, actor);
    action->Unk00586ed0(0x21, (int)this);
    action->Unk00586ed0(0x18, 0);
    action->Unk00586e00(0x22, false);
    action->AppendToSequence(continuation);
    movement->m_68 = continuation;
    if (queued)
    {
        {
            unsigned short focus = RHUnk00546050()->Value26();
            RHUnk00613e90 position;
            actor->SetQuickActionSequence(sequence, 0, focus, g_unk0x6c10e8->AddTitbit(
                position, 0, (RHtitbitKind)3, this, 9, actor, style == 10, -1));
        }
        RHUnk00546050()->RHUnk005460c0(RHUnk00549250(6, 0));
    }
    else
        static_cast<RHSequenceManager *>(m_5c)->Launch("", 0, sequence);
    return true;
}


#define SBGEO_BOUNDINGBOX2D_VIEW
#include "RHActorSequenceStorage.h"

inline RHUnk0045aaf0 *RHElementActorSoldier::InteractionSequence(RHSoldierActorCalls *target)
{
    if (((RHSoldierActorCalls *)this)->Vf8() && !target->V168())
    {
        RHUnk0045aaf0 *sequence = (RHUnk0045aaf0 *)((char *)this + 0x14);
        sequence->FUN_0045abc0(0x23, 0, 0);
        RHSOLDIER_FIELD(char, 0x6e5) = 1;
        return sequence;
    }
    RHUnk0045aaf0 *sequence = (RHUnk0045aaf0 *)((char *)this + 0x14);
    sequence->FUN_0045abc0(0x40, 0, 0);
    RHElement::m_a0 = 0;
    m_92 = 1;
    RHSOLDIER_FIELD(char, 0x6e5) = 1;
    RHElement::m_a4 = 2;
    return sequence;
}

// FUNCTION: GAME 0x004a5190
RHUnk0045aaf0 *RHElementActorSoldier::MouseFocus(RHElementActorPC *target)
{
    if (!((RHSoldierActorCalls *)this)->V48() && !RHSOLDIER_FIELD(char, 0x1ce))
        return InteractionSequence((RHSoldierActorCalls *)target);
    return RHElementActorNPC::MouseFocus(target);
}

// Parked: VC6 duplicates the EH/store return tail instead of sharing the incoming AL value.
// STUB: GAME 0x004a5230
void RHElementActorSoldier::SetAttentiveMode(bool value, bool flag)
{
    if (value != *(bool *)((char *)this + 0xa2d))
    {
        RHUnk00584d60 *element;
        if (value == true)
            element = new RHUnk00584d60(1, 0x83, this);
        else if (flag == true && *(unsigned short *)(*(char **)((char *)((RHUnk005b5e00 *)*(void **)((char *)this + 0x50))->Unk() + 4) + 0x1d2) != 0xffff)
            element = new RHUnk00584d60(1, 0x85, this);
        else
            element = new RHUnk00584d60(1, 0x84, this);
        (*reinterpret_cast<RHSequenceManager **>((char *)this + 0x5c))->Unk0058a940("", 0, element);
    }
    *(bool *)((char *)this + 0xa2d) = value;
}

// FUNCTION: GAME 0x004a5790
bool RHElementActorSoldier::Serialize(SBFile &file)
{
    if (!RHElementActorNPC::Serialize(file))
        return false;

    // STRING: GAME 0x6ae960
    RHSerializeName(file, "RHElementActorSoldier");

    if (file.Access(&m_unkA3c, 4) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0,
                 // STRING: GAME 0x6ae880
                 "P:\\Robin Hood\\RHelementactorsoldier.cpp",
                 2518,
                 "Serialize failed reason is %s",
                 reason);
        return false;
    }

    return true;
}

// FUNCTION: GAME 0x004a5340
bool RHElementActorSoldier::MakeFinalActionTransition(unsigned long flags, RHSequenceElement *transition)
{
    RHSoldierTransition *element = reinterpret_cast<RHSoldierTransition *>(transition);
    if ((flags & 0x80) && !RHSOLDIER_FIELD(unsigned char, 0xa2c))
    {
        ((RHSoldierActorCalls *)this)->V78(element, 0x83);
        return true;
    }
    if ((flags & 4) && RHSOLDIER_FIELD(unsigned char, 0xa2c) == 1)
        return true;
    if (flags & 0x200)
    {
        if (element->m_40 != 0)
        {
            if (element->m_40 > 3 && element->m_40 <= 5)
                ((RHSoldierActorCalls *)this)->V78(element, 0x24);
        }
        else
        {
            ((RHSoldierActorCalls *)this)->V78(element, 0x1d);
            ((RHSoldierActorCalls *)this)->V78(element, 0x24);
        }
        element->m_40 = 5;
        return true;
    }
    return RHElementActorHuman::MakeFinalActionTransition(flags, transition);
}

// FUNCTION: GAME 0x004a53d0
bool RHElementActorSoldier::MakeActionTransition(unsigned long flags, RHSequenceElement *transition)
{
    RHSoldierTransition *element = reinterpret_cast<RHSoldierTransition *>(transition);
    if (RHSOLDIER_FIELD(unsigned char, 0xa2c) == 1 && (flags & 1) && !(flags & 0x80))
        ((RHSoldierActorCalls *)this)->V78(element, 0x84);
    if (RHSOLDIER_FIELD(int, 0x144) != 6)
        return RHElementActorHuman::MakeActionTransition(flags, transition);
    if ((flags & 1) && !(flags & 0x10000))
    {
        ((RHSoldierActorCalls *)this)->V78(element, 0x25);
        if (!(flags & 8))
        {
            ((RHSoldierActorCalls *)this)->V78(element, 0x20);
            element->m_40 = 0;
            return true;
        }
        element->m_40 = 4;
    }
    return true;
}

static inline bool RHSoldierReactionState(RHElementActorSoldier *actor)
{
    char *base = (char *)actor + (*(int **)((char *)actor + 0x49c))[1];
    switch (*(int *)(base + 0x4a8))
    {
    case 0:
        return false;
    case 1:
    case 2:
    case 3:
        return true;
    case 4:
    {
        int type = *(int *)(base + 0x4b0);
        if (type >= 0xa9 && type <= 0xab)
            return false;
        return true;
    }
    case 5:
    case 6:
        return false;
    }
    return false;
}

// FUNCTION: GAME 0x004a5460
bool RHElementActorSoldier::IsAbleToFight()
{
    if (((RHSoldierActorCalls *)this)->V48() || RHSOLDIER_FIELD(unsigned char, 0x1ce) ||
        *(int *)(RHSOLDIER_FIELD(char *, 0x50) + 0x8c) == 0x12 || RHSOLDIER_FIELD(void *, 0x254) ||
        !RHSOLDIER_FIELD(unsigned char, 0x12))
        return false;
    return RHSoldierReactionState(this);
}

// FUNCTION: GAME 0x004a54f0
bool RHElementActorSoldier::IsAbleToHelp()
{
    if (((RHSoldierActorCalls *)this)->V48() || RHSOLDIER_FIELD(unsigned char, 0x1ce))
        return false;
    switch (*(int *)(RHSOLDIER_VBASE + 0xc))
    {
    case 0:
        return false;
    case 1:
    case 2:
        return true;
    case 3:
        switch (*(int *)(RHSOLDIER_VBASE + 0x14))
        {
        case 0x47:
        case 0x5f:
        case 0x60:
        case 0x61:
        case 0x62:
        case 0x6d:
        case 0x79:
        case 0x7a:
            return true;
        }
        return false;
    case 4:
    case 5:
    case 6:
        return false;
    }
    return false;
}

// FUNCTION: GAME 0x004a55b0
void RHElementActorSoldier::UpdateLeftCombatNeighbour(RHElementActorHuman *neighbour)
{
    if (m_33c)
        m_33c->SetRightCombatNeighbour(0);
    m_33c = static_cast<RHElementActorSoldier *>(neighbour);
    if (neighbour)
    {
        neighbour->UpdateRightCombatNeighbour(0);
        m_33c->SetRightCombatNeighbour(static_cast<RHElementActorNPC *>(this)->m_npcActor);
    }
}

// FUNCTION: GAME 0x004a5610
void RHElementActorSoldier::UpdateRightCombatNeighbour(RHElementActorHuman *neighbour)
{
    if (m_340)
        m_340->SetLeftCombatNeighbour(0);
    m_340 = static_cast<RHElementActorSoldier *>(neighbour);
    if (neighbour)
    {
        neighbour->UpdateLeftCombatNeighbour(0);
        m_340->SetLeftCombatNeighbour(static_cast<RHElementActorNPC *>(this)->m_npcActor);
    }
}

// FUNCTION: GAME 0x004a5670
bool RHElementActorSoldier::IsHeavy() const
{
    return RHSOLDIER_PROFILE(RHSoldierProfileFlags, 0x5c).m_bit2;
}

// FUNCTION: GAME 0x004a5680
bool RHElementActorSoldier::IsRider() const
{
    return RHSOLDIER_PROFILE(RHSoldierProfileFlags, 0x5c).m_bit1;
}

// FUNCTION: GAME 0x004a5690
bool RHElementActorSoldier::IsVIP() const
{
    return RHSOLDIER_PROFILE(RHSoldierProfileFlags, 0x5c).m_bit3;
}

// FUNCTION: GAME 0x004a56a0
bool RHElementActorSoldier::IsSoldierObservingSwordfight()
{
    int type = *(int *)(RHSOLDIER_VBASE + 0x14);
    if (type >= 0xa7 && (type <= 0xa8 || type == 0xf9))
        return true;
    return false;
}

// FUNCTION: GAME 0x004a56d0
int RHElementActorSoldier::DeterminePriority(RHSequenceElement *element)
{
    int kind = element->m_5c;
    if (kind == 0xb)
    {
        switch (element->m_10)
        {
        case 0x89:
            return 7;
        case 0x54:
        case 0x8a:
        case 0x8b:
        case 0x8c:
        case 0x8d:
        case 0x8e:
        case 0x90:
            return 8;
        default:
            return RHElementActorNPC::DeterminePriority(element);
        }
    }
    return kind;
}

// FUNCTION: GAME 0x004a5770
void RHElementActorSoldier::SendCondolationCard(RHSequenceElement *element)
{
    if (element->m_10 == 0x89)
        RHSOLDIER_FIELD(unsigned char, 0x4f4) = 0;
    RHElementActorNPC::SendCondolationCard(element);
}

// FUNCTION: GAME 0x004a5810
void RHElementActorSoldier::SetAppleSmell(bool enabled)
{
    if (enabled) {
        if (m_unkA3c == 0) {
            RHUnk00613e90 position;
            FUN_00478e50(position);
            ((RHTitbits *)g_unk0x6c10e8)->AddTitbit(position,
                *(unsigned short *)(RHSOLDIER_FIELD(char *, 0x50) + 0xde),
                (RHtitbitKind)13, (RHElement *)this, 3, 0, false, -1);
        }
        m_unkA3c = 1500;
    }
    else
        m_unkA3c = 0;
}

#include "RHActorWorldPoint.h"
#include "RHArtificialMalignityCore.h"

static inline void RHSoldierSetHeading(void *position, unsigned short heading)
{
    RHSOLDIER_AT(unsigned short, position, 0xd4) = heading & 0xf;
    RHSOLDIER_AT(unsigned short, position, 0xd6) = heading & 0xf;
}

// FUNCTION: GAME 0x004a5890
char RHElementActorSoldier::FUN_004b9f40()
{
    if ((unsigned int)m_unkA3c > 0)
    {
        if (--m_unkA3c == 0)
            g_unk0x6c10e8->FUN_005c8120(0xd, (RHElement *)this);
    }
    switch (*(int *)(RHSOLDIER_VBASE + 0x14))
    {
    case 0x98:
    case 0x99:
    case 0xb0:
    case 0xb1:
    case 0xb2:
        if (*(void **)(RHSOLDIER_VBASE + 0x80))
            RHSoldierSetHeading((char *)RHSOLDIER_FIELD(void *, 0x50) + 4,
                ((RHUnk005fc3b0 *)&(*(RHElement **)(RHSOLDIER_VBASE + 0x80))->FUN_004237d0()
                    .Unk005fc110(((RHElement *)this)->FUN_004237d0()))->FUN_005fcc50(0.57357645f));
        break;
    }
    ((RHArtificialMalignity *)((char *)this + 0x6e8))->FUN_0044da40();
    return RHElementActorNPC::FUN_004b9f40();
}

// FUNCTION: GAME 0x004a5a00
void RHElementActorSoldier::GetWounded(unsigned long amount, RHElement *source)
{
    if (!((RHSoldierActorCalls *)this)->V48())
    {
        RHElementActorHuman::GetWounded(amount, source);
        if (((RHSoldierActorCalls *)this)->V130() == 1 && ((RHSoldierActorCalls *)this)->V48())
            ((RHUnk00450b60 *)g_unk0x6c07fc)->Unk(2, 0x32);
    }
}

// FUNCTION: GAME 0x004a5a50
void RHElementActorSoldier::UpdateShield()
{
    SBGeoVector2D direction = ((RHElementActor *)this)->FUN_004135b0();
    char *profile = *(char **)(RHSOLDIER_FIELD(char *, 0x25c) + 4);
    unsigned short height = *(unsigned short *)(profile + 0x18);
    unsigned short width = *(unsigned short *)(profile + 0x1a);
    RHUnk00613e90 position = *(RHUnk00613e90 *)(RHSOLDIER_FIELD(char *, 0x50) + 0x10);
    position.x += direction.m_x * 20.0f;
    position.y += direction.m_y * 20.0f;
    if (height < 40)
        position.z += 50 - height;
    else
        position.z += 10.0f;
    ((RHSightObstacle *)((char *)this + 0x294))->UpdateBox(position, direction, RHUnk00613e90(width, 5.0f, height));
}

// FUNCTION: GAME 0x004a5b70
void RHElementActorSoldier::WarnForStrike(RHElementActorHuman *actor)
{
    ((RHMalignityAlertCalls *)RHSOLDIER_VBASE)->FUN_0042c890(0x19, actor);
}

// FUNCTION: GAME 0x004a5b90
unsigned short RHElementActorSoldier::GetConcussionHealingSpeed() const
{
    return RHSOLDIER_PROFILE(unsigned short, 0x7c);
}

bool RHElementActorSoldier::IsHurtableByArrow(RHElementArrow *arrow) const
{
    if (RHElementActorHuman::IsHurtableByArrow(arrow) == true)
    {
        unsigned short chance = RHElementActorHuman::m_25c->m_profile->m_14;
        bool result = rand() % 101 > chance;
        return result;
    }
    return false;
}


// FUNCTION: GAME 0x004a5ba0
unsigned short RHElementActorSoldier::GetShootingAbility()
{
    if (!*(unsigned char *)(RHSOLDIER_VBASE + 0x24))
        return FUN_00438710(
            RHSOLDIER_PROFILE(unsigned short, 0x3c), 0.5f, 2.0f, 100);
    return FUN_00438710(
        RHSOLDIER_PROFILE(unsigned short, 0x3c), 0.5f, 2.0f, 100) *
        (1.0f - *(unsigned char *)(RHSOLDIER_VBASE + 0x24) * 0.01f);
}

// FUNCTION: GAME 0x004a5c30
void RHElementActorSoldier::SetOutlineColors()
{
    if (RHSOLDIER_FIELD(void *, 0xa1c) && RHSOLDIER_PROFILE(RHSoldierProfileFlags, 0x5c).m_bit3) {
        RHSOLDIER_FIELD(unsigned short, 0x98) = g_unk0x6c11d0->Unk(115, 40, 203);
        RHSOLDIER_FIELD(unsigned short, 0x94) = g_unk0x6c11d0->Unk(115, 40, 203);
        RHSOLDIER_FIELD(unsigned short, 0x96) = g_unk0x6c11d0->Unk(115, 40, 203);
    }
    else {
        RHSOLDIER_FIELD(unsigned short, 0x98) = g_unk0x6c11d0->Unk(255, 0, 0);
        RHSOLDIER_FIELD(unsigned short, 0x94) = g_unk0x6c11d0->Unk(255, 0, 0);
        RHSOLDIER_FIELD(unsigned short, 0x96) = g_unk0x6c11d0->Unk(255, 0, 0);
        RHSOLDIER_FIELD(unsigned short, 0x9a) = g_unk0x6c11d0->Unk(255, 255, 0);
        RHSOLDIER_FIELD(unsigned short, 0x9c) = g_unk0x6c11d0->Unk(0, 120, 255);
    }
}

// FUNCTION: GAME 0x004a5d30
int RHElementActorSoldier::DetectionCamp()
{
    return RHSOLDIER_PROFILE(RHSoldierProfileFlags, 0x5c).m_bit0 == 1;
}

// FUNCTION: GAME 0x004a5d50
void RHElementActorSoldier::SendBeforeDoorToFight(RHMalignityPosition position, unsigned short first, unsigned short second, RHElementActorHuman *actor)
{
    RHSoldierDoorPayload payload;
    payload.m_18 = actor;
    *(RHMalignityPosition *)payload.m_04 = position;
    payload.m_00 = second;
    payload.m_14 = first;
    ((RHSoldierStimulusCalls *)RHSOLDIER_VBASE)->FUN_004a5dc0(0x33, payload);
}

// FUNCTION: GAME 0x004a5dc0
void RHSoldierStimulusCalls::FUN_004a5dc0(unsigned type, const RHSoldierDoorPayload &payload)
{
    RHMalignityStimulus stimulus;
    stimulus.m_20 = type;
    *(RHSoldierDoorPayload *)stimulus.m_00 = payload;
    stimulus.m_type = 8;
    V24(&stimulus);
}

// SYNTHETIC: GAME 0x004a5e60
// ??_ERHElementActorSoldier@@WBAE@AEPAXI@Z

// SYNTHETIC: GAME 0x004a5ef0
// ??_ERHElementActorSoldier@@$4PPPPPPPM@KEE@AEPAXI@Z

// FUNCTION: GAME 0x004a64a0
void RHSoldierStimulusCalls::FUN_004a64a0(unsigned type, const RHMalignityPosition &position)
{
    RHMalignityStimulus stimulus;
    stimulus.m_20 = type;
    *(RHMalignityPosition *)stimulus.m_00 = position;
    stimulus.m_type = 2;
    V24(&stimulus);
}

// Force emission: a virtual is only emitted if its vtable is needed; this
// non-inlinable out-of-line call keeps RHElementActorSoldier::Serialize in the
// build.
void RHElementActorSoldier::Emit(SBFile &file)
{
    RHElementActorSoldier::MouseFocus(0);
    Serialize(file);
    SetAppleSmell(false);
    RHElementActorSoldier::UpdateShield();
    RHElementActorSoldier::GetShootingAbility();
    SetOutlineColors();
    RHMalignityPosition position;
    RHElementActorSoldier::SendBeforeDoorToFight(position, 0, 0, 0);
    ((RHSoldierStimulusCalls *)this)->FUN_004a64a0(0, position);
    SBGeoPoint2D focusPoint;
    RHElementActorSoldier::IsFocusable(focusPoint, 0, (RHfocus)0);
    InitializeFromMissionStream(file);
    FUN_004a4a40();
    Translate(0, (RHcommand)0);
}
