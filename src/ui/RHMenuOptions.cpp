// RHMenuOptions.cpp — menu TU (code 0x00538540..). See RHMenuOptions.h for the binding evidence.

#include "SBNullstr.h"
#include "RHMenuCancelCalls.h"
#include "RHMenuOptions.h"
#include "RHMapBox.h"
#include "RHUnk0060f8a0.h"
#include "SBHardware.h"
#include "SBVectorInsert.h"
#include <stdio.h>
#include <string>
#include <vector>

extern wchar_t g_unk0x006c0b50[1];
std::wstring FUN_005e23d0(unsigned long);
std::wstring FUN_00538f90();

inline void RHOptionsInsert(std::vector<void *> &widgets, void *const &widget)
{
    SBVectorInsert(widgets, widgets.end(), 1, widget);
}

// GLOBAL: GAME 0x006c0c1a
bool RHMenuOptions::bReDisplay;

// FUNCTION: GAME 0x00538540
void RHMenuOptions::RouteEvent(RHMenuEvent *event)
{
    if (FUN_00538560(event))
        ((RHUnk0048a970 *)this)->Unk((int)event);
}

// FUNCTION: GAME 0x00538560
bool RHMenuOptions::FUN_00538560(RHMenuEvent *event)
{
    bool handled = false;
    if (event->m_type == 2 && event->m_widget == (char *)this + 0x640)
        handled = ((RHMenuCancelCalls *)this)->OnCancel(2, event->m_widget, event->m_data);
    if (event->m_type == 2 && event->m_widget == (char *)this + 0x340)
        handled = FUN_00539250(2, event->m_widget, event->m_data);
    if (event->m_type == 2 && event->m_widget == (char *)this + 0x540)
        handled = FUN_005393c0(2, event->m_widget, event->m_data);
    if (event->m_type == 2 && event->m_widget == (char *)this + 0x440)
        handled = FUN_005393f0(2, event->m_widget, event->m_data);
    return handled;
}

// FUNCTION: GAME 0x00538600
RHMenuOptions::RHMenuOptions(RHMenuScreenView *screen) : RHMenuWindowFocus(0, screen, 0, false), m_changed(false)
{
}

// FUNCTION: GAME 0x00538710
void *RHMenuOptions::FUN_00538710(unsigned flags)
{
    this->RHMenuOptions::~RHMenuOptions();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: GAME 0x00538730
RHMenuOptions::~RHMenuOptions()
{
    ((RHPortraitRootList *)this)->FUN_005df300((RHUnk005d92c0Sub *)&m_title);
    ((RHPortraitRootList *)this)->FUN_005df300((RHUnk005d92c0Sub *)&m_subtitle);
    ((RHPortraitRootList *)this)->FUN_005df300((RHUnk005d92c0Sub *)&m_graphics);
    ((RHPortraitRootList *)this)->FUN_005df300((RHUnk005d92c0Sub *)&m_sounds);
    ((RHPortraitRootList *)this)->FUN_005df300((RHUnk005d92c0Sub *)&m_shortcuts);
    ((RHPortraitRootList *)this)->FUN_005df300((RHUnk005d92c0Sub *)&m_back);
}

// FUNCTION: GAME 0x00538860
bool RHMenuOptions::FUN_00538860()
{
    bool created;
    {
        std::wstring title(g_unk0x006c0b50);
        created = RHMenuWindow::FUN_0061a1e0(title, RHMapBox(0.0f, 0.0f, 640.0f, 480.0f), 0);
    }
    if (created)
    {
        SBFontUnk0061e840 *title = m_screen->FUN_0053be80(std::string("MissionTitle"));
        SBFontUnk0061e840 *normal = m_screen->FUN_0053be80(std::string("Default"));
        std::vector<void *> widgets;
        m_graphics.FUN_005d1e30((int)m_screen, FUN_005e23d0(0x12), 0xbe);
        m_sounds.FUN_005d1e30((int)m_screen, FUN_005e23d0(0x13), 0xbe);
        m_shortcuts.FUN_005d1e30((int)m_screen, FUN_005e23d0(0x14), 0xbe);
        m_back.FUN_005d1e30((int)m_screen, FUN_005e23d0(0x11), 0xbe);
        RHPortraitRootLifetime &frame = *this;
        frame.FUN_0061a800(&m_graphics);
        frame.FUN_0061a800(&m_sounds);
        frame.FUN_0061a800(&m_shortcuts);
        frame.FUN_0061a800(&m_back);
        m_focus.FUN_004ffc70((RHFocusGroupableView *)(RHPortraitButtonStrategy *)&m_graphics, true);
        m_focus.FUN_004ffc70((RHFocusGroupableView *)(RHPortraitButtonStrategy *)&m_sounds, true);
        m_focus.FUN_004ffc70((RHFocusGroupableView *)(RHPortraitButtonStrategy *)&m_shortcuts, true);
        m_focus.FUN_004ffc70((RHFocusGroupableView *)(RHPortraitButtonStrategy *)&m_back, true);
        m_focus.FUN_004ffce0((RHFocusGroupableView *)(RHPortraitButtonStrategy *)&m_back, 1);
        RHOptionsInsert(widgets, &m_graphics);
        RHOptionsInsert(widgets, &m_sounds);
        RHOptionsInsert(widgets, &m_shortcuts);
        RHOptionsInsert(widgets, &m_back);
        FUN_00544380(widgets, 2);
        m_title.Create(FUN_005e23d0(0x1b), RHMapBox(0.0f, 0.0f, 500.0f, 480.0f), 0, -1);
        m_title.m_renderer.FUN_0060e0d0(title, title, title, title);
        frame.FUN_0061a800(&m_title);
        m_subtitle.Create(FUN_00538f90(), RHMapBox(0.0f, 100.0f, 500.0f, 480.0f), 0, -1);
        m_subtitle.m_renderer.FUN_0060e0d0(normal, normal, normal, normal);
        frame.FUN_0061a800(&m_subtitle);
        return true;
    }
    return false;
}

// STUB: GAME 0x00538f90
std::wstring FUN_00538f90()
{
    RHUnk0060f8a0 hardware;
    wchar_t buffer[0x200];
    {
        const std::wstring &memoryUnitText = FUN_005e23d0(0x28);
        const wchar_t *memoryUnit = memoryUnitText.c_str();
        const std::wstring &memoryLabelText = FUN_005e23d0(0x27);
        const wchar_t *memoryLabel = memoryLabelText.c_str();
        const std::wstring &speedUnitText = FUN_005e23d0(0x29);
        const wchar_t *speedUnit = speedUnitText.c_str();
        unsigned short speed = hardware.m_18;
        const std::string &vendorText = hardware.FUN_0045caf0();
        const char *vendor = vendorText.c_str();
        const std::wstring &processorLabelText = FUN_005e23d0(0x26);
        const wchar_t *processorLabel = processorLabelText.c_str();
        swprintf(buffer,
            // STRING: GAME 0x006b0f58
            L"%s : %S, %i %s\n%s : %i %s",
            processorLabel, vendor, speed, speedUnit, memoryLabel,
            (unsigned short)SBHardware::GetAmountOfPhysicalMemory(), memoryUnit);
    }
    return buffer;
}

// FUNCTION: GAME 0x00538e80
bool RHMenuOptions::FUN_00538e80(RHMenuWindowUI *ui)
{
    bool changed = false;
    for (;;)
    {
        RHMenuScreenView screen(0, 0xbc, 0, ui);
        RHMenuOptions menu(&screen);
        menu.FUN_00538860();
        menu.FUN_00544b80(true, true);
        changed = changed || menu.m_changed;
        if (!bReDisplay)
            break;
        bReDisplay = false;
    }
    return changed;
}

#include "RHMenuGraphics.h"
#include "RHEngine.h"
#include "RHPlayerProfile.h"
#include "SBDrawManager.h"
#include "SBThreadedInput.h"
#include "RHUnk0049b100.h"

extern SBDrawManager *g_unk0x6c11d0;

// FUNCTION: GAME 0x00539250
bool RHMenuOptions::FUN_00539250(int, void *, void *)
{
    SBGeoVector2D resolution(*(SBGeoVector2D *)(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0() + 0x54));
    if (RHMenuGraphics::Display(m_screen->FUN_0053bf30()) == true) {
        if (resolution.FUN_005fc0e0(*(SBGeoPoint2D *)(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0() + 0x54))) {
            float height = *(float *)(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0() + 0x58);
            float width = *(float *)(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0() + 0x54);
            g_unk0x6c11d0->FUN_005e4810((int)width, (int)height, 16);
            SBThreadedInput::SetTheClippingBox(RHMapBox(0.0f, 0.0f,
                ((RHUnk0049b100 *)&((RHPlayerProfile *)((RHUnk0055dbb0 *)RHPlayerProfileManager::FUN_0052ef90())->FUN_0055dbb0())->FUN_0052ef80().m_point)->FUN_0049b100(),
                ((RHUnk0049b100 *)&((RHPlayerProfile *)((RHUnk0055dbb0 *)RHPlayerProfileManager::FUN_0052ef90())->FUN_0055dbb0())->FUN_0052ef80().m_point)->FUN_0049b110()));
            if (g_pEngine)
                g_pEngine->FUN_004c0040();
            bReDisplay = true;
            ((RHGameMenuCalls *)this)->FUN_00544b30();
        }
        m_changed = true;
    }
    ((RHMapWindow *)m_screen)->FUN_0053c7e0();
    return false;
}

// FUNCTION: GAME 0x005393c0
bool RHMenuOptions::FUN_005393c0(int, void *, void *)
{
    RHMenuShortcuts::FUN_00540480(m_screen->FUN_0053bf30());
    ((RHMapWindow *)m_screen)->FUN_0053c7e0();
    return false;
}

// FUNCTION: GAME 0x005393f0
bool RHMenuOptions::FUN_005393f0(int, void *, void *)
{
    bool changed = RHMenuSounds::FUN_00543460(m_screen->FUN_0053bf30());
    if (changed == true)
    {
        RHSound *sound = (RHSound *)g_unk0x006c1070;
        m_changed = changed;
        sound->ApplySoundSettings();
    }
    ((RHMapWindow *)m_screen)->FUN_0053c7e0();
    return false;
}
