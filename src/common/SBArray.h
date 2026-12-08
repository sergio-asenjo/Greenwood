#ifndef SBARRAY_H
#define SBARRAY_H

#include "SBVectorInsert.h"

class RHUnk005a3450;
class RHFastFindLine;
class RHPatch;
class RHSector;
class SBGeoVector2D;
namespace std {
template<> RHUnk005a3450 **vector<RHUnk005a3450 *>::erase(RHUnk005a3450 **, RHUnk005a3450 **);
}

template<class T>
class SBArrayVector : public std::vector<T>
{
public:
    SBArrayVector() : std::vector<T>(std::allocator<T>()) {}
    explicit SBArrayVector(const std::allocator<T> &allocator);
};

template<class T>
struct SBArrayStorage
{
    typedef std::vector<T> Type;
};

template<> struct SBArrayStorage<void *> { typedef SBArrayVector<void *> Type; };
template<> struct SBArrayStorage<RHSector *> { typedef SBArrayVector<RHSector *> Type; };
template<> struct SBArrayStorage<RHPatch *> { typedef SBArrayVector<RHPatch *> Type; };
template<> struct SBArrayStorage<SBGeoVector2D> { typedef SBArrayVector<SBGeoVector2D> Type; };

template<class T>
class SBArray : public SBArrayStorage<T>::Type
{
    typedef typename SBArrayStorage<T>::Type Storage;

public:
    SBArray() : m_changed(true) {}
    __forceinline explicit SBArray(const std::allocator<T> &allocator) : Storage(allocator), m_changed(true) {}
    SBArray(const SBArray &other)
    {
        typedef std::vector<T> Vector;
        void (Vector::*assignRange)(const T *, const T *) = &Vector::assign;
        (this->*assignRange)(other.begin(), other.end());
        m_changed = true;
    }
    SBArray &operator=(const SBArray &other)
    {
        if (this != &other) {
            assign(other.begin(), other.end());
            m_changed = true;
        }
        return *this;
    }
    ~SBArray() { clear(); }
    void Destroy() { clear(); }
    void InsertAt(const T &value, unsigned long index)
    {
        insert(&at(index), value);
        m_changed = true;
    }
    __forceinline void EraseAll()
    {
        typedef std::vector<T> Values;
        T *(Values::*eraseRange)(T *, T *) = &Values::erase;
        (this->*eraseRange)(begin(), end());
    }
    T *const &First() const { return _First; }
    T *const &Last() const { return _Last; }
    T *&Last() { return _Last; }
    long Find(const T &value)
    {
        m_changed = false;
        m_value = value;
        int count = size();
        m_search = _First;
        int index = 0;
        m_searching = true;
        for (; index < count; ++index, ++m_search)
            if (*m_search == m_value)
                break;
        m_index = index < count ? index : -1;
        return m_index;
    }
    void InsertLast(const T &value)
    {
        SBVectorInsert<T>(*this, end(), 1, value);
        m_changed = true;
    }
    void InsertSingleLast(const T &value)
    {
        typedef std::vector<T> Vector;
        T *(Vector::*insert)(T *, const T &) = &Vector::insert;
        (this->*insert)(end(), value);
        m_changed = true;
    }
    __forceinline unsigned CapacityForInsert(unsigned count) const
    {
        unsigned grow = count < size() ? size() : count;
        return size() + grow;
    }
    __forceinline void InsertCount(T *position, unsigned count, const T &value)
    {
        typedef std::vector<T> Base;
        unsigned (Base::*getSize)() const = &Base::size;
        T *(Base::*copy)(const T *, const T *, T *) = &SBArray::_Ucopy;
        void (Base::*fill)(T *, unsigned, const T &) = &SBArray::_Ufill;
        void (Base::*destroy)(T *, T *) = &SBArray::_Destroy;
        if ((unsigned)(_End - _Last) < count) {
            int capacity = CapacityForInsert(count);
            T *storage = std::_Allocate(capacity, (T *)0);
            T *destination = (this->*copy)(_First, position, storage);
            (this->*fill)(destination, count, value);
            (this->*copy)(position, _Last, destination + count);
            (this->*destroy)(_First, _Last);
            allocator.deallocate(_First, _End - _First);
            _End = storage + capacity;
            _Last = storage + (this->*getSize)() + count;
            _First = storage;
        } else if ((unsigned)(_Last - position) < count) {
            (this->*copy)(position, _Last, position + count);
            (this->*fill)(_Last, count - (_Last - position), value);
            T *last = _Last;
            for (T *destination = position; destination != last; ++destination)
                *destination = value;
            _Last += count;
        } else if (count > 0) {
            (this->*copy)(_Last - count, _Last, _Last);
            T *source = _Last - count;
            T *destination = _Last;
            while (position != source)
                *--destination = *--source;
            for (destination = position; destination != position + count; ++destination)
                *destination = value;
            _Last += count;
        }
    }
    T *m_search;
    void AppendValue(T value)
    {
        InsertCount(end(), 1, value);
        m_changed = true;
    }
    bool m_changed;
    bool m_searching;
    int m_index;
    T m_value;
};

class RHElement;
template<> __forceinline unsigned SBArray<RHElement *>::CapacityForInsert(unsigned count) const
{
    typedef std::vector<RHElement *> Vector;
    unsigned (Vector::*length)() const = &Vector::size;
    unsigned grow = count < size() ? (this->*length)() : count;
    return (this->*length)() + grow;
}

class RHMask;
class RHUnk005209d0;
#define SB_ARRAY_POINTER_VECTOR_DTOR(Type) \
template<> inline std::vector<Type *>::~vector() \
{ \
    void (_Myt::*destroy)(Type **, Type **) = &_Myt::_Destroy; \
    (this->*destroy)(_First, _Last); \
    allocator.deallocate(_First, _End - _First); \
    _First = 0; \
    _Last = 0; \
    _End = 0; \
}
SB_ARRAY_POINTER_VECTOR_DTOR(RHPatch)
SB_ARRAY_POINTER_VECTOR_DTOR(RHMask)
SB_ARRAY_POINTER_VECTOR_DTOR(RHUnk005209d0)
SB_ARRAY_POINTER_VECTOR_DTOR(RHUnk005a3450)
SB_ARRAY_POINTER_VECTOR_DTOR(RHSector)
#undef SB_ARRAY_POINTER_VECTOR_DTOR
template<> inline SBArray<RHPatch *>::~SBArray() { EraseAll(); }
template<> inline SBArray<RHMask *>::~SBArray() throw() { EraseAll(); }
template<> inline SBArray<RHFastFindLine *>::~SBArray() throw() { EraseAll(); }
template<> inline SBArray<RHUnk005209d0 *>::~SBArray() { EraseAll(); }
template<> SBArray<RHUnk005a3450 *>::~SBArray();
template<> void SBArray<RHUnk005a3450 *>::InsertCount(RHUnk005a3450 **, unsigned, RHUnk005a3450 *const &);
template<> inline SBArray<RHSector *>::~SBArray() { EraseAll(); }
template<> inline SBArray<unsigned long>::~SBArray()
{
    EraseAll();
    typedef std::vector<unsigned long> Values;
    void (Values::*destroy)(unsigned long *, unsigned long *) = &SBArray::_Destroy;
    (this->*destroy)(begin(), end());
}

#endif
