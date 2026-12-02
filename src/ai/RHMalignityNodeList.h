#ifndef RHMALIGNITYNODELIST_H
#define RHMALIGNITYNODELIST_H

#include "RHScriptListCore.h"
#include "RHScriptPositionList.h"
#include "RHMalignityPosition.h"
#include "RHUnk004e52a0.h"
#include <list>

template<class T> class RHMalignityNodeList
{
public:
    struct Node
    {
        Node *next;
        Node *previous;
        T value;
    };
    RHMalignityNodeList(const std::allocator<T> &source = std::allocator<T>()) : allocator(source)
    {
        head = AllocateNode(0, 0);
        count = 0;
        dirty = true;
    }
    ~RHMalignityNodeList()
    {
        typedef std::list<void *> Pointers;
        void (Pointers::*clear)() = &Pointers::clear;
        (reinterpret_cast<Pointers *>(this)->*clear)();
        reinterpret_cast<RHUnk004e52a0 *>(this)->FUN_004e52a0();
    }
    void InsertAt(Node *position, const T &element)
    {
        Node *node = AllocateNode(position, position->previous);
        position->previous = node;
        node->previous->next = node;
        node->value = element;
        ++count;
        dirty = true;
    }
    void InsertLast(const T &element) { InsertAt(head, element); }
    std::allocator<T> allocator;
    Node *head;
    unsigned count;
    Node *cursor;
    bool dirty;
    int index;
    bool searching;
    int found;
    T value;
private:
    Node *AllocateNode(Node *next, Node *previous)
    {
        return reinterpret_cast<Node *>(reinterpret_cast<RHUnk0046eb30 *>(this)->Unk0059f720(
            reinterpret_cast<RHScriptNode *>(next), reinterpret_cast<RHScriptNode *>(previous)));
    }
    RHMalignityNodeList(const RHMalignityNodeList &);
    RHMalignityNodeList &operator=(const RHMalignityNodeList &);
};

template<> inline RHMalignityNodeList<RHMalignityPosition>::Node *
RHMalignityNodeList<RHMalignityPosition>::AllocateNode(Node *next, Node *previous)
{
    return reinterpret_cast<Node *>(reinterpret_cast<RHScriptPositionList *>(this)->Unk004242b0(
        reinterpret_cast<RHScriptNode *>(next), reinterpret_cast<RHScriptNode *>(previous)));
}

#endif
