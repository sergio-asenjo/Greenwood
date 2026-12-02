#include "SBNullstr.h"
#include "RHWidgetBlazonBar.h"
#include "RHPortraitRootLifetime.h"
#include "RHMission.h"
#include "RHBlazonSet.h"
#include "SBGeoBoundingBox2DCore.h"
#include "SBGeoVector2D.h"
#include <new>

class RHUnk0048a970;
class RHUnk00452030;
extern RHUnk0048a970 *g_unk0x6c0b3c;
extern RHUnk00452030 *g_unk0x6c07fc;

// FUNCTION: GAME 0x005cc5d0
RHWidgetBlazonBar::RHWidgetBlazonBar() : m_b0(0)
{
}

// FUNCTION: GAME 0x005cc610
void *RHWidgetBlazonBar::FUN_005cc610(unsigned flags)
{
    this->RHWidgetBlazonBar::~RHWidgetBlazonBar();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: GAME 0x005cc630
RHWidgetBlazonBar::~RHWidgetBlazonBar()
{
    FUN_005cc840();
}

// FUNCTION: GAME 0x005cc680
bool RHWidgetBlazonBar::FUN_005cc680(const SBGeoBoundingBox2D &bounds)
{
    bool initialized;
    {
        std::wstring title(
            // STRING: GAME 0x006b8dc0
            L"BlazonBar");
        initialized = RHPortraitRootLifetime::FUN_0061a1e0(title, bounds, 0) == true;
    }
    if (initialized) {
        SBGeoVector2D origin((const SBGeoVector2D &)bounds.Min());
        CreateBlazonSet(bounds - origin);
        return true;
    }
    return false;
}

// FUNCTION: GAME 0x005cc7b0
void RHWidgetBlazonBar::CreateBlazonSet(const SBGeoBoundingBox2D &bounds)
{
    RHMission *mission = GetMission();
    FUN_005cc840();
    if (mission) {
        m_b0 = new RHBlazonSet(mission, this);
        m_b0->Create(bounds, 0);
    }
}

// FUNCTION: GAME 0x005cc840
void RHWidgetBlazonBar::FUN_005cc840()
{
    if (m_b0) {
        delete m_b0;
        m_b0 = 0;
    }
}

// FUNCTION: GAME 0x005cc870
RHMission *RHWidgetBlazonBar::GetMission()
{
    RHMission *mission;
    char *game = (char *)g_unk0x6c0b3c;
    char *campaign = (char *)g_unk0x6c07fc;
    if (*(bool *)(game + 0x57)) {
        mission = *(RHMission **)(campaign + 0x180);
        if (!mission)
            return *(RHMission **)(campaign + 0x17c);
    } else {
        mission = *(RHMission **)(campaign + 0x180);
        if (!mission) {
            RHMission *fallback = *(RHMission **)(campaign + 0x178);
            if (!(char)fallback->FUN_0054cc20())
                return 0;
            mission = fallback;
        }
    }
    return mission;
}

// FUNCTION: GAME 0x005cc8c0
SBFrameInputEvent *RHWidgetBlazonBar::FUN_005cc8c0(const void *input)
{
    SBFrameInputEvent *events = (SBFrameInputEvent *)RHPortraitRootLifetime::FUN_0061a6e0(input);
    SBFrameInputEvent **link = &events;
    while (*link) {
        SBFrameInputEvent *event = *link;
        if (event->widget == this)
            *link = event->next;
        link = &event->next;
    }
    return events;
}

// FUNCTION: GAME 0x005cc900
void RHWidgetBlazonBar::FUN_005cc900(int value)
{
    if (m_b0)
        m_b0->FUN_0044f960(value);
}

// FUNCTION: GAME 0x005cc920
void RHWidgetBlazonBar::FUN_005cc920(int value)
{
    if (m_b0)
        m_b0->SetBlinkingBlazons(value);
}

// FUNCTION: GAME 0x005cc940
void RHWidgetBlazonBar::FUN_005cc940(const SBGeoBoundingBox2D &bounds)
{
    SBGeoVector2D origin((const SBGeoVector2D &)bounds.Min());
    CreateBlazonSet(bounds - origin);
}
