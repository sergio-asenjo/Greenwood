#ifndef RHFASTFINDSLOTARRAY_H
#define RHFASTFINDSLOTARRAY_H

#include "SBVectorInsert.h"

typedef unsigned long RHFastFindAddress;

template<class T>
struct RHFastFindPointerValue
{
    RHFastFindAddress address;
    const RHFastFindAddress &Value() const { return address; }
    T *operator->() const { return reinterpret_cast<T *>(address); }
};

template<class T>
class RHFastFindSlotArray : public std::vector<RHFastFindAddress>
{
public:
    RHFastFindSlotArray() : m_changed(true) {}
    RHFastFindSlotArray(const RHFastFindSlotArray &other)
    {
        typedef std::vector<RHFastFindAddress> Storage;
        void (Storage::*assign)(const RHFastFindAddress *, const RHFastFindAddress *) = &Storage::assign;
        (this->*assign)(other.begin(), other.end());
        m_changed = true;
    }
    ~RHFastFindSlotArray() throw()
    {
        typedef std::vector<RHFastFindAddress> Storage;
        RHFastFindAddress *(Storage::*eraseRange)(RHFastFindAddress *, RHFastFindAddress *) = &Storage::erase;
        (this->*eraseRange)(begin(), end());
        void (Storage::*destroy)(RHFastFindAddress *, RHFastFindAddress *) = &RHFastFindSlotArray::_Destroy;
        (this->*destroy)(begin(), end());
    }
    T *operator[](unsigned index) const
    {
        return reinterpret_cast<T *>(begin()[index]);
    }
    void InsertLast(const RHFastFindAddress &value)
    {
        SBVectorInsert<RHFastFindAddress>(*this, end(), 1, value);
        m_changed = true;
    }
    void InsertSingleLast(const RHFastFindAddress &value)
    {
        typedef std::vector<RHFastFindAddress> Storage;
        RHFastFindAddress *(Storage::*insertValue)(RHFastFindAddress *, const RHFastFindAddress &) = &Storage::insert;
        (this->*insertValue)(end(), value);
        m_changed = true;
    }
    RHFastFindAddress *m_search;
    bool m_changed;
    bool m_searching;
    int m_index;
    RHFastFindAddress m_value;
};

#endif
