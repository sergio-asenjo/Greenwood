#ifndef RHWIDGETBLAZONBAR_H
#define RHWIDGETBLAZONBAR_H

#include "Decomp.h"
#include "RHPortraitRootList.h"
#include "RHBlazonSet.h"

class RHMission;

// VTABLE: GAME 0x00679ee0
// SIZE 0xb4
class RHWidgetBlazonBar : public RHPortraitRootList
{
public:
    RHWidgetBlazonBar();
    void *FUN_005cc610(unsigned flags);
    ~RHWidgetBlazonBar();
    bool FUN_005cc680(const SBGeoBoundingBox2D &bounds);
    void CreateBlazonSet(const SBGeoBoundingBox2D &bounds);
    void FUN_005cc840();
    static RHMission *GetMission();
    SBFrameInputEvent *FUN_005cc8c0(const void *input);
    void FUN_005cc900(int value);
    void FUN_005cc920(int value);
    void FUN_005cc940(const SBGeoBoundingBox2D &bounds);
    RHBlazonSet *m_b0; // 0xb0
};

#endif
