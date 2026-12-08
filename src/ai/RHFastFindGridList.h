#ifndef RHFASTFINDGRIDLIST_H
#define RHFASTFINDGRIDLIST_H

#include <list>

class RHFastFindOpenGateNodes : public std::list<void *>
{
public:
    explicit RHFastFindOpenGateNodes(const std::allocator<void *> &source);
};

class RHFastFindGridList : public RHFastFindOpenGateNodes
{
    typedef std::list<void *> Storage;

public:
    RHFastFindGridList() : RHFastFindOpenGateNodes(std::allocator<void *>()), m_changed(true) {}
    ~RHFastFindGridList()
    {
        iterator (Storage::*first)() = &Storage::begin;
        iterator (Storage::*eraseRange)(iterator, iterator) = &Storage::erase;
        (this->*eraseRange)((this->*first)(), end());
    }
    void *m_current;
    bool m_changed;
    char m_11[3];
    int m_index;
    bool m_searching;
    char m_19[3];
    int m_found;
    void *m_value;
};

#endif
