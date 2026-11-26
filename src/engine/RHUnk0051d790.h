#ifndef RHUNK0051D790_H
#define RHUNK0051D790_H

#include "Decomp.h"
#include "RHPortraitRootList.h"
#include "RHGameLifetime0050e6c0.h"
#include "RHGameWidgetLifetime.h"

class SBGeoPoint2D;
class SBGeoBoundingBox2D;

// VTABLE: GAME 0x00678d18
// SIZE 0xa70
class RHUnk0051d790 : public RHPortraitRootList
{
public:
    ~RHUnk0051d790();
    void *FUN_0050e660(unsigned flags);
    bool FUN_0051d8a0();
    void FUN_0051dba0(RHGameLifetime005161a0 *widgets, const SBGeoPoint2D &position, int style);
    void FUN_0051dd10(RHGameLifetime005161a0 *widgets);
    void FUN_0051dd40(const SBGeoPoint2D &position);
    void FUN_0051ddb0(const SBGeoBoundingBox2D &bounds);
    RHGameLifetime00517300 m_b0;
    RHGameLifetime00517300 m_180;
    RHGameLifetime005161a0 m_250[5];
    RHGameLifetime005161a0 m_660[5];
};

#endif
