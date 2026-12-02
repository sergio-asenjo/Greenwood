#ifndef RHSHADOWPOINTNODELIST_H
#define RHSHADOWPOINTNODELIST_H

#include <memory>
#include "RHUnk004e52a0.h"

class RHUnk00597a70;
struct RHShadowPointNode;

class RHShadowPointNodeList
{
public:
    typedef std::allocator<RHUnk00597a70 *> Allocator;
    Allocator m_alloc;
    RHShadowPointNode *m_head;
    int m_count;

    RHShadowPointNodeList(const Allocator &alloc = Allocator()) : m_alloc(alloc), m_head(FUN_004243e0(0, 0)), m_count(0) {}
    ~RHShadowPointNodeList()
    {
#pragma inline_depth(0)
        ((RHUnk004e52a0 *)this)->FUN_004e52a0();
#pragma inline_depth(8)
    }
    RHShadowPointNode *FUN_004243e0(RHShadowPointNode *, RHShadowPointNode *);
};

#endif
