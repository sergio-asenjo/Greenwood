#ifndef RHSECTORACTORLIST_H
#define RHSECTORACTORLIST_H

#include "RHSectorActorIterator.h"
#include "SBListCursor.h"
#include "RHScriptListCore.h"

class RHElementActor;

struct RHSectorActorNode
{
    RHSectorActorNode *m_next;
    RHSectorActorNode *m_prev;
    RHElementActor *m_data;
};

struct RHSectorActorAccess
{
    static RHSectorActorNode *&Next(RHSectorActorNode *p) { return p->m_next; }
    static RHElementActor *&Value(RHSectorActorNode *p) { return p->m_data; }
};

inline RHElementActor *&RHSectorActorIter::operator*() const { return RHSectorActorAccess::Value(m_p); }
inline RHSectorActorIter &RHSectorActorIter::operator++() { m_p = m_p->m_next; return *this; }
inline RHSectorActorIter &RHSectorActorIter::operator--() { m_p = m_p->m_prev; return *this; }

class RHSectorActorListRoot
{
public:
    RHSectorActorListRoot(const std::allocator<RHElementActor *> &allocator);
    ~RHSectorActorListRoot()
    {
        RHSectorActorNode *last = m_head;
        RHSectorActorNode *current = last->m_next;
        while (current != last)
        {
            RHSectorActorNode *node = current;
            current = current->m_next;
            RHSectorActorIter position(node);
            ReleaseNode((position++).m_p);
        }
        operator delete(m_head);
        m_head = 0;
        m_count = 0;
    }
    std::allocator<RHElementActor *> m_allocator;
    RHSectorActorNode *m_head;
    int m_count;

protected:
    void ReleaseNode(RHSectorActorNode *node)
    {
        node->m_prev->m_next = node->m_next;
        node->m_next->m_prev = node->m_prev;
        operator delete(node);
        --m_count;
    }
};

class RHSectorActorList : public RHSectorActorListRoot
{
    RHSectorActorList(const RHSectorActorList &);
    RHSectorActorList &operator=(const RHSectorActorList &);
public:
    RHSectorActorList() : RHSectorActorListRoot(std::allocator<RHElementActor *>()), m_valid(true) {}
    ~RHSectorActorList();
    void Clear()
    {
        RHSectorActorNode *last = m_head;
        for (RHSectorActorIter it = begin(); it.m_p != last;)
        {
            RHSectorActorIter removed = it;
            ++it;
            erase(removed);
        }
        m_valid = true;
    }
    RHSectorActorIter m_cur;
    char m_valid;
    char m_pad11[3];
    int m_index;
    char m_searchValid;
    char m_pad19[3];
    int m_searchIndex;
    RHElementActor *m_searchValue;

    int Unk004b8f80(RHElementActor *const &actor, bool mode);
    int Find(RHElementActor *const &value, bool mode)
    {
        m_searchValue = value;
        int count = m_count;
        if (mode == true)
        {
            m_searchValid = true;
            m_cur = begin();
            int index;
            for (index = 0; index < count; ++index, ++m_cur)
            {
                if (*m_cur == m_searchValue)
                    break;
            }
            if (index < count)
            {
                m_searchIndex = index;
                m_valid = false;
                m_index = index;
            }
            else
            {
                m_searchIndex = -1;
                m_valid = true;
            }
            return m_searchIndex;
        }
        m_searchValid = false;
        m_cur = RHSectorActorIter(m_head);
        --m_cur;
        while (count > 0)
        {
            if (*m_cur == m_searchValue)
                break;
            --m_cur;
            --count;
        }
        if (count > 0)
        {
            --count;
            m_valid = false;
            m_searchIndex = count;
            m_index = count;
        }
        else
        {
            m_searchIndex = -1;
            m_valid = true;
        }
        return m_searchIndex;
    }
    RHSectorActorIter insert(RHSectorActorIter pos, RHElementActor *const &actor);
    RHSectorActorIter erase(RHSectorActorIter pos);
    RHSectorActorNode *&SetCurrent(RHSectorActorIter position)
    {
        m_cur.m_p = position.m_p;
        return m_cur.m_p;
    }
    RHSectorActorIter InlineBegin()
    {
        RHSectorActorNode *first = m_head->m_next;
        return RHSectorActorIter(first);
    }
    RHSectorActorIter InlineEnd()
    {
        return RHSectorActorIter(m_head);
    }
    RHElementActor *&Get(int wanted)
    {
        char dirty = m_valid;
        int size = m_count;
        if (dirty)
        {
            if (wanted <= (size + 1) / 2)
            {
                SetCurrent(InlineBegin());
                std::bidirectional_iterator_tag category;
                RHAdvanceProfileCursor((RHProfilePointerList::iterator &)m_cur, wanted, category);
            }
            else
            {
                SetCurrent(InlineEnd());
                std::bidirectional_iterator_tag category;
                RHAdvanceProfileCursor((RHProfilePointerList::iterator &)m_cur, wanted - size, category);
            }
            m_valid = false;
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
                        typedef RHScriptIter (RHUnk0046eb30::*SharedBegin)();
                        typedef RHSectorActorIter (RHSectorActorList::*Begin)();
                        SharedBegin sharedBegin = &RHUnk0046eb30::FUN_0046eb80;
                        RHSectorActorIter &current = m_cur;
                        current = (this->*(Begin)sharedBegin)();
                        std::bidirectional_iterator_tag category;
                        RHAdvanceProfileCursor((RHProfilePointerList::iterator &)current, wanted, category);
                    }
                    else
                    {
                        std::bidirectional_iterator_tag category;
                        RHAdvanceProfileCursor((RHProfilePointerList::iterator &)m_cur, wanted - previous, category);
                    }
                }
                else
                {
                    if (wanted < (previous + size) / 2)
                    {
                        std::bidirectional_iterator_tag category;
                        RHAdvanceProfileCursor((RHProfilePointerList::iterator &)m_cur, wanted - previous, category);
                    }
                    else
                    {
                        SetCurrent(InlineEnd());
                        std::bidirectional_iterator_tag category;
                        RHAdvanceProfileCursor((RHProfilePointerList::iterator &)m_cur, wanted - size, category);
                    }
                }
                m_index = wanted;
            }
        }
        return m_cur.m_p->m_data;
    }
    __forceinline void Unk005c8e40(int index)
    {
        ((RHProfileListCursor *)this)->GoTo(index);
    }
    int FindValue(RHElementActor *actor) { return Unk004b8f80(actor, true); }
    int FindForward(RHElementActor *actor)
    {
        int count = m_count;
        m_searchValue = actor;
        m_searchValid = true;
        m_cur = begin();
        int index = 0;
        for (; index < count; ++index, ++m_cur)
            if (*m_cur == m_searchValue)
                break;
        if (index < count)
        {
            m_searchIndex = index;
            m_valid = false;
            m_index = index;
        }
        else
        {
            m_valid = true;
            m_searchIndex = -1;
        }
        return m_searchIndex;
    }
    RHSectorActorIter begin() { return RHSectorActorIter(RHSectorActorAccess::Next(m_head)); }
    RHSectorActorIter Current() const { return m_cur; }
    RHElementActor *CurrentValue() const { return *m_cur; }
    int Find(RHElementActor *actor)
    {
        int count = m_count;
        m_searchValue = actor;
        m_searchValid = 1;
        m_cur = begin();
        int index = 0;
        for (; index < count; ++index, m_cur++)
        {
            if (CurrentValue() == m_searchValue)
                break;
        }
        if (index < count)
        {
            m_searchIndex = index;
            m_valid = 0;
            m_index = index;
        }
        else
        {
            m_valid = 1;
            m_searchIndex = -1;
        }
        return m_searchIndex;
    }
};

#endif
