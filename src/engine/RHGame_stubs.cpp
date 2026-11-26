#include "SBNullstr.h"
#include "RHGame_calls.h"
#include "RHPortraitRenderer0060d470.h"
#include "RHMission.h"
#include "SBUIBase.h"
#include "SBThreadedInput.h"
#include "SBGeoPoint2D.h"
#include "RHMouseMessage.h"
#include "RHGameInputTranslator.h"
#include "../ui/RHMenuScreenView.h"
#include "../ui/RHMenuIngame.h"
#include "../root/RHUnk005e05e0.h"
#include "../profile/RHPlayerProfileManagerStorage.h"
#include "../profile/RHPlayerProfileAccess.h"
#include <stddef.h>

DECOMP_SIZE_ASSERT(SBUI, 0x17f8)
DECOMP_STATIC_ASSERT(offsetof(SBUI, m_tooltip) == 0x1758)
DECOMP_STATIC_ASSERT(offsetof(SBUI, m_176c) == 0x176c)

// GLOBAL: GAME 0x0067bbd8
extern const unsigned g_unk0x0067bbd8 = 0xffffffff;

// FUNCTION: GAME 0x00512310
void RHGame::FUN_00512310()
{
    FUN_0050e800();
    SBUI *ui = &m_68;
    do
    {
        RHMenuScreenView screen(0, 0, true, true, ui);
        RHMenuIngame menu(&screen, false);
        menu.FUN_0052d750();
        menu.FUN_00544b80(true, true);
        if (!menu.FUN_0052dfd0())
        {
            ((RHEngine *)m_18)->FUN_004c02d0();
            (*(RHGameInputTranslator **)((char *)this + 0x24))->ReflectActiveKeyConfig();
            RHMenuLoadSaveResult *result = menu.FUN_0052dce0();
            *(RHMenuLoadSaveResult *)((char *)this + 0x3550) = *result;
            int choice = *(volatile int *)((char *)this + 0x3550);
            if (choice == 8)
            {
                RHGameMission *mission = *(RHGameMission **)((char *)g_unk0x6c07fc + 0x178);
                Serialize(*(unsigned long *)((char *)mission->m_profile), *(RHSaveGame **)((char *)this + 0x3554), true);
                *(int *)((char *)this + 0x3550) = 0;
            }
            else if (choice == 6 && g_unk0x006c06a4)
            {
                g_unk0x006c06a4->FUN_005e05e0();
                delete g_unk0x006c06a4;
            }
            break;
        }
        float height = *(float *)(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0() + 0x58);
        float width = *(float *)(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0() + 0x54);
        FUN_0050a670((int)width, (int)height);
        FUN_0050e860();
        ((RHEngine *)m_18)->FUN_004c8380();
        ui->FUN_006189e0(0);
    } while (true);
    char *tooltip = (char *)ui->m_tooltip;
    SBGeoPoint2D *position = tooltip ? (SBGeoPoint2D *)(tooltip + 0x80) : &ui->m_176c;
    RHUnk00546050()->RHUnk005460c0(RHUnk00549120(1, *position));
    FUN_0050e7b0();
}

// FUNCTION: GAME 0x0060d9f0
RHGameRenderer0060da10::RHGameRenderer0060da10()
{
}
// FUNCTION: GAME 0x0060da10
RHGameRenderer0060da10::~RHGameRenderer0060da10()
{
}
RHGameRenderer0060dab0::RHGameRenderer0060dab0() {}
RHGameRenderer0060dab0::~RHGameRenderer0060dab0() {}

#include "RHMobileUnk00607da0.h"

// FUNCTION: GAME 0x0060d290
void RHGameWidgetLifetimeBase::FUN_0060d290(const SBGeoPoint2D &position)
{
    SBGeoVector2D offset((const SBGeoVector2D &)position);
    SBGeoBoundingBox2D &box = *(SBGeoBoundingBox2D *)((char *)this + 0x30);
    SBGeoVector2D origin(box.m_p0);
    ((RHMobileUnk00607da0 *)&box)->FUN_00607da0(*(RHMobileUnk00607da0 *)&(box - origin).FUN_006090d0(offset));
}

namespace std
{
    template<> void _Construct(RHUnk00514e10::Value *destination, const RHUnk00514e10::Value &value)
    {
        new ((void *)destination) RHUnk00514e10::Value(value);
    }
}

// Parked: 80.39%; target keeps the clamped count in EDI and recomputes total-visible
// for both range ends; VC6 here keeps it in EAX (param-reuse moves it to EDI but CSEs).
// STUB: GAME 0x0044f8d0
void RHMenuShortMissionBlazons::FUN_0044f8d0(unsigned long value)
{
    unsigned level = g_unk0x6c07fc->Get(3);
    unsigned visible = *(unsigned short *)((char *)*(void **)m_mission + 0x6a);
    unsigned total = m_count;
    if (level > total)
        level = total;
    if (level + visible <= total)
    {
        unsigned count = value;
        if (count > visible)
            count = visible;
        m_18 = count;
        if (count != 0)
        {
            RHGameLifetime0044fe90 *entries = m_widgets;
            m_14 = true;
            m_10 = 50;
            RHGameLifetime0044fe90 *last = entries + (total - visible + count);
            for (RHGameLifetime0044fe90 *entry = entries + (total - visible); entry != last; ++entry)
                FUN_0044f750(*entry);
        }
    }
}

void RHGameSaveCalls::FUN_0056ecc0() {}

void RHGameSyncCalls::FUN_00513520(RHUnk00549250 &) {}
void RHGameSyncCalls::FUN_005134c0(RHUnk00549250 &) {}
bool RHGameEngineCalls::FUN_004c7cd0() { return false; }
bool RHGameEngineCalls::FUN_004c7cf0() { return false; }
// FUNCTION: GAME 0x004936e0
bool RHGameActorView::FUN_004936e0()
{
    return *(bool *)((char *)*(void **)((char *)this + 0x4ec) + 0xca9);
}
void SBThreadedInput::FUN_005f4900(char) {}
void RHGamePortraitCalls::FUN_005d6690() {}

// LIBRARY: GAME 0x00642a00
// __chkstk
