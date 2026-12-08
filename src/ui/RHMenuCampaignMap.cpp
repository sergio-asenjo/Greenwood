#include "SBWideStringConstructor.h"
namespace std {
template<> inline wstring &wstring::operator=(const unsigned short *source)
{
    size_type size = wcslen(source);
    bool (wstring::*grow)(size_type, bool) = &wstring::_Grow;
    if ((this->*grow)(size, true))
    {
        unsigned short *(*copy)(unsigned short *, const unsigned short *, size_t) = &wmemcpy;
        copy(_Ptr, source, size);
        _Eos(size);
    }
    return *this;
}
}
#include "RHUnk00408f50.h"
#include "RHMenuCampaignMap.h"
#include "RHPortraitRootLifetime.h"
#include "RHMenuScreenView.h"
#include "RHUnk00527870.h"
#include "SBWidgetRenderedConstructor.h"
#include "RHGameInputTranslator.h"
#include "SBUIBase.h"
#include "RHMission.h"
#include "RHCampaignCore.h"
#include "RHCampaignCommandLine.h"
#include "RHFontManager.h"
#include "RHGameMenuCalls.h"
#include "SBGeoBoundingBox2DCore.h"
#include "RHMenuCloseCalls.h"
#include <windows.h>
#include <stdio.h>
#include <stddef.h>
#include "RHShortMissionUpdateCalls.h"
#include "SBThreadedInput.h"


#include "RHMenuWindowClass.h"
#include "RHUnk00528400.h"
#include "RHMenuMissionDescription.h"
#include "RHUnk0053bf20.h"

DECOMP_SIZE_ASSERT(RHMapWideText, 0x10)
DECOMP_SIZE_ASSERT(RHMapTitleText, 0x10)
DECOMP_SIZE_ASSERT(SBGeoPoint2D, 0x08)
DECOMP_SIZE_ASSERT(RHMapBox, 0x14)
DECOMP_SIZE_ASSERT(RHMapWidget, 0xcc)
DECOMP_SIZE_ASSERT(RHMapLocation, 0x27c)
DECOMP_SIZE_ASSERT(RHMapCampaign, 0x1b0)
DECOMP_SIZE_ASSERT(RHMapWindow, 0x1990)
DECOMP_SIZE_ASSERT(RHMapDescription, 0x1c)
DECOMP_SIZE_ASSERT(RHMenuCampaignMap, 0x2704)
DECOMP_SIZE_ASSERT(RHUnk005276d0, 0x27c)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005276d0, m_mission) == 0x278)
DECOMP_STATIC_ASSERT(offsetof(RHMenuCampaignMap, m_close) == 0xcc)
DECOMP_STATIC_ASSERT(offsetof(RHMenuCampaignMap, m_locations) == 0x19c)
DECOMP_STATIC_ASSERT(offsetof(RHMenuCampaignMap, m_arrows) == 0x1a74)
DECOMP_STATIC_ASSERT(offsetof(RHMenuCampaignMap, m_description) == 0x226c)
DECOMP_STATIC_ASSERT(offsetof(RHMenuCampaignMap, m_label) == 0x25ec)
DECOMP_STATIC_ASSERT(offsetof(RHMenuCampaignMap, m_message) == 0x26ec)

DECOMP_SIZE_ASSERT(RHMenuEvent, 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHMenuEvent, m_next) == 0xc)

class RHUnk0048a970
{
public:
    void Unk(int);
};

// TEMPLATE: GAME 0x004238c0 FOLDED
// ?_Tidy@?$basic_string@GU?$char_traits@G@std@@V?$allocator@G@2@@std@@AAEX_N@Z

// TEMPLATE: GAME 0x004238c0 FOLDED
// ?Tidy@RHMapWideText@@QAEX_N@Z
void RHMapWideText::Tidy(bool built) throw()
{
    if (built && m_chars != 0)
    {
        unsigned char &references = *((unsigned char *)m_chars - 1);
        if (references == 0 || references == 255)
            operator delete(m_chars - 1);
        else
            --references;
    }
    m_chars = 0;
    m_size = 0;
    m_capacity = 0;
}

// FUNCTION: GAME 0x004577a0
unsigned RHMapCampaign::FUN_004577a0()
{
    return m_1a8;
}

// FUNCTION: GAME 0x004577b0
void RHMapCampaign::FUN_004577b0()
{
    m_1a8 = 0;
}

// LIBRARY: GAME 0x00525430
// ?append@?$basic_string@GU?$char_traits@G@std@@V?$allocator@G@2@@std@@QAEAAV12@PBGI@Z

extern wchar_t g_unk0x006c0b50[1];

// FUNCTION: GAME 0x00525de0
RHMenuCampaignMap::RHMenuCampaignMap(RHMenuWindow *parent, RHMenuWindowScreen *screen)
    : RHMenuWindow(parent, screen, 0x7b, false),
      m_font(screen->FUN_0053be80(std::string("Default"))),
      m_description(screen),
      m_label(RHGameLifetime00525560::SeparateBase),
      m_26fc(unsigned(-1)),
      m_2700(unsigned(-1))
{
    SBFontUnk0061e840 *font = m_font;
    SBGeoBoundingBox2D bounds0;
    SBGeoBoundingBox2D bounds1;
    RHGameLifetime00525560 &label = m_label;
    RHMenuShortMissionDescription &description = m_description;
    description.Create();
    m_locations[1].m_location.Create(g_unk0x006c0b50, RHMapBox(214.0f, 145.0f, 214.0f, 145.0f), 0, 0x82);
    m_locations[2].m_location.Create(g_unk0x006c0b50, RHMapBox(240.0f, 298.0f, 240.0f, 298.0f), 0, 0x83);
    m_locations[3].m_location.Create(g_unk0x006c0b50, RHMapBox(349.0f, 137.0f, 349.0f, 137.0f), 0, 0x84);
    m_locations[4].m_location.Create(g_unk0x006c0b50, RHMapBox(70.0f, 198.0f, 70.0f, 198.0f), 0, 0x80);
    m_locations[5].m_location.Create(g_unk0x006c0b50, RHMapBox(413.0f, 339.0f, 413.0f, 339.0f), 0, 0x81);
    m_locations[6].m_location.Create(g_unk0x006c0b50, RHMapBox(427.0f, 57.0f, 427.0f, 57.0f), 0, 0x7e);
    m_locations[7].m_location.Create(g_unk0x006c0b50, RHMapBox(307.0f, 238.0f, 307.0f, 238.0f), 0, 0x7f);
    m_locations[9].m_location.Create(g_unk0x006c0b50, RHMapBox(126.0f, 48.0f, 126.0f, 48.0f), 0, 0x7d);
    m_locations[1].m_location.SetMarker(&m_locations[1].m_1ac);
    m_locations[2].m_location.SetMarker(&m_locations[2].m_1ac);
    m_locations[3].m_location.SetMarker(&m_locations[3].m_1ac);
    m_locations[4].m_location.SetMarker(&m_locations[4].m_1ac);
    m_locations[5].m_location.SetMarker(&m_locations[5].m_1ac);
    m_locations[6].m_location.SetMarker(&m_locations[6].m_1ac);
    m_locations[7].m_location.SetMarker(&m_locations[7].m_1ac);
    m_locations[9].m_location.SetMarker(&m_locations[9].m_1ac);
    m_locations[1].m_1ac.Create(g_unk0x006c0b50, RHMapBox(220.0f, 178.0f, 220.0f, 178.0f), 0, 0xee);
    m_locations[2].m_1ac.Create(g_unk0x006c0b50, RHMapBox(246.0f, 331.0f, 246.0f, 331.0f), 0, 0xee);
    m_locations[3].m_1ac.Create(g_unk0x006c0b50, RHMapBox(355.0f, 170.0f, 355.0f, 170.0f), 0, 0xee);
    m_locations[4].m_1ac.Create(g_unk0x006c0b50, RHMapBox(102.0f, 260.0f, 102.0f, 260.0f), 0, 0xef);
    m_locations[5].m_1ac.Create(g_unk0x006c0b50, RHMapBox(443.0f, 369.0f, 443.0f, 369.0f), 0, 0xef);
    m_locations[6].m_1ac.Create(g_unk0x006c0b50, RHMapBox(474.0f, 106.0f, 474.0f, 106.0f), 0, 0xef);
    m_locations[7].m_1ac.Create(g_unk0x006c0b50, RHMapBox(349.0f, 299.0f, 349.0f, 299.0f), 0, 0xef);
    m_locations[9].m_1ac.Create(g_unk0x006c0b50, RHMapBox(171.0f, 89.0f, 171.0f, 89.0f), 0, 0xef);
    m_locations[4].m_e0.Create(g_unk0x006c0b50, RHMapBox(109.0f, 176.0f, 109.0f, 176.0f), 0, 0xe1);
    m_locations[5].m_e0.Create(g_unk0x006c0b50, RHMapBox(452.0f, 316.0f, 452.0f, 316.0f), 0, 0xe1);
    m_locations[6].m_e0.Create(g_unk0x006c0b50, RHMapBox(486.0f, 33.0f, 486.0f, 33.0f), 0, 0xe1);
    m_locations[7].m_e0.Create(g_unk0x006c0b50, RHMapBox(319.0f, 217.0f, 319.0f, 217.0f), 0, 0xe1);
    m_locations[9].m_e0.Create(g_unk0x006c0b50, RHMapBox(173.0f, 33.0f, 173.0f, 33.0f), 0, 0xe1);
    m_arrows[0].Create(g_unk0x006c0b50, RHMapBox(0.0f, 0.0f, 0.0f, 0.0f), 0, 0xeb);
    m_arrows[1].Create(g_unk0x006c0b50, RHMapBox(144.0f, 173.0f, 144.0f, 173.0f), 0, 0xe3);
    m_arrows[2].Create(g_unk0x006c0b50, RHMapBox(493.0f, 159.0f, 493.0f, 159.0f), 0, 0xe4);
    m_arrows[3].Create(g_unk0x006c0b50, RHMapBox(255.0f, 26.0f, 255.0f, 26.0f), 0, 0xe5);
    m_arrows[4].Create(g_unk0x006c0b50, RHMapBox(141.0f, 322.0f, 141.0f, 322.0f), 0, 0xe6);
    m_arrows[5].Create(g_unk0x006c0b50, RHMapBox(65.0f, 106.0f, 65.0f, 106.0f), 0, 0xe7);
    m_arrows[6].Create(g_unk0x006c0b50, RHMapBox(77.0f, 24.0f, 77.0f, 24.0f), 0, 0xe8);
    m_arrows[7].Create(g_unk0x006c0b50, RHMapBox(250.0f, 123.0f, 250.0f, 123.0f), 0, 0xe9);
    m_arrows[8].Create(g_unk0x006c0b50, RHMapBox(179.0f, 115.0f, 179.0f, 115.0f), 0, 0xea);
    {
        RHMapTitleText text(std::allocator<unsigned short>(), g_unk0x006c0b50);
        m_arrows[9].Create(reinterpret_cast<const std::wstring &>(text), RHMapBox(0.0f, 0.0f, 0.0f, 0.0f), 0, 0xec);
    }
    {
        RHMapWideText text(
            // STRING: GAME 0x006b096c
            L"MoneyScoreWarCrimes");
        label.Create(reinterpret_cast<const std::wstring &>(text), RHMapBox(100.0f, 460.0f, 540.0f, 480.0f), 0, unsigned(-1));
    }
    ((RHPopupRenderer0060dbc0 *)&m_label.m_renderer)->FUN_0060e0d0(font, font, font, font);
    *(bool *)((char *)&m_label + 0xf8) = true;
}

// FUNCTION: GAME 0x00525a00
void RHMenuCampaignMap::RouteEvent(RHMenuEvent *event)
{
    if (HandleEvent(event))
        ((RHUnk0048a970 *)this)->Unk((int)event);
}

// FUNCTION: GAME 0x00525a20
bool RHMenuCampaignMap::HandleEvent(RHMenuEvent *event)
{
    bool handled = false;
    if (event->m_type == 2 && event->m_widget == (char *)this + 0xcc)
        handled = ((RHMenuCloseCalls *)this)->FUN_0052b520(2, event->m_widget, event->m_data);
    if (event->m_type == 2 && event->m_widget == (char *)this + 0x418)
        handled = FUN_00528560(2, event->m_widget, event->m_data);
    if (event->m_type == 2 && event->m_widget == (char *)this + 0x694)
        handled = FUN_00528560(2, event->m_widget, event->m_data);
    if (event->m_type == 2 && event->m_widget == (char *)this + 0x910)
        handled = FUN_00528560(2, event->m_widget, event->m_data);
    if (event->m_type == 2 && event->m_widget == (char *)this + 0xb8c)
        handled = FUN_00528560(2, event->m_widget, event->m_data);
    if (event->m_type == 2 && event->m_widget == (char *)this + 0xe08)
        handled = FUN_00528560(2, event->m_widget, event->m_data);
    if (event->m_type == 2 && event->m_widget == (char *)this + 0x1084)
        handled = FUN_00528560(2, event->m_widget, event->m_data);
    if (event->m_type == 2 && event->m_widget == (char *)this + 0x1300)
        handled = FUN_00528560(2, event->m_widget, event->m_data);
    if (event->m_type == 2 && event->m_widget == (char *)this + 0x17f8)
        handled = FUN_00528560(2, event->m_widget, event->m_data);
    if (event->m_type == 0 && event->m_widget == (char *)this + 0x418)
        handled = FUN_005287d0(0, event->m_widget, event->m_data);
    if (event->m_type == 0 && event->m_widget == (char *)this + 0x694)
        handled = FUN_005287d0(0, event->m_widget, event->m_data);
    if (event->m_type == 0 && event->m_widget == (char *)this + 0x910)
        handled = FUN_005287d0(0, event->m_widget, event->m_data);
    if (event->m_type == 0 && event->m_widget == (char *)this + 0xb8c)
        handled = FUN_005287d0(0, event->m_widget, event->m_data);
    if (event->m_type == 0 && event->m_widget == (char *)this + 0xe08)
        handled = FUN_005287d0(0, event->m_widget, event->m_data);
    if (event->m_type == 0 && event->m_widget == (char *)this + 0x1084)
        handled = FUN_005287d0(0, event->m_widget, event->m_data);
    if (event->m_type == 0 && event->m_widget == (char *)this + 0x1300)
        handled = FUN_005287d0(0, event->m_widget, event->m_data);
    if (event->m_type == 0 && event->m_widget == (char *)this + 0x17f8)
        handled = FUN_005287d0(0, event->m_widget, event->m_data);
    if (event->m_type == 1 && event->m_widget == (char *)this + 0x418)
        handled = FUN_00528730(1, event->m_widget, event->m_data);
    if (event->m_type == 1 && event->m_widget == (char *)this + 0x694)
        handled = FUN_00528730(1, event->m_widget, event->m_data);
    if (event->m_type == 1 && event->m_widget == (char *)this + 0x910)
        handled = FUN_00528730(1, event->m_widget, event->m_data);
    if (event->m_type == 1 && event->m_widget == (char *)this + 0xb8c)
        handled = FUN_00528730(1, event->m_widget, event->m_data);
    if (event->m_type == 1 && event->m_widget == (char *)this + 0xe08)
        handled = FUN_00528730(1, event->m_widget, event->m_data);
    if (event->m_type == 1 && event->m_widget == (char *)this + 0x1084)
        handled = FUN_00528730(1, event->m_widget, event->m_data);
    if (event->m_type == 1 && event->m_widget == (char *)this + 0x1300)
        handled = FUN_00528730(1, event->m_widget, event->m_data);
    if (event->m_type == 1 && event->m_widget == (char *)this + 0x17f8)
        handled = FUN_00528730(1, event->m_widget, event->m_data);
    if (event->m_type == 0x1000 && event->m_widget == *(void **)((char *)this + 0x26fc))
        handled = FUN_00528520(0x1000, (unsigned)event->m_widget, (unsigned)event->m_data);
    if (event->m_type == 0x1000 && event->m_widget == *(void **)((char *)this + 0x2700))
        handled = FUN_00528550(0x1000, (unsigned)event->m_widget, (unsigned)event->m_data);
    return handled;
}

// SYNTHETIC: GAME 0x005276b0
// RHMenuCampaignMap::`scalar deleting destructor'

// FUNCTION: GAME 0x005278d0
RHMenuCampaignMap::~RHMenuCampaignMap()
{
    for (unsigned i = 0; i != 10; ++i) {
        RHPortraitRootList::FUN_0061a920(&m_locations[i].m_location);
        RHPortraitRootList::FUN_0061a920(&m_locations[i].m_e0);
        RHPortraitRootList::FUN_0061a920(&m_locations[i].m_1ac);
    }
    for (unsigned j = 0; j != 10; ++j)
        RHPortraitRootList::FUN_0061a920(&m_arrows[j]);
    RHPortraitRootList::FUN_0061a920(&m_close);
    RHPortraitRootList::FUN_0061a920(&m_label);
}

// FUNCTION: GAME 0x00527a70
void RHMenuCampaignMap::FUN_00527a70(signed char state)
{
    if (state != -1)
    {
        unsigned i = 0;
        int selected = state;
        RHMapWidget *arrow = (RHMapWidget *)((char *)this + 0x1a74);
        for (; i < 10; ++i, ++arrow)
        {
            if (selected == i)
            {
                void *mission = ((RHMapLocation *)((char *)this + 0x19c))[FUN_00527cc0(i)].m_278;
                if (mission)
                {
                    unsigned type = *(unsigned *)((char *)*(void **)mission + 0x34);
                    if (type == 5 || type == 1)
                        FUN_0061ab10(arrow);
                }
            }
            else
                FUN_0061aa30(arrow);
        }
    }
}

// FUNCTION: GAME 0x00527ae0
void RHMenuCampaignMap::FUN_00527ae0(signed char state)
{
    bool accessible[5] = {false, false, false, false, false};
    unsigned locations[5] = {5, 6, 4, 9, 7};
    switch (state)
    {
    case 1: case 2: accessible[0] = true; break;
    case 3: case 4: accessible[0] = true; accessible[1] = true; break;
    case 5: case 6: accessible[0] = true; accessible[1] = true; accessible[2] = true; break;
    case 7: case 8: accessible[0] = true; accessible[1] = true; accessible[2] = true; accessible[3] = true; break;
    case 9: accessible[0] = true; accessible[1] = true; accessible[2] = true; accessible[3] = true; accessible[4] = true; break;
    }
    unsigned i = 0;
    unsigned *location = locations;
    for (; i != 5; ++i, ++location)
    {
        bool enabled = accessible[i];
        unsigned index = *location;
        if (enabled)
            FUN_0061ab10((char *)this + (index + 1) * 0x27c);
        else
            FUN_0061aa30((char *)this + (index + 1) * 0x27c);
    }
}

// FUNCTION: GAME 0x00527c00
void RHMenuCampaignMap::FUN_00527c00(const std::vector<void *> &missions)
{
    for (std::vector<void *>::const_iterator it = missions.begin(); it != missions.end(); ++it)
    {
        RHMission *mission = (RHMission *)*it;
        unsigned locationIndex = *(unsigned *)((char *)mission->m_profile + 0x3c);
        char *base = (char *)this + locationIndex * 0x27c;
        RHMapLocation *location = (RHMapLocation *)(base + 0x19c);
        ((RHMapWidget *)location)->V54(true);
        unsigned count = *(unsigned short *)((char *)mission->m_profile + 0x4c);
        *((bool *)location + 0xcc) = (unsigned short)mission->m_4 == count - 1;
        *(unsigned *)((char *)location + 0xd4) = 1000;
        if ((char)mission->FUN_0054cc20())
        {
            FUN_0061ab10(base + 0x348);
            *(bool *)(base + 0x34c) = true;
        }
        else
        {
            FUN_0061aa30(base + 0x348);
            *(bool *)(base + 0x34c) = false;
        }
        *(void **)(base + 0x414) = mission;
    }
}

static inline bool CreateCampaignWindow(RHMenuWindow &window, const RHMapBox &bounds, const std::wstring &title)
{
    return window.RHMenuWindow::FUN_0061a1e0(title, bounds, 0);
}

static inline void CreateCampaignClose(RHGameLifetime00515d30 &button, const RHMapBox &bounds, const RHMapWideText &title)
{
    button.Create(reinterpret_cast<const std::wstring &>(title), bounds, 0, 0x7c);
}

// FUNCTION: GAME 0x00527d20
bool RHMenuCampaignMap::Create()
{
    bool created = CreateCampaignWindow(*this, RHMapBox(0.0f, 0.0f, 629.0f, 480.0f),
        // STRING: GAME 0x006b09fc
        L"Campaign Map");
    if (created)
    {
        RHMapCampaign *campaign = (RHMapCampaign *)g_unk0x6c07fc;
        RHMapWidget *arrow = (RHMapWidget *)((char *)this + 0x1a74);
        for (unsigned count = 10; count != 0; --count, ++arrow)
            FUN_0061a800(arrow);
        RHMapLocation *locations = (RHMapLocation *)((char *)this + 0x19c);
        for (unsigned i = 0; i < 10; ++i)
        {
            if (i != 8 && i != 0)
            {
                RHMapWidget *flag = &locations[i].m_e0;
                FUN_0061a800((char *)flag - 0xe0);
                FUN_0061a800(&locations[i].m_1ac);
                if (i != 1 && i != 2 && i != 3)
                    FUN_0061a800(flag);
                FUN_0061aa30(&locations[i].m_1ac);
                locations[i].m_1ac.m_04[0] = 0;
            }
        }
        FUN_005284b0();
        FUN_00527c00(campaign->FUN_00528050());
        FUN_00527a70(campaign->UnkState());
        FUN_00527ae0(campaign->UnkState());
        if (campaign->FUN_00528050().size() == 0)
        {
            {
                CreateCampaignClose(m_close, RHMapBox(574.0f, 5.0f, 595.0f, 26.0f),
                    // STRING: GAME 0x006b09f4
                    RHMapWideText(L"OK"));
            }
            FUN_0061a800((char *)this + 0xcc);
            SBAssert(0,
                     // STRING: GAME 0x006b099c
                     "P:\\Robin Hood\\RHMenuCampaignMap.cpp", 0x1a6,
                     // STRING: GAME 0x006b09c0
                     "Campaign map : warning no missions are accessible.");
        }
        FUN_0061a800((char *)this + 0x25ec);
        FUN_00528810();
        DisplayPseudoMissionDebriefing();
        return true;
    }
    return false;
}

// FUNCTION: GAME 0x00528050
std::vector<void *> RHMapCampaign::FUN_00528050()
{
    return m_154;
}

// FUNCTION: GAME 0x005280d0
void RHMenuCampaignMap::DisplayPseudoMissionDebriefing()
{
    RHMapCampaign *campaign = (RHMapCampaign *)g_unk0x6c07fc;
    if (campaign->FUN_004577a0() != 0)
    {
        if (m_2700 != unsigned(-1))
        {
            std::wstring message;
            *((char *)this + 0x5d) = 1;
            (*(RHMapWindow **)((char *)this + 0xb4))->FUN_0053bb30(m_2700);
            m_2700 = unsigned(-1);
            bool won = campaign->FUN_004577a0() == 1;
            RHMapDescription description;
            char directory[0x104];
            GetCurrentDirectoryA(0x104, directory);
            SetCurrentDirectoryA(g_unk0x006c0580.m_e0.c_str());
            unsigned mission = campaign->m_1ac;
            if (!description.FUN_0063cda0(mission))
                SBAssert(0,
                         // STRING: GAME 0x006b0948
                         "P:\\Robin Hood\\RHMenuCampaignMap.cpp", 0x1ec,
                         // STRING: GAME 0x006afa88
                         "Warning: unable to load the resource description for the mission '%s'\n", &mission);
            SetCurrentDirectoryA(directory);
            RHMapDescription::Entry *entry = description.FUN_0063c9e0(mission);
            unsigned resource = won ? entry->m_2c.m_4 : entry->m_2c.m_c;
            RHMapResources *resources = g_unk0x006c1840;
            if (!resources->FUN_00600fc0(resource) || !resources->FUN_006009e0(resource, 0, message))
            {
                if (won)
                    message = FUN_005e23d0(0x104);
                else
                    message = FUN_005e23d0(0x103);
            }
            FUN_00529e60(*(RHMapWindow **)((char *)this + 0xb4), message, won, 0);
            (*(RHMapWindow **)((char *)this + 0xb4))->FUN_0053c7e0();
            campaign->FUN_004577b0();
            if (campaign->m_100.value == 0)
                (*(RHMapWindow **)((char *)this + 0xb4))->FUN_0053bbe0();
        }
        else
        {
            *((char *)this + 0x5d) = 0;
            m_2700 = (*(RHMapWindow **)((char *)this + 0xb4))->FUN_0053baa0(0x1f4);
        }
    }
}

#define m_locations ((RHMapLocation *)((char *)this + 0x19c))

// FUNCTION: GAME 0x005284b0
void RHMenuCampaignMap::FUN_005284b0()
{
    for (unsigned i = 0; i < 10; ++i)
    {
        ((RHMapWidget *)&m_locations[i])->V54(false);
        FUN_0061aa30(&m_locations[i].m_e0);
        FUN_0061aa30(&m_locations[i].m_1ac);
        m_locations[i].m_1ac.m_04[0] = 0;
        m_locations[i].m_278 = 0;
    }
    RHMapWidget *arrow = (RHMapWidget *)((char *)this + 0x1a74);
    for (unsigned count = 10; count != 0; --count, ++arrow)
        FUN_0061aa30(arrow);
}
#undef m_locations

// FUNCTION: GAME 0x00528520
bool RHMenuCampaignMap::FUN_00528520(unsigned, unsigned, unsigned)
{
    (*(RHMapWindow **)((char *)this + 0xb4))->FUN_0053bb30(*(unsigned long *)((char *)this + 0x26fc));
    *(unsigned long *)((char *)this + 0x26fc) = unsigned(-1);
    FUN_00528810();
    return false;
}

// FUNCTION: GAME 0x00528550
bool RHMenuCampaignMap::FUN_00528550(unsigned, unsigned, unsigned)
{
    DisplayPseudoMissionDebriefing();
    return false;
}

// FUNCTION: GAME 0x005286b0
std::vector<void *> RHMapCampaign::FUN_005286b0()
{
    return *(std::vector<void *> *)((char *)this + 0x164);
}

// FUNCTION: GAME 0x00528560
bool RHMenuCampaignMap::FUN_00528560(int, void *widget, void *)
{
    RHMapLocation *location = (RHMapLocation *)((RHUnk00528400 *)this)->FUN_00528480((RHUnk00528410 *)widget);
    RHMenuMissionDescription description((RHMenuWindow *)this,
        *(RHMenuWindowScreen **)((char *)this + 0xb4), (RHMission *)location->m_278);
    ((RHGameMenuCalls *)((char *)this + 0x226c))->FUN_00544b30();
    unsigned long previous = (unsigned long)(*(RHUnk0053bf20 **)((char *)this + 0xb4))->FUN_0053bf20();
    (*(RHMenuScreenView **)((char *)this + 0xb4))->FUN_0053be40(0);
    description.Create();
    description.FUN_00544b80(true, true);
    (*(RHMenuScreenView **)((char *)this + 0xb4))->FUN_0053be40(previous);
    switch (description.GetUserChoice())
    {
    case 1:
        FUN_00527c00(((RHMapCampaign *)g_unk0x6c07fc)->FUN_005286b0());
        ((RHCampaign *)g_unk0x6c07fc)->FUN_004562a0();
        break;
    case 0:
        ((RHGameMenuCalls *)this)->FUN_00544b30();
        break;
    }
    FUN_00528810();
    DisplayPseudoMissionDebriefing();
    description.FUN_00544300();
    (*(RHMapWindow **)((char *)this + 0xb4))->FUN_0053c7e0();
    return true;
}

// FUNCTION: GAME 0x00528730
bool RHMenuCampaignMap::FUN_00528730(int, void *, void *)
{
    RHMapWidget *description = (RHMapWidget *)((char *)this + 0x226c);
    RHMenuScreenView *screen = *(RHMenuScreenView **)((char *)this + 0xb4);
    if (screen->FUN_0053c320(description))
    {
        SBGeoBoundingBox2D bounds(description->V24());
        ((RHGameMenuCalls *)description)->FUN_00544b30();
        (*(RHMenuScreenView **)((char *)this + 0xb4))->FUN_0053c7f0((unsigned long)&bounds);
    }
    return true;
}

// FUNCTION: GAME 0x005287d0
bool RHMenuCampaignMap::FUN_005287d0(int, void *widget, void *)
{
    RHMapLocation *location = (RHMapLocation *)((RHUnk00528400 *)this)->FUN_00528480((RHUnk00528410 *)widget);
    RHShortMissionUpdateCalls *description = (RHShortMissionUpdateCalls *)((char *)this + 0x226c);
    description->FUN_00540ed0((RHMission *)location->m_278);
    ((RHMenuWindow *)description)->FUN_00544b80(false, false);
    return true;
}

// FUNCTION: GAME 0x00528810
void RHMenuCampaignMap::FUN_00528810()
{
    unsigned converted = g_unk0x6c07fc->Get(4);
    unsigned remaining = g_unk0x6c07fc->Get(5);
    unsigned percentage = 0;
    if (converted != 0 || remaining != 0)
        percentage = converted * 100 / (converted + remaining);
    unsigned short money[0x100];
    unsigned short message[0x100];
    swprintf(money, FUN_005e23d0(0xf4).c_str(), g_unk0x6c07fc->Get(1));
    swprintf(message,
             // STRING: GAME 0x006b0a18
             L"%s -  %s : %d  -  %s : %d%%", money,
             FUN_005e23d0(0x40).c_str(), g_unk0x6c07fc->Get(2),
             FUN_005e23d0(0xf3).c_str(), percentage);
    ((RHMapWidget *)((char *)this + 0x25ec))->V2c((const RHMapTitleText &)std::wstring(message));
}

#include "RHMenuShortMissionDescriptionCore.h"

// FUNCTION: GAME 0x00528a60
void RHMenuCampaignMap::HandlePreRefresh()
{
    RHMenuShortMissionDescription *widget = (RHMenuShortMissionDescription *)((char *)this + 0x226c);
    if ((*(RHMenuScreenView **)((char *)this + 0xb4))->FUN_0053c320(widget))
        widget->FUN_00541060();
}

// SYNTHETIC: GAME 0x00528a80
// ??0RHGameLifetime00515f00@@QAE@XZ

typedef RHPortraitRenderer0060d470 SBUIUnk0060da20;

#include "RHMobileUnk00607da0.h"

template<class T>
static T &RHMapWidgetField(void *object, unsigned offset)
{
    return *(T *)((char *)object + offset);
}

class RHMapBlinkParent
{
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
};

struct RHMapCachedEvent
{
    unsigned char m_prefix[0x5c];
    unsigned m_type;
    unsigned m_bounds[5];
    void *m_widget;
    void *m_next;
};

class RHUnk00528ad0
{
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual unsigned V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual unsigned V34(unsigned);
    unsigned *FUN_00528ad0(unsigned index);
    void FUN_00528b70();
    void FUN_00528bb0();
    unsigned FUN_00528be0();
    unsigned *MakeEvent(unsigned index)
    {
        RHMapWidgetField<unsigned>(this, 0xc8) = index;
        ((RHMobileUnk00607da0 *)((char *)this + 0x60))->FUN_00607da0(
            *(RHMobileUnk00607da0 *)((RHPortraitRenderer0060d470 *)((char *)this + 0x80))->FUN_0060d690());
        RHMapCachedEvent *event = (RHMapCachedEvent *)this;
        event->m_type = V34(V24());
        event->m_next = 0;
        event->m_widget = this;
        return &event->m_type;
    }
};

typedef RHPopupRenderer0060dbc0 SBUIUnk0060dd00;

class RHUnk005254f0
{
public:
    void FUN_005254f0();
    unsigned FUN_00525510(unsigned id);
    unsigned *FUN_005257c0(unsigned index);
    unsigned *FUN_00525830(unsigned index);
    void FUN_00525840();
};

void RHGameLifetime00525880::DrawWidget()
{
    m_renderer.FUN_0060dd10(WidgetState());
}

unsigned RHGameLifetime00525880::SelectWidgetResource(unsigned id)
{
    unsigned previous = m_renderer.m_surfaces[m_renderer.m_48 & 1];
    unsigned current = id == 255 ? 0 : m_renderer.FUN_0060dc20(id);
    if (current == (unsigned)-1)
        return 3;
    if (previous != current)
        return current == 0 ? 2 : 1;
    return 0;
}

void RHGameLifetime00525560::ResetWidget()
{
    m_fc = true;
    m_fd = true;
    RHGameWidgetLifetimeBase::ResetWidget();
}

unsigned long *RHGameLifetime00525560::UpdateWidget(unsigned index)
{
    bool &dirty = (index & 1) ? m_fd : m_fc;
    if (!dirty)
        return 0;
    dirty = false;
    return MakeWidgetFrame(index);
}

RHPortraitWidgetEvent *RHGameLifetime00525560::HandleWidget(const RHPortraitWidgetInput &)
{
    return 0;
}

int RHGameLifetime00525560::WidgetState()
{
    return m_04 == 1 ? 1 : 255;
}

// FUNCTION: GAME 0x005254f0
void RHUnk005254f0::FUN_005254f0()
{
    ((RHPopupRenderer0060dbc0 *)((char *)this + 0x80))->FUN_0060dd10(
        ((RHUnk00528ad0 *)this)->V24());
}

// FUNCTION: GAME 0x00525510
unsigned RHUnk005254f0::FUN_00525510(unsigned id)
{
    SBUIUnk0060dd00 *renderer = (SBUIUnk0060dd00 *)((char *)this + 0x80);
    unsigned previous = ((unsigned *)((char *)renderer + 0x40))[
        RHMapWidgetField<unsigned>(renderer, 0x48) & 1];
    unsigned current = id == 255 ? 0 : renderer->FUN_0060dc20(id);
    if (current == (unsigned)-1)
        return 3;
    if (previous != current)
        return current == 0 ? 2 : 1;
    return 0;
}

// Parked: nested string assignment inlines cleanup and self-assignment erasure at different depths.
// STUB: GAME 0x005255c0
void RHGameLifetime00525560::SetWidgetText(const std::wstring &text)
{
    RHMapWidgetField<bool>(this, 0xfc) = true;
    RHMapWidgetField<bool>(this, 0xfd) = true;
    RHMapWidgetField<std::wstring>(this, 0x10) = text;
    RHMapWidgetField<std::wstring>(this, 0xa8) = text;
}

// FUNCTION: GAME 0x005257c0
unsigned *RHUnk005254f0::FUN_005257c0(unsigned index)
{
    bool &dirty = RHMapWidgetField<bool>(this, 0xfc + (index & 1));
    if (dirty == true)
    {
        dirty = false;
        return ((RHUnk00528ad0 *)this)->MakeEvent(index);
    }
    return 0;
}

// FUNCTION: GAME 0x00525830
unsigned *RHUnk005254f0::FUN_00525830(unsigned index)
{
    return 0;
}

// FUNCTION: GAME 0x00525840
void RHUnk005254f0::FUN_00525840()
{
    RHMapWidgetField<bool>(this, 0xfc) = true;
    RHMapWidgetField<bool>(this, 0xfd) = true;
    RHMapWidgetField<unsigned>(this, 0xc0) = -1;
    RHMapWidgetField<unsigned>(this, 0xc4) = -1;
}

// SYNTHETIC: GAME 0x00525560
// ??1RHGameLifetime00525560@@UAE@XZ

#pragma inline_depth(1)
// FUNCTION: GAME 0x00525860
void *RHGameLifetime00525880::FUN_005dee10(unsigned flags)
{
    this->RHGameLifetime00525880::~RHGameLifetime00525880();
    if (flags & 1)
        operator delete(this);
    return this;
}

// SYNTHETIC: GAME 0x00525880
// ??1RHGameLifetime00525880@@UAE@XZ

// FUNCTION: GAME 0x005258e0
void *RHGameLifetime00525560::FUN_005dee10(unsigned flags)
{
    this->RHGameLifetime00525560::~RHGameLifetime00525560();
    if (flags & 1)
        operator delete(this);
    return this;
}
#pragma inline_depth()

// FUNCTION: GAME 0x00525900
RHGameLifetime00525880::RHGameLifetime00525880()
{
}

void RHMapTailEmit(void *object, unsigned index, const std::wstring &text)
{
    RHUnk005254f0 *widget = (RHUnk005254f0 *)object;
    widget->FUN_005254f0();
    widget->FUN_00525510(index);
    ((RHGameLifetime00525560 *)object)->RHGameLifetime00525560::SetWidgetText(text);
    widget->FUN_005257c0(index);
    widget->FUN_00525830(index);
    widget->FUN_00525840();
    ((RHGameLifetime00525560 *)object)->RHGameLifetime00525880::FUN_005dee10(0);
    ((RHGameLifetime00525560 *)object)->RHGameLifetime00525560::FUN_005dee10(0);
}

// FUNCTION: GAME 0x00528ad0
unsigned *RHUnk00528ad0::FUN_00528ad0(unsigned index)
{
    if (RHMapWidgetField<bool>(this, 0xcc))
    {
        unsigned now = GetTickCount();
        if (now - RHMapWidgetField<unsigned>(this, 0xd0) >= RHMapWidgetField<unsigned>(this, 0xd4))
        {
            bool blinking = RHMapWidgetField<bool>(this, 0xcd);
            RHMapWidgetField<unsigned>(this, 0xd0) = now;
            RHMapWidgetField<bool>(this, 0xcd) = !blinking;
        }
    }
    unsigned *event = MakeEvent(index);
    if (event && *event)
    {
        RHMapBlinkParent *parent = RHMapWidgetField<RHMapBlinkParent *>(this, 0xd8);
        if (parent)
            parent->V10();
    }
    return event;
}

// FUNCTION: GAME 0x00528b70
void RHUnk00528ad0::FUN_00528b70()
{
    ((SBUIUnk0060da20 *)((char *)this + 0x80))->FUN_0060da20(V24());
    RHMapBlinkParent *parent = RHMapWidgetField<RHMapBlinkParent *>(this, 0xd8);
    if (parent && RHMapWidgetField<bool>(this, 0xdc) == true && RHMapWidgetField<bool>(parent, 4) == true)
        parent->V0c();
}

// FUNCTION: GAME 0x00528bb0
void RHUnk00528ad0::FUN_00528bb0()
{
    RHMapWidgetField<int>(this, 0xc0) = -1;
    RHMapWidgetField<int>(this, 0xc4) = -1;
    RHMapWidgetField<bool>(this, 0xdc) = true;
    RHMapBlinkParent *parent = RHMapWidgetField<RHMapBlinkParent *>(this, 0xd8);
    if (parent)
        parent->V10();
}

// FUNCTION: GAME 0x00528be0
unsigned RHUnk00528ad0::FUN_00528be0()
{
    if (RHMapWidgetField<bool>(this, 0xcc) == true &&
        RHMapWidgetField<bool>(this, 4) == true && RHMapWidgetField<int>(this, 0x7c) == 0)
    {
        unsigned result = (RHMapWidgetField<bool>(this, 0xcd) ? 1 : 0) + 1;
        V10();
        return result;
    }
    if (!RHMapWidgetField<bool>(this, 4))
        return 0;
    unsigned result;
    switch (RHMapWidgetField<unsigned>(this, 0x7c))
    {
    case 2:
    case 3:
        return 3;
    case 1:
        return 2;
    case 0:
        result = 1;
        break;
    }
    if (result == 1 && !RHMapWidgetField<bool>(this, 6))
        result = 255;
    return result;
}

// FUNCTION: GAME 0x005276d0
RHUnk005276d0::RHUnk005276d0()
{
}

// FUNCTION: GAME 0x005277b0
RHUnk005276d0::~RHUnk005276d0()
{
}

// SYNTHETIC: GAME 0x00527870
// ??1RHUnk00527870@@UAE@XZ

#pragma inline_depth(1)
// FUNCTION: GAME 0x00528c70
void *RHUnk00527870::FUN_005dee10(unsigned flags)
{
    this->RHUnk00527870::~RHUnk00527870();
    if (flags & 1)
        operator delete(this);
    return this;
}
#pragma inline_depth()

void EmitRHMapBlink(RHUnk00528ad0 *blink)
{
    blink->FUN_00528ad0(0);
    blink->FUN_00528b70();
    blink->FUN_00528bb0();
    blink->FUN_00528be0();
    ((RHUnk00527870 *)blink)->RHUnk00527870::FUN_005dee10(0);
}

#include "RHUnk00641782.h"

struct RHMapTreeNode
{
    RHMapTreeNode *left;
    RHMapTreeNode *parent;
    RHMapTreeNode *right;
};

struct RHMapTreeIterator
{
    RHMapTreeNode *node;
};

class RHMapTree
{
public:
    void FUN_0053ad50();
    RHMapTreeIterator FUN_0053d2f0(RHMapTreeIterator first, RHMapTreeIterator last);
    undefined m_00[4];
    RHMapTreeNode *m_head;
    bool m_multi;
    undefined m_09[3];
    unsigned m_size;
};

// GLOBAL: GAME 0x006c0c24
unsigned g_unk0x006c0c24 = 0;

// GLOBAL: GAME 0x006c0c28
RHMapTreeNode *g_unk0x006c0c28 = 0;

struct RHMapStringNode
{
    RHMapStringNode *m_00;
    RHMapStringNode *m_04;
    RHMapStringNode *m_08;
    std::pair<const std::string, SBFontUnk0061e840 *> m_0c;
    int m_20;
};

struct RHMapStringIterator
{
    RHMapStringNode *m_node;
    RHMapStringIterator operator++(int);
};

typedef std::pair<RHMapStringIterator, bool> RHMapStringInsertResult;

DECOMP_SIZE_ASSERT(RHMapStringIterator, 4)
DECOMP_SIZE_ASSERT(RHMapStringInsertResult, 8)
DECOMP_STATIC_ASSERT(offsetof(RHMapStringInsertResult, second) == 4)

void RHMapConstructValue(std::pair<const std::string, SBFontUnk0061e840 *> *, const std::pair<const std::string, SBFontUnk0061e840 *> &);

class RHMapStringTree
{
public:
    RHMapStringInsertResult FUN_0053d4a0(const std::pair<const std::string, SBFontUnk0061e840 *> &);
    RHMapStringInsertResult Insert(const std::pair<const std::string, SBFontUnk0061e840 *> &value)
    {
        typedef RHMapStringInsertResult (RHMapStringTree::*InsertValue)(const std::pair<const std::string, SBFontUnk0061e840 *> &);
        InsertValue insert = &RHMapStringTree::FUN_0053d4a0;
        RHMapStringInsertResult result = (this->*insert)(value);
        return RHMapStringInsertResult(result.first, result.second);
    }
    RHMapStringIterator FUN_0053dcb0(RHMapStringNode *, RHMapStringNode *, const std::pair<const std::string, SBFontUnk0061e840 *> &);
    RHMapStringNode *FUN_0053dfc0(const std::string &);
    SBFontUnk0061e840 *&FUN_0053cd30(const std::string &);
    RHMapStringIterator FUN_0053d610(RHMapStringIterator);
    void FUN_0053db40(RHMapStringNode *);
    static RHMapStringNode *&Left(RHMapStringNode *node) { return node->m_00; }
    static RHMapStringNode *&Parent(RHMapStringNode *node) { return node->m_04; }
    static RHMapStringNode *&Right(RHMapStringNode *node) { return node->m_08; }
    static int &Color(RHMapStringNode *node) { return node->m_20; }
    RHMapStringNode *&Root() { return m_head->m_04; }
    RHMapStringNode *&Leftmost() { return m_head->m_00; }
    RHMapStringNode *&Rightmost() { return m_head->m_08; }
    inline void RotateLeft(RHMapStringNode *node)
    {
        RHUnk00641782 lock;
        RHMapStringNode *right = node->m_08;
        node->m_08 = right->m_00;
        if (right->m_00 != (RHMapStringNode *)g_unk0x006c0c28) right->m_00->m_04 = node;
        right->m_04 = node->m_04;
        if (node == m_head->m_04) m_head->m_04 = right;
        else if (node == node->m_04->m_00) node->m_04->m_00 = right;
        else node->m_04->m_08 = right;
        right->m_00 = node;
        node->m_04 = right;
    }
    inline void RotateRight(RHMapStringNode *node)
    {
        RHUnk00641782 lock;
        RHMapStringNode *left = node->m_00;
        node->m_00 = left->m_08;
        if (left->m_08 != (RHMapStringNode *)g_unk0x006c0c28) left->m_08->m_04 = node;
        left->m_04 = node->m_04;
        if (node == m_head->m_04) m_head->m_04 = left;
        else if (node == node->m_04->m_08) node->m_04->m_08 = left;
        else node->m_04->m_00 = left;
        left->m_08 = node;
        node->m_04 = left;
    }
    unsigned m_00;
    RHMapStringNode *m_head;
    unsigned m_08;
    unsigned m_count;
};

DECOMP_SIZE_ASSERT(RHMapStringTree, 0x10)
DECOMP_SIZE_ASSERT(RHMapStringNode, 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHMapStringTree, m_head) == 4)
DECOMP_STATIC_ASSERT(offsetof(RHMapStringTree, m_08) == 8)
DECOMP_STATIC_ASSERT(offsetof(RHMapStringTree, m_count) == 0xc)
DECOMP_STATIC_ASSERT(offsetof(RHMapStringNode, m_0c) == 0xc)
DECOMP_STATIC_ASSERT(offsetof(RHMapStringNode, m_20) == 0x20)

struct RHMapTreeDecNode
{
    RHMapTreeDecNode *m_00;
    RHMapTreeDecNode *m_04;
    RHMapTreeDecNode *m_08;
    int m_0c;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
};

static inline RHMapTreeDecNode *&RHMapTreeDecLeft(RHMapTreeDecNode *value) { return value->m_00; }

static inline RHMapTreeDecNode *RHMapTreeDecMax(RHMapTreeDecNode *node)
{
    RHUnk00641782 lock;
    while (node->m_08 != (RHMapTreeDecNode *)g_unk0x006c0c28)
        node = node->m_08;
    return node;
}

struct RHMapTreeDecIterator
{
    RHMapTreeDecNode *m_node;
    void FUN_0053e0b0();
};

static inline RHMapTreeDecNode *RHMapTreeMin(RHMapTreeDecNode *node)
{
    RHUnk00641782 lock;
    while (node->m_00 != (RHMapTreeDecNode *)g_unk0x006c0c28)
        node = node->m_00;
    return node;
}

struct RHMapTreeIncIterator
{
    RHMapTreeDecNode *m_node;
    void FUN_0053dbf0();
};

inline RHMapStringIterator RHMapStringIterator::operator++(int)
{
    RHMapStringIterator previous = *this;
    ((RHMapTreeIncIterator *)this)->FUN_0053dbf0();
    return previous;
}

static inline RHMapStringNode *RHMapStringMinimum(RHMapStringNode *node)
{
    RHUnk00641782 lock;
    while (node->m_00 != (RHMapStringNode *)g_unk0x006c0c28)
        node = node->m_00;
    return node;
}

static inline RHMapStringNode *RHMapStringMaximum(RHMapStringNode *node)
{
    RHUnk00641782 lock;
    while (node->m_08 != (RHMapStringNode *)g_unk0x006c0c28)
        node = node->m_08;
    return node;
}

static inline RHMapStringNode *RHMapStringNodeOf(const RHMapStringIterator &iterator)
{
    return iterator.m_node;
}

// FUNCTION: GAME 0x0053d2f0
RHMapTreeIterator RHMapTree::FUN_0053d2f0(RHMapTreeIterator first, RHMapTreeIterator last)
{
    RHMapStringTree &tree = *(RHMapStringTree *)this;
    RHMapStringIterator &position = *(RHMapStringIterator *)&first;
    if (tree.m_count != 0 && position.m_node == tree.Leftmost() && (RHMapStringNode *)last.node == tree.m_head) {
        RHUnk00641782 lock;
        RHMapStringNode *node = tree.Root();
        {
            RHUnk00641782 inner;
            for (RHMapStringNode *next = node; next != (RHMapStringNode *)g_unk0x006c0c28; node = next) {
                tree.FUN_0053db40(next->m_08);
                next = next->m_00;
                ((RHProfileText *)&node->m_0c.first)->~RHProfileText();
                operator delete(node);
            }
        }
        tree.Root() = (RHMapStringNode *)g_unk0x006c0c28;
        tree.m_count = 0;
        tree.Leftmost() = tree.m_head;
        tree.Rightmost() = tree.m_head;
        RHMapTreeIterator result;
        result.node = (RHMapTreeNode *)tree.Leftmost();
        return result;
    }
    while (first.node != last.node)
        tree.FUN_0053d610(position++);
    return first;
}

// STUB: GAME 0x0053d4a0
RHMapStringInsertResult RHMapStringTree::FUN_0053d4a0(const std::pair<const std::string, SBFontUnk0061e840 *> &value)
{
    RHMapStringTree &tree = *this;
    RHMapStringNode *parent = tree.m_head;
    RHMapStringNode *node = parent->m_04;
    bool left = true;
    {
        RHUnk00641782 lock;
        while (node != (RHMapStringNode *)g_unk0x006c0c28)
        {
            parent = node;
            const RHProfileText &key = *(const RHProfileText *)&value.first;
            const RHProfileText &other = *(const RHProfileText *)&node->m_0c.first;
            left = key.FUN_00460900(0, key.m_size, other.c_str(), other.m_size) < 0;
            node = left ? node->m_00 : node->m_08;
        }
    }
    if (*(bool *)&tree.m_08)
    {
        return RHMapStringInsertResult(tree.FUN_0053dcb0(node, parent, value), true);
    }
    RHMapTreeDecIterator previous;
    previous.m_node = (RHMapTreeDecNode *)parent;
    if (left)
    {
        if (parent == tree.m_head->m_00)
        {
            return RHMapStringInsertResult(tree.FUN_0053dcb0(node, parent, value), true);
        }
        previous.FUN_0053e0b0();
    }
    if (((RHCampaignCommandLine *)&((RHMapStringNode *)previous.m_node)->m_0c.first)->FUN_0045a010(*(const RHProfileText *)&value.first) < 0)
    {
        return RHMapStringInsertResult(tree.FUN_0053dcb0(node, parent, value), true);
    }
    return RHMapStringInsertResult(*(RHMapStringIterator *)&previous, false);
}

// FUNCTION: GAME 0x0053d610
RHMapStringIterator RHMapStringTree::FUN_0053d610(RHMapStringIterator position)
{
    RHMapStringNode *x;
    RHMapStringNode *y = RHMapStringNodeOf(position++);
    RHMapStringNode *z = y;
    RHUnk00641782 lock;
    if (Left(y) == (RHMapStringNode *)g_unk0x006c0c28)
        x = Right(y);
    else if (Right(y) == (RHMapStringNode *)g_unk0x006c0c28)
        x = Left(y);
    else
    {
        y = RHMapStringMinimum(Right(y));
        x = Right(y);
    }
    {
        if (y != z)
        {
            Parent(Left(z)) = y;
            Left(y) = Left(z);
            if (y == Right(z))
                Parent(x) = y;
            else
            {
                Parent(x) = Parent(y);
                Left(Parent(y)) = x;
                Right(y) = Right(z);
                Parent(Right(z)) = y;
            }
            if (Root() == z)
                Root() = y;
            else if (Left(Parent(z)) == z)
                Left(Parent(z)) = y;
            else
                Right(Parent(z)) = y;
            Parent(y) = Parent(z);
            std::swap(Color(y), Color(z));
            y = z;
        }
        else
        {
            Parent(x) = Parent(y);
            if (Root() == z)
                Root() = x;
            else if (Left(Parent(z)) == z)
                Left(Parent(z)) = x;
            else
                Right(Parent(z)) = x;
            if (Leftmost() == z)
            {
                if (Right(z) == (RHMapStringNode *)g_unk0x006c0c28)
                    Leftmost() = Parent(z);
                else
                {
                    Leftmost() = RHMapStringMinimum(x);
                }
            }
            if (Rightmost() == z)
            {
                if (Left(z) == (RHMapStringNode *)g_unk0x006c0c28)
                    Rightmost() = Parent(z);
                else
                {
                    Rightmost() = RHMapStringMaximum(x);
                }
            }
        }
        if (Color(y) == 1)
        {
            while (x != Root() && Color(x) == 1)
            {
                if (x == Left(Parent(x)))
                {
                    RHMapStringNode *w = Right(Parent(x));
                    if (Color(w) == 0)
                    {
                        Color(w) = 1;
                        Color(Parent(x)) = 0;
                        RotateLeft(Parent(x));
                        w = Right(Parent(x));
                    }
                    if (Color(Left(w)) == 1 && Color(Right(w)) == 1)
                    {
                        Color(w) = 0;
                        x = Parent(x);
                    }
                    else
                    {
                        if (Color(Right(w)) == 1)
                        {
                            Color(Left(w)) = 1;
                            Color(w) = 0;
                            RotateRight(w);
                            w = Right(Parent(x));
                        }
                        Color(w) = Color(Parent(x));
                        Color(Parent(x)) = 1;
                        Color(Right(w)) = 1;
                        RotateLeft(Parent(x));
                        break;
                    }
                }
                else
                {
                    RHMapStringNode *w = Left(Parent(x));
                    if (Color(w) == 0)
                    {
                        Color(w) = 1;
                        Color(Parent(x)) = 0;
                        RotateRight(Parent(x));
                        w = Left(Parent(x));
                    }
                    if (Color(Right(w)) == 1 && Color(Left(w)) == 1)
                    {
                        Color(w) = 0;
                        x = Parent(x);
                    }
                    else
                    {
                        if (Color(Left(w)) == 1)
                        {
                            Color(Right(w)) = 1;
                            Color(w) = 0;
                            RotateLeft(w);
                            w = Left(Parent(x));
                        }
                        Color(w) = Color(Parent(x));
                        Color(Parent(x)) = 1;
                        Color(Left(w)) = 1;
                        RotateRight(Parent(x));
                        break;
                    }
                }
            }
            Color(x) = 1;
        }
    }
    ((std::string &)y->m_0c.first).~basic_string();
    operator delete(y);
    --m_count;
    return position;
}

// FUNCTION: GAME 0x0053db40
void RHMapStringTree::FUN_0053db40(RHMapStringNode *node)
{
    RHUnk00641782 lock;
    for (RHMapStringNode *next = node; next != (RHMapStringNode *)g_unk0x006c0c28; node = next) {
        FUN_0053db40(next->m_08);
        next = next->m_00;
        ((std::string &)node->m_0c.first).~basic_string();
        operator delete(node);
    }
}

// FUNCTION: GAME 0x0053dbf0
void RHMapTreeIncIterator::FUN_0053dbf0()
{
    RHUnk00641782 lock;
    if (m_node->m_08 != (RHMapTreeDecNode *)g_unk0x006c0c28)
        m_node = RHMapTreeMin(m_node->m_08);
    else {
        RHMapTreeDecNode *parent;
        while (m_node == (parent = m_node->m_04)->m_08)
            m_node = parent;
        if (m_node->m_08 != parent)
            m_node = parent;
    }
}

void EmitRHMapTreeInc(RHMapTreeIncIterator &iterator)
{
    iterator.FUN_0053dbf0();
}

// FUNCTION: GAME 0x0053dcb0
RHMapStringIterator RHMapStringTree::FUN_0053dcb0(RHMapStringNode *node, RHMapStringNode *parent, const std::pair<const std::string, SBFontUnk0061e840 *> &value)
{
    RHUnk00641782 lock;
    RHMapStringNode *inserted = (RHMapStringNode *)operator new(sizeof(RHMapStringNode));
    inserted->m_04 = parent;
    inserted->m_20 = 0;
    inserted->m_00 = (RHMapStringNode *)g_unk0x006c0c28;
    inserted->m_08 = (RHMapStringNode *)g_unk0x006c0c28;
    RHMapConstructValue(&inserted->m_0c, value);
    ++m_count;
    if (parent == m_head || node != (RHMapStringNode *)g_unk0x006c0c28 ||
        ((RHCampaignCommandLine *)&value.first)->FUN_0045a010(*(const RHProfileText *)&parent->m_0c.first) < 0) {
        parent->m_00 = inserted;
        if (parent == m_head) {
            m_head->m_04 = inserted;
            m_head->m_08 = inserted;
        } else if (parent == m_head->m_00) m_head->m_00 = inserted;
    } else {
        parent->m_08 = inserted;
        if (parent == m_head->m_08) m_head->m_08 = inserted;
    }
    for (node = inserted; node != m_head->m_04 && node->m_04->m_20 == 0;) {
        if (node->m_04 == Left(node->m_04->m_04)) {
            parent = node->m_04->m_04->m_08;
            if (parent->m_20 == 0) {
                node->m_04->m_20 = 1;
                parent->m_20 = 1;
                node->m_04->m_04->m_20 = 0;
                node = node->m_04->m_04;
            } else {
                if (node == node->m_04->m_08) {
                    node = node->m_04;
                    RotateLeft(node);
                }
                node->m_04->m_20 = 1;
                node->m_04->m_04->m_20 = 0;
                RotateRight(node->m_04->m_04);
            }
        } else {
            parent = node->m_04->m_04->m_00;
            if (parent->m_20 == 0) {
                node->m_04->m_20 = 1;
                parent->m_20 = 1;
                node->m_04->m_04->m_20 = 0;
                node = node->m_04->m_04;
            } else {
                if (node == node->m_04->m_00) {
                    node = node->m_04;
                    RotateRight(node);
                }
                node->m_04->m_20 = 1;
                node->m_04->m_04->m_20 = 0;
                RotateLeft(node->m_04->m_04);
            }
        }
    }
    m_head->m_04->m_20 = 1;
    RHMapStringIterator result;
    result.m_node = inserted;
    return result;
}

void EmitRHMapStringTree(RHMapStringTree &tree, const std::pair<const std::string, SBFontUnk0061e840 *> &value)
{
    tree.FUN_0053dcb0(0, 0, value);
}

// FUNCTION: GAME 0x0053dfc0
RHMapStringNode *RHMapStringTree::FUN_0053dfc0(const std::string &key)
{
    RHUnk00641782 lock;
    RHMapStringNode *node = m_head->m_04;
    RHMapStringNode *candidate = m_head;
    while (node != (RHMapStringNode *)g_unk0x006c0c28) {
        if (node->m_0c.first.compare(key) < 0)
            node = node->m_08;
        else {
            candidate = node;
            node = node->m_00;
        }
    }
    return candidate;
}

void EmitRHMapLowerBound(RHMapStringTree &tree, const std::string &key)
{
    tree.FUN_0053dfc0(key);
}

// FUNCTION: GAME 0x0053e0b0
void RHMapTreeDecIterator::FUN_0053e0b0()
{
    RHUnk00641782 lock;
    if (m_node->m_20 == 0 && m_node->m_04->m_04 == m_node)
        m_node = m_node->m_08;
    else if (RHMapTreeDecLeft(m_node) != (RHMapTreeDecNode *)g_unk0x006c0c28)
        m_node = RHMapTreeDecMax(RHMapTreeDecLeft(m_node));
    else
    {
        RHMapTreeDecNode *parent;
        while (m_node == (parent = m_node->m_04)->m_00)
            m_node = parent;
        m_node = parent;
    }
}

void EmitRHMapTreeDec()
{
    RHMapTreeDecIterator iterator;
    iterator.FUN_0053e0b0();
}

// FUNCTION: GAME 0x0053ad50
void RHMapTree::FUN_0053ad50()
{
    RHMapTreeIterator first;
    first.node = m_head->left;
    RHMapTreeIterator last;
    last.node = m_head;
    FUN_0053d2f0(first, last);
    delete m_head;
    m_head = 0;
    m_size = 0;
    {
        RHUnk00641782 lock;
        if (--g_unk0x006c0c24 == 0) {
            delete g_unk0x006c0c28;
            g_unk0x006c0c28 = 0;
        }
    }
}

inline RHMapScreenTree::~RHMapScreenTree()
{
    RHMapTree &tree = *(RHMapTree *)this;
    RHMapTreeIterator first;
    first.node = tree.m_head->left;
    RHMapTreeIterator last;
    last.node = tree.m_head;
    tree.FUN_0053d2f0(first, last);
    delete tree.m_head;
    tree.m_head = 0;
    tree.m_size = 0;
    {
        RHUnk00641782 lock;
        if (--g_unk0x006c0c24 == 0) {
            delete g_unk0x006c0c28;
            g_unk0x006c0c28 = 0;
        }
    }
}

#include "SBDrawManagerCore.h"
#include "SBDrawViewport.h"

extern SBDrawManager *g_unk0x6c11d0;

#include "RHGame.h"

class RHUnk0048a970;
extern RHUnk0048a970 *g_unk0x6c0b3c;

class SBThreadedInput;
extern SBThreadedInput *g_unk0x6c1340;

// STUB: GAME 0x0053af80
RHMenuScreenView::~RHMenuScreenView()
{
    ((SBDrawManager *)g_unk0x6c11d0)->FUN_005e5160((unsigned long)m_background);
    FUN_0053c800();
    SBThreadedInput::SetInstantRefreshMode(m_197d);
    m_input->SetMouseEnabled(m_197e);
    if (m_ui)
    {
        m_input->CleanUpInputs();
        ((SBUI *)m_ui)->FUN_005104d0(FUN_005104c0());
        ((SBUI *)m_ui)->FUN_00510550(m_input->FUN_005104b0());
    }
}

inline RHMapScreenTree::RHMapScreenTree(const RHMapScreenLess &comp, bool multi, const RHMapScreenAlloc &alloc)
    : m_alloc(alloc), m_comp(comp), m_multi(multi)
{
    Init();
}

inline RHMapScreenNode *RHMapScreenTree::Buynode(RHMapScreenNode *parent, int color)
{
    RHMapScreenNode *node = (RHMapScreenNode *)operator new(sizeof(RHMapScreenNode));
    node->parent = parent;
    node->color = color;
    return node;
}

inline void RHMapScreenTree::Init()
{
    RHUnk00641782 lock;
    if ((RHMapScreenNode *)g_unk0x006c0c28 == 0) {
        g_unk0x006c0c28 = (RHMapTreeNode *)Buynode(0, 1);
        g_unk0x006c0c28->left = 0;
        g_unk0x006c0c28->right = 0;
    }
    ++g_unk0x006c0c24;
    m_head = Buynode((RHMapScreenNode *)g_unk0x006c0c28, 0);
    m_size = 0;
    m_head->left = m_head;
    m_head->right = m_head;
}

DECOMP_SIZE_ASSERT(RHMenuScreenView, 0x1990)
DECOMP_STATIC_ASSERT(offsetof(RHMenuScreenView, m_sbui) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHMenuScreenView, m_191c) == 0x191c)
DECOMP_STATIC_ASSERT(offsetof(RHMenuScreenView, m_surfaces) == 0x194c)
DECOMP_STATIC_ASSERT(offsetof(RHMenuScreenView, m_196c) == 0x196c)
DECOMP_STATIC_ASSERT(offsetof(RHMenuScreenView, m_1980) == 0x1980)
DECOMP_STATIC_ASSERT(offsetof(RHMenuScreenView, m_198c) == 0x198c)

// FUNCTION: GAME 0x0053aaa0
RHMenuScreenView::RHMenuScreenView(unsigned long flags, long background, bool colorize, bool pause, void *ui)
    : m_ui(ui), m_04(0), m_08(0),
      m_background((void *)RHMapWindow::FUN_0053b6b0(background, colorize, pause)), m_1914(0),
      m_input(g_unk0x6c1340), m_surfaces(flags), m_196c(RHMapScreenLess(), false, RHMapScreenAlloc()),
      m_197c(false), m_198c(0)
{
    Initialize(flags);
}

// FUNCTION: GAME 0x0053adc0
RHMenuScreenView::RHMenuScreenView(unsigned long flags, long background, unsigned short color, void *ui)
    : m_ui(ui), m_04(0), m_08(0), m_background(FUN_0053b730(background, color)), m_1914(0),
      m_input(g_unk0x6c1340), m_surfaces(flags), m_196c(RHMapScreenLess(), false, RHMapScreenAlloc()),
      m_197c(false), m_198c(0)
{
    Initialize(flags);
}


// FUNCTION: GAME 0x0053b1f0
void RHMenuScreenView::FUN_0053b1f0(RHMenuWindow *window)
{
    SBDrawManager *draw = g_unk0x6c11d0;
    SBGeoVector2D offset;
    SBGeoBoundingBox2D box(((RHMapWidget *)window)->V24());
    float width = box.m_p1.m_x - box.m_p0.m_x;
    offset.m_x = (float)(unsigned short)(draw->FUN_005e56c0(0) >> 1) - width * 0.5f;
    float height = box.m_p1.m_y - box.m_p0.m_y;
    offset.m_y = (float)(unsigned short)(draw->FUN_005e5750(0) >> 1) - height * 0.5f;
    {
        SBGeoVector2D origin((const SBGeoVector2D &)box.m_p0);
        offset.FUN_005fc250(origin);
    }
    box.Translate(offset);
    ((RHMapWidget *)window)->V2c((const RHMapTitleText &)box);
}

DECOMP_SIZE_ASSERT(SBDrawViewport, 0x18)

// GLOBAL: GAME 0x00677680
float g_unk0x00677680 = 1.0f / 64.0f;

// GLOBAL: GAME 0x00677684
float g_unk0x00677684 = 1.0f / 32.0f;

// FUNCTION: GAME 0x0053b330
bool RHMapWindow::FUN_0053b330(unsigned long surface, unsigned short amount, float factor)
{
    SBDrawManager *draw = g_unk0x6c11d0;
    SBDrawViewport view;
    if (!((SBDrawManager *)draw)->FUN_005e5a00(surface, view, 0))
        return false;
    unsigned long pitch = view.m_pitch >> 1;
    unsigned short *row = view.m_pixels;
    float r, g, b, h, s, v;
    if (*(unsigned short *)((char *)draw + 0x10c) == 16)
    {
        for (unsigned short y = 0; y < view.m_height; ++y)
        {
            for (unsigned short x = 0; x < view.m_width; ++x)
            {
                unsigned short color = row[x];
                r = ((color >> 11) * g_unk0x00677684) * factor * 2.0f;
                g = (((color >> 5) & 63) * g_unk0x00677680) * factor;
                b = ((color & 31) * g_unk0x00677684) * factor;
                RHMenuScreenView::RGB_To_HSV(r, g, b, h, s, v);
                RHMenuScreenView::HSV_To_RGB(amount, s, v, r, g, b);
                row[x] = (((unsigned short)(r * 32.0f) << 6) | ((unsigned short)(g * 64.0f) & 63)) << 5
                    | ((unsigned short)(b * 32.0f) & 31);
            }
            row += pitch;
        }
    }
    else
    {
        for (unsigned short y = 0; y < view.m_height; ++y)
        {
            for (unsigned short x = 0; x < view.m_width; ++x)
            {
                unsigned short color = row[x];
                r = ((((color >> 10) & 31) * g_unk0x00677684) * factor) * 2.0f;
                g = (((color >> 5) & 31) * g_unk0x00677684) * factor;
                b = ((color & 31) * g_unk0x00677684) * factor;
                RHMenuScreenView::RGB_To_HSV(r, g, b, h, s, v);
                RHMenuScreenView::HSV_To_RGB(amount, s, v, r, g, b);
                row[x] = ((((unsigned short)(r * 32.0f) & 31) << 5) | ((unsigned short)(g * 32.0f) & 31)) << 5
                    | ((unsigned short)(b * 32.0f) & 31);
            }
            row += pitch;
        }
    }
    ((SBDrawManager *)draw)->FUN_005e5ea0(view);
    return true;
}

// FUNCTION: GAME 0x0053b6b0
unsigned long RHMapWindow::FUN_0053b6b0(unsigned long source, bool colorize, bool pause)
{
    SBDrawManager *draw = g_unk0x6c11d0;
    if (g_unk0x6c0b3c && pause == true)
        ((RHGame *)g_unk0x6c0b3c)->Refresh(false, false);
    unsigned long surface = draw->Unk005e4ed0(
        draw->FUN_005e56c0(0), draw->FUN_005e5750(0), 0, false);
    ((SBDrawManager *)draw)->FUN_005e6440(source, 0, surface, 0, 0);
    if (colorize)
        FUN_0053b330(surface, 0x96, 0.2f);
    return surface;
}

#include "SBResourceManager.h"
#include "SBDrawManagerCore.h"
#include "SBUIUnk005fd4a0.h"

// FUNCTION: GAME 0x0053b730
void *RHMenuScreenView::FUN_0053b730(long background, unsigned short color)
{
    SBDrawManager *draw = g_unk0x6c11d0;
    SBGeoBoundingBox2D source;
    SBGeoBoundingBox2D destination;
    unsigned long surface = draw->Unk005e4ed0(
        draw->FUN_005e56c0(0), draw->FUN_005e5750(0), 0, false);
    unsigned long texture;
    ((SBResourceManager *)g_unk0x006c1840)->FUN_00600920(background, 0, texture);
    ((RHMobileUnk00607da0 *)&source)->FUN_00607da0((const RHMobileUnk00607da0 &)
        RHMapBox(0, 0, draw->FUN_005e56c0(texture), draw->FUN_005e5750(texture)));
    ((RHMobileUnk00607da0 *)&destination)->FUN_00607da0((const RHMobileUnk00607da0 &)
        RHMapBox(0, 0, draw->FUN_005e56c0(0), draw->FUN_005e5750(0)));
    ((SBDrawManager *)draw)->FUN_005e61e0(surface, &destination, color, 0);
    ((RHMobileUnk00607da0 *)&source)->FUN_00607da0((const RHMobileUnk00607da0 &)source.FUN_006092c0(destination));
    ((RHMobileUnk00607da0 *)&destination)->FUN_00607da0((const RHMobileUnk00607da0 &)source.FUN_006090d0(
        SBGeoVector2D(((destination.m_p1.m_x - destination.m_p0.m_x) - (source.m_p1.m_x - source.m_p0.m_x)) * 0.5f,
            ((destination.m_p1.m_y - destination.m_p0.m_y) - (source.m_p1.m_y - source.m_p0.m_y)) * 0.5f)));
    float height = source.m_p1.m_y - source.m_p0.m_y;
    float width = source.m_p1.m_x - source.m_p0.m_x;
    ((RHMobileUnk00607da0 *)&source)->FUN_00607da0((const RHMobileUnk00607da0 &)source.FUN_006090d0(
        SBGeoVector2D((draw->FUN_005e56c0(texture) - width) * 0.5f,
            (draw->FUN_005e5750(texture) - height) * 0.5f)));
    ((SBDrawManager *)draw)->FUN_005e6440(texture, &source, surface, &destination, 0);
    ((SBUIUnk005fd4a0 *)g_unk0x006c1840)->FUN_005fd4a0(background);
    return (void *)surface;
}

// FUNCTION: GAME 0x0053baa0
unsigned RHMapWindow::FUN_0053baa0(unsigned duration)
{
    Timer timer = {m_198c, duration, GetTickCount()};
    m_1980.push_back(timer);
    return m_198c++;
}

// FUNCTION: GAME 0x0053bb30
void RHMapWindow::FUN_0053bb30(unsigned timer)
{
    for (std::list<Timer>::iterator it = m_1980.begin(); it != m_1980.end(); ++it)
    {
        if (it->m_00 == timer)
        {
            m_1980.erase(it);
            break;
        }
    }
}

// FUNCTION: GAME 0x0053bb80
void RHMenuScreenView::FUN_0053bb80(RHMenuWindow *window, bool display, bool modal)
{
    RegisterWindow(window, display);
    if (modal == 1)
        FUN_0053b1f0(window);
    if (display)
        FUN_0053c390();
}

// FUNCTION: GAME 0x0053bbc0
void RHMenuScreenView::FUN_0053bbc0(RHMenuWindow *window)
{
    RHPortraitRootLifetime *widget = (RHPortraitRootLifetime *)window;
    typedef void (RHPortraitRootLifetime::*SetVisible)(bool);
    SetVisible setVisible;
    *(unsigned *)&setVisible = (*(unsigned **)widget)[0x12];
    (widget->*setVisible)(false);
    widget->m_visible = false;
}

// FUNCTION: GAME 0x0053bbe0
void RHMapWindow::FUN_0053bbe0()
{
    while (!m_191c.empty())
    {
        std::vector<RHMenuWindow *> &widgets = m_191c.top();
        for (std::vector<RHMenuWindow *>::iterator it = widgets.begin(); it != widgets.end(); ++it)
            ((SBUI *)((char *)this + 0x10))->FUN_00619ad0(*it);
        m_191c.pop();
    }
    *((bool *)this + 0x197c) = true;
}

// FUNCTION: GAME 0x0053be40
void RHMenuScreenView::FUN_0053be40(unsigned long value)
{
    m_04 = (unsigned long)RHGameInputTranslator::mpInstance;
    m_08 = value;
}

// FUNCTION: GAME 0x0053be60
void RHMenuScreenView::FUN_0053be60(RHMenuWindow *window)
{
    RHPortraitRootLifetime *widget = (RHPortraitRootLifetime *)window;
    typedef void (RHPortraitRootLifetime::*SetVisible)(bool);
    SetVisible setVisible;
    *(unsigned *)&setVisible = (*(unsigned **)widget)[0x12];
    (widget->*setVisible)(true);
    widget->m_visible = true;
}

// FUNCTION: GAME 0x0053bf30
RHMenuWindowUI *RHMenuScreenView::FUN_0053bf30()
{
    return (RHMenuWindowUI *)&m_sbui;
}

// FUNCTION: GAME 0x0053be80
SBFontUnk0061e840 *RHMenuScreenView::FUN_0053be80(const std::string &name)
{
    RHMapStringTree &fonts = *(RHMapStringTree *)&m_196c;
    RHMapStringIterator found;
    found.m_node = fonts.FUN_0053dfc0(name);
    RHMapStringIterator end;
    RHMapStringIterator it = found.m_node == fonts.m_head
        || ((RHCampaignCommandLine *)&name)->FUN_0045a010(*(const RHProfileText *)&found.m_node->m_0c.first) < 0
        ? (end.m_node = fonts.m_head, end) : found;
    if (it.m_node != (RHMapStringNode *)m_196c.m_head)
        return it.m_node->m_0c.second;
    SBFontUnk0061e840 *font = RHFontManager::FUN_005024f0()->GetFont(name);
    if (font)
    {
        font->AttachToRenderContext(&m_surfaces, 0);
        fonts.FUN_0053cd30(name) = font;
    }
    return font;
}

// FUNCTION: GAME 0x0053cd30
SBFontUnk0061e840 *&RHMapStringTree::FUN_0053cd30(const std::string &key)
{
    RHMapStringIterator position = Insert(std::pair<const std::string, SBFontUnk0061e840 *>(key, 0)).first;
    return position.m_node->m_0c.second;
}

// FUNCTION: GAME 0x0053bf40
void RHMenuScreenView::FUN_0053bf40(void *events)
{
    if (!m_191c.empty())
    {
        std::vector<RHMenuWindow *> widgets = m_191c.top();
        for (std::vector<RHMenuWindow *>::iterator it = widgets.begin(); it != widgets.end(); ++it)
        {
            for (RHMenuEvent *event = (RHMenuEvent *)events; event; event = event->m_next)
                (*it)->RouteEvent(event);
        }
    }
}

// FUNCTION: GAME 0x0053c050
void RHMenuScreenView::FUN_0053c050()
{
    if (!m_191c.empty())
    {
        std::vector<RHMenuWindow *> widgets = m_191c.top();
        for (std::vector<RHMenuWindow *>::iterator it = widgets.begin(); it != widgets.end(); ++it)
        {
            (*it)->HandlePreRefresh();
        }
    }
}

#include "SBNarrowStringLiteral.h"

DECOMP_STATIC_ASSERT(offsetof(RHMenuScreenView, m_mouse) == 0x1808)
DECOMP_STATIC_ASSERT(offsetof(RHMenuScreenView, m_keyboard) == 0x1812)
DECOMP_STATIC_ASSERT(offsetof(RHMenuScreenView, m_197d) == 0x197d)
DECOMP_STATIC_ASSERT(offsetof(RHMenuScreenView, m_197e) == 0x197e)

// FUNCTION: GAME 0x0053c140
void RHMenuScreenView::Initialize(unsigned long flags)
{
    memset(&m_mouse, 0, sizeof(m_mouse));
    memset(&m_keyboard, 0, sizeof(m_keyboard));
    m_sbui.FUN_00619c20(flags);
    const unsigned long background = (unsigned long)m_background;
    SBInputKeyboardState &keyboard = m_keyboard;
    m_sbui.m_surface = background;
    m_sbui.InputLoop(m_mouse, keyboard, true);
    m_input->CleanUpInputs();
    m_input->ClearBackgroundStack();
    m_sbui.FUN_005104d0(FUN_005104c0());
    m_197d = g_instantRefresh;
    m_197e = g_mouseEnabled;
    SBThreadedInput::SetInstantRefreshMode(false);
    m_input->SetMouseEnabled(true);
    // STRING: GAME 0x006b0194
    m_sbui.FUN_00619c80(RHFontManager::FUN_005024f0()->GetFont(SBNarrowStringLiteral(SBNarrowStringLiteral::AssignText, "Tooltips").Get()),
        RHFontManager::FUN_005024f0()->GetFont(SBNarrowStringLiteral(SBNarrowStringLiteral::AssignText, "Background").Get()));
    m_sbui.m_1784 = 0x19;
}

// FUNCTION: GAME 0x0053c320
bool RHMenuScreenView::FUN_0053c320(void *widget)
{
    void **first = *(void ***)((char *)this + 0x18);
    *(bool *)((char *)this + 0x28) = false;
    *(void **)((char *)this + 0x30) = widget;
    int count = first == 0 ? 0 : *(void ***)((char *)this + 0x1c) - first;
    void **&cursor = *(void ***)((char *)this + 0x24);
    cursor = first;
    int index = 0;
    *(bool *)((char *)this + 0x29) = true;
    for (; index < count; ++index, ++cursor)
        if (*cursor == widget)
            break;
    *(int *)((char *)this + 0x2c) = index < count ? index : -1;
    return *(int *)((char *)this + 0x2c) != -1;
}

struct RHMenuScreenTimerEvent
{
    int type;
    unsigned timer;
    void *data;
    RHMenuScreenTimerEvent *next;
};

#include "SBInputMouseState.h"

extern unsigned char g_unk0x006a6d27;
unsigned long FUN_005f0ce0();
bool FUN_005f1150(SBInputMouseState &mouse, unsigned char *keyboard);
bool FUN_005e17a0(unsigned char *keyboard);
void FUN_005e1380();
void FUN_005e1400();

// FUNCTION: GAME 0x0053c390
void RHMenuScreenView::FUN_0053c390()
{
    unsigned level = m_191c.size();
    bool redraw = false;
    SBDrawManager *draw = (SBDrawManager *)g_unk0x6c11d0;
    SBThreadedInput::SetCursor(0x11, true);
    ((RHMapWindow *)this)->FUN_0053c7e0();
    m_input->FUN_005f1700();
    draw->FUN_005e5260();
    m_input->PopMouseBackground(false);
    while (m_191c.size() == level)
    {
        bool processed = false;
        if (g_unk0x006a6d27)
        {
            while (m_191c.size() == level && (FUN_005f0ce0() > 0 || !processed))
            {
                if (FUN_005f0ce0() > 0)
                    FUN_005f1150(m_mouse, m_keyboard.m_keys);
                if (m_04 && ((RHGameInputTranslator *)m_04)->TranslateKeyboardInput(m_keyboard, m_08))
                {
                    redraw = true;
                    unsigned state = *(unsigned *)((char *)g_unk0x6c0b3c + 0x3550);
                    m_input->CleanUpInputs();
                    m_sbui.FUN_005104d0(FUN_005104c0());
                    m_sbui.FUN_00510550(m_input->FUN_005104b0());
                    if (state == 7 || state == 6 || state == 5)
                        ((RHMapWindow *)this)->FUN_0053bbe0();
                }
                FUN_0053bf40(((SBUI *)&m_sbui)->InputLoop(m_mouse, m_keyboard, false));
                m_mouse.m_x = 0;
                m_mouse.m_y = 0;
                m_mouse.m_wheel = 0;
                processed = true;
            }
            FUN_0053c5b0();
            if (FUN_005e17a0(m_keyboard.m_keys) == true)
                redraw = true;
            else
            {
                if (redraw == true)
                {
                    ((RHMapWindowPart *)&m_sbui)->FUN_00618850(0);
                    redraw = false;
                }
                FUN_0053c050();
                ((SBUI *)&m_sbui)->FUN_006189e0(m_1914++);
                m_input->FUN_005f1700();
                draw->FUN_005e5260();
                m_input->PopMouseBackground(false);
                FUN_005e1380();
            }
        }
        else
        {
            redraw = true;
            FUN_005e1400();
        }
    }
}

// FUNCTION: GAME 0x0053c5b0
void RHMenuScreenView::FUN_0053c5b0()
{
    unsigned now = GetTickCount();
    RHMenuScreenTimerEvent *first = 0;
    RHMenuScreenTimerEvent *last = 0;
    for (std::list<RHMenuScreenTimer>::iterator it = m_1980.begin(); it != m_1980.end(); ++it)
    {
        if (now - it->m_08 >= it->m_04)
        {
            RHMenuScreenTimerEvent *event = new RHMenuScreenTimerEvent;
            it->m_08 = now;
            event->data = 0;
            event->next = 0;
            event->timer = it->m_00;
            event->type = 0x1000;
            if (!first)
                first = event;
            else
                last->next = event;
            last = event;
        }
    }
    FUN_0053bf40(first);
    RHMenuScreenTimerEvent *current = first;
    while (current)
    {
        RHMenuScreenTimerEvent *event = current;
        current = current->next;
        delete event;
    }
}

// FUNCTION: GAME 0x0053c7e0
void RHMapWindow::FUN_0053c7e0()
{
    ((RHMapWindowPart *)((char *)this + 0x10))->FUN_00618850((char *)this + 0x1914);
}

// FUNCTION: GAME 0x0053c7f0
void RHMenuScreenView::FUN_0053c7f0(unsigned long surface)
{
    ((SBUI *)&m_sbui)->FUN_00618910(surface);
}

// FUNCTION: GAME 0x0053c800
void RHMenuScreenView::FUN_0053c800()
{
    RHMapTreeIncIterator current;
    RHMapTreeDecNode *head = *(RHMapTreeDecNode *volatile *)&m_196c.m_head;
    current.m_node = head->m_00;
    while (current.m_node != head)
    {
        RHPortraitRootLifetime *resource = (RHPortraitRootLifetime *)current.m_node->m_1c;
        typedef void (RHPortraitRootLifetime::*Detach)();
        Detach detach;
        *(unsigned *)&detach = (*(unsigned **)resource)[6];
        (resource->*detach)();
        resource = (RHPortraitRootLifetime *)current.m_node->m_1c;
        if (resource)
        {
            typedef void *(RHPortraitRootLifetime::*Destroy)(unsigned);
            Destroy destroy;
            *(unsigned *)&destroy = (*(unsigned **)resource)[2];
            (resource->*destroy)(1);
        }
        current.FUN_0053dbf0();
        head = *(RHMapTreeDecNode *volatile *)&m_196c.m_head;
    }
    RHMapTree &tree = *(RHMapTree *)&m_196c;
    RHMapTreeIterator first;
    first.node = tree.m_head->left;
    RHMapTreeIterator last;
    last.node = tree.m_head;
    tree.FUN_0053d2f0(first, last);
}

#include <algorithm>

// TEMPLATE: GAME 0x004582d0 FOLDED
// ?insert@?$vector@PAVRHMenuWindow@@V?$allocator@PAVRHMenuWindow@@@std@@@std@@QAEXPAPAVRHMenuWindow@@IABQAV3@@Z

// FUNCTION: GAME 0x0053c650
void RHMenuScreenView::RegisterWindow(RHMenuWindow *window, bool newGroup)
{
    typedef std::vector<RHMenuWindow *> Windows;
    void (Windows::*insert)(RHMenuWindow **, unsigned, RHMenuWindow *const &) = &Windows::insert;
    if (newGroup == true)
    {
        Windows windows;
        if (!m_191c.empty())
            std::for_each(m_191c.top().begin(), m_191c.top().end(), FUN_0053bbc0);
        (windows.*insert)(windows.end(), 1, window);
        m_191c.push(windows);
    }
    else
    {
        Windows &windows = m_191c.top();
        if (std::find(windows.begin(), windows.end(), window) == windows.end())
            (windows.*insert)(windows.end(), 1, window);
    }
    m_sbui.FUN_00619800((SBUIWindowView *)window);
}

// FUNCTION: GAME 0x0053c870
void RHMenuScreenView::FUN_0053c870(RHMenuWindow *window)
{
    std::vector<RHMenuWindow *> &windows = m_191c.top();
    if (window == m_191c.top().front())
    {
        for (unsigned i = 0; i < windows.size(); ++i)
            m_sbui.FUN_00619ad0(windows.at(i));
        m_191c.pop();
        if (!m_191c.empty())
            std::for_each(m_191c.top().begin(), m_191c.top().end(), FUN_0053be60);
    }
    else
    {
        m_sbui.FUN_00619ad0(window);
        windows.erase(std::remove(windows.begin(), windows.end(), window), windows.end());
    }
}

#include <math.h>

extern float g_unk0x677554;

// FUNCTION: GAME 0x0053ca30
void RHMenuScreenView::HSV_To_RGB(float h, float s, float v, float &r, float &g, float &b)
{
    if (s == 0.0f)
    {
        r = v;
        g = v;
        b = v;
        return;
    }
    h *= 1.0f / 60.0f;
    double i = floor(h);
    float f = h - i;
    float p = v * (1.0f - s);
    float q = v * (1.0f - s * f);
    float t = v * (1.0f - s * (1.0f - f));
    switch ((unsigned short)i)
    {
    case 0:
        r = v;
        g = t;
        b = p;
        break;
    case 1:
        r = q;
        g = v;
        b = p;
        break;
    case 2:
        r = p;
        g = v;
        b = t;
        break;
    case 3:
        r = p;
        g = q;
        b = v;
        break;
    case 4:
        r = t;
        g = p;
        b = v;
        break;
    case 5:
        r = v;
        g = p;
        b = q;
        break;
    }
}

extern float g_unk0x006777c4;

// FUNCTION: GAME 0x0053cbc0
void RHMenuScreenView::RGB_To_HSV(float r, float g, float b, float &h, float &s, float &v)
{
    float maximum = max(r, max(g, b));
    float minimum = min(r, min(g, b));
    v = maximum;
    if (maximum != 0.0f)
    {
        s = (maximum - minimum) / maximum;
        float delta = maximum - minimum;
        if (r == maximum)
            h = (g - b) / delta;
        else if (g == maximum)
            h = 2.0f + (b - r) / delta;
        else if (b == maximum)
            h = g_unk0x006777c4 + (r - g) / delta;
        float hue = h;
        h = hue * g_unk0x677554;
        if (h < 0.0f)
            h += 360.0f;
    }
    else
    {
        s = 0.0f;
        h = 360.0f;
    }
}

// FUNCTION: GAME 0x0053cd20
bool RHMenuScreenView::FUN_0053cd20()
{
    return m_197c;
}

// TEMPLATE: GAME 0x0053e170
// ?_Add@const_iterator@?$deque@V?$vector@PAVRHMenuWindow@@V?$allocator@PAVRHMenuWindow@@@std@@@std@@V?$allocator@V?$vector@PAVRHMenuWindow@@V?$allocator@PAVRHMenuWindow@@@std@@@std@@@2@@std@@IAEXH@Z

// TEMPLATE: GAME 0x0053e1e0
// ?_Construct@std@@YAXPAV?$vector@PAVRHMenuWindow@@V?$allocator@PAVRHMenuWindow@@@std@@@1@ABV21@@Z

void (*g_rhMapWidgetsConstruct)(std::vector<RHMenuWindow *> *, const std::vector<RHMenuWindow *> &) = &std::_Construct;

void RHMenuCampaignMap::Emit()
{
    float h, s, v;
    RHMenuScreenView::HSV_To_RGB(0, 0, 0, h, s, v);
    RHMenuScreenView::RGB_To_HSV(0, 0, 0, h, s, v);
    RouteEvent(0);
    Create();
    DisplayPseudoMissionDebriefing();
    RHMapCampaign *campaign = (RHMapCampaign *)g_unk0x6c07fc;
    campaign->FUN_004577a0();
    campaign->FUN_004577b0();
    RHMapWindow *window = *(RHMapWindow **)((char *)this + 0xb4);
    window->FUN_0053bb30(0);
    window->FUN_0053bbe0();
    ((RHMenuScreenView *)window)->FUN_0053c050();
    ((RHMenuScreenView *)window)->FUN_0053bf40(0);
    ((RHMenuScreenView *)window)->FUN_0053c5b0();
    RHMenuScreenView::FUN_0053bbc0((RHMenuWindow *)window);
    RHMenuScreenView::FUN_0053be60((RHMenuWindow *)window);
    window->FUN_0053c7e0();
    ((RHMenuScreenView *)window)->FUN_0053c7f0(0);
    ((RHMenuScreenView *)window)->FUN_0053c800();
    FUN_00528520(0, 0, 0);
    FUN_00528550(0, 0, 0);
    campaign->FUN_005286b0();
    HandlePreRefresh();
}

void EmitRHMapTree(RHMapTree *tree)
{
    tree->FUN_0053ad50();
}

// TEMPLATE: GAME 0x0048be30 FOLDED
// ?_Destroy@std@@YAXPAPAVRHMenuWindow@@@Z

// TEMPLATE: GAME 0x0053dca0 FOLDED
// ??0const_iterator@?$deque@V?$vector@PAVRHMenuWindow@@V?$allocator@PAVRHMenuWindow@@@std@@@std@@V?$allocator@V?$vector@PAVRHMenuWindow@@V?$allocator@PAVRHMenuWindow@@@std@@@std@@@2@@std@@QAE@XZ

// TEMPLATE: GAME 0x0053ac70
// ??1?$stack@V?$vector@PAVRHMenuWindow@@V?$allocator@PAVRHMenuWindow@@@std@@@std@@V?$deque@V?$vector@PAVRHMenuWindow@@V?$allocator@PAVRHMenuWindow@@@std@@@std@@V?$allocator@V?$vector@PAVRHMenuWindow@@V?$allocator@PAVRHMenuWindow@@@std@@@std@@@2@@2@@1ebf0146

RHMenuWindow *&EmitRHMenuWindowArrayAccess(std::vector<RHMenuWindow *> &windows, unsigned index)
{
    return windows.at(index);
}

void EmitRHMenuWindowFramePop(std::deque<std::vector<RHMenuWindow *> > &frames)
{
    typedef std::deque<std::vector<RHMenuWindow *> > Frames;
    void (Frames::*pop)() = &Frames::pop_back;
    (frames.*pop)();
}

void EmitRHMenuWindowFramePush(std::deque<std::vector<RHMenuWindow *> > &frames,
    const std::vector<RHMenuWindow *> &windows)
{
    typedef std::deque<std::vector<RHMenuWindow *> > Frames;
    void (Frames::*push)(const std::vector<RHMenuWindow *> &) = &Frames::push_back;
    (frames.*push)(windows);
}

// TEMPLATE: GAME 0x0053cde0
// ?push_back@?$deque@V?$vector@PAVRHMenuWindow@@V?$allocator@PAVRHMenuWindow@@@std@@@std@@V?$allocator@V?$vector@PAVRHMenuWindow@@V?$allocator@PAVRHMenuWindow@@@std@@@std@@@2@@std@@QAEXABV?$vector@PAVRHMenuWindow@@V?$allocator@PAVRHMenuWindow@@@std@@@2@@Z

// TEMPLATE: GAME 0x0053e080 FOLDED
// ??0const_iterator@?$deque@V?$vector@PAVRHMenuWindow@@V?$allocator@PAVRHMenuWindow@@@std@@@std@@V?$allocator@V?$vector@PAVRHMenuWindow@@V?$allocator@PAVRHMenuWindow@@@std@@@std@@@2@@std@@QAE@PAV?$vector@PAVRHMenuWindow@@V?$allocator@PAVRHMenuWindow4481ded3

// TEMPLATE: GAME 0x005e31d0 FOLDED
// ?_Growmap@?$deque@V?$vector@PAVRHMenuWindow@@V?$allocator@PAVRHMenuWindow@@@std@@@std@@V?$allocator@V?$vector@PAVRHMenuWindow@@V?$allocator@PAVRHMenuWindow@@@std@@@std@@@2@@std@@IAEPAPAV?$vector@PAVRHMenuWindow@@V?$allocator@PAVRHMenuWindow@@@std@@@2@I@Z

// TEMPLATE: GAME 0x0053d0b0
// ?pop_back@?$deque@V?$vector@PAVRHMenuWindow@@V?$allocator@PAVRHMenuWindow@@@std@@@std@@V?$allocator@V?$vector@PAVRHMenuWindow@@V?$allocator@PAVRHMenuWindow@@@std@@@std@@@2@@std@@QAEXXZ

// TEMPLATE: GAME 0x0053d210
// ?_Xran@?$vector@PAVRHMenuWindow@@V?$allocator@PAVRHMenuWindow@@@std@@@std@@IBEXXZ

std::deque<std::vector<RHMenuWindow *> >::iterator EmitRHMenuWindowFrameOffset(
    std::deque<std::vector<RHMenuWindow *> >::iterator position, int offset)
{
    typedef std::deque<std::vector<RHMenuWindow *> >::iterator Iterator;
    Iterator (Iterator::*subtract)(int) const = &Iterator::operator-;
    return (position.*subtract)(offset);
}

// TEMPLATE: GAME 0x0053d430
// ??Giterator@?$deque@V?$vector@PAVRHMenuWindow@@V?$allocator@PAVRHMenuWindow@@@std@@@std@@V?$allocator@V?$vector@PAVRHMenuWindow@@V?$allocator@PAVRHMenuWindow@@@std@@@std@@@2@@std@@QBE?AV012@H@Z

// TEMPLATE: GAME 0x0046eb30 FOLDED
// ?erase@?$list@URHMenuScreenTimer@@V?$allocator@URHMenuScreenTimer@@@std@@@std@@QAE?AViterator@12@V312@@Z
