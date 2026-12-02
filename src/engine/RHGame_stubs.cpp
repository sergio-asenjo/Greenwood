#include "SBNullstr.h"
#include "RHGame_calls.h"
#include "RHEngine.h"
#include "RHSaveGame.h"
#include "RHWidgetPortraitClass.h"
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
#include "RHUnk005db7e0.h"

// TEMPLATE: GAME 0x0059fba0 FOLDED
// ??0?$RHPortraitVector@PAVRHUnk005d92c0Sub@@@@QAE@ABV?$allocator@PAVRHUnk005d92c0Sub@@@std@@@Z
template<> RHPortraitVector<RHUnk005d92c0Sub *>::RHPortraitVector(const std::allocator<RHUnk005d92c0Sub *> &allocator)
    : std::vector<RHUnk005d92c0Sub *>(allocator)
{
}

// TEMPLATE: GAME 0x0059fba0 FOLDED
// ??0?$RHPortraitVector@URHPortraitQuickEntry@@@@QAE@ABV?$allocator@URHPortraitQuickEntry@@@std@@@Z
template<> RHPortraitVector<RHPortraitQuickEntry>::RHPortraitVector(const std::allocator<RHPortraitQuickEntry> &allocator)
    : std::vector<RHPortraitQuickEntry>(allocator)
{
}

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
            m_operation = *result;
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
        ChangeResolution((unsigned short)width, (unsigned short)height);
        FUN_0050e860();
        ((RHEngine *)m_18)->Draw();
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

void RHGameSaveCalls::FUN_0056ecc0()
{
    ((RHSaveGame *)this)->SynchronizeWithFile();
}

void RHGameSyncCalls::FUN_00513520(RHUnk00549250 &) {}
void RHGameSyncCalls::FUN_005134c0(RHUnk00549250 &) {}
bool RHGameEngineCalls::FUN_004c7cd0()
{
    return ((RHEngine *)this)->FUN_004c7cd0();
}
bool RHGameEngineCalls::FUN_004c7cf0()
{
    return ((RHEngine *)this)->FUN_004c7cf0();
}
// FUNCTION: GAME 0x004936e0
bool RHGameActorView::FUN_004936e0()
{
    return *(bool *)((char *)*(void **)((char *)this + 0x4ec) + 0xca9);
}
void SBThreadedInput::FUN_005f4900(char enabled)
{
    SetMouseEnabled(enabled != 0);
}
void RHGamePortraitCalls::FUN_005d6690()
{
    ((RHWidgetPortrait *)this)->Method005d6690();
}

// LIBRARY: GAME 0x00642a00
// __chkstk
