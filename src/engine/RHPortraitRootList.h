#ifndef RHPORTRAITROOTLIST_H
#define RHPORTRAITROOTLIST_H

#include "RHPortraitRootLifetime.h"
#include <vector>

class RHUnk005d92c0Sub;

template<class T>
class RHPortraitVector : public std::vector<T>
{
public:
    RHPortraitVector() {}
    explicit RHPortraitVector(const std::allocator<T> &allocator);
};

// VTABLE: GAME 0x00678ea8
// SIZE 0xb0
class RHPortraitRootList : public RHPortraitRootLifetime
{
public:
    RHPortraitRootList() {}
    explicit RHPortraitRootList(const std::allocator<RHUnk005d92c0Sub *> &allocator) : m_items(allocator) {}
    ~RHPortraitRootList();
    virtual bool FUN_0061a920(void *widget);
    virtual bool FUN_0061a800(void *widget);
    bool FUN_005df300(void *widget) { return RHPortraitRootList::FUN_0061a920(widget); }
    RHPortraitVector<RHUnk005d92c0Sub *> m_items; // 0xa0
};

#endif
