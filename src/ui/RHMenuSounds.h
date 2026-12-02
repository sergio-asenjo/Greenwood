// RHMenuSounds — declarations for RHMenuSounds.cpp (decompiled TU).
//
// BINDING: the code run 0x00541370..0x00543dbb sits between two per-TU
// <iostream> init glue groups (0x005412f0 / 0x00543df0) and owns the vtable
// 0x00679998 (deleting dtor 0x00541780, RouteEvent 0x00541370) plus the
// 0xd8-byte widget vtable 0x006799f0 (vector deleting dtor 0x00543a90, ctor
// 0x00543af0). The handler at 0x00543750 copies a 12-byte block at +0x118c
// into the active profile's +0x44 sound settings, matching the Mac oracle's
// RHMenuSounds (OnCancel/OnChange/OnOK/SynchronizeWidgets,
// symbols/mac-RH.txt:3014-3023).
//
// Layout (from 0x00543750):
//   +0x118c  12-byte sound settings copy
//   +0x1198  bool, settings changed

#ifndef RHMENUSOUNDS_H
#define RHMENUSOUNDS_H

#include "SB.h"
#include "Decomp.h"
#include "RHMenuWindow.h"
#include "RHMenuShortMissionDescription.h"

// VTABLE: GAME 0x006799f0
// SIZE 0xd8
class RHMenuSoundsSlider : public RHGameLifetime00515b40
{
public:
    RHMenuSoundsSlider();
    ~RHMenuSoundsSlider() {}
    virtual RHPortraitWidgetEvent *HandleWidget(const RHPortraitWidgetInput &input);
    virtual int WidgetState();
    __forceinline void Select()
    {
        m_highlighted = true;
        if (m_next)
            m_next->FUN_00543dc0(this);
    }

    void FUN_00543dc0(RHMenuSoundsSlider *stop);
    void Deselect(RHMenuSoundsSlider *stop)
    {
        if (stop != this)
        {
            m_highlighted = false;
            if (m_next)
                m_next->FUN_00543dc0(stop);
        }
    }

    RHMenuSoundsSlider *m_next; // 0xd0
    bool m_highlighted; // 0xd4
};

#include "RHPortraitLinkedLifetimeView.h"

class RHPortraitGroupLifetime
{
public:
    RHPortraitGroupLifetime();
    virtual ~RHPortraitGroupLifetime();
    bool Create(const std::wstring &name, const RHMapBox &box, unsigned flags, long resource, unsigned count);
    undefined m_04[0x7c];
    RHMenuSoundsSlider *m_sliders;
    unsigned m_count;
    unsigned m_index;
    RHPortraitWidgetEvent **m_events;
    undefined m_90[0x3c];
};

typedef RHGameLifetime00525560 RHMenuSoundsTitle;

// SIZE 0xc
#include "RHSoundConfig.h"
typedef RHSoundConfig RHMenuSoundsSettings;

// SIZE 0x119c
// VTABLE: GAME 0x00679998
class RHMenuSounds : public RHMenuWindowFocus
{
public:
    RHMenuSounds(void *screen);
    ~RHMenuSounds();
    void *FUN_00541780(unsigned flags);
    bool Create();
    void SynchronizeWidgets();
    static bool FUN_00543460(void *ui);
    virtual void RouteEvent(RHMenuEvent *event);
    bool FUN_00541390(RHMenuEvent *event);
    bool FUN_00543520(int msg, void *widget, void *data);
    bool FUN_00543750(int msg, void *widget, void *data);

    RHPortraitButton m_140;
    RHPortraitButton m_240;
    RHPortraitLinkedLifetime m_340;
    RHPortraitLinkedLifetime m_454;
    RHPortraitLinkedLifetime m_568;
    RHPortraitLinkedLifetime m_67c;
    RHPortraitGroupLifetime m_790;
    RHPortraitGroupLifetime m_85c;
    RHPortraitGroupLifetime m_928;
    RHPortraitGroupLifetime m_9f4;
    RHPortraitGroupLifetime m_ac0;
    RHMenuShortMissionTitle m_b8c;
    RHMenuShortMissionTitle m_c8c;
    RHMenuShortMissionTitle m_d8c;
    RHMenuShortMissionTitle m_e8c;
    RHMenuShortMissionTitle m_f8c;
    RHMenuSoundsTitle m_108c;
    RHMenuSoundsSettings m_settings; // 0x118c
    bool m_changed; // 0x1198
};

#endif
