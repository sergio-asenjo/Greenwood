#ifndef SBLISTFIND_H
#define SBLISTFIND_H

#include "SBList.h"

template<class T> int SBList<T>::Find(const T &value, bool forward)
{
    m_20 = value;
    int count = _Size;
    if (forward == true)
    {
        m_searching = true;
        m_current = begin();
        int index;
        for (index = 0; index < count; ++index, ++m_current)
        {
            if (*m_current == m_20)
                break;
        }
        if (index < count)
        {
            m_found = index;
            m_dirty = false;
            m_index = index;
        }
        else
        {
            m_found = -1;
            m_dirty = true;
        }
        return m_found;
    }
    m_searching = false;
    m_current = end();
    --m_current;
    while (count > 0)
    {
        if (*m_current == m_20)
            break;
        --m_current;
        --count;
    }
    if (count > 0)
    {
        --count;
        m_dirty = false;
        m_found = count;
        m_index = count;
    }
    else
    {
        m_found = -1;
        m_dirty = true;
    }
    return m_found;
}

#endif
