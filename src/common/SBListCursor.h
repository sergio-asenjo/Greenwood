#ifndef SBLISTCURSOR_H
#define SBLISTCURSOR_H

#include "RHProfilePointerList.h"

template<class Storage> class SBListCursorStorage : public Storage
{
public:
    SBListCursorStorage() : m_dirty(true) {}
    typename Storage::iterator m_current;
    bool m_dirty;
    int m_index;
    void Seek(int wanted);
    void SeekForTraversal(int wanted);
    typename Storage::iterator AdvanceCurrent()
    {
        typedef typename Storage::iterator Iterator;
        Iterator (Iterator::*increment)(int) = &Iterator::operator++;
        return (m_current.*increment)(0);
    }
    void Clear()
    {
        void (Storage::*clear)() = &Storage::clear;
        (this->*clear)();
        m_dirty = true;
    }
    void InsertLast(const typename Storage::value_type &value)
    {
        Storage::insert(Storage::end(), value);
        m_dirty = true;
    }
};

class RHProfileListCursor : public SBListCursorStorage<RHPlayerProfileListStorage>
{
public:
    ~RHProfileListCursor() { ClearNodes(); }
    void ClearNodes() { RHProfilePointerList::clear(); }
    void GoTo(int wanted);
};

template<class Storage> class SBListCursor : public SBListCursorStorage<Storage>
{
public:
    __forceinline void GoTo(int wanted)
    {
        ((RHProfileListCursor *)this)->GoTo(wanted);
    }
};

template<class Storage> inline void SBListCursorStorage<Storage>::SeekForTraversal(int wanted)
{
    typedef typename Storage::iterator Iterator;
    Iterator (Storage::*begin)() = &Storage::begin;
    void (__cdecl *advance)(Iterator &, int, std::bidirectional_iterator_tag) = &std::_Advance;
    int count = size();
    if (m_dirty)
    {
        if (wanted <= (count + 1) / 2)
        {
            Iterator &current = m_current;
            current = (this->*begin)();
            std::bidirectional_iterator_tag category;
            advance(current, wanted, category);
        }
        else
        {
            Iterator &current = m_current;
            current = end();
            std::bidirectional_iterator_tag category;
            advance(current, wanted - count, category);
        }
        m_dirty = false;
        m_index = wanted;
    }
    else
    {
        int previous = m_index;
        if (wanted != previous)
        {
            if (wanted < previous)
            {
                if (wanted < (previous + 1) / 2)
                {
                    Iterator &current = m_current;
                    current = (this->*begin)();
                    std::bidirectional_iterator_tag category;
                    advance(current, wanted, category);
                }
                else
                {
                    std::bidirectional_iterator_tag category;
                    advance(m_current, wanted - previous, category);
                }
            }
            else if (wanted < (previous + count) / 2)
            {
                std::bidirectional_iterator_tag category;
                advance(m_current, wanted - previous, category);
            }
            else
            {
                Iterator &current = m_current;
                current = end();
                std::bidirectional_iterator_tag category;
                advance(current, wanted - count, category);
            }
            m_index = wanted;
        }
    }
}

#endif
