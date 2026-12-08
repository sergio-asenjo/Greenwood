#ifndef SBLIST_H
#define SBLIST_H

#include <list>
#include <string>
#include "Decomp.h"

class RHElement;
class RHElementObject;
class RHElementObjectListRoot : public std::list<RHElementObject *>
{
public:
    explicit RHElementObjectListRoot(const std::allocator<RHElementObject *> &source = std::allocator<RHElementObject *>());
};

class RHElementListRoot : public std::list<RHElement *>
{
public:
    explicit RHElementListRoot(const std::allocator<RHElement *> &allocator = std::allocator<RHElement *>());
};

class RHUnk0040bc00 : public std::list<std::string>
{
public:
    explicit RHUnk0040bc00(const std::allocator<std::string> &allocator = std::allocator<std::string>());
};

template<class T> struct SBListBase
{
    typedef std::list<T> Type;
};

template<> struct SBListBase<RHElement *> { typedef RHElementListRoot Type; };
template<> struct SBListBase<RHElementObject *> { typedef RHElementObjectListRoot Type; };
template<> struct SBListBase<std::string> { typedef RHUnk0040bc00 Type; };

template<class T> class SBList : public SBListBase<T>::Type
{
    typedef typename SBListBase<T>::Type Base;
public:
    SBList() : m_dirty(true) {}
    SBList(const SBList<T> &other) : Base(other), m_current(end()), m_dirty(true) {}
    ~SBList() { clear(); }
    T &Get(int wanted);
    T &GetForTraversal(int wanted);
    void GoTo(int wanted);
    int Find(const T &value, bool forward);
    __forceinline T &At(int wanted)
    {
        GoTo(wanted);
        return *m_current;
    }
    void GoToForTraversal(int wanted);
    void Clear()
    {
        typedef std::list<T> List;
        void (List::*clearList)() = &List::clear;
        (this->*clearList)();
        m_dirty = true;
    }
    int FindForward(const T &value)
    {
        typedef typename std::list<T>::iterator Iterator;
        T sought = *static_cast<const volatile T *>(&value);
        typename std::list<T>::_Nodeptr head = _Head;
        m_20 = sought;
        int count = _Size;
        m_searching = true;
        SetCurrent(Iterator(head->_Next));
        int index;
        for (index = 0; index < count; ++index, m_current++)
            if (*m_current == m_20)
                break;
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
    void InsertLastWithConstruct(const T &value)
    {
        typename std::list<T>::_Nodeptr head = _Head;
        typename std::list<T>::_Nodeptr node = _Buynode(head, head->_Prev);
        head->_Prev = node;
        node->_Prev->_Next = node;
        void (*construct)(T *, const T &) = &std::_Construct<T, T>;
        construct(&node->_Value, value);
        ++_Size;
        m_dirty = true;
    }
    __forceinline void InsertLastWithNodeAllocator(const T &value)
    {
        typedef std::list<T> List;
        typedef typename List::_Nodeptr Node;
        Node (List::*allocate)(Node, Node) = &List::_Buynode;
        void (*construct)(T *, const T &) = &std::_Construct<T, T>;
        Node head = _Head;
        Node node = (this->*allocate)(head, head->_Prev);
        head->_Prev = node;
        node->_Prev->_Next = node;
        construct(&node->_Value, value);
        ++_Size;
        m_dirty = true;
    }
    void InsertLastInline(T value)
    {
        typedef typename std::list<T>::_Nodeptr Node;
        Node head = _Head;
        Node previous = head->_Prev;
        Node node = static_cast<Node>(operator new(sizeof(*node)));
        node->_Next = head ? head : node;
        node->_Prev = previous ? previous : node;
        head->_Prev = node;
        node->_Prev->_Next = node;
        allocator.construct(&node->_Value, value);
        ++_Size;
        m_dirty = true;
    }
    __forceinline void InsertLastInline(const T &value, void (*construct)(T *, const T &))
    {
        typedef typename std::list<T>::_Nodeptr Node;
        Node head = _Head;
        Node previous = head->_Prev;
        Node node = static_cast<Node>(operator new(sizeof(*node)));
        node->_Next = head ? head : node;
        node->_Prev = previous ? previous : node;
        head->_Prev = node;
        node->_Prev->_Next = node;
        construct(&node->_Value, value);
        ++_Size;
        m_dirty = true;
    }
    void RemoveAt(int wanted, bool segment)
    {
        SeekForRemoval(wanted, segment);
        typedef std::list<T> List;
        typename List::_Nodeptr node = m_current._Mynode();
        node->_Prev->_Next = node->_Next;
        node->_Next->_Prev = node->_Prev;
        allocator.destroy(&node->_Value);
        operator delete(node);
        --_Size;
        m_dirty = true;
    }

    typename std::list<T>::iterator Current() const
    {
        return m_current;
    }

    enum BeginPolicy
    {
        InlineBegin,
        ExternalBegin,
        ExternalBeginOnRewind
    };

    __forceinline void SeekForRemoval(int wanted, bool segment)
    {
        Seek(wanted, segment ? ExternalBegin : InlineBegin);
    }

    __forceinline void Seek(int wanted, BeginPolicy beginPolicy)
    {
        typedef std::list<T> List;
        typedef typename List::iterator Iterator;
        Iterator (List::*beginList)() = &List::begin;
        void (*advance)(Iterator &, int, std::bidirectional_iterator_tag) = &std::_Advance<Iterator, int>;
        int count = _Size;
        if (m_dirty)
        {
            if (wanted <= (count + 1) / 2)
            {
                std::bidirectional_iterator_tag category;
                if (beginPolicy == ExternalBegin)
                    advance(SetCurrent((this->*beginList)()), wanted, category);
                else
                    advance(SetCurrent(begin()), wanted, category);
            }
            else
            {
                std::bidirectional_iterator_tag category;
                advance(SetCurrent(end()), wanted - count, category);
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
                        std::bidirectional_iterator_tag category;
                        if (beginPolicy == ExternalBeginOnRewind)
                            advance(m_current = (this->*beginList)(), wanted, category);
                        else if (beginPolicy == ExternalBegin)
                            advance(SetCurrent((this->*beginList)()), wanted, category);
                        else
                            advance(SetCurrent(begin()), wanted, category);
                    }
                    else
                    {
                        std::bidirectional_iterator_tag category;
                        advance(m_current, wanted - previous, category);
                    }
                }
                else if (wanted < (previous + count) / 2)
                {
                    std::bidirectional_iterator_tag category;
                    advance(m_current, wanted - previous, category);
                }
                else
                {
                    std::bidirectional_iterator_tag category;
                    advance(SetCurrent(end()), wanted - count, category);
                }
                m_index = wanted;
            }
        }
    }
    void RemoveAll()
    {
        typedef std::list<T> List;
        typedef typename List::iterator (List::*Erase)(typename List::iterator, typename List::iterator);
        Erase erase = &List::erase;
        (this->*erase)(begin(), end());
        m_dirty = true;
    }
    void InsertLast(const T &value)
    {
        typedef std::list<T> List;
        typedef typename List::iterator (List::*Insert)(typename List::iterator, const T &);
        Insert insert = &List::insert;
        (this->*insert)(end(), value);
        m_dirty = true;
    }
    unsigned Count() const { return _Size; }
    typename std::list<T>::iterator m_current;
    bool m_dirty;
    int m_index;
    bool m_searching;
    int m_found;
    T m_20;
    int Find(T value)
    {
        int length = _Size;
        m_20 = value;
        m_searching = true;
        SetCurrent(begin());
        int index;
        for (index = 0; index < length; ++index, ++m_current)
            if (*m_current == m_20)
                break;
        if (index < length)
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
    typename std::list<T>::iterator &SetCurrent(typename std::list<T>::iterator position)
    {
        m_current = position;
        return m_current;
    }
    int FindForwardViaBegin(const T &value)
    {
        typedef std::list<T> List;
        typename List::iterator (List::*first)() = &List::begin;
        m_20 = value;
        int length = _Size;
        m_searching = true;
        typename List::iterator &current = m_current;
        current = (this->*first)();
        int index = 0;
        for (; index < length; current++)
        {
            T candidate = *current;
            T key = m_20;
            if (candidate == key)
                break;
            ++index;
        }
        if (index < length)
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
protected:
    explicit SBList(const std::allocator<T> &allocator) : Base(allocator), m_dirty(true) {}
};

class RHSector;
class RHElementObject;
template<> inline void SBList<RHElementObject *>::InsertLast(RHElementObject *const &value);

inline void ClearLauncherNameNodes(std::list<std::string> &names)
{
    names.clear();
}

inline void ClearLauncherNames(std::list<std::string> &names)
{
    ClearLauncherNameNodes(names);
}

template<> inline SBList<std::string>::~SBList()
{
    ClearLauncherNames(*this);
}

template<> inline SBList<RHSector *>::~SBList()
{
    typedef std::list<RHSector *> List;
    List::iterator (List::*remove)(List::iterator, List::iterator) = &List::erase;
    (this->*remove)(begin(), end());
}

template<class T> class SBListUnique : public SBList<T>
{
public:
    SBListUnique();
    explicit SBListUnique(const std::allocator<T> &allocator) : SBList<T>(allocator) {}
    void InsertUnique(const T &value)
    {
        if (Find(value) == -1) {
            push_back(value);
            m_dirty = true;
        }
    }
};
template<> inline void SBList<RHSector *>::RemoveAll()
{
    clear();
    m_dirty = true;
}
class RHUnk0057ee40;
template<> inline void SBList<RHUnk0057ee40 *>::InsertLast(RHUnk0057ee40 *const &value)
{
    push_back(value);
    m_dirty = true;
}
template<> inline void std::list<RHUnk0057ee40 *>::clear()
{
    iterator (_Myt::*first)() = &_Myt::begin;
    iterator (_Myt::*remove)(iterator, iterator) = &_Myt::erase;
    (this->*remove)((this->*first)(), end());
}

template<class T> struct SBListAutoDeleteBase
{
    typedef std::list<T> Type;
};

template<class T> class SBListAutoDeleteStorage : public SBListAutoDeleteBase<T>::Type
{
    typedef typename SBListAutoDeleteBase<T>::Type Base;
public:
    SBListAutoDeleteStorage() : m_dirty(true) {}
    ~SBListAutoDeleteStorage() { Clear(); }
    void GoTo(int wanted);
    void Seek(int wanted);
    void Clear() { clear(); }
    void *Head() { return _Head; }
    unsigned &Count() { return _Size; }
    void Destroy()
    {
        for (m_current = begin(); m_current != end(); m_current++)
            if (*m_current)
                delete *m_current;
        Clear();
    }
    typename std::list<T>::iterator m_current;
    bool m_dirty;
    int m_index;
protected:
    explicit SBListAutoDeleteStorage(const std::allocator<T> &source) : Base(source) {}
};

template<class T> class SBListAutoDelete : public SBListAutoDeleteStorage<T>
{
public:
    SBListAutoDelete() {}
    ~SBListAutoDelete() { Destroy(); }
};

#endif
