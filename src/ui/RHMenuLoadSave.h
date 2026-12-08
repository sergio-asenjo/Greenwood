// RHMenuLoadSave — declarations for RHMenuLoadSave.cpp (decompiled TU).
//
// BINDING: the vtable 0x00679570 holds the deleting dtor 0x005304f0 (slot 0) and the
// RouteEvent override 0x00530180 (slot 20, calling HandleEvent 0x005301a0 and the base
// 0x0048a970). The menu vtables are laid out in alphabetical TU order between
// RHMenuIntro and RHMenuMissionDescription (which holds 0x00535950); per-TU <iostream> init glue bounds the code run 0x00530180... Class name from
// that position and the handler set (symbols/mac-RH.txt RHMenuLoadSave (20 methods)).

#ifndef RHMENULOADSAVE_H
#define RHMENULOADSAVE_H

#include "SB.h"
#include "Decomp.h"
#include "RHMenuWindow.h"
#include "SBList.h"
#include "RHScriptListCore.h"
#include "RHPortraitAnimated.h"
#include "RHPortraitUnk005d3880.h"
#include "RHPortraitTextWidget.h"
#include "RHGameLifetime0050e6c0.h"

class RHSaveGame;
class RHSaveGameManager;

class RHMenuLoadSaveListBase
{
public:
    void FUN_00531d60();
    int FUN_00531e50();
    undefined m_00[0x18a];
    unsigned short m_18a;
    unsigned short m_18c;
};

class RHMenuLoadSaveListView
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
    virtual unsigned long V24() = 0;
};

// VTABLE: GAME 0x00679608
class RHMenuLoadSaveText : public RHGameWidgetLifetimeBase
{
public:
    // FUNCTION: GAME 0x00531dd0
    __forceinline ~RHMenuLoadSaveText() {}
    void *FUN_00532cd0(unsigned flags);
    void FUN_00531e30();
    RHMenuEvent *FUN_00532040(unsigned value);
    int FUN_00533cd0(const SBGeoPoint2D &point);
    bool FUN_00533d80(const SBGeoPoint2D &point);
    RHPortraitInputRenderer m_renderer;
};

// VTABLE: GAME 0x00679640
// class SBWidgetListBox<RHPortraitInputRenderer, unsigned long>
// SIZE 0x1c8
template<class Renderer, class Item> class SBWidgetListBox : public RHMenuLoadSaveText
{
public:
    SBWidgetListBox();
    // Parked: teardown frame, list-helper bindings and vtable identity differ.
    // STUB: GAME 0x00531e60
    ~SBWidgetListBox() {}
    void *FUN_00532cf0(unsigned flags);
    virtual bool Create(const std::wstring &text, const SBGeoBoundingBox2D &box,
        unsigned long flags, long resource);
    void *FUN_00532140(const RHPortraitWidgetInput &input);
    void Refresh();
    RHMenuEvent *FUN_00532d30(const SBGeoPoint2D &point);
    RHMenuEvent *FUN_00532db0(const SBGeoPoint2D &input);
    RHMenuEvent *FUN_00533020(const SBGeoPoint2D &input);
    RHMenuEvent *FUN_00533b0(const SBGeoPoint2D &input);
    RHMenuEvent *FUN_00533590(const SBGeoPoint2D &input);
    RHMenuEvent *ProcessInputItemsSelected(const RHPortraitWidgetInput &input);
    RHMenuEvent *ProcessMouseWheel(const RHPortraitWidgetInput &input);
    RHMenuEvent *ScrollItems(const RHPortraitWidgetInput &input);
    unsigned short FUN_00534050(const SBGeoPoint2D &input);
    RHUnk0044e2e0 m_104;
    SBList<std::wstring> m_128;
    SBList<unsigned long> m_158;
    unsigned short m_17c;
    unsigned short m_17e;
    unsigned short m_180;
    unsigned short m_182[2];
    unsigned short m_186[2];
    unsigned short m_18a[2];
    bool m_18e[2];
    undefined m_190[8];
    SBGeoPoint2D m_198;
    SBGeoBoundingBox2D m_1a0;
    SBGeoBoundingBox2D m_1b4;
};

typedef SBWidgetListBox<RHPortraitInputRenderer, unsigned long> RHMenuLoadSaveSlots;
template<> RHMenuLoadSaveSlots::SBWidgetListBox();
template<> bool RHMenuLoadSaveSlots::Create(const std::wstring &text, const SBGeoBoundingBox2D &box,
    unsigned long flags, long resource);

// VTABLE: GAME 0x006795d0 SBWidgetListBox<RHPortraitInputRenderer, unsigned long>
// VTABLE: GAME 0x006795c8 RHUnk005cca80
// SIZE 0x200
class RHMenuLoadSaveList : public RHMenuLoadSaveSlots, public RHPortraitAnimated, public RHUnk005cca80
{
public:
    RHMenuLoadSaveList() : RHPortraitAnimated(20), m_1ec(false), m_1ed(true)
    {
        const int key = 14;
        const int state = 0;
        RHUnk00514e10::Iterator position = m_map.FUN_00531d80(RHMenuLoadSaveEntry(key, state)).first;
        position.node->value.second = 1;
        position = m_map.FUN_00531d80(RHUnk00514e10::Value(15, 0)).first;
        position.node->value.second = 1;
        position = m_map.FUN_00531d80(RHUnk00514e10::Value(2, 0)).first;
        position.node->value.second = 0;
    }
    // STUB: GAME 0x00532710
    ~RHMenuLoadSaveList() {}
    virtual void *V00();
    virtual RHPortraitWidgetEvent *V04(bool enabled);
    RHPortraitWidgetEvent *ProcessInput(const RHPortraitWidgetInput &input);
    RHMenuEvent *ProcessSelectedInput(const RHPortraitWidgetInput &input);
    RHMenuEvent *ProcessChainedInput(const RHPortraitWidgetInput &input);
    void MoveSelectionDown();
    RHPortraitWidgetEvent *KeyEvent(int type, int value);
    void MoveSelectionUp();
    bool IsKeyPressed(const RHPortraitWidgetInput &input, unsigned long key) const;
    void *FUN_00532d10(unsigned flags);
    void RemoveAll();
    void AddItem(const std::wstring &text, unsigned long value, unsigned long flags);
    bool m_1ec;
    bool m_1ed;
    undefined m_1ee[2];
    RHPortraitWidgetEvent m_keyEvent;
};

// VTABLE: GAME 0x00679570
// SIZE 0x8c8
class RHMenuLoadSave : public RHMenuWindowFocus
{
public:
    ~RHMenuLoadSave();
    virtual void RouteEvent(RHMenuEvent *event);
    bool FUN_005301a0(RHMenuEvent *event);
    void *FUN_005304f0(unsigned flags);
    RHMenuLoadSave(RHMenuScreenView *screen, bool load);
    bool Create();
    static RHMenuLoadSaveResult FUN_00531110(RHMenuWindowUI *ui, bool load);
    int FUN_00531220();
    RHSaveGame *FUN_00531230() const;
    void LoadSave();
    void PopulateSaveGameList();
    void UpdateButtonStatus();
    void FUN_00531bd0();
    bool FUN_00463d80(int msg, void *widget, void *data);
    bool OnDelete(int msg, void *widget, void *data);
    bool FUN_005316a0(int msg, void *widget, void *data);
    bool FUN_00531710(int msg, void *widget, void *data);
    bool FUN_00531720(int msg, void *widget, void *data);
    bool OnTextChange(int msg, void *widget, void *data);

    RHPortraitButton m_accept; // 0x140
    RHPortraitButton m_remove; // 0x240
    RHPortraitButton m_cancel; // 0x340
    RHPortraitEditableWidget m_text; // 0x440
    RHMenuLoadSaveList m_slots; // 0x5e4
    RHGameLifetime0050e6c0 m_picture; // 0x7e4
    RHSaveGameManager *m_manager; // 0x8b4
    bool m_load; // 0x8b8
    int m_result; // 0x8bc
    RHSaveGame *m_save; // 0x8c0
    int m_surface; // 0x8c4
};

#endif
