#ifndef RHGAMELIFETIME0050E6C0_H
#define RHGAMELIFETIME0050E6C0_H

#include "RHGameWidgetLifetime.h"
#include "RHGameRenderer005cb220.h"

// VTABLE: GAME 0x00678ef8
class RHGameLifetime00517300 : public RHGameWidgetLifetimeBase
{
public:
    RHGameLifetime00517300() {}
    ~RHGameLifetime00517300() {}
    virtual void DrawWidget();
    void *FUN_005172e0(unsigned flags);
    RHGameRenderer005cb220 m_renderer;
};

// VTABLE: GAME 0x00678f90
class RHGameLifetime00515fd0 : public RHGameLifetime00517300
{
public:
    RHGameLifetime00515fd0() {}
    ~RHGameLifetime00515fd0() {}
    virtual RHPortraitWidgetEvent *HandleWidget(const RHPortraitWidgetInput &input);
    virtual int WidgetState() { return m_04 != 1 ? 255 : 0; }
    void *FUN_00517360(unsigned flags);
};

// VTABLE: GAME 0x00678d68
class RHGameLifetime0050e6c0 : public RHGameLifetime00515fd0
{
public:
    RHGameLifetime0050e6c0() {}
    ~RHGameLifetime0050e6c0() {}
    void *FUN_0050e790(unsigned flags);
};

#endif
