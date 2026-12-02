#ifndef RHMALIGNITYTARGETLIST_H
#define RHMALIGNITYTARGETLIST_H

#include "SBList.h"
#include "SBListCursor.h"
#include "RHScriptListCore.h"

class RHElementActor;
class RHElementActorHuman;

class RHMalignityTargetList : public SBListUnique<RHElementActorHuman *>
{
public:
    __forceinline void GoTo(int wanted)
    {
        reinterpret_cast<RHProfileListCursor *>(this)->GoTo(wanted);
    }
    void SeekForTraversal(int wanted)
    {
        int count = _Size;
        if (m_dirty)
        {
            std::bidirectional_iterator_tag category;
            if (wanted <= (count + 1) / 2)
            {
                m_current = iterator(_Head->_Next);
                FUN_005c9010(reinterpret_cast<RHUnk005c9010Iterator &>(m_current), wanted, category);
            }
            else
            {
                m_current = iterator(_Head);
                FUN_005c9010(reinterpret_cast<RHUnk005c9010Iterator &>(m_current), wanted - count, category);
            }
            m_dirty = false;
        }
        else
        {
            int previous = m_index;
            if (previous == wanted)
                return;
            if (wanted < previous && wanted < (previous + 1) / 2)
            {
                m_current = iterator(_Head->_Next);
                std::bidirectional_iterator_tag category;
                FUN_005c9010(reinterpret_cast<RHUnk005c9010Iterator &>(m_current), wanted, category);
            }
            else
            {
                if (wanted >= previous && wanted >= (previous + count) / 2)
                {
                    m_current = iterator(_Head);
                    previous = count;
                }
                int distance = wanted - previous;
                for (; distance > 0; --distance)
                    m_current = iterator(m_current._Mynode()->_Next);
                for (; distance < 0; ++distance)
                    m_current = iterator(m_current._Mynode()->_Prev);
            }
        }
        m_index = wanted;
    }
    void Clear()
    {
        clear();
        m_dirty = true;
    }
    void InsertLast(RHElementActorHuman *const &actor)
    {
        push_back(actor);
        m_dirty = true;
    }
    int Find(RHElementActorHuman *actor)
    {
        int count = size();
        m_20 = actor;
        m_searching = true;
        m_current = begin();
        int index = 0;
        while (index < count)
        {
            if (*m_current == m_20)
                break;
            ++m_current;
            ++index;
        }
        if (index < count)
        {
            m_found = index;
            m_dirty = false;
            m_index = index;
        }
        else
        {
            m_dirty = true;
            m_found = -1;
        }
        return m_found;
    }
};

#endif
