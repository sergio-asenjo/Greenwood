#ifndef RHPATHSECTORSTATELIST_H
#define RHPATHSECTORSTATELIST_H

#include "SBListCursor.h"

class RHSector;

class RHPathSectorStateStorage
{
public:
    typedef RHSector *value_type;

    struct Node
    {
        Node *next;
        Node *previous;
        RHSector *value;
    };

    class iterator : public std::iterator<std::bidirectional_iterator_tag, RHSector *>
    {
    public:
        iterator() {}
        iterator(Node *node) : m_node(node) {}
        Node *NodeValue() const { return m_node; }
        RHSector *&operator*() const { return m_node->value; }
        bool operator==(const iterator &other) const { return m_node == other.m_node; }
        bool operator!=(const iterator &other) const { return m_node != other.m_node; }
        iterator &operator++() { m_node = m_node->next; return *this; }
        iterator &operator--() { m_node = m_node->previous; return *this; }
        iterator operator++(int);

    private:
        Node *m_node;
    };

    unsigned size() const { return m_size; }
    iterator begin() { return iterator(m_head->next); }
    iterator end() { return iterator(m_head); }
    iterator erase(iterator position);
    iterator erase(iterator first, iterator last);

    iterator insert(iterator position, RHSector *const &sector)
    {
        Node *next = position.NodeValue();
        Node *node = AllocateNode(next, next->previous);
        node->value = sector;
        next->previous->next = node;
        next->previous = node;
        ++m_size;
        return iterator(node);
    }

    void clear()
    {
        iterator last = end();
        for (iterator current = begin(); current != last;)
            erase(current++);
    }

protected:
    __forceinline RHPathSectorStateStorage(const std::allocator<RHSector *> &allocator = std::allocator<RHSector *>())
        : m_allocator(allocator), m_head(AllocateNode(0, 0)), m_size(0) {}

    Node *AllocateNode(Node *next, Node *previous);
    void ReleaseSentinel()
    {
        operator delete(m_head);
        m_head = 0;
        m_size = 0;
    }

    std::allocator<RHSector *> m_allocator;
    Node *m_head;
    unsigned m_size;

private:
    RHPathSectorStateStorage(const RHPathSectorStateStorage &);
    RHPathSectorStateStorage &operator=(const RHPathSectorStateStorage &);
};

template<> __forceinline SBListCursorStorage<RHPathSectorStateStorage>::SBListCursorStorage()
    : m_dirty(true) {}

class RHPathSectorStateList : public SBListCursorStorage<RHPathSectorStateStorage>
{
public:
    void InsertLast(RHSector *sector)
    {
        insert(end(), sector);
        m_dirty = true;
    }

    bool m_searching;
    int m_found;
    RHSector *m_value;

protected:
    RHPathSectorStateList() {}
};

template<bool RangeErase> class RHPathSectorStateLifetime : public RHPathSectorStateList
{
protected:
    ~RHPathSectorStateLifetime()
    {
        if (RangeErase)
            erase(begin(), end());
        else
        {
            Node *last = m_head;
            for (Node *next = last->next; next != last;)
            {
                iterator removed(next);
                next = next->next;
                erase(removed);
            }
        }
        ReleaseSentinel();
    }
};

template<bool RangeErase> class RHPathSectorStateOwner : public RHPathSectorStateLifetime<RangeErase>
{
public:
    ~RHPathSectorStateOwner()
    {
        if (RangeErase)
        {
            iterator last = end();
            for (iterator current = begin(); current != last;)
                erase(current++);
        }
        else
        {
            Node *last = m_head;
            Node *next = last->next;
            while (next != last)
            {
                iterator current(next);
                next = next->next;
                Node *removed = (current++).NodeValue();
                removed->previous->next = removed->next;
                removed->next->previous = removed->previous;
                operator delete(removed);
                --m_size;
            }
        }
    }
};

#endif
