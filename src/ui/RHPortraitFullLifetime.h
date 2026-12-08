#ifndef RHPORTRAITFULLLIFETIME_H
#define RHPORTRAITFULLLIFETIME_H

#include "RHPortraitRootLifetime.h"
#include "RHGameWidgetLifetime.h"
#include "RHUIRendererShiftingTitbitClass.h"
#include "SBUIUnkSurface.h"

class RHElementActorPC;
class SBFontUnk0061e840;

// VTABLE: GAME 0x00679e6c
class RHPortraitRenderer005ca330 : public RHGameRenderer0060da10
{
public:
    RHPortraitRenderer005ca330();
    ~RHPortraitRenderer005ca330();
    float m_level;
    float m_maximum;
    long m_secondaryResource;
    int m_58;
};

// VTABLE: GAME 0x0067a4e4
class RHPortraitLifetime005db4a0 : public RHGameWidgetLifetimeBase
{
public:
    RHPortraitLifetime005db4a0() {}
    ~RHPortraitLifetime005db4a0() {}
    void *FUN_005db480(unsigned flags);
    virtual void DrawWidget();
    RHPortraitRenderer005ca330 m_renderer;
};

template<class Widget>
class __declspec(novtable) RHPortraitButtonEvents : public Widget
{
public:
    RHPortraitButtonEvents() { m_state = 0; }
    virtual void SetWidgetResource(long id) { SetButtonResource(id); }
    virtual RHPortraitWidgetEvent *LeaveWidget(const RHPortraitWidgetInput &input) { return MakeWidgetEvent(1); }
    virtual RHPortraitWidgetEvent *EnterWidget(const RHPortraitWidgetInput &input) = 0;
    virtual RHPortraitWidgetEvent *ReleaseWidgetButton(const RHPortraitWidgetInput &input) = 0;
    virtual RHPortraitWidgetEvent *PressWidgetButton(const RHPortraitWidgetInput &input) = 0;
    virtual RHPortraitWidgetEvent *OtherWidgetButton(const RHPortraitWidgetInput &input) = 0;
    virtual int HitTestButton(const SBGeoPoint2D &point) = 0;
    virtual long WidgetResource() { return m_renderer.m_widgetResource; }
    virtual bool SetWidgetEnabled(char enabled) { return ApplyButtonEnable(enabled); }
};

// VTABLE: GAME 0x0067a48c
class RHPortraitActionWidget : public RHPortraitButtonEvents<RHPortraitLifetime005db4a0>
{
public:
    RHPortraitActionWidget()
    {
        m_messages[0] = 0;
        m_messages[1] = 0;
        m_messages[2] = 0;
        m_messages[3] = 0;
    }
    ~RHPortraitActionWidget() {}
    virtual RHPortraitWidgetEvent *HandleWidget(const RHPortraitWidgetInput &input);
    virtual int WidgetState();
    virtual RHPortraitWidgetEvent *EnterWidget(const RHPortraitWidgetInput &input);
    virtual RHPortraitWidgetEvent *ReleaseWidgetButton(const RHPortraitWidgetInput &input);
    virtual RHPortraitWidgetEvent *PressWidgetButton(const RHPortraitWidgetInput &input);
    virtual RHPortraitWidgetEvent *OtherWidgetButton(const RHPortraitWidgetInput &input);
    virtual int HitTestButton(const SBGeoPoint2D &point);
    RHUnk5490f0 *m_messages[4];
};

// VTABLE: GAME 0x0067a51c
class RHPortraitLifetime005db5a0 : public RHGameWidgetLifetimeBase
{
public:
    RHPortraitLifetime005db5a0() {}
    ~RHPortraitLifetime005db5a0() {}
    void *FUN_005db580(unsigned flags);
    virtual void DrawWidget();
    virtual unsigned SelectWidgetResource(unsigned id);
    RHUIRendererShiftingTitbit m_renderer;
};

// VTABLE: GAME 0x0067a5b8
class RHPortraitLifetime005d63b0 : public RHPortraitButtonEvents<RHPortraitLifetime005db5a0>
{
public:
    RHPortraitLifetime005d63b0()
    {
        m_messages[0] = 0;
        m_messages[1] = 0;
        m_messages[2] = 0;
        m_messages[3] = 0;
    }
    ~RHPortraitLifetime005d63b0() {}
    virtual RHPortraitWidgetEvent *LeaveWidget(const RHPortraitWidgetInput &input);
    virtual RHPortraitWidgetEvent *HandleWidget(const RHPortraitWidgetInput &input);
    virtual int WidgetState();
    virtual RHPortraitWidgetEvent *EnterWidget(const RHPortraitWidgetInput &input);
    virtual RHPortraitWidgetEvent *ReleaseWidgetButton(const RHPortraitWidgetInput &input);
    virtual RHPortraitWidgetEvent *PressWidgetButton(const RHPortraitWidgetInput &input);
    virtual RHPortraitWidgetEvent *OtherWidgetButton(const RHPortraitWidgetInput &input);
    virtual int HitTestButton(const SBGeoPoint2D &point);
    RHUnk5490f0 *m_messages[4];
    unsigned short m_ec;
    unsigned short m_ee;
};

// VTABLE: GAME 0x0067a560
class RHPortraitLifetime005d6320 : public RHPortraitLifetime005d63b0
{
public:
    RHPortraitLifetime005d6320();
    virtual void DrawWidget();
    virtual unsigned SelectWidgetResource(unsigned id);
    SBGeoBoundingBox2D m_box;
};

typedef SBWidgetRadioButton<RHGameRenderer0060da10> RHPortraitMessageWidgetBase;

// VTABLE: GAME 0x0067a434
class RHPortraitMessageBitmap : public RHGameLifetime00516430
{
public:
    RHPortraitMessageBitmap()
    {
        m_messages[0] = 0;
        m_messages[1] = 0;
        m_messages[2] = 0;
        m_messages[3] = 0;
    }
    virtual RHPortraitWidgetEvent *EnterWidget(const RHPortraitWidgetInput &input);
    virtual RHPortraitWidgetEvent *ReleaseWidgetButton(const RHPortraitWidgetInput &input);
    virtual RHPortraitWidgetEvent *PressWidgetButton(const RHPortraitWidgetInput &input);
    virtual RHPortraitWidgetEvent *OtherWidgetButton(const RHPortraitWidgetInput &input);
    RHUnk5490f0 *m_messages[4];
};

// VTABLE: GAME 0x0067a3d0
class RHPortraitMessageWidget : public RHPortraitMessageWidgetBase
{
public:
    RHPortraitMessageWidget() : m_linked(0)
    {
        m_messages[0] = 0;
        m_messages[1] = 0;
        m_messages[2] = 0;
        m_messages[3] = 0;
    }
    virtual RHPortraitWidgetEvent *HandleWidget(const RHPortraitWidgetInput &input);
    virtual int WidgetState();
    virtual RHPortraitWidgetEvent *ReleaseWidgetButton(const RHPortraitWidgetInput &input);
    virtual RHPortraitWidgetEvent *OtherWidgetButton(const RHPortraitWidgetInput &input);
    virtual RHPortraitWidgetEvent *ReleaseSelected(const RHPortraitWidgetInput &input);
    virtual RHPortraitWidgetEvent *PressAlternate(const RHPortraitWidgetInput &input);
    virtual RHPortraitWidgetEvent *ReleaseAlternate(const RHPortraitWidgetInput &input);
    void FUN_005db620(RHPortraitMessageWidget *state);
    void Mark()
    {
        if (!m_selected)
        {
            m_selected = 1;
            if (m_state == 5)
                m_state = 8;
            if (m_state == 6)
                m_state = 9;
        }
    }
    void ClearLinked()
    {
        if (m_linked && this != m_linked)
        {
            RHPortraitMessageWidget *linked = m_linked;
            if (linked->m_selected == 1)
            {
                if (linked->m_state == 9)
                    linked->m_state = 6;
                if (linked->m_state == 8)
                    linked->m_state = 5;
                linked->m_selected = 0;
            }
            linked->m_linked->FUN_005db620(this);
        }
    }
    RHPortraitMessageWidget *m_linked;
    RHUnk5490f0 *m_messages[5];
};

// VTABLE: GAME 0x0067a398
class RHPortraitLifetime005dae40 : public RHGameLifetime00516a60
{
public:
    ~RHPortraitLifetime005dae40() {}
    virtual RHPortraitWidgetEvent *HandleWidget(const RHPortraitWidgetInput &input);
    virtual int WidgetState() { return m_04 != 1 ? 255 : 0; }
};

// VTABLE: GAME 0x0067a348
class RHPortraitFullLifetime : public RHPortraitRootLifetime
{
public:
    RHPortraitFullLifetime(unsigned short index, RHElementActorPC *actor);
    ~RHPortraitFullLifetime();
    virtual void *FUN_0061a6e0(const void *input);
    virtual void FUN_0061a570();
    void SetActionCount(unsigned int index, unsigned short amount) { m_actionCounts[index] = amount; }
    RHPortraitActionWidget m_action;
    RHPortraitMessageBitmap m_first;
    RHPortraitMessageBitmap m_second;
    RHPortraitMessageWidget m_buttonFirst;
    RHPortraitMessageWidget m_buttonSecond;
    RHPortraitMessageWidget m_buttonThird;
    RHGameLifetime00516430 m_amulet;
    RHGameLifetime00516c50 m_guard;
    RHGameLifetime00516430 m_trumpet;
    RHPortraitLifetime005dae40 m_sword;
    RHPortraitLifetime005d6320 m_quick[3];
    undefined m_c88[0xca6 - 0xc88];
    char m_showActions;
    char m_showComaWidgets;
    char m_twoButtons;
    char m_ca9;
    unsigned short m_caa;
    int m_cac;
    undefined m_cb0[4];
    SBGeoBoundingBox2D m_positions[9];
    SBGeoBoundingBox2D m_hiddenPositions[9];
    RHElementActorPC *m_actor;
    SBGeoPoint2D m_point;
    SBFontUnk0061e840 *m_portraitFont;
    SBFontUnk0061e840 *m_backgroundFont;
    SBUIUnkSurface m_resources;
    unsigned short m_actionCounts[3];
};

#endif
