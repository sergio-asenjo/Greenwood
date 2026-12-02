#ifndef RHFASTFINDSIGHTSTORAGE_H
#define RHFASTFINDSIGHTSTORAGE_H

#include "SBList.h"

struct RHFastFindSightVertex
{
    float x;
    float y;
    float upper;
    float lower;
};

template<> inline void std::list<RHFastFindSightVertex>::clear()
{
    iterator (_Myt::*first)() = &_Myt::begin;
    iterator (_Myt::*remove)(iterator, iterator) = &_Myt::erase;
    (this->*remove)((this->*first)(), end());
}

template<> inline std::list<RHFastFindSightVertex>::~list()
{
    clear();
    _Freenode(_Head);
    _Head = 0;
    _Size = 0;
}

typedef SBList<RHFastFindSightVertex> RHFastFindSightList;

template<> inline RHFastFindSightVertex &SBList<RHFastFindSightVertex>::GetForTraversal(int wanted)
{
    typedef std::list<RHFastFindSightVertex> List;
    void (*advance)(iterator &, int, std::bidirectional_iterator_tag) = &std::_Advance<iterator, int>;
    bool dirty = m_dirty;
    int count = size();
    if (dirty)
    {
        if (wanted <= (count + 1) / 2)
        {
            m_current = begin();
            std::bidirectional_iterator_tag category;
            advance(m_current, wanted, category);
        }
        else
        {
            m_current = end();
            std::bidirectional_iterator_tag category;
            advance(m_current, wanted - count, category);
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
                    iterator (List::*first)() = &List::begin;
                    std::bidirectional_iterator_tag category;
                    advance(m_current = (this->*first)(), wanted, category);
                }
                else
                {
                    int distance = wanted - previous;
                    std::bidirectional_iterator_tag category;
                    advance(m_current, distance, category);
                }
            }
            else if (wanted < (previous + count) / 2)
            {
                int distance = wanted;
                std::bidirectional_iterator_tag category;
                distance -= previous;
                advance(m_current, distance, category);
            }
            else
            {
                std::bidirectional_iterator_tag category;
                advance(m_current = end(), wanted - count, category);
            }
            m_index = wanted;
        }
    }
    return *m_current;
}

#endif
