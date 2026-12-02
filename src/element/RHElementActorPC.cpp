#include "RHElementActorPC.h"
#include "RHPortraitFullLifetime.h"
#include "RHElementActorPC_calls.h"
#include "RHPCStatusCore.h"
#include "RHPlayerProfileAccess.h"
#include "RHCampaignPropertyCalls.h"
#include "RHMalignityActorCalls.h"
#include "RHEngineActorActionCalls.h"
#include "RHHumanActorCalls.h"
#include "RHWidgetPortraitClass.h"
#include "RHActorMessage.h"
#include "RHActorTranslation.h"
#include "RHActorInteractionDistance.h"
#include "RHPCSelectionQueryCalls.h"
#include "RHElementActorHumanCore.h"
#include "RHHumanSequenceElement.h"
#include "RHSequenceElementDamage.h"
#include "RHPortraitActorCalls.h"
#include "RHPathQueryCalls.h"
#include "SBGeoVector2D.h"
#include "RHBow.h"
#include "RHTitbits.h"
#include "RHMalignityPosition.h"
#include "RHUnk004a6310.h"
#include "RHProjectileInitCalls.h"
#include "RHSequenceManager.h"
#include "RHEngine.h"
#include "RHProjectileVector.h"
#include "RHSightObstacle.h"
#include "RHActorWorldPoint.h"
#include "RHElementTarget.h"
#include "RHSpriteCore.h"
#include "RHspriteRenderingInfoCore.h"
#include "RHMessenger.h"
#include "RHSectorActorList.h"
#include "RHDrawManagerCore.h"
#include "SBDrawViewport.h"
#include "SBListCursor.h"

#include "RHPlayerProfileManagerStorage.h"
class RHEngine;
extern RHEngine *g_pEngine;
extern char g_consoleInvisible;
RHMessenger *RHUnk00546050();

extern "C" int rand();

class RHActorTranslationSequenceCalls;

DECOMP_SIZE_ASSERT(RHElementActorPC, 0x60c)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorPC, m_92) == 0x92)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorPC, m_a0) == 0xa0)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorPC, m_a4) == 0xa4)
DECOMP_SIZE_ASSERT(RHUnk00549250, 0x14)
DECOMP_SIZE_ASSERT(SBGeoBoundingBox2D, 0x14)
DECOMP_SIZE_ASSERT(RHPortraitMessageWidget, 0xe8)
DECOMP_SIZE_ASSERT(RHProfileManager, 0x70)
DECOMP_SIZE_ASSERT(RHUnk00613e90, 0x0c)
DECOMP_SIZE_ASSERT(RHUnk005df510, 0x0c)
DECOMP_SIZE_ASSERT(RHSightObstacle, 0x15c)
DECOMP_SIZE_ASSERT(RHPCDescription, 0x48)
DECOMP_STATIC_ASSERT(offsetof(RHPCDescription, m_profile) == 0x40)
DECOMP_SIZE_ASSERT(RHPCSequenceDelegateCalls, 0x04)
DECOMP_SIZE_ASSERT(RHPCSequenceDelegateCalls::VTable, 0x54)
DECOMP_SIZE_ASSERT(SBGeoPoint2D, 8)
DECOMP_SIZE_ASSERT(SBGeoVector2D, 8)
DECOMP_SIZE_ASSERT(RHUnk004237d0, 0x54)
DECOMP_STATIC_ASSERT(offsetof(RHUnk004237d0, m_50) == 0x50)
DECOMP_STATIC_ASSERT(offsetof(RHPositionInterface, m_20) == 0x20)
DECOMP_STATIC_ASSERT(offsetof(RHPositionInterface, m_d6) == 0xd6)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorPC, m_4ec) == 0x4ec)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorPC, m_4f0) == 0x4f0)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorPC, m_lastDroppedBonus) == 0x4f8)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorPC, m_stackDroppedBonus) == 0x4fc)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorPC, m_lastDropHeading) == 0x4fd)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorPC, m_55c) == 0x55c)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorPC, m_584) == 0x584)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorPC, m_590) == 0x590)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorPC, m_5d4) == 0x5d4)

// STUB: GAME 0x004902d0
RHElementActorPC::~RHElementActorPC()
{
    for (int i = 0; i < 19; ++i)
    {
        if (m_messages[i])
            m_messages[i]->FUN_00549050(1);
    }
    delete m_4ec;
}

// STUB: GAME 0x00491570
void *RHElementActorPC::Refresh(unsigned long surface, float scale, const SBGeoBoundingBox2D &view, unsigned long flags)
{
    SBGeoBoundingBox2D sourceBox;
    SBGeoBoundingBox2D destinationBox;
    RHspriteRenderingInfo info;
    void *sequence = 0;

    FUN_0049c270();
    if (m_92)
    {
        RHActorPCField<unsigned short>(this, 0x488) = 100;
    }
    else if (!(flags & 0x80000000) && RHActorPCField<int>(this, 0x480) == 0)
    {
        RHActorPCField<char>(this, 0x604) = 0;
    }
    else
    {
        if (!RHActorPCField<char>(this, 0x604))
        {
            RHActorPCField<char>(this, 0x604) = 1;
            RHActorPCField<int>(this, 0x480) = RHActorPCField<int>(this, 0x484);
        }
        else if (RHActorPCField<int>(this, 0x480) > 0)
            --RHActorPCField<int>(this, 0x480);
        if (RHActorPCField<int>(this, 0x480) == 0)
        {
            RHActorPCField<char>(this, 0x48a) = 1;
            RHActorPCField<float>(this, 0x48c) = 1.0f;
        }
        else if (!RHActorPCField<char>(this, 0x48a))
        {
            RHActorPCField<short>(this, 0x488) =
                (short)(RHActorPCField<int>(this, 0x480) * 60 / RHActorPCField<int>(this, 0x484)) + 40;
        }
        else
        {
            RHActorPCField<short>(this, 0x488) =
                (short)((RHActorPCField<int>(this, 0x484) - RHActorPCField<int>(this, 0x480)) * 60 /
                        RHActorPCField<int>(this, 0x484)) + 40;
        }
    }

    {
        void *order = RHActorPCField<void *>(this, 0x134);
        int command = order ? *(int *)((char *)order + 0x24) : 0x11b;
        unsigned count = RHActorPCField<unsigned>(this, 0x14c);
        if (count != 0 && (command == 0xfc || command == 0xfe) && count < 5)
        {
            SBDrawViewport viewport;
            SBGeoPoint2D center = *(const SBGeoPoint2D *)((char *)m_50 + 0x24);
            float radius = (command == 0xfc ? 750.0f : 400.0f) * 0.2f * (float)(5 - count);
            g_unk0x6c11d0->FUN_005e5a00(0, viewport, 0);
            RHDrawManager::mpDrawManager->DrawEllipse(viewport, center, (unsigned short)(int)radius, 0xffff);
            g_unk0x6c11d0->FUN_005e5ea0(viewport);
        }
    }

    if (!m_12)
    {
        m_71 = 0;
        m_70 = 0;
        if (RHActorPCField<int>(this, 0x480) == 0 || !m_50->FUN_005b9b60(view, scale))
        {
            m_50->FUN_005b9ce0();
            return 0;
        }
        info.m_surface = m_54;
        info.m_05 = RHUnk00546050()->SpriteMaskMode();
        info.m_color = m_94w;
        info.m_18 = 1;
        info.m_masks = 4;
        m_50->CreateTargetSprite(info);
        return 0;
    }

    unsigned short frame = m_50->FUN_005bb5f0();
    if (frame)
    {
        sequence = (char *)this + 0x14;
        m_14.FUN_0045abf0(frame, *(const SBGeoPoint2D *)((char *)m_50 + 0x24),
            *(int *)((char *)m_50 + 0xfc), 0);
    }

    if (!m_50->FUN_005b9b60(view, scale))
    {
        RHActorPCField<char>(this, 0x605) = 0;
        goto completed;
    }

    {
        void *sector = *(void **)((char *)m_50 + 0xe0);
        if (sector && ((*(unsigned *)((char *)sector + 0x30) >> 13) & 1))
        {
            if (m_254)
                FUN_0047a960((void *)&view, (void *)*(unsigned long *)&scale, 1);
            return 0;
        }
    }

    info.m_surface = m_54;
    info.m_05 = RHUnk00546050()->SpriteMaskMode();
    info.m_color = m_94w;
    info.m_masks = 4;
    info.m_18 = g_pEngine->FUN_004c7d50();
    if (*(int *)((char *)m_50 + 0x8c) == 9)
        info.m_kind = 2;
    if ((info.m_18 == 2 || info.m_18 == 1) &&
        g_unk0x6c0a9c->FUN_004e9570(*(const SBGeoPoint2D *)((char *)m_50 + 0x24),
            *(unsigned short *)((char *)m_50 + 0xde)))
        info.m_18 = 0;
    m_50->CreateTargetSprite(info);

    if (!m_50->FUN_005ba130(view, scale, sourceBox, destinationBox))
        goto completed;

    if (g_consoleInvisible)
    {
        ((SBDrawManager *)m_60)->BlitAlphaConstant(m_54, &sourceBox, surface, &destinationBox, 0x32, 1);
        RHActorPCField<char>(this, 0x605) = 1;
        goto completed;
    }
    if (RHActorPCField<unsigned short>(this, 0x580) > RHActorPCField<unsigned short>(this, 0x582))
    {
        int opacity = (int)(100.0 - (double)RHActorPCField<unsigned short>(this, 0x580) * 100.0 /
                                      (double)RHActorPCField<unsigned short>(this, 0x582));
        ((SBDrawManager *)m_60)->BlitAlphaConstant(m_54, &sourceBox, surface, &destinationBox,
            opacity, 1);
        RHActorPCField<char>(this, 0x605) = 1;
        goto completed;
    }
    if (m_8e == 1)
    {
        ((SBDrawManager *)m_60)->BlitAlphaKeying(m_54, &sourceBox, surface, &destinationBox,
            m_90, *(unsigned short *)((char *)m_68 + 0x48), 1);
        RHActorPCField<char>(this, 0x605) = 1;
        goto completed;
    }
    ((SBDrawManager *)m_60)->FUN_005e6440(m_54, &sourceBox, surface, &destinationBox, 1);
    RHActorPCField<char>(this, 0x605) = 1;

completed:
    if (m_260.count != 0)
    {
        RHSectorActorList *sectorActors = (RHSectorActorList *)((char *)g_pEngine + 0x49f8);
        if (sectorActors->Unk004b8f80(this, true) != -1)
        {
            g_pEngine->FUN_004d5a90(this);
            for (int index = 0; index < m_260.count; ++index)
            {
                int count = m_260.count;
                if (m_260.valid)
                {
                    if (index <= (count + 1) / 2)
                    {
                        m_260.cursor = m_260.head->next;
                        std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)m_260.cursor, index, category);
                    }
                    else
                    {
                        m_260.cursor = m_260.head;
                        std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)m_260.cursor, index - count, category);
                    }
                    m_260.valid = false;
                }
                else if (index != m_260.index)
                {
                    int previous = m_260.index;
                    if (index < previous)
                    {
                        if (index < (previous + 1) / 2)
                        {
                            m_260.cursor = m_260.head->next;
                            std::bidirectional_iterator_tag category;
                            FUN_005c9010((RHUnk005c9010Iterator &)m_260.cursor, index, category);
                        }
                        else
                        {
                            std::bidirectional_iterator_tag category;
                            FUN_005c9010((RHUnk005c9010Iterator &)m_260.cursor, index - previous, category);
                        }
                    }
                    else if (index < (previous + count) / 2)
                    {
                        std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)m_260.cursor, index - previous, category);
                    }
                    else
                    {
                        m_260.cursor = m_260.head;
                        std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)m_260.cursor, index - count, category);
                    }
                }
                m_260.index = index;
                *(char *)((char *)m_260.cursor->data + 0x6e5) = 1;
            }
        }
    }
    return sequence;
}

// SYNTHETIC: GAME 0x0048fa10
// RHElementActorPC::`scalar deleting destructor'

extern RHTitbits *g_unk0x6c10e8;
extern double g_unk0x00677d90;
std::wstring FUN_005e23d0(unsigned long id);

// GLOBAL: GAME 0x00677f88
float g_unk0x00677f88 = 75.0f;
RHMessenger *RHUnk00546050();
bool FUN_00453da0(SBFile &file, RHPCDescription *&value);


// STRING: GAME 0x006ae5e0
#define g_actorPCFile "P:\\Robin Hood\\RHelementactorpc.cpp"
// STRING: GAME 0x006ae858
#define g_unknownInitialAction "ACHTUNG : Unknown initial action %d !"

#define RHPC_ACCESS(pointer, size, line) \
    if (file.Access((pointer), (size)) < 0) \
    { \
        SBString *error = file.GetError(); \
        const char *reason = error->m_chars ? error->m_chars : ""; \
        SBAssert(0, g_actorPCFile, line, "Serialize failed reason is %s", reason); \
        return false; \
    }

// FUNCTION: GAME 0x00455ce0
RHPCDescription *RHActorPCProfileCalls::FUN_00455ce0(void *profile)
{
    for (RHPCDescription **it = m_104.begin(); it != m_104.end(); ++it)
    {
        if (RHActorPCField<void *>(*it, 0x40) == profile)
            return *it;
    }
    return 0;
}

// FUNCTION: GAME 0x00455d40
void RHActorPCProfileCalls::FUN_00455d40(RHPCDescription *description)
{
    std::vector<RHPCDescription *> &descriptions = m_104;
    descriptions.insert(descriptions.end(), description);
}

// FUNCTION: GAME 0x0045aaf0
RHUnk0045aaf0::RHUnk0045aaf0()
{
    m_0 = 0;
    m_4 = 0;
}

// FUNCTION: GAME 0x0045ab50
RHUnk0045aaf0::~RHUnk0045aaf0()
{
}

// FUNCTION: GAME 0x0048ec00
void RHScriptBatchCalls::Unk0048ec00(void *scroll)
{
    RHTitbits *titbits = (RHTitbits *)g_unk0x6c10e8;
    if (scroll == RHActorPCField<void *>(this, 0x500))
        return;
    if (!scroll)
        titbits->FUN_005c8120(0xe, (RHElement *)this);
    RHActorPCField<void *>(this, 0x500) = scroll;
    if (scroll)
    {
        titbits->FUN_005c8120(0xe, (RHElement *)this);
        RHUnk00613e90 position;
        titbits->AddTitbit(position, 0, (RHtitbitKind)0xe, (RHElement *)this, 0, 0, false, -1);
    }
}

#include "RHActorProfiles.h"

inline RHPCSpeechList::RHPCSpeechList(const std::allocator<RHPCSpeechValue> &value)
    : allocator(value)
{
    head = (RHPCSpeechNode *)((RHUnk0046eb30 *)this)->Unk0059f720(0, 0);
    count = 0;
    dirty = true;
}

// FUNCTION: GAME 0x0048f280
RHElementActorPC::RHElementActorPC(RHPCDescription *description)
    : RHElementActorHuman(12, false, (RHHumanStatus *)description),
      m_lastDroppedBonus(0), m_stackDroppedBonus(false), m_5e8(0),
      m_5f8(description), m_5fc(description->m_profile), m_600(description)
{
    RHActorPCField<unsigned short>(this, 0x10) = 1;
    if (strcmp(m_5fc->m_04.c_str(), "RobinTown") == 0)
    {
        RHActorPCField<char>(this, 0x5f5) = 1;
        if (((RHBonusEngineView *)g_pEngine)->Flag())
        {
            RHProfileManager *profiles = g_unk0x6c0e84;
            if (profiles == 0)
                g_unk0x6c0e84 = profiles = new RHProfileManager;
            m_5fc = profiles->m_characters.begin()[0];
            m_5f8->m_profile = m_5fc;
            if (strcmp(m_5fc->m_04.c_str(), "RobinHood") != 0)
                SBAssert(1, g_actorPCFile, 0x8d,
                    // STRING: GAME 0x006ae65c
                    "UNGLAUBLICH ABER WAHR : Robin Hood profile is not at position 0 in character profiles !");
        }
    }
    else if (strcmp(m_5fc->m_04.c_str(), "RobinHood") == 0)
    {
        RHActorPCField<char>(this, 0x5f5) = 1;
        if (!((RHBonusEngineView *)g_pEngine)->Flag())
        {
            RHProfileManager *profiles = g_unk0x6c0e84;
            if (profiles == 0)
                g_unk0x6c0e84 = profiles = new RHProfileManager;
            m_5fc = profiles->m_characters.begin()[1];
            m_5f8->m_profile = m_5fc;
            if (strcmp(m_5fc->m_04.c_str(), "RobinTown") != 0)
                SBAssert(1, g_actorPCFile, 0x9c,
                    // STRING: GAME 0x006ae604
                    "UNGLAUBLICH ABER WAHR : Robin Town profile is not at position 1 in character profiles !");
        }
    }
    else
        RHActorPCField<char>(this, 0x5f5) = 0;
    m_604[0] = 0;
    m_496 = g_unk0x6c0689;
    m_5f4[0] = g_unk0x6c0689;
    m_12 = 1;
    for (unsigned i = 0; i < 3; ++i)
    {
        m_quickActionFirst[i] = 0;
        m_quickActionSecond[i] = 0;
        m_544[i] = 0;
        m_quickActionKinds[i] = 0;
        m_quickActionIds[i] = -1;
        m_quickActionStates[i] = 0;
    }
    RHActorPCField<unsigned short>(this, 0x580) = 0;
    RHActorPCField<char>(this, 0x58c) = 0;
    m_92 = 0;
    m_556 = 0;
    m_557 = 0;
    m_558 = 0;
    m_55a = 0xffff;
    m_480 = 0;
    m_98 = g_unk0x6c11d0->Unk(165, 255, 82);
    m_94w = g_unk0x6c11d0->Unk(165, 255, 82);
    m_96 = g_unk0x6c11d0->Unk(165, 255, 82);
    m_48c = 1.0f;
    m_484 = 20;
    m_4e8 = 1;
    for (unsigned j = 0; j < 3; ++j)
    {
        m_508[j] = 0;
        m_50b[j] = false;
    }
    m_500 = 0;
    m_504 = 0;
    m_messages[4] = new RHUnk00549250(1, this, 0);
    m_messages[5] = new RHUnk00549250(1, this, 1);
    m_messages[6] = new RHUnk00549250(1, this, 2);
    m_messages[7] = new RHUnk00549250(3, this, 0);
    m_messages[8] = new RHUnk00549250(3, this, 1);
    m_messages[9] = new RHUnk00549250(3, this, 2);
    m_messages[10] = new RHUnk00549250(10, this, 0);
    m_messages[11] = new RHUnk00549250(10, this, 1);
    m_messages[12] = new RHUnk00549250(10, this, 2);
    m_5cc = 0;
    m_5d4.Set(0.0f, 0.0f, 0.0f);
    m_5e0 = 0;
    RHActorPCField<int>(this, 0x5e4) = 0;
    RHActorPCField<unsigned short>(this, 0x4ea) = 0xffff;
    RHActorPCField<int>(this, 0x5ec) = -1;
    m_144 = 1;
    m_4ec = 0;
    m_5f0 = 12;
    if (RHActorPCField<char>(g_unk0x6c0b3c, 0x5a))
    {
        RHUnk00613e90 position;
        ((RHTitbits *)g_unk0x6c10e8)->AddTitbit(position, 0, (RHtitbitKind)16, (RHElement *)this, 0, 0, false, -1);
    }
    RHActorPCField<char>(this, 0x605) = 0;
}

#include "RHSpriteCore.h"

inline void RHElementActorPC::ApplyProjection(RHBonusProjection *projection)
{
    if (projection)
    {
        if (!(projection->ProjectionFlag() & 1))
            SBAssert(1, g_actorPCFile, 0x639,
                // STRING: GAME 0x006ae734
                "DA F\xc4LLT MIR NICHTS MEHR EIN ! Beam-me (%d,%d) not lying on projection area !", Info()->X(), Info()->Y());
        if (!projection->OtherBounds().FUN_00608400(m_50->m_20))
        {
            const RHBonusInfo &info = *Info();
            SBAssert(1, g_actorPCFile, 0x63d,
                // STRING: GAME 0x006ae6cc
                "DA F\xc4LLT MIR NICHTS MEHR EIN ! Beam-me (%d,%d) map position not lying in projection area screen box !", info.X(), info.Y());
        }
    }
    m_50->SetProjection(projection);
}

// FUNCTION: GAME 0x00491fd0
void RHEngineReinforcementCalls::FUN_00491fd0(const RHbeamMe &beamMe)
{
    RHElementActorPC *actor = (RHElementActorPC *)this;
    *(unsigned short *)((char *)actor + 0x4ea) = beamMe.m_12;
    actor->Initialize();
    ((RHActorPCTemplateCalls *)actor)->FUN_00493660(0);
    {
        SBGeoVector2D vector(*(SBGeoVector2D *)((char *)actor->m_5fc + 0x84));
        RHBonusInfoBase &position = ((RHActorPCInfo *)actor->m_50)->Position();
        ((SBGeoVector2D *)((char *)&position + 0x80))->operator=(vector);
    }
    actor->m_actorInfo->m_4.SetPoint(beamMe.m_point);
    ((RHActorPCInfo *)actor->m_50)->Layer(beamMe.m_8);
    RHFastFindGrid *global = actor->m_64;
    actor->m_actorInfo->m_e0 = beamMe.m_a == 0xffff ? global->m_4184 : global->m_sectors.First()[beamMe.m_a];
    void *const &projectionData = beamMe.m_c != 0xffff
        ? actor->m_64->m_4140[beamMe.m_c] : static_cast<void *>(0);
    RHBonusProjection *projection = static_cast<RHBonusProjection *>(projectionData);
    actor->ApplyProjection(projection);
    actor->m_50->SetMaterial(beamMe.m_e);
    actor->m_actorInfo->m_4.FUN_0055f290();
    actor->m_actorInfo->FUN_005bd560(0, true);
    actor->m_actorInfo->m_4.m_28 = actor->m_actorInfo->m_4.m_c;
    actor->m_actorInfo->RestorePoint();
    RHBonusInfoBase &position = actor->m_actorInfo->m_4;
    position.m_d4 = beamMe.m_10 & 15;
    position.m_d6 = position.m_d4;
    if (g_unk0x6c0691 && beamMe.m_20.size())
        ((RHElementActor *)actor)->InitializeScript((std::string &)beamMe.m_20);
    actor->InitializeAction(beamMe.m_1c);
    ((RHScriptBatchCalls *)actor)->Unk00464630();
}

// FUNCTION: GAME 0x0048f910
unsigned short RHElementActorPC::GetMaxLifePoints()
{
    return 100;
}

// FUNCTION: GAME 0x0048f920
char RHElementActorPC::FUN_0048f920()
{
    return *((char *)this + 0x5f4);
}

// FUNCTION: GAME 0x0048f930
bool RHElementActorPC::FUN_0048f930()
{
    return *(int *)((char *)m_50 + 0x8c) == 11;
}

// FUNCTION: GAME 0x0048f980
bool RHElementActorPC::FUN_0048f980()
{
    return rand() > 0x3fff;
}

// FUNCTION: GAME 0x0048f9a0
char RHElementActorPC::IsRobin() const
{
    return *((char *)this + 0x5f5);
}

// FUNCTION: GAME 0x0048f9b0
unsigned short RHElementActorPC::GetFightingAbility()
{
    return *(unsigned short *)((char *)m_5fc + 0x38);
}

// FUNCTION: GAME 0x0048f9c0
unsigned short RHElementActorPC::GetShootingAbility()
{
    return *(unsigned short *)((char *)m_5fc + 0x36);
}

// FUNCTION: GAME 0x0048f9d0
unsigned short RHElementActorPC::GetEndurance()
{
    return *(unsigned short *)((char *)m_5fc + 0x3a);
}

// FUNCTION: GAME 0x0048f9e0
bool RHElementActorPC::IsVIP() const
{
    return *(bool *)((char *)m_5fc + 0x35);
}

// FUNCTION: GAME 0x0048f9f0
int RHElementActorPC::GetWeaponMaterial()
{
    return RHActorPCField<int>(m_5fc, 0x94);
}

// FUNCTION: GAME 0x0048fa00
int RHElementActorPC::GetArmorMaterial()
{
    return RHActorPCField<int>(m_5fc, 0x98);
}

#include "RHCivilianSpriteView.h"
#include "RHCampaignValueCalls.h"

DECOMP_SIZE_ASSERT(RHPortraitFullLifetime, 0xe58)
DECOMP_STATIC_ASSERT(offsetof(RHCharacterProfile, m_actions) == 0x48)

// FUNCTION: GAME 0x0048fa30
void RHElementActorPC::Initialize()
{
    m_messages[0] = new RHUnk00549250(0x16, this, m_5fc->m_actions[0]);
    m_messages[1] = new RHUnk00549250(0x16, this, m_5fc->m_actions[1]);
    m_messages[2] = new RHUnk00549250(0x16, this, m_5fc->m_actions[2]);
    m_messages[3] = new RHUnk00549250(0x16, this, 0);
    m_messages[13] = new RHUnk00549250(0x23, this, m_5fc->m_actions[0]);
    m_messages[14] = new RHUnk00549250(0x23, this, m_5fc->m_actions[1]);
    m_messages[15] = new RHUnk00549250(0x23, this, m_5fc->m_actions[2]);
    m_messages[16] = new RHUnk00549250(0x24, this, m_5fc->m_actions[0]);
    m_messages[17] = new RHUnk00549250(0x24, this, m_5fc->m_actions[1]);
    m_messages[18] = new RHUnk00549250(0x24, this, m_5fc->m_actions[2]);
    FUN_0047ab00(m_5fc->m_40 - 1, m_5fc->m_44 - 1);

    m_4ec = new RHPortraitFullLifetime(0, this);
    RHWidgetPortrait *const &portrait = reinterpret_cast<RHWidgetPortrait *const &>(m_4ec);
    portrait->FUN_005d75c0(0x27, 0x28, 0x29);
    portrait->FUN_005d7730(GetResourceForCharacter((const std::string &)m_5fc->m_14));
    portrait->FUN_005d7930(0xa5);
    portrait->FUN_005d7a30(0xd1);
    portrait->FUN_005d7b30(0xe0);

    if ((unsigned short)m_5fc->m_54 > 0)
        portrait->SetParametersForAction(0, ConvertActionToResource((const std::string &)m_5fc->m_14, m_5fc->m_actions[0], 0),
            m_messages[0], 0, m_messages[3], m_messages[13], m_messages[16], GetTooltipTextForAction(m_5fc->m_actions[0]));
    else
        portrait->SetParametersForAction(0, ConvertActionToResource((const std::string &)m_5fc->m_14, m_5fc->m_actions[0], 0),
            m_messages[0], 0, m_messages[3], m_messages[3], m_messages[3], GetTooltipTextForAction(m_5fc->m_actions[0]));
    if ((unsigned short)m_5fc->m_56 > 0)
        portrait->SetParametersForAction(1, ConvertActionToResource((const std::string &)m_5fc->m_14, m_5fc->m_actions[1], 1),
            m_messages[1], 0, m_messages[3], m_messages[14], m_messages[17], GetTooltipTextForAction(m_5fc->m_actions[1]));
    else
        portrait->SetParametersForAction(1, ConvertActionToResource((const std::string &)m_5fc->m_14, m_5fc->m_actions[1], 1),
            m_messages[1], 0, m_messages[3], m_messages[3], m_messages[3], GetTooltipTextForAction(m_5fc->m_actions[1]));
    if ((unsigned short)m_5fc->m_58 > 0)
        portrait->SetParametersForAction(2, ConvertActionToResource((const std::string &)m_5fc->m_14, m_5fc->m_actions[2], 2),
            m_messages[2], 0, m_messages[3], m_messages[15], m_messages[18], GetTooltipTextForAction(m_5fc->m_actions[2]));
    else
        portrait->SetParametersForAction(2, ConvertActionToResource((const std::string &)m_5fc->m_14, m_5fc->m_actions[2], 2),
            m_messages[2], 0, m_messages[3], m_messages[3], m_messages[3], GetTooltipTextForAction(m_5fc->m_actions[2]));
    if (!m_5fc->m_actions[2])
        portrait->FUN_005d9920();

    portrait->SetQuickActionResource(0, 14, 15, m_messages[10], m_messages[4], m_messages[7]);
    portrait->SetQuickActionResource(1, 14, 15, m_messages[11], m_messages[5], m_messages[8]);
    portrait->SetQuickActionResource(2, 14, 15, m_messages[12], m_messages[6], m_messages[9]);
    portrait->SetLifeLevel(((RHPCStatus *)m_600)->m_14, 100);
    for (unsigned short slot = 0; slot < 3; ++slot)
    {
        RHaction action = m_5fc->m_actions[slot];
        unsigned short amount = GetAmmoAmount(action);
        static_cast<RHPortraitFullLifetime *>(m_4ec)->SetActionCount(slot, amount);
        if ((!amount && ((RHPCStatus *)m_600)->GetAmmoCounter(action)) ||
            (action == 4 && g_unk0x6c07fc->Get(1) < 50))
        {
            ((RHGamePortraitCalls *)m_4ec)->FUN_005d9950(slot);
            FUN_0049d890(slot);
        }
    }

    m_50->LoadFrameInfo(0, (const std::string &)m_5fc->m_04, (const std::string &)m_5fc->m_14, false);
    if (m_5fc->m_34)
        m_50->LoadFrameInfo(0, (const std::string &)m_5fc->m_04, m_5fc->m_24, true);
    const SBGeoVector2D *extents = m_64->m_4160.First();
    SBGeoVector2D extent(extents[(unsigned char)m_5fc->m_6c[0]]);
    m_50->AssignBox(SBGeoBoundingBox2D(-extent, extent));
    m_50->SetPathFinderIndex((unsigned char)m_5fc->m_6c[0]);
    m_54 = ((SBDrawManager *)m_60)->Unk005e4ed0(((RHCivilianSpriteView *)m_50)->FUN_005bdef0(),
        ((RHCivilianSpriteView *)m_50)->FUN_005bdf20(), 0, false);
    m_58 = ((SBDrawManager *)m_60)->Unk005e4ed0(((RHCivilianSpriteView *)m_50)->FUN_005bdef0() + 4,
        ((RHCivilianSpriteView *)m_50)->FUN_005bdf20(), 0, false);
}

void EmitRHActorPCSmallMethods(RHElementActorPC *actor)
{
    actor->FUN_004a16c0(6, *(RHUnk00613e90 *)actor, 0);
    actor->AbortQuickAction(0);
    actor->SetQuickActionSequence(0, 0, 0, 0);
    actor->SetQuickActionSequence(0, 0, 0);
    actor->SetQuickActionSequence(0, 0, 0, 0, 0);
    actor->GetTooltipTextForAction(0);
    actor->RHElementActorPC::SetLifePoints(0, 0, false);
    actor->RHElementActorPC::SetConcussionOfTheBrain(0, 0, false);
    actor->RHElementActorPC::MouseFocus(actor);
    actor->FUN_004913f0(*(SBGeoBoundingBox2D *)actor, 0.0f);
    actor->RHElementActorPC::CalculateShootingLevel(actor, *(SBGeoPoint2D *)actor, 0, false);
    actor->RHElementActorPC::Kill(actor);
    actor->RHElementActorPC::Instruct((RHSequenceElementCalls *)actor);
    actor->RHElementActorPC::ExecuteImmediately((RHSequenceElement *)actor);
    actor->RHElementActorPC::SendCondolationCard((RHSequenceElement *)actor);
    actor->FUN_0048f920();
    actor->FUN_0048f930();
    actor->FUN_0048f980();
    actor->RHElementActorPC::IsRobin();
    actor->RHElementActorPC::GetShootingAbility();
    actor->RHElementActorPC::GetEndurance();
    actor->RHElementActorPC::IsVIP();
    actor->RHElementActorPC::SoundIsFinished(0);
    actor->RHElementActorPC::GetLifePoints();
}

// FUNCTION: GAME 0x00490910
void RHEngineActorActionCalls::FUN_00490910(unsigned short value)
{
    for (int index = value; index < 2; ++index)
    {
        RHActorPCField<unsigned>(this, 0x52c + index * 4) = RHActorPCField<unsigned>(this, 0x530 + index * 4);
        RHActorPCField<unsigned>(this, 0x514 + index * 4) = RHActorPCField<unsigned>(this, 0x518 + index * 4);
        RHActorPCField<unsigned>(this, 0x520 + index * 4) = RHActorPCField<unsigned>(this, 0x524 + index * 4);
        RHActorPCField<unsigned>(this, 0x538 + index * 4) = RHActorPCField<unsigned>(this, 0x53c + index * 4);
        RHActorPCField<unsigned>(this, 0x544 + index * 4) = RHActorPCField<unsigned>(this, 0x548 + index * 4);
        RHActorPCField<unsigned short>(this, 0x550 + index * 2) = RHActorPCField<unsigned short>(this, 0x552 + index * 2);
    }
    RHActorPCField<unsigned>(this, 0x540) = -1;
    RHActorPCField<unsigned>(this, 0x534) = 0;
    RHActorPCField<unsigned>(this, 0x51c) = 0;
    RHActorPCField<unsigned>(this, 0x528) = 0;
    RHActorPCField<unsigned>(this, 0x54c) = 0;
    RHActorPCField<unsigned short>(this, 0x554) = 0;
}

#include "RHSequenceGenericCalls.h"
#include "RHSequenceConstructionCalls.h"

DECOMP_SIZE_ASSERT(RHSequence, 0x3c)
DECOMP_SIZE_ASSERT(RHUnk00584d60, 0x64)

// STUB: GAME 0x004909a0
void RHElementActorPC::FUN_004909a0(RHSequence *original)
{
    RHSequence *sequence;
    if ((unsigned short)RHActorPCField<std::list<RHSequenceElement *> >(original, 8).size() != 0 &&
        RHActorPCField<std::list<RHSequenceElement *> >(original, 8).back()->m_10 == 0x15)
        sequence = RHActorPCField<RHSequence *>(original->m_elements.back(), 0x68);
    else
        sequence = original;
    unsigned short level;
    int command;
    if ((unsigned short)RHActorPCField<std::list<RHSequenceElement *> >(sequence, 8).size() == 0)
        level = 1;
    else
    {
        level = RHActorPCField<unsigned short>(RHActorPCField<std::list<RHSequenceElement *> >(sequence, 8).back(), 0x14) + 1;
        command = RHActorPCField<std::list<RHSequenceElement *> >(sequence, 8).back()->m_10;
    }
    if (command == 0x23 && RHActorPCField<int>(this, 0x144) != 4 &&
        RHActorPCField<int>(this, 0x144) != 5 && RHActorPCField<int>(this, 0x144) != 6)
    {
        RHActorPCField<std::list<RHSequenceElement *> >(sequence, 8).back()->m_10 = 0xb2;
        return;
    }
    switch (RHActorPCField<int>(m_50, 0x8c))
    {
    case 1:
    {
        if (RHActorPCField<int>(this, 0x144) != 4 && RHActorPCField<int>(this, 0x144) != 5 &&
            RHActorPCField<int>(this, 0x144) != 6)
            return;
        RHUnk00584d60 *action = new RHUnk00584d60(level, 0x1d, this);
        if (!sequence)
        {
            sequence = RHActorPCField<RHSequence *>(original->m_elements.back(), 0x68) = new RHSequence;
        }
        action->AppendToSequence(sequence);
        break;
    }
    case 10:
    {
        if (command == 0x4e)
            return;
        RHUnk00584d60 *action = new RHUnk00584d60(level, 0x4d, this);
        if (!sequence)
        {
            sequence = RHActorPCField<RHSequence *>(original->m_elements.back(), 0x68) = new RHSequence;
        }
        action->AppendToSequence(sequence);
        break;
    }
    case 14:
    {
        RHUnk00584d60 *action = new RHUnk00584d60(level, 0x5d, this);
        if (!sequence)
        {
            sequence = RHActorPCField<RHSequence *>(original->m_elements.back(), 0x68) = new RHSequence;
        }
        action->AppendToSequence(sequence);
        break;
    }
    case 20:
    {
        RHUnk00584d60 *action = new RHUnk00584d60(level, 0x61, this);
        if (!sequence)
        {
            sequence = RHActorPCField<RHSequence *>(original->m_elements.back(), 0x68) = new RHSequence;
        }
        action->AppendToSequence(sequence);
        break;
    }
    default:
        return;
    }
}

// FUNCTION: GAME 0x00493660
void RHActorPCTemplateCalls::FUN_00493660(int value)
{
    if ((char)value || RHActorPCField<int>(RHActorPCField<void **>(g_unk0x6c07fc, 0x178)[0], 0x3c) != 8)
    {
        void *menu = RHActorPCField<void *>(this, 0x4ec);
        if (!RHActorPCField<char>(menu, 0xca9))
            ((RHActorPCEngineCalls *)g_unk0x6c0b3c)->FUN_0050efb0(menu);
    }
}

// FUNCTION: GAME 0x00493a80
int RHUnk00493a80::FUN_00493a80()
{
    if ((RHActorPCField<char>(this, 0x12) ||
         ((unsigned char)(RHActorPCField<unsigned>(RHActorPCField<void *>(RHActorPCField<void *>(this, 0x50), 0xe0), 0x30) >> 13) & 1)) &&
        (!((RHActorPCVTableCalls *)this)->FUN_62() || !RHActorPCField<char>(g_unk0x6c0b3c, 0x57)) &&
        !((RHElementActorHuman *)this)->FUN_004860b0() &&
        RHActorPCField<char>(this, 0x4e8) == 1)
        return 1;
    return 0;
}

// FUNCTION: GAME 0x004936f0
char RHElementActorPC::FUN_004b9f40()
{
    RHEngine *engine = g_pEngine;
    if (!RHActorPCField<unsigned char>(this, 0x58c))
    {
        if (!RHElementActorHuman::FUN_004b9f40())
            return false;
        RHActorPCVTableCalls *actor = (RHActorPCVTableCalls *)this;
        if (RHActorPCField<unsigned char>(this, 0x5f4) && actor->FUN_51() < 100)
        {
            int amount = actor->FUN_51() < 75 ? 75 : actor->FUN_51() + 1;
            actor->FUN_slot53(amount, 0, 1);
            return true;
        }
        if (actor->FUN_51() < 100 &&
            RHActorPCField<int>(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0(), 0x1c) == 0 &&
            RHActorPCField<unsigned>(engine, 0x4a94) % 100 == 0 &&
            RHActorPCField<int>(this, 0x268) == 0 &&
            !((RHUnk005d73d0Actor *)this)->FUN_0049f510())
            actor->FUN_slot53(actor->FUN_51() + 1, 0, 1);
    }
    return true;
}

void EmitRHActorPCRecovery(RHElementActorPC *actor)
{
    actor->FUN_004909a0(0);
    actor->RHElementActorPC::FUN_004b9f40();
}

// STUB: GAME 0x004937e0
bool RHElementActorPC::IsFocusable(const SBGeoPoint2D &point, RHElementActorPC *target, RHfocus focus) const
{
    if (focus != 1 && focus != 16 && RHActorPCField<unsigned>(g_pEngine, 0x4a00) > 1)
        return false;
    RHActorPCVTableCalls *self = (RHActorPCVTableCalls *)this;
    switch (focus)
    {
    case 12:
    case 13:
        return RHActorPCField<char>(this, 0x12) && !self->FUN_0049e720() &&
            (focus == 13 || RHActorPCField<RHSprite *>(this, 0x50)->FUN_005b9e30((void *)&point, RHActorPCField<void *>(this, 0x54), false));
    case 1:
        if (!RHActorPCField<char>(this, 0x12) || !(char)((RHUnk00493a80 *)this)->FUN_00493a80())
            return false;
        if (RHActorPCField<int>(m_50, 0x8c) == 14 && target && ((RHElementActorPC *)target)->HasContextualAction(22))
            return false;
        return RHActorPCField<RHSprite *>(this, 0x50)->FUN_005b9e30((void *)&point, RHActorPCField<void *>(this, 0x54), false);
    case 3:
        if (!RHActorPCField<char>(this, 0x12))
            return false;
        if (RHActorPCField<int>(m_50, 0x8c) == 14 && ((RHElementActorPC *)target)->HasContextualAction(22) &&
            RHActorPCField<int>(target, 0x268) == 0)
            return RHActorPCField<RHSprite *>(this, 0x50)->FUN_005b9e30((void *)&point, RHActorPCField<void *>(this, 0x54), false);
        if (((RHElementActorHuman *)this)->FUN_004860b0() &&
            !RHActorPCField<unsigned short>(this, 0x23c) && !RHActorPCField<int>(this, 0x254) &&
            !RHActorPCField<char>(this, 0xa6) &&
            (((RHElementActorPC *)target)->HasContextualAction(25) || ((RHElementActorPC *)target)->HasContextualAction(26)))
            return RHActorPCField<RHSprite *>(this, 0x50)->FUN_005b9e30((void *)&point, RHActorPCField<void *>(this, 0x54), false);
        return RHElementActorHuman::IsFocusable(point, target, focus);
    case 10:
    case 11:
        if (!RHActorPCField<char>(this, 0x12) &&
            !((unsigned char)(RHActorPCField<unsigned>(RHActorPCField<void *>(m_50, 0xe0), 0x30) >> 13) & 1))
            return false;
        if (*((char *)RHUnk00546050() + 0x20))
        {
            if (self->FUN_0049e720())
                return false;
            return focus == 11 || RHActorPCField<RHSprite *>(this, 0x50)->FUN_005b9e30((void *)&point, RHActorPCField<void *>(this, 0x54), false);
        }
        if (self->FUN_0049e720() || self->FUN_51() >= 100 || ((RHUnk005d73d0Actor *)this)->FUN_0049f510() ||
            RHActorPCField<unsigned short>(this, 0x23c) || RHActorPCField<int>(m_50, 0x8c) == 7)
            return false;
        return focus == 11 || RHActorPCField<RHSprite *>(this, 0x50)->FUN_005b9e30((void *)&point, RHActorPCField<void *>(this, 0x54), false);
    default:
        return RHElementActorHuman::IsFocusable(point, target, focus);
    }
}

// FUNCTION: GAME 0x00493ae0
int RHElementActorPC::CanExecuteCommands(bool allow, bool) const
{
    if (IsDead() || m_1ce || m_23c)
        return 0;
    if (m_50->m_88 == 0x12)
        return 0;
    if (!allow && ((unsigned short)(RHActorPCField<unsigned>(m_50->m_dc, 0x30) >> 13) & 1))
        return 0;
    return 1;
}

// FUNCTION: GAME 0x00494850
int RHElementActorPC::DeterminePriority(RHSequenceElement *element)
{
    int kind = RHActorPCField<int>(element, 0x5c);
    if (kind == 0xb)
    {
        switch (RHActorPCField<int>(element, 0x10))
        {
        case 0x2d: case 0x53: case 0x5d: case 0x5e: case 0x5f:
        case 0x60: case 0x61: case 0x62: case 0x63: case 0x64:
            return 0;
        case 0x4d: case 0x4e:
            return 7;
        case 0x54: case 0x57: case 0x58: case 0x59: case 0x5a:
        case 0x5b: case 0x5c: case 0x65: case 0x66: case 0x67:
        case 0x68: case 0x69: case 0x6d: case 0x6e: case 0x6f:
        case 0x70: case 0x71: case 0x72: case 0x73: case 0x74: case 0x75:
            return 8;
        case 0x18: case 0x51: case 0x52:
            return 10;
        }
        return RHElementActorHuman::DeterminePriority(element);
    }
    return kind;
}

// STUB: GAME 0x00493da0
bool RHElementActorPC::Serialize(SBFile &file)
{
    RHSerializeName(file, "RHElementActorPC");
    if (file.m_version >= 0x23)
        RHPC_ACCESS(&m_5f0, 4, 0x8d4);
    RHEngine *engine = g_pEngine;
    FUN_00453da0(file, m_5f8);
    m_5fc = m_5f8->m_profile;
    m_600 = m_5f8;
    RHPC_ACCESS(&m_4e8, 1, 0x8df);
    RHPC_ACCESS((char *)this + 0x4ea, 2, 0x8e0);
    RHPC_ACCESS((char *)this + 0x604, 1, 0x8e2);
    RHPC_ACCESS((char *)this + 0x557, 1, 0x8e3);
    RHPC_ACCESS((char *)this + 0x558, 1, 0x8e4);
    RHPC_ACCESS((char *)this + 0x556, 1, 0x8e5);
    RHPC_ACCESS((char *)this + 0x5f4, 1, 0x8e6);
    RHPC_ACCESS((char *)this + 0x58c, 1, 0x8e7);
    RHPC_ACCESS((char *)this + 0x606, 1, 0x8e9);
    RHPC_ACCESS((char *)this + 0x580, 2, 0x8ea);
    RHPC_ACCESS(&m_500, 4, 0x8ec);
    RHPC_ACCESS(&m_504, 4, 0x8ed);
    {
        for (unsigned short i = 0; i < 3; ++i)
            RHPC_ACCESS((char *)this + 0x508 + i, 1, 0x8f1);
    }
    {
        for (unsigned short i = 0; i < 3; ++i)
            RHPC_ACCESS((char *)this + 0x50b + i, 1, 0x8f5);
    }
    if (file.m_bLoading)
    {
        char value;
        RHPC_ACCESS(&value, 1, 0x8fb);
        if (value)
        {
            *(char *)((char *)m_4ec + 0xca9) = 0;
            ((RHActorPCEngineCalls *)g_unk0x6c0b3c)->FUN_0050efb0(m_4ec);
        }
    }
    else
    {
        char value = *(char *)((char *)m_4ec + 0xca9);
        RHPC_ACCESS(&value, 1, 0x907);
    }
    m_584.Serialize(file);
    for (unsigned short i = 0; i < 3; ++i)
    {
        RHPC_ACCESS((char *)this + 0x50e + i * 2, 2, 0x910);
        RHPC_ACCESS((char *)this + 0x52c + i * 4, 4, 0x911);
        RHPC_ACCESS((char *)this + 0x538 + i * 4, 4, 0x912);
        RHPC_ACCESS((char *)this + 0x550 + i * 2, 2, 0x913);
        engine->SerializeElementPointer(file, *(RHElement **)((char *)this + 0x544 + i * 4));
    }
    if (file.m_bLoading)
    {
        for (unsigned short i = 0; i < 3; ++i)
        {
            delete m_quickActionFirst[i];
            m_quickActionFirst[i] = 0;
            bool present;
            RHPC_ACCESS(&present, 1, 0x935);
            if (present)
            {
                m_quickActionFirst[i] = new RHSequence;
                m_quickActionFirst[i]->Serialize(file, false);
            }
            delete m_quickActionSecond[i];
            m_quickActionSecond[i] = 0;
            RHPC_ACCESS(&present, 1, 0x942);
            if (present)
            {
                m_quickActionSecond[i] = new RHSequence;
                m_quickActionSecond[i]->Serialize(file, false);
            }
        }
    }
    else
    {
        for (unsigned short i = 0; i < 3; ++i)
        {
            bool present = m_quickActionFirst[i] != 0;
            RHPC_ACCESS(&present, 1, 0x91e);
            if (present)
                m_quickActionFirst[i]->Serialize(file, false);
            present = m_quickActionSecond[i] != 0;
            RHPC_ACCESS(&present, 1, 0x924);
            if (present)
                m_quickActionSecond[i]->Serialize(file, false);
        }
    }
    if (file.m_bLoading)
    {
        char value;
        RHPC_ACCESS(&value, 1, 0x94e);
        RHUnk00549250 message(0xc - (value != 0), this);
        RHUnk00546050()->RHUnk005460c0(message);
        ((RHActorPCWidgetCalls *)m_4ec)->FUN_005d9860();
        if (m_500)
            ((RHActorPCWidgetCalls *)m_4ec)->FUN_005d9700(FUN_0049d590(m_500));
    }
    else
    {
        char value = m_4e8;
        RHPC_ACCESS(&value, 1, 0x95b);
    }
    bool result = ((RHElementActorHuman *)this)->RHElementActorHuman::Serialize(file);
    if (file.m_bLoading)
    {
        for (unsigned short i = 0; i < 3; ++i)
        {
            if (m_508[i] == 0)
            {
                if (m_50b[i] == 0)
                {
                    FUN_0049d960(i);
                    FUN_0049dad0(i);
                }
                else
                    FUN_0049da00(i);
            }
            else
                FUN_0049d890(i);
        }
        *(char *)((char *)this + 0x605) = 0;
    }
    engine->FUN_004c3bd0(file, *(void **)&m_5cc);
    RHPC_ACCESS((char *)this + 0x5d0, 4, 0x980);
    ((RHUnk005df510 *)((char *)this + 0x5d4))->Serialize(file);
    engine->SerializeNestedB(file, (char *)this + 0x5e0);
    engine->SerializeNestedB(file, (char *)this + 0x5e4);
    ((RHPCStatus *)m_600)->Serialize(file);
    if (file.m_bLoading)
        ((RHActorPCVTableCalls *)this)->FUN_slot53(((RHPCStatus *)m_600)->m_14, 0, 0);
    engine->FUN_004c3d90(file, *(void **)&m_5e8);
    RHPC_ACCESS((char *)this + 0x5ec, 4, 0x992);
    m_4f0.Serialize(file);
    engine->FUN_004c4030(file, reinterpret_cast<void *&>(m_lastDroppedBonus));
    RHPC_ACCESS((char *)this + 0x4fc, 1, 0x997);
    RHPC_ACCESS((char *)this + 0x4fd, 1, 0x998);
    return result;
}

// FUNCTION: GAME 0x0049c660
void RHElementActorPC::SoundIsFinished(unsigned short remark)
{
    if (RHActorPCField<unsigned short>(this, 0x55a) == remark)
        RHActorPCField<unsigned short>(this, 0x55a) = 0xffff;
}



// FUNCTION: GAME 0x00490450
bool RHElementActorPC::CheckSequenceValidity(RHSequence *sequence, bool checkRange)
{
    unsigned count = (unsigned short)sequence->m_elements.size();
    for (unsigned i = 0; i < count; ++i)
    {
        RHSequenceElementList &elements = sequence->m_elements;
        reinterpret_cast<RHPathQueryCalls *>(&elements)->FUN_005c8e40((unsigned short)i);
        RHSequenceElement *element = *elements.m_cursor;
        RHElement *actor = element->m_48;
        if ((actor->m_04 & 7) == 4 &&
            !static_cast<RHElementActorHuman *>(actor)->CheckSequenceElementValidity(element, checkRange))
            return false;
    }
    return true;
}

class RHQuickActionTargetCalls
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
    virtual bool FUN_slot32(SBGeoPoint2D &point, unsigned short amount, RHElementActorPC *actor) = 0;
};

// STUB: GAME 0x004904c0
void RHElementActorPC::StartQuickAction(unsigned short action)
{
    RHSequence *first = 0;
    RHSequence *second = 0;
    bool started = true;
    if (m_quickActionKinds[action] == 0)
    {
        if (m_quickActionSecond[action])
        {
            second = new RHSequence;
            unsigned short count = (unsigned short)m_quickActionSecond[action]->m_elements.size();
            for (unsigned short i = 0; i < count; ++i)
            {
                RHSequenceElementList &elements = m_quickActionSecond[action]->m_elements;
                ((RHProfileListCursor *)&elements)->GoTo(i);
                RHSequenceElement *element = *elements.m_cursor;
                RHElement *owner = RHActorPCField<RHElement *>(element, 0x48);
                if ((RHActorPCField<int>(element, 0x10) != 0x51 && RHActorPCField<int>(this, 0x268) != 0) ||
                    ((owner->m_04 & 0xf) == 0xc &&
                      !static_cast<RHElementActorPC *>(owner)->CheckSequenceElementValidity(element, false)))
                {
                    delete second;
                    goto dispatch;
                }
                RHSequenceElement *copy = element->CreateCopy();
                RHActorPCField<char>(copy, 0x60) = 1;
                ((RHUnk00584d60 *)copy)->AppendToSequence(second);
            }
        }
        first = new RHSequence;
        unsigned short count = (unsigned short)m_quickActionFirst[action]->m_elements.size();
        for (unsigned short i = 0; i < count; ++i)
        {
            RHSequenceElementList &elements = m_quickActionFirst[action]->m_elements;
            ((RHProfileListCursor *)&elements)->GoTo(i);
            RHSequenceElement *element = *elements.m_cursor;
            RHElement *owner = RHActorPCField<RHElement *>(element, 0x48);
            int kind = RHActorPCField<int>(element, 0x10);
            if (((kind != 0x14 && kind != 0x15) && RHActorPCField<int>(this, 0x268) != 0) ||
                ((owner->m_04 & 0xf) == 0xc &&
                  (!static_cast<RHElementActorPC *>(owner)->CheckSequenceElementValidity(element, false) ||
                  (kind == 0x15 && RHActorPCField<void *>(element, 0x68) != 0 &&
                    !CheckSequenceValidity(RHActorPCField<RHSequence *>(element, 0x68), false)))))
            {
                delete first;
                delete second;
                goto dispatch;
            }
            RHSequenceElement *copy = element->CreateCopy();
            RHActorPCField<char>(copy, 0x60) = 1;
            RHActorPCField<unsigned short>(copy, 0x14) = RHActorPCField<unsigned short>(element, 0x14);
            ((RHUnk00584d60 *)copy)->AppendToSequence(first);
        }
        if ((unsigned short)first->m_elements.size() == 0)
        {
            started = false;
            delete first;
            delete second;
        }
        else
        {
            ((RHTitbits *)g_unk0x6c10e8)->RemoveQuickActionTitbitsFor(this, action);
            FUN_004909a0(second ? second : first);
            FUN_0046c8e0(second);
            ((RHSequenceManager *)m_5c)->Launch("", 0, first);
            delete m_quickActionFirst[action];
            m_quickActionFirst[action] = 0;
            if (m_quickActionSecond[action])
            {
                delete m_quickActionSecond[action];
                m_quickActionSecond[action] = 0;
            }
        }
        m_quickActionStates[action] = 0;
        if (started)
            return;
    }
    else if (m_quickActionKinds[action] == 1)
    {
        ((RHScriptBatchCalls *)this)->Unk0046b9e0();
        ((RHTitbits *)g_unk0x6c10e8)->RemoveQuickActionTitbitsFor(this, action);
        m_quickActionKinds[action] = 0;
        *(unsigned short *)((char *)this + 0x550 + action * 2) = 0;
        *(void **)((char *)this + 0x544 + action * 4) = 0;
        return;
    }
    else if (m_quickActionKinds[action] == 2)
    {
        ((RHElementActor *)this)->FUN_0046bab0();
        ((RHTitbits *)g_unk0x6c10e8)->RemoveQuickActionTitbitsFor(this, action);
        m_quickActionKinds[action] = 0;
        *(unsigned short *)((char *)this + 0x550 + action * 2) = 0;
        *(void **)((char *)this + 0x544 + action * 4) = 0;
        return;
    }
    else if (m_quickActionKinds[action] == 3)
    {
        RHQuickActionTargetCalls *target = *(RHQuickActionTargetCalls **)((char *)this + 0x544 + action * 4);
        unsigned short amount = *(unsigned short *)((char *)this + 0x550 + action * 2);
        if (amount == 8)
        {
            SBGeoPoint2D point(0.0f, 0.0f);
            bool result = target->FUN_slot32(point, 1, this);
            ((RHSequenceManager *)m_5c)->FUN_0058ba60();
            if (!result)
                goto dispatch;
        }
        SBGeoPoint2D point(0.0f, 0.0f);
        if (!target->FUN_slot32(point, amount, this))
            goto dispatch;
        ((RHTitbits *)g_unk0x6c10e8)->RemoveQuickActionTitbitsFor(this, action);
        m_quickActionKinds[action] = 0;
        *(unsigned short *)((char *)this + 0x550 + action * 2) = 0;
        *(void **)((char *)this + 0x544 + action * 4) = 0;
        return;
    }

dispatch:
    RHUnk00549250 message(2, this, action);
    RHUnk00546050()->RHUnk005460c0(message);
}

// FUNCTION: GAME 0x00490c80
void RHElementActorPC::AbortQuickAction(unsigned short action)
{
    ((RHTitbits *)g_unk0x6c10e8)->RemoveQuickActionTitbitsFor(this, action);
    RHActorPCField<int>(this, 0x52c + action * 4) = 0;
    RHActorPCField<unsigned short>(this, 0x550 + action * 2) = 0;
    RHActorPCField<void *>(this, 0x544 + action * 4) = 0;
    ((RHActorPCVTableCalls *)this)->FUN_92(0, 0, action, -1);
}

DECOMP_STATIC_ASSERT(offsetof(RHElementActorPC, m_quickActionStates) == 0x50e)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorPC, m_quickActionFirst) == 0x514)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorPC, m_quickActionSecond) == 0x520)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorPC, m_quickActionKinds) == 0x52c)

// FUNCTION: GAME 0x00490cd0
bool RHElementActorPC::SetQuickActionSequence(RHSequence *first, RHSequence *second, unsigned short action, unsigned long id)
{
    m_quickActionKinds[action] = 0;
    delete m_quickActionSecond[action];
    m_quickActionSecond[action] = second;
    delete m_quickActionFirst[action];
    m_quickActionFirst[action] = first;
    m_quickActionStates[action] = 0;
    ((RHTitbits *)g_unk0x6c10e8)->RemoveQuickActionTitbitsFor(this, action);
    m_quickActionIds[action] = id;
    return true;
}

// FUNCTION: GAME 0x00490d50
bool RHElementActorPC::SetQuickActionSequence(int value, unsigned short action, unsigned long id)
{
    ((RHTitbits *)g_unk0x6c10e8)->RemoveQuickActionTitbitsFor(this, action);
    ((RHActorPCVTableCalls *)this)->FUN_92(0, 0, action, -1);
    RHActorPCField<int>(this, 0x52c + action * 4) = value;
    RHActorPCField<unsigned long>(this, 0x538 + action * 4) = id;
    return true;
}

// FUNCTION: GAME 0x00490da0
bool RHElementActorPC::SetQuickActionSequence(int value, unsigned short action, unsigned long id, void *target, unsigned short amount)
{
    ((RHTitbits *)g_unk0x6c10e8)->RemoveQuickActionTitbitsFor(this, action);
    ((RHActorPCVTableCalls *)this)->FUN_92(0, 0, action, -1);
    RHActorPCField<int>(this, 0x52c + action * 4) = value;
    RHActorPCField<unsigned long>(this, 0x538 + action * 4) = id;
    RHActorPCField<void *>(this, 0x544 + action * 4) = target;
    RHActorPCField<unsigned short>(this, 0x550 + action * 2) = amount;
    return true;
}

// FUNCTION: GAME 0x00490e10
RHUnk0045aaf0 *RHElementActorPC::MouseFocus(RHElementActorPC *target)
{
    if ((((RHActorPCVTableCalls *)this)->FUN_0049e720() || RHActorPCField<unsigned char>(this, 0x1ce)) &&
        !((RHUnk005d73d0Actor *)this)->FUN_0049f510())
        return RHElementActorHuman::MouseFocus(target);
    if (((RHUnk005d73d0Actor *)this)->FUN_0049f510())
    {
        if (target && (((RHElementActorPC *)target)->HasContextualAction(25) ||
                       ((RHElementActorPC *)target)->HasContextualAction(26)))
        {
            RHUnk0045aaf0 *result = (RHUnk0045aaf0 *)((char *)this + 0x14);
            result->FUN_0045abc0(0x5b, 0, 0);
            m_92 = 1;
            m_a0 = 0;
            m_a4 = 2;
            return result;
        }
        return 0;
    }
    RHUnk0045aaf0 *result = (RHUnk0045aaf0 *)((char *)this + 0x590);
    result->FUN_0045abc0(0x11, 0, 0);
    if (target && RHActorPCField<int>(RHActorPCField<void *>(this, 0x50), 0x8c) == 14 &&
        ((RHElementActorPC *)target)->HasContextualAction(22))
    {
        m_92 = 1;
        m_a0 = 0;
        m_a4 = 2;
        result->FUN_0045abc0(0x63, 0, 0);
    }
    return result;
}

#include "SBDrawManagerCore.h"
#include "SBDrawUnk005e5ec0.h"

// FUNCTION: GAME 0x004913f0
void RHElementActorPC::FUN_004913f0(const SBGeoBoundingBox2D &view, float scale)
{
    if (RHActorPCField<RHSprite *>(this, 0x50)->FUN_005b9b60(view, scale) &&
        RHActorPCField<void *>(RHActorPCField<void *>(this, 0x50), 0x1b4) &&
        (m_92 || RHActorPCField<unsigned>(this, 0x480) > 0))
    {
        SBGeoVector2D shift;
        SBGeoBoundingBox2D source;
        SBGeoBoundingBox2D destination;
        RHActorPCField<SBDrawManager *>(this, 0x60)->FUN_005e61e0(RHActorPCField<unsigned long>(this, 0x58), 0,
            RHActorPCField<SBDrawManager *>(this, 0x60)->FUN_005e5f60(RHActorPCField<unsigned long>(this, 0x58)), 0);
        RHActorPCField<RHSprite *>(this, 0x50)->FUN_005bb850(RHActorPCField<unsigned long>(this, 0x58),
            RHActorPCField<unsigned short>(this, 0x94 + m_a0 * 2), (unsigned short)m_a4, shift, 1);
        if (RHActorPCField<RHSprite *>(this, 0x50)->FUN_005ba6c0(view, scale, source, destination, shift))
            RHActorPCField<SBDrawManager *>(this, 0x60)->BlitAlphaConstant(RHActorPCField<unsigned long>(this, 0x58),
                &source, 0, &destination, RHActorPCField<unsigned short>(this, 0x488), 1);
    }
    m_92 = 0;
    RHActorPCField<unsigned char>(this, 0x556) = 0;
    RHActorPCField<unsigned char>(this, 0x557) = 0;
    RHActorPCField<unsigned char>(this, 0x558) = 0;
}

// FUNCTION: GAME 0x00493b40
unsigned short RHElementActorPC::CalculateShootingLevel(RHElement *target, const SBGeoPoint2D &point, unsigned short, bool)
{
    SBGeoVector2D direction(RHActorPCField<SBGeoPoint2D>(RHActorPCField<void *>(this, 0x50), 0x24),
        target == 0 ? point : RHActorPCField<SBGeoPoint2D>(RHActorPCField<void *>(target, 0x50), 0x24));
    float distance = ((RHUnk005fc3b0 *)&direction)->Unk005fc6a0(1.0f);
    double factor = distance / RHActorPCField<RHBow *>(this, 0x258)->FUN_00450070(1);
    if (factor >= g_unk0x00677d90)
        factor = g_unk0x00677f88;
    else
        factor *= g_unk0x00677f88;
    return (unsigned short)factor;
}

#include "RHCampaignCore.h"
#include "RHMissionStatCore.h"
#include "RHCampaignValueCalls.h"

// FUNCTION: GAME 0x00493c10
void RHElementActorPC::Kill(RHElement *element)
{
    RHUnk00452030 *campaign = g_unk0x6c07fc;
    RHMessenger *messenger = RHUnk00546050();
    if (!((RHActorPCVTableCalls *)this)->FUN_62() || !campaign->Get(0))
    {
        messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(0x14, this));
        ((RHCampaign *)campaign)->FUN_00455b20(m_5f8);
    }
    if (!((RHActorPCVTableCalls *)this)->FUN_62())
    {
        if (((RHEngineReinforcementCalls *)campaign)->FUN_00452130(m_5fc))
            ((RHWidgetPortrait *)RHActorPCField<void *>(this, 0x4ec))->FUN_005d9070();
        ((int *)((char *)((RHScriptBatchCalls *)g_pEngine)->Unk004e3cc0() + 0x1c))[0]++;
    }
    ((RHMissionStat *)((RHScriptBatchCalls *)g_pEngine)->Unk004e3cc0())->FUN_0054d150(m_5f8);
    messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(3, this, 0));
    messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(3, this, 1));
    messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(3, this, 2));
    ((RHWidgetPortrait *)RHActorPCField<void *>(this, 0x4ec))->Method005d73d0();
    RHElementActorHuman::Kill(element);
}

// FUNCTION: GAME 0x00492d30
std::wstring RHElementActorPC::GetTooltipTextForAction(int action)
{
    switch (action)
    {
    case 1: return FUN_005e23d0(0x130);
    case 2: case 3: return FUN_005e23d0(0x135);
    case 4: return FUN_005e23d0(0x131);
    case 5: return FUN_005e23d0(0x134);
    case 6: case 7: return FUN_005e23d0(0x13a);
    case 8: return FUN_005e23d0(0x136);
    case 10: return FUN_005e23d0(0x13d);
    case 11: return FUN_005e23d0(0x133);
    case 13: case 14: return FUN_005e23d0(0x138);
    case 15: return FUN_005e23d0(0x13c);
    case 16: return FUN_005e23d0(0x137);
    case 17: return FUN_005e23d0(0x132);
    case 18: return FUN_005e23d0(0x13e);
    case 19: return FUN_005e23d0(0x13b);
    case 12: return FUN_005e23d0(0x139);
    case 20: return FUN_005e23d0(0x13f);
    }
    return std::wstring();
}

// FUNCTION: GAME 0x00495f90
void RHElementActorPC::DetermineMovementAnimation(RHSequenceElementMovement *element)
{
    if (RHActorPCField<int>(element, 0x3c) == 1 &&
        RHActorPCField<int>(element, 0x40) >= 12 && RHActorPCField<int>(element, 0x40) <= 14)
    {
        int command = RHActorPCField<int>(element, 0x94);
        if (command == 6 || command == 0xbb)
            RHActorPCField<int>(element, 0x94) = 0x131;
    }
    else
        RHElementActorHuman::DetermineMovementAnimation(element);
}

// Parked: case fallthrough lengthens output-reference liveness and adds a saved register.
// STUB: GAME 0x00495fd0
void RHElementActorPC::GetTransitionFlags(RHSequenceElement *element, unsigned long &first, unsigned long &second, unsigned long &third)
{
    switch (element->m_10)
    {
    case 0xa0: case 0xa1:
        if (RHActorPCField<unsigned char>(Info()->m_e0, 0xec))
        {
            first = 0x8001; second = 2;
            break;
        }
        goto human;
    case 0x32:
        first = 0x21; second = 1; break;
    case 0x53:
        first = 0x21; second = 0x241; break;
    case 0x54:
    {
        void *target = RHActorPCField<void *>(element, 0x64);
        first = 1;
        if (target && RHActorPCField<int>(target, 0xb0) == 9)
        {
            second = 1;
            break;
        }
        goto unmatchedTarget;
    }
    case 0x5e:
        first = 1; second = 8; break;
    case 0x62:
        first = 1; second = 0x8000; break;
    case 0x64:
        first = 0x2000; second = 1; break;
    case 0x60:
        first = 1; second = 0x10; break;
    case 0x5d: case 0x61: case 0x63: case 0x65:
        first = 1; second = 1; break;
    case 0x66:
        first = 1; second = 0x20; break;
    case 0x2d:
        first = 0x103; second = 0x210; break;
    case 0x67: case 0x68:
        first = 1; second = 0x41; break;
    case 0x0a: case 0x57: case 0x58: case 0x59: case 0x5a: case 0x5b:
    case 0x5c: case 0x5f: case 0x69: case 0x6e: case 0x6f: case 0x70:
    case 0x71: case 0x72: case 0x73: case 0x74: case 0x75:
        first = 1; second = 1; break;
    case 0x6d:
        first = 1;
    unmatchedTarget:
        second = 0x41;
        break;
    default:
    human:
        RHElementActorHuman::GetTransitionFlags(element, first, second, third);
    }
}

// STUB: GAME 0x00496270
bool RHElementActorPC::MakePostureTransition(unsigned long flags, RHSequenceElement *element)
{
    RHActorTranslationSequenceCalls *sequence = reinterpret_cast<RHActorTranslationSequenceCalls *>(element);
    RHOrder *order;
    if (flags & 0x20)
        return RHActorField<int>(sequence, 0x3c) == 11;
    if (flags & 1)
    {
        switch (RHActorField<int>(sequence, 0x3c))
        {
        case 14:
            if (!(flags & 0x400))
            {
                ((RHActorPCVTableCalls *)this)->FUN_30(sequence, 0x5e);
                RHActorField<int>(sequence, 0x3c) = 1;
            }
            return true;
        case 15:
            if (!(flags & 0x2000))
            {
                ((RHActorPCVTableCalls *)this)->FUN_30(sequence, 0x5e);
                RHActorField<int>(sequence, 0x3c) = 1;
            }
            return true;
        case 11:
            if (!(flags & 0x1000))
            {
                ((RHActorPCVTableCalls *)this)->FUN_30(sequence, 0x66);
                RHActorField<int>(sequence, 0x3c) = 1;
            }
            return true;
        case 16:
            if (!(flags & 0x200))
            {
                ((RHActorPCVTableCalls *)this)->FUN_30(sequence, 0x60);
                RHActorField<int>(sequence, 0x3c) = 1;
            }
            return true;
        case 20:
            if (!(flags & 0x10000))
            {
                ((RHActorPCVTableCalls *)this)->FUN_30(sequence, 0x62);
                RHActorField<int>(sequence, 0x3c) = 1;
            }
            return true;
        case 21:
        {
            order = new RHOrder;
            order->m_24 = 0x87;
            order->m_2a = 0;
            sequence->FUN_00585970(order);
            return true;
        }
        case 23:
            if (!(flags & 0x40000))
            {
                order = new RHOrder;
                order->m_24 = 0x87;
                order->m_2a = 0;
                sequence->FUN_00585970(order);
            }
            return true;
        case 22:
        {
            order = new RHOrder;
            order->m_24 = 0x89;
            order->m_2a = 0;
            sequence->FUN_00585970(order);
            return true;
        }
        }
    }
    if ((flags & 0x10) && RHActorField<int>(sequence, 0x3c) != 16)
        return false;
    return RHElementActorHuman::MakePostureTransition(flags, element);
}

// FUNCTION: GAME 0x004964e0
bool RHElementActorPC::MakeActionTransition(unsigned long flags, RHSequenceElement *element)
{
    if ((flags & 0x2000) && RHActorField<int>(element, 0x40) != 17)
        return false;
    return RHElementActorHuman::MakeActionTransition(flags, element);
}

// FUNCTION: GAME 0x0049b930
void RHElementActorPC::SetLifePoints(short amount, RHElement *source, bool mode)
{
    int previous = ((RHActorPCVTableCalls *)this)->FUN_51();
    RHElementActorHuman::SetLifePoints(amount, source, mode);
    int current = ((RHActorPCVTableCalls *)this)->FUN_51();
    RHActorPCField<RHWidgetPortrait *>(this, 0x4ec)->SetLifeLevel(current, 100);
    if (current == 0 && !((RHUnk005d73d0Actor *)this)->FUN_0049f510())
        HeroSpeaking(10, 0, 255);
    else if (current < previous - 20)
        HeroSpeaking(8, 0, 255);
}

DECOMP_SIZE_ASSERT(RHSectorActorList, 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHSectorActorList, m_head) == 4)
DECOMP_STATIC_ASSERT(offsetof(RHSectorActorList, m_count) == 8)
DECOMP_STATIC_ASSERT(offsetof(RHSectorActorList, m_cur) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHSectorActorList, m_valid) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHSectorActorList, m_index) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHSectorActorList, m_searchValid) == 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHSectorActorList, m_searchIndex) == 0x1c)
DECOMP_STATIC_ASSERT(offsetof(RHSectorActorList, m_searchValue) == 0x20)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_49f8) == 0x49f8)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_teamHumans) == 0x4cc8)

static inline int RHEngineSelectedIndex(RHEngine *engine, void *actor)
{
    RHSectorActorNode *head = *(RHSectorActorNode *volatile *)&engine->m_49f8.m_head;
    int size = engine->m_49f8.m_count;
    engine->m_49f8.m_searchValue = (RHElementActor *)actor;
    engine->m_49f8.m_searchValid = 1;
    engine->m_49f8.m_cur = RHSectorActorIter(head->m_next);
    int position = 0;
    while (position < size)
    {
        RHElementActor *value = *(RHElementActor *volatile *)&(*(RHSectorActorNode *volatile *)&engine->m_49f8.m_cur.m_p)->m_data;
        if (value == *(RHElementActor *volatile *)&engine->m_49f8.m_searchValue)
            break;
        RHSectorActorNode *node = *(RHSectorActorNode *volatile *)&engine->m_49f8.m_cur.m_p;
        ++position;
        engine->m_49f8.m_cur.m_p = *(RHSectorActorNode *volatile *)&node->m_next;
    }
    if (position < size)
    {
        engine->m_49f8.m_searchIndex = position;
        engine->m_49f8.m_valid = 0;
        engine->m_49f8.m_index = position;
        return position;
    }
    engine->m_49f8.m_searchIndex = -1;
    int found = *(volatile int *)&engine->m_49f8.m_searchIndex;
    engine->m_49f8.m_valid = 1;
    return found;
}

static inline bool RHEngineIsSelected(RHEngine *engine, void *actor)
{
    if (actor)
        return RHEngineSelectedIndex(engine, actor) != -1;
    return engine->m_49f8.m_count != 0;
}

// STUB: GAME 0x0049b9c0
void RHElementActorPC::SetConcussionOfTheBrain(unsigned short amount, RHElement *source, bool force)
{
    RHElementActorHuman::SetConcussionOfTheBrain(
        ((RHUnk005d73d0Actor *)this)->FUN_0049f510() ? static_cast<unsigned short>(300) : amount, source, force);
    if (RHActorPCField<char>(this, 0x1ce) && RHEngineIsSelected(g_pEngine, this))
        RHUnk00546050()->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(0x12, this));
}

#include "RHElementActorCivilianCore.h"
#include "RHActorCancelCalls.h"
#include "RHSequenceInteractionCalls.h"

// FUNCTION: GAME 0x0049bdf0
char RHElementActorPC::Instruct(RHSequenceElementCalls *incoming)
{
    RHSequenceElement *element = (RHSequenceElement *)incoming;
    RHActorPCField<char>(this, 0x149) = 0;
    switch (element->m_10)
    {
    case 0x4d:
    case 0x4e:
        if (RHActorPCField<void *>(this, 0x268))
        {
            RHUnk00546050()->RHUnk005460c0(RHUnk5490f0(0x22));
            return false;
        }
        if (RHActorPCField<RHSequenceInteractionCalls *>(this, 0x130) &&
            !(unsigned char)RHActorPCField<RHSequenceInteractionCalls *>(this, 0x130)->FUN_00585f70())
            FUN_0046bcb0(7);
        break;
    case 0x51:
        element->SetState(0, true);
        HeroSpeaking(13, 0, 255);
        return true;
    case 0x52:
        element->SetState(0, true);
        HeroSpeaking(6, 0, 255);
        return true;
    case 0x14:
        if ((RHActorPCField<unsigned>(element, 0x88) & 0x800) &&
            RHActorPCField<int>(m_50, 0x8c) == 16)
        {
            RHActorPCField<unsigned>(element, 0x88) &= ~0x804;
            RHActorPCField<void *>(element, 0x48) = RHActorPCField<void *>(this, 0x254);
            RHPCSequenceDelegateCalls *delegate = RHActorPCField<RHPCSequenceDelegateCalls *>(this, 0x254);
            (delegate->*delegate->m_vtable->m_50)(element);
            return true;
        }
        break;
    }
    return RHElementActorHuman::Instruct(incoming);
}

DECOMP_SIZE_ASSERT(RHPCSpeechValue, 4)
DECOMP_SIZE_ASSERT(RHPCSpeechNode, 12)
DECOMP_SIZE_ASSERT(RHPCSpeechList, 24)
DECOMP_STATIC_ASSERT(offsetof(RHPCSpeechList, head) == 4)
DECOMP_STATIC_ASSERT(offsetof(RHPCSpeechList, count) == 8)
DECOMP_STATIC_ASSERT(offsetof(RHPCSpeechList, dirty) == 16)

// GLOBAL: GAME 0x006c08f2
unsigned short g_unk0x006c08f2;

#include "RHSoundCore.h"

// FUNCTION: GAME 0x0049bfd0
void RHElementActorPC::HeroSpeaking(unsigned short action, unsigned short flags, unsigned short variant)
{
    SBGeoPoint2D point;
    if (!FUN_0049c4b0(action) && !(flags & 8))
        return;
    switch (RHActorPCField<unsigned short>(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0(), 0x4c))
    {
    case 0:
        return;
    case 1:
        switch (action)
        {
        case 0:
        case 8:
        case 10:
        case 14:
            return;
        }
    case 2:
        switch (action)
        {
        case 3:
        case 16:
        case 24:
        case 25:
            return;
        }
    case 3:
        switch (action)
        {
        case 2:
        case 5:
        case 7:
        case 9:
        case 15:
            return;
        }
    case 4:
        switch (action)
        {
        case 22:
        case 23:
            return;
        }
    case 5:
        switch (action)
        {
        case 1:
        case 4:
        case 6:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
            return;
        }
    case 6:
        if (action == 13)
            return;
    case 7:
        if (action == 12)
            return;
    case 8:
        if (action == 11)
            return;
    }
    if (RHActorPCField<unsigned short>(this, 0x55a) != 0xffff)
    {
        if ((flags & 2u) <= 0)
            return;
        g_unk0x006c1070->StopExclamation(this);
    }
    g_unk0x006c1070->PlayExclamation(0, RHActorPCField<unsigned long>(m_5fc, 0x3c), action,
        variant == 255 ? -1 : variant, m_50->m_20, this);
    RHPCSpeechValue value;
    value.action = action;
    value.time = action == 11 ? 150 : 75;
    RHPCSpeechList &speech = RHActorPCField<RHPCSpeechList>(this, 0x55c);
    std::list<RHPCSpeechValue> &list = (std::list<RHPCSpeechValue> &)speech;
    list.insert(list.end(), value);
    speech.dirty = true;
    g_unk0x006c08f2 = 25;
}

// Parked: cached-list helper inlining omits original iterator-result frame slots and erase calls.
// STUB: GAME 0x0049c270
void RHElementActorPC::FUN_0049c270()
{
    RHPCSpeechList &list = RHActorPCField<RHPCSpeechList>(this, 0x55c);
    unsigned short count = (unsigned short)list.count;
    if (count)
    {
        unsigned index = count;
        do
        {
            --index;
            ((RHTitbitList *)&list)->At(index);
            ((RHTitbitList *)&list)->At(index);
            --list.current->time;
            list.Seek(index);
            if (list.current->time == 0)
            {
                list.Seek(index);
                list.Erase();
            }
        } while (--count);
    }
}

// Parked: cursor address hoisting adds a saved frame slot and changes list traversal registers.
// STUB: GAME 0x0049c4b0
bool RHElementActorPC::FUN_0049c4b0(unsigned short action)
{
    if (g_unk0x006c08f2 > 0)
        return false;
    RHPCSpeechList &list = RHActorPCField<RHPCSpeechList>(this, 0x55c);
    unsigned short count = (unsigned short)list.count;
    while (count)
    {
        list.Seek(count - 1);
        if (list.current->action = action)
            return false;
        --count;
    }
    return true;
}

class RHPCSequenceCompletionCalls
{
public:
    virtual void V00() = 0;
    virtual void V04() = 0;
    virtual void V08() = 0;
    virtual void V0c(int result, bool completed) = 0;
};

// FUNCTION: GAME 0x0049d400
void RHElementActorPC::ExecuteImmediately(RHSequenceElement *element)
{
    if (element->m_10 != 0x92)
        RHElementActorHuman::ExecuteImmediately(element);
    else
    {
        HeroSpeaking(element->Unk00587160(15), 4, element->Unk00587160(17));
        ((RHPCSequenceCompletionCalls *)element)->V0c(0, true);
    }
}

#include "RHMalignityAlertCalls.h"

// FUNCTION: GAME 0x0049d450
void RHElementActorPC::SendCondolationCard(RHSequenceElement *element)
{
    switch (element->m_10)
    {
    case 0x65:
    {
        void *target = RHActorPCField<void *>(this, 0x5cc);
        if (target && RHActorPCField<int>(RHActorPCField<void *>(target, 0x50), 0x8c) != 7)
            DropCorpse(12, true);
        break;
    }
    case 0x73:
    {
        void *actor = RHActorPCField<void *>(element, 0x64);
        ((RHScriptBatchCalls *)actor)->Unk00464630();
        unsigned char *ai = (unsigned char *)actor + 0x49c + (*(int **)((char *)actor + 0x49c))[1];
        ai[0x174] &= ~4;
        ((RHMalignityAlertCalls *)((char *)actor + 0x49c + (*(int **)((char *)actor + 0x49c))[1]))->FUN_0042c890(14, this);
        ((RHElementActorNPC *)actor)->FUN_00486f30(1);
        break;
    }
    }
    RHElementActorHuman::SendCondolationCard(element);
}

// FUNCTION: GAME 0x0049d520
float RHElementActorPC::FUN_0049d520()
{
    int *actions = (int *)m_5fc;
    unsigned index = 0;
    actions += 0x17;
    for (; index < 4; ++index)
    {
        if (actions[index] == 0x16)
        {
            if (RHActorPCField<int>(m_50, 0x8c) == 0x10)
                return 140.0f;
            return 100.0f;
        }
    }
    return 0.0f;
}

// FUNCTION: GAME 0x0049d590
int RHElementActorPC::FUN_0049d590(int action)
{
    do
    {
        for (unsigned i = 0; i < 3; ++i)
        {
            if (RHActorPCField<int>(m_5fc, 0x48 + i * 4) == action)
                return i;
        }
        if (action != 13)
            return -1;
        action = 14;
    } while (true);
}

// FUNCTION: GAME 0x0049d5c0
int RHElementActorPC::FUN_0049d5c0(unsigned short action)
{
    return RHActorPCField<int>(m_5fc, 0x48 + action * 4);
}

// Parked: zero/result register lifetimes and constant-return widths differ.
// STUB: GAME 0x0049d5e0
unsigned short RHElementActorPC::FUN_0049d5e0(int action)
{
    unsigned short result = 0;
    unsigned short slot = FUN_0049d590(action);
    if (slot != 0xffff)
    {
        result = RHActorPCField<unsigned short>(m_5fc, 0x54 + slot * 2);
        switch (RHActorPCField<int>(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0(), 0x1c))
        {
        case 2:
            switch (result)
            {
            case 12:
                return 9;
            case 6:
                return 4;
            }
            break;
        case 0:
            switch (result)
            {
            case 12:
                return 15;
            case 6:
                return 8;
            }
            break;
        }
    }
    return result;
}

// FUNCTION: GAME 0x0049d680
void RHElementActorPC::FUN_0049d680(int action)
{
    RHActorPCField<RHActorPCWidgetCalls *>(this, 0x4ec)->FUN_005d9860();
    if (action)
        RHActorPCField<RHActorPCWidgetCalls *>(this, 0x4ec)->FUN_005d9700(FUN_0049d590(action));
    RHActorPCField<int>(this, 0x500) = action;
}

// Parked: the flag fill chooses ECX instead of EDX.
// STUB: GAME 0x0049d6c0
void RHElementActorPC::FUN_0049d6c0()
{
    int action = m_500;
    m_500 = 0;
    m_504 = action;
    if (m_4e8)
    {
        for (int i = 0; i < 3; ++i)
            m_50b[i] = true;
        void *menu = m_4ec;
        if (RHActorPCField<char>(menu, 0xca9))
            RHUnk00546050()->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(30, this));
        else
            ((RHGamePortraitCalls *)menu)->FUN_005d9b70();
    }
}

// FUNCTION: GAME 0x0049d780
void RHHumanActorCalls::FUN_0049d780()
{
    if (!RHActorPCField<void *volatile>(this, 0x268) && RHActorPCField<char>(this, 0x4e8))
    {
        RHMessenger *messenger = RHUnk00546050();
        bool restore = false;
        for (unsigned index = 0; index < 3; ++index)
        {
            if (RHActorPCField<char>(this, 0x50b + index))
            {
                RHActorPCField<char>(this, 0x50b + index) = 0;
                if (!RHActorPCField<char>(this, 0x508 + index))
                {
                    void *menu = RHActorPCField<void *>(this, 0x4ec);
                    if (RHActorPCField<char>(menu, 0xca9))
                        messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(27, this, index));
                    else
                        ((RHWidgetPortrait *)menu)->FUN_005d9bc0();
                    if (((RHElementActorPC *)this)->FUN_0049d5c0(index) == RHActorPCField<int>(this, 0x504))
                        restore = true;
                }
            }
        }
        if (restore)
            messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(22, this, RHActorPCField<int>(this, 0x504)));
    }
}

// FUNCTION: GAME 0x0049d890
void RHElementActorPC::FUN_0049d890(unsigned short action)
{
    if (RHActorPCField<int>(this, 0x500) == FUN_0049d5c0(action))
        RHActorPCField<int>(this, 0x500) = 0;
    if (RHActorPCField<int>(this, 0x504) == FUN_0049d5c0(action))
        RHActorPCField<int>(this, 0x504) = 0;
    RHActorPCField<char>(this, 0x508 + action) = 1;
    RHActorPCWidgetCalls *menu = RHActorPCField<RHActorPCWidgetCalls *>(this, 0x4ec);
    if (RHActorPCField<char>(menu, 0xca9))
        RHUnk00546050()->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(26, this, action));
    else
        ((RHGamePortraitCalls *)menu)->FUN_005d9950(action);
}

// Parked: input zero-extension and EH receiver/index register lifetimes differ.
// STUB: GAME 0x0049d960
void RHElementActorPC::FUN_0049d960(unsigned short action)
{
    RHActorPCField<char>(this, 0x508 + action) = 0;
    if (!RHActorPCField<char>(this, 0x50b + action))
    {
        RHActorPCWidgetCalls *menu = RHActorPCField<RHActorPCWidgetCalls *>(this, 0x4ec);
        if (RHActorPCField<char>(menu, 0xca9))
            RHUnk00546050()->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(27, this, action));
        else
            ((RHGamePortraitCalls *)menu)->FUN_005d9a60(action);
    }
}

// FUNCTION: GAME 0x0049da00
void RHElementActorPC::FUN_0049da00(unsigned short action)
{
    RHActorPCField<char>(this, 0x50b + action) = 1;
    int current = RHActorPCField<int>(this, 0x500);
    if (current == FUN_0049d5c0(action))
    {
        RHActorPCField<int>(this, 0x504) = current;
        RHActorPCField<int>(this, 0x500) = 0;
    }
    RHActorPCWidgetCalls *menu = RHActorPCField<RHActorPCWidgetCalls *>(this, 0x4ec);
    if (RHActorPCField<char>(menu, 0xca9))
        RHUnk00546050()->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(26, this, action));
    else
        ((RHGamePortraitCalls *)menu)->FUN_005d9950(action);
}

// FUNCTION: GAME 0x0049dad0
void RHElementActorPC::FUN_0049dad0(unsigned short action)
{
    RHActorPCField<char>(this, 0x50b + action) = 0;
    if (!RHActorPCField<char>(this, 0x508 + action))
    {
        RHActorPCWidgetCalls *menu = RHActorPCField<RHActorPCWidgetCalls *>(this, 0x4ec);
        if (RHActorPCField<char>(menu, 0xca9))
            RHUnk00546050()->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(27, this, action));
        else
            ((RHGamePortraitCalls *)menu)->FUN_005d9a60(action);
        int previous = RHActorPCField<int>(this, 0x504);
        if (FUN_0049d5c0(action) == previous)
            RHUnk00546050()->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(22, this, previous));
    }
}

#include "RHElementProjectile.h"
#include "RHJumpSector.h"
#include "RHSectorBuilding.h"
#include "RHSequencePropertyScalarCalls.h"
#include "RHUnk0042fde0.h"

// STUB: GAME 0x0049dbc0
void RHElementActorPC::TranslateJump(RHSequenceElement *element)
{
    RHElementProjectile projectile(0, 0);
    RHUnk00584d60 *sequence = reinterpret_cast<RHUnk00584d60 *>(element);
    RHUnk00586f70 *properties = reinterpret_cast<RHUnk00586f70 *>(element);
    RHUnk0051e1e0 *from = reinterpret_cast<RHUnk0051e1e0 *>(properties->FUN_00587340(0x17));
    RHUnk0051e1e0 *to = reinterpret_cast<RHUnk0051e1e0 *>(properties->FUN_00587340(0x18));
    const RHUnk0042fde0 &edge = reinterpret_cast<const RHUnk0042fde0 &>(from->Line());
    SBGeoVector2D along = edge.FUN_0042fde0();
    along.FUN_005fc7c0(1.0f);
    SBGeoPoint2D origin = m_50->m_20;
    float distance = along.FUN_005fc660(origin.Unk005fc110(from->First()));
    float length = edge.FUN_0042fde0().Unk005fc6a0(1.0f);
    if (distance <= 0.0f)
        distance = 0.0f;
    else if (distance >= length)
        distance = length;
    SBGeoPoint2D landing = to->Second().Unk005fc190(distance * along);
    float fraction = distance / length;
    float fromHeight = from->m_30 + (from->m_34 - from->m_30) * fraction;
    float toHeight = to->m_34 + (to->m_34 - to->m_30) * fraction;
    int posture = m_50->m_88;
    float heightDifference = from->m_sector->FUN_0051e890(from);
    float threshold = posture == 16 ? 100.0f : 60.0f;
    RHOrder *order;

    if (!from->m_38 && fabs(heightDifference) >= threshold)
    {
        if (m_260.count)
            FUN_0047ca50();
        if (heightDifference > 0.0f)
        {
            SBGeoVector2D normal = reinterpret_cast<const RHUnk005fc3b0 &>(along).FUN_005fc8f0(true, 1.0f);
            SBGeoPoint2D approach = landing;
            approach.FUN_005fc250(15.0f * normal);
            if (posture == 10)
                AppendTranslatedOrder(sequence, new RHOrder, 0x12);
            if (posture == 16)
            {
                if (from->m_sector->FUN_0051e890(from) < threshold)
                {
                    AppendTranslatedOrder(sequence, new RHOrder, 0x81);
                    AppendTranslatedOrder(sequence, new RHOrder, 0x19);
                }
                else
                    AppendTranslatedOrder(sequence, new RHOrder, 0x83);
            }
            else
                AppendTranslatedOrder(sequence, new RHOrder, 0x19);
            order = new RHOrder;
            order->m_24 = 0x1a;
            order->m_08.Set(approach.m_x, approach.m_y + toHeight, toHeight - 60.0f);
            order->m_2a = 0;
            sequence->FUN_00585970(order);
            order = new RHOrder;
            order->m_24 = 0x1b;
            order->m_2a = 0;
            order->m_14 = landing;
            sequence->FUN_00585970(order);
            if (posture != 10 && !static_cast<RHUnk0057d490 *>(to->Owner())->m_ec)
                AppendTranslatedOrder(sequence, new RHOrder, 0x12);
        }
        else
        {
            SBGeoVector2D normal = reinterpret_cast<const RHUnk005fc3b0 &>(along).FUN_005fc8f0(true, 1.0f);
            SBGeoPoint2D takeoff = origin;
            takeoff.FUN_005fc1e0(15.0f * normal);
            if (posture != 10)
                AppendTranslatedOrder(sequence, new RHOrder, 0x0d);
            order = new RHOrder;
            order->m_24 = 0x1c;
            order->m_14 = takeoff;
            order->m_2a = 0;
            sequence->FUN_00585970(order);
            order = new RHOrder;
            order->m_24 = 0x1d;
            order->m_2a = 0;
            order->m_08.Set(landing.m_x, landing.m_y + toHeight, toHeight);
            sequence->FUN_00585970(order);
            AppendTranslatedOrder(sequence, new RHOrder, 0x1e);
            if (posture != 10 && !static_cast<RHUnk0057d490 *>(to->Owner())->m_ec)
                AppendTranslatedOrder(sequence, new RHOrder, 0x12);
        }
        return;
    }

    SBGeoVector2D normal = reinterpret_cast<const RHUnk005fc3b0 &>(along).FUN_005fc8f0(true, 1.0f);
    SBGeoPoint2D takeoff = origin;
    takeoff.FUN_005fc1e0(15.0f * normal);
    projectile.ComputeTrajectoryJump(RHProjectileVector(takeoff.m_x, takeoff.m_y + fromHeight, fromHeight),
                                     RHProjectileVector(landing.m_x, landing.m_y + toHeight, toHeight));
    unsigned count = projectile.m_138.m_count;
    if (m_260.count)
    {
        order = new RHOrder;
        order->m_24 = 0x61;
        order->m_2a = 0;
        order->m_14 = takeoff;
        sequence->FUN_00585970(order);
        order = new RHOrder;
        order->m_24 = 0x63;
        order->m_08.Set(landing.m_x, landing.m_y + toHeight, toHeight);
        order->m_2a = 0;
        sequence->FUN_00585970(order);
        AppendTranslatedOrder(sequence, new RHOrder, 0x62);
        return;
    }
    if (posture == 10)
        AppendTranslatedOrder(sequence, new RHOrder, 0x12);
    if (posture == 16)
    {
        order = new RHOrder;
        order->m_24 = 0x84;
    }
    else
    {
        order = new RHOrder;
        order->m_24 = 0x1f;
    }
    order->m_2a = 0;
    order->m_14 = takeoff;
    sequence->FUN_00585970(order);
    for (unsigned i = 0; i < count; ++i)
    {
        order = new RHOrder;
        order->m_24 = 0x20;
        reinterpret_cast<RHSectorActorList *>(&projectile.m_138)->Unk005c8e40(i);
        order->m_08 = static_cast<RHProjectileSerializedStep *>(projectile.m_138.m_cursor.node->data)->m_00;
        order->m_2a = 0;
        sequence->FUN_00585970(order);
    }
    AppendTranslatedOrder(sequence, new RHOrder, 0x21);
    if (posture == 10 || static_cast<RHUnk0057d490 *>(to->Owner())->m_ec)
        AppendTranslatedOrder(sequence, new RHOrder, 0x0d);
}

// FUNCTION: GAME 0x0049e720
bool RHElementActorPC::IsAbleToFight()
{
    if (((RHActorPCVTableCalls *)this)->FUN_0049e720() ||
        RHActorPCField<char>(this, 0x1ce) || !RHActorPCField<char>(this, 0x12))
        return false;
    int action = RHActorPCField<int>(m_50, 0x8c);
    if (action >= 21 && action <= 22)
        return false;
    return true;
}

// FUNCTION: GAME 0x0049e760
void RHElementActorPC::TranslateArrowDamage(RHSequenceElementDamage *damage)
{
    int action = RHActorPCField<int>(m_50, 0x8c);
    if (action != 11)
    {
        if (action > 13 && action <= 16)
        {
            TranslateShoulderDamage(damage);
            return;
        }
    }
    else
    {
        DropCorpse(12, true);
    }
    RHElementActorHuman::TranslateArrowDamage(damage);
}

// FUNCTION: GAME 0x0049e7b0
void RHElementActorPC::TranslateDamage(RHSequenceElementDamage *damage)
{
    int action = RHActorPCField<int>(m_50, 0x8c);
    if (action != 11)
    {
        if (action > 13 && action <= 16)
        {
            TranslateShoulderDamage(damage);
            return;
        }
    }
    else
    {
        DropCorpse(12, true);
    }
    RHElementActorHuman::TranslateDamage(damage);
}

// FUNCTION: GAME 0x0049e800
void RHElementActorPC::TranslateHitDamage(RHSequenceElementDamage *damage)
{
    int action = RHActorPCField<int>(m_50, 0x8c);
    if (action != 11)
    {
        if (action > 13 && action <= 16)
        {
            TranslateShoulderDamage(damage);
            return;
        }
    }
    else
    {
        DropCorpse(12, true);
    }
    RHElementActorHuman::TranslateHitDamage(damage);
}

// FUNCTION: GAME 0x0049e850
void RHElementActorPC::TranslatePushDamage(RHSequenceElementDamage *damage, unsigned long flags)
{
    int action = RHActorPCField<int>(m_50, 0x8c);
    if (action != 11)
    {
        if (action > 13 && action <= 16)
        {
            TranslateShoulderDamage(damage);
            return;
        }
    }
    else
    {
        DropCorpse(12, true);
    }
    RHElementActorHuman::TranslatePushDamage(damage, flags);
}

// FUNCTION: GAME 0x0049e8a0
void RHElementActorPC::TranslateSwordDamage(RHSequenceElementDamage *damage, unsigned long flags)
{
    int action = RHActorPCField<int>(m_50, 0x8c);
    if (action != 11)
    {
        if (action > 13 && action <= 16)
        {
            TranslateShoulderDamage(damage);
            return;
        }
    }
    else
    {
        DropCorpse(12, true);
    }
    RHElementActorHuman::TranslateSwordDamage(damage, flags);
}

class RHUnk6c1040;
extern RHUnk6c1040 *g_unk0x6c1040;

// FUNCTION: GAME 0x0049e8f0
void RHElementActorPC::TranslateShoulderDamage(RHSequenceElementDamage *damage)
{
    RHOrder *order;
    switch (RHActorPCField<int>(m_50, 0x8c))
    {
    case 16:
    {
        order = new RHOrder;
        order->m_24 = 0x12d;
        order->m_2a = 0;
        order->m_08 = RHActorPCField<RHUnk00613e90>(RHActorPCField<void *>(RHActorPCField<void *>(this, 0x254), 0x50), 0x10);
        damage->m_5c = 0;
        RHUnk00584d60 *event = new RHUnk00584d60(1, 0x2d, RHActorPCField<void *>(this, 0x254));
        RHActorPCField<void *>(RHActorPCField<void *>(this, 0x254), 0x5cc) = 0;
        RHActorPCField<void *>(this, 0x254) = 0;
        RHSequenceManager::Instance()->Unk0058a940("", 0, event);
        break;
    }
    case 14:
    case 15:
        order = new RHOrder;
        order->m_2a = 0;
        order->m_24 = 0x2c;
        if (RHActorPCField<void *>(this, 0x5cc))
        {
            RHUnk00584d60 *event = new RHUnk00584d60(1, 0x2d, RHActorPCField<void *>(this, 0x5cc));
            static_cast<RHElementActorHuman *>(m_5cc)->TranslateRoll(reinterpret_cast<RHSequenceElement *>(event));
            RHSequenceManager::Instance()->Unk0058a940("", 0, event);
        }
        break;
    default:
        order = reinterpret_cast<RHOrder *>(damage);
        break;
    }
    reinterpret_cast<RHUnk00584d60 *>(damage)->FUN_00585970(order);
    TranslateRoll(damage);
}


#include "RHFastFindGridCore.h"

#include "RHActorPositionCalls.h"

// STUB: GAME 0x0049bb20
void RHElementActorPC::DropCorpse(unsigned short turn, bool atCarrier)
{
    SBGeoPoint2D point;
    RHUnk005a3450 *projection = static_cast<RHUnk005a3450 *>(m_50->m_e8);
    m_5cc->m_50->SetProjection(projection);
    m_5cc->m_50->SetLayer(m_50->m_da);
    m_5cc->m_50->SetArea(m_50->m_dc);
    if (atCarrier)
    {
        reinterpret_cast<RHActorPositionCalls *>(&m_5cc->m_actorInfo->m_4)->FUN_00464530(m_actorInfo->m_4.m_20);
        m_5cc->m_actorInfo->m_4.FUN_0055f290();
        m_5cc->m_actorInfo->FUN_005bd560(0, false);
    }
    else
    {
        SBGeoBoundingBox2D bounds(*reinterpret_cast<SBGeoBoundingBox2D *>(
            reinterpret_cast<RHPositionInterface *>(&m_5cc->m_actorInfo->m_4)->Unk0055fa10(3)));
        bounds.Translate(SBGeoVector2D((const SBGeoVector2D &)FUN_00462920()));
        if (g_unk0x6c0a9c->FUN_004f5e50(bounds, m_actorInfo->m_4.m_20, m_50->m_da))
            point = bounds.FUN_00608f40();
        else
            point = m_actorInfo->m_4.m_20;
        RHElementActor *target = m_5cc;
        target->m_80 = point;
        target->m_71 = 1;
        m_5cc->m_50->SetValidity(7);
    }
    m_5cc->m_50->SetHeadingInstantly((m_50->m_d4 + turn) & 15);
    m_5cc->Unk0046bcf0(RHActorPCField<int>(this, 0x5d0), 0);
    Unk0046bcf0(1, 0);
    reinterpret_cast<RHScriptBatchCalls *>(m_5cc)->Unk00464630();
    unsigned char flags = RHActorPCField<unsigned>(m_actorInfo->m_e0, 0x30) >> 13;
    if (flags & 1)
    {
        if (m_5cc->IsDead() || static_cast<RHElementActorHuman *>(m_5cc)->IsUnconscious())
        {
            static_cast<RHElementActorHuman *>(m_5cc)->FUN_00485940(0, 2, true, 1.0f);
            m_5cc->m_12 = 1;
        }
    }
    static_cast<RHElementActorHuman *>(m_5cc)->FUN_00479920(0);
    m_5cc = 0;
}

// Parked: the vector temporary is passed by a recomputed address and later geometry loads use other scratch registers.
// STUB: GAME 0x0049eab0
bool RHElementActorPC::FUN_0049eab0(SBGeoPoint2D &result)
{
    RHUnk00613e90 origin;
    SBGeoBoundingBox2D bounds;
    FUN_00479430(origin, -666.0f);
    void *profile = (char *)m_50 + 4;
    ((RHMobileUnk00607da0 *)&bounds)->FUN_00607da0(
        *(const RHMobileUnk00607da0 *)((RHPositionInterface *)profile)->Unk0055fa10(
            RHActorPCField<int>(profile, 0x88)));
    bounds.Translate(SBGeoVector2D((const SBGeoVector2D &)SBGeoPoint2D(origin.x, origin.y)));
    unsigned short layer = RHActorPCField<unsigned short>(m_50, 0xde);
    bool successful = g_unk0x6c0a9c->FUN_004f5e50(bounds,
        SBGeoPoint2D(origin.x, origin.y), layer) == true;
    if (successful)
    {
        result = bounds.FUN_00608f40();
        successful = true;
    }
    else
        successful = false;
    return successful;
}

// FUNCTION: GAME 0x0049ec20
unsigned short RHElementActorPC::GetAmmoAmount(RHaction action) const
{
    unsigned short *counter = ((RHPCStatus *)m_600)->GetAmmoCounter(action);
    if (counter)
        return *counter;
    return 0xffff;
}

// FUNCTION: GAME 0x0049ec50
void RHElementActorPC::IncreaseAmmoAmount(RHaction action, unsigned short amount)
{
    unsigned short *counter = ((RHPCStatus *)m_600)->GetAmmoCounter(action);
    if (counter)
    {
        unsigned short slot = FUN_0049d590(action);
        unsigned short previous = *counter;
        if (previous + amount <= FUN_0049d5e0(action))
        {
            *counter = previous + amount;
            ((unsigned short *)((char *)RHActorPCField<void *>(this, 0x4ec) + 0xe50))[slot] = *counter;
        }
        if (*counter != 0)
            FUN_0049d960(slot);
    }
}

#include "RHElementApple.h"

#include "RHElementObjectTypeBits.h"

static inline RHobjectType RHActorPCObjectType(const void *element)
{
    return (RHobjectType)((const RHElementObjectTypeBits *)((const char *)element + 4))->type;
}

// FUNCTION: GAME 0x0049ece0
void RHElementActorPC::FUN_0049ece0(const void *target)
{
    RHUnk00613e90 origin;
    RHUnk00613e90 destination;
    RHUnk00613e90 direction;
    FUN_00479430(origin, -666.0f);
    if (RHActorPCObjectType(target) == 4)
        ((RHElementActor *)target)->FUN_00478c20(destination, false);
    else
        destination = static_cast<const RHElementTarget *>(target)->GetCenter();
    direction = RHUnk00613e90(origin, destination);
    RHElementApple *apple = new RHElementApple((RHElementActorHuman *)this);
    ((RHUnk004a6310 *)apple)->FUN_004a6310(1);
    ((RHActorPCVTableCalls *)apple)->FUN_28(1);
    *(RHProjectileVector *)&direction = apple->ComputeInitialThrowVelocity(*(RHProjectileVector *)&direction, 15.0f, 0.8f, 0, RHActorPCObjectType(target) == 4 ? target : 0);
    ((RHActorPCVTableCalls *)apple)->FUN_34(origin, direction);
    ((RHActorPCVTableCalls *)apple)->FUN_10();
    void *sprite = RHActorPCField<void *>(this, 0x50);
    RHMalignityPosition position;
    position.x = RHActorPCField<float>(sprite, 0x24);
    position.y = RHActorPCField<float>(sprite, 0x28);
    position.layer = RHActorPCField<unsigned short>(sprite, 0xde);
    position.area = RHActorPCField<void *>(sprite, 0xe0);
    RHActorPCField<RHMalignityPosition>(apple, 0x118) = position;
    g_pEngine->AddElement((RHElement *)apple, false, true);
    ((RHActorPCVTableCalls *)this)->FUN_56(0xb, 1, 1);
}

#include "RHElementStone.h"

// FUNCTION: GAME 0x0049eeb0
void RHElementActorPC::FUN_0049eeb0(const void *target)
{
    RHUnk00613e90 origin;
    RHUnk00613e90 destination;
    RHUnk00613e90 direction;
    FUN_00479430(origin, -666.0f);
    if (RHActorPCObjectType(target) == 4)
        ((RHElementActor *)target)->FUN_00478c20(destination, false);
    else
        destination = static_cast<const RHElementTarget *>(target)->GetCenter();
    direction = RHUnk00613e90(origin, destination);
    RHElementStone *projectile = new RHElementStone(this);
    projectile->FUN_004ba900(1);
    ((RHActorPCVTableCalls *)projectile)->FUN_28(1);
    *(RHProjectileVector *)&direction = projectile->ComputeInitialThrowVelocity(*(RHProjectileVector *)&direction, 0.001f, 0.1f, 1, RHActorPCObjectType(target) == 4 ? target : 0);
    ((RHActorPCVTableCalls *)projectile)->FUN_34(origin, direction);
    ((RHActorPCVTableCalls *)projectile)->FUN_10();
    void *sprite = RHActorPCField<void *>(this, 0x50);
    RHMalignityPosition position;
    position.x = RHActorPCField<float>(sprite, 0x24);
    position.y = RHActorPCField<float>(sprite, 0x28);
    position.layer = RHActorPCField<unsigned short>(sprite, 0xde);
    position.area = RHActorPCField<void *>(sprite, 0xe0);
    RHActorPCField<RHMalignityPosition>(projectile, 0x118) = position;
    g_pEngine->AddElement(projectile, false, true);
    ((RHActorPCVTableCalls *)this)->FUN_56(5, 1, 1);
}

#include "RHElementPurse.h"

// FUNCTION: GAME 0x0049f080
void RHElementActorPC::FUN_0049f080(const RHUnk00613e90 &point)
{
    RHUnk00613e90 origin;
    RHUnk00613e90 direction;
    FUN_00479430(origin, -666.0f);
    direction = RHUnk00613e90(origin, point);
    RHElementPurse *projectile = new RHElementPurse(this);
    ((RHUnk004b91a0 *)projectile)->FUN_004b91a0(1);
    ((RHActorPCVTableCalls *)projectile)->FUN_28(1);
    RHActorPCField<unsigned short>(projectile, 0x168) = 5;
    *(RHProjectileVector *)&direction = projectile->ComputeInitialThrowVelocity(*(RHProjectileVector *)&direction, 15.0f, 0.2f, 0, 0);
    ((RHActorPCVTableCalls *)projectile)->FUN_34(origin, direction);
    ((RHActorPCVTableCalls *)projectile)->FUN_10();
    void *sprite = RHActorPCField<void *>(this, 0x50);
    RHMalignityPosition position;
    position.x = RHActorPCField<float>(sprite, 0x24);
    position.y = RHActorPCField<float>(sprite, 0x28);
    position.layer = RHActorPCField<unsigned short>(sprite, 0xde);
    position.area = RHActorPCField<void *>(sprite, 0xe0);
    RHActorPCField<RHMalignityPosition>(projectile, 0x118) = position;
    g_pEngine->AddElement((RHElement *)projectile, false, true);
    ((RHActorPCVTableCalls *)this)->FUN_56(4, 1, 1);
    ((RHUnk00450b60 *)g_unk0x6c07fc)->Unk(1, -50);
}

#include "RHElementWaspNest.h"

// FUNCTION: GAME 0x0049f210
void RHElementActorPC::FUN_0049f210(const RHUnk00613e90 &point)
{
    RHUnk00613e90 origin;
    RHUnk00613e90 direction;
    FUN_00479430(origin, -666.0f);
    direction = RHUnk00613e90(origin, point);
    RHElementWaspNest *projectile = new RHElementWaspNest;
    ((RHUnk004be080 *)projectile)->FUN_004be080(1);
    ((RHActorPCVTableCalls *)projectile)->FUN_28(1);
    *(RHProjectileVector *)&direction = projectile->ComputeInitialThrowVelocity(*(RHProjectileVector *)&direction, 50.0f, 0.5f, 0, 0);
    ((RHActorPCVTableCalls *)projectile)->FUN_34(origin, direction);
    ((RHActorPCVTableCalls *)projectile)->FUN_10();
    void *sprite = RHActorPCField<void *>(this, 0x50);
    RHMalignityPosition position;
    position.x = RHActorPCField<float>(sprite, 0x24);
    position.y = RHActorPCField<float>(sprite, 0x28);
    position.layer = RHActorPCField<unsigned short>(sprite, 0xde);
    position.area = RHActorPCField<void *>(sprite, 0xe0);
    RHActorPCField<RHMalignityPosition>(projectile, 0x118) = position;
    g_pEngine->AddElement((RHElement *)projectile, false, true);
    ((RHActorPCVTableCalls *)this)->FUN_56(0x13, 1, 1);
}

#include "RHElementNet.h"

// FUNCTION: GAME 0x0049f380
void RHElementActorPC::FUN_0049f380(const RHUnk00613e90 &point)
{
    RHUnk00613e90 origin;
    RHUnk00613e90 direction;
    FUN_00479430(origin, -666.0f);
    direction = RHUnk00613e90(origin, point);
    RHElementNet *projectile = new RHElementNet(0);
    ((RHUnk004b0980 *)projectile)->FUN_004b0980(1);
    ((RHActorPCVTableCalls *)projectile)->FUN_28(1);
    *(RHProjectileVector *)&direction = projectile->ComputeInitialThrowVelocity(*(RHProjectileVector *)&direction, 30.0f, 0.6f, 0, 0);
    ((RHActorPCVTableCalls *)projectile)->FUN_34(origin, direction);
    projectile->FUN_004b1730();
    ((RHActorPCVTableCalls *)projectile)->FUN_10();
    void *sprite = RHActorPCField<void *>(this, 0x50);
    RHMalignityPosition position;
    position.x = RHActorPCField<float>(sprite, 0x24);
    position.y = RHActorPCField<float>(sprite, 0x28);
    position.layer = RHActorPCField<unsigned short>(sprite, 0xde);
    position.area = RHActorPCField<void *>(sprite, 0xe0);
    RHActorPCField<RHMalignityPosition>(projectile, 0x118) = position;
    g_pEngine->AddElement((RHElement *)projectile, false, true);
    ((RHActorPCVTableCalls *)this)->FUN_56(0x11, 1, 1);
}

// FUNCTION: GAME 0x0049f500
short RHElementActorPC::GetLifePoints() const
{
    return RHActorPCField<short>(m_600, 0x14);
}

// FUNCTION: GAME 0x0049f520
void RHElementActorPC::DecreaseAmmoAmount(RHaction action, unsigned short amount, bool notify)
{
    unsigned short *counter = ((RHPCStatus *)m_600)->GetAmmoCounter(action);
    if (counter)
    {
        unsigned short slot = FUN_0049d590(action);
        *counter = amount >= *counter ? 0 : *counter - amount;
        ((unsigned short *)((char *)RHActorPCField<void *>(this, 0x4ec) + 0xe50))[slot] = *counter;
        if (*counter == 0)
        {
            FUN_0049d890(slot);
            if (notify && !RHActorPCField<char>(g_unk0x6c0b3c, 0x5a))
                HeroSpeaking(0x18, 0, 0xff);
        }
    }
}

// FUNCTION: GAME 0x0049f5c0
void RHElementActorPC::SetAmmoAmount(RHaction action, unsigned short value)
{
    unsigned short *counter = ((RHPCStatus *)m_600)->GetAmmoCounter(action);
    if (counter)
    {
        unsigned short slot = FUN_0049d590(action);
        if (value <= FUN_0049d5e0(action))
        {
            *counter = value;
            ((unsigned short *)((char *)RHActorPCField<void *>(this, 0x4ec) + 0xe50))[slot] = *counter;
            if (*counter == 0)
                FUN_0049d890(slot);
            else
                FUN_0049d960(slot);
        }
    }
}

// FUNCTION: GAME 0x0049f640
void RHElementActorPC::FUN_0049f640(unsigned action, short value)
{
    unsigned short *counter = ((RHPCStatus *)m_600)->GetAmmoCounter(action);
    if (counter)
    {
        unsigned short slot = FUN_0049d590(action);
        *counter = value;
        ((unsigned short *)((char *)RHActorPCField<void *>(this, 0x4ec) + 0xe50))[slot] = *counter;
        if (*counter == 0)
            FUN_0049d890(slot);
        else
            FUN_0049d960(slot);
    }
}

// FUNCTION: GAME 0x0049f6a0
void RHElementActorPC::StoreLifePoints(short value)
{
    static_cast<RHPCStatus *>(m_600)->m_14 = value;
}

// FUNCTION: GAME 0x0049f6c0
unsigned RHElementActorPC::FUN_0049f6c0(const SBGeoPoint2D &point)
{
    SBGeoPoint2D origin;
    SBGeoVector2D facing;
    SBGeoVector2D direction;
    if (RHActorPCField<float>(this, 0x5d4) == 0.0f &&
        RHActorPCField<float>(this, 0x5d8) == 0.0f &&
        RHActorPCField<float>(this, 0x5dc) == 0.0f)
    {
        void *target = RHActorPCField<void *>(this, 0x5e0);
        if (target)
        {
            facing = ((RHElement *)this)->FUN_004237d0().Unk005fc110(
                ((RHElement *)target)->FUN_004237d0());
            ((RHPositionInterface *)((char *)m_50 + 4))->SetHeading(
                ((RHUnk005fc3b0 *)&facing)->FUN_005fcc50(0.57357645f));
        }
    }
    else
    {
        origin.Set(RHActorPCField<float>(this, 0x5d4), RHActorPCField<float>(this, 0x5d8));
        facing = origin.Unk005fc110(((RHElement *)this)->FUN_004237d0());
        ((RHPositionInterface *)((char *)m_50 + 4))->SetHeading(
            ((RHUnk005fc3b0 *)&facing)->FUN_005fcc50(0.57357645f));
    }
    ((RHPositionInterface *)((char *)m_50 + 4))->Turn();
    direction = point.Unk005fc110(((RHPositionInterface *)((char *)m_50 + 4))->m_20);
    float angle = direction.FUN_005fca90(facing, 1.0f);
    if (angle < 0.0f)
        angle += 6.2831854820251465f;
    if (angle >= 0.7853981852531433f && angle < 5.4977874755859375f)
    {
        if (angle < 2.3561944961547852f)
            return 0xb0;
        if (angle < 3.9269909858703613f)
            return 0xaf;
        return 0xb1;
    }
    return 0xae;
}

#include "RHMissionStat.h"

// FUNCTION: GAME 0x0049fa20
void RHElementActorPC::GetWounded(unsigned long amount, RHElement *source)
{
    RHUnk00452030 *campaign = g_unk0x6c07fc;
    if (amount >= (int)((RHActorPCVTableCalls *)this)->FUN_51())
    {
        if (((RHUnk005d73d0Actor *)this)->FUN_0049f510())
            return;
        if (((RHActorPCVTableCalls *)this)->FUN_62() == true && campaign->Get(0) >= 1)
        {
            RHActorPCField<char>(m_600, 0x16) = 1;
            ((RHActorPCVTableCalls *)this)->FUN_slot53(5, (int)source, 0);
            ((RHActorPCVTableCalls *)this)->FUN_slot55(300, (int)source, 0);
            RHMessenger *messenger = RHUnk00546050();
            messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(3, this, 0));
            messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(3, this, 1));
            messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(3, this, 2));
            ((RHWidgetPortrait *)RHActorPCField<void *>(this, 0x4ec))->Method005d73d0();
            ((RHActorPCVTableCalls *)this)->FUN_17(3);
            ((RHUnk00450b60 *)campaign)->Unk(0, -1);
            return;
        }
        RHElementActorHuman::GetWounded(amount, source);
    }
    else
        RHElementActorHuman::GetWounded(amount, source);
}

// FUNCTION: GAME 0x0049fbc0
bool RHElementActorPC::FUN_0049fbc0()
{
    int &counter = RHActorPCField<int>(this, 0x5ec);
    if (counter == -1)
        return false;
    if (counter == 0)
    {
        counter = -1;
        return true;
    }
    --counter;
    return false;
}

// Parked: VC6 spills the action kind instead of the remaining-room temporary, shifting every carried register.
// STUB: GAME 0x0049fbf0
void RHElementActorPC::FUN_0049fbf0(void *actor, bool consume)
{
    unsigned kind = RHActorPCField<unsigned>(actor, 0xa8);
    unsigned short count = ((RHActorPCVTableCalls *)this)->FUN_57(kind);
    unsigned room = FUN_0049d5e0(kind) - count;
    count = RHActorPCField<unsigned short>(actor, 0xae);
    if (room < count && consume)
    {
        ((RHActorPCVTableCalls *)actor)->FUN_28(count - room);
        count = (unsigned short)room;
    }
    else
        g_pEngine->RemoveElement((RHElement *)actor, false, true);
    if (consume)
        ((RHActorPCVTableCalls *)this)->FUN_58(kind, count);
}

// FUNCTION: GAME 0x0049fc80
void RHElementActorPC::AddExperience(RHHumanStatus::RHSkillName skill, unsigned long amount)
{
    unsigned previous = RHActorPCField<unsigned>(m_600, 8 + skill * 8);
    RHElementActorHuman::AddExperience(skill, amount);
    if (previous != RHActorPCField<unsigned>(m_600, 8 + skill * 8))
        ((RHUnk00450b60 *)g_unk0x6c07fc)->Unk(2, 100);
}

// FUNCTION: GAME 0x0049fcd0
void RHElementActorPC::UpdateShield()
{
    SBGeoVector2D direction = ((RHElementActor *)this)->FUN_004135b0();
    RHUnk00613e90 position = RHActorPCField<RHUnk00613e90>(m_50, 0x10);
    position.x += direction.m_x * 10.0f;
    position.y += direction.m_y * 10.0f;
    if (FUN_0049d4f0(7))
    {
        position.z += 10.0f;
        ((RHSightObstacle *)((char *)this + 0x294))->UpdateBox(position,
            ((RHElementActor *)this)->FUN_004135b0(), RHUnk00613e90(40.0f, 5.0f, 50.0f));
    }
    else
    {
        position.z += 20.0f;
        ((RHSightObstacle *)((char *)this + 0x294))->UpdateBox(position,
            ((RHElementActor *)this)->FUN_004135b0(), RHUnk00613e90(30.0f, 5.0f, 40.0f));
    }
}

class RHElementActor;

#include "RHSectorActorList.h"

#include "RHSequenceInteractionAction.h"

// Parked: VC6 allocates a dedicated zero register for the five null compares (cmp reg,ebx) where the target uses test; EH new-state frames also differ (0.47514).
// STUB: GAME 0x0049fe20
void RHElementActorPC::WarnForStrike(RHElementActorHuman *)
{
    void *owner = RHActorPCField<void *>(this, 0x268);
    if (!owner)
        return;
    RHElementActor *self = (RHElementActor *)this;
    RHSectorActorList *list = (RHSectorActorList *)((char *)g_pEngine + 0x49f8);
    bool listed;
    if (self)
        listed = list->Unk004b8f80(self, true) != -1;
    else
        listed = RHActorPCField<void *>(g_pEngine, 0x4a00) != 0;
    if (listed == true)
        return;
    int state = FUN_0046bd20();
    if (state >= 0x3b && state <= 0x43)
        return;
    int action = FUN_00485240(true);
    void *element;
    if (action == 0x34)
        element = new RHUnk00584d60(1, 0x34, this);
    else if (action > 0x3a && action <= 0x43)
    {
        void *target = RHActorPCField<void *>(this, 0x268);
        void *extra = target ? *(void **)(**(char ***)((char *)this + 0x264) + 8) : 0;
        element = new RHUnk00585ea0(1, action, this, extra);
    }
    else
        return;
    RHSequenceManager::Instance()->Unk0058a940("", 0, element);
}
// FUNCTION: GAME 0x0049ff60
unsigned short RHElementActorPC::GetConcussionHealingSpeed() const
{
    return RHActorPCField<unsigned short>(m_5fc, 0x8e);
}

// FUNCTION: GAME 0x0049ff70
bool RHElementActorPC::FUN_0049ff70()
{
    RHUnk00613e90 source = m_50->m_c;
    RHUnk00613e90 destination = source;
    float height = source.z;
    source.z = height + 50.0f;
    height = destination.z;
    destination.z = height + 90.0f;
    return m_64->FUN_004eff80(destination, source, 1);
}

// FUNCTION: GAME 0x0049ffe0
void RHElementActorPC::FUN_0049ffe0(void *first, unsigned char flag, unsigned third, unsigned fourth, unsigned fifth, unsigned sixth, unsigned seventh)
{
    FUN_004a0020((RHUnk00585ea0 *)first, ((unsigned char)(flag >> 3) & 1) != 0, third, fourth, fifth, sixth, seventh);
}

#include "RHSequenceMovementConstruction.h"

DECOMP_SIZE_ASSERT(RHSequence, 0x3c)
DECOMP_SIZE_ASSERT(RHUnk00585ea0, 0x68)
DECOMP_SIZE_ASSERT(RHUnk00588530, 0x9c)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00588530, m_68) == 0x68)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00588530, m_88) == 0x88)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00588530, m_8c) == 0x8c)

static inline void LaunchPCInteraction(RHElementActorPC *target, RHElementActorPC *actor, RHSequence *sequence, int style)
{
    if (RHUnk00546050()->Flag20())
    {
        {
            unsigned short focus = RHUnk00546050()->Value26();
            RHUnk00613e90 position;
            actor->SetQuickActionSequence(sequence, 0, focus, g_unk0x6c10e8->AddTitbit(
                position, 0, (RHtitbitKind)3, target, 0, actor, style == 10, -1));
        }
        RHUnk00546050()->RHUnk005460c0(RHUnk00549250(6, 0));
    }
    else
        static_cast<RHSequenceManager *>(target->m_5c)->Launch("", 0, sequence);
}

// STUB: GAME 0x00490f10
bool RHElementActorPC::FUN_004b26a0(const SBGeoPoint2D *point, unsigned short flags, RHElementActorPC *actor)
{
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

    if (m_50->m_88 == 14 && actor->HasContextualAction(0x16))
    {
        RHSequence *sequence = new RHSequence;
        RHUnk00588530 *movement = new RHUnk00588530(1, 0x15, actor, style, this, 8.0f, 0x400);
        movement->AppendToSequence(sequence);
        RHSequence *continuation = new RHSequence;
        (new RHUnk00585ea0(1, 0x1b, actor, this))->AppendToSequence(continuation);
        (new RHUnk00585ea0(2, 0x5f, actor, this))->AppendToSequence(continuation);
        movement->m_68 = continuation;
        LaunchPCInteraction(this, actor, sequence, style);
        return true;
    }
    else if (((RHUnk005d73d0Actor *)this)->FUN_0049f510() &&
             (actor->HasContextualAction(0x19) || actor->HasContextualAction(0x1a)))
    {
        RHSequence *sequence = new RHSequence;
        RHUnk00588530 *movement = new RHUnk00588530(1, 0x15, actor, style, this,
            RHActorInteractionDistance(actor->m_50, 0xb9) + 10.0f, 0);
        movement->AppendToSequence(sequence);
        RHSequence *continuation = new RHSequence;
        (new RHUnk00585ea0(1, 0x65, actor, this))->AppendToSequence(continuation);
        movement->m_68 = continuation;
        LaunchPCInteraction(this, actor, sequence, style);
        return true;
    }
    return RHElementActorHuman::FUN_004b26a0(point, flags, actor);
}

// STUB: GAME 0x004a0020
void RHElementActorPC::FUN_004a0020(RHUnk00585ea0 *action, bool interactive, unsigned distance, unsigned titbit, unsigned flag, unsigned offset, unsigned long flags)
{
    RHMessenger *messenger = RHUnk00546050();
    SBGeoPoint2D destination;
    int style;
    if (interactive)
    {
        if (!RHActorPCField<bool>(messenger, 0x20))
        {
            ((RHElementActor *)this)->FUN_0046bb80();
            if (action)
                action->FUN_00584d40(1);
            return;
        }
        style = 10;
    }
    else
        style = RHActorPCField<int>(m_50, 0x8c) == 10 ? 16 : 6;
    RHSequence *sequence = new RHSequence;
    if (RHActorPCField<bool>(messenger, 0x20))
    {
        void *target = action->m_64;
        RHUnk00613e90 position;
        titbit = g_unk0x6c10e8->AddTitbit(position, 0, (RHtitbitKind)3,
            (RHElement *)target, titbit, this, interactive, -1);
    }
    if ((unsigned char)offset)
    {
        void *sprite = RHActorPCField<void *>(action->m_64, 0x50);
        const SBGeoVector2D &displacement = SBGeoVector2D(*(SBGeoVector2D *)
            ((RHUnk005b5e00 *)sprite)->Unk005bdd30(RHActorPCField<unsigned short>(sprite, 0x184)));
        destination = ((RHPositionInterface *)((char *)RHActorPCField<void *>(action->m_64, 0x50) + 4))->m_18.Unk005fc190(displacement);
    }
    else
        destination = RHActorPCField<SBGeoPoint2D>(RHActorPCField<void *>(action->m_64, 0x50), 0x24);
    bool seek = ((RHUnk005fc3b0 *)&RHActorPCField<SBGeoPoint2D>(m_50, 0x24).Unk005fc110(destination))->Unk005fc6a0(1.0f) > (float)distance ||
        RHActorPCField<void *>(m_50, 0xe0) != RHActorPCField<void *>(RHActorPCField<void *>(action->m_64, 0x50), 0xe0);
    if (seek)
    {
        RHSequence *continuation = new RHSequence;
        RHUnk00588530 *movement = new RHUnk00588530(1, 21, this, style, action->m_64, (float)distance, (unsigned char)flag ? flags | 0x400 : flags);
        movement->AppendToSequence(sequence);
        action->AppendToSequence(continuation);
        RHActorPCField<void *>(movement, 0x68) = continuation;
    }
    else
        action->AppendToSequence(sequence);
    if (RHActorPCField<bool>(messenger, 0x20))
    {
        ((RHActorPCVTableCalls *)this)->FUN_92((int)sequence, 0,
            RHActorPCField<unsigned short>(messenger, 0x26), titbit);
        messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(6, this));
    }
    else
        RHSequenceManager::Instance()->Launch("", 0, sequence);
}

// STUB: GAME 0x004a0340
void RHElementActorPC::FUN_004a0340(RHSequence *sequence, bool interactive, unsigned distance, unsigned titbit, RHElementActorHuman *target, bool flag)
{
    RHMessenger *messenger = RHUnk00546050();
    RHEngine *engine = g_pEngine;
    int style;
    if (interactive)
    {
        if (!RHActorPCField<bool>(messenger, 0x20))
        {
            ((RHElementActor *)this)->FUN_0046bb80();
            if (sequence)
                delete sequence;
            return;
        }
        style = 10;
    }
    else
        style = RHActorPCField<int>(m_50, 0x8c) == 10 ? 16 : 6;
    RHSequence *movementSequence = new RHSequence;
    if (RHActorPCField<bool>(messenger, 0x20))
    {
        RHUnk00613e90 position;
        titbit = g_unk0x6c10e8->AddTitbit(position, 0, (RHtitbitKind)3,
            (RHElement *)target, titbit, (RHElementActorPC *)this, interactive, -1);
    }
    bool seek = ((RHUnk005fc3b0 *)&RHActorPCField<SBGeoPoint2D>(m_50, 0x24).Unk005fc110(
        RHActorPCField<SBGeoPoint2D>(RHActorPCField<void *>(target, 0x50), 0x24)))->Unk005fc6a0(1.0f) > (float)distance;
    if (seek)
    {
        RHUnk00588530 *movement = new RHUnk00588530(1, 21, this, style, target, (float)distance, flag ? 0x400 : 0);
        movement->AppendToSequence(movementSequence);
        RHActorPCField<void *>(movement, 0x68) = sequence;
        sequence = movementSequence;
    }
    else
    {
        if (movementSequence)
            delete movementSequence;
    }
    if (RHActorPCField<bool>(messenger, 0x20))
    {
        ((RHActorPCVTableCalls *)this)->FUN_92((int)sequence, 0,
            RHActorPCField<unsigned short>(messenger, 0x26), titbit);
        if ((unsigned char)engine->FUN_004db7b0(this))
            FUN_0049d6c0();
        messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(6, this));
    }
    else
        RHSequenceManager::Instance()->Launch("", 0, sequence);
}

// FUNCTION: GAME 0x004a05a0
void RHElementActorPC::FUN_004a05a0()
{
    RHActorPCField<char>(RHActorPCField<void *>(this, 0x600), 0x16) = 0;
    RHActorPCVTableCalls *vtable = (RHActorPCVTableCalls *)this;
    vtable->FUN_slot55(0, 0, 1);
    HeroSpeaking(0x13, 0, 0xff);
    vtable->FUN_slot53(0x32, 0, 0);
    ((RHScriptBatchCalls *)this)->Unk00464630();
}

// FUNCTION: GAME 0x004a05f0
char RHElementActorPC::FUN_004a05f0(const RHElement *other)
{
    RHBonusTriple delta = other->m_actorInfo->m_4.m_c;
    const RHBonusTriple &mine = Info()->m_4.m_c;
    delta.m_0 -= mine.m_0;
    delta.m_4 -= mine.m_4;
    delta.m_8 -= mine.m_8;
    delta.m_4 *= 1.7434468269348145f;
    float distance = delta.m_8 * delta.m_8 + delta.m_0 * delta.m_0;
    distance += delta.m_4 * delta.m_4;
    if (distance >= 562500.0f)
        return 0;
    return 1;
}

// FUNCTION: GAME 0x004a0670
void RHElementActorPC::FUN_004a0670()
{
    RHMalignityActorCalls **first = RHActorPCField<RHMalignityActorCalls **>(g_pEngine, 0x495c);
    unsigned short count;
    if (!first)
        count = 0;
    else
        count = RHActorPCField<RHMalignityActorCalls **>(g_pEngine, 0x4960) - first;
    for (unsigned short index = 0; index < count; ++index)
    {
        RHMalignityActorCalls *actor = RHActorPCField<RHMalignityActorCalls **>(g_pEngine, 0x495c)[index];
        if (actor->FUN_0048e670(this))
        {
            actor->FUN_0048e870(this);
            break;
        }
    }
}

class RHUnk004a06e0Array
{
public:
    void **m_first;
    void **m_last;
};


// FUNCTION: GAME 0x004a06e0
void RHElementActorPC::FUN_004a06e0(unsigned char value)
{
    SBGeoPoint2D origin(*(SBGeoPoint2D *)((char *)RHActorPCField<void *>(this, 0x50) + 0x24));
    RHUnk004a06e0Array &actors = *(RHUnk004a06e0Array *)((char *)g_pEngine + 0x48dc);
    unsigned short count = actors.m_first == 0 ? 0 : actors.m_last - actors.m_first;
    for (unsigned short index = 0; index < count; ++index)
    {
        void **first = ((RHUnk004a06e0Array *)((char *)g_pEngine + 0x48dc))->m_first;
        RHElementActorPC *actor = (RHElementActorPC *)first[index];
        if ((RHActorPCField<unsigned>(actor, 4) & 3) == 3 &&
            RHActorPCField<int>(actor, 0xb0) == 8)
        {
            if (origin.Unk005fc110(*(SBGeoPoint2D *)((char *)RHActorPCField<void *>(actor, 0x50) + 0x24))
                    .FUN_005fc700(1.0f) < 100.0f)
                RHActorPCField<char>(actor, 0xfc) = (char)value;
        }
    }
}

#include "RHviewParameters.h"
#include "RHUnk005fc3b0.h"
#include "RHShadowPolygon.h"

// FUNCTION: GAME 0x004a07f0
void RHElementActorPC::ShowDetectionPolygon(
    SBGeoBoundingBox2D &box, float zoom, unsigned long surface, bool)
{
    RHviewParameters view;
    unsigned short distance = RHActorPCField<unsigned short>(g_pEngine, 0x4cc0);
    view.m_0a = 0xc0;
    view.m_78 = distance;
    unsigned short direction = RHActorPCField<unsigned short>(m_50, 0xd8);
    ((RHUnk005fc3b0 *)&view.m_48)->Unk005fcd40(direction, 1.0f);
    view.m_20 = 0.5f;
    view.m_24 = 0.5f;
    view.m_00 = 0;
    SBGeoVector2D unusedVector;
    RHUnk00613e90 point;
    if (((RHActorPCVTableCalls *)this)->FUN_0049e720())
        return;
    if (RHActorPCField<char>(this, 0x12))
    {
        void *area = RHActorPCField<void *>(m_50, 0xe0);
        unsigned areaFlags = area != 0 ? RHActorPCField<unsigned>(area, 0x30) : 0;
        if (area == 0 || !((unsigned short)(areaFlags >> 13) & 1))
        {
            RHShadowPolygon *polygon = RHActorPCField<RHShadowPolygon *>(g_pEngine, 0x43f4);
            ((RHElementActor *)this)->FUN_00478c20(point, 0);
            if (point.z >= 0.0f)
            {
                polygon->DisplayDebug(box, zoom, this, point, view, surface);
                if (RHActorPCField<char>(g_pEngine, 0x4b3c))
                    polygon->FUN_0058ea70();
            }
        }
    }
}



// FUNCTION: GAME 0x004a0a30
bool RHElementActorPC::FUN_004a0a30(RHUnk00613e90 &position)
{
    RHUnk00613e90 origin;
    RHUnk00613e90 difference;
    ((RHElementActor *)this)->FUN_00478c20(origin, 0);
    float factor = 1.9499999f;
    int animation = RHActorPCField<volatile int>(m_50, 0x8c);
    if (animation != 0x10)
        factor = 1.5f;
    switch (RHActorPCField<int>(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0(), 0x1c))
    {
    case 0:
    {
        float value = factor;
        factor = value * 1.3f;
        break;
    }
    case 2:
    {
        float value = factor;
        factor = value * 0.7f;
        break;
    }
    }
    difference = position.FUN_005df550(origin);
    difference.y = difference.ScaledY(1.7434468269348145f);
    if (difference.z >= 0.0f)
    {
        unsigned range = RHActorPCField<unsigned short>(g_pEngine, 0x4cc0);
        float distance = difference.x * difference.x + difference.z * difference.z + difference.y * difference.y;
        if (distance < (range * range) * factor * factor &&
            ((RHMalignityGeometryCalls *)g_unk0x6c0a9c)->FUN_004eff80(origin, position, 2))
        {
            if (RHActorPCField<int>(m_50, 0x8c) == 0x10)
                HeroSpeaking(0xf, 0, 0xff);
            return true;
        }
    }
    else
    {
        SBGeoVector2D planar(difference.x, difference.y);
        unsigned short radius = RHActorPCField<unsigned short>(g_pEngine, 0x4cc0);
        float range = -difference.z;
        range += (int)radius;
        range *= factor;
        if (planar.Unk005fc6d0(1.0f) < range * range &&
            ((RHMalignityGeometryCalls *)g_unk0x6c0a9c)->FUN_004eff80(origin, position, 2))
        {
            if (RHActorPCField<int>(m_50, 0x8c) == 0x10)
                HeroSpeaking(0xf, 0, 0xff);
            return true;
        }
    }
    return false;
}

// FUNCTION: GAME 0x004a0c90
bool RHElementActorPC::EnterSwordFight(RHElementActorHuman *actor, bool single, RHUnk0051e1e0 *line)
{
    FUN_004a0cc0(0);
    return RHElementActorHuman::EnterSwordFight(actor, single, line);
}

// FUNCTION: GAME 0x004a0cc0
void RHElementActorPC::FUN_004a0cc0(RHElementActorPC *other)
{
    if (other == 0)
    {
        RHElementActorPC *linked = RHActorPCField<RHElementActorPC *>(this, 0x5e0);
        if (linked)
            RHActorPCField<RHElementActorPC *>(linked, 0x5e4) = 0;
        RHActorPCField<int>(this, 0x5d4) = 0;
        RHActorPCField<int>(this, 0x5d8) = 0;
        RHActorPCField<int>(this, 0x5dc) = 0;
    }
    else
        RHActorPCField<RHElementActorPC *>(other, 0x5e4) = this;
    RHActorPCField<RHElementActorPC *>(this, 0x5e0) = other;
}

#include "RHSequenceGenericConstruction.h"

DECOMP_SIZE_ASSERT(RHUnk005866a0, 0x74)

// STUB: GAME 0x004a0d10
void RHElementActorPC::SendBeforeDoorToFight(RHMalignityPosition position, unsigned short before, unsigned short after, RHElementActorHuman *target)
{
    SBGeoPoint2D destination(position.x, position.y);
    unsigned short level = 1;
    RHSequence *sequence = new RHSequence;
    RHUnk005866a0 *action = new RHUnk005866a0(level++, 0xa0, this);
    action->Unk00586e90(2, after);
    action->AppendToSequence(sequence);
    sequence->FUN_00582640(level, this, 10,
        RHActorPCField<SBGeoPoint2D>(m_50, 0x24), RHActorPCField<void *>(m_50, 0xe0),
        RHActorPCField<unsigned short>(m_50, 0xde), destination, position.area, position.layer, 0, 0.0f, 0, 1.0f);
    action = new RHUnk005866a0(level++, 0x1a, this);
    action->Unk00586e90(0, before);
    action->AppendToSequence(sequence);
    if (target && (((RHActorPCVTableCalls *)this)->FUN_90() || !((RHActorPCVTableCalls *)target)->FUN_62()))
    {
        action = new RHUnk005866a0(level++, 0x32, this);
        action->Unk00586ed0(0x21, (int)target);
        action->Unk00586ed0(0x18, 0);
        action->Unk00586e00(0x22, false);
        action->AppendToSequence(sequence);
    }
    RHSequenceManager::Instance()->Launch("", 0, sequence);
}

// Parked: local colouring and projection scheduling differ beyond rule 28.
// STUB: GAME 0x004a0f10
RHElementActorPC *RHElementActorPC::CreatePCFromMissionStream(SBFile &file)
{
    RHProfileManager *profiles = g_unk0x6c0e84;
    if (profiles == 0)
    {
        profiles = new RHProfileManager;
        g_unk0x6c0e84 = profiles;
    }
    RHBonusGlobalView *global = (RHBonusGlobalView *)g_unk0x6c0a9c;
    RHActorPCProfileCalls *campaign = (RHActorPCProfileCalls *)g_unk0x6c07fc;
    char scripted;
    short x;
    short y;
    int flags;
    int action;
    unsigned short projectionIndex;
    unsigned short areaIndex;
    unsigned short layer;
    int value;
    int profileIndex;
    int unused;
    file.Access(&x, 2);
    file.Access(&y, 2);
    file.Access(&flags, 4);
    file.Access(&action, 4);
    file.Access(&projectionIndex, 2);
    file.Access(&areaIndex, 2);
    file.Access(&layer, 2);
    file.Access(&value, 4);
    file.Access(&profileIndex, 4);
    file.Access(&unused, 4);
    void *profile = profiles->m_characters.begin()[profileIndex];
    RHPCDescription *description;
    if (!*((char *)profile + 0x35))
    {
        description = new RHPCDescription(profile, true);
        campaign->FUN_00455d40(description);
    }
    else
    {
        description = campaign->FUN_00455ce0(profile);
        if (description == 0)
        {
            description = new RHPCDescription(profile, true);
            campaign->FUN_00455d40(description);
        }
        else
            ((RHPCStatus *)description)->m_14 = 100;
    }
    RHElementActorPC *actor = new RHElementActorPC(description);
    description->m_44 = 1;
    actor->Initialize();
    {
        SBGeoVector2D vector(*(SBGeoVector2D *)((char *)actor->m_5fc + 0x84));
        ((SBGeoVector2D *)((char *)&((RHActorPCInfo *)actor->m_50)->Position() + 0x80))->operator=(vector);
    }
    actor->m_actorInfo->m_4.SetPoint(SBGeoPoint2D((float)x, (float)y));
    ((RHActorPCInfo *)actor->m_50)->Layer(layer);
    ((RHActorPCInfo *)actor->m_50)->Area(areaIndex == 0xffff ? global->m_4184 : global->m_4064[areaIndex]);
    RHBonusProjection *projection = projectionIndex == 0xffff ? 0 : global->m_4144[projectionIndex];
    if (projection != 0)
    {
        if (!(projection->Flags() & 1))
            SBAssert(1, g_actorPCFile, 0x2712,
                // STRING: GAME 0x006ae824
                "Warning ! PC (%d,%d) not lying on projection area !", actor->m_actorInfo->X(), actor->m_actorInfo->Y());
        if (!projection->Inside(actor->m_actorInfo->m_4.m_20))
            SBAssert(1, g_actorPCFile, 0x2716,
                // STRING: GAME 0x006ae7d8
                "Warning ! PC (%d,%d) map position not lying in projection area screen box !", actor->m_actorInfo->X(), actor->m_actorInfo->Y());
    }
    actor->m_50->SetProjection(projection);
    ((RHActorPCInfo *)actor->m_50)->Value(value);
    actor->m_actorInfo->m_4.FUN_0055f290();
    actor->m_actorInfo->FUN_005bd560(0, true);
    ((RHActorPCInfo *)actor->m_50)->Restore();
    actor->m_actorInfo->RestorePoint();
    actor->m_actorInfo->m_4.SetFlags(flags & 0xf);
    file.Access(&scripted, 1);
    if (scripted)
    {
        std::string name;
        FUN_005e0c90(file, name);
        if (name.size() == 0)
            SBAssert(1, g_actorPCFile, 0x65,
                "Script error: a scripted object had no valid script class name.");
        if (g_unk0x6c0691 == 1)
        {
            ((RHUnkSectorScript *)((char *)actor + 0xa8))->Unk00639a30(name);
            actor->RHActorScriptContext::m_0 = actor;
        }
    }
    if (g_unk0x6c0691 && actor->m_bound)
        ((RHActorScriptContext *)(actor ? (char *)actor + 0x108 : 0))->FUN_004030a0();
    actor->InitializeAction(action);
    ((RHScriptBatchCalls *)actor)->Unk00464630();
    return actor;
}

// FUNCTION: GAME 0x004a1450
void RHElementActorPC::InitializeAction(int action)
{
    struct PositionStorage
    {
        float first[3];
        float second[3];
    } storage;
    switch (action)
    {
    case 0:
        Unk0046bcf0(1, 1);
        break;
    case 3:
    case 270:
        Unk0046bcf0(1, 0);
        break;
    case 14:
        Unk0046bcf0(10, 0);
        break;
    case 45:
        Unk0046bcf0(13, 0);
        break;
    case 47:
        Unk0046bcf0(12, 0);
        break;
    case 48:
        Unk0046bcf0(3, 0);
        break;
    case 134:
        {
            Unk0046bcf0(21, 0);
            RHUnk00613e90 *position = (RHUnk00613e90 *)storage.first;
            position->RHUnk00613e90::RHUnk00613e90();
            ((RHTitbits *)g_unk0x6c10e8)->AddTitbit(*position, 0, (RHtitbitKind)15, (RHElement *)this, 0, 0, false, -1);
        }
        break;
    case 136:
        {
            Unk0046bcf0(22, 0);
            RHUnk00613e90 *position = (RHUnk00613e90 *)storage.second;
            position->RHUnk00613e90::RHUnk00613e90();
            ((RHTitbits *)g_unk0x6c10e8)->AddTitbit(*position, 0, (RHtitbitKind)15, (RHElement *)this, 0, 0, false, -1);
        }
        break;
    case 159:
        Unk0046bcf0(8, 0);
        break;
    case 162:
        Unk0046bcf0(6, 0);
        break;
    case 219:
        Unk0046bcf0(18, 0);
        break;
    default:
        SBAssert(0, g_actorPCFile, 0x276d, g_unknownInitialAction, action);
        Unk0046bcf0(1, 0);
        break;
    }
}

extern "C" int __cdecl rand();

// FUNCTION: GAME 0x004a16c0
bool RHElementActorPC::FUN_004a16c0(int action, RHUnk00613e90 &position, const void *target)
{
    bool result = false;
    if (target)
    {
        if (((const RHElementActorHuman *)target)->ElementTypeBits() == 4)
            ((RHElementActor *)target)->FUN_00478c20(position, 0);
        else
            position = static_cast<const RHElementTarget *>(target)->GetCenter();
    }
    float range;
    float angle;
    switch (action)
    {
    case 6:
        range = 230.6f;
        angle = 0.1f;
        break;
    case 4:
    case 7:
    case 9:
    case 11:
        range = 345.9f;
        angle = 0.1f;
        break;
    }
    RHUnk00613e90 origin;
    FUN_00479430(origin, -666.0f);
    float height = origin.z - position.z;
    if (height > 0.0f)
    {
        RHUnk005fc3b0 planar;
        planar.m_x = position.x - origin.x;
        planar.m_y = (position.y - origin.y) * 1.33f;
        range += (float)tan(angle) * height;
        range = range * range;
        if (planar.Unk005fc6d0(1.0f) < range)
            result = true;
    }
    else
    {
        RHUnk00613e90 offset;
        offset = position.FUN_005df550(origin);
        float y = offset.y * 1.33f;
        return offset.x * offset.x + offset.z * offset.z + y * y < range * range;
    }
    return result;
}

// FUNCTION: GAME 0x004a18c0
bool RHElementActorPC::IsHurtableByArrow(RHElementArrow *target) const
{
    if (RHElementActorHuman::IsHurtableByArrow(target) == true)
    {
        unsigned short chance = *(unsigned short *)(*(char **)(*(char **)((char *)this + 0x25c) + 4) + 0x14);
        bool result = rand() % 101 > chance;
        return result;
    }
    return false;
}

#include "RHSequenceElementCalls.h"

DECOMP_SIZE_ASSERT(RHUnk0046eb30, 0x18)
DECOMP_SIZE_ASSERT(RHScriptNode, 0x0c)
DECOMP_SIZE_ASSERT(RHScriptIter, 4)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0046eb30, head) == 4)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0046eb30, count) == 8)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0046eb30, cursor) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0046eb30, valid) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0046eb30, index) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHScriptNode, data) == 8)

__forceinline void *RHPCFirstQuickAction(RHUnk0046eb30 &selection)
{
    bool dirty = selection.valid;
    int count = selection.count;
    if (dirty)
    {
        if (0 <= (count + 1) / 2)
        {
            FUN_005c9010((RHUnk005c9010Iterator &)selection.SetCurrent(selection.InlineBegin()), 0, std::bidirectional_iterator_tag());
        }
        else
        {
            FUN_005c9010((RHUnk005c9010Iterator &)selection.SetCurrent(selection.InlineEnd()), -count, std::bidirectional_iterator_tag());
        }
        selection.valid = false;
        selection.index = 0;
    }
    else
    {
        int previous = selection.index;
        if (previous != 0)
        {
            if (0 < previous)
            {
                if (0 < (previous + 1) / 2)
                {
                    FUN_005c9010((RHUnk005c9010Iterator &)((RHScriptIter &)selection.cursor).operator=(selection.FUN_0046eb80()), 0, std::bidirectional_iterator_tag());
                }
                else
                {
                    FUN_005c9010((RHUnk005c9010Iterator &)selection.cursor, -previous, std::bidirectional_iterator_tag());
                }
            }
            else if (0 < (previous + count) / 2)
            {
                FUN_005c9010((RHUnk005c9010Iterator &)selection.cursor, -previous, std::bidirectional_iterator_tag());
            }
            else
            {
                FUN_005c9010((RHUnk005c9010Iterator &)selection.SetCurrent(selection.InlineEnd()), -count, std::bidirectional_iterator_tag());
            }
            selection.index = 0;
        }
    }
    return selection.cursor->data;
}

// FUNCTION: GAME 0x004a1900
void RHElementActorPC::FUN_004a1900(unsigned short action)
{
    void *sequence = RHActorPCField<void *>(this, 0x520 + action * 4);
    if (sequence)
        ((RHSequenceElementCalls *)RHPCFirstQuickAction(*(RHUnk0046eb30 *)((char *)sequence + 8)))->FUN_00585c80();
    sequence = RHActorPCField<void *>(this, 0x514 + action * 4);
    if (sequence)
        ((RHSequenceElementCalls *)RHPCFirstQuickAction(*(RHUnk0046eb30 *)((char *)sequence + 8)))->FUN_00585c80();
}

// SYNTHETIC: GAME 0x004a1b30
// ??_ERHElementActorPC@@WBAE@AEPAXI@Z

// FUNCTION: GAME 0x0050efb0
void RHActorPCEngineCalls::FUN_0050efb0(void *value)
{
    m_196c->AddPortrait((RHWidgetPortrait *)value);
}

// FUNCTION: GAME 0x005492a0
RHUnk00549250::RHUnk00549250(int command, void *actor, int action)
    : RHMessage(2, action), m_0c(command), m_10(actor)
{
}

// FUNCTION: GAME 0x005492d0
RHUnk00549250::~RHUnk00549250()
{
}

// FUNCTION: GAME 0x0055fa10
SBGeoBoundingBox2D *RHPositionInterface::Unk0055fa10(int value)
{
    return &m_94;
}

// FUNCTION: GAME 0x00560450
const SBGeoBoundingBox2D &RHPositionInterface::GetMoveBoxMap() const
{
    return m_c0;
}

// GLOBAL: GAME 0x006774cc
float g_unk0x006774cc = 0.001f;

// FUNCTION: GAME 0x005bd560
void RHBonusInfo::FUN_005bd560(void *value, bool flag)
{
    if (value == 0)
        RHActorPCField<unsigned>(this, 0x1c4) = RHActorPCField<unsigned>(this, 0x14);
    else if (flag)
        RHActorPCField<float>(this, 0x1c4) = RHActorPCField<float>(RHActorPCField<void *>(value, 0x50), 0x1c4) - g_unk0x006774cc;
    else
    {
        float depth = RHActorPCField<float>(RHActorPCField<void *>(value, 0x50), 0x1c4);
        RHActorPCField<float>(this, 0x1c4) = depth + g_unk0x006774cc;
    }
}

// FUNCTION: GAME 0x005d9700
void RHActorPCWidgetCalls::FUN_005d9700(unsigned short action)
{
    switch (action)
    {
    case 0:
        {
            RHPortraitMessageWidget *state = (RHPortraitMessageWidget *)((char *)this + 0x344);
            state->Mark();
            state->ClearLinked();
        }
        break;
    case 1:
        {
            RHPortraitMessageWidget *state = (RHPortraitMessageWidget *)((char *)this + 0x42c);
            state->Mark();
            if (state->m_linked)
                state->m_linked->FUN_005db620(state);
        }
        break;
    case 2:
        {
            RHPortraitMessageWidget *state = (RHPortraitMessageWidget *)((char *)this + 0x514);
            state->Mark();
            state->ClearLinked();
        }
        break;
    }
}

template<class T>
inline T &RHActorPCWidgetField(void *actor, int offset)
{
    return *(T *)((char *)actor + offset);
}

// FUNCTION: GAME 0x005d9860
void RHActorPCWidgetCalls::FUN_005d9860()
{
    if (RHActorPCWidgetField<char>(this, 0x410) == 1)
    {
        RHActorPCWidgetField<char>(this, 0x410) = 0;
        RHActorPCWidgetField<int>(this, 0x390) = 0;
        if (RHActorPCWidgetField<int>(this, 0x3c0) == 8)
            RHActorPCWidgetField<int>(this, 0x3c0) = 5;
        if (RHActorPCWidgetField<int>(this, 0x3c0) == 9)
            RHActorPCWidgetField<int>(this, 0x3c0) = 6;
    }
    if (RHActorPCWidgetField<char>(this, 0x4f8) == 1)
    {
        RHActorPCWidgetField<char>(this, 0x4f8) = 0;
        RHActorPCWidgetField<int>(this, 0x478) = 0;
        if (RHActorPCWidgetField<int>(this, 0x4a8) == 8)
            RHActorPCWidgetField<int>(this, 0x4a8) = 5;
        if (RHActorPCWidgetField<int>(this, 0x4a8) == 9)
            RHActorPCWidgetField<int>(this, 0x4a8) = 6;
    }
    if (RHActorPCWidgetField<char>(this, 0x5e0) == 1)
    {
        RHActorPCWidgetField<char>(this, 0x5e0) = 0;
        RHActorPCWidgetField<int>(this, 0x560) = 0;
        if (RHActorPCWidgetField<int>(this, 0x590) == 8)
            RHActorPCWidgetField<int>(this, 0x590) = 5;
        if (RHActorPCWidgetField<int>(this, 0x590) == 9)
            RHActorPCWidgetField<int>(this, 0x590) = 6;
    }
}

// FUNCTION: GAME 0x00608400
bool SBGeoBoundingBox2D::FUN_00608400(const SBGeoPoint2D &point) const
{
    if (!m_flag)
        return false;
    return m_p0.m_x <= point.m_x && m_p1.m_x >= point.m_x
        && m_p0.m_y <= point.m_y && m_p1.m_y >= point.m_y;
}

void RHActorPCEmitHelpers(RHActorPCProfileCalls *profiles, RHActorPCTemplateCalls *actor, RHActorPCEngineCalls *engine, void *value)
{
    ((RHElementActorPC *)actor)->RHElementActorPC::HeroSpeaking(0, 0, 255);
    profiles->FUN_00455ce0(value);
    profiles->FUN_00455d40((RHPCDescription *)value);
    actor->FUN_00493660(0);
    engine->FUN_0050efb0(value);
    ((RHActorPCWidgetCalls *)value)->FUN_005d9860();
    ((RHActorPCWidgetCalls *)value)->FUN_005d9700(0);
}
