#ifndef RHMOTIONAREALIST_H
#define RHMOTIONAREALIST_H

#include <list>
#include "SBListCursor.h"

template<class T>
class RHMotionAreaListStorage : public std::list<T>
{
public:
    RHMotionAreaListStorage(const std::allocator<T> &allocator = std::allocator<T>()) : std::list<T>(allocator) {}
    ~RHMotionAreaListStorage() { clear(); }
};

template<class T>
class RHMotionAreaList : public RHMotionAreaListStorage<T>
{
    typedef std::list<T> List;
    typedef typename List::iterator Iterator;

public:
    RHMotionAreaList() : RHMotionAreaListStorage<T>(std::allocator<T>()), m_dirty(true) {}
    RHMotionAreaList(const std::allocator<T> &allocator) : RHMotionAreaListStorage<T>(allocator), m_dirty(true) {}
    void *m_cursor;
    bool m_dirty;
    char m_11[3];
    int m_index;
    bool m_searching;
    int m_found;
    T m_value;
    __forceinline void GoTo(int index)
    {
        ((RHProfileListCursor *)this)->GoTo(index);
    }
    Iterator Cursor() const
    {
        typedef typename List::_Nodeptr Node;
        return Iterator((Node)m_cursor);
    }
    T &Current() { return *Cursor(); }
    T &At(int index)
    {
        GoTo(index);
        return Current();
    }
    void InsertLast(const T &value)
    {
        insert(end(), value);
        m_dirty = true;
    }
    void InsertLastWithConstruct(const T &value)
    {
        typename std::list<T>::_Nodeptr head = _Head;
        typename std::list<T>::_Nodeptr node = _Buynode(head, head->_Prev);
        head->_Prev = node;
        node->_Prev->_Next = node;
        void (*construct)(T *, const T &) = &std::_Construct<T, T>;
        construct(&node->_Value, value);
        ++_Size;
        m_dirty = true;
    }
    __forceinline void InsertLastWithConstruct(const T &value, void (*construct)(T *, const T &))
    {
        typedef typename List::_Nodeptr Node;
        Node (List::*allocate)(Node, Node) = &RHMotionAreaList<T>::_Buynode;
        Node head = _Head;
        Node node = (this->*allocate)(head, head->_Prev);
        head->_Prev = node;
        node->_Prev->_Next = node;
        construct(&node->_Value, value);
        ++_Size;
        m_dirty = true;
    }
    __forceinline void InsertLastInline(const T &value)
    {
        typename std::list<T>::_Nodeptr head = _Head;
        typename std::list<T>::_Nodeptr previous = head->_Prev;
        typename std::list<T>::_Nodeptr node =
            static_cast<typename std::list<T>::_Nodeptr>(operator new(sizeof(*node)));
        node->_Next = head ? head : node;
        node->_Prev = previous ? previous : node;
        head->_Prev = node;
        node->_Prev->_Next = node;
        allocator.construct(&node->_Value, value);
        ++_Size;
        m_dirty = true;
    }
    __forceinline void SeekForStateChange(int wanted)
    {
        Iterator (List::*first)() = &List::begin;
        void (*advance)(Iterator &, int, std::bidirectional_iterator_tag) = &std::_Advance<Iterator, int>;
        Iterator &current = reinterpret_cast<Iterator &>(m_cursor);
        int count = _Size;
        if (m_dirty)
        {
            if (wanted <= (count + 1) / 2)
            {
                m_cursor = _Head->_Next;
                std::bidirectional_iterator_tag category;
                advance(current, wanted, category);
            }
            else
            {
                current = end();
                advance(current, wanted - count, std::bidirectional_iterator_tag());
            }
            m_dirty = false;
        }
        else
        {
            int previous = m_index;
            if (wanted == previous)
                return;
            if (wanted < previous)
            {
                if (wanted < (previous + 1) / 2)
                {
                    current = (this->*first)();
                    advance(current, wanted, std::bidirectional_iterator_tag());
                }
                else
                    advance(current, wanted - previous, std::bidirectional_iterator_tag());
            }
            else if (wanted < (previous + count) / 2)
                advance(current, wanted - previous, std::bidirectional_iterator_tag());
            else
            {
                m_cursor = _Head;
                std::bidirectional_iterator_tag category;
                advance(current, wanted - count, category);
            }
        }
        m_index = wanted;
    }
};

#endif
