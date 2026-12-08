// RHMenuLoadSave.cpp — menu TU (code 0x00530180..). See RHMenuLoadSave.h for the binding evidence.

#include "SBNullstr.h"
namespace std {
template<> inline wstring &wstring::assign(const unsigned short *source)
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
template<> __forceinline wstring &wstring::operator=(const unsigned short *source)
{
    size_type size = wcslen(source);
    bool (wstring::*grow)(size_type, bool) = &wstring::_Grow;
    if ((this->*grow)(size, true))
    {
        unsigned short *(*copy)(unsigned short *, const unsigned short *, size_t) = &wmemcpy;
        copy(_Ptr, source, size);
        void (wstring::*finish)(size_type) = &wstring::_Eos;
        (this->*finish)(size);
    }
    return *this;
}
}
#include "RHMapWideText.h"
namespace std {
template<> inline basic_string<unsigned short, char_traits<unsigned short>, allocator<unsigned short> >::basic_string(const allocator_type &value)
    : allocator(value)
{
    reinterpret_cast<RHMapWideText *>(this)->Tidy(false);
}
template<> inline wstring::basic_string(const unsigned short *source, const allocator_type &value)
    : allocator(value)
{
    _Tidy();
    size_type size = wcslen(source);
    bool (wstring::*grow)(size_type, bool) = &wstring::_Grow;
    if ((this->*grow)(size, true))
    {
        unsigned short *(*copy)(unsigned short *, const unsigned short *, size_t) = &wmemcpy;
        copy(_Ptr, source, size);
        void (wstring::*finish)(size_type) = &wstring::_Eos;
        (this->*finish)(size);
    }
}
}
#include "SBGeoVector2D.h"
#include "RHMenuCancelCalls.h"
#include "RHMenuLoadSave.h"
#include <list>
#include "RHGameSaveCalls.h"
#include "SBPictureSixteen.h"
#include "RHEngineWidenedCalls.h"
#include "RHPortraitUnk005d5950.h"
#include "ToolboxWideString.h"
#include "RHScriptListCore.h"
#include "RHMapWidget.h"
#include "SBUIListboxFont.h"
#include "RHMenuWidgetVector.h"
#include "SBPicture.h"
#include "RHPortraitWidgetInput.h"
#include "RHPortraitTextWidget.h"

#include "RHPlayerProfile.h"
#include "RHPlayerProfileManagerStorage.h"
extern wchar_t g_unk0x006c0b50[1];
extern SBDrawManager *g_unk0x6c11d0;
extern RHMapResources *g_unk0x006c1840;

template<> bool RHMenuLoadSaveSlots::Create(const std::wstring &text, const SBGeoBoundingBox2D &box,
    unsigned long flags, long resource)
{
    RHGameWidgetLifetimeBase::Create(text, box, flags);
    m_renderer.m_resources = g_unk0x006c1840;
    RHPortraitInputRenderer &renderer = m_renderer;
    renderer.FUN_0060d6a0(box);
    renderer.FUN_0060d550(resource);
    m_renderer.m_24 = flags;
    m_renderer.AssignName(text);
    SBGeoBoundingBox2D &bounds = reinterpret_cast<SBGeoBoundingBox2D &>(m_30);
    if (bounds.Width() == 0.0f)
        bounds.FUN_00607da0(*renderer.FUN_0060d690());
    return true;
}

// TEMPLATE: GAME 0x00533c70
// ??1?$list@V?$basic_string@GU?$char_traits@G@std@@V?$allocator@G@2@@std@@V?$allocator@V?$basic_string@GU?$char_traits@G@std@@V?$allocator@G@2@@std@@@2@@std@@QAE@XZ

// TEMPLATE: GAME 0x00533e00
// ?insert@?$list@V?$basic_string@GU?$char_traits@G@std@@V?$allocator@G@2@@std@@V?$allocator@V?$basic_string@GU?$char_traits@G@std@@V?$allocator@G@2@@std@@@2@@std@@QAE?AViterator@12@V312@ABV?$basic_string@GU?$char_traits@G@std@@V?$allocator@G@2@@2@@Z

// FUNCTION: GAME 0x00530180
void RHMenuLoadSave::RouteEvent(RHMenuEvent *event)
{
    if (FUN_005301a0(event))
        ((RHUnk0048a970 *)this)->Unk((int)event);
}

// FUNCTION: GAME 0x005301a0
bool RHMenuLoadSave::FUN_005301a0(RHMenuEvent *event)
{
    bool handled = false;
    if (event->m_type == 2 && event->m_widget == (char *)this + 0x340)
        handled = ((RHMenuCancelCalls *)this)->OnCancel(2, event->m_widget, event->m_data);
    if (event->m_type == 2 && event->m_widget == (char *)this + 0x240)
        handled = OnDelete(2, event->m_widget, event->m_data);
    if (event->m_type == 2 && event->m_widget == (char *)this + 0x140)
        handled = FUN_00531710(2, event->m_widget, event->m_data);
    if (event->m_type == 0 && event->m_widget == (char *)this + 0x340)
        handled = FUN_005316a0(0, event->m_widget, event->m_data);
    if (event->m_type == 0 && event->m_widget == (char *)this + 0x240)
        handled = FUN_005316a0(0, event->m_widget, event->m_data);
    if (event->m_type == 0 && event->m_widget == (char *)this + 0x140)
        handled = FUN_005316a0(0, event->m_widget, event->m_data);
    if (event->m_type == 0 && event->m_widget == (char *)this + 0x440)
        handled = FUN_00463d80(0, event->m_widget, event->m_data);
    if (event->m_type == 2 && event->m_widget == (char *)this + 0x5e4)
        handled = FUN_00531710(2, event->m_widget, event->m_data);
    if (event->m_type == 15 && event->m_widget == (char *)this + 0x5e4)
        handled = FUN_00531720(15, event->m_widget, event->m_data);
    if (event->m_type == 10 && event->m_widget == (char *)this + 0x440)
        handled = OnTextChange(10, event->m_widget, event->m_data);
    if (event->m_type == 9 && event->m_widget == (char *)this + 0x440)
        handled = OnTextChange(9, event->m_widget, event->m_data);
    return handled;
}

// FUNCTION: GAME 0x00530320
RHMenuLoadSave::RHMenuLoadSave(RHMenuScreenView *screen, bool load)
    : RHMenuWindowFocus(0, screen, 0, false),
      m_manager(reinterpret_cast<RHPlayerProfile *>(RHPlayerProfileManagerStorage::mInstance.FUN_0055dbb0())), m_load(load),
      m_result(2), m_save(0), m_surface(-1)
{
}

// FUNCTION: GAME 0x005304f0
void *RHMenuLoadSave::FUN_005304f0(unsigned flags)
{
    this->RHMenuLoadSave::~RHMenuLoadSave();
    if (flags & 1)
        operator delete(this);
    return this;
}

template<class T> inline void RHLoadSaveClearList(std::list<T> &list)
{
    list.clear();
}

template<> std::list<std::wstring>::~list();

template<> inline SBList<unsigned long>::~SBList()
{
    RHLoadSaveClearList<unsigned long>(*this);
}

template<> inline SBList<std::wstring>::~SBList()
{
    RHLoadSaveClearList<std::wstring>(*this);
}

// FUNCTION: GAME 0x00530510
RHMenuLoadSave::~RHMenuLoadSave()
{
    RHPortraitRootList::FUN_005df300(&m_accept);
    RHPortraitRootList::FUN_005df300(&m_remove);
    RHPortraitRootList::FUN_005df300(&m_cancel);
    RHPortraitRootList::FUN_005df300(&m_slots);
    RHPortraitRootList::FUN_005df300(&m_picture);
    if (!m_load)
        RHPortraitRootList::FUN_005df300(&m_text);
    if (m_surface != -1)
        g_unk0x6c11d0->FUN_005e5160(m_surface);
}

inline void RHLoadSaveInsertWidget(std::vector<void *> &widgets, void *const &widget)
{
    SBVectorInsert(widgets, widgets.end(), 1, widget);
}

DECOMP_STATIC_ASSERT(offsetof(RHMenuLoadSave, m_accept) == 0x140)
DECOMP_STATIC_ASSERT(offsetof(RHMenuLoadSave, m_remove) == 0x240)
DECOMP_STATIC_ASSERT(offsetof(RHMenuLoadSave, m_cancel) == 0x340)
DECOMP_STATIC_ASSERT(offsetof(RHMenuLoadSave, m_text) == 0x440)
DECOMP_STATIC_ASSERT(offsetof(RHMenuLoadSave, m_slots) == 0x5e4)
DECOMP_STATIC_ASSERT(offsetof(RHMenuLoadSave, m_picture) == 0x7e4)
DECOMP_STATIC_ASSERT(offsetof(RHMenuLoadSave, m_manager) == 0x8b4)
DECOMP_STATIC_ASSERT(offsetof(RHMenuLoadSave, m_load) == 0x8b8)
DECOMP_STATIC_ASSERT(offsetof(RHMenuLoadSave, m_result) == 0x8bc)
DECOMP_STATIC_ASSERT(offsetof(RHMenuLoadSave, m_save) == 0x8c0)
DECOMP_STATIC_ASSERT(offsetof(RHMenuLoadSave, m_surface) == 0x8c4)
DECOMP_SIZE_ASSERT(RHMenuLoadSave, 0x8c8)

#include "RHMenuWidgetCaption.h"

// FUNCTION: GAME 0x005307d0
bool RHMenuLoadSave::Create()
{
    if (RHMenuWindow::FUN_0061a1e0(g_unk0x006c0b50, RHMapBox(0.0f, 0.0f, 640.0f, 480.0f), 0))
    {
        m_screen->FUN_0053be80(std::string("Default"));
        SBFontUnk0061e840 *normal = m_screen->FUN_0053be80(std::string(
            // STRING: GAME 0x006b0e3c
            "ListDefault"));
        SBFontUnk0061e840 *focused = m_screen->FUN_0053be80(std::string(
            // STRING: GAME 0x006b0e30
            "ListFocused"));
        SBFontUnk0061e840 *selected = m_screen->FUN_0053be80(std::string(
            // STRING: GAME 0x006b0e20
            "ListSelected"));
        RHMenuWidgetVector widgets;
        RHPortraitRootLifetime &frame = *this;
        m_accept.FUN_005d1e30((int)m_screen, FUN_005e23d0(m_load ? 10 : 11), 0xbe);
        m_remove.FUN_005d1e30((int)m_screen, FUN_005e23d0(8), 0xbe);
        m_cancel.FUN_005d1e30((int)m_screen, FUN_005e23d0(0x10), 0xbe);
        frame.FUN_0061a800(&m_accept);
        frame.FUN_0061a800(&m_remove);
        frame.FUN_0061a800(&m_cancel);
        m_focus.FUN_004ffc70((RHFocusGroupableView *)(RHPortraitButtonStrategy *)&m_accept, true);
        RHFocusManager &focus = m_focus;
        focus.FUN_004ffc70((RHFocusGroupableView *)(RHPortraitButtonStrategy *)&m_remove, true);
        focus.FUN_004ffc70((RHFocusGroupableView *)(RHPortraitButtonStrategy *)&m_cancel, true);
        focus.FUN_004ffce0((RHFocusGroupableView *)(RHPortraitButtonStrategy *)&m_accept, 0x1c);
        focus.FUN_004ffce0((RHFocusGroupableView *)(RHPortraitButtonStrategy *)&m_accept, 0x9c);
        focus.FUN_004ffce0((RHFocusGroupableView *)(RHPortraitButtonStrategy *)&m_cancel, 1);
        RHLoadSaveInsertWidget(widgets, &m_accept);
        RHLoadSaveInsertWidget(widgets, &m_remove);
        RHLoadSaveInsertWidget(widgets, &m_cancel);
        ((RHMenuWindow *)this)->FUN_00544380(widgets, 2);
        widgets.Clear();
        m_accept.SetEnabled(false);
        m_remove.SetEnabled(false);
        {
            RHMenuWidgetCaption title(g_unk0x006c0b50);
            m_picture.Create(title.Text(), RHMapBox(460.0f, 0.0f, 460.0f, 0.0f), 0, 0xa4);
        }
        frame.FUN_0061a800(&m_picture);
        RHLoadSaveInsertWidget(widgets, &m_picture);
        ((RHMenuWindow *)this)->FUN_00544600(widgets, 2);
        widgets.Clear();
        if (m_load)
        {
            {
                RHMenuWidgetCaption title(g_unk0x006c0b50);
                m_slots.Create(title.Text(), RHMapBox(30.0f, 10.0f, 450.0f, 460.0f), 0, 0xc9);
            }
            m_slots.m_renderer.FUN_0061d980(normal, focused, selected, false);
            frame.FUN_0061a800(&m_slots);
            focus.FUN_004ffc20((RHFocusFocusableView *)(RHUnk005cca80 *)&m_slots);
        }
        else
        {
            {
                RHMapWideText title(std::allocator<unsigned short>(), g_unk0x006c0b50);
                m_slots.Create(reinterpret_cast<const std::wstring &>(title), RHMapBox(30.0f, 10.0f, 450.0f, 430.0f), 0, 0xc9);
            }
            m_slots.m_renderer.FUN_0061d980(normal, focused, selected, false);
            frame.FUN_0061a800(&m_slots);
            focus.FUN_004ffc20((RHFocusFocusableView *)(RHUnk005cca80 *)&m_slots);
            m_text.FUN_005d2810(SBGeoPoint2D(30.0f, 440.0f), (RHMenuScreenView *)m_screen);
            m_text.SetMaximum(45);
            frame.FUN_0061a800(&m_text);
            m_text.Activate(m_screen->FUN_0053bf30());
        }
        PopulateSaveGameList();
        FUN_00531bd0();
        return true;
    }
    return false;
}


// FUNCTION: GAME 0x00531110
RHMenuLoadSaveResult RHMenuLoadSave::FUN_00531110(RHMenuWindowUI *ui, bool load)
{
    RHMenuLoadSaveResult result;
    RHMenuScreenView screen(0, 0xbd, 0, ui);
    RHMenuLoadSave menu(&screen, load);
    menu.Create();
    menu.FUN_00544b80(true, true);
    switch (menu.FUN_00531220())
    {
    case 0:
        result.m_choice = 7;
        break;
    case 1:
        result.m_choice = 8;
        break;
    }
    result.m_save = menu.FUN_00531230();
    return result;
}

// FUNCTION: GAME 0x00531220
int RHMenuLoadSave::FUN_00531220()
{
    return *(int *)((char *)this + 0x8bc);
}

// FUNCTION: GAME 0x00531230
RHSaveGame *RHMenuLoadSave::FUN_00531230() const
{
    return m_save;
}

static __forceinline unsigned long &RHMenuLoadSaveIndexAt(RHSectorActorList *list, int index)
{
    list->Unk005c8e40(index);
    return **(std::list<unsigned long>::iterator *)&list->m_cur;
}

// STUB: GAME 0x00531240
void RHMenuLoadSave::LoadSave()
{
    bool done = false;
    bool load = m_load;
    if (!load || (unsigned short)m_slots.m_104.size() != 0)
    {
        if (static_cast<unsigned char>(m_load) != 0)
        {
            m_save = m_manager->GetSaveGame(
                RHMenuLoadSaveIndexAt((RHSectorActorList *)&m_slots.m_104, m_slots.m_17c));
            m_result = 0;
            done = true;
        }
        else
        {
            std::wstring text(m_text.GetText());
            text = Toolbox::TrimWideString(text);
            if (text.size())
            {
                if (m_slots.m_17c != 0xffff)
                {
                    bool confirmed = RHMenuYesNo::AskForConfirmation(m_screen, FUN_005e23d0(0x21));
                    ((RHMapWindow *)m_screen)->FUN_0053c7e0();
                    if (confirmed)
                    {
                        RHSaveGame *save = m_manager->GetSaveGame(
                            RHMenuLoadSaveIndexAt((RHSectorActorList *)&m_slots.m_104, m_slots.m_17c));
                        save->SetText(text);
                        m_save = save;
                        done = true;
                        m_result = 1;
                    }
                    else
                    {
                        m_save = 0;
                        m_result = 2;
                    }
                }
                else
                {
                    m_save = m_manager->GetSaveGame(m_manager->CreateSaveGame(text));
                    done = true;
                    m_result = 1;
                    ((RHPlayerProfileManager *)g_unk0x006c0e48)->Save();
                }
            }
        }
        if (done)
            ((RHGameMenuCalls *)this)->FUN_00544b30();
    }
}

inline unsigned long &RHUnk0044e2e0::Get(int wanted)
{
    typedef std::list<unsigned long> List;
    typedef List::iterator Iterator;
    Iterator (List::*first)() = &List::begin;
    void (*advance)(Iterator &, int, std::bidirectional_iterator_tag) = &std::_Advance<Iterator, int>;
    int size = _Size;
    if (dirty)
    {
        if (wanted <= (size + 1) / 2)
        {
            current = (this->*first)();
            std::bidirectional_iterator_tag category;
            advance(current, wanted, category);
        }
        else
        {
            std::bidirectional_iterator_tag category;
            current = end();
            advance(current, wanted - size, category);
        }
        dirty = false;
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
                    current = (this->*first)();
                    std::bidirectional_iterator_tag category;
                    advance(current, wanted, category);
                }
                else
                {
                    std::bidirectional_iterator_tag category;
                    advance(current, wanted - previous, category);
                }
            }
            else if (wanted < (previous + size) / 2)
            {
                std::bidirectional_iterator_tag category;
                advance(current, wanted - previous, category);
            }
            else
            {
                std::bidirectional_iterator_tag category;
                current = end();
                advance(current, wanted - size, category);
            }
            index = wanted;
        }
    }
    return *current;
}

// STUB: GAME 0x005314d0
bool RHMenuLoadSave::OnDelete(int, void *, void *)
{
    bool confirmed;
    {
        const std::wstring &prompt = FUN_005e23d0(0x20);
        confirmed = RHMenuYesNo::AskForConfirmation(m_screen, prompt);
    }
    if (confirmed)
    {
        const unsigned long index = m_slots.m_104.Get(m_slots.m_17c);
        m_manager->RemoveSaveGame(index);
        RHPlayerProfileManagerStorage::mInstance.Save();
        PopulateSaveGameList();
        UpdateButtonStatus();
    }
    ((RHMapWindow *)m_screen)->FUN_0053c7e0();
    return false;
}

// FUNCTION: GAME 0x005316a0
bool RHMenuLoadSave::FUN_005316a0(int, void *, void *)
{
    if (m_text.RHPortraitTextWidget::m_state == 13)
    {
        RHMenuWindowUI *ui = m_screen->FUN_0053bf30();
        m_text.RHPortraitTextWidget::m_state = m_text.m_linked ? 2 : 0;
        ((SBUIInputFieldTextUnk *)&m_text.m_text)->FUN_0061e320(0);
        m_text.m_renderer.m_surfaces[0] = -1;
        m_text.m_renderer.m_surfaces[1] = -1;
        ui->m_17f0 = 0;
        ui->m_17f4 = 0;
    }
    return false;
}

// FUNCTION: GAME 0x00531710
bool RHMenuLoadSave::FUN_00531710(int, void *, void *)
{
    LoadSave();
    return false;
}

// FUNCTION: GAME 0x00531720
bool RHMenuLoadSave::FUN_00531720(int, void *, void *)
{
    UpdateButtonStatus();
    FUN_00531bd0();
    return false;
}

// FUNCTION: GAME 0x00531740
bool RHMenuLoadSave::OnTextChange(int, void *, void *)
{
    if (!m_load)
    {
        std::wstring text(m_text.GetText());
        bool enabled;
        if (!text.empty() && std::count(text.begin(), text.end(), L' ') != text.size())
            enabled = true;
        else
            enabled = false;
        m_accept.SetEnabled(enabled);
    }
    return false;
}

class RHUnk00597a70;
void FUN_0059fb00(RHUnk00597a70 **destination, RHUnk00597a70 *const &value);

inline void RHLoadSaveAppendFlag(RHUnk0046eb30 &list, const unsigned long &value)
{
    RHScriptNode *position = list.head;
    RHScriptNode *node = list.Unk0059f720(position, position->prev);
    position->prev = node;
    node->prev->next = node;
    FUN_0059fb00((RHUnk00597a70 **)&node->data, (RHUnk00597a70 *const &)value);
    ++list.count;
    list.valid = true;
}

inline void RHMenuLoadSaveList::RemoveAll()
{
    m_128.RemoveAll();
    m_104.RemoveAll();
    m_158.RemoveAll();
    m_17c = 0xffff;
    m_17e = 0xffff;
    m_180 = 0;
    m_18e[0] = true;
    m_18e[1] = true;
}

inline void RHMenuLoadSaveList::AddItem(const std::wstring &text, unsigned long value, unsigned long flags)
{
    m_128.InsertLast(text);
    m_104.InsertLast(value);
    RHLoadSaveAppendFlag(*(RHUnk0046eb30 *)&m_158, flags);
}

// TEMPLATE: GAME 0x00424410 FOLDED
// ?insert@?$list@KV?$allocator@K@std@@@std@@QAE?AViterator@12@V312@ABK@Z

// TEMPLATE: GAME 0x0044e8b0 FOLDED
// ?erase@?$list@KV?$allocator@K@std@@@std@@QAE?AViterator@12@V312@0@Z

// TEMPLATE: GAME 0x0046eb30 FOLDED
// ?erase@?$list@KV?$allocator@K@std@@@std@@QAE?AViterator@12@V312@@Z

// TEMPLATE: GAME 0x00533e60
// ?erase@?$list@V?$basic_string@GU?$char_traits@G@std@@V?$allocator@G@2@@std@@V?$allocator@V?$basic_string@GU?$char_traits@G@std@@V?$allocator@G@2@@std@@@2@@std@@QAE?AViterator@12@V312@0@Z

// TEMPLATE: GAME 0x00533ef0
// ?erase@?$list@V?$basic_string@GU?$char_traits@G@std@@V?$allocator@G@2@@std@@V?$allocator@V?$basic_string@GU?$char_traits@G@std@@V?$allocator@G@2@@std@@@2@@std@@QAE?AViterator@12@V312@@Z

// FUNCTION: GAME 0x005318c0
void RHMenuLoadSave::PopulateSaveGameList()
{
    RHSaveGameManager *manager = (RHSaveGameManager *)((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0();
    manager->SortSaveGames();
    ((RHMenuLoadSaveList *)((char *)this + 0x5e4))->RemoveAll();
    for (unsigned long index = 0; index < manager->GetSaveGameCount(); ++index)
    {
        RHSaveGame *save = manager->GetSaveGame(index);
        if ((*(bool *)((char *)this + 0x8b8) == true && !((RHGameSaveCalls *)save)->FUN_0056e790() && !((RHGameSaveCalls *)save)->FUN_0056e7f0()) ||
            (*(bool *)((char *)this + 0x8b8) == false && !(unsigned char)save->FUN_0056e8b0()))
        {
            ((RHMenuLoadSaveList *)((char *)this + 0x5e4))->AddItem(save->FUN_0056e780(), index, 0);
        }
    }
}

// FUNCTION: GAME 0x00531a80
void RHMenuLoadSave::UpdateButtonStatus()
{
    if (*(volatile unsigned short *)((char *)this + 0x760) != 0xffff)
    {
        RHSaveGame *save = (*(RHSaveGameManager **)((char *)this + 0x8b4))->GetSaveGame(
            RHMenuLoadSaveIndexAt((RHSectorActorList *)((char *)this + 0x6e8), *(unsigned short *)((char *)this + 0x760)));
        if (!*(bool *)((char *)this + 0x8b8))
            ((RHGameMenuText *)((char *)this + 0x440))->v11(save->FUN_0056e780());
        *(bool *)((char *)this + 0x144) = true;
        *(bool *)((char *)this + 0x244) = true;
    }
    else
    {
        if (!*(bool *)((char *)this + 0x8b8))
            ((RHGameMenuText *)((char *)this + 0x440))->v11(std::wstring(g_unk0x006c0b50));
        *(bool *)((char *)this + 0x144) = false;
        *(bool *)((char *)this + 0x244) = false;
    }
}

#include "RHPortraitDrawCalls.h"


// FUNCTION: GAME 0x00531bd0
void RHMenuLoadSave::FUN_00531bd0()
{
    if (*(bool *)((char *)this + 0x8b8) == true || *(int *)((char *)this + 0x8c4) != -1)
    {
        RHEngineWidenedCalls *draw = (RHEngineWidenedCalls *)g_unk0x6c11d0;
        if (*(int *)((char *)this + 0x8c4) != -1)
        {
            ((SBDrawManager *)draw)->FUN_005e5160(*(int *)((char *)this + 0x8c4));
            ((RHPortraitUnk005d5950 *)((char *)this + 0x7e4))->FUN_005d5940();
            *(int *)((char *)this + 0x8c4) = -1;
        }
        if (*(unsigned short *)((char *)this + 0x760) != 0xffff)
        {
            RHSaveGameManager *manager = (RHSaveGameManager *)((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0();
            RHSaveGame *save = manager->GetSaveGame(
                RHMenuLoadSaveIndexAt((RHSectorActorList *)((char *)this + 0x6e8), *(unsigned short *)((char *)this + 0x760)));
            SBPictureSixteen picture;
            bool loaded = picture.LoadFromFile(save->GetThumbFileName());
            if (loaded)
            {
                *(int *)((char *)this + 0x8c4) = ((SBDrawManager *)draw)->Unk005e4ed0(
                    picture.m_20, picture.m_22, 0, false);
                picture.Unk00613530((SBDrawManager *)draw, *(int *)((char *)this + 0x8c4));
                ((RHPortraitUnk005d5950 *)((char *)this + 0x7e4))->FUN_005d5950(*(int *)((char *)this + 0x8c4));
                *(bool *)((char *)this + 0x7e8) = true;
            }
            return;
        }
    }
    *(bool *)((char *)this + 0x7e8) = false;
}

// FUNCTION: GAME 0x00531d60
void RHMenuLoadSaveListBase::FUN_00531d60()
{
    m_18a = 0xffff;
    m_18c = 0xffff;
}

// FUNCTION: GAME 0x00531d80
RHUnk00514e10::Pair RHUnk00514e10::FUN_00531d80(const Value &value)
{
    RHUnk00514e10::Pair answer;
    answer = FUN_00514ff0(value);
    RHUnk00514e10::Pair result(answer.first, answer.second);
    return result;
}

// FUNCTION: GAME 0x00531db0
RHMenuLoadSaveEntry::RHMenuLoadSaveEntry(const int &key, const int &value) : std::pair<const int, int>(key, value)
{
}

// FUNCTION: GAME 0x00531e30
void RHMenuLoadSaveText::FUN_00531e30()
{
    m_renderer.FUN_0061c610(((RHMenuLoadSaveListView *)this)->V24());
}

// FUNCTION: GAME 0x00531e50
int RHMenuLoadSaveListBase::FUN_00531e50()
{
    return 1;
}

#include "RHMobileUnk00607da0.h"

class RHMenuLoadSaveTextDispatch
{
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual unsigned v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual int v13(unsigned id) = 0;
};

static inline RHPortraitInputRenderer &RHMenuLoadSaveTextRenderer(RHMenuLoadSaveText *text)
{
    return *(RHPortraitInputRenderer *)((char *)text + 0x80);
}

// FUNCTION: GAME 0x00532040
RHMenuEvent *RHMenuLoadSaveText::FUN_00532040(unsigned value)
{
    unsigned buffer = value & 1;
    if (*(unsigned short *)((char *)this + 0x180) == ((unsigned short *)((char *)this + 0x18a))[buffer]
        && *(unsigned short *)((char *)this + 0x17e) == ((unsigned short *)((char *)this + 0x186))[buffer]
        && *(unsigned short *)((char *)this + 0x17c) == ((unsigned short *)((char *)this + 0x182))[buffer]
        && !((bool *)((char *)this + 0x18e))[buffer])
        return 0;
    RHMenuEvent *event;
    if (((bool *)((char *)this + 0x18e))[buffer])
    {
        ((bool *)((char *)this + 0x18e))[buffer] = false;
        ((RHMobileUnk00607da0 *)((char *)this + 0x60))->FUN_00607da0(*(RHMobileUnk00607da0 *)((SBUIUnk0060d530 *)&m_renderer)->FUN_0060d690());
        event = (RHMenuEvent *)((char *)this + 0x5c);
        *(void **)((char *)this + 0x78) = 0;
        *(void **)((char *)this + 0x74) = this;
        event->m_type = 3;
    }
    else
    {
        ((RHMobileUnk00607da0 *)((char *)this + 0x60))->FUN_00607da0(*(RHMobileUnk00607da0 *)((SBUIUnk0060d530 *)&m_renderer)->FUN_0060d690());
        RHMenuLoadSaveTextDispatch *dispatch = (RHMenuLoadSaveTextDispatch *)this;
        event = (RHMenuEvent *)((char *)this + 0x5c);
        event->m_type = dispatch->v13(dispatch->v9());
        *(void **)((char *)this + 0x78) = 0;
        *(void **)((char *)this + 0x74) = this;
    }
    *(unsigned *)((char *)&RHMenuLoadSaveTextRenderer(this) + 0x48) = value;
    ((unsigned short *)((char *)this + 0x18a))[buffer] = *(unsigned short *)((char *)this + 0x180);
    ((unsigned short *)((char *)this + 0x186))[buffer] = *(unsigned short *)((char *)this + 0x17e);
    ((unsigned short *)((char *)this + 0x182))[buffer] = *(unsigned short *)((char *)this + 0x17c);
    return event;
}

// STUB: GAME 0x00532140
template<class Renderer, class Item>
void *SBWidgetListBox<Renderer, Item>::FUN_00532140(const RHPortraitWidgetInput &input)
{
    switch (m_state)
    {
    case 0:
    {
        RHPortraitWidgetEvent *event = 0;
        m_renderer.FUN_0061d570(m_180, m_128.size());
        if ((unsigned char)FUN_00533cd0(input.point) != 0)
            m_state = 1;
        else if (FUN_00533d80(input.point) != false)
            m_state = 4;
        else
            return event;
        event = &m_event;
        m_event.value = 0;
        m_event.next = 0;
        m_event.widget = this;
        event->type = 0;
        return event;
    }
    case 1:
    {
        RHPortraitWidgetEvent *event = 0;
        m_renderer.FUN_0061d570(m_180, m_128.size());
        if (FUN_00533d80(input.point)) {
            if (!(input.flags & 0x40))
                m_state = 4;
        } else if (!m_30.FUN_006083b0(input.point)) {
            m_state = 0;
        } else {
            if (input.wheel != 0)
                return ProcessMouseWheel(input);
            unsigned short flags = input.flags;
            if (flags & 8) {
                event = &m_event;
                m_event.value = 0;
                m_event.next = 0;
                m_event.widget = this;
                event->type = 2;
                return event;
            }
            if (flags & 2) {
                unsigned short invalid = 0xffff;
                if (m_17c == invalid)
                    return event;
                event = &m_event;
                m_event.next = 0;
                m_17c = invalid;
                m_event.widget = this;
                m_event.value = invalid;
                event->type = 15;
                return event;
            }
            unsigned short hit = FUN_00534050(input.point);
            if (input.flags & 0x40) {
                m_state = 2;
                input.ui->m_selected = this;
            }
            if (m_17e != hit && m_198.FUN_005fc0e0(input.point)) {
                m_17e = hit;
                m_198 = input.point;
                event = &m_event;
                m_event.next = 0;
                m_event.widget = this;
                event->type = 14;
                m_event.value = m_17e;
            }
            return event;
        }
        unsigned short invalid = 0xffff;
        if (m_17e != invalid) {
            event = &m_event;
            m_event.next = 0;
            m_17e = invalid;
            m_event.widget = this;
            m_event.value = invalid;
            event->type = 14;
        }
        return event;
    }
    case 2:
        return FUN_00533b0(input.point);
    case 3:
    {
        RHMenuEvent *event = 0;
        if (m_30.FUN_00608400(input.point)) {
            event = ProcessMouseWheel(input);
            if ((unsigned char)FUN_00533cd0(input.point)) {
                m_state = 2;
                return event;
            }
            if (!(input.flags & 1))
                return event;
            m_state = 4;
        } else {
            if (!(input.flags & 1))
                return event;
            m_state = 0;
        }
        input.ui->Clear();
        return event;
    }
    case 4:
        return FUN_00533020(input.point);
    case 5:
        return FUN_00533590(input.point);
    }
    return 0;
}

#include "SBListTraversal.h"

template<class T> inline T &SBList<T>::GetForTraversal(int wanted)
{
    GoToForTraversal(wanted);
    return *m_current;
}

template<> void SBList<unsigned long>::GoTo(int wanted)
{
    GoToForTraversal(wanted);
}

template<> void SBList<std::wstring>::GoTo(int wanted)
{
    GoToForTraversal(wanted);
}

DECOMP_STATIC_ASSERT(offsetof(RHMenuLoadSaveSlots, m_renderer) == 0x80)
DECOMP_STATIC_ASSERT(offsetof(RHMenuLoadSaveSlots, m_128) == 0x128)
DECOMP_STATIC_ASSERT(offsetof(RHMenuLoadSaveSlots, m_158) == 0x158)
DECOMP_STATIC_ASSERT(offsetof(RHMenuLoadSaveSlots, m_180) == 0x180)

// STUB: GAME 0x005323f0
template<> void RHMenuLoadSaveSlots::Refresh()
{
    RHPortraitInputRenderer &renderer = m_renderer;
    renderer.FUN_0061d570(m_180, m_128.size());
    renderer.FUN_0061c610(0);
    unsigned short row = m_180;
    int count = m_128.size();
    bool full = !renderer.FUN_0061d1c0();
    while (!full && row < (unsigned short)count)
    {
        if (row == m_17c)
        {
            m_158.GoTo(row);
            m_128.GoTo(row);
            full = !renderer.FUN_0061d1d0(&*m_128.m_current, *m_158.m_current | 0x10);
        }
        else if (row == m_17e)
        {
            m_158.GoTo(row);
            m_128.GoTo(row);
            full = !renderer.FUN_0061d1d0(&*m_128.m_current, *m_158.m_current | 0x20);
        }
        else
        {
            unsigned long &flags = m_158.GetForTraversal(row);
            std::wstring &text = m_128.GetForTraversal(row);
            full = !renderer.FUN_0061d1d0(&text, flags);
        }
        ++row;
    }
    renderer.FUN_0061d1c0();
}

DECOMP_SIZE_ASSERT(RHMenuLoadSaveList, 0x200)
DECOMP_SIZE_ASSERT(RHPortraitWidgetEvent, 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHMenuLoadSaveList, m_id) == 0x1d0)
DECOMP_STATIC_ASSERT(offsetof(RHMenuLoadSaveList, m_1ec) == 0x1ec)
DECOMP_STATIC_ASSERT(offsetof(RHMenuLoadSaveList, m_keyEvent) == 0x1f0)
DECOMP_STATIC_ASSERT(offsetof(RHPortraitWidgetEvent, next) == 0xc)
DECOMP_STATIC_ASSERT(offsetof(RHPortraitWidgetInput, shortcuts) == 0xc)
DECOMP_STATIC_ASSERT(offsetof(SBUIUnk0060e1b0, repeat) == 0xa0c)

inline RHPortraitWidgetEvent *RHMenuLoadSaveList::KeyEvent(int type, int value)
{
    m_keyEvent.widget = this;
    m_keyEvent.type = type;
    m_keyEvent.value = value;
    m_keyEvent.next = 0;
    return &m_keyEvent;
}

inline bool RHMenuLoadSaveList::IsKeyPressed(const RHPortraitWidgetInput &input, unsigned long key) const
{
    int pressed = input.shortcuts->FUN_0060e240(key);
    int repeat = input.shortcuts->repeat[key];
    return pressed == 1 && (repeat == 2 || repeat == 0);
}

inline void RHMenuLoadSaveList::MoveSelectionDown()
{
    if (m_17c == 0xffff)
        m_17c = m_17e != 0xffff ? m_17e : m_180;
    else if (m_17c < (int)m_104.size() - 1)
    {
        ++m_17c;
        if (m_17c >= m_renderer.FUN_0061d5e0() + m_180)
            ++m_180;
    }
    m_17e = 0xffff;
}

inline void RHMenuLoadSaveList::MoveSelectionUp()
{
    if (m_17c == 0xffff)
        m_17c = m_17e != 0xffff ? m_17e : m_180;
    else if (m_17c > 0)
    {
        unsigned short top = m_180;
        --m_17c;
        if (m_17c < top)
            m_180 = top - 1;
    }
    m_17e = 0xffff;
}

// FUNCTION: GAME 0x005328c0
RHPortraitWidgetEvent *RHMenuLoadSaveList::ProcessInput(const RHPortraitWidgetInput &input)
{
    RHPortraitWidgetEvent *result = 0;
    bool handled = false;
    if ((unsigned short)m_104.size() > 0 && m_1ec && m_1ed)
    {
        if (IsKeyPressed(input, 0xd0))
        {
            MoveSelectionDown();
            result = KeyEvent(15, m_17c);
            handled = true;
        }
        else if (IsKeyPressed(input, 0xc8))
        {
            MoveSelectionUp();
            result = KeyEvent(15, m_17c);
            handled = true;
        }
        else if (IsKeyPressed(input, 0x1c))
        {
            result = KeyEvent(2, 0);
            handled = true;
        }
    }
    if (result)
    {
        result->next = reinterpret_cast<RHPortraitWidgetEvent *>(ProcessChainedInput(input));
    }
    else
    {
        RHMenuEvent *(RHMenuLoadSaveSlots::*defaultInput)(const SBGeoPoint2D &) =
            &RHMenuLoadSaveSlots::FUN_00532d30;
        RHMenuEvent *(RHMenuLoadSaveSlots::*focusedInput)(const SBGeoPoint2D &) =
            &RHMenuLoadSaveSlots::FUN_00532db0;
        RHMenuEvent *mouse;
        switch (RHMenuLoadSaveSlots::m_state)
        {
        case 0: mouse = (this->*defaultInput)(input.point); break;
        case 1: mouse = (this->*focusedInput)(input.point); break;
        case 2: mouse = FUN_00533b0(input.point); break;
        case 3: mouse = ProcessInputItemsSelected(input); break;
        case 4: mouse = FUN_00533020(input.point); break;
        case 5: mouse = FUN_00533590(input.point); break;
        default: mouse = 0; break;
        }
        result = reinterpret_cast<RHPortraitWidgetEvent *>(mouse);
        if (mouse)
            handled = true;
    }
    FUN_005d5790(result, RHMenuLoadSaveSlots::m_state, handled);
    return result;
}

inline RHMenuEvent *RHMenuLoadSaveList::ProcessChainedInput(const RHPortraitWidgetInput &input)
{
    RHMenuEvent *(RHMenuLoadSaveSlots::*defaultInput)(const SBGeoPoint2D &) =
        &RHMenuLoadSaveSlots::FUN_00532d30;
    RHMenuEvent *(RHMenuLoadSaveSlots::*focusedInput)(const SBGeoPoint2D &) =
        &RHMenuLoadSaveSlots::FUN_00532db0;
    switch (RHMenuLoadSaveSlots::m_state)
    {
    case 0: return (this->*defaultInput)(input.point);
    case 1: return (this->*focusedInput)(input.point);
    case 2: return FUN_00533b0(input.point);
    case 3: return ProcessSelectedInput(input);
    case 4: return FUN_00533020(input.point);
    case 5: return FUN_00533590(input.point);
    default: return 0;
    }
}

inline RHMenuEvent *RHMenuLoadSaveList::ProcessSelectedInput(const RHPortraitWidgetInput &input)
{
    RHMenuEvent *scroll = 0;
    if (m_30.FUN_00608400(input.point))
    {
        scroll = ProcessMouseWheel(input);
        if ((unsigned char)FUN_00533cd0(input.point))
        {
            RHMenuLoadSaveSlots::m_state = 2;
            return scroll;
        }
        if (input.flags & 1)
        {
            RHMenuLoadSaveSlots::m_state = 4;
            input.ui->Clear();
        }
    }
    else if (input.flags & 1)
    {
        RHMenuLoadSaveSlots::m_state = 0;
        input.ui->Clear();
    }
    return scroll;
}

// FUNCTION: GAME 0x00532c50
void *RHMenuLoadSaveList::V00()
{
    return this;
}

// FUNCTION: GAME 0x00532c60
RHPortraitWidgetEvent *RHMenuLoadSaveList::V04(bool enabled)
{
    RHPortraitWidgetEvent *event = 0;
    unsigned short &selected = m_17c;
    if (enabled && selected == 0xffff && (unsigned short)m_104.size() > 0)
    {
        unsigned short value = m_17e;
        if (value == 0xffff)
            value = m_180;
        selected = value;
        m_keyEvent.widget = this;
        int &eventType = m_keyEvent.type;
        eventType = 15;
        m_keyEvent.value = selected;
        m_keyEvent.next = 0;
        event = (RHPortraitWidgetEvent *)&eventType;
    }
    m_1ec = enabled;
    FUN_005d5790(event, RHMenuLoadSaveSlots::m_state, false);
    return event;
}

#pragma inline_depth(1)
// FUNCTION: GAME 0x00532cd0
void *RHMenuLoadSaveText::FUN_00532cd0(unsigned flags)
{
    this->RHMenuLoadSaveText::~RHMenuLoadSaveText();
    if (flags & 1)
        operator delete(this);
    return this;
}

#pragma inline_depth(0)
// FUNCTION: GAME 0x00532cf0
template<class Renderer, class Item> void *SBWidgetListBox<Renderer, Item>::FUN_00532cf0(unsigned flags)
{
    this->SBWidgetListBox<Renderer, Item>::~SBWidgetListBox();
    if (flags & 1)
        operator delete(this);
    return this;
}

#pragma inline_depth(1)
// FUNCTION: GAME 0x00532d10
void *RHMenuLoadSaveList::FUN_00532d10(unsigned flags)
{
    this->RHMenuLoadSaveList::~RHMenuLoadSaveList();
    if (flags & 1)
        operator delete(this);
    return this;
}
#pragma inline_depth()

// Parked: both byte predicates emit TEST AL,AL instead of CMP AL,BL.
// STUB: GAME 0x00532d30
template<class Renderer, class Item> RHMenuEvent *SBWidgetListBox<Renderer, Item>::FUN_00532d30(const SBGeoPoint2D &point)
{
    RHMenuEvent *result = 0;
    ((RHMenuLoadSaveText *)this)->m_renderer.FUN_0061d570(
        *(unsigned short *)((char *)this + 0x180), *(int *)((char *)this + 0x130));
    if ((unsigned char)((RHMenuLoadSaveText *)this)->FUN_00533cd0(point))
    {
        result = (RHMenuEvent *)((char *)this + 0x4c);
        *(int *)((char *)this + 0x7c) = 1;
        *(void **)((char *)this + 0x50) = this;
        *(void **)((char *)this + 0x54) = 0;
        *(void **)((char *)this + 0x58) = 0;
        result->m_type = 0;
    }
    else if (((RHMenuLoadSaveText *)this)->FUN_00533d80(point))
    {
        result = (RHMenuEvent *)((char *)this + 0x4c);
        *(int *)((char *)this + 0x7c) = 4;
        *(void **)((char *)this + 0x50) = this;
        *(void **)((char *)this + 0x54) = 0;
        *(void **)((char *)this + 0x58) = 0;
        result->m_type = 0;
    }
    return result;
}

// Parked: input/renderer register homes and null-return scheduling differ.
// STUB: GAME 0x00532db0
template<class Renderer, class Item>
RHMenuEvent *SBWidgetListBox<Renderer, Item>::FUN_00532db0(const SBGeoPoint2D &input)
{
    RHMenuEvent *event = 0;
    RHPortraitInputRenderer &renderer = ((RHMenuLoadSaveText *)this)->m_renderer;
    const SBGeoPoint2D &in = input;
    renderer.FUN_0061d570(*(unsigned short *)((char *)this + 0x180), *(int *)((char *)this + 0x130));
    if (((RHMenuLoadSaveText *)this)->FUN_00533d80(in))
    {
        if (!(*(const unsigned short *)((const char *)&in + 0xa) & 0x40))
            *(int *)((char *)this + 0x7c) = 4;
        if (*(unsigned short *)((char *)this + 0x17e) == 0xffff)
            return event;
        *(unsigned short *)((char *)this + 0x17e) = 0xffff;
        event = (RHMenuEvent *)((char *)this + 0x4c);
        *(void **)((char *)this + 0x50) = this;
        *(void **)((char *)this + 0x54) = (void *)0xffff;
        *(void **)((char *)this + 0x58) = 0;
        event->m_type = 14;
        return event;
    }
    if (!((SBGeoBoundingBox2D *)((char *)this + 0x30))->FUN_006083b0(in))
    {
        *(int *)((char *)this + 0x7c) = 0;
        if (*(unsigned short *)((char *)this + 0x17e) == 0xffff)
            return event;
        *(unsigned short *)((char *)this + 0x17e) = 0xffff;
        event = (RHMenuEvent *)((char *)this + 0x4c);
        *(void **)((char *)this + 0x50) = this;
        *(void **)((char *)this + 0x54) = (void *)0xffff;
        *(void **)((char *)this + 0x58) = 0;
        event->m_type = 14;
        return event;
    }
    short wheel = *(const short *)((const char *)&in + 8);
    if (wheel > 0)
    {
        if (*(unsigned short *)((char *)this + 0x180) > 0)
        {
            --*(unsigned short *)((char *)this + 0x180);
            renderer.FUN_0061d570(*(unsigned short *)((char *)this + 0x180), *(int *)((char *)this + 0x130));
            event = (RHMenuEvent *)((char *)this + 0x4c);
            *(void **)((char *)this + 0x58) = 0;
            *(void **)((char *)this + 0x50) = this;
            *(void **)((char *)this + 0x54) = 0;
            event->m_type = 13;
            return event;
        }
        return event;
    }
    if (wheel < 0)
    {
        unsigned limit = *(unsigned *)((char *)this + 0x130);
        unsigned short line = *(unsigned short *)((char *)this + 0x180);
        if (renderer.FUN_0061d5e0() + line + 1 <= limit)
        {
            *(unsigned short *)((char *)this + 0x180) = line + 1;
            renderer.FUN_0061d570(*(unsigned short *)((char *)this + 0x180), *(int *)((char *)this + 0x130));
            event = (RHMenuEvent *)((char *)this + 0x4c);
            *(void **)((char *)this + 0x58) = 0;
            *(void **)((char *)this + 0x50) = this;
            *(void **)((char *)this + 0x54) = 0;
            event->m_type = 12;
            return event;
        }
        return event;
    }
    unsigned short flags = *(const unsigned short *)((const char *)&in + 0xa);
    if (flags & 0x8)
    {
        event = (RHMenuEvent *)((char *)this + 0x4c);
        *(void **)((char *)this + 0x50) = this;
        *(void **)((char *)this + 0x54) = 0;
        *(void **)((char *)this + 0x58) = 0;
        event->m_type = 2;
        return event;
    }
    if (flags & 0x2)
    {
        if (*(unsigned short *)((char *)this + 0x17c) == 0xffff)
            return event;
        *(unsigned short *)((char *)this + 0x17c) = 0xffff;
        event = (RHMenuEvent *)((char *)this + 0x4c);
        *(void **)((char *)this + 0x50) = this;
        *(void **)((char *)this + 0x54) = (void *)0xffff;
        *(void **)((char *)this + 0x58) = 0;
        event->m_type = 15;
        return event;
    }
    unsigned short hit = FUN_00534050(in);
    if (*(const unsigned short *)((const char *)&in + 0xa) & 0x40)
    {
        *(int *)((char *)this + 0x7c) = 2;
        RHMenuWindowUI *ui = *(RHMenuWindowUI *const *)((const char *)&in + 0x10);
        ui->m_17f0 = (RHMenuWindowUI *)this;
    }
    if (*(unsigned short *)((char *)this + 0x17e) == hit)
        return event;
    if (!((SBGeoPoint2D *)((char *)this + 0x198))->FUN_005fc0e0(in))
        return event;
    *(unsigned short *)((char *)this + 0x17e) = hit;
    *(SBGeoPoint2D *)((char *)this + 0x198) = in;
    event = (RHMenuEvent *)((char *)this + 0x4c);
    *(void **)((char *)this + 0x50) = this;
    *(void **)((char *)this + 0x54) = (void *)(unsigned)hit;
    *(void **)((char *)this + 0x58) = 0;
    event->m_type = 14;
    return event;
}

// Parked: the scroll result slot is register-coloured and the top/bottom box comparison
// temporaries evaluate the call before the saved float, so the frame does not align.
// STUB: GAME 0x00533020
template<class Renderer, class Item>
RHMenuEvent *SBWidgetListBox<Renderer, Item>::FUN_00533020(const SBGeoPoint2D &input)
{
    RHMenuEvent *result = 0;
    RHPortraitInputRenderer &renderer = ((RHMenuLoadSaveText *)this)->m_renderer;
    renderer.FUN_0061d570(*(unsigned short *)((char *)this + 0x180), *(int *)((char *)this + 0x130));
    SBGeoBoundingBox2D &box = *(SBGeoBoundingBox2D *)((char *)this + 0x30);
    if (box.FUN_006083b0(input) && !renderer.FUN_0061d7c0().FUN_00608400(input))
    {
        if (!(*(const unsigned short *)((const char *)&input + 0xa) & 0x40))
            *(int *)((char *)this + 0x7c) = 1;
    }
    else if (!box.FUN_006083b0(input))
        *(int *)((char *)this + 0x7c) = 0;
    else if (*(const short *)((const char *)&input + 8) != 0)
    {
        RHMenuEvent *scroll = 0;
        short wheel = *(const short *)((const char *)&input + 8);
        if (wheel > 0)
        {
            if (*(unsigned short *)((char *)this + 0x180) > 0)
            {
                --*(unsigned short *)((char *)this + 0x180);
                renderer.FUN_0061d570(*(unsigned short *)((char *)this + 0x180), *(int *)((char *)this + 0x130));
                *(void **)((char *)this + 0x58) = 0;
                *(void **)((char *)this + 0x50) = this;
                scroll = (RHMenuEvent *)((char *)this + 0x4c);
                *(void **)((char *)this + 0x54) = 0;
                scroll->m_type = 13;
            }
        }
        else if (wheel < 0)
        {
            unsigned limit = *(unsigned *)((char *)this + 0x130);
            unsigned short line = *(unsigned short *)((char *)this + 0x180);
            if (renderer.FUN_0061d5e0() + line + 1 <= limit)
            {
                *(unsigned short *)((char *)this + 0x180) = line + 1;
                renderer.FUN_0061d570(*(unsigned short *)((char *)this + 0x180), *(int *)((char *)this + 0x130));
                *(void **)((char *)this + 0x58) = 0;
                *(void **)((char *)this + 0x50) = this;
                scroll = (RHMenuEvent *)((char *)this + 0x4c);
                *(void **)((char *)this + 0x54) = 0;
                scroll->m_type = 12;
            }
        }
        return scroll;
    }
    else if (*(const unsigned short *)((const char *)&input + 0xa) & 1)
    {
        if (input.m_y < renderer.FUN_0061d620().m_p0.m_y &&
            *(unsigned short *)((char *)this + 0x180) > 0)
        {
            --*(unsigned short *)((char *)this + 0x180);
            renderer.FUN_0061d570(*(unsigned short *)((char *)this + 0x180), *(int *)((char *)this + 0x130));
            *(SBGeoPoint2D *)((char *)this + 0x198) = input;
            *(void **)((char *)this + 0x58) = 0;
            *(void **)((char *)this + 0x50) = this;
            result = (RHMenuEvent *)((char *)this + 0x4c);
            *(void **)((char *)this + 0x54) = 0;
            result->m_type = 13;
        }
        else if (input.m_y > renderer.FUN_0061d620().m_p1.m_y)
        {
            unsigned limit = *(unsigned *)((char *)this + 0x130);
            unsigned short line = *(unsigned short *)((char *)this + 0x180);
            if (renderer.FUN_0061d5e0() + line + 1 <= limit)
            {
                *(unsigned short *)((char *)this + 0x180) = line + 1;
                renderer.FUN_0061d570(*(unsigned short *)((char *)this + 0x180), *(int *)((char *)this + 0x130));
                *(SBGeoPoint2D *)((char *)this + 0x198) = input;
                *(void **)((char *)this + 0x58) = 0;
                *(void **)((char *)this + 0x50) = this;
                result = (RHMenuEvent *)((char *)this + 0x4c);
                *(void **)((char *)this + 0x54) = 0;
                result->m_type = 12;
            }
        }
    }
    else if ((*(const unsigned short *)((const char *)&input + 0xa) & 0x40) &&
        renderer.FUN_0061d620().FUN_006083b0(input))
    {
        *(SBGeoPoint2D *)((char *)this + 0x198) = input;
        RHMenuWindowUI *ui = *(RHMenuWindowUI *const *)((const char *)&input + 0x10);
        ui->m_17f0 = (RHMenuWindowUI *)this;
        *(int *)((char *)this + 0x7c) = 5;
    }
    return result;
}

// Parked: wheel/renderer store scheduling and null-return register tie.
// STUB: GAME 0x005333b0
RHMenuEvent *RHMenuLoadSaveSlots::FUN_00533b0(const SBGeoPoint2D &input)
{
    RHMenuEvent *result = 0;
    *(RHMenuEvent *volatile *)&result = 0;
    RHPortraitInputRenderer &renderer = ((RHMenuLoadSaveText *)this)->m_renderer;
    renderer.FUN_0061d570(*(unsigned short *)((char *)this + 0x180), *(int *)((char *)this + 0x130));
    short wheel = *(const short *)((const char *)&input + 8);
    *(RHMenuEvent *volatile *)&result = 0;
    if (wheel != 0)
    {
        if (wheel > 0)
        {
            if (*(unsigned short *)((char *)this + 0x180) > 0)
            {
                --*(unsigned short *)((char *)this + 0x180);
                renderer.FUN_0061d570(*(unsigned short *)((char *)this + 0x180), *(int *)((char *)this + 0x130));
                RHMenuEvent *scroll = (RHMenuEvent *)((char *)this + 0x4c);
                *(void **)((char *)this + 0x58) = 0;
                *(void **)((char *)this + 0x54) = 0;
                *(void **)((char *)this + 0x50) = this;
                scroll->m_type = 13;
                return scroll;
            }
        }
        else
        {
            unsigned limit = *(unsigned *)((char *)this + 0x130);
            unsigned short line = *(unsigned short *)((char *)this + 0x180);
            if (renderer.FUN_0061d5e0() + line + 1 <= limit)
            {
                *(unsigned short *)((char *)this + 0x180) = line + 1;
                renderer.FUN_0061d570(*(unsigned short *)((char *)this + 0x180), *(int *)((char *)this + 0x130));
                RHMenuEvent *scroll = (RHMenuEvent *)((char *)this + 0x4c);
                *(void **)((char *)this + 0x58) = 0;
                *(void **)((char *)this + 0x54) = 0;
                *(void **)((char *)this + 0x50) = this;
                scroll->m_type = 12;
                return scroll;
            }
        }
        return *(RHMenuEvent *volatile *)&result;
    }
    else
    {
        unsigned short hit = FUN_00534050(input);
        if (*(unsigned short *)((char *)this + 0x17e) != hit)
        {
            *(unsigned short *)((char *)this + 0x17e) = hit;
            RHMenuEvent *event = (RHMenuEvent *)((char *)this + 0x4c);
            *(void **)((char *)this + 0x50) = this;
            event->m_type = 14;
            *(void **)((char *)this + 0x54) = (void *)(unsigned)hit;
            *(void **)((char *)this + 0x58) = 0;
            result = event;
        }
        if ((unsigned char)((RHMenuLoadSaveText *)this)->FUN_00533cd0(input))
        {
            unsigned short flags = *(const unsigned short *)((const char *)&input + 0xa);
            if (flags & 0x1)
            {
                *(unsigned short *)((char *)this + 0x17c) = *(unsigned short *)((char *)this + 0x17e);
                RHMenuWindowUI *ui = *(RHMenuWindowUI *const *)((const char *)&input + 0x10);
                ui->m_17f0 = 0;
                ui->m_17f4 = 0;
                RHMenuEvent *click = (RHMenuEvent *)((char *)this + 0x4c);
                *(void **)((char *)this + 0x58) = 0;
                *(void **)((char *)this + 0x50) = this;
                *(void **)((char *)this + 0x54) = (void *)(unsigned)*(unsigned short *)((char *)this + 0x17c);
                *(int *)((char *)this + 0x7c) = 1;
                click->m_type = 15;
                return click;
            }
            if (flags & 0x8)
            {
                RHMenuWindowUI *ui = *(RHMenuWindowUI *const *)((const char *)&input + 0x10);
                ui->m_17f0 = 0;
                ui->m_17f4 = 0;
                RHMenuEvent *click = (RHMenuEvent *)((char *)this + 0x4c);
                *(void **)((char *)this + 0x54) = 0;
                *(void **)((char *)this + 0x58) = 0;
                *(void **)((char *)this + 0x50) = this;
                *(int *)((char *)this + 0x7c) = 1;
                click->m_type = 2;
                return click;
            }
        }
        else
        {
            *(int *)((char *)this + 0x7c) = 3;
        }
    }
    return result;
}

// Parked: the drag-distance temporary's EH state is stored through an immediate rather than
// the entry-hoisted zero register, shifting the fcomp and capture-box register allocation.
// STUB: GAME 0x00533590
template<class Renderer, class Item>
RHMenuEvent *SBWidgetListBox<Renderer, Item>::FUN_00533590(const SBGeoPoint2D &input)
{
    RHMenuEvent *result = 0;
    if (*(const unsigned short *)((const char *)&input + 0xa) & 0x40)
    {
        bool moved;
        {
            SBGeoVector2D difference = m_198.Unk005fc110(input);
            float distance = difference.Unk005fc6a0(1.0f);
            moved = ((RHMenuLoadSaveText *)this)->m_renderer.FUN_0061d950() < distance;
        }
        if (moved)
        {
            if (input.m_y < m_198.m_y)
            {
                if (*(unsigned short *)((char *)this + 0x180) > 0)
                {
                    --*(unsigned short *)((char *)this + 0x180);
                    ((RHMenuLoadSaveText *)this)->m_renderer.FUN_0061d570(
                        *(unsigned short *)((char *)this + 0x180), *(int *)((char *)this + 0x130));
                    m_198 = input;
                    *(void **)((char *)this + 0x50) = this;
                    RHMenuEvent *event = (RHMenuEvent *)((char *)this + 0x4c);
                    *(void **)((char *)this + 0x54) =
                        (void *)(unsigned)*(unsigned short *)((char *)this + 0x180);
                    *(void **)((char *)this + 0x58) = 0;
                    event->m_type = 13;
                    return event;
                }
            }
            else
            {
                unsigned short line = *(unsigned short *)((char *)this + 0x180);
                unsigned limit = *(unsigned *)((char *)this + 0x130);
                if (((RHMenuLoadSaveText *)this)->m_renderer.FUN_0061d5e0() + line + 1 <= limit)
                {
                    *(unsigned short *)((char *)this + 0x180) = line + 1;
                    m_198 = input;
                    ((RHMenuLoadSaveText *)this)->m_renderer.FUN_0061d570(
                        *(unsigned short *)((char *)this + 0x180), *(int *)((char *)this + 0x130));
                    *(void **)((char *)this + 0x50) = this;
                    RHMenuEvent *event = (RHMenuEvent *)((char *)this + 0x4c);
                    *(void **)((char *)this + 0x54) =
                        (void *)(unsigned)*(unsigned short *)((char *)this + 0x180);
                    *(void **)((char *)this + 0x58) = 0;
                    event->m_type = 12;
                    return event;
                }
            }
        }
    }
    else
    {
        RHMenuWindowUI *ui = *(RHMenuWindowUI *const *)((const char *)&input + 0x10);
        ui->m_17f0 = 0;
        ui->m_17f4 = 0;
        if (((SBGeoBoundingBox2D *)((char *)this + 0x30))->FUN_006083b0(input) &&
            !((RHMenuLoadSaveText *)this)->m_renderer.FUN_0061d7c0().FUN_00608400(input))
            *(int *)((char *)this + 0x7c) = 1;
        else if (((RHMenuLoadSaveText *)this)->m_renderer.FUN_0061d7c0().FUN_00608400(input))
            *(int *)((char *)this + 0x7c) = 4;
        else
            *(int *)((char *)this + 0x7c) = 0;
    }
    return result;
}

inline RHMenuEvent *RHMenuLoadSaveSlots::ScrollItems(const RHPortraitWidgetInput &input)
{
    RHPortraitWidgetEvent *scroll = 0;
    if (input.wheel > 0)
    {
        if (m_180 > 0)
        {
            --m_180;
            m_renderer.FUN_0061d570(m_180, m_128.size());
            m_event.next = 0;
            m_event.widget = this;
            scroll = &m_event;
            m_event.value = 0;
            scroll->type = 13;
        }
    }
    else if (input.wheel < 0)
    {
        unsigned limit = m_128.size();
        RHPortraitInputRenderer &renderer = m_renderer;
        unsigned short current = m_180;
        if (renderer.FUN_0061d5e0() + current + 1 <= limit)
        {
            m_180 = current + 1;
            renderer.FUN_0061d570(m_180, m_128.size());
            m_event.next = 0;
            m_event.widget = this;
            RHPortraitWidgetEvent *event = &m_event;
            m_event.value = 0;
            event->type = 12;
            scroll = event;
        }
    }
    return reinterpret_cast<RHMenuEvent *>(scroll);
}

// STUB: GAME 0x00533800
RHMenuEvent *RHMenuLoadSaveSlots::ProcessInputItemsSelected(const RHPortraitWidgetInput &input)
{
    RHMenuEvent *result = 0;
    if (m_30.FUN_00608400(input.point))
    {
        RHMenuEvent *scroll = ScrollItems(input);
        if ((unsigned char)FUN_00533cd0(input.point))
        {
            m_state = 2;
            return scroll;
        }
        if (input.flags & 1)
        {
            m_state = 4;
            input.ui->Clear();
        }
        result = scroll;
    }
    else if (input.flags & 1)
    {
        m_state = 0;
        input.ui->Clear();
    }
    return result;
}

template<> inline SBList<std::wstring>::SBList() : m_dirty(true) {}

template<> std::list<std::wstring>::~list()
{
    _Nodeptr head = _Head;
    _Nodeptr node = head->_Next;
    while (node != head)
    {
        _Nodeptr current = node;
        node = node->_Next;
        current->_Prev->_Next = current->_Next;
        current->_Next->_Prev = current->_Prev;
        reinterpret_cast<RHMapWideText *>(&current->_Value)->Tidy(true);
        _Freenode(current);
        --_Size;
    }
    _Freenode(_Head);
    _Head = 0;
    _Size = 0;
}

// FUNCTION: GAME 0x00533950
template<> RHMenuLoadSaveSlots::SBWidgetListBox()
{
    m_17c = 0xffff;
    m_17e = 0xffff;
    m_180 = 0;
    m_198.Set(-1.0f, -1.0f);
    m_182[0] = 0xffff;
    m_182[1] = 0xffff;
    m_186[0] = 0xffff;
    m_186[1] = 0xffff;
    m_18a[0] = 0xffff;
    m_18a[1] = 0xffff;
    m_18e[0] = false;
    m_18e[1] = false;
    m_state = 0;
}

// FUNCTION: GAME 0x00533cd0
int RHMenuLoadSaveText::FUN_00533cd0(const SBGeoPoint2D &point)
{
    if (((SBGeoBoundingBox2D *)((char *)this + 0x30))->FUN_006083b0(point) &&
        !m_renderer.FUN_0061d7c0().FUN_00608400(point))
        return 1;
    return 0;
}

// FUNCTION: GAME 0x00533d80
bool RHMenuLoadSaveText::FUN_00533d80(const SBGeoPoint2D &point)
{
    return m_renderer.FUN_0061d7c0().FUN_00608400(point);
}

#pragma inline_depth(0)
void EmitRHMenuLoadSaveHelpers(RHMenuLoadSaveListBase *list, RHMenuLoadSaveMap *map, RHMenuLoadSaveText *text,
    RHMenuLoadSaveSlots *slots, RHMenuLoadSaveList *box, const int &key, const RHPortraitWidgetInput &input)
{
    list->FUN_00531d60();
    list->FUN_00531e50();
    map->FUN_00531d80(*(const RHUnk00514e10::Value *)&key);
    RHMenuLoadSaveEntry entry(key, key);
    text->FUN_00531e30();
    text->FUN_00532040(0);
    text->FUN_00532cd0(0);
    text->FUN_00533cd0(*(const SBGeoPoint2D *)list);
    text->FUN_00533d80(*(const SBGeoPoint2D *)list);
    slots->RHMenuLoadSaveSlots::SBWidgetListBox();
    slots->FUN_00532cf0(0);
    slots->FUN_00532140(input);
    slots->FUN_00532d30(*(const SBGeoPoint2D *)list);
    slots->FUN_00532db0(*(const SBGeoPoint2D *)list);
    slots->FUN_00533020(*(const SBGeoPoint2D *)list);
    slots->FUN_00533b0(*(const SBGeoPoint2D *)list);
    slots->FUN_00533590(*(const SBGeoPoint2D *)list);
    box->FUN_00532d10(0);
}
#pragma inline_depth()

// FUNCTION: GAME 0x00533f70
RHMenuEvent *RHMenuLoadSaveSlots::ProcessMouseWheel(const RHPortraitWidgetInput &input)
{
    return ScrollItems(input);
}

// Parked: this/list-count coloring and EH frame size residual.
// STUB: GAME 0x00534050
unsigned short RHMenuLoadSaveSlots::FUN_00534050(const SBGeoPoint2D &input)
{
    for (unsigned short index = 0; index < (int)*(unsigned *)((char *)this + 0x10c); ++index)
    {
        SBGeoBoundingBox2D box = ((RHMenuLoadSaveText *)this)->m_renderer.FUN_0061d3f0(
            (unsigned short)(index - *(unsigned short *)((char *)this + 0x180)),
            (int)(unsigned long)((RHUnk0046eb30 *)((char *)this + 0x158))->Get(index));
        if (box.FUN_00608400(input))
            return index;
    }
    return 0xffff;
}

void EmitRHMenuLoadSaveSlotsExtra(RHMenuLoadSaveSlots *slots, const int &key)
{
    slots->FUN_00534050(*(const SBGeoPoint2D *)&key);
}
