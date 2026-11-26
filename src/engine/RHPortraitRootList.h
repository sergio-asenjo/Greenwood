#ifndef RHPORTRAITROOTLIST_H
#define RHPORTRAITROOTLIST_H

#include "RHPortraitRootLifetime.h"
#include <vector>

class RHUnk005d92c0Sub;

// VTABLE: GAME 0x00678ea8
// SIZE 0xb0
class RHPortraitRootList : public RHPortraitRootLifetime
{
public:
    RHPortraitRootList() {}
    ~RHPortraitRootList();
    virtual bool FUN_0061a920(void *widget);
    virtual bool FUN_0061a800(void *widget);
    bool FUN_005df300(void *widget) { return RHPortraitRootList::FUN_0061a920(widget); }
    std::vector<RHUnk005d92c0Sub *> m_items; // 0xa0
};

#endif
