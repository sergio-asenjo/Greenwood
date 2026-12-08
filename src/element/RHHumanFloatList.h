#ifndef RHHUMANFLOATLIST_H
#define RHHUMANFLOATLIST_H

#include "SBList.h"

template<> void SBList<float>::GoTo(int wanted);

template<> inline SBList<float>::~SBList()
{
    typedef std::list<float> List;
    List::iterator (List::*eraseRange)(List::iterator, List::iterator) = &List::erase;
    (this->*eraseRange)(begin(), end());
}

struct RHHumanFloatIterator
{
    RHHumanFloatIterator(std::list<float>::iterator value) : position(value) {}
    std::list<float>::iterator position;
};

class RHHumanFloatList : public SBList<float>
{
public:
    typedef _Node Node;
    explicit RHHumanFloatList(const std::allocator<float> &allocator) : SBList<float>(allocator) {}
    RHHumanFloatIterator FUN_00424410(RHHumanFloatIterator position, const float &value);
    void Append(const float &value)
    {
        FUN_00424410(RHHumanFloatIterator(end()), value);
        m_dirty = true;
    }
};

#endif
