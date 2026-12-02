// RHMenuShortcuts.cpp — the keyboard-shortcut menu TU (code 0x0053fae0..
// 0x005406ab). See RHMenuShortcuts.h for the binding evidence.

#include "SBNullstr.h"
#include "RHMenuCancelCalls.h"
#include "RHMenuShortcuts.h"
#include "RHMapBox.h"
#include "RHMapWideText.h"
#include <string>
#include <vector>

extern wchar_t g_unk0x006c0b50[1];
std::wstring FUN_005e23d0(unsigned long);

inline void RHShortcutsInsert(std::vector<void *> &widgets, void *const &widget)
{
    widgets.insert(widgets.end(), 1, widget);
}

// FUNCTION: GAME 0x0053fdd0
bool RHMenuShortcuts::Create()
{
    if (RHMenuWindow::FUN_0061a1e0(g_unk0x006c0b50, RHMapBox(0.0f, 0.0f, 640.0f, 480.0f), 0))
    {
        std::vector<void *> widgets;
        RHPortraitRootLifetime &frame = *this;
        SBFontUnk0061e840 *normal = m_screen->FUN_0053be80(std::string("ListDefault"));
        SBFontUnk0061e840 *focused = m_screen->FUN_0053be80(std::string("ListFocused"));
        SBFontUnk0061e840 *selected = m_screen->FUN_0053be80(std::string("ListSelected"));
        m_button140.FUN_005d1e30((int)m_screen, FUN_005e23d0(0xf), 0xbe);
        m_button240.FUN_005d1e30((int)m_screen, FUN_005e23d0(0x15), 0xbe);
        m_button340.FUN_005d1e30((int)m_screen, FUN_005e23d0(0x16), 0xbe);
        m_button440.FUN_005d1e30((int)m_screen, FUN_005e23d0(0x17), 0xbe);
        m_button540.FUN_005d1e30((int)m_screen, FUN_005e23d0(0x10), 0xbe);
        RHShortcutsInsert(widgets, &m_button140);
        RHShortcutsInsert(widgets, &m_button240);
        RHShortcutsInsert(widgets, &m_button340);
        RHShortcutsInsert(widgets, &m_button440);
        RHShortcutsInsert(widgets, &m_button540);
        frame.FUN_0061a800(&m_button140);
        frame.FUN_0061a800(&m_button240);
        frame.FUN_0061a800(&m_button340);
        frame.FUN_0061a800(&m_button440);
        frame.FUN_0061a800(&m_button540);
        FUN_00544380(widgets, 2);
        {
            RHMapWideText title(g_unk0x006c0b50);
            m_list.Create(reinterpret_cast<const std::wstring &>(title), RHMapBox(30.0f, 10.0f, 450.0f, 460.0f), 0, 0xc9);
        }
        m_list.m_renderer.FUN_0061d980(normal, focused, selected, false);
        m_list.FUN_005cf1c0(&m_keys);
        m_list.FUN_005ced90();
        frame.FUN_0061a800(&m_list);
        m_focus.FUN_004ffc20((RHFocusFocusableView *)(RHPortraitUnk005d06d0 *)&m_list);
        m_focus.FUN_004ffc70((RHFocusGroupableView *)(RHPortraitButtonStrategy *)&m_button140, true);
        m_focus.FUN_004ffc70((RHFocusGroupableView *)(RHPortraitButtonStrategy *)&m_button240, true);
        m_focus.FUN_004ffc70((RHFocusGroupableView *)(RHPortraitButtonStrategy *)&m_button340, true);
        m_focus.FUN_004ffc70((RHFocusGroupableView *)(RHPortraitButtonStrategy *)&m_button440, true);
        m_focus.FUN_004ffc70((RHFocusGroupableView *)(RHPortraitButtonStrategy *)&m_button540, true);
        return true;
    }
    return false;
}

// FUNCTION: GAME 0x0053fae0
void RHMenuShortcuts::RouteEvent(RHMenuEvent *event)
{
    if (FUN_0053fb00(event))
        ((RHUnk0048a970 *)this)->Unk((int)event);
}

// FUNCTION: GAME 0x0053fb00
bool RHMenuShortcuts::FUN_0053fb00(RHMenuEvent *event)
{
    bool handled = false;
    if (event->m_type == 2 && event->m_widget == &m_button540)
        handled = ((RHMenuCancelCalls *)this)->OnCancel(2, event->m_widget, event->m_data);
    if (event->m_type == 2 && event->m_widget == &m_button240)
        handled = FUN_00540540(2, event->m_widget, event->m_data);
    if (event->m_type == 2 && event->m_widget == &m_button340)
        handled = FUN_00540590(2, event->m_widget, event->m_data);
    if (event->m_type == 2 && event->m_widget == &m_button140)
        handled = FUN_005405e0(2, event->m_widget, event->m_data);
    if (event->m_type == 2 && event->m_widget == &m_button440)
        handled = FUN_00540650(2, event->m_widget, event->m_data);
    return handled;
}

// FUNCTION: GAME 0x0053fbc0
RHMenuShortcuts::RHMenuShortcuts(void *screen)
    : RHMenuWindowFocus(0, screen, 0, false),
      m_keys(*(RHKeyConfig *)(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0() + 0x34)),
      m_profile((RHMenuShortcutsProfile *)((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0())
{
}

// FUNCTION: GAME 0x0053fca0
void *RHMenuShortcuts::FUN_0053fca0(unsigned flags)
{
    this->RHMenuShortcuts::~RHMenuShortcuts();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: GAME 0x0053fcc0
RHMenuShortcuts::~RHMenuShortcuts()
{
    ((RHPortraitRootList *)this)->FUN_005df300((RHUnk005d92c0Sub *)&m_button140);
    ((RHPortraitRootList *)this)->FUN_005df300((RHUnk005d92c0Sub *)&m_button240);
    ((RHPortraitRootList *)this)->FUN_005df300((RHUnk005d92c0Sub *)&m_button340);
    ((RHPortraitRootList *)this)->FUN_005df300((RHUnk005d92c0Sub *)&m_button440);
    ((RHPortraitRootList *)this)->FUN_005df300((RHUnk005d92c0Sub *)&m_button540);
    ((RHPortraitRootList *)this)->FUN_005df300((RHUnk005d92c0Sub *)&m_list);
}

// FUNCTION: GAME 0x00540480
void RHMenuShortcuts::FUN_00540480(void *ui)
{
    RHMenuScreenView screen(0, 0xbd, 0, ui);
    RHMenuShortcuts menu(&screen);
    menu.Create();
    menu.FUN_00544b80(true, true);
}

// FUNCTION: GAME 0x00540540
bool RHMenuShortcuts::FUN_00540540(int, void *, void *)
{
    if (m_list.m_modified)
        m_profile->m_keys3c.FUN_0051ebf0(m_keys);
    m_keys.SetToPreset(0, g_unk0x6c069c);
    m_list.FUN_005ced90();
    return false;
}

// FUNCTION: GAME 0x00540590
bool RHMenuShortcuts::FUN_00540590(int, void *, void *)
{
    if (m_list.m_modified)
        m_profile->m_keys3c.FUN_0051ebf0(m_keys);
    m_keys.SetToPreset(1, g_unk0x6c069c);
    m_list.FUN_005ced90();
    return false;
}

// FUNCTION: GAME 0x005405e0
bool RHMenuShortcuts::FUN_005405e0(int, void *, void *)
{
    if (m_list.m_modified)
        m_profile->m_keys3c.FUN_0051ebf0(m_keys);
    m_profile->m_keys34.FUN_0051ebf0(m_keys);
    ((RHPlayerProfileManager *)g_unk0x006c0e48)->Save();
    if (RHGameInputTranslator::mpInstance)
    {
        RHGameInputTranslator::mpInstance->ReflectActiveKeyConfig();
        ((RHGame *)g_unk0x6c0b3c)->FUN_00510750();
    }
    ((RHGameMenuCalls *)this)->FUN_00544b30();
    return false;
}

// FUNCTION: GAME 0x00540650
bool RHMenuShortcuts::FUN_00540650(int, void *, void *)
{
    m_keys.FUN_0051ebf0(*(RHKeyConfig *)&m_profile->m_keys3c);
    m_list.FUN_005ced90();
    return false;
}
