#ifndef RHPROFILEARRAYSTORAGE_H
#define RHPROFILEARRAYSTORAGE_H

#include <memory>

template<class T>
class RHProfileArrayStorage
{
public:
    explicit RHProfileArrayStorage(const std::allocator<T> &alloc)
        : m_allocator(alloc), m_first(0), m_last(0), m_end(0) {}
    std::allocator<T> m_allocator;
    T *m_first;
    T *m_last;
    T *m_end;
    T *begin() const { return m_first; }
    T *end() const { return m_last; }
    T *&Last() { return m_last; }
    T &operator[](unsigned index) { return m_first[index]; }
    const T &operator[](unsigned index) const { return m_first[index]; }
    T &back() { return m_last[-1]; }
    unsigned GetSize() const { return m_first == 0 ? 0 : m_last - m_first; }
    void Insert(T *, unsigned, const T &);
    void DestroyRange(T *first, T *last)
    {
        for (; first != last; ++first)
            m_allocator.destroy(first);
    }
};

#endif
