#ifndef RHSPRITELISTSTORAGE_H
#define RHSPRITELISTSTORAGE_H

#include <memory>
#ifndef RHPATHFINDER_H
#include "RHScriptListCore.h"
#endif

struct RHShadowEdge
{
    unsigned short vertex;
    bool upper;

    const RHShadowEdge &Set(unsigned short index, bool useUpper)
    {
        vertex = index;
        upper = useUpper;
        return *this;
    }
};

struct RHSpriteListNode
{
    RHSpriteListNode *next;
    RHSpriteListNode *previous;
    union
    {
        int value;
        RHShadowEdge edge;
    };
};

struct RHSpriteListIterator
{
    RHSpriteListNode *node;
    RHSpriteListIterator() {}
    RHSpriteListIterator(RHSpriteListNode *value) : node(value) {}
    RHSpriteListIterator(const RHSpriteListIterator &value) : node(value.node) {}
    RHSpriteListIterator &operator=(const RHSpriteListIterator &value) { node = value.node; return *this; }
    RHSpriteListIterator &operator++() { node = node->next; return *this; }
    RHSpriteListIterator operator++(int);
    int &operator*() { return node->value; }
};

class RHSpriteListRoot
{
public:
    RHSpriteListRoot(const std::allocator<int> &allocator) : m_allocator(allocator)
    {
        head = (RHSpriteListNode *)((RHUnk0046eb30 *)this)->Unk0059f720(0, 0);
        count = 0;
    }
    RHSpriteListRoot(const char &allocator);
    RHSpriteListIterator Begin();
    RHSpriteListIterator Erase(RHSpriteListIterator first, RHSpriteListIterator last);
    std::allocator<int> m_allocator;
    RHSpriteListNode *head;
    int count;
};

class RHUnk00564020 : public RHSpriteListRoot
{
public:
    RHUnk00564020(const std::allocator<int> &allocator = std::allocator<int>())
        : RHSpriteListRoot(allocator), dirty(true) {}
    RHUnk00564020(const char &allocator) : RHSpriteListRoot(allocator), dirty(true) {}
    ~RHUnk00564020();
    void ClearNodes();
    void RemoveAll()
    {
        Erase(Begin(), RHSpriteListIterator(head));
        dirty = true;
    }
    RHSpriteListIterator current;
    bool dirty;
    int index;
};

#endif
