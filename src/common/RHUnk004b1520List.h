#ifndef RHUNK004B1520LIST_H
#define RHUNK004B1520LIST_H

#include "RHScriptListCore.h"

struct RHUnk004b1520List : public std::list<void *>
{
    typedef std::list<void *> Storage;
    typedef Storage::_Node Node;
    typedef Storage::_Nodeptr NodePtr;
    using Storage::_Head;
    using Storage::_Size;
    explicit RHUnk004b1520List(const std::allocator<void *> &allocator = std::allocator<void *>())
        : Storage(allocator), m_10(true) {}
    ~RHUnk004b1520List() { Storage::clear(); }
    RHScriptNode *Head() const { return reinterpret_cast<RHScriptNode *>(_Head); }
    unsigned &Count() { return _Size; }
    RHScriptIter m_0c;
    bool m_10;
    int m_14;
    RHScriptIter end() { return RHScriptIter(Head()); }
    void RemoveAll()
    {
        typedef Storage::iterator (Storage::*Erase)(Storage::iterator, Storage::iterator);
        Erase erase = &Storage::erase;
        (this->*erase)(Storage::begin(), Storage::end());
        m_10 = true;
    }
    void GoTo(int index);
    RHScriptIter FUN_00424410(RHScriptIter position, void *const &value);

private:
    void AdvanceCursor(int distance)
    {
        for (; distance > 0; --distance)
            m_0c.node = m_0c.node->next;
        for (; distance < 0; ++distance)
            m_0c.node = m_0c.node->prev;
    }
};

#endif
