#ifndef SBLISTTRAVERSAL_H
#define SBLISTTRAVERSAL_H

#include "SBList.h"

template<class T> inline void SBList<T>::GoToForTraversal(int wanted)
{
    int count = _Size;
    if (m_dirty)
    {
        if (wanted <= (count + 1) / 2)
        {
            m_current = begin();
            std::advance(m_current, wanted);
        }
        else
        {
            m_current = end();
            std::advance(m_current, wanted - count);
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
                m_current = begin();
                std::advance(m_current, wanted);
            }
            else
                std::advance(m_current, wanted - previous);
        }
        else if (wanted < (previous + count) / 2)
            std::advance(m_current, wanted - previous);
        else
        {
            m_current = end();
            std::advance(m_current, wanted - count);
        }
    }
    m_index = wanted;
}

#endif
