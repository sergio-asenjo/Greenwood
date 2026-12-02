#ifndef RHSEQUENCEORDERLIST_H
#define RHSEQUENCEORDERLIST_H

#include <list>

class RHUnkSequenceOrder
{
public:
    virtual ~RHUnkSequenceOrder();
};

class RHOrder;

// SIZE 0x18
class RHSequenceOrderList : public std::list<RHOrder *>
{
public:
    RHSequenceOrderList() : m_dirty(true) {}
    ~RHSequenceOrderList() { clear(); }
    iterator InlineBegin() { return iterator(_Acc::_Next(_Head)); }
    void clear()
    {
        iterator position = begin();
        iterator last = end();
        iterator (std::list<RHOrder *>::*eraseOne)(iterator) = &std::list<RHOrder *>::erase;
        while (position != last)
            (this->*eraseOne)(position++);
    }
    void DeleteAll();
    void GoTo(int wanted);
    iterator m_cursor; // 0x0c
    bool m_dirty;      // 0x10
    int m_index;
};

#endif
