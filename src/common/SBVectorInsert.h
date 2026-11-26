#ifndef SBVECTORINSERT_H
#define SBVECTORINSERT_H

#include <vector>

template<class T>
inline void SBVectorInsert(std::vector<T> &values, T *position, unsigned count, const T &value)
{
    typedef std::vector<T> Vector;
    void (Vector::*insert)(T *, unsigned, const T &) = &Vector::insert;
    (values.*insert)(position, count, value);
}

template<class T>
__forceinline void SBVectorAppend(std::vector<T> &values, const T &value)
{
    typedef std::vector<T> Vector;
    void (Vector::*insert)(T *, unsigned, const T &) = &Vector::insert;
    (values.*insert)(values.end(), 1, value);
}

#endif
