#include "SBWideStringConstructor.h"
#include "SBNarrowStringConstructor.h"
#include "RHMobileUnk00607da0.h"
#include "SBGeoVector2D.h"
#include "RHGamePad.h"
#include <windows.h>
#undef SendMessage
#include "RHGame_calls.h"
#include "RHMenuCampaignMapClass.h"
#include "SBThreadedInput.h"
#include "SBDrawManager.h"
#include "../ui/RHWidgetPortraitClass.h"
#include "../ui/RHPortraitBar.h"
class RHUnk00493a80
{
public:
    int FUN_00493a80();
};

class SBGeoPoint2D;
struct RHGameWidgetInput;

struct RHGameWidgetEvent
{
    int type;
    void *widget;
    unsigned value;
    void *next;
};

struct RHGameWidgetView
{
    undefined m_00[4];
    char m_04;
    char m_05;
    char m_06;
    undefined m_07[0x4c - 7];
    RHGameWidgetEvent m_event;
    undefined m_5c[0x7c - 0x5c];
    int m_7c;
    undefined m_80[0x4c];
    char m_cc;
};

class RHUnk005165f0 : public RHGameWidgetView
{
public:
    void FUN_005169f0(char selected);
    RHGameWidgetEvent *FUN_005167b0(const RHGameWidgetInput &input);
};

class RHGameWidgetSelectCalls
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20();
    virtual void v21(int value);
};

#include "RHSoundInstance.h"

#include "RHSoundCore.h"
#include "RHUnk00408f50.h"
#include "RHTitbitsCore.h"
extern RHTitbits *g_unk0x6c10e8;
extern char g_unk0x006c0685;
void FUN_00419640();
#include <vector>
#include <algorithm>
#include <memory.h>

DECOMP_SIZE_ASSERT(RHGame, 0x357c)
DECOMP_SIZE_ASSERT(RHGameMissionProfile, 0x6c)
DECOMP_SIZE_ASSERT(RHGameMission, 0x0c)
DECOMP_SIZE_ASSERT(RHGameCampaignView, 0x184)
DECOMP_SIZE_ASSERT(RHWidgetBlazonBar, 0xb4)
DECOMP_SIZE_ASSERT(RHSaveGame::Header, 0x0c)
DECOMP_SIZE_ASSERT(std::vector<RHSaveGame *>, 0x10)
DECOMP_SIZE_ASSERT(RHMapDescription::Entry, 0x48)
DECOMP_SIZE_ASSERT(SBPictureSixteen, 0x38)

// GLOBAL: GAME 0x006c12b6
unsigned char g_unk0x006c12b6;

#define RHGAME_ACCESS(member, line) \
    if (file.Access(&member, 1) < 0) \
    { \
        SBString *error = file.GetError(); \
        SBAssert(0, "P:\\Robin Hood\\RHgame.cpp", line, "Serialize failed reason is %s", error->m_chars ? error->m_chars : ""); \
        return false; \
    }

#include "RHElementActorPC.h"
#include "RHGameInputTranslator.h"
#include "../ui/RHMissionResultMenu.h"
#include "../script/RHSpriteScriptor.h"
#include "RHConsole.h"
#include "SCQuad.h"
#include "SBSimpleVirtualMachineCore.h"

// FUNCTION: GAME 0x00512580
void RHGame::ReceiveMessage(const RHMessage &received)
{
    RHMessage &message = const_cast<RHMessage &>(received);
    switch (message.m_type)
    {
    case 2:
        switch (static_cast<RHUnk00549250 &>(message).m_0c)
        {
        case 41: FUN_00512be0(&message); break;
        case 42: FUN_00512c90(&message); break;
        case 8: FUN_00513360(&message); break;
        case 11: FUN_00513ae0(&message); break;
        case 12: FUN_00513ac0(&message); break;
        case 30: FUN_00513d10(&message); break;
        case 31: FUN_00513d30(&message); break;
        case 26: FUN_00513d70(&message); break;
        case 27: FUN_00513da0(&message); break;
        case 13:
        case 15: FUN_00513520(&message); break;
        case 14:
        case 16: FUN_00513620(&message); break;
        case 18: FUN_005134c0(&message); break;
        case 9: FUN_00513110(&message); break;
        case 22:
        case 25: Process_MSG_SELECT_ACTION(&message); break;
        case 24: Process_MSG_FOCUS_ACTION(&message); break;
        case 5: FUN_005130c0(&message); break;
        case 6: FUN_00513150(&message); break;
        case 7: FUN_005131d0(&message); break;
        case 1: FUN_00513210(&message); break;
        case 2: FUN_00513490(&message); break;
        case 3:
        case 4: FUN_00513390(&message); break;
        case 37:
            if (!message.m_value)
                m_61 = 1;
            else
                m_62 = 1;
            break;
        }
        break;
    case 0:
        switch (static_cast<RHUnk5490f0 &>(message).m_unk0c)
        {
        case 38: FUN_00513090(&message); break;
        case 36: FUN_005138b0(&message); break;
        case 37: FUN_005139b0(&message); break;
        case 35: FUN_00513670(&message); break;
        case 40: FUN_00513070(&message); break;
        case 39: Process_MSG_SWITCH_MASKED_DISPLAY(&message); break;
        case 9: FUN_005139e0(&message); break;
        case 10: FUN_00513a20(&message); break;
        case 11: FUN_00512cb0(&message); break;
        case 12: Process_MSG_QUICK_LOAD(&message); break;
        case 33: FUN_00513b00(&message); break;
        case 34: FUN_00513d00(&message); break;
        case 29: FUN_00513df0(&message); break;
        case 46: FUN_00513a60(&message); break;
        case 7: m_5f = 1; break;
        case 8: m_60 = 1; break;
        case 28:
            m_0c->SetMouseEnabled(false);
            m_1970.SetVisible(false);
            if (!m_5a)
                m_3424.SetVisible(false);
            break;
        case 41:
        {
            RHCampaign *campaign = (RHCampaign *)g_unk0x6c07fc;
            FUN_00514670();
            if (m_57)
            {
                RHUnk00546050()->RHUnk005460c0(RHUnk00549250(18, 0));
                FUN_005145b0();
                UpdateBlazons(0, 0, 0, false);
                DisplayCampaignMap();
            }
            else
            {
                campaign->FUN_004560d0(0);
                campaign->FUN_00456a70();
                m_operation.m_choice = 4;
            }
            break;
        }
        case 44: DisplayCampaignMap(); break;
        }
        break;
    }
}

void RHGame::Process_MSG_SELECT_ACTION(RHMessage *) {}
void RHGame::Process_MSG_FOCUS_ACTION(RHMessage *) {}
void RHGame::Process_MSG_SWITCH_MASKED_DISPLAY(RHMessage *) {}

// STUB: GAME 0x0050a020
RHGame::~RHGame()
{
    if (!m_5a)
        ((RHCampaign *)g_unk0x6c07fc)->FUN_004559f0();
    if (m_resultMenu)
    {
        m_68.FUN_00619ad0(m_resultMenu);
        delete m_resultMenu;
    }
    RHUnk00546050()->Unsubscribe(this);
    if (m_18)
    {
        m_1c->FUN_005a79f0(true);
        m_18->TurnPathFinderOff();
        m_18->Destroy();
        delete m_18;
        delete m_20;
        delete m_24;
    }
    delete m_196c;
    m_10->m_48 = 0;
    m_10->m_4c = 0;
    {
        RHMessenger *messenger = RHUnk00546050();
        if (messenger)
            messenger->FUN_00545ed0(1);
    }
    delete RHConsole::GetInstance();
    delete RHSpriteScriptor::GetInstance();
}

// SYNTHETIC: GAME 0x0050a440
// ??_GRHGame@@UAEPAXI@Z

class RHGameWidgetVisibilityCalls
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
    virtual void V38(void *widget) = 0;
    virtual void V3c(void *widget) = 0;
};

// FUNCTION: GAME 0x00453b70
void RHGameCampaignView::FUN_00453b70(RHGameMission *mission)
{
    std::vector<RHGameMission *> &missions = *(std::vector<RHGameMission *> *)((char *)this + 0x154);
    for (std::vector<RHGameMission *>::iterator it = missions.begin(); it != missions.end(); ++it)
    {
        if (*it == mission)
        {
            mission->m_04 = 0;
            missions.erase(it);
            return;
        }
    }
}

// FUNCTION: GAME 0x00456190
int RHGameCampaignView::FUN_00456190(RHGameMission *mission)
{
    int cost = (int)mission->m_profile->m_68 - (int)mission->m_profile->m_6a;
    if (*(int *)((char *)this + 0xa0) < cost &&
        FUN_00456270() >= *(unsigned short *)((char *)mission->m_profile + 0x70))
        return 1;
    return 0;
}

// FUNCTION: GAME 0x004561d0
int RHGameCampaignView::FUN_004561d0(RHGameMission *mission)
{
    RHGameMission **first = *(RHGameMission ***)((char *)this + 0x168);
    RHGameMission **last = *(RHGameMission ***)((char *)this + 0x16c);
    if (first && last - first != 0 &&
        ((int)mission->m_04 + 1 < *(unsigned short *)((char *)mission->m_profile + 0x4c) || mission->m_profile->m_34 == 5))
    {
        int cost = (int)mission->m_profile->m_68 - (int)mission->m_profile->m_6a;
        if (*(int *)((char *)this + 0xa0) < cost)
            return 1;
    }
    return 0;
}

// FUNCTION: GAME 0x00456230
int RHGameCampaignView::FUN_00456230(RHGameMission *mission)
{
    if ((int)mission->m_06 <= *(int *)((char *)this + 0x98))
    {
        int cost = (int)mission->m_profile->m_68 - (int)mission->m_profile->m_6a;
        if (*(int *)((char *)this + 0xa0) < cost)
            return 1;
    }
    return 0;
}

// FUNCTION: GAME 0x00456540
void RHGameCampaignView::FUN_00456540(bool flag, RHGameMission *mission)
{
    if (!mission)
        mission = m_178;
    if (flag)
    {
        FUN_00456e40(*((char *)mission->m_profile + 0x60));
        mission->m_08 = 1;
    }
    else
    {
        FUN_00456e40(*((char *)mission->m_profile + 0x61));
        mission->m_08 = 2;
        if (mission == m_180)
            ((RHScriptBatchCalls *)this)->Unk004520e0(3, 0);
    }
    if (mission == m_180 && mission->m_profile->m_34 == 5)
    {
        *(unsigned *)((char *)this + 0x1ac) = *(unsigned *)mission->m_profile;
        *(unsigned *)((char *)this + 0x1a8) = mission->m_08;
    }
}

// TEMPLATE: GAME 0x00509430
// ?_Ucopy@?$vector@VRHUnk005069a0@@V?$allocator@VRHUnk005069a0@@@std@@@std@@IAEPAVRHUnk005069a0@@PBV3@0PAV3@@Z

// TEMPLATE: GAME 0x00509470
// ?_Ufill@?$vector@VRHUnk005069a0@@V?$allocator@VRHUnk005069a0@@@std@@@std@@IAEXPAVRHUnk005069a0@@IABV3@@Z

// TEMPLATE: GAME 0x00509b30
// ?fill@std@@YAXPAVRHUnk005069a0@@0ABV2@@Z

// TEMPLATE: GAME 0x00509b60
// ?copy_backward@std@@YAPAVRHUnk005069a0@@PAV2@00@Z

// TEMPLATE: GAME 0x00509ba0 FOLDED
// ?_Construct@std@@YAXPAU?$pair@$$CBKPAURHsoundGroup@@@1@ABU21@@Z

// TEMPLATE: GAME 0x00509bc0
// ?_Construct@std@@YAXPAVRHUnk005069a0@@ABV2@@Z

#include "RHFrameDictionary.h"

#include "RHPortraitRootList.h"

// FUNCTION: GAME 0x00509c10
void *RHUnk005069a0::FUN_00509c10(unsigned flags)
{
    this->RHUnk005069a0::~RHUnk005069a0();
    if (flags & 1)
        operator delete(this);
    return this;
}

// SYNTHETIC: GAME 0x0050e770
// RHPortraitRootList::`scalar deleting destructor'

void RHGameTailEmit(void *object, unsigned flags)
{
    ((RHUnk005069a0 *)object)->FUN_00509c10(flags);
}

// FUNCTION: GAME 0x0050e530
void *RHPortraitRootLifetime::FUN_0050e530()
{
    return &m_bounds;
}

void *RHPortraitRootLifetime::FUN_0050e530B()
{
    return &m_bounds;
}

// Parked: 81.40%; cursor load folding, loop scheduling, and register-save placement differ.
// STUB: GAME 0x0050e540
int RHPortraitRootLifetime::FUN_0050e540(void *value)
{
    RHUnk0050e540 &excluded = *(RHUnk0050e540 *)this;
    int count = excluded.m_count;
    excluded.m_value = value;
    excluded.m_searching = true;
    excluded.m_current = excluded.m_head->next;
    int index;
    for (index = 0; index < count; ++index, excluded.m_current = excluded.m_current->next) {
        if (excluded.m_current->value == excluded.m_value)
            break;
    }
    if (index < count) {
        excluded.m_result = index;
        excluded.m_index = index;
        excluded.m_dirty = false;
    }
    else {
        excluded.m_result = -1;
        excluded.m_dirty = true;
    }
    return excluded.m_result != -1;
}

// FUNCTION: GAME 0x0050e5c0
char RHPortraitRootLifetime::FUN_0050e5c0()
{
    return *(char *)&m_enabled;
}

// FUNCTION: GAME 0x0050e5d0
void RHPortraitRootLifetime::FUN_0050e5d0(char value)
{
    *(char *)&m_enabled = value;
}

// FUNCTION: GAME 0x0050e5e0
char RHPortraitRootLifetime::FUN_0050e5e0()
{
    return *(char *)&m_tooltipEnabled;
}

// FUNCTION: GAME 0x0050e660
void *RHUnk0051d790::FUN_0050e660(unsigned flags)
{
    this->RHUnk0051d790::~RHUnk0051d790();
    if (flags & 1)
        operator delete(this);
    return this;
}

// SYNTHETIC: GAME 0x0050e680
// ??0RHPortraitRootList@@QAE@XZ

// SYNTHETIC: GAME 0x0050e6c0
// ??0RHGameLifetime0050e6c0@@QAE@XZ

// SYNTHETIC: GAME 0x0050e710
// ??1RHGameLifetime0050e6c0@@UAE@XZ

// FUNCTION: GAME 0x0050e790
void *RHGameLifetime0050e6c0::FUN_0050e790(unsigned flags)
{
    this->RHGameLifetime0050e6c0::~RHGameLifetime0050e6c0();
    if (flags & 1)
        operator delete(this);
    return this;
}

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

// FUNCTION: GAME 0x0050e7b0
void RHGame::FUN_0050e7b0()
{
    if (!m_3560)
        m_3560 = GetTickCount();
}

// FUNCTION: GAME 0x0050e7d0
unsigned long RHGame::GetCurrentPlayingTime()
{
    unsigned long elapsed = g_unk0x6c07fc->Get(6);
    if (m_3560)
        elapsed += GetTickCount() - m_3560;
    return elapsed;
}

// FUNCTION: GAME 0x0050e800
void RHGame::FUN_0050e800()
{
    if (m_3560)
    {
        RHUnk00450b60 *campaign = (RHUnk00450b60 *)g_unk0x6c07fc;
        campaign->Unk(6, (GetTickCount() - m_3560) / 1000);
        m_3560 = 0;
    }
}

// FUNCTION: GAME 0x0050e850
void RHGame::FUN_0050e850()
{
    m_54 = 1;
}

// FUNCTION: GAME 0x0050e860
void RHGame::FUN_0050e860()
{
    if (m_3578)
    {
        ((RHGameMenuCalls *)m_3578)->FUN_00544b30();
        m_56 = 1;
    }
}

// FUNCTION: GAME 0x0050e880
void RHGame::DisplayCampaignMap()
{
    m_54 = 1;
    m_55 = 1;
    bool keep;
    do
    {
        RHMenuScreenView screen(0, 0, true, true, &m_68);
        RHMenuCampaignMap map(0, &screen);
        m_3578 = &map;
        m_56 = 0;
        screen.FUN_0053be40(7);
        map.Create();
        map.FUN_00544b80(true, true);
        if (!m_56 || m_operation.m_choice)
        {
            if (!((RHCampaign *)g_unk0x6c07fc)->m_100)
                m_operation.m_choice = 6;
            keep = screen.FUN_0053cd20();
            break;
        }
    } while (true);
    FUN_0050eb80(true);
    RHGameLifetime00516c50 *blinking = &m_22b0;
    blinking->SetWidgetEnabled(false);
    RHGameLifetime00516430 *button = &m_21e4;
    button->SetWidgetEnabled(true);
    UpdateInformationBars();
    FUN_00514670();
    m_54 = 0;
    m_3578 = 0;
    m_56 = 0;
    if (!keep)
        m_55 = 0;
}

class RHGameToggleWidget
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
    virtual void V48() = 0;
    virtual void V4c() = 0;
    virtual void V50() = 0;
    virtual void V54(char visible) = 0; // vtable+0x54
    char m_04; // 0x04
};

class RHGameToggleFrame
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
    virtual void V2c(const RHMapBox &box) = 0;
    virtual void V30() = 0;
    virtual void V34() = 0;
    virtual void V38(RHGameToggleWidget *widget) = 0; // vtable+0x38
    virtual void V3c(RHGameToggleWidget *widget) = 0; // vtable+0x3c
};

#include "../ui/RHMissionResultMenu.h"
#include "SBUIBase.h"

// FUNCTION: GAME 0x0050ea80
void RHGame::FUN_0050ea80(const std::wstring &text, int message, char mission)
{
    if (!m_resultMenu || !m_resultMenu->m_c8)
    {
        if (!m_resultMenu)
        {
            m_resultMenu = new RHUnk00536360;
            m_resultMenu->FUN_00536140();
            m_resultMenu->FUN_0061a350(0);
            m_68.FUN_00619800(m_resultMenu);
        }
        RHGameWidgetLifetimeBase *source = &m_27d0;
        if (!mission)
            source = &m_28bc;
        RHUnk00536360 *menu = m_resultMenu;
        menu->m_c0 = mission;
        menu->m_c4 = source;
        m_resultMenu->FUN_00536360(text);
        m_resultMenu->FUN_005364f0(message);
        m_resultMenu->FUN_00536380(1);
        m_resultMenu->FUN_0050e5d0(1);
    }
}

// FUNCTION: GAME 0x0050eb80
void RHGame::FUN_0050eb80(bool value)
{
    m_3559 = value;
    if (!value || !m_355a)
        ((RHGameToggleWidget *)((char *)this + 0x28bc))->V54(value);
    if (((RHGameToggleWidget *)((char *)this + 0x28bc))->m_04)
        ((RHGameToggleFrame *)((char *)this + 0x1970))->V3c((RHGameToggleWidget *)((char *)this + 0x28bc));
    else
        ((RHGameToggleFrame *)((char *)this + 0x1970))->V38((RHGameToggleWidget *)((char *)this + 0x28bc));
}

// FUNCTION: GAME 0x0050ebe0
void RHGame::FUN_0050ebe0(char value)
{
    m_355b = value;
    if (value)
        ((RHGameToggleWidget *)((char *)this + 0x28bc))->V54(0);
    else
        ((RHGameToggleWidget *)((char *)this + 0x28bc))->V54(m_3559);
    if (((RHGameToggleWidget *)((char *)this + 0x28bc))->m_04)
        ((RHGameToggleFrame *)((char *)this + 0x1970))->V3c((RHGameToggleWidget *)((char *)this + 0x28bc));
    else
        ((RHGameToggleFrame *)((char *)this + 0x1970))->V38((RHGameToggleWidget *)((char *)this + 0x28bc));
}

// FUNCTION: GAME 0x0050ec40
void RHGame::FUN_0050ec40(char value)
{
    m_355a = value;
    if (value)
        ((RHGameToggleWidget *)((char *)this + 0x27d0))->V54(0);
    else
        ((RHGameToggleWidget *)((char *)this + 0x27d0))->V54(m_3558);
    if (((RHGameToggleWidget *)((char *)this + 0x27d0))->m_04)
        ((RHGameToggleFrame *)((char *)this + 0x1970))->V3c((RHGameToggleWidget *)((char *)this + 0x27d0));
    else
        ((RHGameToggleFrame *)((char *)this + 0x1970))->V38((RHGameToggleWidget *)((char *)this + 0x27d0));
}

// FUNCTION: GAME 0x0050eca0
void RHGame::FUN_0050eca0(char value)
{
    m_3558 = value;
    if (!value || !m_355a)
    {
        ((RHGameToggleWidget *)((char *)this + 0x27d0))->V54(value);
        ((RHGameToggleWidget *)((char *)this + 0x27d0))->V54(value);
    }
    if (((RHGameToggleWidget *)((char *)this + 0x27d0))->m_04)
        ((RHGameToggleFrame *)((char *)this + 0x1970))->V3c((RHGameToggleWidget *)((char *)this + 0x27d0));
    else
        ((RHGameToggleFrame *)((char *)this + 0x1970))->V38((RHGameToggleWidget *)((char *)this + 0x27d0));
}

// FUNCTION: GAME 0x0050ed10
void RHGame::FUN_0050ed10(bool value)
{
    m_57 = value;
    FUN_0050eca0(value);
    FUN_0050eb80(value);
    FUN_00514c50();
    UpdateInformationBars();
}

#include "RHUnk005db7e0.h"
#include "RHMission.h"
#include "RHMissionProfile.h"
#include "RHPlayerProfile.h"
#include "RHUIMouse.h"
#include "RHMouseMessage.h"
#include "SBPictureTargaCore.h"
#include "RHMenuDebriefing.h"
#include "RHUnk005e05e0.h"
#include "RHPortraitUnk005d3880.h"

extern unsigned char g_launcherQuitRequested;
extern bool g_unk0x006c0692;
extern bool g_unk0x006c0699;
extern bool g_unk0x006c069a;
extern char g_unk0x6c0691;
void FUN_005e1380();
void FUN_005e1400();

// FUNCTION: GAME 0x0050ed40
void RHGame::UpdateInformationBars()
{
    RHMission *mission = reinterpret_cast<RHCampaign *>(g_unk0x6c07fc)->m_178;

    if (m_29ac)
    {
        m_68.FUN_00619ad0(m_29ac);
        delete m_29ac;
        m_29ac = 0;
    }
    if (m_29b0)
    {
        m_68.FUN_00619ad0(m_29b0);
        delete m_29b0;
        m_29b0 = 0;
    }
    if (m_57 == 1 && m_5a == 1 || (char)mission->FUN_0054cc20())
    {
        m_29b0 = new RHWidgetBlazonBar;
        m_29b0->FUN_005cc680(SBGeoBoundingBox2D(0.0f, 0.0f, m_10->FUN_005e56c0(0), 150.0f));
        m_29b0->FUN_005cc900(0);
        m_68.FUN_00619800((SBUIWindowView *)m_29b0);
    }
    else if (m_5a && ((RHGameCampaignView *)g_unk0x6c07fc)->m_17c &&
             ((RHGameCampaignView *)g_unk0x6c07fc)->m_17c->m_profile->m_34 != 5)
    {
        m_29ac = new RHUnk005db7e0;
        m_29ac->FUN_005db920((RHMission *)((RHGameCampaignView *)g_unk0x6c07fc)->m_17c);
        m_68.FUN_00619800((SBUIWindowView *)m_29ac);
    }

    RHPlayerProfileManager &profiles = RHPlayerProfileManagerStorage::mInstance;
    float height = reinterpret_cast<RHPlayerProfile *>(profiles.FUN_0055dbb0())->m_graphics.m_point.Y();
    float width = reinterpret_cast<RHPlayerProfile *>(profiles.FUN_0055dbb0())->m_graphics.m_point.X();
    ChangeResolution((unsigned short)width, (unsigned short)height);
}

// FUNCTION: GAME 0x0050a670
bool RHGame::ChangeResolution(unsigned short width, unsigned short height)
{
    RHMapBox bounds;
    SBGeoVector2D offset;
    m_04 = width;
    m_06 = height;
    m_68.FUN_00619c20(0);

    m_1970.FUN_0061ad20(RHMapBox(SBGeoPoint2D(0, height - 80),
        SBGeoPoint2D(0, height - 80).Unk005fc190(SBGeoVector2D(width, 80))));
    m_1a10.FUN_0061ad20(RHMapBox(SBGeoPoint2D(0, m_06 - 80), SBGeoPoint2D(m_04, m_06)));
    {
        SBGeoVector2D frameOrigin(*static_cast<SBGeoPoint2D *>(m_1970.FUN_0050e530()));
        offset = frameOrigin;
    }
    m_1c48.SetWidgetPosition(SBGeoPoint2D(10, 0).Unk005fc190(offset));
    m_1d14.SetWidgetPosition(SBGeoPoint2D(width - 40, 0).Unk005fc190(offset));
    m_1ab0.SetWidgetBounds(RHMapBox(SBGeoPoint2D(width - 26, 0), SBGeoPoint2D(width - 26, 0)));
    m_1b7c.SetWidgetBounds(RHMapBox(SBGeoPoint2D(width - 26, 46), SBGeoPoint2D(width - 26, 46)));
    m_2118.SetWidgetBounds(RHMapBox(SBGeoPoint2D(width - 100, 0), SBGeoPoint2D(width - 100, 0)));
    m_21e4.SetWidgetBounds(RHMapBox(SBGeoPoint2D(width - 100, 0), SBGeoPoint2D(width - 100, 0)));
    m_22b0.SetWidgetBounds(RHMapBox(SBGeoPoint2D(width - 100, 0), SBGeoPoint2D(width - 100, 0)));
    m_23a4.SetWidgetBounds(RHMapBox(SBGeoPoint2D(width - 29, -15), SBGeoPoint2D(width - 29, -15)).FUN_006090d0(offset));
    m_204c.SetWidgetBounds(RHMapBox(SBGeoPoint2D(width - 60, 13), SBGeoPoint2D(width - 60, 13)).FUN_006090d0(offset));
    m_1f7c.SetWidgetBounds(RHMapBox(SBGeoPoint2D(0, 33), SBGeoPoint2D(0, 33)).FUN_006090d0(offset));
    m_1eac.SetWidgetBounds(RHMapBox(SBGeoPoint2D(1, -27), SBGeoPoint2D(1, -27)).FUN_006090d0(offset));
    m_24a0.SetWidgetPosition(SBGeoPoint2D(0, 0));
    m_256c.SetWidgetPosition(SBGeoPoint2D(0, height - 165));
    m_2638.SetWidgetPosition(SBGeoPoint2D(width - 320, height - 165));
    m_2704.SetWidgetPosition(SBGeoPoint2D(320, height - 110));
    if (m_29b0)
        m_29b0->FUN_0061ad20(RHMapBox(0, 0, m_10->FUN_005e56c0(0), 150));
    if (m_29ac)
        m_29ac->FUN_0061ad20(RHMapBox(40, 2, width - 40, 2));
    if (m_5a)
    {
        bounds.FUN_00607da0(m_1de0.m_30);
        m_1de0.SetWidgetPosition(SBGeoPoint2D((width - bounds.Width()) * 0.5f, height - bounds.Height() - 10));
    }
    else
        m_3424.FUN_0061ad20(RHMapBox(SBGeoPoint2D(width - 83, 38), SBGeoPoint2D(width - 83, 38)));
    m_27d0.SetWidgetBounds(RHMapBox(SBGeoPoint2D(width - 45, 185 - height), SBGeoPoint2D(width - 45, 185 - height)).FUN_006090d0(offset));
    m_28bc.SetWidgetBounds(RHMapBox(SBGeoPoint2D(width - 45, 230 - height), SBGeoPoint2D(width - 45, 230 - height)).FUN_006090d0(offset));
    switch (width)
    {
    case 640: m_2704.m_04 = false; break;
    case 800: m_2704.SetWidgetResource(50); m_2704.m_04 = true; break;
    case 1024: m_2704.SetWidgetResource(51); m_2704.m_04 = true; break;
    }
    m_196c->Resize();
    GenerateDeadZoneForMouseInput();
    if (m_resultMenu)
    {
        m_68.FUN_00619ad0(m_resultMenu);
        delete m_resultMenu;
        m_resultMenu = 0;
    }
    return true;
}

// FUNCTION: GAME 0x0050ef90
void *RHUnk005db7e0::FUN_0050ef90(unsigned flags)
{
    this->RHUnk005db7e0::~RHUnk005db7e0();
    if (flags & 1)
        operator delete(this);
    return this;
}

#include "RHPortraitBar.h"
#include "RHEngineWidenedCalls.h"

// FUNCTION: GAME 0x0050efd0
void RHEngineWidenedCalls::FUN_0050efd0(void *portrait)
{
    (*(RHPortraitBar **)((char *)this + 0x196c))->RemovePortrait((RHWidgetPortrait *)portrait);
}

// FUNCTION: GAME 0x0050eff0
void RHGame::FUN_0050eff0()
{
    (*(RHPortraitBar **)((char *)this + 0x196c))->RemoveAllPortraits();
}

// FUNCTION: GAME 0x0050f010
void RHGame::FUN_0050f010()
{
    m_196c->FUN_0055eda0();
    if (m_5a)
    {
        RHCampaign *campaign = reinterpret_cast<RHCampaign *>(g_unk0x6c07fc);
        unsigned count = m_196c->FUN_0055e880();
        if (count > 5)
        {
            m_1970.FUN_0061aa30(&m_1f7c);
            m_1970.FUN_0061aa30(&m_1eac);
            m_1c48.SetWidgetEnabled(true);
            m_1d14.SetWidgetEnabled(true);
        }
        else
        {
            m_1970.FUN_0061ab10(&m_1f7c);
            m_1970.FUN_0061ab10(&m_1eac);
            m_1c48.SetWidgetEnabled(false);
            m_1d14.SetWidgetEnabled(false);
        }
        RHMission *mission = campaign->m_17c;
        if (mission)
            m_21e4.SetWidgetEnabled(
                count != 0 &&
                (count <= mission->m_profile->m_72 || m_57 == 1) &&
                !FUN_00514970());
        if (count)
            m_1970.FUN_0061aa30(&m_1de0);
        else
            m_1970.FUN_0061ab10(&m_1de0);
    }
}

// FUNCTION: GAME 0x0050f140
RHGamePortraitCalls *RHGameSyncCalls::FUN_0050f140(void *actor)
{
    return (RHGamePortraitCalls *)(*(RHPortraitBar **)((char *)this + 0x196c))->FUN_0055e7e0(actor);
}

// FUNCTION: GAME 0x0050f160
int RHGameSyncCalls::FUN_0050f160(unsigned short index)
{
    if (index < (*(RHPortraitBar **)((char *)this + 0x196c))->FUN_0055e880())
    {
        RHPortraitBar *bar = *(RHPortraitBar **)((char *)this + 0x196c);
        return *(int *)((char *)bar->portraits[index] + 0xe1c);
    }
    return 0;
}

// FUNCTION: GAME 0x0050f1a0
void RHGame::FUN_0050f1a0(RHSaveGame *saveGame)
{
    RHGameSaveCalls *save = (RHGameSaveCalls *)saveGame;
    if (!save->FUN_0056e790() && !save->FUN_0056e7f0())
    {
        RHSaveGameManager *manager = reinterpret_cast<RHPlayerProfile *>(
            RHPlayerProfileManagerStorage::mInstance.FUN_0055dbb0());
        RHSaveGame *continued = manager->FUN_0056f730(FUN_005e23d0(246), RHSaveGameManager::sSaveGameFileContinue);
        if (continued != saveGame)
        {
            manager->FUN_0056f700(saveGame, continued, FUN_005e23d0(246));
            ((RHPlayerProfileManager *)g_unk0x006c0e48)->Save();
        }
    }
}

// FUNCTION: GAME 0x0050f2d0
bool RHGame::FUN_0050f2d0(bool loading)
{
    if (!m_5a)
    {
        RHSaveGameManager *profile = reinterpret_cast<RHPlayerProfile *>(
            RHPlayerProfileManagerStorage::mInstance.FUN_0055dbb0());
        RHGameMission *mission = ((RHGameCampaignView *)g_unk0x6c07fc)->m_178;
        RHSaveGame *saveGame;
        if (loading)
        {
            saveGame = profile->FUN_0056f730(FUN_005e23d0(247), RHSaveGameManager::sSaveGameFileRestart);
            m_18->FUN_004da2f0();
        }
        else
            saveGame = profile->FUN_0056fb70(RHSaveGameManager::sSaveGameFileRestart);
        return Serialize(**(unsigned long **)mission, saveGame, loading);
    }
    return true;
}

// FUNCTION: GAME 0x0050f3d0
bool RHGame::SerializeForSherwood()
{
    if (m_5a == 1)
    {
        RHSaveGameManager *profile = reinterpret_cast<RHPlayerProfile *>(
            RHPlayerProfileManagerStorage::mInstance.FUN_0055dbb0());
        RHGameMission *mission = ((RHGameCampaignView *)g_unk0x6c07fc)->m_178;
        RHSaveGame *saveGame = profile->FUN_0056f730(
            // STRING: GAME 0x006b0430
            L"Sherwood", RHSaveGameManager::sSaveGameFileSherwood);
        m_18->FUN_004da2f0();
        return Serialize(**(unsigned long **)mission, saveGame, true);
    }
    return true;
}

// FUNCTION: GAME 0x0050f510
void RHGame::DisplayLostLeicester()
{
    RHGameCampaignView *campaign = (RHGameCampaignView *)g_unk0x6c07fc;
    unsigned mission;
    std::wstring message;
    RHMapDescription description;
    char directory[260];
    GetCurrentDirectoryA(260, directory);
    SetCurrentDirectoryA(g_unk0x006c0580.m_e0.c_str());
    mission = *(unsigned *)((char *)campaign + 0x1ac);
    if (!description.FUN_0063cda0(mission))
        SBAssert(0, "P:\\Robin Hood\\RHgame.cpp", 1224,
                 "Warning: unable to load the resource description for the mission '%s'\n", &mission);
    SetCurrentDirectoryA(directory);
    unsigned resource = description.FUN_0063c9e0(mission)->m_2c.m_c;
    RHMapResources *resources = g_unk0x006c1840;
    if (!resources->FUN_00600fc0(resource) || !resources->FUN_006009e0(resource, 0, message))
    {
        typedef std::wstring &(std::wstring::*Assign)(const std::wstring &, unsigned, unsigned);
        Assign assign = &std::wstring::assign;
        (message.*assign)(FUN_005e23d0(259), 0, std::wstring::npos);
    }
    RHMenuScreenView dialog(0, 0, true, true, (char *)this + 0x68);
    FUN_00529e60((RHMapWindow *)&dialog, message, false, 0);
}

static inline unsigned short RHGameMouseEvents(const SBUI &ui)
{
    if (ui.m_tooltip)
        return ui.m_tooltip->m_events;
    return 0;
}

// STUB: GAME 0x0050f710
int RHGame::GameLoop()
{
    typedef char InputLayout[
        offsetof(RHGame, m_63) == 0x63 &&
        offsetof(RHGame, m_64) == 0x64 &&
        offsetof(RHGame, m_68) == 0x68 &&
        offsetof(RHGame, m_keyboard) == 0x1860 &&
        offsetof(RHGame, m_mouse) == 0x1960 ? 1 : -1];
    SBPictureTarga picture;
    SBGeoBoundingBox2D bounds;
    bool wasActive = true;
    RHMessenger *messenger = RHUnk00546050();
    RHGameInputTranslator *translator = RHGameInputTranslator::mpInstance;
    RHGamePad *gamePad = 0;
    bool soundActivated = false;

    FUN_00510750();
    SBThreadedInput::SetInstantRefreshMode(!g_unk0x006c0692);
    memset(&m_mouse, 0, sizeof(m_mouse));
    memset(m_keyboard.m_keys, 0, sizeof(m_keyboard.m_keys));
    if (g_unk0x006c069a == true)
        gamePad = new RHGamePad;

    translator->TranslateKeyboardInput(m_keyboard, 15);
    m_68.InputLoop(m_mouse, m_keyboard, true);
    m_68.FUN_005104d0(FUN_005104c0());
    m_0c->CleanUpInputs();
    m_68.FUN_00510550(m_0c->FUN_005104b0());
    RHEngine *engine = m_18;
    RHConsole::GetInstance()->m_engine = engine;
    m_18->FUN_004c3740();

    if (!reinterpret_cast<RHCampaign *>(g_unk0x6c07fc)->m_100)
    {
        reinterpret_cast<RHGame *>(g_unk0x6c0b3c)->DisplayLostLeicester();
        return 6;
    }

    FUN_0050e7b0();
    UpdateInformationBars();
    reinterpret_cast<RHCampaign *>(g_unk0x6c07fc)->CreateBackup();
    FUN_0050f2d0(true);
    if (m_operation.m_choice != 7 && m_5a)
    {
        RHScript::SendMessage(0, 1001);
        reinterpret_cast<RHCampaign *>(g_unk0x6c07fc)->FUN_00456a40();
    }

    m_68.FUN_005104d0(FUN_005104c0());
    m_0c->CleanUpInputs();

    if (!g_launcherQuitRequested)
    {
    nextFrame:
        m_frameStart = GetTickCount();
        if (IsIconic(m_10->GetWindow()))
        {
            g_unk0x006a6d27 = 0;
            goto lostActivation;
        }
        else if (!g_unk0x006a6d27)
        {
        lostActivation:
            if (wasActive != true)
                goto inactive;
            wasActive = false;
            FUN_00513070(0);
        }
        if (static_cast<const volatile unsigned char &>(g_unk0x006a6d27) != 1)
            goto inactive;

        RECT window;
        unsigned long start;
        bool processed;
        wasActive = true;
        GetWindowRect(m_10->GetWindow(), &window);
        SetCursorPos((window.left + window.right) / 2, (window.top + window.bottom) / 2);
        start = GetTickCount();
        processed = false;
        if (gamePad)
            gamePad->ProcessGamepadInput();
        while (FUN_005f0ce0() > 0 || !processed)
        {
            processed = true;
            if (FUN_005f0ce0() > 0)
                FUN_005f1150(m_mouse, m_keyboard.m_keys);
            if (messenger->UserLocked())
            {
                m_mouse.m_x = 0;
                m_mouse.m_y = 0;
                m_mouse.m_wheel = 0;
                m_mouse.m_left = 0;
                m_mouse.m_right = 0;
                m_mouse.m_middle = 0;
            }
            SBInputKeyboardState &keyboard = m_keyboard;
            translator->TranslateKeyboardInput(keyboard, 15);
            SBUI &ui = m_68;
            translator->TranslateMouseInput(ui.m_tooltip ? ui.m_tooltip->m_position : ui.m_176c, m_mouse.m_wheel);

            RHPortraitWidgetEvent *event;
            if (!m_mouse.m_left && ui.m_tooltip && ui.m_tooltip->m_events == 64 &&
                ((m_18->m_0072 | m_18->m_0073) || (messenger->CanAdvanceSequence() && m_18->FUN_004e1890())))
            {
                event = 0;
                ui.InputLoop(m_mouse, keyboard, true);
            }
            else
                event = ui.InputLoop(m_mouse, keyboard, m_18->m_0072 | m_18->m_0073);
            ProcessEvent(event);

            if (g_inputAlternate == true)
            {
                int direction = SBThreadedInput::GetDirection();
                if (direction != 2)
                    messenger->RHUnk005460c0(RHUnk00549120(2,
                        ui.m_tooltip ? ui.m_tooltip->m_position : ui.m_176c, direction));
            }
            if (m_mouse.m_x || m_mouse.m_y)
            {
                messenger->RHUnk005460c0(RHUnk00549120(1,
                    ui.m_tooltip ? ui.m_tooltip->m_position : ui.m_176c));
                m_mouse.m_x = 0;
                m_mouse.m_y = 0;
                m_5c = 1;
            }
            else
                m_5c = 0;
            if (RHGameMouseEvents(ui) && !event)
            {
                messenger->RHUnk005460c0(RHUnk00549120(3,
                    ui.m_tooltip ? ui.m_tooltip->m_position : ui.m_176c,
                    RHGameMouseEvents(ui)));
            }
            m_mouse.m_wheel = 0;
        }

        if (m_5b)
        {
            m_5b = 0;
            m_5e = 1;
            m_1c->SetMode(RHsoundMenu);
            FUN_00512310();
        }
        else if (m_54)
            DisplayCampaignMap();

        if (!soundActivated)
        {
            bool flag = m_18->m_4aa8;
            RHCampaign *campaign = reinterpret_cast<RHCampaign *>(g_unk0x6c07fc);
            m_1c->Activate(campaign->m_178->m_profile, flag);
            m_18->FUN_004db880();
            soundActivated = true;
        }

        switch (m_operation.m_choice)
        {
        case 7:
            if (FUN_005f6400(m_operation.m_save->GetFileName()) == true)
            {
                RHMission *mission = reinterpret_cast<RHCampaign *>(g_unk0x6c07fc)->m_178;
                if (m_operation.m_save->GetMissionID() != (unsigned long)mission->m_profile->m_00)
                    return 7;
                Serialize(m_operation.m_save->GetMissionID(), m_operation.m_save, false);
                m_operation.m_choice = 0;
                if (m_5a)
                    RHScript::SendMessage(0, 1001);
            }
            else
                m_operation.m_choice = 0;
            break;
        case 8:
        {
            RHCampaign *campaign = reinterpret_cast<RHCampaign *>(g_unk0x6c07fc);
            RHSaveGame *save = m_operation.m_save;
            Serialize(campaign->m_178->m_profile->m_00, save, true);
            m_operation.m_choice = 0;
            break;
        }
        case 5:
            FUN_0050f2d0(false);
            m_operation.m_choice = 0;
            break;
        case 2:
        {
            RHPlayerProfile *profile = reinterpret_cast<RHPlayerProfile *>(
                RHPlayerProfileManagerStorage::mInstance.FUN_0055dbb0());
            FUN_0050e800();
            profile->SynchronizeWithCampaign();
            m_18->m_45e0->PlayJingle(1);
            if (reinterpret_cast<RHCampaign *>(g_unk0x6c07fc)->m_100 < 10)
            {
                unsigned long debriefing = m_18->m_debriefing;
                RHMenuDebriefing::Display(debriefing, true, true);
            }
            m_1c->SetMode(RHsoundMenu);
            if (!RHMenuDebriefing::IsLoadingRequested())
                goto debriefSuccess;
            {
                RHMenuLoadSaveResult operation = RHMenuDebriefing::GetGameOperation();
                if (operation.m_choice == 7)
                {
                    m_operation.m_choice = operation.m_choice;
                    m_operation.m_save = operation.m_save;
                }
            }
            goto resumeDebriefing;
        }
        case 1:
        case 3:
        {
            RHPlayerProfile *profile = reinterpret_cast<RHPlayerProfile *>(
                RHPlayerProfileManagerStorage::mInstance.FUN_0055dbb0());
            FUN_0050e800();
            profile->SynchronizeWithCampaign();
            m_18->m_45e0->PlayJingle(2);
            if (reinterpret_cast<RHCampaign *>(g_unk0x6c07fc)->m_100 < 10)
            {
                unsigned long debriefing = m_18->m_debriefing;
                RHMenuDebriefing::Display(debriefing, false, true);
            }
            m_1c->SetMode(RHsoundMenu);
            if (!RHMenuDebriefing::IsLoadingRequested())
                goto debriefFailure;
            {
                RHMenuLoadSaveResult operation = RHMenuDebriefing::GetGameOperation();
                if (operation.m_choice == 7)
                {
                    m_operation.m_choice = operation.m_choice;
                    m_operation.m_save = operation.m_save;
                }
            }
            goto resumeDebriefing;
        }
        case 6:
        {
            RHPlayerProfile *profile = reinterpret_cast<RHPlayerProfile *>(
                RHPlayerProfileManagerStorage::mInstance.FUN_0055dbb0());
            RHSaveGame *save = profile->FUN_0056f730(FUN_005e23d0(246), RHSaveGameManager::sSaveGameFileContinue);
            unsigned long mission = reinterpret_cast<RHCampaign *>(g_unk0x6c07fc)->m_178->m_profile->m_00;
            FUN_0050e800();
            profile->SynchronizeWithCampaign();
            Serialize(mission, save, true);
            RHPlayerProfileManagerStorage::mInstance.Save();
            if (g_unk0x006c0682)
                g_unk0x006c06a4->FUN_005e05e0();
            return 6;
        }
        case 4:
            m_1c->SetMode(RHsoundMenu);
            m_0c->SetMouseEnabled(true);
            SBThreadedInput::SetCursor(17, true);
            if (g_unk0x006c0682)
                g_unk0x006c06a4->FUN_005e05e0();
            return 4;
        }
        goto finishFrame;

    resumeDebriefing:
        FUN_0050e7b0();
        m_1c->SetMode(RHsoundGame);
    finishFrame:
        if (!messenger->DisplaySuppressed() && (!m_resultMenu || !m_resultMenu->m_c8) &&
            m_operation.m_choice != 4 && m_operation.m_choice != 7)
            m_operation.m_choice = m_18->FUN_004c6ef0();
        FUN_00513e60();
        FUN_0050f010();
        Refresh(true, true);
        if (m_5e == 1)
        {
            RHGameInputTranslator::mpInstance->ResetState();
            memset(m_keyboard.m_keys, 0, sizeof(m_keyboard.m_keys) - 1);
            m_5e = 0;
            m_1c->SetMode(RHsoundGame);
        }
        m_1c->FUN_005a9420();
        if (g_unk0x6c0691 && !m_58)
        {
            m_58 = 1;
            unsigned char found;
            {
                std::string function("PostInitialize");
                found = static_cast<unsigned char>(m_18->FUN_00639340(&function));
            }
            if (found)
                m_18->FUN_00404570();
        }
        if (g_unk0x006c0699 && messenger->CanCapture())
            FUN_00513670(0);
        if (g_unk0x006c0682 && messenger->CanCapture() &&
            m_18->m_frameCount % g_unk0x006c0580.m_captureInterval == 0)
        {
            if (!g_unk0x006c0683)
                g_unk0x006c06a4->FUN_005e0630();
            else
                g_unk0x006c06a4->FUN_005e08a0();
        }
        if (!messenger->DisplaySuppressed() && !m_18->m_00d1)
        {
            if (messenger->SlowFrame())
                while (GetTickCount() - start < 400) {}
            else
                while (GetTickCount() - start < 40) {}
        }
        messenger->FUN_00547280();
        ShowCursor(FALSE);
        FUN_005e1380();
        if (m_63 && m_18->FUN_004c7c90())
        {
            messenger->RHUnk005460c0(RHUnk5490f0(12));
            m_63 = 0;
        }
        if (m_64 && m_18->FUN_004c7c90())
        {
            messenger->RHUnk005460c0(RHUnk5490f0(11));
            m_64 = 0;
        }
        goto checkQuit;
    inactive:
        FUN_005e1400();
    checkQuit:
        if (!g_launcherQuitRequested)
            goto nextFrame;
    }
    return 6;

debriefSuccess:
    if (g_unk0x006c0682)
        g_unk0x006c06a4->FUN_005e05e0();
    return m_operation.m_choice;

debriefFailure:
    if (m_operation.m_choice == 3)
    {
        if (g_unk0x006c0682)
            g_unk0x006c06a4->FUN_005e05e0();
        return m_operation.m_choice;
    }
    if (g_unk0x006c0682)
        g_unk0x006c06a4->FUN_005e05e0();
    return 6;
}

// FUNCTION: GAME 0x005104b0
const SBGeoVector2D &SBThreadedInput::FUN_005104b0()
{
    return g_hotSpot;
}

// FUNCTION: GAME 0x005104c0
const SBGeoPoint2D &FUN_005104c0()
{
    return g_inputPosition;
}

// FUNCTION: GAME 0x005104d0
bool SBUI::FUN_005104d0(SBGeoPoint2D point)
{
    char *target = *(char **)((char *)this + 0x1758);
    if (target)
    {
        *(SBGeoPoint2D *)(target + 0x80) = point;
        return true;
    }
    return false;
}

// FUNCTION: GAME 0x00510550
bool SBUI::FUN_00510550(SBGeoVector2D point)
{
    char *target = *(char **)((char *)this + 0x1758);
    if (target)
    {
        ((SBGeoVector2D *)(target + 0x88))->operator=(point);
        return true;
    }
    return false;
}

// FUNCTION: GAME 0x005105d0
void RHGame::Refresh(bool mouseEnabled, bool flip)
{
    if (RHUnk00546050()->DisplaySuppressed())
        return;
    m_18->Draw();
    m_196c->UpdateBlinkings();
    m_68.FUN_006189e0(0);
    m_18->FUN_004c8140();
    if (m_3574 > 0)
    {
        SBGeoBoundingBox2D box(0, m_06 - 160, m_04, m_06);
        g_unk0x6c10e8->RenderText(m_3564, box, 2);
        --m_3574;
    }
    DisplayInfo();
    if (!m_18->m_00d1 && m_operation.m_choice != 2 && m_operation.m_choice != 1 && m_operation.m_choice != 3)
    {
        bool enabled = g_mouseEnabled;
        SBThreadedInput::FUN_005f1a90();
        EnterCriticalSection(g_screenCriticalSection);
        m_0c->SetMouseEnabled(enabled & mouseEnabled);
        SBThreadedInput::Refresh(false);
        if (flip)
            m_10->FUN_005e5260();
        m_0c->SetMouseEnabled(enabled);
        LeaveCriticalSection(g_screenCriticalSection);
    }
}

// FUNCTION: GAME 0x00510750
bool RHGame::FUN_00510750()
{
    RHGameInputTranslator *translator = RHGameInputTranslator::mpInstance;
    *(unsigned short *)((char *)this + 0x1eb6) = translator->m_keys[15];
    *(unsigned short *)((char *)this + 0x1f86) = translator->m_keys[14];
    *(unsigned short *)((char *)this + 0x2056) = translator->m_keys[22];
    if (!*((char *)this + 0x5a))
        *(unsigned short *)((char *)this + 0x34c8) = translator->m_keys[6];
    return true;
}

// FUNCTION: GAME 0x005107a0
bool RHGame::ProcessEvent(SBUIEvent *event)
{
    RHMessenger *messenger = RHUnk00546050();
    if (event)
    {
        messenger->RHUnk005460c0(RHUnk5490f0(24));
        if (event->type != 1)
            SBThreadedInput::SetCursor(17, true);
        do
        {
            if (event->type == 17)
                SBThreadedInput::SetCursor(event->value, true);
            if (event->type == 2)
            {
                if (event->widget == &m_23a4 && !m_59)
                    messenger->RHUnk005460c0(RHUnk00549250(1, 0, 0));
                if (event->widget == &m_204c)
                {
                    bool selected = m_18->FUN_0049b590(0);
                    if (selected)
                    {
                        if (!m_59)
                        {
                            unsigned short speed = FUN_00514470();
                            m_355c = speed;
                            messenger->RHUnk005460c0(RHUnk00549250(5, 0, speed));
                        }
                        else
                        {
                            unsigned short next = m_355c;
                            ++next;
                            if (next == 3)
                                next = 0;
                            messenger->RHUnk005460c0(RHUnk00549250(9, 0, next));
                        }
                    }
                }
                if (event->widget == &m_2118)
                    messenger->RHUnk005460c0(RHUnk5490f0(26));
                if (event->widget == &m_1f7c)
                    messenger->RHUnk005460c0(RHUnk00549250(37, 0, 1));
                if (event->widget == &m_1eac)
                    messenger->RHUnk005460c0(RHUnk00549250(37, 0, 0));
                if (event->widget == &m_1ab0)
                    messenger->RHUnk005460c0(RHUnk5490f0(5));
                if (event->widget == &m_1b7c)
                    messenger->RHUnk005460c0(RHUnk5490f0(6));
                if (event->widget == &m_27d0)
                {
                    int text, message;
                    if (m_5a)
                    {
                        if (m_57)
                        {
                            text = 241;
                            message = 41;
                        }
                        else
                        {
                            text = 253;
                            message = 41;
                            SerializeForSherwood();
                        }
                    }
                    else
                    {
                        text = 235;
                        message = 42;
                    }
                    FUN_0050ea80(FUN_005e23d0(text), message, true);
                }
                if (event->widget == &m_28bc)
                {
                    if (m_5a)
                        FUN_0050ea80(FUN_005e23d0(255), 44, false);
                    else
                        FUN_0050ea80(FUN_005e23d0(238), 42, false);
                }
                if (event->widget == &m_1c48)
                    m_196c->ShiftPortraitsToLeft();
                if (event->widget == &m_1d14)
                    m_196c->ShiftPortraitsToRight();
                if (event->widget == &m_1de0)
                    messenger->RHUnk005460c0(RHUnk00549250(13, 0));
                if (event->widget == &m_21e4)
                    RHScript::SendMessage(0, 1000);
                if (event->widget == &m_22b0)
                    DisplayCampaignMap();
            }
            if (event->type == 0)
            {
                if (event->widget == &m_23a4)
                    messenger->RHUnk005460c0(RHUnk00549250(10, 0, 0));
                int code = ConvertQuickActionWidgetToUICode(static_cast<SBWidget *>(event->widget));
                if (code)
                    messenger->RHUnk005460c0(RHUnk00549250(10, 0, code));
            }
            if (event->type == 4)
            {
                if (event->widget == &m_23a4)
                    messenger->RHUnk005460c0(RHUnk00549250(3, 0, 0));
                if (event->widget == &m_204c)
                    messenger->RHUnk005460c0(RHUnk00549250(3, 0));
                int code = ConvertQuickActionWidgetToUICode(static_cast<SBWidget *>(event->widget));
                if (code)
                    messenger->RHUnk005460c0(RHUnk00549250(3, 0, code));
                if (event->widget == &m_2118)
                {
                    messenger->RHUnk005460c0(RHUnk5490f0(27));
                    g_pEngine->SelectViewElement(0, true);
                }
            }
            if (event->type == 3)
            {
                if (event->widget == &m_1c48)
                    m_196c->ShiftPortraitsToLeft();
                if (event->widget == &m_1d14)
                    m_196c->ShiftPortraitsToRight();
                if (event->widget == &m_204c)
                {
                    bool selected = m_18->FUN_0049b590(0);
                    if (selected)
                    {
                        if (!m_59)
                        {
                            unsigned short speed = FUN_00514470();
                            m_355c = speed;
                            messenger->RHUnk005460c0(RHUnk00549250(5, 0, speed));
                        }
                        else
                        {
                            unsigned short next = m_355c;
                            ++next;
                            if (next == 3)
                                next = 0;
                            messenger->RHUnk005460c0(RHUnk00549250(9, 0, next));
                        }
                    }
                }
            }
            event = event->next;
        } while (event);
    }
    return true;
}

int RHGame::ConvertQuickActionWidgetToUICode(SBWidget *)
{
    return 0;
}

// FUNCTION: GAME 0x00510fc0
void RHGame::FUN_00510fc0(unsigned short value)
{
    unsigned count = (unsigned char)g_pEngine->m_pcs.size();
    for (unsigned index = 0; index < count; ++index)
    {
        RHElementActorPC *actor = g_pEngine->m_pcs[(unsigned char)index];
        RHEngine *engine = *(RHEngine **)((char *)this + 0x18);
        bool selected = engine->FUN_0049b590(actor);
        if (selected)
        {
            RHGamePortraitCalls *portrait = ((RHGameSyncCalls *)this)->FUN_0050f140(actor);
            portrait->FUN_005d8f20(value);
        }
    }
}

// FUNCTION: GAME 0x005110e0
void RHGame::FUN_005110e0(unsigned value)
{
    unsigned count = (unsigned char)g_pEngine->m_pcs.size();
    for (unsigned index = 0; index < count; ++index)
    {
        RHElementActorPC *actor = g_pEngine->m_pcs[(unsigned char)index];
        RHEngine *engine = *(RHEngine **)((char *)this + 0x18);
        bool selected = engine->FUN_0049b590(actor);
        if (selected)
        {
            RHGamePortraitCalls *portrait = ((RHGameSyncCalls *)this)->FUN_0050f140(actor);
            portrait->FUN_005d8fa0(value, (*(RHEngineActionCalls **)((char *)this + 0x18))->FUN_004d2300(actor, value));
        }
    }
}

// FUNCTION: GAME 0x00511210
void RHGame::FUN_00511210(unsigned value)
{
    unsigned count = (unsigned char)g_pEngine->m_pcs.size();
    for (unsigned index = 0; index < count; ++index)
    {
        RHElementActorPC *actor = g_pEngine->m_pcs[(unsigned char)index];
        RHEngine *engine = *(RHEngine **)((char *)this + 0x18);
        bool selected = engine->FUN_0049b590(actor);
        if (!selected)
        {
            RHGamePortraitCalls *portrait = ((RHGameSyncCalls *)this)->FUN_0050f140(actor);
            if (portrait)
                portrait->FUN_005d8fa0(value, (*(RHEngineActionCalls **)((char *)this + 0x18))->FUN_004d2300(actor, value));
        }
    }
}

// STUB: GAME 0x00511340
bool RHGame::Serialize(unsigned long missionID, RHSaveGame *saveGame, bool saving)
{
    RHUnk005f4fc0 file;
    const std::string name = saveGame->GetFileName();
    RHSaveGame::Header header(missionID);
    if (file.FUN_005f5090(name, saving ? 2 : 1) != 0)
    {
        SBAssert(0, "P:\\Robin Hood\\RHgame.cpp", 2184,
                 // STRING: GAME 0x006b0444
                 "Unable to access to the file '%s' for serialization.", saveGame->GetFileName().c_str());
        return false;
    }
    if (!RHSaveGame::SerializeHeader(file, header))
        return false;
    FUN_0050e800();
    if (file.m_version >= 39)
    {
        if (!file.m_bLoading)
            ((RHCampaign *)g_unk0x6c07fc)->CopyBackupTo(file);
        else
            ((RHCampaign *)g_unk0x6c07fc)->Serialize(file);
    }
    ((RHCampaign *)g_unk0x6c07fc)->Serialize(file);
    bool result = m_18->FUN_004c4570(file);
    FUN_0050e7b0();
    file.FUN_005f5290();
    m_60 = 0;
    m_5f = 0;
    m_62 = 0;
    m_61 = 0;
    if (file.m_bLoading)
    {
        ResynchronizeAfterLoad();
        m_5b = ((RHGameSaveCalls *)saveGame)->FUN_0056e790();
    }
    else
    {
        const std::string thumbName = saveGame->GetThumbFileName();
        RHUnk005f4fc0 thumbFile;
        if (thumbFile.FUN_005f5090(thumbName, 2) != 0)
        {
            SBAssert(0, "P:\\Robin Hood\\RHgame.cpp", 2253, "Unable to access to the file '%s' for serialization.", saveGame->GetFileName().c_str());
        }
        else
        {
            SBPictureSixteen thumbnail;
            thumbnail.Clone(m_18->m_background);
            thumbnail.SaveToStream(thumbFile);
            thumbFile.FUN_005f5290();
        }
        saveGame->SynchronizeWithFile();
        if (m_3578)
            ((RHGameMenuCalls *)m_3578)->FUN_00528380(FUN_005e23d0(256));
    }
    if (result)
    {
        FUN_0050f1a0(saveGame);
        if (!((RHGameSaveCalls *)saveGame)->FUN_0056e7f0() && !((RHGameSaveCalls *)saveGame)->FUN_0056e850())
            ((RHGameTextCalls *)this)->FUN_00514ac0(FUN_005e23d0(saving == true ? 256 : 257), 100);
    }
    return result;
}

// FUNCTION: GAME 0x00511780
bool RHGame::Serialize(SBFile &file)
{
    RHSerializeName(file,
                    // STRING: GAME 0x006b047c
                    "RHGame");
    if (file.m_bLoading)
        RHUnk00546050()->RHUnk005460c0(RHUnk5490f0(46));

    RHGAME_ACCESS(m_57, 2314);
    RHGAME_ACCESS(m_54, 2315);
    RHGAME_ACCESS(m_55, 2316);
    if (file.m_version >= 3)
    {
        RHGAME_ACCESS(m_58, 2320);
    }
    if (file.m_version > 6)
    {
        RHGAME_ACCESS(m_355a, 2325);
        RHGAME_ACCESS(m_355b, 2326);
    }
    else
    {
        m_355a = 0;
        m_355b = 0;
    }
    if (file.m_version > 8)
    {
        RHGAME_ACCESS(m_3558, 2336);
        RHGAME_ACCESS(m_3559, 2337);
    }
    else
    {
        m_3558 = 0;
        m_3559 = 0;
    }
    return true;
}

#include "RHGameInputTranslator.h"

extern float g_unk0x677554;

// FUNCTION: GAME 0x005119f0
void RHGame::GenerateDeadZoneForMouseInput()
{
    SBGeoPoint2D first;
    SBGeoPoint2D second;
    SBGeoVector2D resolution(*(SBGeoPoint2D *)(
        ((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0() + 0x54));
    RHGameInputTranslator *translator = RHGameInputTranslator::mpInstance;
    translator->ClearDeadZone();
    first.Set(0.0f, resolution.m_y - g_unk0x677554);
    second.Set(0.0f, resolution.m_y - 3.0f);
    translator->AddToDeadZone(first, second);
    first.Set(2.0f, resolution.m_y - 1.0f);
    second.Set(60.0f, resolution.m_y - 1.0f);
    translator->AddToDeadZone(first, second);
    first.Set(resolution.m_x - g_unk0x677554, resolution.m_y - 1.0f);
    second.Set(resolution.m_x - 3.0f, resolution.m_y - 1.0f);
    translator->AddToDeadZone(first, second);
    first.Set(resolution.m_x - 1.0f, resolution.m_y - 3.0f);
    second.Set(resolution.m_x - 1.0f, resolution.m_y - g_unk0x677554);
    translator->AddToDeadZone(first, second);
}

// STUB: GAME 0x00511b90
void RHGame::DisplayInfo()
{
    // GLOBAL: GAME 0x006c0b44
    static int iMaxPendingSounds;
    if (RHUnk00546050()->ShowInfo() == true)
    {
        unsigned long average = 0;
        unsigned short seconds = GetCurrentPlayingTime() / 1000;
        unsigned short minutes = seconds / 60;
        seconds %= 60;
        unsigned short width = m_10->FUN_005e56c0(0);
        unsigned short height = m_10->FUN_005e5750(0);
        m_10->PrintNice(width - 140, height - 32, "v%d.%d.%03d (%s)",
            g_unk0x006c0580.m_00, g_unk0x006c0580.m_02, g_unk0x006c0580.m_04,
            g_unk0x006c0580.m_versionText.c_str());
        unsigned short x = width - 200;
        m_10->PrintNice(x, 8,
            // STRING: GAME 0x006b0534
            "%02d:%02d", minutes, seconds);
        for (unsigned short index = 0; index < 9; ++index)
            m_frameTimes[index] = m_frameTimes[index + 1];
        m_frameTimes[9] = GetTickCount() - m_frameStart;
        for (int sample = 0; sample < 10; ++sample)
            average += m_frameTimes[sample];
        average /= 10;
        m_10->PrintNice(x, 16,
            // STRING: GAME 0x006b051c
            "Time %03d -> FPS %02d", static_cast<int>(average), static_cast<int>(1000 / average));
        if (g_unk0x006c0685)
        {
            SBGeoBoundingBox2D box;
            x = width - 160;
            unsigned short y = height - 200;
            m_10->PrintNice(x, y - 12,
                // STRING: GAME 0x006b0510
                "Music mode");
            box.SetBounds(x, y, x + 129, y + 33);
            m_10->FUN_005ecdc0(0, box, 0xffff, 0);
            unsigned long level = m_1c->m_288;
            float barLeft = x + 1;
            box.m_p0.Set(barLeft, float(y + 3));
            box.SetValue8(x + 1 + (unsigned short)(128.0 * (float)(level / 256.0)));
            box.SetValueC(y + 11);
            unsigned short color = m_10->m_depth == 16 ? 0x97cc : 0x4bec;
            m_10->FUN_005e61e0(0, &box, color, 0);
            level = m_1c->m_28c;
            box.m_p0.Set(barLeft, float(y + 13));
            box.SetValue8(x + 1 + (unsigned short)(128.0 * (float)(level / 256.0)));
            box.SetValueC(y + 21);
            color = m_10->m_depth == 16 ? 0xfe40 : 0x7f20;
            m_10->FUN_005e61e0(0, &box, color, 0);
            level = m_1c->m_290;
            box.m_p0.Set(barLeft, float(y + 23));
            box.SetValue8(x + 1 + (unsigned short)(128.0 * (float)(level / 256.0)));
            box.SetValueC(y + 31);
            color = m_10->m_depth == 16 ? 0xfa80 : 0x7540;
            m_10->FUN_005e61e0(0, &box, color, 0);
            x += 96;
            y -= 12;
            box.SetBounds(x - 12, y + 4, x, y + 8);
            m_10->PrintNice(x, y,
                // STRING: GAME 0x006b0508
                "%d%%", m_1c->GetStreamRelativePosition());
            if (m_1c->m_27b)
                color = m_20->GetPackedColor(0x007fff);
            else
            {
                switch (m_1c->m_280)
                {
                case 0: color = m_20->GetPackedColor(0x00ff7f); break;
                case 1: color = m_20->GetPackedColor(0xff7f00); break;
                case 2: color = m_20->GetPackedColor(0xff007f); break;
                }
                m_10->FUN_005e61e0(0, &box, 0x1f, 0);
            }
            m_10->FUN_005e61e0(0, &box, color, 0);

            RHsampleCacheStats stats[4];
            int pending;
            m_1c->GetCacheStats(stats, pending);
            box.SetMin(SBGeoPoint2D(x - 120, y + 100));
            box.SetMax(SBGeoPoint2D(x + 60, y + 142));
            color = m_20->GetPackedColor(0x7f7fa0);
            m_10->FUN_005e61e0(0, &box, color, 0);
            unsigned short statsX = x - 120;
            m_10->PrintNice(statsX, y + 100,
                // STRING: GAME 0x006b04ec
                "H %06d M %06d S: %05d Kb FX", static_cast<int>(stats[0].m_values[0]), static_cast<int>(stats[0].m_values[1]), static_cast<int>(stats[0].m_values[2] >> 10));
            m_10->PrintNice(statsX, y + 110,
                // STRING: GAME 0x006b04d0
                "H %06d M %06d S: %05d Kb SR", static_cast<int>(stats[1].m_values[0]), static_cast<int>(stats[1].m_values[1]), static_cast<int>(stats[1].m_values[2] >> 10));
            m_10->PrintNice(statsX, y + 120,
                // STRING: GAME 0x006b04b4
                "H %06d M %06d S: %05d Kb SP", static_cast<int>(stats[2].m_values[0]), static_cast<int>(stats[2].m_values[1]), static_cast<int>(stats[2].m_values[2] >> 10));
            m_10->PrintNice(statsX, y + 130,
                // STRING: GAME 0x006b0498
                "H %06d M %06d S: %05d Kb GL", static_cast<int>(stats[3].m_values[0]), static_cast<int>(stats[3].m_values[1]), static_cast<int>(stats[3].m_values[2] >> 10));
            if (pending > iMaxPendingSounds)
                iMaxPendingSounds = pending;
            box.SetMin(SBGeoPoint2D(x - 120, y + 60));
            box.SetMax(SBGeoPoint2D(x + 60, y + 72));
            color = m_20->GetPackedColor(0x208040);
            m_10->FUN_005e61e0(0, &box, color, 0);
            m_10->PrintNice(statsX, y + 60,
                // STRING: GAME 0x006b0484
                "PS: %4d MAX: %4d", pending, iMaxPendingSounds);
        }
    }
    else
        iMaxPendingSounds = 0;
    FUN_00419640();
}

// FUNCTION: GAME 0x00512c90
void RHGame::FUN_00512c90(void *value)
{
    if (m_5a)
        ((RHGameWidgetCalls *)((char *)this + 0x29b4))->FUN_0051df00(0);
}

// FUNCTION: GAME 0x00513070
void RHGame::FUN_00513070(void *)
{
    void *handle = *(void **)((char *)this + 0x10);
    ::CloseWindow(*(HWND *)((char *)handle + 0x100));
    g_unk0x006a6d27 = 0;
}

// FUNCTION: GAME 0x00513ac0
void RHGame::FUN_00513ac0(void *value)
{
    if (!m_5a)
        ((RHEngineReinforcementCalls *)*(void **)((char *)value + 0x10))->FUN_004936a0(0);
}

// FUNCTION: GAME 0x00513ae0
void RHGame::FUN_00513ae0(void *value)
{
    ((RHActorPCTemplateCalls *)*(void **)((char *)value + 0x10))->FUN_00493660(0);
}

// FUNCTION: GAME 0x00513d00
void RHGame::FUN_00513d00(void *)
{
    *((char *)this + 0x61) = 0;
    *((char *)this + 0x62) = 0;
}

// FUNCTION: GAME 0x00513d10
void RHGame::FUN_00513d10(void *event)
{
    void *actor = *(void **)((char *)event + 0x10);
    RHGamePortraitCalls *portrait = ((RHGameSyncCalls *)this)->FUN_0050f140(actor);
    if (portrait)
        portrait->FUN_005d9b70();
}

// FUNCTION: GAME 0x00513d30
void RHGame::FUN_00513d30(void *event)
{
    void *actor = *(void **)((char *)event + 0x10);
    RHGamePortraitCalls *portrait = ((RHGameSyncCalls *)this)->FUN_0050f140(actor);
    if (portrait)
    {
        portrait->FUN_005d9a60(0);
        portrait->FUN_005d9a60(1);
        portrait->FUN_005d9a60(2);
    }
}

// FUNCTION: GAME 0x00513d70
void RHGame::FUN_00513d70(void *event)
{
    RHGamePortraitCalls *portrait = ((RHGameSyncCalls *)this)->FUN_0050f140(*(void **)((char *)event + 0x10));
    if (portrait)
        portrait->FUN_005d9950(*(unsigned *)((char *)event + 0x08));
}


// FUNCTION: GAME 0x00513360
void RHGame::FUN_00513360(void *event)
{
    unsigned index = *(unsigned *)((char *)event + 0x08);
    for (; index < 3; ++index)
        (*(RHGameNotificationCalls **)((char *)this + 0x196c))->FUN_0055e7a0(index);
}

// FUNCTION: GAME 0x00513490
void RHGame::FUN_00513490(void *event)
{
    unsigned value = *(unsigned *)((char *)event + 0x08);
    RHGamePortraitCalls *portrait = ((RHGameSyncCalls *)this)->FUN_0050f140(*(void **)((char *)event + 0x10));
    if (portrait)
        portrait->FUN_005d9140(value);
}

// FUNCTION: GAME 0x00513620
void RHGame::FUN_00513620(void *event)
{
    void *actor = *(void **)((char *)event + 0x10);
    if (m_5a)
    {
        ((RHActorPCTemplateCalls *)actor)->FUN_00493660(1);
        ((RHWidgetPortrait *)*(void **)((char *)actor + 0x4ec))->Method005d6690();
        ((RHGameSyncCalls *)this)->FUN_005146f0();
    }
    else
    {
        RHGamePortraitCalls *portrait = ((RHGameSyncCalls *)this)->FUN_0050f140(actor);
        if (portrait)
            ((RHWidgetPortrait *)portrait)->Method005d6690();
    }
}

// FUNCTION: GAME 0x00513110
void RHGame::FUN_00513110(void *event)
{
    FUN_005110e0(*(unsigned short *)((char *)this + 0x355c));
    unsigned value = *(unsigned *)((char *)event + 0x08);
    FUN_00510fc0((unsigned short)value);
    unsigned stored = *(unsigned *)((char *)event + 0x08);
    *(unsigned short *)((char *)this + 0x355c) = (unsigned short)stored;
}

// FUNCTION: GAME 0x005131d0
void RHGame::FUN_005131d0(void *)
{
    if (m_59)
    {
        FUN_00511210(*(unsigned short *)((char *)this + 0x355c));
        FUN_00510fc0(*(unsigned short *)((char *)this + 0x355c));
        FUN_005140b0();
    }
}

// FUNCTION: GAME 0x005139b0
void RHGame::FUN_005139b0(void *)
{
    ((SBThreadedInput *)*(void **)((char *)this + 0x0c))->SetMouseEnabled(m_5d);
    ((SBThreadedInput *)*(void **)((char *)this + 0x0c))->CleanUpInputs();
    (*(SBDrawManager **)((char *)this + 0x10))->FUN_005ef380(0);
}

// FUNCTION: GAME 0x005139e0
void RHGame::FUN_005139e0(void *event)
{
    unsigned value = *(unsigned *)((char *)event + 0x08);
    m_5f = 0;
    ((RHGameMenuText *)((char *)this + 0x1ab0))->v21((value >> 16) & 1);
    ((RHGameMenuText *)((char *)this + 0x1b7c))->v21(value & 1);
}

// FUNCTION: GAME 0x00513a20
void RHGame::FUN_00513a20(void *event)
{
    unsigned value = *(unsigned *)((char *)event + 0x08);
    m_60 = 0;
    ((RHGameMenuText *)((char *)this + 0x1ab0))->v21((value >> 16) & 1);
    ((RHGameMenuText *)((char *)this + 0x1b7c))->v21(value & 1);
}

// FUNCTION: GAME 0x00512be0
void RHGame::FUN_00512be0(void *event)
{
    if (m_5a)
    {
        char *actor = *(char **)((char *)event + 0x10);
        SBGeoPoint2D position(*(SBGeoPoint2D *)(*(char **)(actor + 0x50) + 0x24));
        ((RHEngine *)m_18)->FUN_004deeb0(position, position);
        char *widget = *(char **)((char *)this + 0x17c0);
        const SBGeoPoint2D *origin = widget ? (SBGeoPoint2D *)(widget + 0x80) :
            (SBGeoPoint2D *)((char *)this + 0x17d4);
        ((RHGameMenuText *)((char *)this + 0x29b4))->v10(*origin);
        ((RHGameWidgetCalls *)((char *)this + 0x29b4))->FUN_0051df00(*(void **)((char *)event + 0x10));
    }
}


// FUNCTION: GAME 0x00512cb0
void RHGame::FUN_00512cb0(void *)
{
    RHSaveGameManager *profile = reinterpret_cast<RHPlayerProfile *>(
        RHPlayerProfileManagerStorage::mInstance.FUN_0055dbb0());
    if (!((RHEngine *)m_18)->FUN_004c7c90())
    {
        *(char *)((char *)this + 0x64) = 1;
        return;
    }
    RHSaveGame *saveGame = profile->FUN_0056fb70(RHSaveGameManager::sSaveGameFileQuick);
    if (!saveGame)
        saveGame = profile->FUN_0056f730(FUN_005e23d0(248), RHSaveGameManager::sSaveGameFileQuick);
    else
    {
        RHSaveGame *backup = profile->FUN_0056fb70(RHSaveGameManager::sSaveGameFileExQuick);
        if (!backup)
            backup = profile->FUN_0056f730(FUN_005e23d0(249), RHSaveGameManager::sSaveGameFileExQuick);
        profile->FUN_0056f700(saveGame, backup, FUN_005e23d0(249));
    }
    m_18->FUN_004da2f0();
    RHGameMission *mission = ((RHGameCampaignView *)g_unk0x6c07fc)->m_178;
    Serialize(**(unsigned long **)mission, saveGame, true);
    ((RHPlayerProfileManager *)g_unk0x006c0e48)->Save();
    m_68.FUN_005104d0(FUN_005104c0());
    (*(SBThreadedInput **)((char *)this + 0x0c))->CleanUpInputs();
}

// FUNCTION: GAME 0x00512eb0
void RHGame::Process_MSG_QUICK_LOAD(RHMessage *)
{
    RHSaveGameManager *profile = reinterpret_cast<RHPlayerProfile *>(
        RHPlayerProfileManagerStorage::mInstance.FUN_0055dbb0());
    RHMission *mission = reinterpret_cast<RHCampaign *>(g_unk0x6c07fc)->m_178;
    std::string name;
    if (!m_18->FUN_004c7c90())
    {
        m_63 = 1;
        return;
    }
    if (*((char *)RHUnk00546050() + 0x14))
        name = RHSaveGameManager::sSaveGameFileExQuick;
    else
        name = RHSaveGameManager::sSaveGameFileQuick;
    RHSaveGame *saveGame = profile->FUN_0056fb70(name);
    if (saveGame)
    {
        bool confirmed;
        if (((RHUnk0063a1d0 *)saveGame)->FUN_0063a1d0() != (unsigned long)mission->m_profile->m_00)
        {
            RHMenuScreenView dialog(0, 0, true, true, &m_68);
            confirmed = RHMenuYesNo::AskForConfirmation(&dialog, FUN_005e23d0(0x105));
        }
        else
            confirmed = true;
        if (confirmed == true)
        {
            m_operation.m_choice = 7;
            m_operation.m_save = saveGame;
        }
    }
}

class RHGameSelectionArray
{
public:
    unsigned Size() const
    {
        if (!m_first)
            return 0;
        return m_last - m_first;
    }
    RHGameActorView *Get(unsigned char index) const { return m_first[index]; }
    RHGameActorView *GetForPortrait(unsigned index) const
    {
        RHGameActorView **first = m_first;
        return first[(unsigned char)index];
    }
    RHGameActorView **m_first;
    RHGameActorView **m_last;
};

// FUNCTION: GAME 0x00513390
void RHGame::FUN_00513390(void *event)
{
    unsigned action = *(unsigned *)((char *)event + 8);
    void *actor = *(void **)((char *)event + 0x10);
    if (!actor)
    {
        unsigned count = (unsigned char)((RHGameSelectionArray *)((char *)g_pEngine + 0x493c))->Size();
        for (unsigned index = 0; index < count; ++index)
        {
            RHGamePortraitCalls *portrait = ((RHGameSyncCalls *)this)->FUN_0050f140(
                ((RHGameSelectionArray *)((char *)g_pEngine + 0x493c))->GetForPortrait(index));
            if (portrait)
                ((RHWidgetPortrait *)portrait)->FUN_005d9090(action);
        }
        RHUnk00546050()->RHUnk005460c0(RHUnk00549250(8, 0, action));
    }
    else
    {
        RHGamePortraitCalls *portrait = ((RHGameSyncCalls *)this)->FUN_0050f140(actor);
        if (portrait)
            ((RHWidgetPortrait *)portrait)->FUN_005d9090(action);
    }
    FUN_005140b0();
}

// FUNCTION: GAME 0x00513b00
void RHGame::FUN_00513b00(void *event)
{
    switch (((RHEngine *)m_18)->FUN_004ded90(0) & 0xff)
    {
    case 0:
    {
        RHUnk005165f0 *first = (RHUnk005165f0 *)((char *)this + 0x1eac);
        ((RHUnk005165f0 *)((char *)this + 0x1f7c))->m_05 = 0;
        ((RHUnk005165f0 *)((char *)this + 0x1eac))->m_05 = 0;
        ((RHGameWidgetSelectCalls *)first)->v21(0);
        ((RHGameWidgetSelectCalls *)((char *)this + 0x1f7c))->v21(0);
        first->FUN_005169f0(0);
        ((RHUnk005165f0 *)((char *)this + 0x1f7c))->FUN_005169f0(0);
        break;
    }
    case 2:
        ((RHGameWidgetSelectCalls *)((char *)this + 0x1eac))->v21(1);
        ((RHUnk005165f0 *)((char *)this + 0x1eac))->m_05 = 1;
        ((RHUnk005165f0 *)((char *)this + 0x1eac))->FUN_005169f0(0);
        ((RHGameWidgetSelectCalls *)((char *)this + 0x1f7c))->v21(0);
        ((RHUnk005165f0 *)((char *)this + 0x1f7c))->m_05 = 0;
        ((RHUnk005165f0 *)((char *)this + 0x1f7c))->FUN_005169f0(0);
        break;
    case 1:
        ((RHGameWidgetSelectCalls *)((char *)this + 0x1eac))->v21(0);
        ((RHUnk005165f0 *)((char *)this + 0x1eac))->m_05 = 0;
        ((RHUnk005165f0 *)((char *)this + 0x1eac))->FUN_005169f0(0);
        ((RHGameWidgetSelectCalls *)((char *)this + 0x1f7c))->v21(1);
        ((RHUnk005165f0 *)((char *)this + 0x1f7c))->m_05 = 1;
        ((RHUnk005165f0 *)((char *)this + 0x1f7c))->FUN_005169f0(0);
        break;
    case 3:
        ((RHGameWidgetSelectCalls *)((char *)this + 0x1eac))->v21(1);
        ((RHUnk005165f0 *)((char *)this + 0x1eac))->m_05 = 1;
        ((RHUnk005165f0 *)((char *)this + 0x1eac))->FUN_005169f0(0);
        ((RHGameWidgetSelectCalls *)((char *)this + 0x1f7c))->v21(1);
        ((RHUnk005165f0 *)((char *)this + 0x1f7c))->m_05 = 1;
        ((RHUnk005165f0 *)((char *)this + 0x1f7c))->FUN_005169f0(0);
        break;
    }
}

// FUNCTION: GAME 0x005134c0
void RHGame::FUN_005134c0(void *event)
{
    void *actor = *(void **)((char *)event + 0x10);
    if (!m_5a)
    {
        if (!actor)
        {
            (*(RHPortraitBar **)((char *)this + 0x196c))->FUN_0055ecb0(false);
            return;
        }
        (*(RHPortraitBar **)((char *)this + 0x196c))->SetPortraitOpened(actor, false);
        return;
    }
    if (actor)
    {
        ((RHEngineReinforcementCalls *)actor)->FUN_004936a0(1);
        ((RHGameSyncCalls *)this)->FUN_005146f0();
    }
    else
    {
        FUN_0050eff0();
        ((RHGameSyncCalls *)this)->FUN_005146f0();
    }
}

// FUNCTION: GAME 0x00513520
void RHGame::FUN_00513520(void *event)
{
    void *actor = *(void **)((char *)event + 0x10);
    if (!m_5a)
    {
        if (!actor)
        {
            (*(RHPortraitBar **)((char *)this + 0x196c))->FUN_0055ecb0(true);
            return;
        }
        char visible = (char)((RHUnk00493a80 *)actor)->FUN_00493a80();
        if (visible)
            (*(RHPortraitBar **)((char *)this + 0x196c))->SetPortraitOpened(actor, true);
        return;
    }

    if (!actor)
    {
        unsigned count = (unsigned char)((RHGameSelectionArray *)((char *)g_pEngine + 0x493c))->Size();
        for (; count != 0; --count)
        {
            RHGameActorView *view = ((RHGameSelectionArray *)((char *)g_pEngine + 0x493c))->GetForPortrait((unsigned char)(count - 1));
            RHWidgetPortrait *portrait = *(RHWidgetPortrait **)((char *)view + 0x4ec);
            char visible = (char)((RHUnk00493a80 *)view)->FUN_00493a80();
            if (visible)
            {
                ((RHActorPCTemplateCalls *)view)->FUN_00493660(1);
                portrait->Method005d6690();
            }
        }
    }
    else
    {
        char visible = (char)((RHUnk00493a80 *)actor)->FUN_00493a80();
        if (visible)
        {
            ((RHActorPCTemplateCalls *)actor)->FUN_00493660(1);
            ((RHWidgetPortrait *)*(void **)((char *)actor + 0x4ec))->Method005d6690();
        }
    }
    ((RHGameSyncCalls *)this)->FUN_005146f0();
}

#include "RHConsole.h"

extern bool g_mouseEnabled;
bool FUN_005edae0(SBDrawManager *, const char *, ...);

class RHUnk005ef390
{
public:
    void FUN_005ef390();
};

// FUNCTION: GAME 0x005138b0
void RHGame::FUN_005138b0(void *)
{
    if (RHConsole::GetInstance()->Flag5b6() &&
        *(int *)((char *)this + 0x1ff8) != 8 &&
        *(int *)((char *)this + 0x1ff8) != 5)
        return;
    m_5d = g_mouseEnabled;
    ((SBThreadedInput *)*(void **)((char *)this + 0x0c))->SetMouseEnabled(false);
    if (RHConsole::GetInstance()->m_5b6)
    {
        ((RHUnk005ef390 *)*(void **)((char *)this + 0x10))->FUN_005ef390();
        // STRING: GAME 0x006b0550
        FUN_005edae0(*(SBDrawManager **)((char *)this + 0x10), "Enter Code:");
    }
    (*(SBDrawManager **)((char *)this + 0x10))->FUN_005ef380(1);
    ((SBDrawManager *)*(void **)((char *)this + 0x10))->FUN_005e5260();
    bool done;
    do
    {
        done = !RHConsole::GetInstance()->HandleCharacter(SBThreadedInput::GetChar());
    ((SBDrawManager *)*(void **)((char *)this + 0x10))->FUN_005e5260();
    } while (!done);
    RHUnk00546050()->RHUnk005460c0(RHUnk5490f0(0x25));
}

// FUNCTION: GAME 0x00513210
void RHGame::FUN_00513210(void *event)
{
    char keep = 1;
    void *actor = *(void **)((char *)event + 0x10);
    unsigned action = *(unsigned *)((char *)event + 0x08);
    if (!actor)
    {
        unsigned count = (unsigned char)((RHGameSelectionArray *)((char *)g_pEngine + 0x493c))->Size();
        for (unsigned index = 0; index < count; ++index)
        {
            RHGameActorView *view = ((RHGameSelectionArray *)((char *)g_pEngine + 0x493c))->GetForPortrait((unsigned char)index);
            RHGamePortraitCalls *portrait = ((RHGameSyncCalls *)this)->FUN_0050f140(view);
            if (portrait)
                ((RHWidgetPortrait *)portrait)->FUN_005d9090(action);
            char hit = (char)((RHEngineActionCalls *)m_18)->FUN_004d2300(view, action);
            if (hit)
                keep = 0;
        }
        if (keep)
            RHUnk00546050()->RHUnk005460c0(RHUnk00549250(8, 0, action));
    }
    else
    {
        RHGamePortraitCalls *portrait = ((RHGameSyncCalls *)this)->FUN_0050f140(actor);
        if (portrait)
            ((RHWidgetPortrait *)portrait)->FUN_005d9090(action);
        char hit = (char)((RHEngineActionCalls *)m_18)->FUN_004d2300(actor, action);
        keep = hit == 0;
    }
    if (*(char *)((char *)m_18 + 0x71))
        ((RHSound *)g_unk0x006c1070)->PlayJingle(keep ? 4 : 5);
    FUN_005140b0();
}

// FUNCTION: GAME 0x005169f0
inline void RHUnk005165f0::FUN_005169f0(char selected)
{
    if (selected == 1)
    {
        if (!m_cc)
        {
            m_cc = 1;
            if (m_7c == 5)
                m_7c = 8;
            if (m_7c == 6)
                m_7c = 9;
        }
    }
    else if (!selected && m_cc == 1)
    {
        m_cc = 0;
        m_event.type = 0;
        if (m_7c == 8)
            m_7c = 5;
        if (m_7c == 9)
            m_7c = 6;
    }
}

// FUNCTION: GAME 0x00513e60
void RHGame::FUN_00513e60()
{
    RHUnk00546050();
    if (m_5f == 1)
    {
        RHGameWidgetView *text = (RHGameWidgetView *)((char *)this + 0x1ab0);
        text->m_event.type = 4;
        text->m_7c = 3;
        ((RHGameMenuText *)((char *)this + 0x1ab0))->v21(true);
    }
    if (m_60 == 1)
    {
        RHGameWidgetView *text = (RHGameWidgetView *)((char *)this + 0x1b7c);
        text->m_event.type = 4;
        text->m_7c = 3;
        ((RHGameMenuText *)((char *)this + 0x1b7c))->v21(true);
    }
    if (m_62 == 1)
    {
        ((RHGameWidgetSelectCalls *)((char *)this + 0x1eac))->v21(0);
        ((RHUnk005165f0 *)((char *)this + 0x1eac))->m_05 = 1;
        ((RHUnk005165f0 *)((char *)this + 0x1eac))->FUN_005169f0(0);
        ((RHGameWidgetSelectCalls *)((char *)this + 0x1f7c))->v21(1);
        ((RHUnk005165f0 *)((char *)this + 0x1f7c))->m_05 = 0;
        ((RHUnk005165f0 *)((char *)this + 0x1f7c))->FUN_005169f0(1);
    }
    if (m_61 == 1)
    {
        ((RHGameWidgetSelectCalls *)((char *)this + 0x1eac))->v21(1);
        ((RHUnk005165f0 *)((char *)this + 0x1eac))->m_05 = 0;
        ((RHUnk005165f0 *)((char *)this + 0x1eac))->FUN_005169f0(1);
        ((RHGameWidgetSelectCalls *)((char *)this + 0x1f7c))->v21(0);
        ((RHUnk005165f0 *)((char *)this + 0x1f7c))->m_05 = 1;
        ((RHUnk005165f0 *)((char *)this + 0x1f7c))->FUN_005169f0(0);
    }
}

// FUNCTION: GAME 0x00513ff0
void RHGame::FUN_00513ff0()
{
    RHMessenger *messenger = RHUnk00546050();
    if (!m_59)
    {
        unsigned short action = FUN_00514470();
        *(unsigned short *)((char *)this + 0x355c) = action;
        messenger->RHUnk005460c0(RHUnk00549250(5, 0, action));
    }
    else
    {
        unsigned short action = *(unsigned short *)((char *)this + 0x355c) + 1;
        if (action == 3)
            action = 0;
        messenger->RHUnk005460c0(RHUnk00549250(9, 0, action));
    }
}

// FUNCTION: GAME 0x00513da0
void RHGame::FUN_00513da0(void *event)
{
    char *actor = *(char **)((char *)event + 0x10);
    RHGamePortraitCalls *portrait = ((RHGameSyncCalls *)this)->FUN_0050f140(actor);
    if (portrait)
    {
        unsigned action = *(unsigned *)((char *)event + 8);
        if (!actor[(unsigned short)action + 0x508] && !actor[(unsigned short)action + 0x50b])
            portrait->FUN_005d9a60(action);
    }
}

// FUNCTION: GAME 0x00513df0
void RHGame::FUN_00513df0(void *)
{
    (*(SBThreadedInput **)((char *)this + 0x0c))->SetMouseEnabled(true);
    m_68.FUN_005104d0(FUN_005104c0());
    (*(SBThreadedInput **)((char *)this + 0x0c))->CleanUpInputs();
    m_68.FUN_00510550(
        SBGeoVector2D(m_0c->FUN_005104b0()));
    *(char *)((char *)this + 0x19cd) = 1;
    if (!*(volatile char *)((char *)this + 0x5a))
        *(char *)((char *)this + 0x3481) = 1;
}

#include "SBPictureTargaCore.h"

// STUB: GAME 0x004da390
void RHEngine::FUN_004da390(SBPicture &picture)
{
    SBGeoPoint2D origin;
    SBGeoBoundingBox2D tile;
    SBGeoBoundingBox2D view;
    volatile float width = *(float *)((char *)this + 0x4730);
    unsigned long surface = m_draw->Unk005e4ed0(
        (int)width, (int)*(float *)((char *)this + 0x4734), 0, false);
    SBGeoPoint2D &camera = *(SBGeoPoint2D *)((char *)this + 0x4738);
    camera = origin;
    float zoom = m_475c;
    m_475c = 1.0f;
    for (float y = 0.0f; *(float *)((char *)this + 0x4734) > y;)
    {
        for (float x = 0.0f; *(float *)((char *)this + 0x4730) > x;)
        {
            camera.m_x = x;
            camera.m_y = y;
            FUN_004c0340(camera);
            *(bool *)((char *)this + 0x48d0) = false;
            Draw();
            ((RHMobileUnk00607da0 *)&tile)->FUN_00607da0((const RHMobileUnk00607da0 &)
                SBGeoBoundingBox2D(SBGeoPoint2D(),
                    ((SBGeoPoint2D *)((char *)this + 0x4728))->Unk005fc190(SBGeoVector2D(0.0f, -80.0f))));
            ((RHMobileUnk00607da0 *)&view)->FUN_00607da0((const RHMobileUnk00607da0 &)
                SBGeoBoundingBox2D(camera, camera.Unk005fc190(SBGeoVector2D(
                    ((SBGeoPoint2D *)((char *)this + 0x4728))->Unk005fc190(SBGeoVector2D(0.0f, -80.0f))))));
            m_draw->FUN_005e6440(0, &view, surface, &tile, 0);
            x += *(float *)((char *)this + 0x4728);
        }
        y = *(float *)((char *)this + 0x472c) + SBGeoVector2D(0.0f, -80.0f).m_y + y;
    }
    camera = origin;
    m_475c = zoom;
    *(bool *)((char *)this + 0x48d0) = false;
    picture.FUN_00611c80((SBPictureUnkDrawManager *)m_draw, surface);
    m_draw->FUN_005e5160(surface);
}

extern "C" int sprintf(char *, const char *, ...);
bool FUN_005f6400(const std::string &name);

// FUNCTION: GAME 0x00513670
void RHGame::FUN_00513670(void *)
{
    SBPictureTarga picture;
    char capture = *((char *)RHUnk00546050() + 0x16);
    if (capture)
        m_18->FUN_004da390(picture);
    else
    {
        picture.FUN_00611c80(*(SBPictureUnkDrawManager **)((char *)this + 0x10), 0);
        if (*((char *)RHUnk00546050() + 0x14))
            picture.FUN_00612d80(3, 3);
    }
    char filename[48];
    unsigned short index = 0;
    bool available;
    do
    {
        sprintf(filename,
            // STRING: GAME 0x006b0540
            "screen%03li.tga", (unsigned)index);
        available = !FUN_005f6400(std::string(filename));
        if (available)
            break;
        ++index;
    } while (index < 999);
    picture.SaveToFile(std::string(filename));
    picture.FUN_00611c50();
}

// FUNCTION: GAME 0x00513a60
void RHGame::FUN_00513a60(void *)
{
    memset((char *)this + 0x1960, 0, 10);
    memset((char *)this + 0x1860, 0, 0x100);
    m_68.FUN_00619cc0();
    m_68.FUN_005104d0(FUN_005104c0());
    ((SBThreadedInput *)*(void **)((char *)this + 0x0c))->CleanUpInputs();
}

// FUNCTION: GAME 0x00513090
void RHGame::FUN_00513090(void *)
{
    m_18->FUN_004da2f0();
    ((RHSound *)*(void **)((char *)this + 0x1c))->SetMode(RHsoundMenu);
    m_5e = 1;
    FUN_00512310();
}

// FUNCTION: GAME 0x005130c0
void RHGame::FUN_005130c0(void *event)
{
    m_59 = 1;
    g_unk0x006c12b6 = 1;
    void *actor = *(void **)((char *)event + 0x10);
    if (actor == 0)
        FUN_00510fc0(*(unsigned short *)((char *)this + 0x355c));
    else
    {
        RHGamePortraitCalls *portrait = ((RHGameSyncCalls *)this)->FUN_0050f140(actor);
        if (portrait)
            portrait->FUN_005d8f20(*(unsigned short *)((char *)this + 0x355c));
    }
}

// FUNCTION: GAME 0x00513150
void RHGame::FUN_00513150(void *event)
{
    m_59 = 0;
    g_unk0x006c12b6 = 0;
    void *actor = *(void **)((char *)event + 0x10);
    if (!actor)
        FUN_005110e0(*(unsigned short *)((char *)this + 0x355c));
    else
    {
        RHGamePortraitCalls *portrait = ((RHGameSyncCalls *)this)->FUN_0050f140(actor);
        if (portrait)
            portrait->FUN_005d8fa0(*(unsigned short *)((char *)this + 0x355c),
                ((RHEngineActionCalls *)m_18)->FUN_004d2300(actor, *(unsigned short *)((char *)this + 0x355c)));
    }
    FUN_005140b0();
}

// FUNCTION: GAME 0x005140b0
void RHGame::FUN_005140b0()
{
    unsigned count = (unsigned char)((RHGameSelectionArray *)((char *)g_pEngine + 0x493c))->Size();
    bool any = false;
    for (unsigned action = 0; action < 3; ++action)
    {
        for (unsigned index = 0; index < count; ++index)
        {
            if ((unsigned char)((RHEngineActionCalls *)m_18)->FUN_004d2300(
                ((RHGameSelectionArray *)((char *)g_pEngine + 0x493c))->Get(index), action))
                any = true;
        }
    }
    ((RHGameMenuText *)((char *)this + 0x23a4))->v21(any);
}

static inline bool RHGameHasSelectedActor(RHEngine *engine, RHElementActor *actor)
{
    if (actor)
        return engine->m_49f8.Unk004b8f80(actor, true) != -1;
    return engine->m_49f8.m_count != 0;
}

// FUNCTION: GAME 0x00514140
void RHGame::ResynchronizeAfterLoad()
{
    RHMessenger *messenger = RHUnk00546050();
    bool any = false;
    RHGameSyncCalls *game = (RHGameSyncCalls *)this;
    for (unsigned short index = 0;
         index < (unsigned char)((RHGameSelectionArray *)((char *)g_pEngine + 0x493c))->Size(); ++index)
    {
        RHGameActorView *actor = ((RHGameSelectionArray *)((char *)g_pEngine + 0x493c))->GetForPortrait(index);
        RHGamePortraitCalls *portrait = game->FUN_0050f140(actor);
        if (actor->FUN_004936e0() && portrait)
        {
            if (RHGameHasSelectedActor(m_18, (RHElementActor *)actor))
            {
                RHUnk00549250 message(15, actor);
                FUN_00513520(&message);
            }
            else
            {
                if (!RHGameHasSelectedActor(m_18, (RHElementActor *)actor) &&
                    actor->v51() > 0)
                {
                    RHUnk00549250 message(18, actor);
                    FUN_005134c0(&message);
                }
                else
                    actor->v53(actor->v51(), false, false);
            }
            portrait->FUN_005d9b10();
            for (unsigned short action = 0; action < 3; ++action)
            {
                bool enabled = *(unsigned *)((char *)actor + 0x514 + action * 4) != 0 ||
                               *(unsigned *)((char *)actor + 0x52c + action * 4) != 0;
                portrait->FUN_005d9ae0(action, enabled);
                any = any || enabled;
            }
        }
    }
    ((RHGameMenuText *)((char *)this + 0x23a4))->v21(any);
    FUN_00513b00(0);
    Process_MSG_SELECT_ACTION(&RHUnk00549250(22, 0, messenger->GetCurrentAction()));
    FUN_0050eca0(m_3558 && !m_355a);
    FUN_0050eb80(m_3559 && !m_355b);
    m_1ab0.SetWidgetEnabled(m_18->FUN_004c7cd0());
    m_1b7c.SetWidgetEnabled(m_18->FUN_004c7cf0());
    ((RHGame *)game)->UpdateInformationBars();
    if (m_5a)
    {
        bool hasMission = ((RHGameCampaignView *)g_unk0x6c07fc)->m_17c != 0;
        ((RHGameMenuText *)((char *)this + 0x21e4))->v21(hasMission);
        ((RHGameMenuText *)((char *)this + 0x22b0))->v21(!hasMission);
        if (hasMission)
        {
            FUN_00514670();
            game->FUN_005146f0();
        }
    }
    FUN_0053a830();
    m_54 = m_55;
}

// FUNCTION: GAME 0x00514470
unsigned RHGame::FUN_00514470()
{
    void **first = *(void ***)((char *)g_pEngine + 0x493c);
    unsigned count = (first == 0 ? 0 : *(void ***)((char *)g_pEngine + 0x4940) - first) & 0xff;
    for (unsigned action = 0; action < 3; ++action)
    {
        bool available = false;
        for (unsigned index = 0; index < count; ++index)
        {
            void *actor = (*(void ***)((char *)g_pEngine + 0x493c))[index & 0xff];
            RHEngine *engine = (RHEngine *)m_18;
            bool selected = actor ? engine->m_49f8.FindForward((RHElementActor *)actor) != -1
                                  : engine->m_49f8.m_count != 0;
            if (selected &&
                (char)((RHEngineActionCalls *)m_18)->FUN_004d2300(actor, action))
            {
                available = true;
                break;
            }
        }
        if (!available)
            return action;
    }
    return 0;
}

// STRING: GAME 0x006b0178
static const char *g_rhgameFile = "P:\\Robin Hood\\RHgame.cpp";

// FUNCTION: GAME 0x00514730
void RHGame::UpdateBlazons(RHMenuCampaignMap *map, RHMenuMissionDescription *description, RHMenuBuyBlazons *buy, bool flag)
{
    RHGameCampaignView *campaign = (RHGameCampaignView *)g_unk0x6c07fc;
    RHGameMission *mission = campaign->m_180;
    if (mission == 0)
    {
        SBAssert(0, "P:\\Robin Hood\\RHgame.cpp", 4165,
                 // STRING: GAME 0x006b055c
                 "ACHTUNG ! Couldn't update blazon number because the game is not running in campaign mode !");
        return;
    }
    if (m_5a)
    {
        RHGameMissionProfile *profile = mission->m_profile;
        if (profile->m_34 == 5)
        {
            int cost = profile->m_68;
            if ((unsigned)((RHUnk00452030 *)campaign)->Get(3) >= (unsigned)cost)
            {
                ((RHUnk00450b60 *)campaign)->Unk(3, -cost);
                campaign->FUN_00456540(true, mission);
                campaign->FUN_00453b70(mission);
                campaign->m_17c = 0;
                ((RHCampaign *)campaign)->DetermineAccessibleMissions();
                if (buy)
                    ((RHGameMenuCalls *)buy)->FUN_00544b30();
                if (description)
                    ((RHGameMenuCalls *)description)->FUN_00544b30();
                if (map)
                    ((RHGameMenuCalls *)map)->FUN_005283d0();
                FUN_0050e850();
            }
            else if (description)
                ((RHGameMenuCalls *)description)->FUN_00535950(campaign->FUN_004561d0(mission), campaign->FUN_00456230(mission), campaign->FUN_00456190(mission));
        }
        else
        {
            int cost = (int)profile->m_68 - (int)profile->m_6a;
            if ((unsigned)((RHUnk00452030 *)campaign)->Get(3) >= (unsigned)cost)
            {
                if (buy)
                    ((RHGameMenuCalls *)buy)->FUN_00544b30();
                if (description)
                    ((RHGameMenuCalls *)description)->FUN_00535950(0, 0, 0);
            }
        }
        if (m_29b0)
            m_29b0->FUN_005cc900(0);
    }
    else
    {
        RHGameMission *current = *(RHGameMission *volatile *)((char *)campaign + 0x178);
        RHGameMissionProfile *currentProfile = current->m_profile;
        int type = currentProfile->m_34;
        if (type == 1)
        {
            m_29b0->FUN_005cc900(0);
            if (((RHUnk00452030 *)campaign)->Get(3) >= mission->m_profile->m_68)
            {
                if (flag)
                    ((RHScriptBatchCalls *)campaign)->Unk004520e0(3, 0);
                else
                    ((RHScriptBatchCalls *)g_pEngine)->Unk004e3220(1);
            }
        }
        else if (type == 6)
        {
            RHGameMissionProfile *profile = mission->m_profile;
            int cost = (int)profile->m_68 - (int)profile->m_6a;
            if (flag && ((RHUnk00452030 *)campaign)->Get(3) >= mission->m_profile->m_68)
            {
                ((RHScriptBatchCalls *)campaign)->Unk004520e0(3, 0);
                campaign->FUN_00456540(true, mission);
                campaign->FUN_00453b70(mission);
            }
            else if ((unsigned)((RHUnk00452030 *)campaign)->Get(3) > (unsigned)cost)
            {
                int difference = ((RHUnk00452030 *)campaign)->Get(3) - cost;
                ((RHScriptBatchCalls *)campaign)->Unk004520e0(3, cost);
                m_29b0->FUN_005cc920(difference);
            }
            if (m_29b0)
                m_29b0->FUN_005cc900(0);
        }
    }
}

#include <stdlib.h>

// FUNCTION: GAME 0x005145b0
void RHGame::FUN_005145b0()
{
    RHEngine *engine = g_pEngine;
    RHCampaign *campaign = (RHCampaign *)g_unk0x6c07fc;
    std::vector<RHPCDescription *> *characters = campaign->FUN_004553f0();
    unsigned short count = campaign->GetNumberOfPeasantsToConvertToBlazons();
    unsigned index = 0;
    for (RHPCDescription **cursor = characters->begin(); cursor != characters->end(); ++cursor, ++index)
    {
        RHPCDescription *character = *cursor;
        if ((unsigned short)index < count)
        {
            if (rand() % 200 < *(short *)((char *)character + 0x14))
                campaign->FUN_00455b80(character);
            else
                campaign->FUN_00455b20(character);
            engine->FUN_004d8fd0(character);
        }
    }
    campaign->FUN_004559f0();
    unsigned short cost = *(unsigned short *)(**(char ***)((char *)campaign + 0x17c) + 0x70);
    ((RHUnk00450b60 *)campaign)->Unk(3, count / cost);
}

#include "RHPortraitQuickList.h"

// FUNCTION: GAME 0x00514670
void RHGame::FUN_00514670()
{
    RHCampaign *campaign = (RHCampaign *)g_unk0x6c07fc;
    if (m_57)
    {
        FUN_0050eca0(((RHGameCampaignView *)campaign)->FUN_00456190(((RHGameCampaignView *)campaign)->m_17c));
        RHGameMission *mission = ((RHGameCampaignView *)campaign)->m_180;
        unsigned short count = campaign->GetNumberOfPeasantsToConvertToBlazons();
        m_29b0->FUN_005cc900(count / *(unsigned short *)(*(char **)mission + 0x70));
    }
    else if (((RHGameCampaignView *)campaign)->m_17c)
        FUN_0050eca0((*(RHPortraitQuickList **)((char *)this + 0x29ac))->FUN_005dcfd0(*campaign->FUN_004553f0()));
}

// FUNCTION: GAME 0x005146f0
void RHGameSyncCalls::FUN_005146f0()
{
    if (!*(char *)((char *)this + 0x57) && ((RHGameCampaignView *)g_unk0x6c07fc)->m_17c)
    {
        RHPortraitQuickList *list = *(RHPortraitQuickList **)((char *)this + 0x29ac);
        if (list)
            list->FUN_005dd1d0(*(RHPortraitPCList *)((char *)g_pEngine + 0x49f8));
    }
}

#include "RHScriptListCore.h"

// FUNCTION: GAME 0x00514970
bool RHGame::FUN_00514970()
{
    bool ok = true;
    RHCampaign *campaign = (RHCampaign *)g_unk0x6c07fc;
    unsigned count = m_18->m_49f8.m_count;
    for (unsigned i = 0; i != count && ok == true; ++i)
    {
        RHPCDescription *description = static_cast<RHElementActorPC *>(m_18->m_49f8.Get((unsigned short)i))->m_5f8;
        ok = campaign->FUN_00455a40(description);
    }
    return ok;
}

// FUNCTION: GAME 0x00514ac0
void RHGameTextCalls::FUN_00514ac0(const std::wstring &text, unsigned duration)
{
    ((std::wstring *)((char *)this + 0x3564))->assign(text, 0, std::wstring::npos);
    *(unsigned *)((char *)this + 0x3574) = duration;
}

class RHGameTooltip
{
public:
    void Set(const std::wstring &value)
    {
        m_enabled = 1;
        m_text.assign(value, 0, std::wstring::npos);
    }
    void SetExternal(const std::wstring &value)
    {
        m_enabled = 1;
        typedef std::wstring &(std::wstring::*Assign)(const std::wstring &, unsigned, unsigned);
        Assign assign = &std::wstring::assign;
        (m_text.*assign)(value, 0, std::wstring::npos);
    }
    char m_enabled;
    char m_opaque[0x17];
    std::wstring m_text;
};

// FUNCTION: GAME 0x00514c50
void RHGame::FUN_00514c50()
{
    unsigned start;
    unsigned quit;
    if (m_5a == 1)
    {
        if (m_57 == 1)
        {
            start = 325;
            quit = 300;
        }
        else
        {
            start = 298;
            quit = 300;
        }
    }
    else
    {
        start = 293;
        quit = 292;
    }
    ((RHGameTooltip *)((char *)this + 0x27d8))->SetExternal(FUN_005e23d0(start));
    ((RHGameTooltip *)((char *)this + 0x28c4))->Set(FUN_005e23d0(quit));
}

// GLOBAL: GAME 0x006c0b48
RHUnk00514e10::Node *g_unk0x006c0b48;

// GLOBAL: GAME 0x006c0b4c
unsigned g_unk0x006c0b4c;

// FUNCTION: GAME 0x00514e10
int &RHUnk00514e10::FUN_00514e10(const int &key)
{
    Value value(key, 0);
    Pair result;
    result = FUN_00514ff0(value);
    return result.first.node->value.second;
}

// FUNCTION: GAME 0x00514e50
void RHUnk00514e10::FUN_00514e50()
{
    FUN_00514ec0(Iterator(m_head->left), Iterator(m_head));
    operator delete(m_head);
    m_head = 0;
    m_size = 0;
    {
        std::_Lockit lock;
        if (--g_unk0x006c0b4c == 0)
        {
            operator delete(g_unk0x006c0b48);
            g_unk0x006c0b48 = 0;
        }
    }
}

// FUNCTION: GAME 0x00514ec0
RHUnk00514e10::Iterator RHUnk00514e10::FUN_00514ec0(Iterator first, Iterator last)
{
    if (m_size != 0 && first.node == m_head->left && last.node == m_head)
    {
        std::_Lockit lock;
        Node *node = m_head->parent;
        {
            std::_Lockit inner;
            for (Node *next = node; next != g_unk0x006c0b48; node = next)
            {
                FUN_00515640(next->right);
                next = next->left;
                operator delete(node);
            }
        }
        Root() = g_unk0x006c0b48;
        m_size = 0;
        Leftmost() = m_head;
        Rightmost() = m_head;
        return begin();
    }
    while (first.node != last.node)
        FUN_00515120(first++);
    return first;
}

// FUNCTION: GAME 0x00514ff0
RHUnk00514e10::Pair RHUnk00514e10::FUN_00514ff0(const Value &value)
{
    Node *parent = m_head;
    Node *node = parent->parent;
    bool left = true;
    {
        std::_Lockit lock;
        while (node != g_unk0x006c0b48)
        {
            parent = node;
            left = value.first < node->value.first;
            node = left ? node->left : node->right;
        }
    }
    if (m_multi)
    {
        Pair result(FUN_005156d0(node, parent, value), true);
        return result;
    }
    Iterator previous(parent);
    if (left)
    {
        if (previous.node == m_head->left)
        {
            Pair result(FUN_005156d0(node, parent, value), true);
            return result;
        }
        previous.FUN_005159d0();
    }
    if (previous.node->value.first < value.first)
    {
        Pair result(FUN_005156d0(node, parent, value), true);
        return result;
    }
    Pair result(previous, false);
    return result;
}

inline void RHUnk00514e10::RotateLeft(Node *node)
{
    std::_Lockit lock;
    Node *right = node->right;
    node->right = right->left;
    if (right->left != g_unk0x006c0b48)
        right->left->parent = node;
    right->parent = node->parent;
    if (node == Root())
        Root() = right;
    else if (node == node->parent->left)
        node->parent->left = right;
    else
        node->parent->right = right;
    right->left = node;
    node->parent = right;
}

inline void RHUnk00514e10::RotateRight(Node *node)
{
    std::_Lockit lock;
    Node *left = node->left;
    node->left = left->right;
    if (left->right != g_unk0x006c0b48)
        left->right->parent = node;
    left->parent = node->parent;
    if (node == Root())
        Root() = left;
    else if (node == node->parent->right)
        node->parent->right = left;
    else
        node->parent->left = left;
    left->right = node;
    node->parent = left;
}

static inline RHUnk00514e10::Node *RHGameTreeMax(RHUnk00514e10::Node *node);
static inline RHUnk00514e10::Node *RHGameTreeMin(RHUnk00514e10::Node *node);

// FUNCTION: GAME 0x00515120
RHUnk00514e10::Iterator RHUnk00514e10::FUN_00515120(Iterator entry)
{
    Node *removed = (entry++).node;
    Node *original = removed;
    Node *replacement;
    std::_Lockit lock;
    if (Left(removed) == g_unk0x006c0b48)
        replacement = Right(removed);
    else if (Right(removed) == g_unk0x006c0b48)
        replacement = Left(removed);
    else
    {
        removed = RHGameTreeMin(Right(removed));
        replacement = Right(removed);
    }
    if (removed != original)
    {
        Parent(Left(original)) = removed;
        Left(removed) = Left(original);
        if (removed == Right(original))
            Parent(replacement) = removed;
        else
        {
            Parent(replacement) = Parent(removed);
            Left(Parent(removed)) = replacement;
            Right(removed) = Right(original);
            Parent(Right(original)) = removed;
        }
        if (Root() == original)
            Root() = removed;
        else if (Left(Parent(original)) == original)
            Left(Parent(original)) = removed;
        else
            Right(Parent(original)) = removed;
        Parent(removed) = Parent(original);
        std::swap(Color(removed), Color(original));
        removed = original;
    }
    else
    {
        Parent(replacement) = Parent(removed);
        if (Root() == original)
            Root() = replacement;
        else if (Left(Parent(original)) == original)
            Left(Parent(original)) = replacement;
        else
            Right(Parent(original)) = replacement;
        if (Leftmost() == original)
        {
            if (Right(original) == g_unk0x006c0b48)
                Leftmost() = Parent(original);
            else
                Leftmost() = RHGameTreeMin(replacement);
        }
        if (Rightmost() == original)
        {
            if (Left(original) == g_unk0x006c0b48)
                Rightmost() = Parent(original);
            else
                Rightmost() = RHGameTreeMax(replacement);
        }
    }
    if (Color(removed) == 1)
    {
        while (replacement != Root() && Color(replacement) == 1)
        {
            if (replacement == Left(Parent(replacement)))
            {
                Node *sibling = Right(Parent(replacement));
                if (Color(sibling) == 0)
                {
                    Color(sibling) = 1;
                    Color(Parent(replacement)) = 0;
                    RotateLeft(Parent(replacement));
                    sibling = Right(Parent(replacement));
                }
                if (Color(Left(sibling)) == 1 && Color(Right(sibling)) == 1)
                {
                    Color(sibling) = 0;
                    replacement = Parent(replacement);
                }
                else
                {
                    if (Color(Right(sibling)) == 1)
                    {
                        Color(Left(sibling)) = 1;
                        Color(sibling) = 0;
                        RotateRight(sibling);
                        sibling = Right(Parent(replacement));
                    }
                    Color(sibling) = Color(Parent(replacement));
                    Color(Parent(replacement)) = 1;
                    Color(Right(sibling)) = 1;
                    RotateLeft(Parent(replacement));
                    break;
                }
            }
            else
            {
                Node *sibling = Left(Parent(replacement));
                if (Color(sibling) == 0)
                {
                    Color(sibling) = 1;
                    Color(Parent(replacement)) = 0;
                    RotateRight(Parent(replacement));
                    sibling = Left(Parent(replacement));
                }
                if (Color(Right(sibling)) == 1 && Color(Left(sibling)) == 1)
                {
                    Color(sibling) = 0;
                    replacement = Parent(replacement);
                }
                else
                {
                    if (Color(Left(sibling)) == 1)
                    {
                        Color(Right(sibling)) = 1;
                        Color(sibling) = 0;
                        RotateLeft(sibling);
                        sibling = Left(Parent(replacement));
                    }
                    Color(sibling) = Color(Parent(replacement));
                    Color(Parent(replacement)) = 1;
                    Color(Left(sibling)) = 1;
                    RotateRight(Parent(replacement));
                    break;
                }
            }
        }
        Color(replacement) = 1;
    }
    operator delete(removed);
    --m_size;
    return entry;
}

// FUNCTION: GAME 0x00515640
void RHUnk00514e10::FUN_00515640(Node *node)
{
    std::_Lockit lock;
    for (Node *next = node; next != g_unk0x006c0b48; node = next)
    {
        FUN_00515640(next->right);
        next = next->left;
        operator delete(node);
    }
}

struct RHsoundGroup;
typedef std::pair<const unsigned long, RHsoundGroup *> RHGameFoldedPair;

namespace std
{
    void _Construct(RHGameFoldedPair *destination, const RHGameFoldedPair &value);
}

// FUNCTION: GAME 0x005156d0
RHUnk00514e10::Iterator RHUnk00514e10::FUN_005156d0(Node *node, Node *parent, const Value &value)
{
    std::_Lockit lock;
    Node *inserted = (Node *)operator new(sizeof(Node));
    inserted->parent = parent;
    inserted->color = 0;
    inserted->left = g_unk0x006c0b48;
    inserted->right = g_unk0x006c0b48;
    std::_Construct((RHGameFoldedPair *)&inserted->value, *(const RHGameFoldedPair *)&value);
    ++m_size;
    if (parent == m_head || node != g_unk0x006c0b48 || value.first < parent->value.first)
    {
        parent->left = inserted;
        if (parent == m_head)
        {
            Root() = inserted;
            Rightmost() = inserted;
        }
        else if (parent == Leftmost())
            Leftmost() = inserted;
    }
    else
    {
        parent->right = inserted;
        if (parent == Rightmost())
            Rightmost() = inserted;
    }
    for (node = inserted; node != Root() && node->parent->color == 0; )
    {
        if (node->parent == Left(node->parent->parent))
        {
            parent = node->parent->parent->right;
            if (parent->color == 0)
            {
                node->parent->color = 1;
                parent->color = 1;
                node->parent->parent->color = 0;
                node = node->parent->parent;
            }
            else
            {
                if (node == node->parent->right)
                {
                    node = node->parent;
                    RotateLeft(node);
                }
                node->parent->color = 1;
                node->parent->parent->color = 0;
                RotateRight(node->parent->parent);
            }
        }
        else
        {
            parent = node->parent->parent->left;
            if (parent->color == 0)
            {
                node->parent->color = 1;
                parent->color = 1;
                node->parent->parent->color = 0;
                node = node->parent->parent;
            }
            else
            {
                if (node == node->parent->left)
                {
                    node = node->parent;
                    RotateRight(node);
                }
                node->parent->color = 1;
                node->parent->parent->color = 0;
                RotateLeft(node->parent->parent);
            }
        }
    }
    Root()->color = 1;
    return Iterator(inserted);
}

struct RHGameTreeAccess
{
    static RHUnk00514e10::Node *&Left(RHUnk00514e10::Node *node) { return node->left; }
    static RHUnk00514e10::Node *&Right(RHUnk00514e10::Node *node) { return node->right; }
    static RHUnk00514e10::Node *&Parent(RHUnk00514e10::Node *node) { return node->parent; }
    static int &Color(RHUnk00514e10::Node *node) { return node->color; }
    static RHUnk00514e10::Node *Max(RHUnk00514e10::Node *node)
    {
        std::_Lockit inner;
        while (Right(node) != g_unk0x006c0b48)
            node = Right(node);
        return node;
    }
};

// FUNCTION: GAME 0x005159d0
void RHUnk00514e10::Iterator::FUN_005159d0()
{
    std::_Lockit lock;
    if (RHGameTreeAccess::Color(node) == 0 && RHGameTreeAccess::Parent(RHGameTreeAccess::Parent(node)) == node)
        node = RHGameTreeAccess::Right(node);
    else if (RHGameTreeAccess::Left(node) != g_unk0x006c0b48)
        node = RHGameTreeAccess::Max(RHGameTreeAccess::Left(node));
    else
    {
        RHUnk00514e10::Node *parent;
        while (node == RHGameTreeAccess::Left(parent = RHGameTreeAccess::Parent(node)))
            node = parent;
        node = parent;
    }
}

static inline RHUnk00514e10::Node *RHGameTreeMax(RHUnk00514e10::Node *node)
{
    std::_Lockit lock;
    while (node->right != g_unk0x006c0b48)
        node = node->right;
    return node;
}

static inline RHUnk00514e10::Node *RHGameTreeMin(RHUnk00514e10::Node *node)
{
    std::_Lockit lock;
    while (node->left != g_unk0x006c0b48)
        node = node->left;
    return node;
}

// FUNCTION: GAME 0x00515a90
void RHUnk00514e10::Iterator::FUN_00515a90()
{
    std::_Lockit lock;
    if (node->right != g_unk0x006c0b48)
        node = RHGameTreeMin(node->right);
    else
    {
        Node *parent;
        while (node == (parent = node->parent)->right)
            node = parent;
        if (node->right != parent)
            node = parent;
    }
}

#include "SBUIRenderer.h"
#include "RHPortraitAnimated.h"
#include "RHPortraitWidgetInput.h"

RHPortraitWidgetEvent *RHGameWidgetLifetimeBase::MakeButtonRelease(const RHPortraitWidgetInput &input)
{
    int type = m_event.type;
    if ((input.flags & 1) || (m_0a && input.shortcuts->FUN_0060e240(m_0a) == 2))
        type = 2;
    else if ((input.flags & 8) || (m_0a && input.shortcuts->FUN_0060e240(m_0a) == 3))
        type = 3;
    return MakeWidgetEvent(type);
}

template<> int RHGameLifetime00516430::HitTestButton(const SBGeoPoint2D &point)
{
    SBGeoBoundingBox2D &box = WidgetBounds();
    return box.FUN_006083b0(point) && m_renderer.FUN_0060d890(point.Unk005fc110(box.m_p0));
}

int RHGameLifetime00516c50::HitTestButton(const SBGeoPoint2D &point)
{
    SBGeoBoundingBox2D &box = WidgetBounds();
    return box.FUN_006083b0(point) && m_renderer.FUN_0060d890(point.Unk005fc110(box.m_p0));
}

void RHGameLifetime00515b40::DrawWidget()
{
    m_renderer.FUN_0060dae0(WidgetState());
}

unsigned RHGameLifetime00515b40::SelectWidgetResource(unsigned id)
{
    unsigned previous = m_renderer.m_surfaces[m_renderer.m_48 & 1];
    unsigned current = id == 255 ? 0 : m_renderer.FUN_0060db80(id);
    if (current == (unsigned)-1)
        return 3;
    if (previous != current)
        return current == 0 ? 2 : 1;
    return 0;
}

int RHGameLifetime00515d30::WidgetState()
{
    if (!m_04)
        return 0;
    int result;
    switch (m_state)
    {
    case 2:
    case 3: result = 3; break;
    case 1: result = 2; break;
    default: result = 1; break;
    }
    if (result == 1 && !m_06)
        result = 255;
    return result;
}

void RHGameLifetime00515d30::SetWidgetResource(long id)
{
    m_renderer.FUN_0060d550(id);
}

RHPortraitWidgetEvent *RHGameLifetime00515d30::LeaveWidget(const RHPortraitWidgetInput &)
{
    return MakeWidgetEvent(1);
}

RHPortraitWidgetEvent *RHGameLifetime00515d30::EnterWidget(const RHPortraitWidgetInput &)
{
    return MakeWidgetEvent(0);
}

RHPortraitWidgetEvent *RHGameLifetime00515d30::ReleaseWidgetButton(const RHPortraitWidgetInput &input)
{
    int type = m_event.type;
    if ((input.flags & 1) || (m_0a && input.shortcuts->FUN_0060e240(m_0a) == 2))
        type = 2;
    else if ((input.flags & 8) || (m_0a && input.shortcuts->FUN_0060e240(m_0a) == 3))
        type = 3;
    return MakeWidgetEvent(type);
}

RHPortraitWidgetEvent *RHGameLifetime00515d30::PressWidgetButton(const RHPortraitWidgetInput &)
{
    return MakeWidgetEvent(0);
}

RHPortraitWidgetEvent *RHGameLifetime00515d30::OtherWidgetButton(const RHPortraitWidgetInput &)
{
    return MakeWidgetEvent(4);
}

bool RHGameLifetime00515d30::ContainsWidgetInput(const RHPortraitWidgetInput &input)
{
    return ContainsWidgetPoint(input.point);
}

long RHGameLifetime00515d30::WidgetResource()
{
    return m_renderer.m_widgetResource;
}

bool RHGameLifetime00515d30::SetWidgetEnabled(char enabled)
{
    if (enabled == 1)
    {
        if (!m_04)
        {
            m_state = 0;
            m_04 = true;
            return true;
        }
    }
    else if (!enabled)
        m_event.type = 4;
    m_04 = enabled != 0;
    return true;
}

inline RHPortraitWidgetEvent *RHGameLifetime00515d30::ProcessInput(const RHPortraitWidgetInput &input)
{
    if (!m_04)
    {
        if (m_08 && ContainsWidgetInput(input) && m_renderer.FUN_0060db80(0))
        {
            RHPortraitWidgetEvent *event = &m_event;
            m_event.next = 0;
            m_event.widget = this;
            m_event.value = 0;
            event->type = 18;
            return event;
        }
        return 0;
    }
    if (m_0a)
    {
        if (input.shortcuts->FUN_0060e240(m_0a) == 1)
        {
            m_state = 3;
            return PressWidgetButton(input);
        }
        if (input.shortcuts->FUN_0060e240(m_0a) == 2 || input.shortcuts->FUN_0060e240(m_0a) == 3)
        {
            m_state = 2;
            return ReleaseWidgetButton(input);
        }
    }
    if (ContainsWidgetInput(input))
    {
        if (input.flags & 0x40)
        {
            m_state = 3;
            return PressWidgetButton(input);
        }
        if (!(input.flags & 9))
        {
            if (!(input.flags & 0x12))
            {
                if (m_05 == 1)
                {
                    m_state = 1;
                    return EnterWidget(input);
                }
            }
            else
            {
                m_state = 1;
                return OtherWidgetButton(input);
            }
        }
        else
        {
            m_state = 2;
            return ReleaseWidgetButton(input);
        }
    }
    else if (m_state)
    {
        m_state = 0;
        return LeaveWidget(input);
    }
    return 0;
}

RHPortraitWidgetEvent *RHGameLifetime00515d30::HandleWidget(const RHPortraitWidgetInput &input)
{
    return ProcessInput(input);
}

int RHGameLifetime00515f00::WidgetState()
{
    return m_04 != 1 ? 255 : 0;
}

struct RHGameWidgetInput
{
    undefined m_00[0x0a];
    unsigned short flags;
    SBUIUnk0060e1b0 *shortcuts;
};

struct RHGameWidgetEvent;

class RHGameWidgetDispatch
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual unsigned v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual RHGameWidgetEvent *v14(const RHGameWidgetInput &input);
    virtual RHGameWidgetEvent *v15(const RHGameWidgetInput &input);
    virtual RHGameWidgetEvent *v16(const RHGameWidgetInput &input);
    virtual RHGameWidgetEvent *v17(const RHGameWidgetInput &input);
    virtual RHGameWidgetEvent *v18(const RHGameWidgetInput &input);
    virtual bool v19(const RHGameWidgetInput &input);
};

class RHUnk00515bf0 : public RHGameWidgetView
{
public:
    void FUN_00515ba0();
    RHGameWidgetEvent *FUN_00515bf0(void *);
    RHGameWidgetEvent *FUN_00515c10(void *);
};

// SYNTHETIC: GAME 0x00515b40
// ??1RHGameLifetime00515b40@@UAE@XZ

// FUNCTION: GAME 0x00515ba0
void RHUnk00515bf0::FUN_00515ba0()
{
    ((SBUIUnk0060dae0 *)((char *)this + 0x80))->FUN_0060dae0(((RHGameWidgetDispatch *)this)->v9());
}

// FUNCTION: GAME 0x00515bc0
void RHGameWidgetLifetimeBase::SetWidgetPosition(const SBGeoPoint2D &position)
{
    FUN_0060d290(position);
    ((RHGameWidgetRendererCalls *)((char *)this + 0x80))->FUN_0060d780(position);
}

// FUNCTION: GAME 0x00515bf0
RHGameWidgetEvent *RHUnk00515bf0::FUN_00515bf0(void *)
{
    RHGameWidgetEvent *event = &m_event;
    m_event.next = 0;
    m_event.widget = this;
    event->type = 0;
    m_event.value = 0;
    return event;
}

// FUNCTION: GAME 0x00515c10
RHGameWidgetEvent *RHUnk00515bf0::FUN_00515c10(void *)
{
    RHGameWidgetEvent *event = &m_event;
    m_event.next = 0;
    m_event.widget = this;
    event->type = 4;
    m_event.value = 0;
    return event;
}

class RHUnk00515c30 : public RHGameWidgetView
{
public:
    int FUN_00515c30();
    int FUN_00515ef0();
    int FUN_00515c90(const SBGeoPoint2D &point);
    RHGameWidgetEvent *FUN_00515d90(const RHGameWidgetInput &input);
};

// FUNCTION: GAME 0x00515c30
int RHUnk00515c30::FUN_00515c30()
{
    if (!m_04)
        return 0;
    int result;
    switch (m_7c)
    {
    case 2:
    case 3: result = 3; break;
    case 1: result = 2; break;
    case 0: result = 1; break;
    }
    if (result == 1 && !m_06)
        result = 255;
    return result;
}

// FUNCTION: GAME 0x00515c90
int RHUnk00515c30::FUN_00515c90(const SBGeoPoint2D &point)
{
    SBGeoBoundingBox2D &box = *(SBGeoBoundingBox2D *)((char *)this + 0x30);
    if (box.FUN_006083b0(point) &&
        ((RHGameWidgetRendererCalls *)((char *)this + 0x80))->FUN_0060d890(point.Unk005fc110(*(SBGeoPoint2D *)&box)))
        return true;
    return false;
}

// SYNTHETIC: GAME 0x00515d30
// ??1RHGameLifetime00515d30@@UAE@XZ

// FUNCTION: GAME 0x00515d90
RHGameWidgetEvent *RHUnk00515c30::FUN_00515d90(const RHGameWidgetInput &input)
{
    RHGameWidgetDispatch *widget = (RHGameWidgetDispatch *)this;
    if (!m_04)
    {
        if (*((char *)this + 8) && widget->v19(input) &&
            ((SBUIUnk0060dae0 *)((char *)this + 0x80))->FUN_0060db80(0))
        {
            RHGameWidgetEvent *event = &m_event;
            m_event.next = 0;
            m_event.widget = this;
            m_event.value = 0;
            event->type = 18;
            return event;
        }
        return 0;
    }
    if (*(unsigned short *)((char *)this + 0x0a))
    {
        if (input.shortcuts->FUN_0060e240(*(unsigned short *)((char *)this + 0x0a)) == 1)
        {
            m_7c = 3;
            return widget->v17(input);
        }
        if (input.shortcuts->FUN_0060e240(*(unsigned short *)((char *)this + 0x0a)) == 2 ||
            input.shortcuts->FUN_0060e240(*(unsigned short *)((char *)this + 0x0a)) == 3)
        {
            m_7c = 2;
            return widget->v16(input);
        }
    }
    if (widget->v19(input))
    {
        if (input.flags & 0x40)
        {
            m_7c = 3;
            return widget->v17(input);
        }
        if (!(input.flags & 9))
        {
            if (!(input.flags & 0x12))
            {
                if (m_05 == 1)
                {
                    m_7c = 1;
                    return widget->v15(input);
                }
            }
            else
            {
                m_7c = 1;
                return widget->v18(input);
            }
        }
        else
        {
            m_7c = 2;
            return widget->v16(input);
        }
    }
    else if (m_7c)
    {
        m_7c = 0;
        return widget->v14(input);
    }
    return 0;
}

// FUNCTION: GAME 0x00515ef0
int RHUnk00515c30::FUN_00515ef0()
{
    return m_04 != 1 ? 255 : 0;
}

class RHUnk00515f80 : public RHGameWidgetView
{
public:
    unsigned FUN_00515f80(unsigned id);
};

// SYNTHETIC: GAME 0x00515f00
// ??1RHGameLifetime00515f00@@UAE@XZ

// FUNCTION: GAME 0x00515f60
void RHGameLifetime00517300::DrawWidget()
{
    m_renderer.FUN_005cb270(WidgetState());
}

// FUNCTION: GAME 0x00515f80
unsigned RHUnk00515f80::FUN_00515f80(unsigned id)
{
    SBUIUnk0060d530 *renderer = (SBUIUnk0060d530 *)((char *)this + 0x80);
    unsigned previous = ((unsigned *)((char *)renderer + 0x40))[(*(unsigned *)((char *)renderer + 0x48)) & 1];
    unsigned current = id == 255 ? 0 : renderer->FUN_0060d500(id);
    if (current == (unsigned)-1)
        return 3;
    if (previous != current)
        return current == 0 ? 2 : 1;
    return 0;
}

class RHUnk00516020 : public RHGameWidgetView
{
public:
    RHGameWidgetEvent *FUN_00516020(const RHGameWidgetInput &input);
};

// SYNTHETIC: GAME 0x00515fd0
// ??0RHGameLifetime00515fd0@@QAE@XZ

// FUNCTION: GAME 0x00516020
RHGameWidgetEvent *RHUnk00516020::FUN_00516020(const RHGameWidgetInput &input)
{
    if (m_04)
    {
        SBGeoBoundingBox2D &box = *(SBGeoBoundingBox2D *)((char *)this + 0x30);
        if (box.FUN_006083b0(*(SBGeoPoint2D *)&input) == 1 &&
            ((RHGameWidgetRendererCalls *)((char *)this + 0x80))->FUN_0060d890(
                ((SBGeoPoint2D *)&input)->Unk005fc110(*(SBGeoPoint2D *)&box)) == 1)
        {
            if (!(input.flags & 1))
            {
                RHGameWidgetEvent *event = &m_event;
                m_event.next = 0;
                m_event.value = 0;
                m_event.widget = this;
                event->type = 0;
                return event;
            }
        }
        else if (!*(unsigned short *)((char *)this + 0x0a) ||
            input.shortcuts->FUN_0060e240(*(unsigned short *)((char *)this + 0x0a)) != 2)
        {
            m_7c = 0;
            return 0;
        }
        RHGameWidgetEvent *event = &m_event;
        if (m_event.type != 2 && m_event.type != 7)
        {
            m_event.next = 0;
            m_event.value = 0;
            m_event.widget = this;
            event->type = 2;
            return event;
        }
        m_event.next = 0;
        m_event.value = 0;
        m_event.widget = this;
        event->type = 7;
        return event;
    }
    return 0;
}

class RHUnk00516200 : public RHGameWidgetView
{
public:
    RHGameWidgetEvent *FUN_00516200(const RHGameWidgetInput &input);
};

// SYNTHETIC: GAME 0x00516150
// ??0RHGameLifetime005161a0@@QAE@XZ

// SYNTHETIC: GAME 0x005161a0
// ??1RHGameLifetime005161a0@@UAE@XZ

// FUNCTION: GAME 0x00516200
RHGameWidgetEvent *RHUnk00516200::FUN_00516200(const RHGameWidgetInput &input)
{
    if (m_04)
    {
        SBGeoBoundingBox2D &box = *(SBGeoBoundingBox2D *)((char *)this + 0x30);
        if (box.FUN_006083b0(*(SBGeoPoint2D *)&input) == 1 &&
            ((RHGameWidgetRendererCalls *)((char *)this + 0x80))->FUN_0060d890(
                ((SBGeoPoint2D *)&input)->Unk005fc110(*(SBGeoPoint2D *)&box)) == 1)
        {
            if (!(input.flags & 1))
            {
                RHGameWidgetEvent *event = &m_event;
                m_event.next = 0;
                m_event.value = 0;
                m_event.widget = this;
                event->type = 0;
                return event;
            }
        }
        else if (!*(unsigned short *)((char *)this + 0x0a) ||
            input.shortcuts->FUN_0060e240(*(unsigned short *)((char *)this + 0x0a)) != 2)
        {
            m_7c = 0;
            return 0;
        }
        RHGameWidgetEvent *event = &m_event;
        if (m_event.type != 2 && m_event.type != 7)
        {
            m_event.next = 0;
            m_event.value = 0;
            m_event.widget = this;
            event->type = 2;
            return event;
        }
        m_event.next = 0;
        m_event.value = 0;
        m_event.widget = this;
        event->type = 7;
        return event;
    }
    return 0;
}

class RHUnk00516330 : public RHGameWidgetView
{
public:
    int FUN_00516390(const SBGeoPoint2D &point);
    RHGameWidgetEvent *FUN_00516490(const RHGameWidgetInput &input);
};

// FUNCTION: GAME 0x00516330
template<> int RHGameLifetime00516430::WidgetState()
{
    if (!m_04)
        return 0;
    int result;
    switch (m_state)
    {
    case 2:
    case 3: result = 3; break;
    case 1: result = 2; break;
    case 0: result = 1; break;
    }
    if (result == 1 && !m_06)
        result = 255;
    return result;
}

// FUNCTION: GAME 0x00516390
int RHUnk00516330::FUN_00516390(const SBGeoPoint2D &point)
{
    SBGeoBoundingBox2D &box = *(SBGeoBoundingBox2D *)((char *)this + 0x30);
    if (box.FUN_006083b0(point) &&
        ((RHGameWidgetRendererCalls *)((char *)this + 0x80))->FUN_0060d890(point.Unk005fc110(*(SBGeoPoint2D *)&box)))
        return true;
    return false;
}

// SYNTHETIC: GAME 0x00516430
// ??1?$SBWidgetButton@VRHGameRenderer0060da10@@@@UAE@XZ

// FUNCTION: GAME 0x00516490
RHGameWidgetEvent *RHUnk00516330::FUN_00516490(const RHGameWidgetInput &input)
{
    RHGameWidgetDispatch *widget = (RHGameWidgetDispatch *)this;
    if (!m_04)
    {
        if (*((char *)this + 8) && widget->v19(input) &&
            ((SBUIUnk0060d530 *)((char *)this + 0x80))->FUN_0060d500(0))
        {
            RHGameWidgetEvent *event = &m_event;
            m_event.next = 0;
            m_event.widget = this;
            m_event.value = 0;
            event->type = 18;
            return event;
        }
        return 0;
    }
    if (*(unsigned short *)((char *)this + 0x0a))
    {
        if (input.shortcuts->FUN_0060e240(*(unsigned short *)((char *)this + 0x0a)) == 1)
        {
            m_7c = 3;
            return widget->v17(input);
        }
        if (input.shortcuts->FUN_0060e240(*(unsigned short *)((char *)this + 0x0a)) == 2 ||
            input.shortcuts->FUN_0060e240(*(unsigned short *)((char *)this + 0x0a)) == 3)
        {
            m_7c = 2;
            return widget->v16(input);
        }
    }
    if (widget->v19(input))
    {
        if (input.flags & 0x40)
        {
            m_7c = 3;
            return widget->v17(input);
        }
        if (!(input.flags & 9))
        {
            if (!(input.flags & 0x12))
            {
                if (m_05 == 1)
                {
                    m_7c = 1;
                    return widget->v15(input);
                }
            }
            else
            {
                m_7c = 1;
                return widget->v18(input);
            }
        }
        else
        {
            m_7c = 2;
            return widget->v16(input);
        }
    }
    else if (m_7c)
    {
        m_7c = 0;
        return widget->v14(input);
    }
    return 0;
}

// FUNCTION: GAME 0x005165f0
template<> int RHGameLifetime00516750::WidgetState()
{
    if (!m_04)
        return 0;
    int result;
    switch (m_state)
    {
    case 5: if (m_05 == 1) return 2; result = 1; break;
    case 6:
    case 7: result = 1; break;
    case 8: if (m_05 == 1) return 4; result = 3; break;
    case 9:
    case 10: result = 3; break;
    }
    if ((result == 1 || result == 3) && m_06 != 1)
        result = 255;
    return result;
}

// FUNCTION: GAME 0x00516670
template<> RHPortraitWidgetEvent *RHGameLifetime00516750::ReleaseWidgetButton(const RHPortraitWidgetInput &)
{
    RHPortraitWidgetEvent *event = &m_event;
    if (event->type != 2 && event->type != 7)
        event->type = 2;
    else
        event->type = 7;
    m_event.value = m_selected == 1;
    m_event.next = 0;
    m_event.widget = this;
    return event;
}

// FUNCTION: GAME 0x005166b0
template<> int RHGameLifetime00516750::HitTestButton(const SBGeoPoint2D &point)
{
    SBGeoBoundingBox2D &box = *(SBGeoBoundingBox2D *)((char *)this + 0x30);
    if (box.FUN_006083b0(point) &&
        ((RHGameWidgetRendererCalls *)((char *)this + 0x80))->FUN_0060d890(point.Unk005fc110(*(SBGeoPoint2D *)&box)))
        return true;
    return false;
}

// SYNTHETIC: GAME 0x00516750
// ??1?$SBWidgetToggleButton@VRHGameRenderer0060da10@@@@UAE@XZ

// FUNCTION: GAME 0x005167b0
RHGameWidgetEvent *RHUnk005165f0::FUN_005167b0(const RHGameWidgetInput &input)
{
    RHGameWidgetDispatch *widget = (RHGameWidgetDispatch *)this;
    if (!m_04)
    {
        if (*((char *)this + 8) && widget->v19(input) &&
            ((SBUIUnk0060d530 *)((char *)this + 0x80))->FUN_0060d500(0))
        {
            m_event.next = 0;
            RHGameWidgetEvent *event = &m_event;
            m_event.value = 0;
            m_event.widget = this;
            event->type = 18;
            return event;
        }
        return 0;
    }
    if (*(unsigned short *)((char *)this + 0x0a))
    {
        if (input.shortcuts->FUN_0060e240(*(unsigned short *)((char *)this + 0x0a)) == 1)
        {
            if (!m_cc)
                m_7c = 10;
            else
                m_7c = 7;
            return widget->v17(input);
        }
        if (input.shortcuts->FUN_0060e240(*(unsigned short *)((char *)this + 0x0a)) == 2 ||
            input.shortcuts->FUN_0060e240(*(unsigned short *)((char *)this + 0x0a)) == 3)
        {
            if (!m_cc)
            {
                m_cc = 1;
                m_7c = 9;
            }
            else
            {
                m_cc = 0;
                m_7c = 6;
            }
            return widget->v16(input);
        }
    }
    if (widget->v19(input))
    {
        if (input.flags & 0x40)
        {
            if (!m_cc)
                m_7c = 7;
            else
                m_7c = 10;
            return widget->v17(input);
        }
        if (input.flags & 8)
        {
            RHGameWidgetEvent *event = &m_event;
            m_event.value = m_cc == 1;
            m_event.next = 0;
            m_event.widget = this;
            event->type = 7;
            return event;
        }
        if (input.flags & 1)
        {
            if (!m_cc)
            {
                m_cc = 1;
                m_7c = 9;
            }
            else
            {
                m_cc = 0;
                m_7c = 6;
            }
            return widget->v16(input);
        }
        if (!(input.flags & 0x12))
        {
            if (m_05 == 1)
            {
                if (!m_cc)
                    m_7c = 5;
                else
                    m_7c = 8;
                return widget->v15(input);
            }
        }
        else
            return widget->v18(input);
    }
    if (m_7c == 5 || m_7c == 7)
        m_7c = 6;
    if (m_7c == 8 || m_7c == 10)
        m_7c = 9;
    return 0;
}

class RHUnk00516b50 : public RHGameWidgetView
{
public:
    RHGameWidgetEvent *FUN_00516ae0(const RHGameWidgetInput &input);
    int FUN_00516bb0(const SBGeoPoint2D &point);
};

// SYNTHETIC: GAME 0x00516a60
// ??1?$SBWidgetRendered@VRHUIRendererBlinking@@@@UAE@XZ

// FUNCTION: GAME 0x00516ac0
template<> void RHGameLifetime00516a60::DrawWidget()
{
    m_renderer.FUN_005c9320(WidgetState());
}

// FUNCTION: GAME 0x00516ae0
RHGameWidgetEvent *RHUnk00516b50::FUN_00516ae0(const RHGameWidgetInput &input)
{
    if ((input.flags & 1) || (*(unsigned short *)((char *)this + 0x0a) &&
        input.shortcuts->FUN_0060e240(*(unsigned short *)((char *)this + 0x0a)) == 2))
        m_event.type = 2;
    else if ((input.flags & 8) || (*(unsigned short *)((char *)this + 0x0a) &&
        input.shortcuts->FUN_0060e240(*(unsigned short *)((char *)this + 0x0a)) == 3))
        m_event.type = 3;
    m_event.next = 0;
    m_event.widget = this;
    m_event.value = 0;
    return &m_event;
}

// FUNCTION: GAME 0x00516b50
int RHGameLifetime00516c50::WidgetState()
{
    if (!m_04)
        return 0;
    int result;
    switch (m_state)
    {
    case 2:
    case 3: result = 3; break;
    case 1: result = 2; break;
    case 0: result = 1; break;
    }
    if (result == 1 && !m_06)
        result = 255;
    return result;
}

// FUNCTION: GAME 0x00516bb0
int RHUnk00516b50::FUN_00516bb0(const SBGeoPoint2D &point)
{
    SBGeoBoundingBox2D &box = *(SBGeoBoundingBox2D *)((char *)this + 0x30);
    if (box.FUN_006083b0(point) &&
        ((RHGameWidgetRendererCalls *)((char *)this + 0x80))->FUN_0060d890(point.Unk005fc110(*(SBGeoPoint2D *)&box)))
        return true;
    return false;
}

// SYNTHETIC: GAME 0x00516c50
// ??1RHGameLifetime00516c50@@UAE@XZ

// FUNCTION: GAME 0x00516cb0
void RHGameLifetime005174a0::DrawWidget()
{
    m_renderer.Render(WidgetState());
}

// FUNCTION: GAME 0x00516cd0
unsigned RHGameLifetime005174a0::SelectWidgetResource(unsigned id)
{
    SBUIUnk0060dae0 *renderer = (SBUIUnk0060dae0 *)((char *)this + 0x80);
    unsigned previous = ((unsigned *)((char *)renderer + 0x40))[(*(unsigned *)((char *)renderer + 0x48)) & 1];
    unsigned current = id == 255 ? 0 : renderer->FUN_0060db80(id);
    if (current == (unsigned)-1)
        return 3;
    if (previous != current)
        return current == 0 ? 2 : 1;
    return 0;
}

// FUNCTION: GAME 0x00516d20
int RHGameLifetime00517630::WidgetState()
{
    if (!m_04)
        return 0;
    int result;
    switch (m_state)
    {
    case 2:
    case 3: result = 3; break;
    case 1: result = 2; break;
    case 0: result = 1; break;
    }
    if (result == 1 && !m_06)
        result = 255;
    return result;
}

// FUNCTION: GAME 0x00516d80
int RHGameLifetime00517630::HitTestButton(const SBGeoPoint2D &point)
{
    SBGeoBoundingBox2D &box = *(SBGeoBoundingBox2D *)((char *)this + 0x30);
    if (box.FUN_006083b0(point) &&
        ((RHGameWidgetRendererCalls *)((char *)this + 0x80))->FUN_0060d890(point.Unk005fc110(*(SBGeoPoint2D *)&box)))
        return true;
    return false;
}

// FUNCTION: GAME 0x00516e20
RHGameLifetime00516e20::~RHGameLifetime00516e20()
{
}

// FUNCTION: GAME 0x00516e80
bool RHGameWidgetLifetimeBase::SetButtonResource(long resource)
{
    return ((SBUIUnk0060d530 *)((char *)this + 0x80))->FUN_0060d550(resource);
}

// FUNCTION: GAME 0x00516ea0
bool RHGameLifetime00517630::SetWidgetEnabled(char enabled)
{
    if (enabled == 1)
    {
        if (!m_04)
        {
            m_state = 0;
            m_04 = enabled;
            return enabled;
        }
    }
    else if (!enabled)
        m_event.type = 4;
    m_04 = enabled;
    return true;
}

// FUNCTION: GAME 0x00516ed0
RHPortraitWidgetEvent *RHGameLifetime00517630::ReleaseWidgetButton(const RHPortraitWidgetInput &input)
{
    RHMessenger *messenger = RHUnk00546050();
    RHUnk5490f0 *message = m_d8;
    if (message)
        messenger->RHUnk005460c0(*message);
    if ((input.flags & 1) || (*(unsigned short *)((char *)this + 0x0a) &&
        input.shortcuts->FUN_0060e240(*(unsigned short *)((char *)this + 0x0a)) == 2))
        m_event.type = 2;
    else if ((input.flags & 8) || (*(unsigned short *)((char *)this + 0x0a) &&
        input.shortcuts->FUN_0060e240(*(unsigned short *)((char *)this + 0x0a)) == 3))
        m_event.type = 3;
    m_event.next = 0;
    m_event.widget = this;
    m_event.value = 0;
    return &m_event;
}

// FUNCTION: GAME 0x00516f60
RHPortraitWidgetEvent *RHGameLifetime00517630::OtherWidgetButton(const RHPortraitWidgetInput &)
{
    RHMessenger *messenger = RHUnk00546050();
    RHUnk5490f0 *message = m_e0;
    if (message)
        messenger->RHUnk005460c0(*message);
    RHPortraitWidgetEvent *event = &m_event;
    m_event.next = 0;
    m_event.widget = this;
    m_event.value = 0;
    event->type = 4;
    return event;
}

static inline unsigned RHGameWidgetAnimatedComparison(SBUIUnk0060dae0 *renderer, unsigned id)
{
    unsigned previous = ((unsigned *)((char *)renderer + 0x40))[(*(unsigned *)((char *)renderer + 0x48)) & 1];
    unsigned current = id == 255 ? 0 : renderer->FUN_0060db80(id);
    if (current == (unsigned)-1)
        return 3;
    if (previous != current)
        return current == 0 ? 2 : 1;
    return 0;
}

// FUNCTION: GAME 0x00516fa0
unsigned RHGameLifetime00517630Area::SelectWidgetResource(unsigned id)
{
    if (m_e4 != 0)
        return 1;
    return RHGameWidgetAnimatedComparison((SBUIUnk0060dae0 *)((char *)this + 0x80), id);
}

// FUNCTION: GAME 0x00517000
void RHGameLifetime00517630Area::DrawWidget()
{
    SBGeoBoundingBox2D &bounds = m_e8;
    if (bounds.Unk00608f30() &&
        bounds.Width() > 0.0f &&
        bounds.Height() > 0.0f)
        ((RHMobileUnk00607da0 *)((char *)this + 0x30))->FUN_00607da0((const RHMobileUnk00607da0 &)
            bounds.FUN_006090d0(SBGeoVector2D((float)m_e4, 0.0f)));
    if (m_e4)
    {
        if (m_e4 > m_e6)
            m_e4 -= m_e6;
        else
        {
            m_e4 = 0;
            m_e6 = 0;
            bounds.FUN_00607d90();
        }
    }
    m_renderer.SetCounter(m_e4);
    m_renderer.Render(WidgetState());
}

template<> RHPortraitWidgetEvent *RHGameLifetime00516430::HandleWidget(const RHPortraitWidgetInput &input)
{
    return (RHPortraitWidgetEvent *)((RHUnk00516330 *)this)->FUN_00516490((const RHGameWidgetInput &)input);
}

RHPortraitWidgetEvent *RHGameLifetime00516c50::HandleWidget(const RHPortraitWidgetInput &input)
{
    return (RHPortraitWidgetEvent *)((RHUnk00516330 *)this)->FUN_00516490((const RHGameWidgetInput &)input);
}

template<> RHPortraitWidgetEvent *RHGameLifetime00516750::HandleWidget(const RHPortraitWidgetInput &input)
{
    return (RHPortraitWidgetEvent *)((RHUnk005165f0 *)this)->FUN_005167b0((const RHGameWidgetInput &)input);
}

RHPortraitWidgetEvent *RHGameLifetime00517630::HandleWidget(const RHPortraitWidgetInput &input)
{
    return (RHPortraitWidgetEvent *)((RHUnk00515c30 *)this)->FUN_00515d90((const RHGameWidgetInput &)input);
}

#include "RHPortraitFullLifetime.h"

RHPortraitWidgetEvent *RHPortraitActionWidget::HandleWidget(const RHPortraitWidgetInput &input)
{
    return (RHPortraitWidgetEvent *)((RHUnk00516330 *)this)->FUN_00516490((const RHGameWidgetInput &)input);
}

RHPortraitWidgetEvent *RHPortraitLifetime005d63b0::HandleWidget(const RHPortraitWidgetInput &input)
{
    return (RHPortraitWidgetEvent *)((RHUnk00515c30 *)this)->FUN_00515d90((const RHGameWidgetInput &)input);
}

RHPortraitWidgetEvent *RHGameLifetime00517630::EnterWidget(const RHPortraitWidgetInput &)
{
    RHMessenger *messenger = RHUnk00546050();
    if (m_d4)
        messenger->RHUnk005460c0(*m_d4);
    return MakeWidgetEvent(0);
}

RHPortraitWidgetEvent *RHGameLifetime00517630::PressWidgetButton(const RHPortraitWidgetInput &)
{
    RHMessenger *messenger = RHUnk00546050();
    if (m_dc)
        messenger->RHUnk005460c0(*m_dc);
    return MakeWidgetEvent(0);
}

RHPortraitWidgetEvent *RHGameLifetime00515fd0::HandleWidget(const RHPortraitWidgetInput &input)
{
    return (RHPortraitWidgetEvent *)((RHUnk00516020 *)this)->FUN_00516020((const RHGameWidgetInput &)input);
}

RHPortraitWidgetEvent *RHGameLifetime005161a0::HandleWidget(const RHPortraitWidgetInput &input)
{
    return (RHPortraitWidgetEvent *)((RHUnk00516200 *)this)->FUN_00516200((const RHGameWidgetInput &)input);
}

DECOMP_SIZE_ASSERT(RHGameLifetime00515d30State, 0xec)
DECOMP_STATIC_ASSERT(offsetof(RHGameLifetime00515d30State, m_id) == 0xd0)
DECOMP_SIZE_ASSERT(RHGameLifetime00516750, 0xd0)
DECOMP_STATIC_ASSERT(offsetof(RHGameLifetime00516750, m_selected) == 0xcc)
DECOMP_SIZE_ASSERT(RHGameLifetime00517630Area, 0xfc)
DECOMP_STATIC_ASSERT(offsetof(RHGameLifetime00517630Area, m_e8) == 0xe8)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0051d790, m_250) == 0x250)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0051d790, m_660) == 0x660)

struct RHGameWidgetOffsets
{
    enum {
        ui = offsetof(RHGame, m_68), up = offsetof(RHGame, m_1eac), down = offsetof(RHGame, m_1f7c),
        quickStart = offsetof(RHGame, m_23a4), first = offsetof(RHGame, m_27d0), second = offsetof(RHGame, m_28bc),
        status = offsetof(RHGame, m_29b4), minimap = offsetof(RHGame, m_3424), command = offsetof(RHGame, m_operation)
    };
};
DECOMP_STATIC_ASSERT(RHGameWidgetOffsets::ui == 0x68)
DECOMP_STATIC_ASSERT(RHGameWidgetOffsets::up == 0x1eac)
DECOMP_STATIC_ASSERT(RHGameWidgetOffsets::down == 0x1f7c)
DECOMP_STATIC_ASSERT(RHGameWidgetOffsets::quickStart == 0x23a4)
DECOMP_STATIC_ASSERT(RHGameWidgetOffsets::first == 0x27d0)
DECOMP_STATIC_ASSERT(RHGameWidgetOffsets::second == 0x28bc)
DECOMP_STATIC_ASSERT(RHGameWidgetOffsets::status == 0x29b4)
DECOMP_STATIC_ASSERT(RHGameWidgetOffsets::minimap == 0x3424)
DECOMP_STATIC_ASSERT(RHGameWidgetOffsets::command == 0x3550)

// FUNCTION: GAME 0x00517130
RHPortraitWidgetEvent *RHGameLifetime00515d30State::HandleWidget(const RHPortraitWidgetInput &input)
{
    RHPortraitWidgetEvent *event = ProcessInput(input);
    RHPortraitAnimated::FUN_005d5790(event, RHGameLifetime00515d30::m_state, false);
    return event;
}

#pragma inline_depth(1)
// FUNCTION: GAME 0x00517280
void *RHGameLifetime00515b40::FUN_005dee10(unsigned flags)
{
    this->RHGameLifetime00515b40::~RHGameLifetime00515b40();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: GAME 0x005172a0
void *RHGameLifetime00515d30::FUN_005dee10(unsigned flags)
{
    this->RHGameLifetime00515d30::~RHGameLifetime00515d30();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: GAME 0x005172c0
void *RHGameLifetime00515f00::FUN_005dee10(unsigned flags)
{
    this->RHGameLifetime00515f00::~RHGameLifetime00515f00();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: GAME 0x005172e0
void *RHGameLifetime00517300::FUN_005172e0(unsigned flags)
{
    this->RHGameLifetime00517300::~RHGameLifetime00517300();
    if (flags & 1)
        operator delete(this);
    return this;
}

// SYNTHETIC: GAME 0x00517300
// ??1RHGameLifetime00517300@@UAE@XZ

// FUNCTION: GAME 0x00517360
void *RHGameLifetime00515fd0::FUN_00517360(unsigned flags)
{
    this->RHGameLifetime00515fd0::~RHGameLifetime00515fd0();
    if (flags & 1)
        operator delete(this);
    return this;
}

// SYNTHETIC: GAME 0x00517380
// ??1RHGameLifetime00515fd0@@UAE@XZ

// FUNCTION: GAME 0x005173e0
void *RHGameLifetime005161a0::FUN_005173e0(unsigned flags)
{
    this->RHGameLifetime005161a0::~RHGameLifetime005161a0();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: GAME 0x00517400
template<> void *RHGameLifetime00516430::FUN_005dee10(unsigned flags)
{
    this->RHGameLifetime00516430::~RHGameLifetime00516430();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: GAME 0x00517420
template<> void *RHGameLifetime00516750::FUN_00517420(unsigned flags)
{
    this->RHGameLifetime00516750::~RHGameLifetime00516750();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: GAME 0x00517440
template<> void *RHGameLifetime00516a60::FUN_005dee10(unsigned flags)
{
    this->RHGameLifetime00516a60::~RHGameLifetime00516a60();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: GAME 0x00517460
void *RHGameLifetime00516c50::FUN_00517460(unsigned flags)
{
    this->RHGameLifetime00516c50::~RHGameLifetime00516c50();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: GAME 0x00517480
void *RHGameLifetime005174a0::FUN_00517480(unsigned flags)
{
    this->RHGameLifetime005174a0::~RHGameLifetime005174a0();
    if (flags & 1)
        operator delete(this);
    return this;
}
#pragma inline_depth()

// SYNTHETIC: GAME 0x005174a0
// ??1RHGameLifetime005174a0@@UAE@XZ

class RHGameLifetime0050a460 : public RHGameLifetime005174a0
{
public:
    struct Points
    {
        SBGeoPoint2D m_0;
        SBGeoPoint2D m_8;
    };
    undefined m_d4[0x14];
    Points m_e8;
};

// SYNTHETIC: GAME 0x0050a460
// ??1RHGameLifetime0050a460@@UAE@XZ

class RHGameLifetime0050a4f0Tree : public RHUnk00514e10
{
public:
    static void Freenode(Node *node) { operator delete(node); }
    ~RHGameLifetime0050a4f0Tree()
    {
        FUN_00514ec0(Iterator(m_head->left), Iterator(m_head));
        Freenode(m_head);
        m_head = 0;
        m_size = 0;
        {
            RHUnk00641782 lock;
            if (--g_unk0x006c0b4c == 0)
            {
                Freenode(g_unk0x006c0b48);
                g_unk0x006c0b48 = 0;
            }
        }
    }
};

class RHGameLifetime0050a4f0Map
{
public:
    undefined m_00[4];
    RHGameLifetime0050a4f0Tree m_tree;
};

// SYNTHETIC: GAME 0x0050e5f0
// ??1RHGameLifetime0050a4f0Map@@QAE@XZ

// FUNCTION: GAME 0x0050a620
RHPortraitBar::~RHPortraitBar()
{
}

class RHGameLifetime0050a4f0 : public RHGameLifetime00515b40, public RHGameLifetime0050a4f0Map
{
};

// SYNTHETIC: GAME 0x0050a4f0
// ??1RHGameLifetime0050a4f0@@UAE@XZ

// FUNCTION: GAME 0x00517500
void *RHGameLifetimeDeleteCalls::FUN_00517500(unsigned flags)
{
    ((RHGameLifetime0050a460 *)this)->RHGameLifetime0050a460::~RHGameLifetime0050a460();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: GAME 0x00517520
void *RHGameLifetimeDeleteCalls::FUN_00517520(unsigned flags)
{
    ((RHGameLifetime0050a4f0 *)this)->RHGameLifetime0050a4f0::~RHGameLifetime0050a4f0();
    if (flags & 1)
        operator delete(this);
    return this;
}

// SYNTHETIC: GAME 0x0044fe90
// ??1RHGameLifetime0044fe90@@UAE@XZ

// FUNCTION: GAME 0x0044fef0
template<> void *RHGameLifetime00517590::FUN_005dee10(unsigned flags)
{
    this->RHGameLifetime00517590::~RHGameLifetime00517590();
    if (flags & 1)
        operator delete(this);
    return this;
}

// SYNTHETIC: GAME 0x0044ff10
// ??1?$SBWidgetRendered@VRHGameRenderer0060da10@@@@UAE@XZ

// SYNTHETIC: GAME 0x00517540
// ??0RHGameLifetime00515b40@@QAE@XZ

// SYNTHETIC: GAME 0x00517590
// ??0?$SBWidgetRendered@VRHGameRenderer0060da10@@@@QAE@XZ

// SYNTHETIC: GAME 0x005175e0
// ??0?$SBWidgetRendered@VRHUIRendererBlinking@@@@QAE@XZ

// FUNCTION: GAME 0x00517630
RHGameLifetime00517630::RHGameLifetime00517630()
{
    m_state = 0;
    m_d4 = 0;
    m_d8 = 0;
    m_dc = 0;
    m_e0 = 0;
}

// SYNTHETIC: GAME 0x0050a5c0
// ??1RHGameLifetime00517630@@UAE@XZ

// FUNCTION: GAME 0x005176d0
void *RHGameLifetimeDeleteCalls::FUN_005176d0(unsigned flags)
{
    ((RHGameLifetime00517630 *)this)->RHGameLifetime00517630::~RHGameLifetime00517630();
    if (flags & 1)
        operator delete(this);
    return this;
}

void EmitRHGameWidgetLifetimes(void *widget)
{
    ((RHGameLifetime00515d30 *)widget)->RHGameLifetime00515d30::FUN_005dee10(0);
    ((RHGameLifetime00515f00 *)widget)->RHGameLifetime00515f00::FUN_005dee10(0);
    ((RHGameLifetime00515fd0 *)widget)->FUN_00517360(0);
    ((RHGameLifetime005161a0 *)widget)->FUN_005173e0(0);
    ((RHGameLifetime00516430 *)widget)->RHGameLifetime00516430::FUN_005dee10(0);
    ((RHGameLifetime00516750 *)widget)->FUN_00517420(0);
    ((RHGameLifetime00516c50 *)widget)->FUN_00517460(0);
    ((RHGameLifetime00516e20 *)widget)->RHGameLifetime00516e20::~RHGameLifetime00516e20();
    ((RHGameLifetimeDeleteCalls *)widget)->FUN_00517500(0);
    ((RHGameLifetimeDeleteCalls *)widget)->FUN_00517520(0);
    ((RHGameLifetimeDeleteCalls *)widget)->FUN_005176d0(0);
    new RHGameLifetime00515fd0;
    new RHGameLifetime005161a0;
    new RHGameLifetime00517630;
}

#pragma inline_depth(0)
void EmitRHGameWidgetRendered()
{
    RHGameLifetime00515b40 first;
    RHGameLifetime00517590 second;
    RHGameLifetime00516a60 third;
    RHGameLifetime00517300 fourth;
    RHGameLifetime005174a0 fifth;
    RHGameLifetime00515fd0 sixth;
    RHGameLifetime005161a0 seventh;
    RHGameLifetime0050e6c0 ninth;
    RHPortraitRootList eleventh;
    RHGameLifetime0050a4f0Map twelfth;
}
#pragma inline_depth()

void (RHUnk00515bf0::*g_rhgameWidgetRender)() = &RHUnk00515bf0::FUN_00515ba0;
unsigned (RHUnk00515f80::*g_rhgameWidgetBitmapCompare)(unsigned) = &RHUnk00515f80::FUN_00515f80;

RHGameWidgetEvent *(RHUnk00515bf0::*g_rhgameWidgetEventMethods[])(void *) =
    { &RHUnk00515bf0::FUN_00515bf0, &RHUnk00515bf0::FUN_00515c10 };
int (RHUnk00515c30::*g_rhgameWidgetStateMethods[])() =
    { &RHUnk00515c30::FUN_00515c30, &RHUnk00515c30::FUN_00515ef0 };

int (RHUnk00515c30::*g_rhgameWidgetInside)(const SBGeoPoint2D &) = &RHUnk00515c30::FUN_00515c90;
RHGameWidgetEvent *(RHUnk00515c30::*g_rhgameWidgetButtonInput)(const RHGameWidgetInput &) = &RHUnk00515c30::FUN_00515d90;
RHGameWidgetEvent *(RHUnk00516020::*g_rhgameWidgetPictureInput)(const RHGameWidgetInput &) = &RHUnk00516020::FUN_00516020;
RHGameWidgetEvent *(RHUnk00516200::*g_rhgameWidgetMultiPictureInput)(const RHGameWidgetInput &) = &RHUnk00516200::FUN_00516200;
int (RHUnk00516330::*g_rhgameWidgetBitmapInside)(const SBGeoPoint2D &) = &RHUnk00516330::FUN_00516390;
RHGameWidgetEvent *(RHUnk00516330::*g_rhgameWidgetBitmapInput)(const RHGameWidgetInput &) = &RHUnk00516330::FUN_00516490;
void (RHUnk005165f0::*g_rhgameWidgetToggleSelect)(char) = &RHUnk005165f0::FUN_005169f0;
RHGameWidgetEvent *(RHUnk005165f0::*g_rhgameWidgetToggleInput)(const RHGameWidgetInput &) = &RHUnk005165f0::FUN_005167b0;
RHGameWidgetEvent *(RHUnk00516b50::*g_rhgameWidgetTitbitInput)(const RHGameWidgetInput &) = &RHUnk00516b50::FUN_00516ae0;
int (RHUnk00516b50::*g_rhgameWidgetTitbitInside)(const SBGeoPoint2D &) = &RHUnk00516b50::FUN_00516bb0;

void EmitRHGameTree(RHUnk00514e10 *tree, RHUnk00514e10::Iterator *entry, const int &key)
{
    tree->FUN_00514e10(key);
    tree->FUN_00514e50();
    entry->FUN_005159d0();
}

// FUNCTION: GAME 0x0051d790
RHUnk0051d790::~RHUnk0051d790()
{
    FUN_005df300((RHUnk005d92c0Sub *)&m_b0);
    FUN_005df300((RHUnk005d92c0Sub *)&m_180);
    FUN_0051dd10(m_250);
    FUN_0051dd10(m_660);
}

class RHUnk0051dd10View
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
    virtual bool V30(void *widget) = 0;
    virtual bool V34(void *widget) = 0; // vtable+0x34
    virtual void V38(void *widget) = 0;
};

// FUNCTION: GAME 0x0051dd10
void RHUnk0051d790::FUN_0051dd10(RHGameLifetime005161a0 *widgets)
{
    for (int i = 0; i < 5; ++i)
        ((RHUnk0051dd10View *)this)->V34(&widgets[i]);
}

extern SBDrawManager *g_unk0x6c11d0;
#include "RHGeoStaticStorage.h"
extern wchar_t g_unk0x006c0b50[1];


class RHGameStatusWidgetView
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
    virtual bool V30(const std::wstring &resource, const SBGeoBoundingBox2D &bounds, int flags, int style) = 0;
};

#include "RHMapBox.h"

// FUNCTION: GAME 0x0051d8a0
bool RHUnk0051d790::FUN_0051d8a0()
{
    bool initialized;
    {
        std::wstring title(g_unk0x006c0b50);
        initialized = RHPortraitRootLifetime::FUN_0061a1e0(title,
            RHMapBox(0.0f, 0.0f, 91.0f, 42.0f), 0);
    }
    if (initialized)
    {
        {
            std::wstring title(g_unk0x006c0b50);
            ((RHGameStatusWidgetView *)&m_b0)->V30(title,
                (const SBGeoBoundingBox2D &)RHMapBox(0.0f, 0.0f, 91.0f, 24.0f), 0, 0xda);
        }
        {
            std::wstring title(g_unk0x006c0b50);
            ((RHGameStatusWidgetView *)&m_180)->V30(title,
                (const SBGeoBoundingBox2D &)RHMapBox(0.0f, 0.0f, 91.0f, 42.0f), 0, 0xdb);
        }
        ((RHUnk0051dd10View *)this)->V30(&m_b0);
        ((RHUnk0051dd10View *)this)->V30(&m_180);
        FUN_0051dba0(m_250, SBGeoPoint2D(5.0f, 5.0f), 0xd9);
        FUN_0051dba0(m_660, SBGeoPoint2D(5.0f, 22.0f), 0xd8);
        return true;
    }
    return false;
}

// FUNCTION: GAME 0x0051dba0
void RHUnk0051d790::FUN_0051dba0(RHGameLifetime005161a0 *widgets, const SBGeoPoint2D &position, int style)
{
    SBGeoBoundingBox2D bounds(position, position);
    int remaining = 5;
    do
    {
        {
            std::wstring resource(g_unk0x006c0b50);
            ((RHGameStatusWidgetView *)widgets)->V30(resource, bounds, 0, style);
        }
        ((RHUnk0051dd10View *)this)->V30(widgets);
        ((RHUnk0051dd10View *)this)->V38(widgets);
        bounds.Translate(SBGeoVector2D(16.0f, 0.0f));
        ++widgets;
    } while (--remaining);
}

// FUNCTION: GAME 0x0051dd40
void RHUnk0051d790::FUN_0061ac80(const SBGeoPoint2D &position)
{
    RHPortraitRootLifetime::FUN_0061ac80(position.Unk005fc190(*(SBGeoPoint2D *)g_unk0x006c0bb0));
}

inline float RHGameBoundsRight(const SBGeoBoundingBox2D &bounds)
{
    return bounds.m_p1.m_x;
}

inline float RHGameBoundsBottom(const SBGeoBoundingBox2D &bounds)
{
    return bounds.m_p1.m_y;
}

// FUNCTION: GAME 0x0051ddb0
void RHUnk0051d790::FUN_0061ad20(const SBGeoBoundingBox2D &bounds)
{
    SBDrawManager *draw = g_unk0x6c11d0;
    SBGeoVector2D offset;
    if (RHGameBoundsRight(bounds) > draw->FUN_005e56c0(0))
        offset.m_x = draw->FUN_005e56c0(0) - RHGameBoundsRight(bounds);
    else
        offset.m_x = 0.0f;
    if (RHGameBoundsBottom(bounds) > draw->FUN_005e5750(0))
        offset.m_y = draw->FUN_005e5750(0) - RHGameBoundsBottom(bounds);
    else
        offset.m_y = 0.0f;
    RHPortraitRootLifetime::FUN_0061ad20(bounds.FUN_006090d0(offset));
}

void EmitRHHumanStatusBounds(RHUnk0051d790 *status, const SBGeoBoundingBox2D &bounds)
{
    status->FUN_0051d8a0();
    status->FUN_0051dba0(status->m_250, bounds.m_p0, 0);
    status->FUN_0061ac80(bounds.m_p0);
    status->FUN_0061ad20(bounds);
}

// FUNCTION: GAME 0x0051df00
void RHGameWidgetCalls::FUN_0051df00(void *actor)
{
    unsigned first = 0;
    unsigned second = 0;
    bool enabled = false;
    bool available = false;
    if (actor)
    {
        void *status = *(void **)((char *)actor + 0x600);
        first = *(unsigned *)((char *)status + 8);
        available = true;
        if (((RHElementActorPC *)actor)->FUN_0049d4f0(1))
        {
            enabled = true;
            second = *(unsigned *)((char *)status + 0x10);
        }
    }
    FUN_0051dfa0(available, enabled);
    FUN_0051e020((char *)this + 0x250, first, !available);
    FUN_0051e020((char *)this + 0x660, second, !enabled);
}

// FUNCTION: GAME 0x0051dfa0
void RHGameWidgetCalls::FUN_0051dfa0(bool first, bool second)
{
    RHGameWidgetVisibilityCalls *owner = (RHGameWidgetVisibilityCalls *)this;
    if (first)
    {
        if (second)
        {
            owner->V38((char *)this + 0xb0);
            owner->V3c((char *)this + 0x180);
        }
        else
        {
            owner->V3c((char *)this + 0xb0);
            owner->V38((char *)this + 0x180);
        }
    }
    else
    {
        owner->V38((char *)this + 0xb0);
        owner->V38((char *)this + 0x180);
    }
}

// FUNCTION: GAME 0x0051e020
void RHGameWidgetCalls::FUN_0051e020(void *widgets, unsigned value, bool empty)
{
    unsigned short count = empty ? 0 : value / 20 + 1;
    char *widget = (char *)widgets;
    for (unsigned index = 0; index != 5; ++index, widget += 0xd0)
    {
        if (index < count)
            ((RHGameWidgetVisibilityCalls *)this)->V3c(widget);
        else
            ((RHGameWidgetVisibilityCalls *)this)->V38(widget);
    }
}

#include "RHFontManager.h"
#include "RHMenuWidgetCaption.h"
#include "RHFrameHolder.h"
#include "SBWidgetToggleButtonConstructor.h"
#include "ToolboxWideString.h"

class RHUnk0048a970;
extern RHUnk0048a970 *g_unk0x6c0b3c;
extern RHFrameHolder *g_unk0x006c0b1c;

static inline RHPlayerProfile &RHGameActiveProfile()
{
    return *reinterpret_cast<RHPlayerProfile *>(RHPlayerProfileManagerStorage::mInstance.FUN_0055dbb0());
}

static inline void RHGameSetTooltip(RHGameWidgetLifetimeBase &widget, const std::wstring &text)
{
    widget.m_08 = true;
    widget.m_20.assign(text, 0, std::wstring::npos);
}

// STUB: GAME 0x0050b640
RHGame::RHGame(RHMission *mission, SBThreadedInput *input, RHSound *sound)
    : m_54(0), m_55(0), m_56(0), m_57(0), m_58(0), m_5b(0), m_5d(true),
      m_29ac(0), m_29b0(0), m_355c(0), m_3560(0), m_3574(0), m_3578(0)
{
    std::string script;
    RHMessenger *messenger = RHUnk00546050();
    m_operation.m_choice = 0;
    ((RHScriptBatchCalls *)g_unk0x6c07fc)->Unk004520e0(6, 0);
    g_unk0x6c0b3c = reinterpret_cast<RHUnk0048a970 *>(this);
    m_10 = g_unk0x6c11d0;
    m_14 = g_unk0x006c1840;
    m_5a = mission->m_profile->m_location == 8;
    m_0c = input;
    m_1c = sound;
    m_24 = new RHGameInputTranslator;
    m_59 = 0;
    m_5e = 1;
    m_63 = 0;
    m_64 = 0;
    m_04 = (unsigned short)RHGameActiveProfile().m_graphics.m_point.m_x;
    m_06 = (unsigned short)RHGameActiveProfile().m_graphics.m_point.m_y;
    m_resultMenu = 0;
    m_196c = new RHPortraitBar(&m_68);
    if (g_unk0x006c0682)
    {
        // STRING: GAME 0x006b0428
        std::string name("Robin");
        g_unk0x006c06a4->FUN_005e0020(name, 0, 0, g_unk0x006c0580.m_captureStep);
    }
    SBThreadedInput::AttachToDisplay(0);
    if (g_showEngineVersion == true)
    {
        m_10->FUN_005ed270((const RHMobileUnk00607da0 &)RHMapBox(
            SBGeoPoint2D(0.0f, 0.0f), SBGeoPoint2D((float)m_04, (float)m_06)));
        FUN_005ede40(m_10,
            // STRING: GAME 0x006b03a8
            "<COLOR=FF4488><FONT=Arial><FONTSIZE=24><BOLD>Robin Hood Engine</BOLD><COLOR=FFFFFF> <COLOR=FF0000>v%d.%d.%03d<COLOR=FFFFFF> %s",
            g_unk0x006c0580.m_00, g_unk0x006c0580.m_02, g_unk0x006c0580.m_04, g_unk0x006c0580.m_versionText.c_str());
    }
    script = std::string((g_unk0x006c0580.m_70 + std::string("\\") + mission->m_profile->m_14).c_str());
    SBSimpleVirtualMachine::Initialize(script);
    if (g_unk0x6c0691)
        // STRING: GAME 0x006b0394
        FUN_005ede40(m_10, "Using script \"%s\"", script.c_str());
    else
        // STRING: GAME 0x006b0380
        FUN_005ede40(m_10, "Not using script !");
    m_20 = new RHDrawManager(m_10);
    m_0c->SetMouseEnabled(false);
    m_18 = new RHEngine(m_10, m_1c);

    m_1970.FUN_0061a1e0(
        // STRING: GAME 0x006b036c
        Toolbox::Convert("Character Selection"),
        RHMapBox(SBGeoPoint2D(0.0f, (float)(m_06 - 80)),
            SBGeoPoint2D(0.0f, (float)(m_06 - 80)).Unk005fc190(SBGeoVector2D((float)m_04, 80.0f))), 0);
    m_1970.FUN_0061a350(0);
    m_1a10.FUN_0061a1e0(
        // STRING: GAME 0x006b0364
        Toolbox::Convert("Border"),
        RHMapBox(SBGeoPoint2D(0.0f, (float)(m_06 - 80)), SBGeoPoint2D((float)m_04, (float)m_06)), 0);
    m_1a10.FUN_0061a350(0);
    m_68.FUN_00619c20(0);
    // STRING: GAME 0x006b035c
    m_204c.Create(Toolbox::Convert("Clock"),
        RHMapBox(SBGeoPoint2D(m_04 - 32, 5), SBGeoPoint2D(m_04 - 32, 5)), 0, 1);
    RHGameSetTooltip(m_204c, FUN_005e23d0(0x11d));
    // STRING: GAME 0x006b0344
    m_1de0.Create(L"Select All", RHMapBox(SBGeoPoint2D(0, 0), SBGeoPoint2D(0, 0)), 0, 0xf0);
    // STRING: GAME 0x006b0320
    m_1c48.Create(L"Previous portrait", RHMapBox(SBGeoPoint2D(0, 0), SBGeoPoint2D(0, 0)), 0, 0xb8);
    // STRING: GAME 0x006b0304
    m_1d14.Create(L"Next Portrait", RHMapBox(SBGeoPoint2D(0, 0), SBGeoPoint2D(0, 0)), 0, 0xb9);
    m_1c48.SetWidgetEnabled(false);
    m_1d14.SetWidgetEnabled(false);
    RHGameSetTooltip(m_1de0, FUN_005e23d0(0x126));
    RHGameSetTooltip(m_1c48, FUN_005e23d0(0x127));
    RHGameSetTooltip(m_1d14, FUN_005e23d0(0x128));
    // STRING: GAME 0x006b02ec
    m_1f7c.Create(L"Down Arrow", RHMapBox(SBGeoPoint2D(0, 20), SBGeoPoint2D(0, 20)), 0, 2);
    // STRING: GAME 0x006b02d8
    m_1eac.Create(L"Up Arrow", RHMapBox(SBGeoPoint2D(0, -40), SBGeoPoint2D(0, -40)), 0, 3);
    RHGameSetTooltip(m_1f7c, FUN_005e23d0(0x11b));
    RHGameSetTooltip(m_1eac, FUN_005e23d0(0x11c));
    // STRING: GAME 0x006b02cc
    m_1ab0.Create(L"Zoom+", RHMapBox(SBGeoPoint2D(m_04 - 32, 104 - m_06), SBGeoPoint2D(m_04 - 32, 104 - m_06)), 0, 4);
    // STRING: GAME 0x006b02c0
    m_1b7c.Create(L"Zoom-", RHMapBox(SBGeoPoint2D(m_04 - 30, 80 - m_06), SBGeoPoint2D(m_04 - 30, 80 - m_06)), 0, 5);
    RHGameSetTooltip(m_1ab0, FUN_005e23d0(0x121));
    RHGameSetTooltip(m_1b7c, FUN_005e23d0(0x122));
    {
        const std::wstring &title = g_unk0x006c0b50;
        m_2118.Create(title,
            RHMapBox(SBGeoPoint2D(m_04 - 80, 80 - m_06), SBGeoPoint2D(m_04 - 80, 80 - m_06)), 0, 0x3c);
    }
    RHGameSetTooltip(m_2118, FUN_005e23d0(0x120));
    m_21e4.Create(g_unk0x006c0b50,
        RHMapBox(SBGeoPoint2D(m_04 - 80, 80 - m_06), SBGeoPoint2D(m_04 - 80, 80 - m_06)), 0, 0xf1);
    m_21e4.SetWidgetEnabled(false);
    RHGameSetTooltip(m_21e4, FUN_005e23d0(0x12b));
    m_22b0.Create(g_unk0x006c0b50,
        RHMapBox(SBGeoPoint2D(m_04 - 80, 80 - m_06), SBGeoPoint2D(m_04 - 80, 80 - m_06)), 0, 0xfb);
    m_22b0.m_renderer.SetBlinking((SBResourceWidgetID)1, (SBResourceWidgetID)1, (SBResourceWidgetID)2, 25);
    RHGameSetTooltip(m_22b0, FUN_005e23d0(0x129));
    m_1970.FUN_0061a800(&m_1ab0);
    m_1970.FUN_0061a800(&m_1b7c);
    m_68.FUN_00619800(&m_1a10);
    m_68.FUN_00619800(&m_1970);
    m_1970.FUN_0061ad20(RHMapBox(SBGeoPoint2D(0.0f, (float)(m_06 - 63)), SBGeoPoint2D((float)m_04, (float)m_06)));
    m_10->FUN_005ef380(0);
    GenerateDeadZoneForMouseInput();
    m_61 = m_62 = m_60 = m_5f = 0;
    m_1970.FUN_0061a800(&m_1f7c);
    m_1970.FUN_0061a800(&m_1eac);
    m_1eac.m_05 = m_1f7c.m_05 = false;
    m_1f7c.SetWidgetEnabled(false);
    m_1eac.SetWidgetEnabled(false);
    ((RHUnk005165f0 *)&m_1eac)->FUN_005169f0(0);
    ((RHUnk005165f0 *)&m_1f7c)->FUN_005169f0(0);
    // STRING: GAME 0x006b02a0
    m_24a0.Create(L"Border top-left", RHMapBox(SBGeoPoint2D(0, 0), SBGeoPoint2D(0, 0)), 0, 0x2e);
    m_1a10.FUN_0061a800(&m_24a0);
    // STRING: GAME 0x006b0278
    m_256c.Create(L"Border bottom-left", RHMapBox(SBGeoPoint2D(0, -85), SBGeoPoint2D(0, -85)), 0, 0x30);
    m_1a10.FUN_0061a800(&m_256c);
    {
        // STRING: GAME 0x006b0250
        RHMenuWidgetCaption title(L"Border bottom-right");
        m_2638.Create(title.Text(), RHMapBox(SBGeoPoint2D(m_04 - 320, -85), SBGeoPoint2D(m_04 - 320, -85)), 0, 0x31);
    }
    m_1a10.FUN_0061a800(&m_2638);
    {
        // STRING: GAME 0x006b0224
        RHMenuWidgetCaption title(L"Border bottom-center");
        m_2704.Create(title.Text(), RHMapBox(SBGeoPoint2D(m_04 - 320, -85), SBGeoPoint2D(m_04 - 320, -85)), 0, 0x32);
    }
    m_1a10.FUN_0061a800(&m_2704);
    {
        std::wstring title;
        // STRING: GAME 0x006b020c
        title.assign(L"Quick Start");
        m_23a4.Create(title, RHMapBox(SBGeoPoint2D(m_04 - 32, -20), SBGeoPoint2D(m_04 - 32, -20)), 0, 0x17);
    }
    m_23a4.SetWidgetEnabled(false);
    RHGameSetTooltip(m_23a4, FUN_005e23d0(0x11f));
    // STRING: GAME 0x006b01f0
    m_27d0.Create(L"Start mission", RHMapBox(SBGeoPoint2D(400, -500), SBGeoPoint2D(400, -500)), 0, 0x119);
    // STRING: GAME 0x006b01d4
    m_28bc.Create(L"Quit mission", RHMapBox(SBGeoPoint2D(400, -500), SBGeoPoint2D(400, -500)), 0, 0x11a);
    FUN_00514c50();
    m_1970.FUN_0061a800(&m_27d0);
    m_1970.FUN_0061a800(&m_28bc);
    m_355b = m_355a = 0;
    messenger->Subscribe(this);

    std::string protoLevel(mission->m_profile->m_04.Text());
    // STRING: GAME 0x006b01bc
    FUN_005ede40(m_10, "Using protolevel \"%s\"", protoLevel.c_str());
    g_unk0x006c0b1c->FUN_00506120();
    m_18->InitializeFromMission(mission);
    m_18->FUN_004c04a0();
    if (!m_5a)
    {
        // STRING: GAME 0x006b01ac
        m_3424.FUN_00549c10(L"Minimap", RHMapBox(SBGeoPoint2D(m_04 - 83, 38), SBGeoPoint2D(m_04 - 83, 38)), 0);
        m_3424.FUN_0061a350(0);
        m_3424.SetTooltip(FUN_005e23d0(0x123));
        m_68.FUN_00619800(&m_3424);
        m_1a10.FUN_0061a800(&m_23a4);
        m_1970.FUN_0061a800(&m_2118);
        m_1970.FUN_0061a800(&m_204c);
        FUN_0050eca0(0);
        int kind = mission->m_profile->m_34;
        FUN_0050eb80(kind == 1 || kind == 3 || kind == 6);
    }
    else
    {
        m_29b4.FUN_0051d8a0();
        m_29b4.m_visible = false;
        ((RHGameWidgetCalls *)&m_29b4)->FUN_0051df00(0);
        m_68.FUN_00619800(&m_29b4);
        m_1970.FUN_0061a800(&m_21e4);
        m_1970.FUN_0061a800(&m_22b0);
        m_1970.FUN_0061a800(&m_1de0);
        m_1970.FUN_0061a800(&m_1c48);
        m_1970.FUN_0061a800(&m_1d14);
        FUN_0050eca0(0);
        FUN_0050eb80(false);
        UpdateInformationBars();
    }
    switch (g_unk0x006c0580.m_difficultyOverride)
    {
    case 1: RHGameActiveProfile().m_1c = 0; break;
    case 2: RHGameActiveProfile().m_1c = 1; break;
    case 3: RHGameActiveProfile().m_1c = 2; break;
    }
    m_1ab0.SetWidgetEnabled(m_18->FUN_004c7cd0());
    m_1b7c.SetWidgetEnabled(m_18->FUN_004c7cf0());
    m_0c->SetMouseEnabled(true);
    g_unk0x006c12b6 = 0;
    ChangeResolution((unsigned short)RHGameActiveProfile().m_graphics.m_point.X(),
        (unsigned short)RHGameActiveProfile().m_graphics.m_point.Y());
    for (unsigned frame = 0; frame < sizeof(m_frameTimes) / sizeof(m_frameTimes[0]); ++frame)
        m_frameTimes[frame] = 0;
    m_frameStart = GetTickCount();
    m_18->TurnPathFinderOn();
    m_68.FUN_00619c80(RHFontManager::FUN_005024f0()->GetFont(std::string().assign("Tooltips")),
        RHFontManager::FUN_005024f0()->GetFont(std::string().assign("Background")));
    m_68.m_1784 = 25;
    FUN_0053a830();
}

// FUNCTION: GAME 0x00528380
void RHGameMenuCalls::FUN_00528380(const std::wstring &text)
{
    ((RHGameMenuText *)((char *)this + 0x25ec))->v11(text);
    unsigned timer = *(unsigned *)((char *)this + 0x26fc);
    if (timer != (unsigned)-1)
        (*(RHMapWindow **)((char *)this + 0xb4))->FUN_0053bb30(timer);
    *(unsigned *)((char *)this + 0x26fc) =
        (*(RHMapWindow **)((char *)this + 0xb4))->FUN_0053baa0(3000);
}

// FUNCTION: GAME 0x005283d0
void RHGameMenuCalls::FUN_005283d0()
{
    RHMenuCampaignMap *map = (RHMenuCampaignMap *)this;
    map->FUN_005284b0();
    map->FUN_00527c00(((RHMapCampaign *)g_unk0x6c07fc)->FUN_00528050());
    map->FUN_00527a70(*(signed char *)((char *)g_unk0x6c07fc + 0x100));
    map->FUN_00527ae0(*(signed char *)((char *)g_unk0x6c07fc + 0x100));
    (*(RHMapWindow **)((char *)this + 0xb4))->FUN_0053c7e0();
}

// LIBRARY: GAME 0x00533c10
// ??_G?$basic_string@GU?$char_traits@G@std@@V?$allocator@G@2@@std@@QAEPAXI@Z

// FUNCTION: GAME 0x00535950
void RHGameMenuCalls::FUN_00535950(int first, int second, int third)
{
    *((char *)this + 0x344) = (char)first;
    *((char *)this + 0x144) = (char)second;
    *((char *)this + 0x244) = (char)third;
}

// FUNCTION: GAME 0x00544b30
void RHGameMenuCalls::FUN_00544b30()
{
    (*(RHMenuScreenView **)((char *)this + 0xb4))->FUN_0053c870((RHMenuWindow *)this);
}

// FUNCTION: GAME 0x0056e230
RHSaveGame::Header::Header(unsigned long missionID)
{
    m_00 = 0x52485347;
    m_04 = 0x30;
    m_08 = missionID;
}

// FUNCTION: GAME 0x0056e5d0
std::string RHSaveGame::GetFileName() const
{
    return m_manager->GetSaveGameDirectory() + "\\" + m_08;
}

// FUNCTION: GAME 0x0056e6b0
std::string RHSaveGame::GetThumbFileName() const
{
    return m_manager->GetSaveGameDirectory() + "\\" + m_18;
}

// FUNCTION: GAME 0x0056e790
char RHGameSaveCalls::FUN_0056e790()
{
    return ((std::string *)((char *)this + 0x08))->compare(RHSaveGameManager::sSaveGameFileContinue) == 0;
}

// FUNCTION: GAME 0x0056e7f0
bool RHGameSaveCalls::FUN_0056e7f0()
{
    return ((std::string *)((char *)this + 0x08))->compare(RHSaveGameManager::sSaveGameFileRestart) == 0;
}

// FUNCTION: GAME 0x0056e850
bool RHGameSaveCalls::FUN_0056e850()
{
    return ((std::string *)((char *)this + 0x08))->compare(RHSaveGameManager::sSaveGameFileSherwood) == 0;
}

// FUNCTION: GAME 0x006134a0
bool SBPicture::Clone(const SBPicture &source)
{
    if (m_1c)
        ::operator delete(m_14);
    m_04 = source.m_04;
    m_info = source.m_info;
    m_1c = source.m_1c;
    m_20 = source.m_20;
    m_22 = source.m_22;
    m_24 = source.m_24;
    m_28 = source.m_28;
    m_14 = (unsigned char *)::operator new(m_1c);
    memcpy(m_14, source.m_14, m_1c);
    return true;
}

DECOMP_SIZE_ASSERT(RHMapDescription, 0x1c)
DECOMP_SIZE_ASSERT(RHMapDescription::Entry, 0x48)
DECOMP_SIZE_ASSERT(RHUnk0063c8b0, 0x18)
DECOMP_SIZE_ASSERT(RHMapDescription::Dialogues, 0x10)
DECOMP_SIZE_ASSERT(RHUnk0063e360, 0x14)
DECOMP_SIZE_ASSERT(RHUnk0063c840, 0x08)
DECOMP_SIZE_ASSERT(RHUnk0063c880, 0x10)
DECOMP_SIZE_ASSERT(RHUnk0063c860, 0x08)

// STRING: GAME 0x006beeb0
#define RH_MAP_DESCRIPTION_PREFIX "RHLevel"
// STRING: GAME 0x006beea8
#define RH_MAP_DESCRIPTION_EXTENSION ".red"

// FUNCTION: GAME 0x0063c7c0
RHMapDescription::RHMapDescription() : m_14(RH_MAP_DESCRIPTION_PREFIX), m_18(RH_MAP_DESCRIPTION_EXTENSION)
{
}

// SYNTHETIC: GAME 0x0063c7f0
// RHMapDescription::`scalar deleting destructor'

extern const unsigned g_unk0x0067bbd8;

// FUNCTION: GAME 0x0063c810
RHUnk0063e360::RHUnk0063e360() : m_0(g_unk0x0067bbd8), m_4(0)
{
}

// FUNCTION: GAME 0x0063c840
RHUnk0063c840::RHUnk0063c840()
{
    m_0 = g_unk0x0067bbd8;
    m_4 = g_unk0x0067bbd8;
}

// FUNCTION: GAME 0x0063c860
RHUnk0063c860::RHUnk0063c860()
{
    m_0 = 0;
    m_4 = g_unk0x0067bbd8;
}

// FUNCTION: GAME 0x0063c880
RHUnk0063c880::RHUnk0063c880()
{
    m_0 = 0;
    m_4 = g_unk0x0067bbd8;
    m_8 = 0;
    m_c = g_unk0x0067bbd8;
}

// FUNCTION: GAME 0x0063c8b0
RHUnk0063c8b0::RHUnk0063c8b0() : m_0(g_unk0x0067bbd8), m_4(g_unk0x0067bbd8)
{
}

// FUNCTION: GAME 0x0063c8e0
RHMapDescription::~RHMapDescription()
{
}

// FUNCTION: GAME 0x0063c9e0
RHMapDescription::Entry *RHMapDescription::FUN_0063c9e0(unsigned id)
{
    unsigned count = m_04.size();
    if (count != 0)
    {
        Entry *last = m_04.end();
        if (id <= last[-1].m_44)
        {
            Entry *first = m_04.begin();
            if (id >= first->m_44)
            {
                unsigned index = id;
                if (index >= count)
                    index = count - 1;
                Entry *entry = &m_04[index];
                if (entry->m_44 == id)
                    return entry;
                for (entry = m_04.begin(); entry != last; ++entry)
                {
                    if (id < entry->m_44)
                        return 0;
                    if (id == entry->m_44)
                        return entry;
                }
            }
        }
    }
    return 0;
}

// FUNCTION: GAME 0x0063ca50
RHMapDescription::Entry *RHMapDescription::FUN_0063ca50(unsigned id)
{
    Entry *entry = FUN_0063c9e0(id);
    if (entry == 0)
    {
        {
            Entry value(id);
            m_04.push_back(value);
        }
        std::sort(m_04.begin(), m_04.end());
        entry = FUN_0063c9e0(id);
    }
    return entry;
}

// FUNCTION: GAME 0x0063d1a0
void RHMapDescription::FUN_0063d1a0(std::string &path, unsigned mission)
{
    path = m_14;
    while (mission != 0)
    {
        path += char(mission);
        mission >>= 8;
    }
    path += m_18;
}

// FUNCTION: GAME 0x0063d340
void RHMapDescription::FUN_0063d340(unsigned id)
{
    Entry *entry = m_04.begin();
    Entry *last = m_04.end();
    for (; entry != last; ++entry)
    {
        if (id < entry->m_44)
            return;
        if (id == entry->m_44)
        {
            m_04.erase(entry);
            return;
        }
    }
}

struct CResDataBase
{
    struct SSerializeError
    {
    };
};

// GLOBAL: GAME 0x006a4338
// _TI1?AUSSerializeError@CResDataBase@@

// FUNCTION: GAME 0x0063f790
void FUN_0063f790(RHUnk005f4fc0 &file, void *buffer, int size)
{
    if (file.Access(buffer, size) != 0)
        throw CResDataBase::SSerializeError();
}

void RHMapResizeRecords(std::vector<RHUnk0063c8b0> &records, unsigned count)
{
    RHUnk0063c8b0 value;
    if (records.size() < count)
    {
        typedef void (std::vector<RHUnk0063c8b0>::*Insert)(RHUnk0063c8b0 *, unsigned, const RHUnk0063c8b0 &);
        Insert insert = &std::vector<RHUnk0063c8b0>::insert;
        (records.*insert)(records.end(), count - records.size(), value);
    }
    else if (count < records.size())
    {
        typedef RHUnk0063c8b0 *(std::vector<RHUnk0063c8b0>::*Erase)(RHUnk0063c8b0 *, RHUnk0063c8b0 *);
        Erase erase = &std::vector<RHUnk0063c8b0>::erase;
        (records.*erase)(records.begin() + count, records.end());
    }
}

static __forceinline void RHMapResizeInts(std::vector<int> &values, unsigned count)
{
    int value = 0;
    if (values.size() < count)
    {
        typedef void (std::vector<int>::*Insert)(int *, unsigned, const int &);
        Insert insert = &std::vector<int>::insert;
        (values.*insert)(values.end(), count - values.size(), value);
    }
    else if (values.begin() && count < (unsigned)(values.end() - values.begin()))
    {
        typedef int *(std::vector<int>::*Erase)(int *, int *);
        Erase erase = &std::vector<int>::erase;
        (values.*erase)(values.begin() + count, values.end());
    }
}

// STUB: GAME 0x0063cda0
bool RHMapDescription::FUN_0063cda0(unsigned mission)
{
    std::string path;
    FUN_0063d1a0(path, mission);
    if (!FUN_005f6400(path))
        return false;
    RHUnk005f4fc0 file;
    if (file.FUN_005f5090(path, 1) != 0)
        return false;
    Entry *entry = FUN_0063ca50(mission);
    try
    {
        FUN_0063f790(file, entry, 8);
        unsigned count;
        FUN_0063f790(file, &count, 4);
        entry->m_08.m_00.resize(count);
        for (RHUnk0063c8b0 *record = entry->m_08.m_00.begin(); record != entry->m_08.m_00.end(); ++record)
        {
            FUN_0063f790(file, &record->m_0, 4);
            FUN_0063f790(file, &record->m_4, 4);
            FUN_0063f790(file, &count, 4);
            record->m_8.resize(count);
            for (int *value = record->m_8.begin(); value != record->m_8.end(); ++value)
                FUN_0063f790(file, value, 4);
        }
        FUN_0063f790(file, &count, 4);
        RHMapResizeInts(entry->m_18.m_4, count);
        FUN_0063f790(file, &entry->m_18.m_0, 4);
        for (int *value = entry->m_18.m_4.begin(); value != entry->m_18.m_4.end(); ++value)
            FUN_0063f790(file, value, 4);
        FUN_0063f790(file, &entry->m_2c, 0x10);
        FUN_0063f790(file, &entry->m_3c, 8);
    }
    catch (CResDataBase::SSerializeError)
    {
        file.FUN_005f5290();
        FUN_0063d340(mission);
        return false;
    }
    file.FUN_005f5290();
    return true;
}

class RHMapRecordVectorCalls : public std::vector<RHUnk0063c8b0>
{
public:
    typedef void (std::vector<RHUnk0063c8b0>::*Destroy)(RHUnk0063c8b0 *, RHUnk0063c8b0 *);
    typedef RHUnk0063c8b0 *(std::vector<RHUnk0063c8b0>::*Copy)(const RHUnk0063c8b0 *, const RHUnk0063c8b0 *, RHUnk0063c8b0 *);
    static Destroy GetDestroy() { return &RHMapRecordVectorCalls::_Destroy; }
    static Copy GetCopy() { return &RHMapRecordVectorCalls::_Ucopy; }
};

class RHMapPointerVectorCalls : public std::vector<void *>
{
public:
    typedef void **(std::vector<void *>::*Copy)(void *const *, void *const *, void **);
    static Copy GetCopy() { return &RHMapPointerVectorCalls::_Ucopy; }
};

// TEMPLATE: GAME 0x0063d410
// ?size@?$vector@VRHUnk0063c8b0@@V?$allocator@VRHUnk0063c8b0@@@std@@@std@@QBEIXZ

// TEMPLATE: GAME 0x00463250 FOLDED
// ?destroy@?$allocator@H@std@@QAEXPAH@Z

// TEMPLATE: GAME 0x00486170 FOLDED
// ?deallocate@?$allocator@H@std@@QAEXPAXI@Z

// TEMPLATE: GAME 0x00486170 FOLDED
// ?deallocate@?$allocator@VRHUnk0063c8b0@@@std@@QAEXPAXI@Z

// TEMPLATE: GAME 0x0063d4d0
// ?insert@?$vector@VRHUnk0063c8b0@@V?$allocator@VRHUnk0063c8b0@@@std@@@std@@QAEXPAVRHUnk0063c8b0@@IABV3@@Z

// TEMPLATE: GAME 0x0063d800
// ?erase@?$vector@VRHUnk0063c8b0@@V?$allocator@VRHUnk0063c8b0@@@std@@@std@@QAEPAVRHUnk0063c8b0@@PAV3@0@Z

// TEMPLATE: GAME 0x0063d880
// ?_Destroy@?$vector@VRHUnk0063c8b0@@V?$allocator@VRHUnk0063c8b0@@@std@@@std@@IAEXPAVRHUnk0063c8b0@@0@Z

// TEMPLATE: GAME 0x0063dc40
// ?_Construct@std@@YAXPAVRHUnk0063c8b0@@ABV2@@Z

// TEMPLATE: GAME 0x0063e140
// ?_Ucopy@?$vector@VRHUnk0063c8b0@@V?$allocator@VRHUnk0063c8b0@@@std@@@std@@IAEPAVRHUnk0063c8b0@@PBV3@0PAV3@@Z

// TEMPLATE: GAME 0x0063de60
// ??4Entry@RHMapDescription@@QAEAAU01@ABU01@@Z

// TEMPLATE: GAME 0x0063d8b0
// ?insert@?$vector@UEntry@RHMapDescription@@V?$allocator@UEntry@RHMapDescription@@@std@@@std@@QAEXPAUEntry@RHMapDescription@@IABU34@@Z

// TEMPLATE: GAME 0x0063dce0
// ?_Construct@std@@YAXPAUEntry@RHMapDescription@@ABU23@@Z

// TEMPLATE: GAME 0x0063e1a0
// ??0Entry@RHMapDescription@@QAE@ABU01@@Z

// LIBRARY: GAME 0x0063e340
// ?_Allocate@std@@YAPAHHPAH@Z

// TEMPLATE: GAME 0x0063eb60
// ?_Sort@std@@YAXPAUEntry@RHMapDescription@@00@Z

// TEMPLATE: GAME 0x0063ecb0
// ?_Unguarded_insert@std@@YAXPAUEntry@RHMapDescription@@U23@@Z

// TEMPLATE: GAME 0x0063ee10
// ?_Insertion_sort_1@std@@YAXPAUEntry@RHMapDescription@@00@Z

// TEMPLATE: GAME 0x0063f120
// ?_Median@std@@YA?AUEntry@RHMapDescription@@U23@00@Z

// TEMPLATE: GAME 0x0063f370
// ?_Unguarded_partition@std@@YAPAUEntry@RHMapDescription@@PAU23@0U23@@Z

// TEMPLATE: GAME 0x0063f500
// ??0Dialogues@RHMapDescription@@QAE@ABU01@@Z

// SYNTHETIC: GAME 0x0063e180
// RHUnk0063c8b0::`scalar deleting destructor'

// TEMPLATE: GAME 0x0063e360
// ??4RHUnk0063e360@@QAEAAV0@ABV0@@Z

// TEMPLATE: GAME 0x0063e500
// ??4?$vector@VRHUnk0063c8b0@@V?$allocator@VRHUnk0063c8b0@@@std@@@std@@QAEAAV01@ABV01@@Z

// TEMPLATE: GAME 0x0063e780
// ??4RHUnk0063c8b0@@QAEAAV0@ABV0@@Z

// TEMPLATE: GAME 0x0063e930
// ?capacity@?$vector@VRHUnk0063c8b0@@V?$allocator@VRHUnk0063c8b0@@@std@@@std@@QBEIXZ

// TEMPLATE: GAME 0x0063e960
// ?copy@std@@YAPAVRHUnk0063c8b0@@PBV2@0PAV2@@Z

// TEMPLATE: GAME 0x0063f0a0
// ??0?$vector@VRHUnk0063c8b0@@V?$allocator@VRHUnk0063c8b0@@@std@@@std@@QAE@ABV01@@Z

// TEMPLATE: GAME 0x0063f2c0
// ??1?$vector@VRHUnk0063c8b0@@V?$allocator@VRHUnk0063c8b0@@@std@@@std@@QAE@XZ

// TEMPLATE: GAME 0x005dff30
// ??0?$vector@HV?$allocator@H@std@@@std@@QAE@ABV01@@Z
template class std::vector<int>;

void RHGame::Emit(SBFile &file)
{
    FUN_00513390(0);
    FUN_00512be0(0);
    FUN_00512cb0(0);
    FUN_00513df0(0);
    GenerateDeadZoneForMouseInput();
    FUN_0050f2d0(false);
    SerializeForSherwood();
    FUN_005145b0();
    FUN_0050e860();
    FUN_00514c50();
    (*(SBThreadedInput **)((char *)this + 0x0c))->FUN_005104b0();
    FUN_005104c0();
    m_68.FUN_00510550(SBGeoVector2D(FUN_005104c0()));
    Refresh(false, false);
    FUN_00510750();
    ProcessEvent(0);
    Serialize(file);
    UpdateBlazons(0, 0, 0, false);
    DisplayLostLeicester();
    Serialize(0, 0, false);
    ((RHGameSaveCalls *)this)->FUN_0056e790();
    m_operation.m_save->GetThumbFileName();
    ((RHGameSaveCalls *)this)->FUN_0056e7f0();
    ((RHGameSaveCalls *)this)->FUN_0056e850();
    FUN_0050e850();
    RHGameMenuCalls *menu = (RHGameMenuCalls *)m_3578;
    menu->FUN_00535950(0, 0, 0);
    menu->FUN_00544b30();
    menu->FUN_00528380(std::wstring());
    RHSaveGame::Header header(0);
    m_29b0->FUN_005cc900(0);
    m_29b0->FUN_005cc920(0);
    RHGameCampaignView *campaign = (RHGameCampaignView *)g_unk0x6c07fc;
    campaign->FUN_00456190(0);
    campaign->FUN_004561d0(0);
    campaign->FUN_00456230(0);
    campaign->FUN_00456540(false, 0);
    campaign->FUN_00453b70(0);
}
