#ifndef RHREPULSIVEPOINTLIST_H
#define RHREPULSIVEPOINTLIST_H

#include "RHUnk004b1520List.h"
#include <new>

class RHUnk00520ae0;

struct RHRepulsiveListSearchState
{
    bool m_searching;
    int m_found;
    void *m_value;
};

class RHRepulsivePointList : public RHUnk004b1520List
{
public:
    void Append(void *const &value)
    {
        FUN_00424410(end(), value);
        m_10 = true;
    }

    void AppendInline(RHUnk00520ae0 *point)
    {
        RHScriptNode *next = Head();
        RHScriptNode *previous = next->prev;
        RHScriptNode *node = (RHScriptNode *)operator new(sizeof(RHScriptNode));
        node->next = next ? next : node;
        node->prev = previous ? previous : node;
        next->prev = node;
        node->prev->next = node;
        new (&node->data) void *(point);
        unsigned count = Count();
        m_10 = true;
        Count() = count + 1;
    }

    RHUnk00520ae0 *At(int index)
    {
        GoTo(index);
        return static_cast<RHUnk00520ae0 *>(*m_0c);
    }

private:
    RHRepulsiveListSearchState m_find;
};

class RHRepulsiveLineList : public RHUnk004b1520List
{
    RHRepulsiveListSearchState m_find;
};

#endif
