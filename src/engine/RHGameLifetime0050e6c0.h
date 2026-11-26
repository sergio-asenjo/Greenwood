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
    void *FUN_005172e0(unsigned flags);
    RHGameRenderer005cb220 m_renderer;
};

// VTABLE: GAME 0x00678d68
class RHGameLifetime0050e6c0 : public RHGameLifetime00517300
{
public:
    RHGameLifetime0050e6c0() {}
    ~RHGameLifetime0050e6c0() {}
    void *FUN_0050e790(unsigned flags);
};

#endif
